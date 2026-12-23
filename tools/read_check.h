/* mgba_check (mgba_run.c built with -DREAD_CHECK): what tools/contract_outputs.py says about the original ROM, held against
 * the instructions a route executes. Driver: tools/verify/check_reads.py.
 *
 *   --read-check RULES OUT FROM TO    game frames [FROM, TO) are stepped and watched, the ones before run at full speed
 *
 * RULES: `ENTRY MASK` per function (hex; ENTRY bit 0 = Thumb): MASK has the registers r0-r12 (bits 0-12) and flags NZ, C, V
 * (13, 14, 15) that no caller is said to read after the function returns.
 *
 * (a) Every branch through a register, `pop {pc}` and `mov pc` is written down as (site, target).
 * (b) When a function returns, its MASK registers are marked. A write takes the mark away. Another instruction that reads a
 *     marked register is a counterexample. Saving is not reading: push, stmdb sp! and moves from or to r8-r12 hand the mark
 *     to the copy, and a load of a marked word gives it back, so a saved value that is used after all still shows.
 *
 * A function is entered when its first instruction runs after a call (LR = the instruction behind it) or, with the stack
 * pointer its caller entered with, after a jump (a tail call: it returns where that caller does). It has returned when the
 * return address runs with the stack pointer of the entry. An interrupt starts with no marks and gives them back when the
 * interrupted instruction goes on; a BIOS call gives the flags' marks back (SPSR). */
#include <mgba/internal/arm/isa-inlines.h>

#define RC_NZ (1u << 13)
#define RC_C (1u << 14)
#define RC_V (1u << 15)
#define RC_FLAGS (RC_NZ | RC_C | RC_V)
#define RC_NFUNC 32768
static int rc_on, rc_active;
static unsigned long rc_from, rc_to;
static const char *rc_out;
static struct { uint32_t addr, mask, planted, n, seen; } rc_fn[RC_NFUNC];
static unsigned rc_nfn;
static uint16_t rc_rom[0x00800000 / 2], rc_iw[0x8000 / 2];      /* address -> function index + 1 */
typedef uint32_t Mark;             /* 0, or 1 << 31 | same << 20 | register << 16 | function */
static Mark rc_m[16];              /* r0-r12, NZ, C, V */
static Mark rc_iwm[0x8000 / 4], rc_ewm[0x40000 / 4];
typedef struct { uint32_t fn, ret, sp, r[13], cpsr; } Frame;
#define RC_NFRAME 4096
static Frame rc_fr[RC_NFRAME];
static int rc_nfr, rc_base;
static struct { uint32_t resume, sp, mode; Mark m[16]; int base; int swis; } rc_irq[16];
static int rc_nirq;
static struct { uint32_t resume; Mark f[3]; } rc_swi[16];
static int rc_nswi;
static unsigned long rc_returns, rc_marks, rc_cleared, rc_insns, rc_skipped, rc_mrs, rc_irqs, rc_deep, rc_lost;

#define RC_NEDGE (1u << 19)
static struct { uint32_t site, target; uint32_t n; } rc_edge[RC_NEDGE];
#define RC_NVIOL (1u << 16)
static struct { Mark m; uint32_t pc, n; } rc_viol[RC_NVIOL];

