// Functions of bspathfinding/PathFollowerStateFollowToParameter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b40810  bspathfinding/PathFollowerStateFollowToParameter.cpp:39
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fDistFromPathForFollowingRadiusMultSC();
extern "C" uint8_t fDistFromPathForFollowingRadiusMultSC[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// Original: dynamic initializer for '(anonymous namespace)::fDistFromPathForFollowingRadiusMultSC'. src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((INISettingCollection *)SettingT_INISettingCollection_pCollection)->Add((Setting *)&fDistFromPathForFollowingRadiusMultSC);
    etMemContextS = prev;
    atexit_atonexit(atexit_fDistFromPathForFollowingRadiusMultSC);
}
