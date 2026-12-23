/*
 * data_flow: replays a route on the original game and records what the game does with every byte of ROM data.
 *
 *   data_flow --flow-out PREFIX --flow-labels FILE [--flow-from G] <the options of mgba_run>
 *
 * It is tools/mgba_run.c with the frame run one instruction at a time. Each register and each byte of RAM, VRAM,
 * palette and OAM carries the ROM address its value came from. A copy keeps that address; arithmetic keeps it too but
 * marks the value as derived. So when a store reaches palette RAM or a sound register, or when a load goes
 * through a pointer, the ROM bytes that caused it are known. Pointers and constants in a function's own literal
 * pool carry nothing. The run itself is unchanged: only registers and memory are read.
 *
 * PREFIX.bits   one 32-bit word per ROM byte, or of the FL_* below (sparse: address, word)
 * PREFIX.ev     text: each first read of a label's first bytes in a new situation (see event())
 * PREFIX.use    text, per label: "U label pc kind count" the instructions that read its bytes (kind 0), copies of them
 *               in RAM (1) or moved them by DMA (2, the pc is the last one outside the BIOS); "D label address bytes"
 *               where exact copies of its bytes went (the address its first byte went or would have gone to);
 *               "T label frame..." the game frames its first byte was read at (the first 48)
 *
 * tools/data_flow.py builds it, runs the routes and reads the result.
 */
#include <mgba/core/core.h>
static struct mCore *flow_core_find(const char *path);
#define main mgba_run_main
#define mCoreFind flow_core_find
#include "mgba_run.c"
#undef main
#undef mCoreFind
#include <mgba/internal/gba/memory.h>

enum {
    FL_READ = 1, FL_DMA = 2,          /* loaded by an instruction (not as a literal), by DMA */
    FL_PAL = 4, FL_PAL_SAME = 8,      /* reached palette RAM; with the ROM byte's own value */
    FL_BG = 0x10, FL_BG_SAME = 0x20,  /* reached BG VRAM */
    FL_OBJ = 0x40, FL_OBJ_SAME = 0x80,/* reached OBJ VRAM */
    FL_OAM = 0x100, FL_SOUND = 0x200, /* reached OAM, a sound register or a sound FIFO */
    FL_DEREF = 0x400,                /* the ROM word is a pointer and memory was read or written through it */
    FL_INDEX = 0x800,                /* the value took part in an address it does not point to */
    FL_JUMP = 0x1000,                /* the ROM word is the address of code that was jumped to through it */
    FL_TEST = 0x2000,                /* compared */
    FL_MAP = 0x4000, FL_CHAR = 0x8000,/* the BG VRAM it reached lies in a screen block / before one, of an enabled BG */
    FL_BIOS = 0x10000,               /* read by BIOS code (decompression, CpuSet) */
    FL_RAM = 0x20000,                /* reached RAM outside the stack */
    FL_RAM_SAME = 0x40000,
};

#define ROM_SIZE 0x800000u
#define DERIVED 0x80000000u
static uint32_t *fl_bits;
static uint32_t fl_ew[0x40000], fl_iw[0x8000], fl_pal[0x400], fl_vram[0x18000], fl_oam[0x400];
static uint32_t fl_reg[16];          /* 0, or ROM offset + 1, with DERIVED */
static const uint8_t *fl_rom;
static uint32_t *fl_label;           /* per ROM byte: label number + 1 when it is one of the label's first 4 bytes */
static struct ARMCore *fl_cpu;
static struct GBA *fl_gba;
static FILE *fl_ev;
static uint32_t fl_pc, fl_site, fl_song, fl_sp_lo;
static unsigned long fl_from;
static int fl_on;
static uint32_t (*fl_l32)(struct ARMCore *, uint32_t, int *), (*fl_l16)(struct ARMCore *, uint32_t, int *);
static void (*fl_s32)(struct ARMCore *, uint32_t, int32_t, int *), (*fl_s16)(struct ARMCore *, uint32_t, int16_t, int *);
static void (*fl_run_frame)(struct mCore *);