static void rc_edge_add(uint32_t s, uint32_t t) {
    uint32_t h = (s * 2654435761u ^ t * 40503u) >> 13 & (RC_NEDGE - 1);
    for (unsigned k = 0; k < RC_NEDGE; k++, h = (h + 1) & (RC_NEDGE - 1)) {
        if (rc_edge[h].n && rc_edge[h].site == s && rc_edge[h].target == t) { rc_edge[h].n++; return; }
        if (!rc_edge[h].n) { rc_edge[h].site = s, rc_edge[h].target = t, rc_edge[h].n = 1; return; }
    }
    rc_lost++;
}
static void rc_violation(Mark m, uint32_t pc) {
    uint32_t h = (m * 2654435761u ^ pc * 40503u) >> 16 & (RC_NVIOL - 1);
    for (unsigned k = 0; k < RC_NVIOL; k++, h = (h + 1) & (RC_NVIOL - 1)) {
        if (rc_viol[h].n && rc_viol[h].m == m && rc_viol[h].pc == pc) { rc_viol[h].n++; return; }
        if (!rc_viol[h].n) { rc_viol[h].m = m, rc_viol[h].pc = pc, rc_viol[h].n = 1; return; }
    }
    rc_lost++;
}
static uint16_t *rc_slot(uint32_t a) {
    if (a >= 0x08000000u && a < 0x08800000u) return &rc_rom[(a - 0x08000000u) >> 1];
    if (a >= 0x03000000u && a < 0x03008000u) return &rc_iw[(a - 0x03000000u) >> 1];
    return 0;
}
static Mark *rc_word(uint32_t a) {
    if ((a >> 24) == 3) return &rc_iwm[(a & 0x7FFF) >> 2];
    if ((a >> 24) == 2) return &rc_ewm[(a & 0x3FFFF) >> 2];
    return 0;
}
static void rc_reads(uint32_t mask, uint32_t pc) {
    for (unsigned r = 0; mask; r++, mask >>= 1)
        if ((mask & 1) && rc_m[r]) {
            rc_violation(rc_m[r], pc);
            rc_m[r] = 0;            /* one count per mark */
        }
}
static void rc_writes(uint32_t mask) {
    for (unsigned r = 0; mask; r++, mask >>= 1)
        if ((mask & 1) && rc_m[r]) rc_m[r] = 0, rc_cleared++;
}
static void rc_store(uint32_t a, unsigned size, Mark m) {
    Mark *w = rc_word(a);
    if (w) *w = size == 4 ? m : 0;
}
static Mark rc_load(uint32_t a) {
    Mark *w = rc_word(a);
    return w ? *w : 0;
}
static void rc_part(uint32_t a, uint32_t pc) {              /* a byte or halfword of a saved word: a read */
    Mark m = rc_load(a);
    if (m) rc_violation(m, pc);
}
static uint32_t rc_cond_reads(unsigned c) {
    static const uint32_t t[16] = { RC_NZ, RC_NZ, RC_C, RC_C, RC_NZ, RC_NZ, RC_V, RC_V, RC_C | RC_NZ, RC_C | RC_NZ,
                                    RC_NZ | RC_V, RC_NZ | RC_V, RC_NZ | RC_V, RC_NZ | RC_V, 0, 0 };
    return t[c & 15];
}
static int rc_cond(uint32_t cpsr, unsigned c) {
    int n = cpsr >> 31 & 1, z = cpsr >> 30 & 1, y = cpsr >> 29 & 1, v = cpsr >> 28 & 1, r;
    switch (c >> 1) {
    case 0: r = z; break;
    case 1: r = y; break;
    case 2: r = n; break;
    case 3: r = v; break;
    case 4: r = y && !z; break;
    case 5: r = n == v; break;
    case 6: r = n == v && !z; break;
    default: return 1;
    }
    return r ^ (c & 1);
}

static uint32_t rc_prev, rc_prev_sp, rc_prev_pc_kind;   /* 1 a call, 2 an indirect branch (bits) */
static int rc_have_prev;

