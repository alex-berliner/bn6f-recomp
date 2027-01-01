/*
 * difftest — check hand-written replacements against their lifted originals.
 *
 *   difftest [-n TRIALS] [-s SEED] [NAME...]      (default: every pair)
 *   difftest -S DIR [-m N] NAME                   (replay captured states, plus
 *                                                  N varied copies of each)
 *
 * For each trial both versions run (in forked children, 0.2 s timeout) from
 * the same randomised guest RAM and registers (out of domain when the original
 * faults, or returns elsewhere though it never unwinds, and, when the two differ, when the
 * original made a misaligned load or its own stack frame took part: stack_bound); each
 * function's inputs are seeded from its name (seed_for); all guest memory, cpu.ret, SP
 * and what the function's register contract compares must match: every r0-r12
 * it does not leave free and the flags callers read (the lifter's refined
 * contract, in difftest_pairs.h), or the function's compare= line in
 * difftest.cfg when it has one.
 *
 * With -S, the inputs are real machine states captured at the function's
 * entry in the original game (tools/mgba_run --snap), for functions whose
 * inputs are structured guest state that random data cannot exercise. A store
 * below 0x02000000 there (through a null pointer the game really had) is
 * dropped, as the GBA ignores it (cpu.h g_flat_low_stores).
 *
 *   difftest -L CAND.so -R r0,r1 [-F nz,c,v] [-S DIR | -n TRIALS] NAME
 *
 * Candidate mode (tools/convert): cand_NAME from the shared library CAND.so
 * against the lifted NAME, comparing guest memory, SP, the return target,
 * the registers given with -R and the flags given with -F (nz = N and Z),
 * unless difftest.cfg has a compare= line for NAME.
 */
#include <dlfcn.h>
#include <dirent.h>
#define _GNU_SOURCE
#include <pthread.h>
#include <signal.h>
#include <ucontext.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/resource.h>
#include <sys/time.h>
#include <sys/wait.h>
#include <unistd.h>

#include "lifted.h"
#include "lifted_originals.h"
/* Block coverage of the lifted originals (tools/blockcov): a coverage build pre-includes blockcov.h,
 * which defines these; here they do nothing. */
#ifndef COV_TRIAL_BEGIN
#define COV_TRIAL_BEGIN() ((void)0)
#define COV_LIFTED(on) ((void)0)
#define COV_TRIAL_END(name, label, t) ((void)0)
#endif   /* L_NAME, for difftest_pairs.h; only the difftest reads it */
#include "dispatch.h"
#include "hostmem.h"

/* compare_regs/compare_flags: the lifter's contract for the function (difftest_pairs.h), what is
 * compared after a call unless difftest.cfg gives the function a compare= line. returns: the
 * lifter proves the original always returns to its caller (it never unwinds past it). */
typedef struct { const char *name; GuestFn hand, lifted; u32 compare_regs; int compare_flags, returns; } Pair;
/* Optional structured input generator: fills guest RAM/registers in place. */
typedef void (*GenFn)(Cpu *in, u32 (*rnd)(void));
GenFn difftest_generator(const char *name);
int difftest_selector_outside(const char *name, const Cpu *in);
GenFn difftest_snap_mutator(const char *name);
#define PAIR(n, regs, flags, returns) { #n, n, L_##n, regs, flags, returns },
static const Pair kPairs[] = {
#include "difftest_pairs.h"
};

/* Per-function test configuration (difftest.cfg): registers to compare and
 * fixed/limited input values. */
typedef struct {
    char name[128];
    u32 compare_mask;            /* bit n = compare rn after return */
    int has_choice[13];
    u32 choices[13][16];
    int nchoices[13];
    u32 ignore_addr[4], ignore_len[4];   /* regions allowed to differ */
    int nignore;
    int hwtick;                          /* simulate a running VCOUNT/DISPSTAT */
    int compare_flags;                   /* compare flags too: 1 N/Z, 2 C, 4 V */
    int has_compare;                     /* a compare= line (else the pair's contract) */
} Cfg;
/* One entry per configured function; grows (the generated cfg lines of
 * tools/abi/gen.py can number in the thousands). */
static Cfg *g_cfg;
static int g_ncfg, g_cfg_cap;

static Cfg *new_cfg(const char *name) {
    if (g_ncfg == g_cfg_cap) {
        g_cfg_cap = g_cfg_cap ? g_cfg_cap * 2 : 256;
        g_cfg = realloc(g_cfg, (size_t)g_cfg_cap * sizeof *g_cfg);
        if (!g_cfg) { perror("difftest.cfg"); exit(2); }
    }
    Cfg *c = &g_cfg[g_ncfg++];
    memset(c, 0, sizeof *c);
    snprintf(c->name, sizeof c->name, "%s", name);
    return c;
}

/* A setting the parser cannot use is skipped, loudly (it used to be skipped
 * silently, or to write past the arrays). */
static void cfg_warn(const char *path, int lineno, const char *what, const char *tok) {
    fprintf(stderr, "%s:%d: %s, ignored: %s\n", path, lineno, what, tok);
}

/* "rN" (N 0..12) as in compare= and rN=, or -1. */
static int cfg_reg(const char *tok) {
    char *end;
    if (tok[0] != 'r' || tok[1] < '0' || tok[1] > '9') return -1;
    long n = strtol(tok + 1, &end, 10);
    return (n <= 12 && (*end == '\0' || *end == '=')) ? (int)n : -1;
}

static void load_cfg(const char *path) {
    FILE *f = fopen(path, "r");
    char line[4096];
    int lineno = 0;
    while (f && fgets(line, sizeof line, f)) {
        lineno++;
        if (!strchr(line, '\n') && !feof(f)) {     /* too long: drop the whole line */
            cfg_warn(path, lineno, "line longer than 4095 characters", "");
            int ch;
            while ((ch = fgetc(f)) != EOF && ch != '\n')
                ;
            continue;
        }
        if (line[0] == '#' || line[0] == '\n') continue;
        char *tok = strtok(line, " \t\n");
        if (!tok) continue;
        Cfg *c = new_cfg(tok);
        while ((tok = strtok(NULL, " \t\n"))) {
            if (!strncmp(tok, "compare=", 8)) {
                c->has_compare = 1;
                for (char *r = strtok(tok + 8, ","); r; r = strtok(NULL, ",")) {
                    int reg = cfg_reg(r);
                    if (reg >= 0) c->compare_mask |= 1u << reg;
                    else if (!strcmp(r, "nz")) c->compare_flags |= 1;
                    else if (!strcmp(r, "c")) c->compare_flags |= 2;
                    else if (!strcmp(r, "v")) c->compare_flags |= 4;
                    else cfg_warn(path, lineno, "compare= takes r0..r12, nz, c, v", r);
                }
                break;   /* strtok state reused; compare= must be last */
            }
            if (!strcmp(tok, "hwtick")) { c->hwtick = 1; continue; }
            if (!strncmp(tok, "ignore=", 7)) {
                char *p = tok + 7;
                u32 addr = (u32)strtoul(p, &p, 0);
                if (*p != ':') { cfg_warn(path, lineno, "ignore= wants ADDR:LEN", tok); continue; }
                if (c->nignore == (int)(sizeof c->ignore_addr / sizeof c->ignore_addr[0])) {
                    cfg_warn(path, lineno, "more than 4 ignore= regions", tok);
                    continue;
                }
                c->ignore_addr[c->nignore] = addr;
                c->ignore_len[c->nignore++] = (u32)strtoul(p + 1, NULL, 0);
                continue;
            }
            if (tok[0] == 'r' && strchr(tok, '=')) {
                int reg = cfg_reg(tok);
                if (reg < 0) { cfg_warn(path, lineno, "rN= takes r0..r12", tok); continue; }
                char *v = strchr(tok, '=') + 1;
                for (char *p = v; p && *p; ) {
                    if (c->nchoices[reg] == 16) { cfg_warn(path, lineno, "more than 16 values", tok); break; }
                    c->choices[reg][c->nchoices[reg]++] = (u32)strtoul(p, &p, 0);
                    if (*p == '|') p++; else break;
                }
                c->has_choice[reg] = c->nchoices[reg] > 0;
                continue;
            }
            cfg_warn(path, lineno, "unknown setting", tok);
        }
    }
    if (f) fclose(f);
}