/* per ROM byte the label whose record it belongs to (number + 1), and what was done with each label */
#define NLABEL (1u << 16)
#define NUSE (1u << 21)
#define NTIME 48
static uint16_t *fl_owner;
static uint32_t fl_at[NLABEL], fl_end[NLABEL];
static struct { uint64_t key; uint32_t n; } fl_use[NUSE];
static unsigned long fl_lost;
static uint16_t fl_dests[NLABEL], fl_ntime[NLABEL];
static uint32_t (*fl_time)[NTIME];
static void count_use(uint64_t key, unsigned n, uint16_t *room) {
    uint64_t h = key * 0x9E3779B97F4A7C15ull;
    uint32_t i = (uint32_t)(h >> 43);
    for (unsigned t = 0; t < 256; t++, i = (i + 1) & (NUSE - 1)) {
        if (fl_use[i].key == key) { fl_use[i].n += n; return; }
        if (!fl_use[i].key) {
            if (room) { if (*room >= 64) return; ++*room; }
            fl_use[i].key = key, fl_use[i].n = n;
            return;
        }
    }
    fl_lost++;
}
/* key: kind in bits 62-60 (1 + 0..2 use, 4 destination), label in 48-32, address below */
static inline void used(uint32_t o, unsigned kind) {
    uint32_t off = (o & ~DERIVED) - 1;
    if (off < ROM_SIZE && fl_owner[off])
        count_use((uint64_t)(kind + 1) << 60 | (uint64_t)fl_owner[off] << 32 | (kind == 2 || fl_pc < 0x4000 ? fl_site : fl_pc), 1, NULL);
}

static inline uint32_t *shadow(uint32_t a) {
    switch (a >> 24) {
    case 2: return &fl_ew[a & 0x3FFFF];
    case 3: return &fl_iw[a & 0x7FFF];
    case 5: return &fl_pal[a & 0x3FF];
    case 6: a &= 0x1FFFF; return &fl_vram[a >= 0x18000 ? a - 0x8000 : a];
    case 7: return &fl_oam[a & 0x3FF];
    }
    return NULL;
}
static inline uint32_t raw32(uint32_t a) {
    switch (a >> 24) {
    case 2: return ((uint32_t *)fl_gba->memory.wram)[(a & 0x3FFFC) >> 2];
    case 3: return ((uint32_t *)fl_gba->memory.iwram)[(a & 0x7FFC) >> 2];
    }
    return 0;
}
static inline uint32_t rom32(uint32_t off) { uint32_t w; memcpy(&w, fl_rom + (off & (ROM_SIZE - 4)), 4); return w; }
static inline int isrom(uint32_t a) { return a - 0x08000000u < ROM_SIZE; }

static unsigned game_frame(void) {
    uint32_t cp = raw32(0x020093D4);
    return cp >> 24 == 2 || cp >> 24 == 3 ? (raw32(cp) >> (8 * (cp & 2))) & 0xFFFF : 0;
}
/* One line per new (label, reader, map, battle settings, song): label, offset, game frame, the reading instruction,
 * the last instruction outside the BIOS, lr, map group and number, the battle settings pointer the game holds, the battle's own,
 * the last song number started, r0-r7. */