/* Thumb */
static void rc_thumb(struct ARMCore *cpu, uint32_t pc, uint32_t op) {
    const int32_t *g = cpu->gprs;
#define L(s) (1u << (op >> (s) & 7))
#define RG(s) ((uint32_t)g[op >> (s) & 7])
#define WR(mask, mark, r) do { rc_writes(mask); rc_m[r] = (mark); } while (0)
    unsigned top = op >> 12, rd = op & 7;
    if (op < 0x1800) {                                      /* lsl lsr asr #n */
        rc_reads(L(3), pc);
        rc_writes(L(0) | RC_NZ | ((op >> 11) == 0 && !(op >> 6 & 31) ? 0 : RC_C));
    } else if (op < 0x2000) {
        rc_reads(L(3) | (op & 0x400 ? 0 : L(6)), pc);
        rc_writes(L(0) | RC_FLAGS);
    } else if (op < 0x4000) {
        unsigned k = op >> 11 & 3;
        if (k) rc_reads(L(8), pc);
        rc_writes((k == 1 ? 0 : L(8)) | (k ? RC_FLAGS : RC_NZ));
    } else if (op < 0x4400) {
        unsigned k = op >> 6 & 15;
        rc_reads(L(3) | (k == 9 || k == 15 ? 0 : L(0)) | (k == 5 || k == 6 ? RC_C : 0), pc);
        uint32_t w = k == 8 || k == 10 || k == 11 ? 0 : L(0);
        if (k == 5 || k == 6 || k == 9 || k == 10 || k == 11) w |= RC_FLAGS;
        else if (k == 2 || k == 3 || k == 4 || k == 7) w |= RC_NZ | ((RG(3) & 0xFF) ? RC_C : 0);
        else w |= RC_NZ;
        rc_writes(w);
    } else if (op < 0x4800) {
        unsigned hd = rd | (op >> 4 & 8), hs = op >> 3 & 15, k = op >> 8 & 3;
        uint32_t s = hs < 13 ? 1u << hs : 0, d = hd < 13 ? 1u << hd : 0;
        if (k == 3) { rc_reads(s, pc); rc_prev_pc_kind = 2; }
        else if (k == 2) {
            Mark m = hs < 13 ? rc_m[hs] : 0;
            if (hd == 15) { rc_reads(s, pc); rc_prev_pc_kind = 2; }
            else if (hd < 13) WR(d, m, hd);
        } else {
            rc_reads(s | d, pc);
            if (k == 1) rc_writes(RC_FLAGS);
            else if (hd == 15) rc_prev_pc_kind = 2;
            else rc_writes(d);
        }
    } else if (op < 0x5000) {
        rc_writes(L(8));
    } else if (op < 0x6000) {                               /* load, store [rb, ro] */
        static const uint8_t size[8] = { 4, 2, 1, 1, 4, 2, 1, 2 };
        unsigned k = op >> 9 & 7, load = k >= 3;
        uint32_t a = RG(3) + RG(6);
        rc_reads(L(3) | L(6) | (load ? 0 : L(0)), pc);
        if (load && size[k] != 4) rc_part(a, pc);
        if (load) WR(L(0), size[k] == 4 ? rc_load(a) : 0, rd);
        else rc_store(a, size[k], 0);
    } else if (op < 0x9000) {
        unsigned size = top < 7 ? 4 : top == 7 ? 1 : 2, off = (op >> 6 & 31) * size;
        uint32_t a = RG(3) + off;
        rc_reads(L(3) | (op & 0x800 ? 0 : L(0)), pc);
        if ((op & 0x800) && size != 4) rc_part(a, pc);
        if (op & 0x800) WR(L(0), size == 4 ? rc_load(a) : 0, rd);
        else rc_store(a, size, 0);
    } else if (op < 0xA000) {
        uint32_t a = (uint32_t)g[13] + (op & 0xFF) * 4;
        if (op & 0x800) WR(L(8), rc_load(a), op >> 8 & 7);
        else { rc_reads(L(8), pc); rc_store(a, 4, 0); }
    } else if (op < 0xB000) {
        rc_writes(L(8));
    } else if (op < 0xC000) {
        unsigned n = (unsigned)__builtin_popcount(op & 0x1FF);
        if ((op & 0xFE00) == 0xB400) {
            uint32_t a = (uint32_t)g[13] - 4 * n;
            for (unsigned r = 0; r < 8; r++) if (op >> r & 1) rc_store(a, 4, rc_m[r]), a += 4;
            if (op & 0x100) rc_store(a, 4, 0);
        } else if ((op & 0xFE00) == 0xBC00) {
            uint32_t a = (uint32_t)g[13];
            for (unsigned r = 0; r < 8; r++) if (op >> r & 1) { Mark m = rc_load(a); WR(1u << r, m, r); a += 4; }
            if (op & 0x100) rc_prev_pc_kind = 2;
        }
    } else if (op < 0xD000) {
        uint32_t a = RG(8);
        rc_reads(L(8), pc);
        for (unsigned r = 0; r < 8; r++) if (op >> r & 1) {
            if (op & 0x800) { Mark m = rc_load(a); WR(1u << r, m, r); }
            else { rc_reads(1u << r, pc); rc_store(a, 4, 0); }
            a += 4;
        }
    } else if (op < 0xDE00) {
        rc_reads(rc_cond_reads(op >> 8), pc);
    } else if ((op & 0xF800) == 0xF800) {
        rc_prev_pc_kind = 1;
    }
#undef L
#undef RG
}

