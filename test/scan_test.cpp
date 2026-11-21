// Runs the plugin's FindPattern on Conviction_game.exe mapped as an image (no code executed).
//   scan_test.exe <Conviction_game.exe>   (retail 1.04 or Ubisoft Connect 2015; the expected sites
//   are picked from the mapped image's build, as scc::VA can't here: this exe is the one at 0x400000)
#include "../src/ConvictionCorpseHits.cpp"
static bool g_ubi = false;
static DWORD Expected(const Known& k) { return g_ubi ? k.ubi : k.retail; }
static int Check(HMODULE base, const Pattern& pat, const Known& known, size_t operandOffset, const char* name) {
    DWORD expected = Expected(known);
    unsigned char* site = FindPattern(base, pat);
    if (!site) { printf("%s: pattern not found\n", name); return 1; }
    UINT_PTR rva = site - (unsigned char*)base;
    printf("%s: site va 0x%IX (expected 0x%lX), operand 0x%08lX\n", name, rva + 0x400000, expected,
           *(DWORD*)(site + operandOffset));
    return rva == expected - 0x400000 ? 0 : 2;
}
static UINT_PTR CallTarget(HMODULE base, unsigned char* call) {
    LONG rel; memcpy(&rel, call + 1, 4);
    return (UINT_PTR)(call + 5 + rel) - (UINT_PTR)base + 0x400000;
}
int main(int argc, char** argv) {
    if (argc < 2) { printf("usage: scan_test <Conviction_game.exe>\n"); return 1; }
    HMODULE m = LoadLibraryExA(argv[1], nullptr, LOAD_LIBRARY_AS_IMAGE_RESOURCE);
    if (!m) { printf("load failed %lu\n", GetLastError()); return 1; }
    HMODULE base = (HMODULE)((UINT_PTR)m & ~(UINT_PTR)3);
    int build = scc::BuildOf(reinterpret_cast<const BYTE*>(base), 0x4BF6EA5E, 0x1121000, 0x55DC9376, 0x1122000);
    printf("%s: %s\n", argv[1], scc::BuildName(build));
    if (build == scc::BUILD_UNKNOWN) return 1;
    g_ubi = build == scc::BUILD_UBI2015;
    int r = Check(base, kLayerPattern, kLayerSite, kLayerImmOffset, "layer");
    r |= Check(base, kTimerPattern, kTimerSite, kTimerOperandOffset, "timer");
    r |= Check(base, kImpactPattern, kImpactSite, kImpactJeOffset, "impact gate (je bytes)");
    r |= Check(base, kTargetPattern, kTargetSite, kTargetCallOffset, "target check (call bytes)");
    if (unsigned char* site = FindPattern(base, kLayerPattern)) {
        UINT_PTR t20 = CallTarget(base, site + kLayerFirstCall), t21 = CallTarget(base, site + kLayerCallOffset);
        printf("layer 20 / 21 calls: 0x%IX / 0x%IX%s\n", t20, t21, t20 == t21 ? "" : " (differ)");
        if (t20 != t21) r |= 8;
    }
    if (unsigned char* site = FindPattern(base, kTargetPattern)) {
        UINT_PTR t = CallTarget(base, site + kTargetCallOffset);
        printf("target check original: 0x%IX (expected 0x%lX)\n", t, Expected(kTargetOriginal));
        if (t != Expected(kTargetOriginal)) r |= 4;
    }
    return r;
}