#define EV_SIZE (1u << 20)
static uint64_t fl_seen[EV_SIZE];
static uint8_t *fl_count;
static void event(uint32_t off, uint32_t label) {
    if (fl_count[label] >= 48) return;
    uint32_t map = raw32(0x02001B84) & 0xFFFF, set = raw32(0x02001B9C), bat = raw32(0x020348BC);
    uint64_t k = 1469598103934665603ull, v[] = { label, fl_pc, fl_site, map, set, fl_song };
    for (unsigned i = 0; i < 6; i++) k = (k ^ v[i]) * 1099511628211ull, k ^= k >> 29;
    if (!k) k = 1;
    uint32_t i = (uint32_t)k & (EV_SIZE - 1);
    for (unsigned n = 0; n < 64; n++, i = (i + 1) & (EV_SIZE - 1)) {
        if (fl_seen[i] == k) return;
        if (!fl_seen[i]) break;
    }
    fl_seen[i] = k;
    fl_count[label]++;
    unsigned game = game_frame();
    fprintf(fl_ev, "%08x %u %u %08x %08x %08x %04x %08x %08x %x", 0x08000000u + off, (unsigned)(label - 1), game, fl_pc, fl_site,
            (uint32_t)fl_cpu->gprs[14], map, set, bat, fl_song);
    for (int r = 0; r < 8; r++) fprintf(fl_ev, " %08x", (uint32_t)fl_cpu->gprs[r]);
    for (int r = 0; r < 8; r++) fprintf(fl_ev, " %x", raw32((uint32_t)fl_cpu->gprs[r]));     /* and the RAM words they point at */
    fputc('\n', fl_ev);
}

/* the origin of a value of `size` bytes loaded from `a` */
static uint32_t loaded(uint32_t a, unsigned size, uint32_t how) {
    if (isrom(a)) {
        uint32_t off = a - 0x08000000u;
        if (fl_pc < 0x4000) how |= FL_BIOS;
        for (unsigned i = 0; i < size; i++) {
            fl_bits[off + i] |= how;
            if (fl_label[off + i] && (i == 0 || fl_label[off + i] != fl_label[off])) event(off + i, fl_label[off + i]);
        }
        used(off + 1, how & FL_DMA ? 2 : 0);
        uint32_t w = fl_owner[off];
        if (w && fl_at[w - 1] == off && fl_ntime[w] < NTIME) {
            unsigned g = game_frame();
            if (!fl_ntime[w] || fl_time[w][fl_ntime[w] - 1] != g) fl_time[w][fl_ntime[w]++] = g;
        }
        return off + 1;
    }
    uint32_t *s = shadow(a);
    if (!s) return 0;
    uint32_t o = 0;
    int whole = 1;
    for (unsigned i = 0; i < size; i++) {
        if (s[i] && !o) o = s[i];
        if (s[i] != s[0] + i || !s[i] || (s[i] & DERIVED)) whole = 0;
    }
    if (o) used(o, how & FL_DMA ? 2 : 1);
    return whole || !o ? o : o | DERIVED;
}
static inline void mark(uint32_t o, unsigned size, uint32_t bits) {
    if (!o) return;
    uint32_t off = (o & ~DERIVED) - 1;
    if (o & DERIVED) size = 1;
    for (unsigned i = 0; i < size && off + i < ROM_SIZE; i++) fl_bits[off + i] |= bits;
}
/* the use of a register as (part of) the address `a` */
static void addressed(uint32_t o, uint32_t a) {
    if (!o) return;
    uint32_t off = (o & ~DERIVED) - 1, w = rom32(off);
    if (a >= 0x02000000u && a < 0x08800000u && w >= 0x02000000u && w <= a && a - w < 0x8000 && !(off & 3)) mark(off + 1, 4, FL_DEREF);
    else mark(o, 1, FL_INDEX);
}
static void jumped(uint32_t o, uint32_t target) {
    if (!o) return;
    uint32_t off = (o & ~DERIVED) - 1;
    if (!(off & 3) && (rom32(off) & ~1u) == (target & ~1u)) mark(off + 1, 4, FL_JUMP);
    else mark(o, 1, FL_INDEX);
}
static void stored(uint32_t a, unsigned size, uint32_t o, uint32_t value) {
    uint32_t *s = shadow(a);
    unsigned region = a >> 24;
    if (region == 4) {
        uint32_t r = a & 0xFFFFFF;
        if (r >= 0x60 && r < 0xA8) mark(o, size, FL_SOUND);
        if (o && (r == 0xB0 || r == 0xBC || r == 0xC8 || r == 0xD4) && size == 4) addressed(o, value);
        return;
    }
    if (!s) return;
    if (size == 1 && region == 5) size = 2;
    if (o && !(o & DERIVED) && !(region == 3 && a >= fl_sp_lo - 0x100)) {
        uint32_t w = fl_owner[o - 1];
        if (w) count_use(4ull << 60 | (uint64_t)w << 32 | (uint32_t)(a - (o - 1 - fl_at[w - 1])), size, &fl_dests[w]);
    }
    for (unsigned i = 0; i < size; i++) {
        uint32_t t = !o ? 0 : (o & DERIVED) ? o : o + i;
        s[i] = t;
        if (!t) continue;
        uint32_t off = (t & ~DERIVED) - 1;
        if (off >= ROM_SIZE) { s[i] = 0; continue; }
        int same = !(t & DERIVED) && fl_rom[off] == (uint8_t)(value >> (8 * i));
        uint32_t b = 0;
        if (region == 5) b = FL_PAL | (same ? FL_PAL_SAME : 0);
        else if (region == 7) b = FL_OAM;
        else if (region == 6) {
            uint32_t v = a & 0x1FFFF;
            if (v >= 0x10000) b = FL_OBJ | (same ? FL_OBJ_SAME : 0);
            else {
                b = FL_BG | (same ? FL_BG_SAME : 0);
                uint32_t map = 0;
                for (int bg = 0; bg < 4; bg++) {
                    uint16_t c = fl_gba->memory.io[(8 + 2 * bg) >> 1];
                    uint32_t scr = ((c >> 8) & 31) * 0x800, len = ((c >> 14) == 0 ? 1 : (c >> 14) == 3 ? 4 : 2) * 0x800;
                    if (v - scr < len) map = 1;
                }
                b |= map ? FL_MAP : FL_CHAR;
            }
        } else if (!(region == 3 && a >= fl_sp_lo - 0x100)) b = FL_RAM | (same ? FL_RAM_SAME : 0);
        fl_bits[off] |= b;
    }
}
static inline uint32_t mix(uint32_t a, uint32_t b) { return a ? a | DERIVED : b ? b | DERIVED : 0; }