/* ARM */
static void rc_armi(struct ARMCore *cpu, uint32_t pc, uint32_t op) {
    const int32_t *g = cpu->gprs;
#define B(r) ((r) < 13 ? 1u << (r) : 0)
    unsigned cond = op >> 28, rn = op >> 16 & 15, rd = op >> 12 & 15, rs = op >> 8 & 15, rm = op & 15;
    rc_reads(rc_cond_reads(cond), pc);
    if (!rc_cond(cpu->cpsr.packed, cond)) return;
    if ((op & 0x0FFFFFF0) == 0x012FFF10) { rc_reads(B(rm), pc); rc_prev_pc_kind = 2; return; }
    if ((op & 0x0F000000) == 0x0B000000) { rc_prev_pc_kind = 1; return; }
    if ((op & 0x0E000000) == 0x0A000000 || (op & 0x0F000000) == 0x0F000000) return;
    if ((op & 0x0FC000F0) == 0x00000090) {                  /* mul mla: rd in bits 16-19 */
        rc_reads(B(rm) | B(rs) | (op & 0x200000 ? B(rd) : 0), pc);
        rc_writes(B(rn) | (op & 0x100000 ? RC_NZ : 0));
        return;
    }
    if ((op & 0x0F8000F0) == 0x00800090) {
        rc_reads(B(rm) | B(rs) | (op & 0x200000 ? B(rd) | B(rn) : 0), pc);
        rc_writes(B(rn) | B(rd) | (op & 0x100000 ? RC_NZ : 0));
        return;
    }
    if ((op & 0x0FB00FF0) == 0x01000090) {
        rc_reads(B(rn) | B(rm), pc); rc_writes(B(rd)); rc_store((uint32_t)g[rn], op & 0x400000 ? 1 : 4, 0);
        return;
    }
    if ((op & 0x0E000090) == 0x00000090 || (op & 0x0C000000) == 0x04000000) {
        int half = (op & 0x0C000000) == 0, load = op >> 20 & 1, imm = half ? op >> 22 & 1 : !(op >> 25 & 1);
        unsigned size = half ? ((op >> 5 & 3) == 2 ? 1 : 2) : op & 0x400000 ? 1 : 4;
        uint32_t off = 0, base = (uint32_t)g[rn];
        if (imm) off = half ? rs << 4 | rm : op & 0xFFF;
        else {
            off = (uint32_t)g[rm];
            if (!half) {
                unsigned n = op >> 7 & 31;
                switch (op >> 5 & 3) {
                case 0: off <<= n; break;
                case 1: off = n ? off >> n : 0; break;
                case 2: off = (uint32_t)((int32_t)off >> (n ? n : 31)); break;
                default: off = n ? off >> n | off << (32 - n) : 0; if (!n) rc_reads(RC_C, pc); break;
                }
            }
        }
        if (!(op & 0x800000)) off = -off;
        uint32_t a = op & 0x01000000 ? base + off : base;
        int wb = !(op & 0x01000000) || (op & 0x200000);
        rc_reads(B(rn) | (imm ? 0 : B(rm)), pc);
        if (load) {
            Mark m = size == 4 && !half ? rc_load(a) : 0;
            if (size != 4) rc_part(a, pc);
            if (wb) rc_writes(B(rn));
            if (rd == 15) rc_prev_pc_kind = 2;
            else if (rd < 13) WR(B(rd), m, rd);
        } else {
            rc_reads(B(rd), pc); rc_store(a, size, 0);
            if (wb) rc_writes(B(rn));
        }
        return;
    }
    if ((op & 0x0E000000) == 0x08000000) {
        unsigned n = (unsigned)__builtin_popcount(op & 0xFFFF);
        int up = op >> 23 & 1, pre = op >> 24 & 1, load = op >> 20 & 1;
        uint32_t a = (uint32_t)g[rn];
        a = up ? a + (pre ? 4 : 0) : a - 4 * n + (pre ? 0 : 4);
        int stack = rn == 13;
        rc_reads(B(rn), pc);
        if (op & 0x200000) rc_writes(B(rn));
        for (unsigned r = 0; r < 16; r++) if (op >> r & 1) {
            if (load) {
                Mark m = rc_load(a);
                if (r < 13) WR(1u << r, m, r);
                else if (r == 15) rc_prev_pc_kind = 2;
            } else {
                if (r < 13 && !stack) rc_reads(1u << r, pc);
                rc_store(a, 4, r < 13 && stack ? rc_m[r] : 0);
            }
            a += 4;
        }
        return;
    }
    if ((op & 0x0C000000) == 0) {
        unsigned k = op >> 21 & 15, s = op >> 20 & 1, imm = op >> 25 & 1;
        if (!s && k >= 8 && k < 12) {
            if (k & 1) {                                    /* msr */
                if (!imm) rc_reads(B(rm), pc);
                if (!(op & 0x400000) && (op & 0x80000)) rc_writes(RC_FLAGS);
            } else {
                if (!(op & 0x400000)) rc_mrs++;
                rc_writes(B(rd));
            }
            return;
        }
        uint32_t r = k == 13 || k == 15 ? 0 : B(rn);
        int shc = imm ? rs != 0 : !(op >> 4 & 1) ? (op >> 5 & 0x7F) != 0 : ((uint32_t)g[rs] & 0xFF) != 0;
        if (!imm) {
            r |= B(rm) | (op >> 4 & 1 ? B(rs) : 0);
            if (!(op >> 4 & 1) && (op >> 5 & 0x7F) == 3) r |= RC_C;
        }
        if (k >= 5 && k <= 7) r |= RC_C;
        rc_reads(r, pc);
        int logical = k < 2 || k == 8 || k == 9 || k >= 12;
        uint32_t w = k >= 8 && k < 12 ? 0 : B(rd);
        if (s && rd != 15) w |= logical ? RC_NZ | (shc ? RC_C : 0) : RC_FLAGS;
        rc_writes(w);
        if (rd == 15 && w == 0 && !(k >= 8 && k < 12)) rc_prev_pc_kind = 2;
    }
#undef B
}
#undef WR

