// Functions of game/ai/camera/HorseCameraState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142ac3f00
namespace ns_init_fHorseMaxAngleBeforeTurn_G {
extern "C" __declspec(thread) uint32_t etMemContextS_2;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fHorseMaxAngleBeforeTurn_G();
extern "C" uint8_t fHorseMaxAngleBeforeTurn_G[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &fHorseMaxAngleBeforeTurn_G);
    etMemContextS_2 = prev;
    atexit_atonexit(atexit_fHorseMaxAngleBeforeTurn_G);
}
}   // namespace ns_init_fHorseMaxAngleBeforeTurn_G

// @f4 0x142ac3f90
namespace ns_init_fHorseMaxUpwardPitch {
// src: PC_PDB_2019 0x142ac3f90: fHorseMaxUpwardPitch. One definition, two functions: its dynamic initializer 0x142ac3f90 and its atexit
// destructor 0x142bef080.
SettingT<GameSettingCollection> fHorseMaxUpwardPitch("fHorseMaxUpwardPitch", 25.0f);
}   // namespace ns_init_fHorseMaxUpwardPitch

// @f4 0x142ac4020
namespace ns_init_fOverShoulderHorseAddY_G {
// src: PC_PDB_2019 0x142ac4020: fOverShoulderHorseAddY_G. One definition, two functions: its dynamic initializer 0x142ac4020 and its atexit
// destructor 0x142bef0c0.
SettingT<INISettingCollection> fOverShoulderHorseAddY_G("fOverShoulderHorseAddY:Camera", -300.0f);
}   // namespace ns_init_fOverShoulderHorseAddY_G

// @f4 0x142ac4090
namespace ns_init_fOverShoulderHorsePosX_G {
// src: PC_PDB_2019 0x142ac4090: fOverShoulderHorsePosX_G. One definition, two functions: its dynamic initializer 0x142ac4090 and its atexit
// destructor 0x142bef100.
SettingT<INISettingCollection> fOverShoulderHorsePosX_G("fOverShoulderHorsePosX:Camera", 0.0f);
}   // namespace ns_init_fOverShoulderHorsePosX_G

// @f4 0x142ac4100
namespace ns_init_fOverShoulderHorsePosZ_G {
extern "C" __declspec(thread) uint32_t etMemContextS_2;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fOverShoulderHorsePosZ_G();
extern "C" uint8_t fOverShoulderHorsePosZ_G[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &fOverShoulderHorsePosZ_G);
    etMemContextS_2 = prev;
    atexit_atonexit(atexit_fOverShoulderHorsePosZ_G);
}
}   // namespace ns_init_fOverShoulderHorsePosZ_G

// @f4 0x142ac4170
namespace ns_init_fOverShoulderRangedMountedAddY_G {
// src: PC_PDB_2019 0x142ac4170: fOverShoulderRangedMountedAddY_G. One definition, two functions: its dynamic initializer 0x142ac4170 and its atexit
// destructor 0x142bef180.
SettingT<GameSettingCollection> fOverShoulderRangedMountedAddY_G("fOverShoulderRangedMountedAddY", -150.0f);
}   // namespace ns_init_fOverShoulderRangedMountedAddY_G

// @f4 0x142ac41e0
namespace ns_init_fOverShoulderRangedMountedPosX_G {
// src: PC_PDB_2019 0x142ac41e0: fOverShoulderRangedMountedPosX_G. One definition, two functions: its dynamic initializer 0x142ac41e0 and its atexit
// destructor 0x142bef1c0.
SettingT<GameSettingCollection> fOverShoulderRangedMountedPosX_G("fOverShoulderRangedMountedPosX", 0.0f);
}   // namespace ns_init_fOverShoulderRangedMountedPosX_G

// @f4 0x142ac4250
namespace ns_init_fOverShoulderRangedMountedPosZ_G {
// src: PC_PDB_2019 0x142ac4250: fOverShoulderRangedMountedPosZ_G. One definition, two functions: its dynamic initializer 0x142ac4250 and its atexit
// destructor 0x142bef200.
SettingT<GameSettingCollection> fOverShoulderRangedMountedPosZ_G("fOverShoulderRangedMountedPosZ", 90.0f);
}   // namespace ns_init_fOverShoulderRangedMountedPosZ_G