/* DMA: the emulator moves the data between instructions */
static uint32_t dma_o;
static uint32_t flow_load32(struct ARMCore *cpu, uint32_t a, int *c) {
    if (fl_gba->performingDMA) dma_o = loaded(a & ~3u, 4, FL_DMA);
    return fl_l32(cpu, a, c);
}
static uint32_t flow_load16(struct ARMCore *cpu, uint32_t a, int *c) {
    if (fl_gba->performingDMA) dma_o = loaded(a & ~1u, 2, FL_DMA);
    return fl_l16(cpu, a, c);
}
static void flow_store32(struct ARMCore *cpu, uint32_t a, int32_t v, int *c) {
    if (fl_gba->performingDMA) stored(a & ~3u, 4, dma_o, (uint32_t)v);
    fl_s32(cpu, a, v, c);
}
static void flow_store16(struct ARMCore *cpu, uint32_t a, int16_t v, int *c) {
    if (fl_gba->performingDMA) stored(a & ~1u, 2, dma_o, (uint16_t)v);
    fl_s16(cpu, a, v, c);
}

#define R(n) ((uint32_t)fl_cpu->gprs[n])
#define T fl_reg

static inline void do_load(unsigned rd, uint32_t a, unsigned size, uint32_t base_o, uint32_t off_o) {
    addressed(base_o, a);
    if (off_o) addressed(off_o, a);
    uint32_t o = loaded(a & ~(size - 1), size, FL_READ);
    T[rd] = o;
}
static inline void do_store(unsigned rs, uint32_t a, unsigned size, uint32_t base_o, uint32_t off_o) {
    addressed(base_o, a);
    if (off_o) addressed(off_o, a);
    stored(a & ~(size - 1), size, T[rs], R(rs));
}
static void block(uint32_t a, unsigned mask, int load, uint32_t base_o) {
    addressed(base_o, a);
    for (unsigned r = 0; r < 16; r++) {
        if (!(mask >> r & 1)) continue;
        if (load) {
            uint32_t o = loaded(a & ~3u, 4, FL_READ);
            if (r == 15) {
                uint32_t v = a >> 24 == 8 ? rom32(a - 0x08000000u) : raw32(a);
                jumped(o, v);
            } else T[r] = o;
        } else stored(a & ~3u, 4, T[r], R(r));
        a += 4;
    }
}
static unsigned bits_set(unsigned m) { return (unsigned)__builtin_popcount(m); }