static void rc_reset(void) {
    memset(rc_m, 0, sizeof rc_m); memset(rc_iwm, 0, sizeof rc_iwm); memset(rc_ewm, 0, sizeof rc_ewm);
    rc_nfr = rc_base = rc_nirq = rc_nswi = 0; rc_have_prev = 0; rc_prev_pc_kind = 0;
}

/* the stack pointer of the interrupted mode */
static uint32_t rc_banked_sp(struct ARMCore *cpu) {
    return (uint32_t)cpu->bankedRegisters[(cpu->spsr.packed & 0x1F) == 0x13 ? BANK_SUPERVISOR : BANK_NONE][0];
}

/* What the core does first in a step: run the events that are due. An interrupt they raise changes which instruction runs. */
static void rc_events(struct ARMCore *cpu) {
    while (cpu->cycles >= cpu->nextEvent) cpu->irqh.processEvents(cpu);
}

/* before the instruction at the program counter runs */
static void rc_step(struct ARMCore *cpu) {
    int thumb = cpu->executionMode == MODE_THUMB;
    uint32_t pc = (uint32_t)cpu->gprs[15] - (thumb ? 2 : 4), sp = (uint32_t)cpu->gprs[13], op = cpu->prefetch[0];
    uint32_t mode = cpu->cpsr.packed & 0x1F;
    rc_insns++;
    if (pc == 0x18 && mode == 0x12) {                       /* an interrupt */
        uint32_t resume = (uint32_t)cpu->gprs[14] - 4;
        if (rc_have_prev && (rc_prev_pc_kind & 2)) {
            uint32_t t = resume | (cpu->spsr.packed >> 5 & 1);
            if (rc_prev >= 0x4000) rc_edge_add(rc_prev, t);
            rc_prev_pc_kind = 4;                            /* the entry it leads to is looked at on resuming: a jump */
        }
        rc_irqs++;
        if (rc_nirq == 16) { rc_deep++; rc_reset(); return; }
        rc_irq[rc_nirq].resume = resume, rc_irq[rc_nirq].sp = rc_banked_sp(cpu), rc_irq[rc_nirq].mode = cpu->spsr.packed & 0x3F;
        rc_irq[rc_nirq].base = rc_base, rc_irq[rc_nirq].swis = rc_nswi;
        memcpy(rc_irq[rc_nirq].m, rc_m, sizeof rc_m);
        rc_nirq++;
        memset(rc_m, 0, sizeof rc_m);
        rc_base = rc_nfr;
        rc_have_prev = 0;
    } else if (rc_nirq && pc == rc_irq[rc_nirq - 1].resume && sp == rc_irq[rc_nirq - 1].sp &&
               (cpu->cpsr.packed & 0x3F) == rc_irq[rc_nirq - 1].mode) {
        rc_nirq--;
        memcpy(rc_m, rc_irq[rc_nirq].m, sizeof rc_m);
        rc_nfr = rc_base; rc_base = rc_irq[rc_nirq].base; rc_nswi = rc_irq[rc_nirq].swis;
        rc_have_prev = 0;
        rc_skipped++;                                       /* a function entered by the interrupted branch is not watched */
    } else if (pc == 0 || pc == 0x08000000u) rc_reset();
    if (pc == 8 && mode == 0x13 && rc_nswi < 16) {
        rc_swi[rc_nswi].resume = (uint32_t)cpu->gprs[14];
        memcpy(rc_swi[rc_nswi++].f, &rc_m[13], sizeof rc_swi[0].f);
    } else if (rc_nswi > (rc_nirq ? rc_irq[rc_nirq - 1].swis : 0) && pc == (rc_swi[rc_nswi - 1].resume & ~1u) && mode != 0x13)
        memcpy(&rc_m[13], rc_swi[--rc_nswi].f, sizeof rc_swi[0].f);
    /* where the last indirect branch went */
    if (rc_have_prev && (rc_prev_pc_kind & 2) && rc_prev >= 0x4000) rc_edge_add(rc_prev, pc | (uint32_t)thumb);
    /* returns: the innermost call that comes back here */
    for (int k = rc_nfr - 1; k >= rc_base && k >= rc_nfr - 64; k--)
        if (rc_fr[k].ret == pc && rc_fr[k].sp == sp) {
            while (k >= rc_base && rc_fr[k].ret == pc && rc_fr[k].sp == sp) {
                Frame *f = &rc_fr[k];
                uint32_t mask = rc_fn[f->fn].mask, d = (uint32_t)cpu->cpsr.packed ^ f->cpsr;
                rc_returns++;
                rc_fn[f->fn].planted |= mask;
                rc_fn[f->fn].n++;
                for (unsigned r = 0; r < 16; r++)
                    if (mask >> r & 1) {
                        int same = r < 13 ? (uint32_t)cpu->gprs[r] == f->r[r] : !(d & (r == 13 ? 0xC0000000u : r == 14 ? 1u << 29 : 1u << 28));
                        rc_m[r] = 1u << 31 | (uint32_t)same << 20 | r << 16 | f->fn;
                        rc_marks++;
                    }
                k--;
            }
            rc_nfr = k + 1;
            break;
        }
    /* a function's first instruction */
    uint16_t *e = rc_slot(pc);
    if (e && *e && (rc_fn[*e - 1].addr & 1) == (uint32_t)thumb) {
        uint32_t lr = (uint32_t)cpu->gprs[14], ret = 0;
        int called = rc_have_prev && ((rc_prev_pc_kind & 1) || ((rc_prev_pc_kind & 2) && ((lr & ~1u) == rc_prev + 2 || lr == rc_prev + 4)));
        while (rc_nfr > rc_base && rc_fr[rc_nfr - 1].sp < sp) rc_nfr--;      /* left without returning */
        if (called) ret = lr & ~1u;                         /* (`mov lr, pc` leaves bit 0 clear) */
        else if (rc_nfr > rc_base && rc_fr[rc_nfr - 1].sp == sp && rc_have_prev) ret = rc_fr[rc_nfr - 1].ret;
        if (rc_nfr == RC_NFRAME) rc_nfr = rc_base = rc_nirq = 0, rc_deep++;
        if (ret) {
            Frame *f = &rc_fr[rc_nfr++];
            f->fn = *e - 1u, f->ret = ret, f->sp = sp, f->cpsr = cpu->cpsr.packed;
            memcpy(f->r, cpu->gprs, sizeof f->r);
        } else rc_skipped++;
        rc_fn[*e - 1].seen++;
    }
    rc_prev = pc; rc_prev_sp = sp; rc_have_prev = 1; rc_prev_pc_kind = 0;
    if (thumb) rc_thumb(cpu, pc, op & 0xFFFF);
    else rc_armi(cpu, pc, op);
}

