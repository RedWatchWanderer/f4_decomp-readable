// Functions of bsdevices/BSRumble in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142aed190
namespace ns_init_fBigVibrationFactor {
extern "C" __declspec(thread) uint32_t etMemContextS_2;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fBigVibrationFactor();
extern "C" uint8_t fBigVibrationFactor_2[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &fBigVibrationFactor_2);
    etMemContextS_2 = prev;
    atexit_atonexit(atexit_fBigVibrationFactor);
}
}   // namespace ns_init_fBigVibrationFactor

// @f4 0x142aed200
namespace ns_init_fSmallVibrationFactor {
extern "C" __declspec(thread) uint32_t etMemContextS_2;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fSmallVibrationFactor();
extern "C" uint8_t fSmallVibrationFactor_2[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &fSmallVibrationFactor_2);
    etMemContextS_2 = prev;
    atexit_atonexit(atexit_fSmallVibrationFactor);
}
}   // namespace ns_init_fSmallVibrationFactor
