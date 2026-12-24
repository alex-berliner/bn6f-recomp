/*
 * field_flow: replays a route on the original game and records what happens to the bytes of every struct instance.
 *
 *   field_flow --flow-out PREFIX --flow-map FILE [--flow-from G] <the options of mgba_run>
 *
 * It is tools/mgba_run.c with the CPU's load and store functions wrapped: nothing in the run changes. FILE has one line
 * per struct instance: address, size and class base (instances of one struct share it), all hex.
 *
 * PREFIX.use     text: "R|W class+offset size pc count min max [same up1 down1 up down distinct]": one line per instruction that
 *                read or wrote that field (all instances together); for writes how the new value compares with the old one.
 *                pc 1 is DMA.
 * PREFIX.ticks   binary, one record per game frame (taken when the game counts its frame): u32 game frame, u32 n, then n
 *                words "byte index << 8 | new value" for the watched bytes that changed (the index counts FILE's bytes in order)
 *
 * PREFIX.blocks  text: "pc start length count": each stretch of EWRAM that one instruction wrote upwards without a gap in one frame, of
 *                8 bytes or more (a clear or a copy; pc 1 is DMA)
 *
 * tools/field_flow.py builds it, runs the routes and reads the result.
 */
#include <mgba/core/core.h>
static struct mCore *flow_core_find(const char *path);
#define main mgba_run_main
#define mCoreFind flow_core_find
#include "mgba_run.c"
#undef main
#undef mCoreFind
#include <mgba/internal/gba/memory.h>

#define MAXR 1024
#define NUSE (1u << 18)
static struct { uint32_t at, size, cls, first; } reg[MAXR];
static unsigned nreg, total;
static uint16_t *owner;                    /* per EWRAM byte: region + 1 */
static uint8_t *last;
static struct use { uint64_t key; uint32_t n, min, max, same, up1, down1, up, down, seen[8]; uint8_t nseen; } *use;
static unsigned long lost, from;
static struct GBA *gba;
static struct ARMCore *arm;
static void (*run_frame)(struct mCore *);
static FILE *ticks;
static struct ARMMemory was;
static int on;