static int rc_open(const char *rules) {
    FILE *f = fopen(rules, "r");
    unsigned a, m;
    if (!f) { perror(rules); return 0; }
    while (rc_nfn < RC_NFUNC && fscanf(f, "%x %x", &a, &m) == 2) {
        uint16_t *s = rc_slot(a & ~1u);
        if (!s) continue;
        rc_fn[rc_nfn].addr = a, rc_fn[rc_nfn].mask = m;
        *s = (uint16_t)++rc_nfn;
    }
    fclose(f);
    rc_reset();
    return 1;
}
static void rc_write(void) {
    FILE *o = fopen(rc_out, "w");
    if (!o) { perror(rc_out); return; }
    fprintf(o, "total insns %lu returns %lu marks %lu cleared %lu irqs %lu skipped %lu mrs %lu deep %lu lost %lu\n",
            rc_insns, rc_returns, rc_marks, rc_cleared, rc_irqs, rc_skipped, rc_mrs, rc_deep, rc_lost);
    for (unsigned i = 0; i < rc_nfn; i++)
        if (rc_fn[i].seen) fprintf(o, "func %08x %u %u %x\n", rc_fn[i].addr, rc_fn[i].seen, rc_fn[i].n, rc_fn[i].planted);
    for (unsigned i = 0; i < RC_NEDGE; i++)
        if (rc_edge[i].n) fprintf(o, "edge %08x %08x %u\n", rc_edge[i].site, rc_edge[i].target, rc_edge[i].n);
    for (unsigned i = 0; i < RC_NVIOL; i++)
        if (rc_viol[i].n) fprintf(o, "read %08x %u %08x %u %u\n", rc_fn[rc_viol[i].m & 0xFFFF].addr, rc_viol[i].m >> 16 & 15,
                                  rc_viol[i].pc, rc_viol[i].m >> 20 & 1, rc_viol[i].n);
    fclose(o);
}
