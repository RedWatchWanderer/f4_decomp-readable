// Functions of game/interface/menus/HUDFlashObjects in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a84260
namespace ns_init_fExplosiveIndicatorScreenRadius {
extern "C" __declspec(thread) uint32_t etMemContextS_2;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fExplosiveIndicatorScreenRadius();
extern "C" uint8_t fExplosiveIndicatorScreenRadius_2[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &fExplosiveIndicatorScreenRadius_2);
    etMemContextS_2 = prev;
    atexit_atonexit(atexit_fExplosiveIndicatorScreenRadius);
}
}   // namespace ns_init_fExplosiveIndicatorScreenRadius
