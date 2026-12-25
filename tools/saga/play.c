// Headless player: runs the ROM with scripted input and writes screenshots.
//   play ROM SYMFILE < script
// Script lines:
//   wait N | press KEYS [hold [gap]] | shot FILE.ppm | w8/w16/w32 ADDR|SYM[+off] VALUE | r16/r32/r8 ADDR|SYM[+off]
//   rec PREFIX COUNT STEP | walk PREFIX KEY COUNT STEP | state-save FILE | state-load FILE | sav-save FILE | log TEXT | reset | mash KEY N
#include <mgba/core/core.h>
#include <mgba/internal/arm/arm.h>
#include <mgba/core/config.h>
#include <mgba/core/log.h>
#include <mgba/core/serialize.h>
#include <mgba-util/vfs.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static struct mCore *core;
static uint32_t fb[240 * 160];
static struct { char *name; uint32_t addr; } *syms; static int nsyms;

static void nolog(struct mLogger *l, int c, enum mLogLevel lv, const char *f, va_list a) {
    if (lv & (mLOG_FATAL)) { vfprintf(stderr, f, a); fputc('\n', stderr); }
}
static struct mLogger logger = { .log = nolog };

static void loadsyms(const char *f) {
    char line[512], name[400]; uint32_t a; char t;
    FILE *h = fopen(f, "r"); if (!h) return;
    while (fgets(line, sizeof line, h)) if (sscanf(line, "%x %c %399s", &a, &t, name) == 3) {
        if (!(nsyms & 4095)) syms = realloc(syms, (nsyms + 4096) * sizeof *syms);
        syms[nsyms].name = strdup(name); syms[nsyms++].addr = a;
    }
    fclose(h);
}
static uint32_t deref(uint32_t a) { return core->busRead32(core, a); }
// "sym+4", "0x2000000", "[sym]+0x10" (pointer)
static uint32_t addr(char *s) {
    int ind = 0; uint32_t off = 0, a = 0; char *p;
    if (*s == '[') { ind = 1; s++; p = strchr(s, ']'); *p = 0; p++; if (*p == '+') off = strtoul(p + 1, 0, 0); }
    else if ((p = strchr(s, '+'))) { *p = 0; off = strtoul(p + 1, 0, 0); }
    if (*s >= '0' && *s <= '9') a = strtoul(s, 0, 0);
    else { int i; for (i = 0; i < nsyms; i++) if (!strcmp(syms[i].name, s)) { a = syms[i].addr; break; }
        if (i == nsyms) { fprintf(stderr, "no symbol %s\n", s); exit(2); } }
    return (ind ? deref(a) : a) + off;
}
static int keys(const char *s) {
    static const char *n[] = {"A","B","SELECT","START","RIGHT","LEFT","UP","DOWN","R","L"};
    int k = 0; char b[64]; strncpy(b, s, 63); b[63] = 0;
    for (char *t = strtok(b, "+"); t; t = strtok(0, "+")) for (int i = 0; i < 10; i++) if (!strcmp(t, n[i])) k |= 1 << i;
    return k;
}
static void run(int n) { while (n--) core->runFrame(core); }
static void press(const char *k, int hold, int gap) { core->setKeys(core, keys(k)); run(hold); core->setKeys(core, 0); run(gap); }