static const Cfg *cfg_for(const char *name) {
    for (int i = 0; i < g_ncfg; i++)
        if (!strcmp(g_cfg[i].name, name)) return &g_cfg[i];
    return NULL;
}

static u64 g_rng, g_seed = 0x9E3779B97F4A7C15ull;
static u32 rnd(void) {
    g_rng ^= g_rng << 13; g_rng ^= g_rng >> 7; g_rng ^= g_rng << 17;
    return (u32)(g_rng >> 16);
}

/* Each function's inputs come from a stream of its own, seeded from the run's seed (-s) and its
 * name, so they do not depend on which other functions a run (or a verify shard) tests before it:
 * an install or a take-out elsewhere leaves every other function's random trials as they were. */
static void seed_for(const char *name) {
    u64 h = 0xCBF29CE484222325ull;                  /* FNV-1a */
    for (const char *c = name; *c; c++) h = (h ^ (u8)*c) * 0x100000001B3ull;
    g_rng = (g_seed ^ h) | 1;
    for (int i = 0; i < 8; i++) (void)rnd();        /* mix the seed in */
}

static u32 random_value(void) {
    switch (rnd() % 5) {
    case 0: return 0x02000000u + (rnd() % 0x40000 & ~3u);   /* EWRAM pointer */
    case 1: return 0x03000000u + (rnd() % 0x7000 & ~3u);    /* IWRAM pointer */
    case 2: return rnd() % 64;
    case 3: return (u32)(s32)(rnd() % 256 - 128);
    default: return rnd();
    }
}

#define GUEST_SP 0x03007D00u
#define STACK_SCRATCH 0x400u

/* What a call through an address (a handler from a table) is handed: the first HANDOVERS of a run. A handler may read any
 * register or flag its dispatcher left (npc action handlers branch on the Z of the `lsl` that scaled the table index), and
 * no contract of the dispatcher says so: the C has to set what the original had set. */
#define HANDOVERS 12
typedef struct { u32 addr, r[13], nz, c, v; } Handover;
typedef struct {
    Cpu cpu;
    Handover hand[HANDOVERS];
    int nhand;
    int status;          /* 0 ok, 1 crashed/timeout */
    u32 misaligned;      /* misaligned halfword/word loads the run made (cpu.h g_flat_misaligned) */
    u32 min_sp;          /* the lowest SP its memory accesses saw (cpu.h g_flat_min_sp) */
} Result;

static size_t snapshot_size(void) {
    size_t n = 0;
    for (unsigned i = 0; i < g_region_count; i++) n += g_regions[i].size;
    return n;
}
static void save_mem(u8 *buf) {
    for (unsigned i = 0; i < g_region_count; i++) {
        memcpy(buf, (void *)(uintptr_t)g_regions[i].base, g_regions[i].size);
        buf += g_regions[i].size;
    }
}
static u8 *g_access;     /* one byte per byte of the snapshot, shared with the child; NULL: nothing is noted */
static void load_mem(const u8 *buf) {
    for (unsigned i = 0; i < g_region_count; i++) {
        memcpy((void *)(uintptr_t)g_regions[i].base, buf, g_regions[i].size);
        buf += g_regions[i].size;
    }
}

static void die(int sig) {
    if (getenv("DIFFTEST_VERBOSE")) {
        char msg[128];
        int n = g_flat_bad_addr || g_flat_bad_store
                    ? snprintf(msg, sizeof msg, "[child] signal %d, guest pc-ish lr=%#x, wild %s at %#x\n", sig, cpu.r[14],
                               g_flat_bad_store ? "store" : "load", g_flat_bad_addr)
                    : snprintf(msg, sizeof msg, "[child] signal %d, guest pc-ish lr=%#x\n", sig, cpu.r[14]);
        write(2, msg, n < (int)sizeof msg ? n : (int)sizeof msg - 1);
    }
    _exit(3);
}

/* A typed C access through a null or near-null pointer in a captured call (cpu.h g_flat_low_stores): the game made
 * it, so it is carried out as the GBA does: a load gives FLAT_BIOS_WORD, a store does nothing. The host cannot
 * map page 0, so the faulting instruction runs once with its address register moved, to a page (LOW_SHADOW) that
 * holds the BIOS word, or the open-bus word for an unused high address, under the trap flag; the trap puts the register back (unless the instruction loaded it)
 * and the page as it was. */
#define LOW_SHADOW 0x10000000u
#define LOW_SIZE 0x4000u
/* gregs[] indices on i386 (sys/ucontext.h names them only with _GNU_SOURCE) */
enum { G_EDI = 4, G_ESI, G_EBP, G_ESP, G_EBX, G_EDX, G_ECX, G_EAX, G_EIP = 14, G_EFL = 16 };
#ifndef MAP_FIXED_NOREPLACE
#define MAP_FIXED_NOREPLACE 0x100000
#endif
static struct { int on, reg; u32 moved, orig; } g_low;

/* LOW_SIZE bytes of the BIOS word, then as many of the open-bus word (an address from 0x10000000 up). */
static void low_fill(void) {
    for (u32 a = 0; a < 2 * LOW_SIZE; a += 4)
        *(volatile u32 *)(uintptr_t)(LOW_SHADOW + a) = a < LOW_SIZE ? FLAT_BIOS_WORD : FLAT_OPEN_WORD;
}

static int low_access(u32 a, greg_t *g) {
#ifdef __i386__
    static const int reg_of[8] = { G_EAX, G_ECX, G_EDX, G_EBX, G_ESP, G_EBP, G_ESI, G_EDI };
    static int mapped;
    if (!g_flat_low_stores || (a >= LOW_SIZE && a - 0x02000000u < 0x0D000000u) || g_low.on) return 0;
    u32 to = LOW_SHADOW + (a < LOW_SIZE ? a : LOW_SIZE + (a & 0xFFF));
    if (!mapped) {
        if (mmap((void *)(uintptr_t)LOW_SHADOW, 2 * LOW_SIZE + 0x1000, PROT_READ | PROT_WRITE,
                 MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) == MAP_FAILED) return 0;
        mapped = 1;
        low_fill();
    }
    const u8 *p = (const u8 *)(uintptr_t)g[G_EIP];
    while (*p == 0x66 || *p == 0xF2 || *p == 0xF3 || *p == 0xF0 || *p == 0x2E || *p == 0x3E) p++;
    if (*p == 0x0F) { p++; if (*p == 0x38 || *p == 0x3A) p++; }
    else if (*p >= 0xA0 && *p <= 0xAF) return 0;       /* absolute or string forms: no register to move */
    u8 modrm = p[1], sib = p[2];
    int rm = modrm & 7, mod = modrm >> 6, r = rm;
    if (mod == 3 || (mod == 0 && rm == 5)) return 0;
    if (rm == 4) {
        r = sib & 7;
        if (r == 5 && mod == 0) {                      /* index only */
            r = (sib >> 3) & 7;
            if (r == 4 || (sib >> 6)) return 0;
        }
    }
    if (r == 4) return 0;
    g_low.on = 1; g_low.reg = reg_of[r]; g_low.orig = (u32)g[reg_of[r]]; g_low.moved = g_low.orig + (to - a);
    g[reg_of[r]] = (greg_t)g_low.moved;
    g[G_EFL] |= 0x100;
    return 1;
#else
    (void)a; (void)g;
    return 0;
#endif
}

