// Runs every script of every map in the headless emulator and reports the ones that stop the game.
//   sweep ROM SYMFILE JOBS [all] [MAPGROUP.MAPNUM | GROUP-GROUP] > report
//   sweep ROM SYMFILE JOBS tales LIST > report   plays every scene of the story when its moment comes (LIST: tales.txt, written by regions.py)
//   sweep ROM SYMFILE JOBS cross LIST > report   walks over every border and through every door listed by crossings.py, and back
// For each object, sign and trigger: warps next to it, runs its script twice (answering A, then B) and
// watches for the engine's crash screen, a CPU lost outside the game, a reboot, or a script that never ends.
// SWEEP_MAX=9000 gives the long scenes more frames. "all" starts from a save with every badge, so that the later branches run too.
#include <mgba/core/core.h>
#include <mgba/internal/arm/arm.h>
#include <mgba/internal/gba/gba.h>
#include <mgba/core/config.h>
#include <mgba/core/log.h>
#include <mgba/core/serialize.h>
#include <mgba-util/vfs.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

static struct mCore *core;
static uint32_t fb[240 * 160];
static struct { char *name; uint32_t addr; char t; } *syms; static int nsyms;
static struct VFile *base;
static uint32_t scratch, crashA, crashB, cb2ow, gMain_, sb1, lock, ctxStatus, testScript, lastTalked, selected, objs, stopOnAssert, mainFunc, choosing, won, outcome;
static int crashes;

static void nolog(struct mLogger *l, int c, enum mLogLevel lv, const char *f, va_list a) { if (lv & mLOG_FATAL) crashes = 2; }
static struct mLogger logger = { .log = nolog };
static void loadsyms(const char *f) {
    char line[512], name[400]; uint32_t a; char t; FILE *h = fopen(f, "r");
    while (fgets(line, sizeof line, h)) if (sscanf(line, "%x %c %399s", &a, &t, name) == 3) {
        if (!(nsyms & 4095)) syms = realloc(syms, (nsyms + 4096) * sizeof *syms);
        syms[nsyms].name = strdup(name); syms[nsyms].t = t; syms[nsyms++].addr = a;
    }
    fclose(h);
}
static uint32_t sym(const char *s) { for (int i = 0; i < nsyms; i++) if (!strcmp(syms[i].name, s)) return syms[i].addr; fprintf(stderr, "no symbol %s\n", s); exit(2); }
static const char *nameof(uint32_t a) { int b = -1; for (int i = 0; i < nsyms; i++) if (syms[i].addr <= a && syms[i].addr >> 24 == 8 && syms[i].name[0] != '$' && (b < 0 || syms[i].addr > syms[b].addr)) b = i; return b < 0 ? "?" : syms[b].name; }
// Layouts of the structs read here (this toolchain packs CoordEvent, BgEvent... like the ROM)
enum { OESIZE = 36, OELOCAL = 8, CESIZE = 16, CESCRIPT = 12, BGSIZE = 12, BGU = 8, NGROUPS = 85, SBFLAGS = 4692, SBVARS = 5312 };
#define R8(a) core->busRead8(core, a)
#define R16(a) core->busRead16(core, a)
#define R32(a) core->busRead32(core, a)

