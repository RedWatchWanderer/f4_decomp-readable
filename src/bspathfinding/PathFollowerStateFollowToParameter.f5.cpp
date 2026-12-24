// Functions of bspathfinding/PathFollowerStateFollowToParameter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b40810
namespace ns_init_fDistFromPathForFollowingRadiusMultSC {
extern "C" __declspec(thread) uint32_t etMemContextS_2;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fDistFromPathForFollowingRadiusMultSC();
extern "C" uint8_t fDistFromPathForFollowingRadiusMultSC[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &fDistFromPathForFollowingRadiusMultSC);
    etMemContextS_2 = prev;
    atexit_atonexit(atexit_fDistFromPathForFollowingRadiusMultSC);
}
}   // namespace ns_init_fDistFromPathForFollowingRadiusMultSC
