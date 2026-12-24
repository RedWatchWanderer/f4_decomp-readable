// Functions of game/ai/camera/VATSCameraState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142ac62c0
namespace ns_init_fCameraCasterMinTargetHeight_G {
extern "C" __declspec(thread) uint32_t etMemContextS_2;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fCameraCasterMinTargetHeight_G();
extern "C" uint8_t fCameraCasterMinTargetHeight_G[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &fCameraCasterMinTargetHeight_G);
    etMemContextS_2 = prev;
    atexit_atonexit(atexit_fCameraCasterMinTargetHeight_G);
}
}   // namespace ns_init_fCameraCasterMinTargetHeight_G

// @f4 0x142ac63b0
namespace ns_init_fVATSCameraCasterSpringStrength_G {
// src: PC_PDB_2019 0x142ac63b0: fVATSCameraCasterSpringStrength_G. One definition, two functions: its dynamic initializer 0x142ac63b0 and its atexit
// destructor 0x142bf0340.
SettingT<GameSettingCollection> fVATSCameraCasterSpringStrength_G("fVATSCameraCasterSpringStrength", 10.0f);
}   // namespace ns_init_fVATSCameraCasterSpringStrength_G