static void low_done(int sig, siginfo_t *si, void *ctx) {
#ifdef __i386__
    greg_t *g = ((ucontext_t *)ctx)->uc_mcontext.gregs;
    (void)sig; (void)si;
    g[G_EFL] &= ~0x100;
    if (g_low.on && (u32)g[g_low.reg] == g_low.moved) g[g_low.reg] = (greg_t)g_low.orig;
    g_low.on = 0;
    low_fill();
#endif
}

/* A memory fault: with DIFFTEST_VERBOSE, say where (a store into the
 * read-only ROM is the one cause worth naming: host/memmap.c). */
static void die_fault(int sig, siginfo_t *si, void *ctx) {
    if (low_access((u32)(uintptr_t)si->si_addr, ((ucontext_t *)ctx)->uc_mcontext.gregs)) return;
    if (getenv("DIFFTEST_VERBOSE")) {
        u32 a = (u32)(uintptr_t)si->si_addr;
        char msg[128];
        int n = snprintf(msg, sizeof msg, "[child] %s at %#x, guest pc-ish lr=%#x host pc=%p\n",
                         a - 0x08000000u < 0x06000000u && si->si_code == SEGV_ACCERR ? "store into ROM"
                                                                                    : "bad access",
                         a, cpu.r[14], (void *)((ucontext_t *)ctx)->uc_mcontext.gregs[14]);
        write(2, msg, n);
    }
    (void)sig;
    _exit(3);
}

/* For functions that wait on the display: advance VCOUNT and the DISPSTAT
 * VBlank flag in the background, like the LCD would. */
static void *hw_ticker(void *arg) {
    (void)arg;
    volatile u16 *dispstat = (volatile u16 *)(uintptr_t)0x04000004u;
    volatile u16 *vcount = (volatile u16 *)(uintptr_t)0x04000006u;
    for (u32 line = 0;; line = (line + 1) % 228) {
        *vcount = (u16)line;
        *dispstat = (u16)((*dispstat & ~1u) | (line >= 160 && line < 227));
        for (u32 t = 0x04000100u; t < 0x04000110u; t += 4)       /* running timers (librfu's reset waits on one) */
            if (*(volatile u16 *)(uintptr_t)(t + 2) & 0x80) ++*(volatile u16 *)(uintptr_t)t;
        for (volatile int k = 0; k < 200; k++)
            ;
    }
    return NULL;
}

static int g_hwtick;
extern volatile u32 g_code_only;
extern void (*g_dispatch_hook)(u32 addr);
static Result *g_run;
static void note_handover(u32 addr) {
    if (g_run->nhand >= HANDOVERS) return;
    Handover *h = &g_run->hand[g_run->nhand++];
    h->addr = addr & ~1u;
    for (int r = 0; r < 13; r++) h->r[r] = cpu.r[r];
    h->nz = cpu.nz, h->c = cpu.c & 1, h->v = cpu.v & 1;
    /* a lifted jump to IWRAM asks dispatch_fast(), then dispatch(): one call */
    if (g_run->nhand > 1 && !memcmp(h, h - 1, sizeof *h)) g_run->nhand--;
}

/* Processor time a run may take. The original decides whether a call can be compared at all; once it is through, our version
 * gets much longer, so that a call that takes the original nearly its whole limit does not fail on a busy machine. */
enum { LIFTED_US = 200000, HAND_US = 1900000 };

static void run_child(GuestFn f, const Cpu *in, const u8 *mem_in, Result *res, u8 *mem_out, int limit_us) {
    if (getenv("DIFFTEST_NOFORK")) {          /* debugging: run in-process */
        load_mem(mem_in);
        cpu = *in;
        g_flat_misaligned = 0;
        g_flat_min_sp = in->r[13];
        run(f);
        res->cpu = cpu;
        res->status = 0;
        res->misaligned = g_flat_misaligned;
        res->min_sp = g_flat_min_sp;
        save_mem(mem_out);
        return;
    }
    res->nhand = 0;
    res->misaligned = 0;     /* before the fork: the child writes it, and may be done before the parent runs on */
    pid_t pid = fork();
    if (pid == 0) {
        u8 *noted = g_access;
        g_access = NULL;     /* only the function's own accesses count */
        if (!getenv("DIFFTEST_VERBOSE"))       /* out-of-domain inputs abort noisily */
            freopen("/dev/null", "w", stderr);
        struct sigaction fault = { .sa_sigaction = die_fault, .sa_flags = SA_SIGINFO };
        sigaction(SIGSEGV, &fault, NULL);
        sigaction(SIGBUS, &fault, NULL);
        struct sigaction trap = { .sa_sigaction = low_done, .sa_flags = SA_SIGINFO };
        sigaction(SIGTRAP, &trap, NULL);
        signal(SIGALRM, die);
        signal(SIGPROF, die);
        signal(SIGABRT, die);
        signal(SIGFPE, die);
        /* Functions finish in microseconds; an original still running after
         * 0.2 s (LIFTED_US) is spinning on hardware state the host model does not
         * simulate (e.g. polling VCOUNT): out of domain. With hwtick the
         * VCOUNT it polls comes from a ticker thread, which a loaded machine
         * (a parallel verify) can starve for longer: 2 s. */
        struct itimerval t = { { 0, 0 }, { g_hwtick ? 2 : limit_us / 1000000, g_hwtick ? 0 : limit_us % 1000000 } };
        /* processor time, not the clock: a large copy on a busy machine is not a hang */
        setitimer(g_hwtick ? ITIMER_REAL : ITIMER_PROF, &t, NULL);
        load_mem(mem_in);
        if (g_hwtick) {
            pthread_t th;
            pthread_create(&th, NULL, hw_ticker, NULL);
        }
        cpu = *in;
        g_flat_misaligned = 0;
        g_flat_min_sp = in->r[13];
        g_run = res;
        g_dispatch_hook = note_handover;
        g_access = noted;
        run(f);
        g_access = NULL;
        res->cpu = cpu;
        res->status = 0;
        res->misaligned = g_flat_misaligned;
        res->min_sp = g_flat_min_sp;
        save_mem(mem_out);
        _exit(0);
    }
    int st;
    waitpid(pid, &st, 0);
    if (!WIFEXITED(st) || WEXITSTATUS(st) != 0) {
        res->status = 1;
        memset(&res->cpu, 0, sizeof res->cpu);
        memcpy(mem_out, mem_in, snapshot_size());
    }
}

/* Offset of a guest address in a snapshot buffer (save_mem's layout), or (size_t)-1. */
static size_t snap_offset(u32 addr) {
    size_t off = 0;
    for (unsigned r = 0; r < g_region_count; r++) {
        if (addr - g_regions[r].base < g_regions[r].size) return off + (addr - g_regions[r].base);
        off += g_regions[r].size;
    }
    return (size_t)-1;
}

/* The queue of deferred sound calls at 0x0200A490: a count, two words, then entries of four words (r0-r3 of the caller),
 * written by sound_8000808 only. main_drainPendingRequestQueueAndForwardSoundReq_80007BE calls each entry's r3 with its
 * r0-r2 and nothing else reads an entry. These are the functions that get queued, with the arguments they read (bit n =
 * rn): what an entry holds for another argument is a leftover of the caller, so it may differ.
 * tools/test_contract_outputs.py holds the list against tools/contract_outputs.py. */
