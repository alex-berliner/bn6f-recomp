/*
 * call_effects: what recorded calls of the original game did (tools/func_claims.py).
 *
 *   call_effects ROM BIOS MAXSTEPS < list of snapshots, one path per line
 *
 * Each snapshot (tools/mgba_run.c, BN6S: registers and memory where the game entered a function) is loaded into mGBA and
 * runs from its PC, interrupts off, until the function returns. One JSON object per snapshot on stdout:
 *   path, ok (it returned), steps, out (r0..r12 at the return), z n c v (flags),
 *   calls: [[address, tail, depth, [r0..r7 at the entry], [r0..r7 at its return] or null, [flags]], ...] every function
 *          entered on the way, at most MAXCALLS; a tail call is a jump to the first instruction of a function,
 *   mem: [[address, "hex bytes after"], ...] the bytes that differ from before, without the call's own stack.
 * The starts of the functions (for tail calls) come from the file FUNCTIONS in the environment: one hex address per line.
 * Build: make -C tools call_effects
 */
#include <mgba/core/core.h>
#include <mgba/core/config.h>
#include <mgba/core/log.h>
#include <mgba/internal/arm/arm.h>
#include <mgba/internal/gba/gba.h>
#include <mgba-util/vfs.h>
#include <fcntl.h>
#include <zlib.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { MAXCALLS = 400, MAXDEPTH = 64 };
static void quiet(struct mLogger *l, int c, enum mLogLevel v, const char *f, va_list a) { (void)l; (void)c; (void)v; (void)f; (void)a; }
static struct mLogger logger = { .log = quiet };

static const struct { uint32_t base, size; } rg[] = {
    { 0x02000000, 0x40000 }, { 0x03000000, 0x8000 }, { 0x04000000, 0x400 }, { 0x05000000, 0x400 },
    { 0x06000000, 0x18000 }, { 0x07000000, 0x400 }, { 0x0E000000, 0x8000 },
};
enum { MEM = 0x40000 + 0x8000 + 0x400 + 0x400 + 0x18000 + 0x400 + 0x8000 };
static uint8_t snap[76 + MEM], after[MEM];

static uint32_t *starts; static unsigned nstarts;
static int cmp(const void *a, const void *b) { uint32_t x = *(uint32_t *)a, y = *(uint32_t *)b; return x < y ? -1 : x > y; }
static int is_start(uint32_t a) { return bsearch(&a, starts, nstarts, 4, cmp) != NULL; }

static struct call { uint32_t to, ret, sp, in[8], out[8], flags; int tail, depth, done; } calls[MAXCALLS];

/* the display registers that read back what was written (DISPSTAT and VCOUNT move by themselves) */
static int readable(unsigned a) { return a < 4 || (a >= 8 && a < 0x10) || (a >= 0x48 && a < 0x4C) || (a >= 0x50 && a < 0x54); }

