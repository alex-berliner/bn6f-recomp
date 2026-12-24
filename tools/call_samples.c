/*
 * call_samples: replays a route on the original game and picks calls of its functions that took different ways through the
 * function's own code (tools/func_claims.py record).
 *
 *   call_samples --cs-funcs FILE [--cs-from G] --cs-paths OUT <the options of mgba_run>       first pass
 *   call_samples --cs-funcs FILE [--cs-from G] --cs-take LIST DIR <the options of mgba_run>   second pass
 *
 * It is tools/mgba_run.c with the frame run instruction by instruction: nothing in the run changes, so the n-th call of a function
 * is the same call in both passes. FILE has one line per function: first address, end (hex, sorted).
 * First pass, OUT: "function way n [n2]": for every way (the set of jumps taken in the function itself, between its entry and its
 * return) the first two calls that took it, at most MAXWAYS ways per function; n counts the function's calls from G on.
 * Second pass, LIST: "function n" lines (sorted); the state at each of these calls goes to DIR/ADDRESS_N.bin.gz (BN6S, as
 * mgba_run --snap-funcs). It stops when it has them all.
 */
#include <mgba/core/core.h>
#include <zlib.h>
static struct mCore *cs_core_find(const char *path);
#define main mgba_run_main
#define mCoreFind cs_core_find
#include "mgba_run.c"
#undef main
#undef mCoreFind

enum { MAXWAYS = 24, MAXF = 32768, DEEP = 256 };
static struct { uint32_t start, end, calls; uint16_t ways; uint32_t next, stop; } fn[MAXF];
static unsigned nfn;
static uint16_t rom_at[0x400000], iw_at[0x4000];          /* halfword -> function + 1, at its first instruction */
#define NWAY (1u << 20)
static struct way { uint64_t hash; uint32_t f, n1, n2; } *ways;
static struct { uint32_t f, n; } *want;
static unsigned nwant, taken;
static const char *paths_out, *take_dir;
static unsigned long from;
static struct GBA *gba;
static struct ARMCore *arm;
static void (*run_frame)(struct mCore *);
static struct frame_ { unsigned f; uint32_t lr, sp, mode, n; uint64_t hash; } st[DEEP];
static int depth, on;