static void thumb(uint16_t op) {
    unsigned rd = op & 7, rs = op >> 3 & 7, rn = op >> 6 & 7;
    switch (op >> 12) {
    case 0: case 1:
        if ((op >> 11) == 3) {
            if (op & 0x400) T[rd] = rn ? (T[rs] ? T[rs] | DERIVED : 0) : T[rs];
            else T[rd] = mix(T[rs], T[rn]);
        } else T[rd] = (op >> 6 & 31) || (op >> 11) ? (T[rs] ? T[rs] | DERIVED : 0) : T[rs];
        break;
    case 2: case 3: {
        unsigned r = op >> 8 & 7;
        switch (op >> 11 & 3) {
        case 0: T[r] = 0; break;
        case 1: mark(T[r], 1, FL_TEST); break;
        default: if (T[r]) T[r] |= DERIVED;
        }
        break;
    }
    case 4:
        if (op & 0x800) { T[op >> 8 & 7] = 0; break; }      /* ldr rd, [pc]: the function's literal pool */
        if (op & 0x400) {
            unsigned d = rd | (op >> 4 & 8), m = op >> 3 & 15;
            switch (op >> 8 & 3) {
            case 0: if (d == 15) jumped(T[m], R(d) + R(m)); else if (d != 13) T[d] = mix(T[d], T[m]); break;
            case 1: mark(T[d], 1, FL_TEST); mark(T[m], 1, FL_TEST); break;
            case 2: if (d == 15) jumped(T[m], R(m)); else T[d] = m == 15 ? 0 : T[m]; break;
            case 3: jumped(T[m], R(m)); break;
            }
            break;
        }
        switch (op >> 6 & 15) {
        case 8: case 10: case 11: mark(T[rd], 1, FL_TEST); mark(T[rs], 1, FL_TEST); break;
        case 9: case 15: T[rd] = T[rs] ? T[rs] | DERIVED : 0; break;
        default: T[rd] = mix(T[rd], T[rs]);
        }
        break;
    case 5: {
        uint32_t a = R(rs) + R(rn);
        static const uint8_t size[8] = { 4, 2, 1, 1, 4, 2, 1, 2 };
        unsigned k = op >> 9 & 7;
        if (k < 3) do_store(rd, a, size[k], T[rs], T[rn]);
        else do_load(rd, a, size[k], T[rs], T[rn]);
        break;
    }
    case 6: case 7: case 8: {
        unsigned size = (op >> 12) == 6 ? 4 : (op >> 12) == 7 ? 1 : 2;
        uint32_t a = R(rs) + (op >> 6 & 31) * size;
        if (op & 0x800) do_load(rd, a, size, T[rs], 0); else do_store(rd, a, size, T[rs], 0);
        break;
    }
    case 9: {
        uint32_t a = R(13) + (op & 0xFF) * 4;
        if (op & 0x800) do_load(op >> 8 & 7, a, 4, 0, 0); else do_store(op >> 8 & 7, a, 4, 0, 0);
        break;
    }
    case 10: T[op >> 8 & 7] = 0; break;
    case 11:
        if ((op & 0x0E00) == 0x0400) {
            unsigned m = (op & 0xFF) | (op & 0x100 ? 0x4000 : 0);
            block(R(13) - 4 * bits_set(m), m, 0, 0);
        } else if ((op & 0x0E00) == 0x0C00) block(R(13), (op & 0xFF) | (op & 0x100 ? 0x8000 : 0), 1, 0);
        break;
    case 12: {
        unsigned b = op >> 8 & 7;
        uint32_t o = T[b];
        block(R(b), op & 0xFF, !!(op & 0x800), o);
        if (!(op & 0x800) || !(op >> b & 1)) T[b] = o ? o | DERIVED : 0;
        break;
    }
    case 15: if (op & 0x800) T[14] = 0; break;
    }
}
static int cond_true(unsigned c) {
    unsigned f = (uint32_t)fl_cpu->cpsr.packed >> 28, n = f >> 3, z = f >> 2 & 1, cy = f >> 1 & 1, v = f & 1;
    switch (c >> 1) {
    case 0: return z != (c & 1);
    case 1: return cy != (c & 1);
    case 2: return n != (c & 1);
    case 3: return v != (c & 1);
    case 4: return (cy && !z) != (c & 1);
    case 5: return (n == v) != (c & 1);
    case 6: return (!z && n == v) != (c & 1);
    }
    return 1;
}
static uint32_t shifted(uint32_t op) {     /* register offset of a load or store */
    uint32_t v = R(op & 15);
    unsigned n = op >> 7 & 31;
    switch (op >> 5 & 3) {
    case 0: return v << n;
    case 1: return n ? v >> n : 0;
    case 2: return (uint32_t)((int32_t)v >> (n ? n : 31));
    }
    return n ? v >> n | v << (32 - n) : v;
}
static void arm(uint32_t op) {
    if (!cond_true(op >> 28)) return;
    unsigned rn = op >> 16 & 15, rd = op >> 12 & 15, rm = op & 15;
    if ((op & 0x0FFFFFF0) == 0x012FFF10) { jumped(T[rm], R(rm)); return; }
    switch (op >> 25 & 7) {
    case 0:
        if ((op & 0x90) == 0x90) {
            if (op & 0x60) {          /* halfword and signed */
                uint32_t o = op & 0x400000 ? ((op >> 4 & 0xF0) | (op & 15)) : R(rm), oo = op & 0x400000 ? 0 : T[rm];
                uint32_t a = R(rn), b = op & 0x800000 ? a + o : a - o;
                if (op & 0x1000000) a = b;
                uint32_t bo = rn == 15 ? 0 : T[rn];
                unsigned size = (op >> 5 & 3) == 2 ? 1 : 2;
                if (op & 0x100000) do_load(rd, a, size, bo, oo); else do_store(rd, a, size, bo, oo);
                if ((!(op & 0x1000000) || (op & 0x200000)) && !((op & 0x100000) && rd == rn)) T[rn] = bo ? bo | DERIVED : 0;
            } else if (op & 0x1000000) { T[rd] = 0; }     /* swp */
            else T[rn] = mix(T[rm], T[op >> 8 & 15]);     /* mul, mla: rd is in the rn place */
            return;
        }
        /* fall through */
    case 1: {
        unsigned k = op >> 21 & 15;
        int imm = op >> 25 & 1;
        if (k >= 8 && k <= 11) {
            if (!(op & 0x100000)) { if (!(op & 0x200000)) T[rd] = 0; return; }   /* mrs, msr */
            mark(T[rn], 1, FL_TEST);
            if (!imm) mark(T[rm], 1, FL_TEST);
            return;
        }
        uint32_t b = imm ? 0 : T[rm];
        if (b && (op & 0xFF0)) b |= DERIVED;
        uint32_t o = k == 13 ? b : k == 15 ? (b ? b | DERIVED : 0) : mix(rn == 15 ? 0 : T[rn], b);
        if (rd == 15) { if (k == 13 && !imm && !(op & 0xFF0)) jumped(o, R(rm)); return; }
        T[rd] = o;
        return;
    }
    case 2: case 3: {
        if ((op >> 25 & 1) && (op & 0x10)) return;
        uint32_t o = op & 0x2000000 ? shifted(op) : op & 0xFFF, oo = op & 0x2000000 ? T[rm] : 0;
        uint32_t a = R(rn), b = op & 0x800000 ? a + o : a - o;
        if (op & 0x1000000) a = b;
        unsigned size = op & 0x400000 ? 1 : 4;
        uint32_t bo = rn == 15 ? 0 : T[rn];
        if (op & 0x100000) {
            if (rn == 15) { if (rd != 15) T[rd] = 0; return; }
            if (rd == 15) {
                addressed(bo, a); if (oo) addressed(oo, a);
                uint32_t t = loaded(a & ~3u, 4, FL_READ);
                jumped(t, isrom(a) ? rom32(a - 0x08000000u) : raw32(a));
            } else do_load(rd, a, size, bo, oo);
        } else do_store(rd, a, size, bo, oo);
        if ((!(op & 0x1000000) || (op & 0x200000)) && !((op & 0x100000) && rd == rn)) T[rn] = bo ? bo | DERIVED : 0;
        return;
    }
    case 4: {
        unsigned m = op & 0xFFFF, n = bits_set(m);
        uint32_t a = R(rn), o = T[rn];
        if (op & 0x800000) { if (op & 0x1000000) a += 4; }
        else { a -= 4 * n; if (!(op & 0x1000000)) a += 4; }
        block(a, m, !!(op & 0x100000), o);
        if ((op & 0x200000) && !((op & 0x100000) && (m >> rn & 1))) T[rn] = o ? o | DERIVED : 0;
        return;
    }
    case 5: if (op & 0x1000000) T[14] = 0; return;
    }
}