static void shot(const char *name) {
    FILE *f = fopen(name, "wb"); if (!f) return;
    fprintf(f, "P6 240 160 255\n");
    for (int i = 0; i < 240 * 160; i++) { fputc(fb[i] & 255, f); fputc(fb[i] >> 8 & 255, f); fputc(fb[i] >> 16 & 255, f); }
    fclose(f);
}
int main(int argc, char **argv) {
    char l[1024], a[300], b[300]; int n, m;
    mLogSetDefaultLogger(&logger);
    core = mCoreFind(argv[1]); core->init(core); mCoreInitConfig(core, NULL);
    core->setVideoBuffer(core, (color_t *) fb, 240);
    if (!mCoreLoadFile(core, argv[1])) return 1;
    if (argc > 2) loadsyms(argv[2]);
    struct VFile *sav = VFileMemChunk(NULL, 0);
    if (argc > 3) { static uint8_t m[1 << 18]; FILE *f = fopen(argv[3], "rb"); size_t z = fread(m, 1, sizeof m, f); fclose(f); sav = VFileMemChunk(m, z); }
    core->loadSave(core, sav);
    core->reset(core);
    while (fgets(l, sizeof l, stdin)) {
        if (sscanf(l, "wait %d", &n) == 1) run(n);
        else if (!strncmp(l, "press", 5)) { n = 4; m = 12; sscanf(l, "press %299s %d %d", a, &n, &m); press(a, n, m); }
        else if (sscanf(l, "mash %299s %d", a, &n) == 2) while (n--) press(a, 4, 8);
        else if (sscanf(l, "shot %299s", a) == 1) shot(a);
        else if (sscanf(l, "rec %200s %d %d", a, &n, &m) == 3) for (int i = 0; i < n; i++) { snprintf(b, sizeof b, "%s_%04d.ppm", a, i); shot(b); run(m); }
        else if (sscanf(l, "walk %200s %299s %d %d", a, b, &n, &m) == 4) { // holds a key and records
            char o[300]; core->setKeys(core, keys(b));
            for (int i = 0; i < n; i++) { snprintf(o, sizeof o, "%s_%04d.ppm", a, i); shot(o); run(m); }
            core->setKeys(core, 0); }
        else if (sscanf(l, "w%d %299s %299s", &n, a, b) == 3) { uint32_t p = addr(a), v = (*b >= 48 && *b <= 57) ? strtoul(b, 0, 0) : (addr(b) | 0);
            if (n == 8) core->busWrite8(core, p, v); else if (n == 16) core->busWrite16(core, p, v); else core->busWrite32(core, p, v); }
        else if (sscanf(l, "r%d %299s", &n, a) == 2) { char o[300]; strcpy(o, a); uint32_t p = addr(a);
            printf("%s = %u\n", o, n == 8 ? core->busRead8(core, p) : n == 16 ? core->busRead16(core, p) : core->busRead32(core, p)); }
        else if (!strncmp(l, "reset", 5)) core->reset(core); // keeps the cartridge save
        else if (sscanf(l, "state-save %299s", a) == 1) { struct VFile *v = VFileOpen(a, O_CREAT | O_TRUNC | O_RDWR); mCoreSaveStateNamed(core, v, SAVESTATE_ALL); v->close(v); }
        else if (sscanf(l, "state-load %299s", a) == 1) { struct VFile *v = VFileOpen(a, O_RDONLY); mCoreLoadStateNamed(core, v, SAVESTATE_ALL); v->close(v); }
        else if (sscanf(l, "sav-save %299s", a) == 1) { size_t z = sav->size(sav); uint8_t *m = malloc(z); sav->seek(sav, 0, SEEK_SET); sav->read(sav, m, z); FILE *f = fopen(a, "wb"); fwrite(m, 1, z, f); fclose(f); free(m); printf("sav %zu bytes\n", z); }
        else if (!strncmp(l, "where", 5)) { // which function is running, and who called it: for finding hangs
            struct ARMCore *cpu = core->cpu; uint32_t r[2] = {cpu->gprs[15], cpu->gprs[14]};
            for (int k = 0; k < 2; k++) { int best = -1; for (int i = 0; i < nsyms; i++) if (syms[i].addr <= r[k] && (best < 0 || syms[i].addr > syms[best].addr)) best = i;
                printf("%s %08x %s\n", k ? "  from" : "at", r[k], best < 0 ? "?" : syms[best].name); }
            printf("  stack %08x:", cpu->gprs[13]);
            for (int k = 0; k < 48; k++) { uint32_t v = core->busRead32(core, cpu->gprs[13] + 4 * k); if (v >> 24 != 8 || !(v & 1)) continue;
                int best = -1; for (int i = 0; i < nsyms; i++) if (syms[i].addr <= v && (best < 0 || syms[i].addr > syms[best].addr)) best = i;
                printf(" %s", best < 0 ? "?" : syms[best].name); }
            puts("");
        }
        else if (!strncmp(l, "log ", 4)) fputs(l + 4, stdout);
    }
    return 0;
}