static inline uint32_t raw32(uint32_t a) {
    if (a >> 24 == 2) return ((uint32_t *)gba->memory.wram)[(a & 0x3FFFC) >> 2];
    if (a >> 24 == 3) return ((uint32_t *)gba->memory.iwram)[(a & 0x7FFC) >> 2];
    return 0;
}
static uint32_t old_value(uint32_t a, unsigned size) {
    uint32_t w = raw32(a) >> (8 * (a & 3));
    return size == 4 ? w : size == 2 ? w & 0xFFFF : w & 0xFF;
}
static void note(uint32_t a, unsigned size, int write, uint32_t v) {
    unsigned r = owner[a & 0x3FFFF];
    if (!r) return;
    r--;
    int thumb = arm->executionMode == MODE_THUMB;
    uint32_t pc = gba->performingDMA ? 1 : (uint32_t)arm->gprs[15] - (thumb ? 4 : 8);
    uint32_t cls = reg[r].cls + (a & 0x3FFFF) - (reg[r].at & 0x3FFFF);
    if (size == 1) v &= 0xFF; else if (size == 2) v &= 0xFFFF;
    uint64_t key = (uint64_t)(cls + 1) << 40 | (uint64_t)(size | write << 3) << 32 | pc;
    uint32_t i = (uint32_t)((key * 0x9E3779B97F4A7C15ull) >> 46);
    struct use *u = NULL;
    for (unsigned t = 0; t < 512; t++, i = (i + 1) & (NUSE - 1)) {
        if (!use[i].key) use[i].key = key, use[i].min = ~0u;
        if (use[i].key == key) { u = &use[i]; break; }
    }
    if (!u) { lost++; return; }
    u->n++;
    if (v < u->min) u->min = v;
    if (v > u->max) u->max = v;
    unsigned k = 0;
    while (k < u->nseen && u->seen[k] != v) k++;
    if (k == u->nseen && k < 8) u->seen[u->nseen++] = v;
    if (write) {
        uint32_t o = old_value(a, size), d = v - o;
        if (size == 1) d &= 0xFF; else if (size == 2) d &= 0xFFFF;
        uint32_t neg = size == 1 ? 0xFF : size == 2 ? 0xFFFF : ~0u;
        if (!d) u->same++;
        else if (d == 1) u->up1++;
        else if (d == neg) u->down1++;
        else if (v > o) u->up++;
        else u->down++;
    }
}
/* stretches written by one instruction */
static struct run { uint32_t pc, start, end; } runs[64];
#define NBLOCK (1u << 18)
static struct { uint64_t key; uint32_t start, n; } blocks[NBLOCK];
static void block_done(struct run *r) {
    uint32_t len = r->end - r->start;
    if (r->pc && len >= 8) {
        uint64_t key = (uint64_t)r->pc << 32 | len;
        uint32_t i = (uint32_t)(((key ^ (uint64_t)r->start << 13) * 0x9E3779B97F4A7C15ull) >> 46);
        for (unsigned t = 0; t < 512; t++, i = (i + 1) & (NBLOCK - 1)) {
            if (!blocks[i].key) blocks[i].key = key, blocks[i].start = r->start;
            if (blocks[i].key == key && blocks[i].start == r->start) { blocks[i].n++; break; }
        }
    }
    r->pc = 0;
}
static void block_store(uint32_t a, unsigned size, uint32_t pc) {
    struct run *r = &runs[(pc >> 1) & 63];
    if (r->pc == pc && a == r->end) { r->end += size; return; }
    block_done(r);
    r->pc = pc, r->start = a, r->end = a + size;
}
static uint32_t at_pc(void) { return gba->performingDMA ? 1 : (uint32_t)arm->gprs[15] - (arm->executionMode == MODE_THUMB ? 4 : 8); }
static void tick(void) {
    for (unsigned i = 0; i < 64; i++) block_done(&runs[i]);
    uint32_t cp = raw32(0x020093D4), g = (raw32(cp) >> (8 * (cp & 2))) & 0xFFFF;
    static uint32_t out[0x40002];
    const uint8_t *m = (const uint8_t *)gba->memory.wram;
    unsigned n = 0;
    for (unsigned r = 0; r < nreg; r++) {
        const uint8_t *p = m + (reg[r].at & 0x3FFFF);
        uint8_t *q = last + reg[r].first;
        if (!memcmp(p, q, reg[r].size)) continue;
        for (unsigned i = 0; i < reg[r].size; i++)
            if (p[i] != q[i]) out[2 + n++] = (reg[r].first + i) << 8 | p[i], q[i] = p[i];
    }
    out[0] = g, out[1] = n;
    fwrite(out, 4, n + 2, ticks);
}
static inline int ew(uint32_t a) { return a >> 24 == 2; }
static uint32_t l32(struct ARMCore *c, uint32_t a, int *w) { uint32_t v = was.load32(c, a, w); if (ew(a)) note(a & ~3u, 4, 0, v); return v; }
static uint32_t l16(struct ARMCore *c, uint32_t a, int *w) { uint32_t v = was.load16(c, a, w); if (ew(a)) note(a & ~1u, 2, 0, v); return v; }
static uint32_t l8(struct ARMCore *c, uint32_t a, int *w) { uint32_t v = was.load8(c, a, w); if (ew(a)) note(a, 1, 0, v); return v; }
static void counted(uint32_t a) { if (a == raw32(0x020093D4)) tick(); }
static void s32(struct ARMCore *c, uint32_t a, int32_t v, int *w) { if (ew(a)) note(a & ~3u, 4, 1, (uint32_t)v), block_store(a & ~3u, 4, at_pc()); was.store32(c, a, v, w); counted(a); }
static void s16(struct ARMCore *c, uint32_t a, int16_t v, int *w) { if (ew(a)) note(a & ~1u, 2, 1, (uint16_t)v), block_store(a & ~1u, 2, at_pc()); was.store16(c, a, v, w); counted(a); }
static void s8(struct ARMCore *c, uint32_t a, int8_t v, int *w) { if (ew(a)) note(a, 1, 1, (uint8_t)v), block_store(a, 1, at_pc()); was.store8(c, a, v, w); }
static uint32_t lowest(uint32_t a, int mask, enum LSMDirection d) {
    uint32_t n = 4 * (uint32_t)__builtin_popcount((unsigned)mask);
    switch (d) { case LSM_IA: return a; case LSM_IB: return a + 4; case LSM_DA: return a - n + 4; default: return a - n; }
}
static uint32_t lm(struct ARMCore *c, uint32_t a, int mask, enum LSMDirection d, int *w) {
    if (ew(a)) {
        uint32_t p = lowest(a, mask, d) & ~3u;
        for (int r = 0; r < 16; r++) if (mask >> r & 1) note(p, 4, 0, raw32(p)), p += 4;
    }
    return was.loadMultiple(c, a, mask, d, w);
}
static uint32_t sm(struct ARMCore *c, uint32_t a, int mask, enum LSMDirection d, int *w) {
    if (ew(a)) {
        uint32_t p = lowest(a, mask, d) & ~3u;
        for (int r = 0; r < 16; r++) if (mask >> r & 1) note(p, 4, 1, (uint32_t)c->gprs[r]), block_store(p, 4, at_pc()), p += 4;
    }
    return was.storeMultiple(c, a, mask, d, w);
}
static void frame(struct mCore *core) {
    if (!on) {
        arm = core->cpu, gba = core->board;
        if (from && game_counter(core, 0x020093D4) < from) { run_frame(core); return; }
        on = 1;
        struct ARMMemory *m = &arm->memory;
        was = *m;
        m->load32 = l32, m->load16 = l16, m->load8 = l8, m->store32 = s32, m->store16 = s16, m->store8 = s8;
        m->loadMultiple = lm, m->storeMultiple = sm;
    }
    run_frame(core);
}
static struct mCore *flow_core_find(const char *path) {
    struct mCore *core = mCoreFind(path);
    if (core) run_frame = core->runFrame, core->runFrame = frame;
    return core;
}
int main(int argc, char **argv) {
    const char *out = NULL, *map = NULL;
    char **rest = calloc((size_t)argc + 1, sizeof *rest), path[900];
    int n = 0;
    for (int i = 0; i < argc; i++) {
        if (!strcmp(argv[i], "--flow-out")) out = argv[++i];
        else if (!strcmp(argv[i], "--flow-map")) map = argv[++i];
        else if (!strcmp(argv[i], "--flow-from")) from = strtoul(argv[++i], 0, 0);
        else rest[n++] = argv[i];
    }
    FILE *f = map ? fopen(map, "r") : NULL;
    if (!out || !f) { fprintf(stderr, "field_flow --flow-out PREFIX --flow-map FILE ROM ...\n"); return 2; }
    owner = calloc(0x40000, 2);
    use = calloc(NUSE, sizeof *use);
    while (nreg < MAXR && fscanf(f, "%x %x %x", &reg[nreg].at, &reg[nreg].size, &reg[nreg].cls) == 3) {
        reg[nreg].first = total, total += reg[nreg].size;
        for (uint32_t i = 0; i < reg[nreg].size; i++) owner[(reg[nreg].at + i) & 0x3FFFF] = (uint16_t)(nreg + 1);
        nreg++;
    }
    fclose(f);
    last = calloc(total, 1);
    snprintf(path, sizeof path, "gzip -1 > '%s.ticks.gz'", out);
    ticks = popen(path, "w");
    int rc = mgba_run_main(n, rest);
    pclose(ticks);
    snprintf(path, sizeof path, "%s.use", out);
    f = fopen(path, "w");
    if (!f) { perror(path); return 1; }
    for (uint32_t i = 0; i < NUSE; i++) {
        struct use *u = &use[i];
        if (!u->key) continue;
        unsigned k = (unsigned)(u->key >> 32) & 0xFF;
        fprintf(f, "%c %x %u %x %u %x %x", k & 8 ? 'W' : 'R', (unsigned)(u->key >> 40) - 1, k & 7, (uint32_t)u->key, u->n, u->min, u->max);
        if (k & 8) fprintf(f, " %u %u %u %u %u", u->same, u->up1, u->down1, u->up, u->down);
        else fprintf(f, " - - - - -");
        for (unsigned j = 0; j < u->nseen; j++) fprintf(f, "%c%x", j ? ',' : ' ', u->seen[j]);
        fprintf(f, "%s\n", u->nseen == 8 ? "+" : "");
    }
    fclose(f);
    snprintf(path, sizeof path, "%s.blocks", out);
    f = fopen(path, "w");
    if (!f) { perror(path); return 1; }
    for (uint32_t i = 0; i < NBLOCK; i++)
        if (blocks[i].key) fprintf(f, "%x %x %x %u\n", (uint32_t)(blocks[i].key >> 32), blocks[i].start, (uint32_t)blocks[i].key, blocks[i].n);
    fclose(f);
    if (lost) fprintf(stderr, "flow: %lu uses lost (table full)\n", lost);
    return rc;
}