static int crashed(void) { // the crash screen waits for START inside CrashScreen, or in a helper called from it
    if (crashes) return crashes;
    struct ARMCore *cpu = core->cpu; uint32_t pc = cpu->gprs[15], lr = cpu->gprs[14] & ~1;
    if ((pc >= crashA && pc < crashB) || (lr >= crashA && lr < crashB)) return 1;
    int seg = pc >> 24; if (seg != 0 && seg != 2 && seg != 3 && (seg < 8 || seg > 13)) return 3;
    return 0;
}
static void crashText(char *o) {
    static const char g[] = " _.:/ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    core->setKeys(core, 0); for (int i = 0; i < 4; i++) core->runFrame(core);
    for (int y = 0; y < 18; y++) { int any = 0; for (int x = 0; x < 30; x++) { int t = (R16(0x06000000 + (x + y * 32) * 2) & 1023) - 40; if (t > 0 && t < 41) { *o++ = g[t]; any = 1; } else if (any && o[-1] != ' ') *o++ = ' '; } }
    *o = 0;
}
static int frame(int k) { core->setKeys(core, k); core->runFrame(core); return crashed(); }
static int overworld(void) { return (R32(gMain_ + 4) & ~1) == cb2ow; }
static int idle(void) { return overworld() && !R8(lock) && R8(ctxStatus) == 2 && !R32(testScript); }
static void start(uint32_t script) { core->busWrite32(core, testScript, script); }
static void load(void) { crashes = 0; base->seek(base, 0, SEEK_SET); mCoreLoadStateNamed(core, base, SAVESTATE_ALL); }
static char missing[200]; // an actor that is not on stage: normal when a scene runs out of its moment, so the scene goes on
static int check(int c) {
    char t[700]; if (c != 1) return c;
  for (int n = 0; n < 40; n++) {
    crashText(t); char *p = strstr(t, "LOCAL ID"); if (!p || !strstr(t, "NO OBJECT FOUND")) return c;
    if (!*missing) sprintf(missing, "%.12s", p);
    core->setKeys(core, 8); for (int i = 0; i < 4; i++) core->runFrame(core); core->setKeys(core, 0); for (int i = 0; i < 4; i++) core->runFrame(core);
    if ((c = crashed()) != 1) return c;
  }
    return 1;
}
static int ran, battles, fight; // fight: play the battles to the end, for what the script does afterwards
static int settle(int max, int key) { // 0 idle, >0 crash, -1 never ended, -2 left in a battle
    int quiet = 0, rounds = 0, was = 0;
    for (int i = 0, t = 0; i < max; t++) {
        int c = frame(key && !quiet && t % 10 < 4 ? key : 0); if (c && (c = check(c))) return c;
        int in = !overworld() && R8(gMain_ + 0x439) & 2;
        if (in && !was) battles++;
        was = in;
        if (in && !fight) { for (i = 0; i < 240; i++) if ((c = frame(0))) return c; return -2; }
        if (in) {
            if (++rounds > 9000) return -3;
            if (rounds > 700 && (R32(mainFunc) & ~1) == choosing) { core->busWrite8(core, outcome, 1); core->busWrite32(core, mainFunc, won | 1); } // no time to fight for real
        } else i++;
        quiet = idle() ? quiet + 1 : 0; if (quiet > 12) return 0;
    }
    return -1;
}
static void poke(uint32_t a, const uint8_t *b, int n) { for (int i = 0; i < n; i++) core->rawWrite8(core, a + i, -1, b[i]); }
static uint32_t tplFlags[64]; static int nFlags; static uint16_t setVar, setVal; // the state in which the event exists
static int warp(int g, int m, int x, int y) {
    uint8_t s[] = {0x39, g, m, 255, x, x >> 8, y, y >> 8, 0x27, 2}; load();
    for (int i = 0; i < nFlags; i++) { uint32_t f = tplFlags[i]; if (f && f < 0x4000) { uint32_t a = R32(sb1) + SBFLAGS + f / 8; core->busWrite8(core, a, R8(a) & ~(1 << f % 8)); } }
    if (setVar >= 0x4000 && setVar < 0x5000) core->busWrite16(core, R32(sb1) + SBVARS + (setVar - 0x4000) * 2, setVal);
    core->busWrite8(core, stopOnAssert, 1);
    poke(scratch, s, sizeof s); start(scratch);
    for (int i = 0; i < 500; i++) { int c = check(frame(0)); if (c) return c; uint32_t p = R32(sb1); if (i > 20 && overworld() && R8(p + 4) == g && R8(p + 5) == m) return settle(1500, 1); }
    return -1;
}
static void report(int g, int m, const char *kind, int id, uint32_t script, const char *ans, int r) {
    char t[700] = ""; if (r == 1) crashText(t); struct ARMCore *cpu = core->cpu;
    if (r == 2 || r == 3) sprintf(t, "pc %08x lr %08x", cpu->gprs[15], cpu->gprs[14]);
    printf("%s %d.%d %s %d %s [%s] %s\n", r > 0 ? "CRASH" : "STUCK", g, m, kind, id, script ? nameof(script) : "-", ans, t); fflush(stdout);
}
static void script(int g, int m, const char *kind, int id, int x, int y, uint32_t s) {
    int stuck = 0; *missing = 0;
    for (int b = 0; b < 2; b++) {
        int r = warp(g, m, x, y);
        if (r) { if (r != -2) report(g, m, "enter", id, s, "A", r); return; } // battles right at the door count as fine
        if (*kind == 'o') { int here = 0; core->busWrite16(core, lastTalked, id); for (int i = 0; i < 16; i++) { uint32_t o = objs + i * OESIZE; if (R8(o) & 1 && R8(o + OELOCAL) == id) { core->busWrite8(core, selected, i); here = 1; } }
            if (!here) { printf("ABSENT %d.%d object %d %s\n", g, m, id, nameof(s)); return; } }
        start(s); fight = !b; r = settle(getenv("SWEEP_MAX") ? atoi(getenv("SWEEP_MAX")) : 2400, b ? 2 : 1); fight = 0; ran++;
        if (r > 0) { report(g, m, kind, id, s, b ? "B" : "A", r); if (b == 0) continue; }
        if (r == -3) printf("LONG %d.%d %s %d %s: the battle did not end\n", g, m, kind, id, nameof(s));
        if (r == -1) stuck++;
    }
    if (*missing) printf("MISSING %d.%d %s %d %s %s\n", g, m, kind, id, nameof(s), missing);
    if (stuck == 2) report(g, m, kind, id, s, "A+B", -1);
}