static inline unsigned at(uint32_t a) {
    if (a >> 24 == 8) return rom_at[(a & 0x7FFFFF) >> 1];
    if (a >> 24 == 3) return iw_at[(a & 0x7FFF) >> 1];
    return 0;
}
static void finish(struct frame_ *t) {
    if (!paths_out) return;
    uint32_t i = (uint32_t)(((t->hash ^ (uint64_t)t->f << 40) * 0x9E3779B97F4A7C15ull) >> 44);
    for (unsigned k = 0; k < 4096; k++, i = (i + 1) & (NWAY - 1)) {
        struct way *w = &ways[i];
        if (!w->n1) {
            if (fn[t->f].ways >= MAXWAYS) return;
            fn[t->f].ways++;
            w->hash = t->hash, w->f = t->f, w->n1 = t->n;
            return;
        }
        if (w->f == t->f && w->hash == t->hash) { if (!w->n2) w->n2 = t->n; return; }
    }
}
static void save(struct mCore *core, uint32_t pc, unsigned f, uint32_t n) {
    char name[64], raw[800], gz[800];
    snprintf(name, sizeof name, "%08x_%u", fn[f].start, n);
    save_snapshot_named(core, take_dir, name, pc, (uint32_t)arm->cpsr.packed);
    snprintf(raw, sizeof raw, "%s/snap_%s.bin", take_dir, name);
    snprintf(gz, sizeof gz, "%s/%s.bin.gz", take_dir, name);
    FILE *in = fopen(raw, "rb");
    gzFile out = gzopen(gz, "wb1");
    static char buf[1 << 19];
    size_t k = in ? fread(buf, 1, sizeof buf, in) : 0;
    if (out) gzwrite(out, buf, (unsigned)k), gzclose(out);
    if (in) fclose(in);
    remove(raw);
    if (++taken == nwant) { fprintf(stderr, "samples: %u\n", taken); _exit(0); }
}
static void jumped(struct mCore *core, uint32_t prev, uint32_t size, uint32_t pc) {
    uint32_t mode = (uint32_t)arm->cpsr.packed & 0x1F, sp = (uint32_t)arm->gprs[13], lr = (uint32_t)arm->gprs[14] & ~1u;
    if (depth && st[depth - 1].mode == mode) {
        struct frame_ *t = &st[depth - 1];
        if (prev >= fn[t->f].start && prev < fn[t->f].end && pc != t->lr) {
            uint64_t h = ((uint64_t)prev << 32 | pc) * 0x9E3779B97F4A7C15ull;
            t->hash |= 1ull << (h >> 58) | 1ull << (h >> 52 & 63);
        }
        while (depth && st[depth - 1].mode == mode && (sp > st[depth - 1].sp || (sp == st[depth - 1].sp && pc == st[depth - 1].lr))) {
            if (sp == st[depth - 1].sp) finish(&st[depth - 1]);
            depth--;
        }
    }
    unsigned f = at(pc);
    if (!f--) return;
    int call = lr == prev + size;
    if (!call && prev >= fn[f].start && prev < fn[f].end) return;             /* a loop back to its own first instruction */
    if (!call && depth && pc == st[depth - 1].lr) return;
    uint32_t n = ++fn[f].calls;
    if (take_dir) {
        while (fn[f].next < fn[f].stop && want[fn[f].next].n < n) fn[f].next++;
        if (fn[f].next < fn[f].stop && want[fn[f].next].n == n) { fn[f].next++; save(core, pc, f, n); }
        return;
    }
    if (depth == DEEP) { memmove(st, st + 1, sizeof st - sizeof *st); depth--; }
    st[depth++] = (struct frame_){ f, lr, sp, mode, n, 0 };
}
static void frame(struct mCore *core) {
    if (!on) {
        arm = core->cpu, gba = core->board;
        gba->video.frameskip = 0x7FFFFFFF, gba->video.frameskipCounter = 0x7FFFFFFF;      /* nobody looks: no drawing */
        if (from && game_counter(core, 0x020093D4) < from) { run_frame(core); return; }
        on = 1;
    }
    int32_t f = gba->video.frameCounter;
    do {
        uint32_t size = arm->executionMode == MODE_THUMB ? 2 : 4, prev = (uint32_t)arm->gprs[15] - size;
        ARMRun(arm);
        uint32_t pc = (uint32_t)arm->gprs[15] - (arm->executionMode == MODE_THUMB ? 2 : 4);
        if (pc != prev + size && pc != prev) jumped(core, prev, size, pc);
    } while (gba->video.frameCounter == f);
}
static struct mCore *cs_core_find(const char *path) {
    struct mCore *core = mCoreFind(path);
    if (core) run_frame = core->runFrame, core->runFrame = frame;
    return core;
}
int main(int argc, char **argv) {
    const char *funcs = NULL, *take = NULL;
    char **rest = calloc((size_t)argc + 1, sizeof *rest);
    int n = 0;
    for (int i = 0; i < argc; i++) {
        if (!strcmp(argv[i], "--cs-funcs")) funcs = argv[++i];
        else if (!strcmp(argv[i], "--cs-from")) from = strtoul(argv[++i], 0, 0);
        else if (!strcmp(argv[i], "--cs-paths")) paths_out = argv[++i];
        else if (!strcmp(argv[i], "--cs-take")) take = argv[++i], take_dir = argv[++i];
        else rest[n++] = argv[i];
    }
    FILE *f = funcs ? fopen(funcs, "r") : NULL;
    if (!f || (!take && !paths_out)) { fprintf(stderr, "call_samples --cs-funcs FILE --cs-paths OUT | --cs-take LIST DIR ROM ...\n"); return 2; }
    while (nfn < MAXF && fscanf(f, "%x %x", &fn[nfn].start, &fn[nfn].end) == 2) {
        uint32_t a = fn[nfn++].start;
        if (a >> 24 == 8) rom_at[(a & 0x7FFFFF) >> 1] = (uint16_t)nfn;
        else if (a >> 24 == 3) iw_at[(a & 0x7FFF) >> 1] = (uint16_t)nfn;
    }
    fclose(f);
    ways = calloc(NWAY, sizeof *ways);
    if (take) {
        want = calloc(1u << 20, sizeof *want);
        f = fopen(take, "r");
        uint32_t a, k;
        while (f && nwant < 1u << 20 && fscanf(f, "%x %u", &a, &k) == 2) {
            unsigned i = at(a);
            if (!i--) continue;
            if (!fn[i].stop) fn[i].next = nwant;
            want[nwant].f = i, want[nwant++].n = k, fn[i].stop = nwant;
        }
        if (f) fclose(f);
        if (!nwant) return 0;
    }
    int rc = mgba_run_main(n, rest);
    if (take) { fprintf(stderr, "samples: %u of %u\n", taken, nwant); return rc; }
    f = fopen(paths_out, "w");
    if (!f) { perror(paths_out); return 1; }
    for (uint32_t i = 0; i < NWAY; i++)
        if (ways[i].n1) fprintf(f, "%x %llx %u %u\n", fn[ways[i].f].start, (unsigned long long)ways[i].hash, ways[i].n1, ways[i].n2);
    return fclose(f) ? 1 : rc;
}
