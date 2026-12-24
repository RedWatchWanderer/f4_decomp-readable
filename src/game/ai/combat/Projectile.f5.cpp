// Functions of game/ai/combat/Projectile in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142ab5c90
namespace ns_init_Projectile_fMostCommonRadius2S {
extern "C" __declspec(thread) uint32_t etMemContextS_2;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_Projectile_fMostCommonRadius2S();
extern "C" uint8_t Projectile_fMostCommonRadius2S[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &Projectile_fMostCommonRadius2S);
    etMemContextS_2 = prev;
    atexit_atonexit(atexit_Projectile_fMostCommonRadius2S);
}
}   // namespace ns_init_Projectile_fMostCommonRadius2S

// @f4 0x142ab5d00
namespace ns_init_Projectile_fMostCommonRadius3S {
extern "C" __declspec(thread) uint32_t etMemContextS_2;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_Projectile_fMostCommonRadius3S();
extern "C" uint8_t Projectile_fMostCommonRadius3S[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &Projectile_fMostCommonRadius3S);
    etMemContextS_2 = prev;
    atexit_atonexit(atexit_Projectile_fMostCommonRadius3S);
}
}   // namespace ns_init_Projectile_fMostCommonRadius3S

// @f4 0x142ab6000
namespace ns_init_fProjectileDebugDuration {
// src: PC_PDB_2019 0x142ab6000: fProjectileDebugDuration. One definition, two functions: its dynamic initializer 0x142ab6000 and its atexit
// destructor 0x142be9080.
SettingT<INISettingCollection> fProjectileDebugDuration("fProjectileDebugDuration:Combat", 5.0f);
}   // namespace ns_init_fProjectileDebugDuration

// @f4 0x142ab6070
namespace ns_init_fProjectileDefaultWaterSplashSize {
// src: PC_PDB_2019 0x142ab6070: fProjectileDefaultWaterSplashSize. One definition, two functions: its dynamic initializer 0x142ab6070 and its atexit
// destructor 0x142be90c0.
SettingT<INISettingCollection> fProjectileDefaultWaterSplashSize("fProjectileDefaultWaterSplashSize:Combat", 10.0f);
}   // namespace ns_init_fProjectileDefaultWaterSplashSize

// @f4 0x142ab60e0
namespace ns_init_fProjectileMaxPenetration {
// src: PC_PDB_2019 0x142ab60e0: fProjectileMaxPenetration. One definition, two functions: its dynamic initializer 0x142ab60e0 and its atexit
// destructor 0x142be9100.
SettingT<INISettingCollection> fProjectileMaxPenetration("fProjectileMaxPenetration:Combat", 120.0f);
}   // namespace ns_init_fProjectileMaxPenetration

// @f4 0x142ab6150
namespace ns_init_fProjectileNearMissDist {
// src: PC_PDB_2019 0x142ab6150: fProjectileNearMissDist. One definition, two functions: its dynamic initializer 0x142ab6150 and its atexit
// destructor 0x142be9140.
SettingT<INISettingCollection> fProjectileNearMissDist("fProjectileNearMissDist:Combat", 400.0f);
}   // namespace ns_init_fProjectileNearMissDist