int main(int argc, char **argv) {
    if (argc < 4) return 2;
    unsigned long max = strtoul(argv[3], 0, 0);
    mLogSetDefaultLogger(&logger);
    FILE *fs = fopen(getenv("FUNCTIONS") ? getenv("FUNCTIONS") : "", "r");
    starts = malloc(4 * 65536);
    while (fs && nstarts < 65536 && fscanf(fs, "%x", &starts[nstarts]) == 1) nstarts++;
    qsort(starts, nstarts, 4, cmp);
    struct mCore *core = mCoreFind(argv[1]);
    if (!core || !core->init(core)) return 2;
    mCoreInitConfig(core, NULL);
    static uint32_t video[256 * 256];
    core->setVideoBuffer(core, (void *)video, 256);
    if (!mCoreLoadFile(core, argv[1])) return 2;
    struct VFile *bios = VFileOpen(argv[2], O_RDONLY);
    if (bios) core->loadBIOS(core, bios, 0);
    struct ARMCore *cpu = core->cpu;
    char path[700];
    while (fgets(path, sizeof path, stdin)) {
        path[strcspn(path, "\n")] = 0;
        gzFile f = gzopen(path, "rb");                    /* plain files too */
        if (!f || gzread(f, snap, sizeof snap) != (int)sizeof snap) { if (f) gzclose(f); printf("{\"path\": \"%s\", \"ok\": 0, \"why\": \"unreadable\"}\n", path); continue; }
        gzclose(f);
        uint32_t *hdr = (uint32_t *)snap;
        core->reset(core);
        uint8_t *p = snap + 76;
        for (unsigned r = 0; r < sizeof rg / sizeof rg[0]; r++)
            for (uint32_t a = 0; a < rg[r].size; a += 4, p += 4) {
                uint32_t w; memcpy(&w, p, 4);
                if (rg[r].base == 0x04000000) {          /* as mgba_run --call-snaps: only the display registers */
                    if (a < 0x58) { core->busWrite16(core, rg[r].base + a, (uint16_t)w); core->busWrite16(core, rg[r].base + a + 2, (uint16_t)(w >> 16)); }
                } else if (rg[r].base == 0x0E000000) for (int b = 0; b < 4; b++) core->busWrite8(core, rg[r].base + a + b, (uint8_t)(w >> (8 * b)));
                else core->busWrite32(core, rg[r].base + a, w);
            }
        uint16_t ki; memcpy(&ki, snap + 76 + 0x48130, 2);
        core->setKeys(core, ~ki & 0x3FF);
        core->busWrite16(core, 0x04000208, 0); core->busWrite16(core, 0x04000200, 0);
        /* the display registers as they read back now: what the call changes is measured against this */
        for (unsigned a = 0; a < 0x400; a += 2) { uint16_t w = readable(a) ? core->busRead16(core, 0x04000000 + a) : 0; memcpy(snap + 76 + 0x48000 + a, &w, 2); }
        static const struct { int32_t mode, sp; } banks[] = { { 0x93, 0x03007FE0 }, { 0x92, 0x03007F60 } };
        for (int b = 0; b < 2; b++) { int32_t m = banks[b].mode, v = banks[b].sp; core->writeRegister(core, "cpsr", &m); core->writeRegister(core, "sp", &v); }
        int32_t cpsr = (int32_t)(hdr[18] | 0x80), pcv = (int32_t)hdr[17];
        core->writeRegister(core, "cpsr", &cpsr);
        for (int r = 0; r < 15; r++) { char rn[8]; snprintf(rn, sizeof rn, "r%d", r); int32_t v = (int32_t)hdr[2 + r]; core->writeRegister(core, rn, &v); }
        core->writeRegister(core, "pc", &pcv);
        uint32_t lr = hdr[16] & ~1u, sp0 = hdr[15], low = sp0;
        int ncalls = 0, open[MAXDEPTH], depth = 0; unsigned long n; int ok = 0;
        for (n = 0; n < max; n++) {
            uint32_t thumb = cpu->cpsr.t, size = thumb ? 2 : 4, pc = (uint32_t)cpu->gprs[15] - size, sp = (uint32_t)cpu->gprs[13];
            int sys = (cpu->cpsr.packed & 0x1F) == 0x1F;
            if (sys && sp < low && sp >= 0x03000000) low = sp;
            while (depth && pc == calls[open[depth - 1]].ret && sp == calls[open[depth - 1]].sp) {      /* returns */
                struct call *c = &calls[open[--depth]];
                for (int r = 0; r < 8; r++) c->out[r] = (uint32_t)cpu->gprs[r];
                c->flags = (uint32_t)cpu->cpsr.packed >> 28; c->done = 1;
            }
            if (pc == lr && sp == sp0) { ok = 1; break; }
            uint32_t region = pc >> 24;
            if (!(pc < 0x4000 || region == 2 || region == 3 || (region >= 8 && region <= 0xD))) break;
            uint32_t op = thumb ? core->busRead16(core, pc) : core->busRead32(core, pc);
            unsigned swi = thumb ? ((op & 0xFF00) == 0xDF00 ? op & 0xFF : ~0u) : (op & 0x0F000000) == 0x0F000000 ? (op >> 16) & 0xFF : ~0u;
            if (swi >= 2 && swi <= 5) break;              /* Halt and the waits never wake with interrupts off */
            core->step(core);
            uint32_t t2 = cpu->cpsr.t, to = (uint32_t)cpu->gprs[15] - (t2 ? 2 : 4), lr2 = (uint32_t)cpu->gprs[14] & ~1u;
            if (to == pc + size || swi != ~0u || to < 0x4000) continue;
            int call = lr2 == pc + size, tail = !call && is_start(to) && to != lr2 && !(to >= pc - 0x100 && to < pc);
            if (tail && depth && to == calls[open[depth - 1]].ret) tail = 0;
            if ((call || tail) && ncalls < MAXCALLS) {
                struct call *c = &calls[ncalls];
                memset(c, 0, sizeof *c);
                c->to = to; c->tail = tail; c->depth = depth; c->sp = (uint32_t)cpu->gprs[13];
                c->ret = lr2;
                for (int r = 0; r < 8; r++) c->in[r] = (uint32_t)cpu->gprs[r];
                if (depth < MAXDEPTH && !(tail && depth == 0 && lr2 == lr)) open[depth++] = ncalls;
                ncalls++;
            }
        }
        uint32_t out[16]; for (int r = 0; r < 16; r++) out[r] = (uint32_t)cpu->gprs[r];
        uint32_t fl = (uint32_t)cpu->cpsr.packed;
        printf("{\"path\": \"%s\", \"ok\": %d, \"steps\": %lu, \"out\": [", path, ok, n);
        for (int r = 0; r < 13; r++) printf("%s%u", r ? "," : "", out[r]);
        printf("], \"flags\": %u, \"calls\": [", fl >> 28);
        for (int k = 0; k < ncalls; k++) {
            struct call *c = &calls[k];
            int last = !c->done && c->tail && ok;             /* a tail call from the function itself returns with it */
            printf("%s[%u,%d,%d,[", k ? "," : "", c->to, c->tail, c->depth);
            for (int r = 0; r < 8; r++) printf("%s%u", r ? "," : "", c->in[r]);
            printf("],");
            if (c->done || last) { printf("["); for (int r = 0; r < 8; r++) printf("%s%u", r ? "," : "", last ? out[r] : c->out[r]); printf("],%u]", last ? fl >> 28 : c->flags); }
            else printf("null,0]");
        }
        printf("], \"mem\": [");
        if (ok) {
            uint32_t at = 0; int first = 1;
            for (unsigned r = 0; r < sizeof rg / sizeof rg[0]; at += rg[r].size, r++) {
                for (uint32_t a = 0; a < rg[r].size; a += 4) {
                    uint32_t w = 0;
                    if (rg[r].base == 0x04000000) { for (int b = 0; b < 4; b += 2) if (readable(a + b)) w |= (uint32_t)core->busRead16(core, rg[r].base + a + b) << (8 * b); }
                    else if (rg[r].base == 0x0E000000) for (int b = 0; b < 4; b++) w |= (uint32_t)core->busRead8(core, rg[r].base + a + b) << (8 * b);
                    else w = core->busRead32(core, rg[r].base + a);
                    memcpy(after + at + a, &w, 4);
                }
                uint8_t *x = snap + 76 + at, *y = after + at;
                for (uint32_t a = 0; a < rg[r].size; a++) {
                    uint32_t ad = rg[r].base + a;
                    if (x[a] == y[a] || (ad >= low - 64 && ad < sp0) || (ad >= 0x03007F00 && ad < 0x03008000 && ad >= sp0)) continue;
                    printf("%s[%u,\"", first ? "" : ",", ad); first = 0;
                    for (; a < rg[r].size && x[a] != y[a] && !(rg[r].base + a >= low - 64 && rg[r].base + a < sp0); a++) printf("%02x", y[a]);
                    printf("\"]");
                }
            }
        }
        printf("]}\n");
        fflush(stdout);
    }
    core->deinit(core);
    return 0;
}