#define SOUND_QUEUE_ENTRIES 0x0200A49Cu
static const struct { u32 function, reads; } g_queued_calls[] = {
    { 0x08000822u, 3 },    /* sound_8000822 */
    { 0x0814E87Cu, 3 },    /* battle_smashFx_SetParams_814E87C */
    { 0x0814E924u, 1 },    /* m4a_SongNumStart */
    { 0x0814E9F0u, 1 },    /* sub_814E9F0 */
    { 0x0814EA58u, 0 },    /* sound_tickAllMusicPlayers_814EA58 */
    { 0x0814EAF0u, 3 },    /* sub_814EAF0 */
    { 0x0814EB1Cu, 1 },    /* sound_mplayStop */
    { 0x0814F988u, 3 },    /* object_setSmashFactor */
    { 0x0814F9ACu, 7 },    /* battle_smashApplyState */
    { 0x0814FA14u, 7 },    /* sound_setTrackBytesByMask_814FA14 */
};

/* Take the arguments that nobody reads out of the comparison of MEM with WANT (queue entries for the same function). */
static void drop_unread_queue_arguments(u8 *mem, const u8 *want) {
    size_t base = snap_offset(SOUND_QUEUE_ENTRIES);
    if (base == (size_t)-1) return;
    for (int e = 0; e < 32; e++) {
        u32 m[4], w[4];
        memcpy(m, mem + base + 16 * e, 16);
        memcpy(w, want + base + 16 * e, 16);
        if (m[3] != w[3]) continue;
        for (size_t k = 0; k < sizeof g_queued_calls / sizeof *g_queued_calls; k++)
            if ((w[3] & ~1u) == g_queued_calls[k].function)
                for (int r = 0; r < 3; r++)
                    if (!(g_queued_calls[k].reads >> r & 1)) memcpy(mem + base + 16 * e + 4 * r, &w[r], 4);
    }
}

/* The free-stack rule of the CPU oracle (tools/verify/oracle.py `explained`), for random inputs: the
 * original's own stack frames are guest memory, the port's readable frames are not, so a random
 * pointer or count that runs into the guest stack (a destination below SP with a huge count, a walk
 * that meets the pushed registers) makes the original stop on, or read, what its own pushes put
 * there. Such an input is out of the port's domain. Two ways to see one, both on the original
 * alone: an input register points into the free stack below SP (the oracle's rule as it stands), or
 * the original's run changes when only its stack moves. For the second, the original runs again
 * with its stack at the top of EWRAM (its stack arguments, the 0x100 bytes above SP, copied along),
 * where a walk through IWRAM cannot meet it (one that finds a pushed register finds it wherever the
 * frame is, so a move within IWRAM would not show it); its return target, SP change, contract
 * registers and memory must stay the same, its own frames (from the lowest SP its accesses saw up
 * to its SP) and the moved stack arguments (compared with the first run's) left out. A difference
 * means its own frame took part in the result. A random EWRAM walk that would reach the moved frame
 * runs off the end of EWRAM in the first run, which is out of domain already. */