// Holds a direction until the player is on another map. 0 there, 1 still here, -2 a battle began
static int leave(int key) {
    uint32_t p = R32(sb1); int g = R8(p + 4), m = R8(p + 5);
    for (int i = 0; i < 260; i++) {
        int c = frame(key); if (c) return 10 + c;
        if (!overworld() && R8(gMain_ + 0x439) & 2) return -2;
        p = R32(sb1); if (R8(p + 4) != g || R8(p + 5) != m) return 0;
    }
    return 1;
}
static void at(char *o) { uint32_t p = R32(sb1); sprintf(o, "%d.%d (%d,%d)", R8(p + 4), R8(p + 5), (int16_t) R16(p), (int16_t) R16(p + 2)); }
static int there(int g, int m, int x, int y, int far) { uint32_t p = R32(sb1); return R8(p + 4) == g && R8(p + 5) == m && abs((int16_t) R16(p) - x) <= far && abs((int16_t) R16(p + 2) - y) <= far; }
// LIST: g m x y key  g2 m2 x2 y2  far name...   far: how many cells off the arrival may be (a border: the steps while the key is held)
static void cross(const char *list, int job, int jobs) {
    static const int back[] = {[16] = 32, [32] = 16, [64] = 128, [128] = 64}; char line[400], name[300], a[60]; FILE *f = fopen(list, "r"); int n = 0, good = 0, skipped = 0;
    while (fgets(line, sizeof line, f)) {
        int g, m, x, y, k, g2, m2, x2, y2, far; if (sscanf(line, "%d %d %d %d %d %d %d %d %d %d %299[^\n]", &g, &m, &x, &y, &k, &g2, &m2, &x2, &y2, &far, name) != 11 || n++ % jobs != job) continue;
        const char *bad = "?"; int r = 0;
        for (int go = 0; go < 4; go++) { // a wild battle on the way: once more
            bad = 0; r = warp(g, m, x, y); if (r == -2) { bad = "battle"; continue; }
            if (r) { bad = "does not start"; break; }
            if (!there(g, m, x, y, 0)) { bad = "moved at the start"; break; }
            for (int i = 0; i < go * 7; i++) frame(0);
            r = leave(k); if (r == -2) { bad = "battle"; continue; }
            if (r) { bad = r == 1 ? "cannot leave" : "crash"; break; }
            r = settle(1500, 1); if (r == -2) { bad = "battle"; continue; }
            if (r) { bad = "stuck on arrival"; break; }
            if (!there(g2, m2, x2, y2, far)) { bad = "wrong place"; break; }
            r = leave(back[k]); if (r == 1) r = leave(k); // a cave's mouth or a ladder is entered from below on both sides
            if (r == -2) { bad = "battle"; continue; }
            if (r) { bad = r == 1 ? "cannot come back" : "crash"; break; }
            r = settle(1500, 1); if (r == -2) { bad = "battle"; continue; }
            if (r) { bad = "stuck after coming back"; break; }
            if (!there(g, m, x, y, far)) bad = "comes back to the wrong place";
            break;
        }
        if (!bad) good++; else { at(a); if (!strcmp(bad, "battle")) skipped++; printf("%s | %s | at %s, wanted %d.%d (%d,%d)\n", name, bad, a, g2, m2, x2, y2); fflush(stdout); }
    }
    printf("job %d: %d crossings good, %d battles\n", job, good, skipped); fflush(stdout);
}