static void flow_frame(struct mCore *core) {
    if (!fl_cpu) fl_cpu = core->cpu, fl_gba = core->board;
    if (!fl_on) {
        uint32_t base = fl_from ? game_counter(core, 0x020093D4) : 0;
        if (base < fl_from) { fl_run_frame(core); return; }
        fl_on = 1;
        struct ARMMemory *m = &fl_cpu->memory;
        fl_l32 = m->load32, fl_l16 = m->load16, fl_s32 = m->store32, fl_s16 = m->store16;
        m->load32 = flow_load32, m->load16 = flow_load16, m->store32 = flow_store32, m->store16 = flow_store16;
        fprintf(stderr, "flow: on at game frame %u\n", base);
    }
    struct ARMCore *cpu = fl_cpu;
    uint32_t frame = fl_gba->video.frameCounter;
    uint64_t start = mTimingGlobalTime(core->timing);
    while (fl_gba->video.frameCounter == frame && mTimingGlobalTime(core->timing) - start < 1232u * 228 + 1232) {
        while (cpu->cycles >= cpu->nextEvent) cpu->irqh.processEvents(cpu);
        if (fl_gba->video.frameCounter != frame) break;
        do {
            int t = cpu->executionMode == MODE_THUMB;
            fl_pc = (uint32_t)cpu->gprs[15] - (t ? 2 : 4);
            if (fl_pc >= 0x4000) fl_site = fl_pc;
            if (fl_pc >> 24 == 3) fl_sp_lo = (uint32_t)cpu->gprs[13]; else fl_sp_lo = (uint32_t)cpu->gprs[13] >> 24 == 3 ? (uint32_t)cpu->gprs[13] : 0x03008000;
            if (fl_pc == 0x0814E924) fl_song = (uint32_t)cpu->gprs[0] & 0xFFFF;
            if (t) thumb((uint16_t)cpu->prefetch[0]); else arm(cpu->prefetch[0]);
            ARMRun(cpu);
        } while (cpu->cycles < cpu->nextEvent);
    }
}