#define STACK_ARGS 0x100u
#define MOVED_SP (0x02040000u - STACK_ARGS)
static int stack_bound(const Pair *p, const Cfg *c, const Cpu *in, const u8 *mem_in, size_t n,
                       const Result *ra, const u8 *out_a) {
    u32 sp0 = in->r[13];
    for (int r = 0; r < 13; r++)
        if (in->r[r] >= sp0 - STACK_SCRATCH && in->r[r] < sp0) return 1;
    static u8 *mem_alt, *out_alt;
    static Result *rc;
    if (!mem_alt) {
        mem_alt = malloc(n);
        out_alt = mmap(NULL, n, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
        rc = mmap(NULL, sizeof *rc, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    }
    u32 sp1 = MOVED_SP;
    size_t args0 = snap_offset(sp0), args1 = snap_offset(sp1), end0 = snap_offset(sp0 + STACK_ARGS - 1);
    if (args0 == (size_t)-1 || args1 == (size_t)-1 || end0 == (size_t)-1) return 0;
    memcpy(mem_alt, mem_in, n);
    memcpy(mem_alt + args1, mem_in + args0, STACK_ARGS);
    Cpu moved = *in;
    moved.r[13] = sp1;
    run_child(p->lifted, &moved, mem_alt, rc, out_alt, LIFTED_US);
    if (rc->status || rc->cpu.ret != ra->cpu.ret || rc->cpu.r[13] - sp1 != ra->cpu.r[13] - sp0) return 1;
    for (int r = 0; r < 13; r++)
        if ((c->compare_mask >> r & 1) && rc->cpu.r[r] != ra->cpu.r[r]) return 1;
    if (memcmp(out_alt + args1, out_a + args0, STACK_ARGS)) return 1;
    memcpy(out_alt + args1, out_a + args1, STACK_ARGS);
    const u32 frames[2][2] = { { ra->min_sp, sp0 }, { rc->min_sp, sp1 } };
    for (int f = 0; f < 2; f++) {
        u32 base = frames[f][1] & 0xFF000000u, lo = frames[f][0] < base ? base : frames[f][0];
        size_t a = snap_offset(lo), b = snap_offset(frames[f][1]);
        if (lo < frames[f][1] && a != (size_t)-1 && b != (size_t)-1) memcpy(out_alt + a, out_a + a, b - a);
    }
    if (g_hwtick) {
        size_t io = g_regions[0].size + g_regions[1].size;
        memcpy(out_alt + io, out_a + io, 8);
    }
    for (int k = 0; k < c->nignore; k++) {
        size_t off = snap_offset(c->ignore_addr[k]);
        if (off != (size_t)-1) memcpy(out_alt + off, out_a + off, c->ignore_len[k]);
    }
    drop_unread_queue_arguments(out_alt, out_a);
    return memcmp(out_alt, out_a, n) != 0;
}

static const char *g_snap_dir;
static int g_mutations = 4;
static const char *g_truth_dir;   /* -m: varied copies per snapshot (functions with a mutator) */
static void check_trial(const Pair *p, const Cfg *c, int t, const Cpu *inp, const u8 *mem_in, size_t n,
                        u8 *out_a, u8 *out_b, Result *ra, Result *rb, int *pfails, int *pcrashes,
                        const char *label);

static int cmp_str(const void *a, const void *b) { return strcmp(*(char **)a, *(char **)b); }
static int list_snaps(const char *dir, char ***out) {
    DIR *d = opendir(dir);
    int n = 0, cap = 0;
    struct dirent *e;
    while (d && (e = readdir(d))) {
        if (strncmp(e->d_name, "snap_", 5) || strstr(e->d_name, ".exit")) continue;
        if (n == cap) *out = realloc(*out, (cap = cap ? cap * 2 : 64) * sizeof **out);
        (*out)[n] = malloc(strlen(dir) + strlen(e->d_name) + 2);
        sprintf((*out)[n++], "%s/%s", dir, e->d_name);
    }
    if (d) closedir(d);
    qsort(*out, n, sizeof **out, cmp_str);
    return n;
}

/* Snapshot (tools/mgba_run --snap): "BN6S", version, r0-r15, cpsr, memory. */
static int load_snapshot(const char *path, Cpu *in, u8 *mem) {
    FILE *f = fopen(path, "rb");
    u32 hdr[19];
    if (!f || fread(hdr, sizeof hdr, 1, f) != 1 || hdr[0] != 0x53364E42u) {
        fprintf(stderr, "bad snapshot %s\n", path);
        if (f) fclose(f);
        return 0;
    }
    size_t n = snapshot_size();
    size_t got = fread(mem, 1, n, f);
    fclose(f);
    if (got != n) { fprintf(stderr, "short snapshot %s\n", path); return 0; }
    memset(in, 0, sizeof *in);
    for (int r = 0; r < 15; r++) in->r[r] = hdr[2 + r];
    u32 cpsr = hdr[18];
    u32 nf = cpsr >> 31 & 1, zf = cpsr >> 30 & 1;
    in->nz = zf ? 0 : (nf ? 0x80000000u : 1u);
    in->c = cpsr >> 29 & 1;
    in->v = cpsr >> 28 & 1;
    in->cpsr_ctl = cpsr & 0xFF;
    in->bank_sp[BANK_IRQ] = 0x03007F60u;
    in->bank_sp[BANK_SVC] = 0x03007FE0u;
    return 1;
}

static int test_pair(const Pair *p, int trials) {
    const Cfg *given = cfg_for(p->name);
    Cfg cfg;    /* the function's difftest.cfg line, comparing what its contract says unless it has compare= */
    if (given) cfg = *given;
    else memset(&cfg, 0, sizeof cfg);
    if (!cfg.has_compare) {
        cfg.compare_mask = p->compare_regs;
        cfg.compare_flags = p->compare_flags;
    }
    const Cfg *c = &cfg;
    g_hwtick = c->hwtick;
    seed_for(p->name);
    size_t n = snapshot_size();
    u8 *mem_in = malloc(n);
    u8 *out_a = mmap(NULL, n, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    u8 *out_b = mmap(NULL, n, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    Result *ra = mmap(NULL, sizeof *ra, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    Result *rb = mmap(NULL, sizeof *rb, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    int fails = 0, crashes = 0;
    if (g_snap_dir) {
        char **files = NULL;
        int nf = list_snaps(g_snap_dir, &files);
        GenFn mut = difftest_snap_mutator(p->name);
        int runs = 0;
        for (int t = 0; t < nf; t++) {
            /* the captured state as is, then g_mutations varied copies */
            for (int k = 0; k <= (mut ? g_mutations : 0); k++, runs++) {
                Cpu in;
                if (!load_snapshot(files[t], &in, mem_in)) break;
                if (k) {
                    load_mem(mem_in);
                    mut(&in, rnd);
                    save_mem(mem_in);
                }
                check_trial(p, c, t, &in, mem_in, n, out_a, out_b, ra, rb, &fails, &crashes, files[t]);
            }
        }
        printf("%-40s %s  (%d snapshots, %d runs, %d failures, %d out-of-domain)\n", p->name,
               fails ? "FAIL" : "ok  ", nf, runs, fails, crashes);
        return fails;
    }
    for (int t = 0; t < trials; t++) {
        for (size_t i = 0; i < n; i += 4) {
            u32 v = rnd();
            memcpy(mem_in + i, &v, 4);
        }
        Cpu in;
        memset(&in, 0, sizeof in);
        for (int r = 0; r < 13; r++) {
            if (c->has_choice[r])
                in.r[r] = c->choices[r][rnd() % c->nchoices[r]];
            else
                in.r[r] = random_value();
        }
        in.r[13] = GUEST_SP;
        in.r[14] = 0x0BAD0000u | (rnd() & 0xFFFE);
        in.nz = rnd(); in.c = rnd() & 1; in.v = rnd() & 1;
        in.cpsr_ctl = 0x1F;
        in.bank_sp[BANK_IRQ] = 0x03007F60u;
        GenFn gen = difftest_generator(p->name);
        if (gen) {
            load_mem(mem_in);
            gen(&in, rnd);
            save_mem(mem_in);
        }
        check_trial(p, c, t, &in, mem_in, n, out_a, out_b, ra, rb, &fails, &crashes, NULL);
    }
    printf("%-40s %s  (%d trials, %d failures, %d out-of-domain)\n", p->name,
           fails ? "FAIL" : "ok  ", trials, fails, crashes);
    return fails;
}

typedef struct { u32 entry, mask, flags; } Contract;
/* DIFFTEST_HANDLERS=FILE ("ENTRY_HEX REGMASK_HEX FLAGS" lines, FLAGS bits 1 N/Z, 2 C, 4 V): what each function reads from
 * its caller (tools/convert/farm.py writes it from the lifter's contracts). The k-th call through an address of the C is
 * compared with the original's k-th as long as both go to the same address (C that calls a handler directly, by a switch,
 * has none there), on what that handler reads. TEXT: what differs. */
static Contract *g_reads;
static int g_nreads;
static int by_entry(const void *a, const void *b) {
    u32 x = ((const Contract *)a)->entry, y = ((const Contract *)b)->entry;
    return x < y ? -1 : x > y;
}
static int handovers_differ(const Result *ra, const Result *rb, char *text, size_t size) {
    for (int k = 0; g_nreads && k < ra->nhand && k < rb->nhand; k++) {
        const Handover *a = &ra->hand[k], *b = &rb->hand[k];
        if (a->addr != b->addr) return 0;
        Contract key = { a->addr, 0, 0 }, *q = bsearch(&key, g_reads, (size_t)g_nreads, sizeof key, by_entry);
        if (!q) continue;
        for (int r = 0; r < 13; r++)
            if ((q->mask >> r & 1) && a->r[r] != b->r[r]) {
                snprintf(text, size, "call %d, to the handler %#x, which reads r%d: lifted %#x hand %#x", k + 1, a->addr, r, a->r[r], b->r[r]);
                return 1;
            }
        const char *f = (q->flags & 1) && (((s32)a->nz < 0) != ((s32)b->nz < 0) || !a->nz != !b->nz) ? "N/Z"
                      : (q->flags & 2) && a->c != b->c ? "C" : (q->flags & 4) && a->v != b->v ? "V" : NULL;
        if (f) {
            snprintf(text, size, "call %d, to the handler %#x, which reads the caller's %s: lifted N%d Z%d C%d V%d hand N%d Z%d C%d V%d", k + 1, a->addr, f,
                     (s32)a->nz < 0, !a->nz, a->c, a->v, (s32)b->nz < 0, !b->nz, b->c, b->v);
            return 1;
        }
    }
    return 0;
}

/* Silent stores: bytes the original writes although they hold that value already. C that leaves such a store out gives the same
 * memory, so the call does not show it (the collision record of 2027-01-01: half of a cleared block was not cleared, every recorded
 * call had zeros there, and 71 routes failed). The original's run notes for each byte whether its first access was a load or a store
 * (the hooks below, which the compiler calls for every access of the game's code, the callees' C included). A silent byte that is
 * stored first has no influence on the original, so the C is run once more with other values in these bytes, and must store them.
 * The other way round, a byte that the C stores first and the original never touches is a store too many (a halfword written where
 * the original writes a byte): it shows in the same run of the C, by the notes alone. */
enum { ACCESS_LOAD = 1, ACCESS_STORE = 2 };     /* a byte's first access */
static u32 g_missing_at;
static void note_access(u32 a, u32 len, u8 kind) {
    u8 *seen = g_access;
    if (!seen || a - 0x02000000u >= 0x06000000u) return;
    for (; len--; a++) {
        size_t off = snap_offset(a);
        if (off != (size_t)-1 && !seen[off]) seen[off] = kind;
    }
}
#define ACCESS_HOOKS(len) \
    void __asan_load##len##_noabort(u32 a) { note_access(a, len, ACCESS_LOAD); } \
    void __asan_store##len##_noabort(u32 a) { note_access(a, len, ACCESS_STORE); }
ACCESS_HOOKS(1) ACCESS_HOOKS(2) ACCESS_HOOKS(4) ACCESS_HOOKS(8) ACCESS_HOOKS(16)
void __asan_loadN_noabort(u32 a, u32 len) { note_access(a, len, ACCESS_LOAD); }
void __asan_storeN_noabort(u32 a, u32 len) { note_access(a, len, ACCESS_STORE); }
void __asan_handle_no_return(void) {}
/* the C library's block functions, as the game's code calls them */
void *memset(void *to, int value, size_t len) {
    if (g_access) note_access((u32)(uintptr_t)to, len, ACCESS_STORE);
    void *at = to;
    __asm__ volatile("rep stosb" : "+D"(at), "+c"(len) : "a"(value) : "memory");
    return to;
}
void *memcpy(void *to, const void *from, size_t len) {
    if (g_access) note_access((u32)(uintptr_t)from, len, ACCESS_LOAD), note_access((u32)(uintptr_t)to, len, ACCESS_STORE);
    void *at = to;
    __asm__ volatile("rep movsb" : "+D"(at), "+S"(from), "+c"(len) : : "memory");
    return to;
}

/* Whether the C stores a byte that the original does not touch (to g_missing_at), from the notes of both runs. */
static int extra_store(const Cfg *c, const u8 *seen_a, u8 *seen_b, size_t lo, size_t hi) {
    size_t ram = g_regions[0].size + g_regions[1].size;
    for (int k = 0; k < c->nignore; k++) {
        size_t off = snap_offset(c->ignore_addr[k]);
        if (off != (size_t)-1) memset(seen_b + off, 0, c->ignore_len[k]);
    }
    for (size_t i = 0; i < ram; i++)
        if (seen_b[i] == ACCESS_STORE && !seen_a[i] && (i < lo || i >= hi)) {
            g_missing_at = i < g_regions[0].size ? g_regions[0].base + i : g_regions[1].base + (i - g_regions[0].size);
            return 1;
        }
    return 0;
}

/* Whether the C leaves out a store of the original (to g_missing_at). LO to HI is the dead stack (offsets in the snapshot). */
static int missing_store(const Pair *p, const Cfg *c, const Cpu *in, const u8 *mem_in, size_t n, const u8 *out_a, size_t lo, size_t hi) {
    static u8 *mem_other, *out_other;
    static Result *res;
    if (!res) {
        mem_other = malloc(n);
        out_other = mmap(NULL, n, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
        res = mmap(NULL, sizeof *res, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    }
    size_t ram = g_regions[0].size + g_regions[1].size, silent = 0;
    memcpy(mem_other, mem_in, n);
    for (size_t i = 0; i < ram; i++)
        if (g_access[i] == ACCESS_STORE && out_a[i] == mem_in[i] && (i < lo || i >= hi)) mem_other[i] ^= 0xA5, silent++;
    for (int k = 0; k < c->nignore; k++) {
        size_t off = snap_offset(c->ignore_addr[k]);
        if (off != (size_t)-1) memcpy(mem_other + off, mem_in + off, c->ignore_len[k]);
    }
    if (!silent) return 0;
    for (int lifted = 0; lifted < 2; lifted++) {
        u8 *noted = g_access;
        g_access = NULL;
        run_child(lifted ? p->lifted : p->hand, in, mem_other, res, out_other, lifted ? LIFTED_US : HAND_US);
        g_access = noted;
        drop_unread_queue_arguments(out_other, out_a);
        size_t i = 0;
        while (i < ram && (res->status || mem_other[i] == mem_in[i] || out_other[i] == out_a[i])) i++;
        if (lifted) return i < ram || res->status ? 0 : 1;     /* the original itself did not store it this time */
        if (i == ram) return 0;
        g_missing_at = i < g_regions[0].size ? g_regions[0].base + i : g_regions[1].base + (i - g_regions[0].size);
    }
    return 0;
}

static void check_trial(const Pair *p, const Cfg *c, int t, const Cpu *inp, const u8 *mem_in, size_t n,
                        u8 *out_a, u8 *out_b, Result *ra, Result *rb, int *pfails, int *pcrashes,
                        const char *label) {
        char handed[200] = "";
        Cpu in = *inp;
        in.ret = in.r[14] & ~1u;     /* what a caller expects back (RETURN_NR leaves it) */
        int fails = *pfails;
        if (getenv("DIFFTEST_ONLY") && atoi(getenv("DIFFTEST_ONLY")) != t) return;
        COV_TRIAL_BEGIN();
        /* A captured call (label) is a state the game ran: its stores below EWRAM are dropped, as the GBA does
         * (cpu.h g_flat_low_stores); on random inputs they stay out of domain. */
        g_flat_low_stores = label != NULL;
        /* So are its jumps outside the code. A filled-in call (tools/claude_convert.py) has made-up handler addresses: one
         * where the original jumps to no code is out of domain. */
        bool filled = label && strstr(label, "/snap_fill_");
        g_code_only = label && !filled ? 0 : in.r[14] & ~1u;     /* cpu.c jump_to() */
        COV_LIFTED(1);
        static u8 *accesses, *accesses_c;
        if (label && !accesses) {
            accesses = mmap(NULL, n, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
            accesses_c = mmap(NULL, n, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
        }
        if (label) memset(accesses, 0, n), memset(accesses_c, 0, n), g_access = accesses;
        run_child(p->lifted, &in, mem_in, ra, out_a, LIFTED_US);
        g_access = NULL;
        COV_LIFTED(0);
        if (filled)
            g_code_only = 0;     /* a lifted callee may return to a C caller through a register: no ROM code there */
        g_access = label ? accesses_c : NULL;
        run_child(p->hand, &in, mem_in, rb, out_b, HAND_US);
        g_access = NULL;
        if (ra->status) { (*pcrashes)++; return; }   /* original faults: input out of domain */
        /* An original that never unwinds coming back elsewhere: the input overwrote its own stack
         * frame (e.g. a fill over its pushed LR), so it is out of domain too. */
        if (p->returns && ra->cpu.ret != in.ret) { (*pcrashes)++; return; }
        const char *why = NULL;
        /* Stack below the final SP is dead after return (callee scratch, or a
         * caller frame the function popped). */
        u32 sp0 = in.r[13];
        if (sp0 - 0x03000000u >= g_regions[1].size) { (*pcrashes)++; return; }     /* the game's stack is in IWRAM */
        u32 dead_top = ra->cpu.r[13] > sp0 ? ra->cpu.r[13] : sp0;
        if (dead_top > sp0 + 0x100) dead_top = sp0 + 0x100;
        size_t lo = g_regions[0].size + (sp0 - STACK_SCRATCH - 0x03000000u);
        size_t hi = g_regions[0].size + (dead_top - 0x03000000u);
        memcpy(out_b + lo, out_a + lo, hi - lo);
        if (g_hwtick) {
            size_t io = g_regions[0].size + g_regions[1].size;
            memcpy(out_b + io, out_a + io, 8);
            for (size_t t = io + 0x100; t < io + 0x110; t += 4) memcpy(out_b + t, out_a + t, 2);
        }
        for (int k = 0; k < c->nignore; k++) {
            size_t off = 0;
            for (unsigned r = 0; r < g_region_count; r++) {
                if (c->ignore_addr[k] - g_regions[r].base < g_regions[r].size) {
                    off += c->ignore_addr[k] - g_regions[r].base;
                    memcpy(out_b + off, out_a + off, c->ignore_len[k]);
                    break;
                }
                off += g_regions[r].size;
            }
        }
        drop_unread_queue_arguments(out_b, out_a);
        if (rb->status) why = "hand-written version crashed";
        else if (memcmp(out_a, out_b, n)) why = "guest memory differs";
        else if (ra->cpu.ret != rb->cpu.ret) why = "return target differs";
        else if (ra->cpu.r[13] != rb->cpu.r[13]) why = "SP differs";
        else {
            for (int r = 0; r < 13; r++)
                if ((c->compare_mask >> r & 1) && ra->cpu.r[r] != rb->cpu.r[r]) why = "register differs";
            if (!why && (c->compare_flags & 1) &&
                (((s32)ra->cpu.nz < 0) != ((s32)rb->cpu.nz < 0) || (ra->cpu.nz == 0) != (rb->cpu.nz == 0)))
                why = "N/Z flags differ";
            if (!why && (c->compare_flags & 2) && (ra->cpu.c & 1) != (rb->cpu.c & 1)) why = "C flag differs";
            if (!why && (c->compare_flags & 4) && (ra->cpu.v & 1) != (rb->cpu.v & 1)) why = "V flag differs";
        }
        if (!why && label && handovers_differ(ra, rb, handed, sizeof handed)) why = "a handler is called with another register or flag";
        if (!why && label && !g_hwtick) {
            g_access = accesses;
            if (missing_store(p, c, &in, mem_in, n, out_a, lo, hi)) why = "a store of the original is missing";
            g_access = NULL;
            if (!why && extra_store(c, accesses, accesses_c, lo, hi)) why = "the C stores what the original does not touch";
        }
        /* A random input on which the original made a misaligned halfword or word load (the ARM7
         * rotates the value; typed C reads the type it declares) is out of the port's domain when the
         * two differ, as on the CPU oracle (tools/verify/oracle_triage.md). Captured calls are real game
         * states, so they stay compared. */
        if (why && !label && ra->misaligned) { (*pcrashes)++; return; }
        /* A filled-in call whose made-up selector byte is past the function's jump table: the original jumps through the
         * word that follows the table, now and then to code. Random inputs get a selector the table has. */
        if (why && filled) {
            load_mem(mem_in);
            if (difftest_selector_outside(p->name, &in)) { (*pcrashes)++; return; }
        }
        if (why && !label && stack_bound(p, c, &in, mem_in, n, ra, out_a)) { (*pcrashes)++; return; }
        COV_TRIAL_END(p->name, label, t);      /* compared: what the original reached counts */
        if (why) {
            if (fails++ < 5) {
                fprintf(stderr, "  %s %s %d: %s\n    inputs:", p->name, label ? label : "trial", t, why);
                for (int r = 0; r < 13; r++) fprintf(stderr, " r%d=%#x", r, in.r[r]);
                fprintf(stderr, "\n");
                for (size_t i = 0; i < n && !strcmp(why, "guest memory differs"); i++)
                    if (out_a[i] != out_b[i]) {
                        size_t off = i;
                        unsigned k = 0;
                        while (off >= g_regions[k].size) off -= g_regions[k++].size;
                        fprintf(stderr, "    first diff at %#zx: lifted %02x hand %02x\n",
                                g_regions[k].base + off, out_a[i], out_b[i]);
                        break;
                    }
                if (strstr(why, "is missing") || strstr(why, "does not touch")) fprintf(stderr, "    at %#x, which holds that value already in this call\n", g_missing_at);
                if (handed[0]) fprintf(stderr, "    %s\n", handed);
                for (int r = 0; r < 13 && !strcmp(why, "register differs"); r++)
                    if ((c->compare_mask >> r & 1) && ra->cpu.r[r] != rb->cpu.r[r])
                        fprintf(stderr, "    r%d: lifted %#x hand %#x\n", r, ra->cpu.r[r], rb->cpu.r[r]);
            }
        }
        *pfails = fails;
}

/* -G DIR: ground truth. Each snap_NNNN.bin (a function's entry state in the
 * original game) is run through the lifted code and the result compared with
 * snap_NNNN.exit.bin (the original's state when that call returned), the
 * return target included (the entry LR, where the original returned). Memory
 * below the final SP and the IWRAM block holding the original's code copies
 * are not compared; interrupts that ran during the call show up as extra
 * differences (sound state, frame counters). */
/* ORACLE_CONTRACT=FILE ("ENTRY_HEX REGMASK_HEX FLAGS" lines, from the
 * lifter's per-function contracts): compare only the registers callers
 * rely on (not those listed as clobbered) and the flags they read
 * (FLAGS bits: 1 N/Z, 2 C, 4 V); a crash of the lifted code (an access the
 * host does not map, e.g. from a random input) is reported as out of domain.
 * ORACLE_LIFTED=1 runs the lifted original (L_NAME) of each hand-written
 * function instead, so a difference can be checked against the code the
 * conversion replaced (callees stay as they are in the port). */
static Contract *g_contracts;
static int g_ncontracts;
static Contract *read_contracts(const char *path, int *count) {
    FILE *f = fopen(path, "r");
    if (!f) return NULL;
    unsigned e, m, fl;
    int cap = 0;
    Contract *list = NULL;
    while (fscanf(f, "%x %x %x", &e, &m, &fl) == 3) {
        if (*count == cap) list = realloc(list, (cap = cap ? cap * 2 : 4096) * sizeof *list);
        list[(*count)++] = (Contract){ e, m, fl };
    }
    fclose(f);
    return list;
}
static void load_contracts(const char *path) { g_contracts = read_contracts(path, &g_ncontracts); }
static const Contract *contract_for(u32 pc) {
    for (int i = 0; i < g_ncontracts; i++)
        if (g_contracts[i].entry == (pc & ~1u)) return &g_contracts[i];
    return NULL;
}

static int ground_truth(const char *dir) {
    if (getenv("ORACLE_CONTRACT")) load_contracts(getenv("ORACLE_CONTRACT"));
    char **files = NULL;
    int nf = list_snaps(dir, &files), bad = 0;
    g_flat_low_stores = getenv("ORACLE_LOW") != NULL;     /* null object pointers answered as on a captured call */
    size_t n = snapshot_size();
    u8 *in_mem = malloc(n), *exp_mem = malloc(n);
    u8 *out = mmap(NULL, n, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    Result *res = mmap(NULL, sizeof *res, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    for (int t = 0; t < nf; t++) {
        char exit_path[1024];
        snprintf(exit_path, sizeof exit_path, "%.*s.exit.bin", (int)(strlen(files[t]) - 4), files[t]);
        Cpu in, exp;
        if (!load_snapshot(files[t], &in, in_mem) || !load_snapshot(exit_path, &exp, exp_mem)) continue;
        u32 pc;
        { FILE *f = fopen(files[t], "rb"); u32 h[19]; fread(h, sizeof h, 1, f); fclose(f); pc = h[17]; }
        GuestFn fn = dispatch_lookup(pc | ((in.cpsr_ctl & 0x20) ? 1 : 0));
        if (!fn) { printf("%s: no lifted function at %#x\n", files[t], pc); continue; }
        if (getenv("ORACLE_LIFTED"))      /* baseline: the lifted original in place of a hand-written override */
            for (unsigned i = 0; i < sizeof kPairs / sizeof kPairs[0]; i++)
                if (kPairs[i].hand == fn) { fn = kPairs[i].lifted; break; }
        COV_TRIAL_BEGIN();
        COV_LIFTED(1);
        run_child(fn, &in, in_mem, res, out, LIFTED_US);
        COV_LIFTED(0);
        const Contract *ct = contract_for(pc);
        if (res->status && ct) { printf("%s: out of domain\n", files[t] + strlen(dir) + 1); continue; }
        if (res->status) { printf("%s: lifted code crashed\n", files[t]); bad++; continue; }
        int diffs = 0, mem_diffs = 0;
        size_t off = 0;
        for (unsigned r = 0; r < g_region_count; r++) {
            for (u32 a = 0; a < g_regions[r].size; a++) {
                u32 addr = g_regions[r].base + a;
                if (addr >= 0x03005700u && addr < 0x030079D4u) continue;           /* code copies */
                if (addr >= 0x03007E00u && addr < 0x03008000u) continue;           /* IRQ/SVC stacks, BIOS */
                if (addr >= 0x04000000u && addr < 0x04000400u) {                   /* I/O: write-only regs read as open bus */
                    if (getenv("ORACLE_SHOW_IO") && out[off + a] != exp_mem[off + a])   /* debugging: report, do not fail */
                        printf("  %s: io %#x lifted %02x original %02x\n", files[t], addr, out[off + a], exp_mem[off + a]);
                    continue;
                }
                if (addr >= 0x03007900u - 0x400 && addr < exp.r[13]) continue;      /* dead stack */
                if (out[off + a] != exp_mem[off + a]) {
                    u32 b = a;
                    while (b + 1 < g_regions[r].size && out[off + b + 1] != exp_mem[off + b + 1]) b++;
                    mem_diffs++;
                    if (diffs++ < 12)
                        printf("  %s: %#x..%#x lifted %02x.. original %02x..\n", files[t] + strlen(dir) + 1,
                               addr, g_regions[r].base + b, out[off + a], exp_mem[off + a]);
                    a = b;
                }
            }
            off += g_regions[r].size;
        }
        for (int r = 0; r < 16; r++)
            if (r != 15 && (!ct || (r < 13 && (ct->mask >> r & 1))) && res->cpu.r[r] != exp.r[r] && diffs++ < 20)
                printf("  %s: r%d lifted %#x original %#x\n", files[t] + strlen(dir) + 1, r, res->cpu.r[r], exp.r[r]);
        /* The original returned to its entry LR (mgba_run writes an exit only then): the port must
         * too. Lockstep cannot see a wrong return target on a direct call (the lifted caller goes
         * on after the call either way); before 2026-10-11 the oracle did not look either. */
        if (res->cpu.ret != (in.r[14] & ~1u) && diffs++ < 20)
            printf("  %s: return target lifted %#x original %#x\n", files[t] + strlen(dir) + 1, res->cpu.ret,
                   in.r[14] & ~1u);
        if (ct) {
            int nz_bad = ((s32)res->cpu.nz < 0) != ((s32)exp.nz < 0) || (res->cpu.nz == 0) != (exp.nz == 0);
            if (((ct->flags & 1) && nz_bad) || ((ct->flags & 2) && (res->cpu.c & 1) != (exp.c & 1)) ||
                ((ct->flags & 4) && (res->cpu.v & 1) != (exp.v & 1))) {
                diffs++;
                printf("  %s: flags lifted nz=%#x c=%u v=%u original nz=%#x c=%u v=%u\n", files[t] + strlen(dir) + 1,
                       res->cpu.nz, res->cpu.c & 1, res->cpu.v & 1, exp.nz, exp.c & 1, exp.v & 1);
            }
        }
        if (diffs) bad++;
        printf("%s: %s (%d differences)\n", files[t] + strlen(dir) + 1,
               mem_diffs ? "MEM" : diffs ? "REG" : "ok", diffs);
        COV_TRIAL_END("-G", files[t] + strlen(dir) + 1, t);
    }
    printf("%d of %d calls differ from the original\n", bad, nf);
    return bad != 0;
}

int main(int argc, char **argv) {
    int trials = 200;
    const char *cand_lib = NULL, *cand_regs = "";
    int cand_flags = 0;
    int first = 1;
    for (; first < argc && argv[first][0] == '-'; first++) {
        if (!strcmp(argv[first], "-n")) trials = atoi(argv[++first]);
        else if (!strcmp(argv[first], "-s")) g_seed = strtoull(argv[++first], 0, 0);
        else if (!strcmp(argv[first], "-S")) g_snap_dir = argv[++first];
        else if (!strcmp(argv[first], "-m")) g_mutations = atoi(argv[++first]);
        else if (!strcmp(argv[first], "-G")) g_truth_dir = argv[++first];
        else if (!strcmp(argv[first], "-L")) cand_lib = argv[++first];
        else if (!strcmp(argv[first], "-R")) cand_regs = argv[++first];
        else if (!strcmp(argv[first], "-F")) {
            const char *f = argv[++first];
            cand_flags = (strstr(f, "nz") ? 1 : 0) | (strchr(f, 'c') ? 2 : 0) | (strchr(f, 'v') ? 4 : 0);
        }
    }
    struct rlimit nocore = { 0, 0 };
    setrlimit(RLIMIT_CORE, &nocore);
    host_map_memory(getenv("BN6F_ROM") ? getenv("BN6F_ROM") : "../bn6f/bn6f.gba");
    load_cfg(getenv("DIFFTEST_CFG") ? getenv("DIFFTEST_CFG") : "host/difftest.cfg");
    if (getenv("DIFFTEST_HANDLERS")) {
        g_reads = read_contracts(getenv("DIFFTEST_HANDLERS"), &g_nreads);
        qsort(g_reads, (size_t)g_nreads, sizeof *g_reads, by_entry);
    }
    if (g_truth_dir)
        return ground_truth(g_truth_dir);
    if (cand_lib) {     /* candidate mode: cand_NAME against the lifted NAME */
        if (first >= argc) { fprintf(stderr, "-L needs a function name\n"); return 2; }
        const char *name = argv[first];
        void *lib = dlopen(cand_lib, RTLD_NOW | RTLD_LOCAL);
        if (!lib) { printf("%s: cannot load candidate: %s\n", name, dlerror()); return 2; }
        char sym[160];
        snprintf(sym, sizeof sym, "cand_%s", name);
        /* the lifted original: L_NAME once NAME has a hand-written override */
        char lsym[160];
        snprintf(lsym, sizeof lsym, "L_%s", name);
        GuestFn hand = (GuestFn)dlsym(lib, sym), lifted = (GuestFn)dlsym(RTLD_DEFAULT, lsym);
        if (!lifted)
            lifted = (GuestFn)dlsym(RTLD_DEFAULT, name);
        if (!hand || !lifted) { printf("%s: missing %s\n", name, hand ? name : sym); return 2; }
        /* -R/-F take the place of the contract: a compare= line in difftest.cfg still wins */
        Pair pr = { name, hand, lifted, 0, cand_flags, 0 };
        for (unsigned i = 0; i < sizeof kPairs / sizeof kPairs[0]; i++)
            if (!strcmp(kPairs[i].name, name)) pr.returns = kPairs[i].returns;
        char regs[256];
        snprintf(regs, sizeof regs, "%s", cand_regs);
        for (char *r = strtok(regs, ","); r; r = strtok(NULL, ",")) {
            int reg = cfg_reg(r);
            if (reg >= 0) pr.compare_regs |= 1u << reg;
            else fprintf(stderr, "-R takes r0..r12, ignored: %s\n", r);
        }
        return test_pair(&pr, trials) != 0;
    }
    int fails = 0, ran = 0;
    for (unsigned i = 0; i < sizeof kPairs / sizeof kPairs[0]; i++) {
        int want = first >= argc;
        for (int a = first; a < argc; a++) want |= !strcmp(argv[a], kPairs[i].name);
        if (!want) continue;
        ran++;
        fails += test_pair(&kPairs[i], trials) != 0;
    }
    printf("%d function(s) tested, %d failing\n", ran, fails);
    return fails != 0;
}