// LIST: g m x y file   writes what the screen shows there, 240x160 pixels of 4 bytes, for lookcheck.py
static void shots(const char *list, int job, int jobs) {
    uint32_t w = sym("GetSagaMapWeather") & ~1; core->rawWrite16(core, w, -1, 0x2000); core->rawWrite16(core, w + 2, -1, 0x4770); // always "no weather": rain and snow would hide the ground
    char line[400], name[300]; FILE *f = fopen(list, "r"); int n = 0, good = 0; struct GBA *gba = (struct GBA *) core->board;
    while (fgets(line, sizeof line, f)) {
        int g, m, x, y; if (sscanf(line, "%d %d %d %d %299s", &g, &m, &x, &y, name) != 5 || n++ % jobs != job) continue;
        int r = warp(g, m, x, y); if (r) { printf("%d.%d (%d,%d) does not settle: %d\n", g, m, x, y, r); continue; }
        for (int i = 0; i < 240; i++) frame(0); // the name of the place goes away
        gba->video.frameskip = 0; gba->video.frameskipCounter = 0; for (int i = 0; i < 3; i++) frame(0); gba->video.frameskip = 1 << 30;
        FILE *o = fopen(name, "wb"); fwrite(fb, 4, 240 * 160, o); fclose(o); good++;
    }
    printf("job %d: %d pictures\n", job, good); fflush(stdout);
}

// LIST: g m x y object prepare check script   makes it the moment of a scene, plays it, and looks whether the story went on
static void tales(const char *list, int job, int jobs) {
    char line[600], a[200], b[200], s[200]; FILE *f = fopen(list, "r"); int n = 0, good = 0; uint32_t result = sym("gSpecialVar_Result");
    while (fgets(line, sizeof line, f)) {
        int g, m, x, y, id, here = 0; if (sscanf(line, "%d %d %d %d %d %199s %199s %199s", &g, &m, &x, &y, &id, a, b, s) != 8 || n++ % jobs != job) continue;
        nFlags = setVar = 0; int r = warp(g, m, x, y); if (r) { printf("%s does not start: %d\n", s, r); continue; }
        start(sym(a)); r = settle(1500, 1); uint8_t w[] = {0x39, g, m, 255, x, x >> 8, y, y >> 8, 0x27, 2}; poke(scratch, w, sizeof w); start(scratch); for (int i = 0; i < 60; i++) frame(0); r |= settle(1500, 1); if (r) { printf("%s cannot be prepared: %d\n", s, r); continue; }
        core->busWrite16(core, lastTalked, id); for (int i = 0; i < 16; i++) { uint32_t o = objs + i * OESIZE; if (R8(o) & 1 && R8(o + OELOCAL) == id) { core->busWrite8(core, selected, i); here = 1; } }
        if (!here) { printf("%s nobody came\n", s); continue; }
        *missing = 0; start(sym(s)); fight = 1; r = settle(20000, 1); fight = 0; if (r) { report(g, m, "tale", id, sym(s), "A", r); continue; }
        start(sym(b)); settle(300, 0); if (R16(result) != 1) { printf("%s ends, but nothing happened%s\n", s, missing); continue; }
        good++;
    }
    printf("job %d: %d scenes good, %d battles\n", job, good, battles); fflush(stdout);
}