static struct mCore *flow_core_find(const char *path) {
    struct mCore *core = mCoreFind(path);
    if (core) fl_run_frame = core->runFrame, core->runFrame = flow_frame;
    return core;
}

int main(int argc, char **argv) {
    const char *out = NULL, *labels = NULL, *rom = NULL;
    char **rest = calloc((size_t)argc + 1, sizeof *rest);
    int n = 0;
    for (int i = 0; i < argc; i++) {
        if (!strcmp(argv[i], "--flow-out")) out = argv[++i];
        else if (!strcmp(argv[i], "--flow-labels")) labels = argv[++i];
        else if (!strcmp(argv[i], "--flow-from")) fl_from = strtoul(argv[++i], 0, 0);
        else { if (n == 1) rom = argv[i]; rest[n++] = argv[i]; }
    }
    if (!out || !labels || !rom) { fprintf(stderr, "data_flow --flow-out PREFIX --flow-labels FILE ROM ...\n"); return 2; }
    uint8_t *r = malloc(ROM_SIZE);
    FILE *f = fopen(rom, "rb");
    if (!f || fread(r, 1, ROM_SIZE, f) != ROM_SIZE) { fprintf(stderr, "cannot read %s\n", rom); return 1; }
    fclose(f);
    fl_rom = r;
    fl_bits = calloc(ROM_SIZE + 8, 4);
    fl_label = calloc(ROM_SIZE + 8, 4);
    fl_owner = calloc(ROM_SIZE + 8, 2);
    unsigned a, b, nl = 0;
    f = fopen(labels, "r");     /* sorted lines: address, end of the label's record */
    if (!f) { perror(labels); return 1; }
    while (nl < NLABEL - 1 && fscanf(f, "%x %x", &a, &b) == 2) fl_at[nl] = a - 0x08000000u, fl_end[nl++] = b - 0x08000000u;
    fclose(f);
    for (unsigned i = 0; i < nl; i++)
        for (uint32_t k = fl_at[i]; k < fl_end[i] && k < ROM_SIZE; k++) {
            fl_owner[k] = (uint16_t)(i + 1);
            if (k - fl_at[i] < 4) fl_label[k] = i + 1;
        }
    fl_time = calloc(nl + 2, sizeof *fl_time);
    fl_count = calloc(nl + 2, 1);
    char path[600];
    snprintf(path, sizeof path, "%s.ev", out);
    fl_ev = fopen(path, "w");
    if (!fl_ev) { perror(path); return 1; }
    int rc = mgba_run_main(n, rest);
    fclose(fl_ev);
    snprintf(path, sizeof path, "%s.bits", out);
    f = fopen(path, "wb");
    if (!f) { perror(path); return 1; }
    for (uint32_t i = 0; i < ROM_SIZE; i++)
        if (fl_bits[i]) { uint32_t w[2] = { i, fl_bits[i] }; fwrite(w, 4, 2, f); }
    fclose(f);
    snprintf(path, sizeof path, "%s.use", out);
    f = fopen(path, "w");
    if (!f) { perror(path); return 1; }
    for (uint32_t i = 0; i < NUSE; i++) {
        uint64_t k = fl_use[i].key;
        if (!k) continue;
        unsigned kind = (unsigned)(k >> 60), l = (unsigned)(k >> 32 & 0xFFFF) - 1;
        if (kind == 4) fprintf(f, "D %u %x %u\n", l, (uint32_t)k, fl_use[i].n);
        else fprintf(f, "U %u %x %u %u\n", l, (uint32_t)k, kind - 1, fl_use[i].n);
    }
    for (unsigned l = 1; l <= nl; l++)
        if (fl_ntime[l]) {
            fprintf(f, "T %u", l - 1);
            for (unsigned i = 0; i < fl_ntime[l]; i++) fprintf(f, " %u", fl_time[l][i]);
            fputc('\n', f);
        }
    fclose(f);
    if (fl_lost) fprintf(stderr, "flow: %lu uses lost (table full)\n", fl_lost);
    return rc;
}