// LIST: trainer g m   prints the team that trainer brings on that map, for teams.py
static void teams(const char *list) {
    int id, g, m, lg = -1, lm = -1; FILE *f = fopen(list, "r"); uint32_t t = sym("gSagaTestTeam"), v = sym("gSpecialVar_0x8004");
    while (fscanf(f, "%d %d %d", &id, &g, &m) == 3) {
        if (g != lg || m != lm) { warp(g, m, 10, 10); lg = g; lm = m; }
        core->busWrite16(core, v, id); start(sym("Saga_Test_Team")); int r = settle(200, 0); if (r) { printf("TEAM %d FAIL %d\n", id, r); lg = -1; continue; }
        printf("TEAM %d", id); for (int i = 0; i < 6 * 14; i++) printf(" %d", R16(t + i * 2)); printf("\n");
    }
}

int main(int argc, char **argv) {
    setvbuf(stdout, NULL, _IOLBF, 0);
    int jobs = atoi(argv[3]), all = argc > 4 && !strcmp(argv[4], "all"), og = -1, om = -1, g0 = 0, g1 = NGROUPS - 1; if (argc == 5 + all) { if (strchr(argv[4 + all], '-')) sscanf(argv[4 + all], "%d-%d", &g0, &g1); else sscanf(argv[4 + all], "%d.%d", &og, &om); }
    mLogSetDefaultLogger(&logger); core = mCoreFind(argv[1]); core->init(core); mCoreInitConfig(core, NULL); core->setVideoBuffer(core, (color_t *) fb, 240);
    if (!mCoreLoadFile(core, argv[1])) return 1;
    loadsyms(argv[2]); core->loadSave(core, VFileMemChunk(NULL, 0)); core->reset(core);
    ((struct GBA *) core->board)->video.frameskip = 1 << 30;
    crashA = sym("CrashScreen"); crashB = crashA + 0x690; for (int i = 0; i < nsyms; i++) if (syms[i].addr > crashA && syms[i].addr < crashB && (syms[i].t == 't' || syms[i].t == 'T')) crashB = syms[i].addr;
    cb2ow = sym("CB2_Overworld") & ~1; gMain_ = sym("gMain"); sb1 = sym("gSaveBlock1Ptr"); lock = sym("sLockFieldControls"); ctxStatus = sym("sGlobalScriptContextStatus");
    testScript = sym("gSagaTestScript"); lastTalked = sym("gSpecialVar_LastTalked"); selected = sym("gSelectedObjectEvent"); objs = sym("gObjectEvents"); stopOnAssert = sym("gSagaStopOnAssert");
    mainFunc = sym("gBattleMainFunc"); choosing = sym("HandleTurnActionSelectionState") & ~1; won = sym("HandleEndTurn_BattleWon"); outcome = sym("gBattleOutcome"); scratch = sym("Saga_Test_FinishEpisode1");
    for (int i = 0; i < 1300; i++) frame(0);
    for (int i = 0; i < 6; i++) frame(4);
    for (int i = 0; i < 520; i++) frame(0);
    printf("start: %d\n", settle(1200, 1)); start(sym("Saga_Test_StrongTeam")); printf("team: %d\n", settle(1500, 1));
    if (argc > 5 && !strcmp(argv[4], "shots")) { start(sym("Saga_Test_Hour12")); settle(600, 1); }
    if (all || (argc > 5 && !strcmp(argv[4], "cross"))) { start(sym("Saga_Test_JohtoBadges")); printf("badges: %d\n", settle(600, 1)); }
    fflush(stdout); base = VFileMemChunk(NULL, 0); mCoreSaveStateNamed(core, base, SAVESTATE_ALL);
    core->busWrite8(core, stopOnAssert, 1); static uint8_t st[1 << 20]; size_t z = base->size(base); base->seek(base, 0, SEEK_SET); base->read(base, st, z);
    if (argc > 5 && !strcmp(argv[4], "teams")) { teams(argv[5]); return 0; }
    int job = 0; for (int j = 1; j < jobs; j++) if (!fork()) { job = j; break; }
    base = VFileMemChunk(st, z);
    if (argc > 5 && !strcmp(argv[4], "shots")) { shots(argv[5], job, jobs); if (!job) while (wait(NULL) > 0) {} return 0; }
    if (argc > 5 && !strcmp(argv[4], "tales")) { tales(argv[5], job, jobs); if (!job) while (wait(NULL) > 0) {} return 0; }
    if (argc > 5 && !strcmp(argv[4], "cross")) { cross(argv[5], job, jobs); if (!job) while (wait(NULL) > 0) {} return 0; }
    uint32_t groups = sym("gMapGroups"), done[9000]; int nd = 0, n = 0, maps = 0;
    for (int g = 0; g < NGROUPS; g++) { uint32_t grp = R32(groups + g * 4);
        for (int m = 0; m < 256; m++) {
            uint32_t end = g + 1 < NGROUPS ? R32(groups + g * 4 + 4) : groups; if (grp + m * 4 >= end) break;
            uint32_t h = R32(grp + m * 4), ev = R32(h + 4), lay = R32(h); if (h >> 25 != 4) break;
            if (g < g0 || g > g1) continue;
            if (og >= 0 && (g != og || m != om)) continue;
            if (!job && n % 40 == 0) fprintf(stderr, "map %d\n", n);
            int mine = n++ % jobs == job; if (!mine) continue;
            maps++; int w = R32(lay), ht = R32(lay + 4), no = ev ? R8(ev) : 0, nw = ev ? R8(ev + 1) : 0, nc = ev ? R8(ev + 2) : 0, nb = ev ? R8(ev + 3) : 0, before = ran;
#define NEW(s) ({ int k = 0, d = 0; for (; k < nd; k++) if (done[k] == (s)) d = 1; if (!d && nd < 9000) done[nd++] = (s); !d; })
            for (int i = 0; i < no; i++) { uint32_t o = R32(ev + 4) + i * 24, s = R32(o + 16); if (R8(o + 3) || s >> 25 != 4 || !NEW(s)) continue;
                int x = (int16_t) R16(o + 4), y = (int16_t) R16(o + 6) + 1; if (y >= ht) y -= 2; nFlags = 1; tplFlags[0] = R16(o + 20); setVar = 0; script(g, m, "object", R8(o), x, y, s); }
            nFlags = 0; for (int i = 0; i < no && nFlags < 64; i++) { uint32_t f = R16(R32(ev + 4) + i * 24 + 20); if (f) tplFlags[nFlags++] = f; }
            for (int i = 0; i < nc; i++) { uint32_t o = R32(ev + 12) + i * CESIZE, s = R32(o + CESCRIPT); if (s >> 25 != 4 || !NEW(s)) continue; setVar = R16(o + 6); setVal = R16(o + 8); script(g, m, "trigger", i, R16(o), R16(o + 2), s); }
            nFlags = setVar = 0;
            for (int i = 0; i < nb; i++) { uint32_t o = R32(ev + 16) + i * BGSIZE, s = R32(o + BGU); if (R8(o + 5) > 4 || s >> 25 != 4 || !NEW(s)) continue; script(g, m, "sign", i, R16(o), R16(o + 2) + 1 < ht ? R16(o + 2) + 1 : R16(o + 2), s); }
            if (ran == before) { int x = w / 2, y = ht / 2; if (nw) { x = R16(R32(ev + 8)); y = R16(R32(ev + 8) + 2); } int r = warp(g, m, x, y); if (r && r != -2) report(g, m, "enter", -1, 0, "A", r); }
        }
    }
    printf("job %d: %d maps, %d script runs, %d battles\n", job, maps, ran, battles); fflush(stdout);
    if (!job) while (wait(NULL) > 0) {}
    return 0;
}
