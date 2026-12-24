// Functions of bshavok/bhkVisualDebugger in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <xmmintrin.h>

// @f4 0x142af8c90
namespace ns_init_ColorLock {
extern int ColorLock_uiLockCount;

void init_ColorLock()
{
    ColorLock_uiLockCount = 0;
}
}   // namespace ns_init_ColorLock

// @f4 0x142af8ca0
namespace ns_init_LocalProcessA {
void atexit_LocalProcessA();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_LocalProcessA()
{
    atexit_atonexit(atexit_LocalProcessA);
}
}   // namespace ns_init_LocalProcessA

// @f4 0x142af8cb0
namespace ns_init_WorldLock {
extern int WorldLock_uiLockCount;

void init_WorldLock()
{
    WorldLock_uiLockCount = 0;
}
}   // namespace ns_init_WorldLock

// @f4 0x142af8cc0
namespace ns_init_bhavokDebugS {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bhavokDebugS;   // INISetting "bHavokDebug:HAVOK"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bhavokDebugS();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bHavokDebug:HAVOK": registers it with the INISettingCollection.
// src: STRING "bHavokDebug:HAVOK" (the key of the setting at bhavokDebugS)
void InitINISetting_bHavokDebug_HAVOK()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bhavokDebugS);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_bhavokDebugS);
}
}   // namespace ns_init_bhavokDebugS

// @f4 0x142af8d20
namespace ns_init_bregisterAllVDBViewersS {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bregisterAllVDBViewersS;   // INISetting "bRegisterAllVDBViewers:HAVOK"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bregisterAllVDBViewersS();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bRegisterAllVDBViewers:HAVOK": registers it with the INISettingCollection.
// src: STRING "bRegisterAllVDBViewers:HAVOK" (the key of the setting at bregisterAllVDBViewersS)
void InitINISetting_bRegisterAllVDBViewers_HAVOK()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bregisterAllVDBViewersS);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_bregisterAllVDBViewersS);
}
}   // namespace ns_init_bregisterAllVDBViewersS

// @f4 0x142af8d80
namespace ns_init_bshowDisabledAsserts {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bshowDisabledAsserts_2;   // INISetting "bshowDisabledAsserts:HAVOK"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bshowDisabledAsserts();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bshowDisabledAsserts:HAVOK": registers it with the INISettingCollection.
// src: STRING "bshowDisabledAsserts:HAVOK" (the key of the setting at bshowDisabledAsserts_2)
void InitINISetting_bshowDisabledAsserts_HAVOK()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bshowDisabledAsserts_2);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_bshowDisabledAsserts);
}
}   // namespace ns_init_bshowDisabledAsserts

// @f4 0x142af8de0
namespace ns_init_bhkConvert_fBS2HkScaleSC_bhkVisualDebugger {
extern float fHk2BSScaleSC_bhkVisualDebugger;
extern float fBS2HkScaleSC_bhkVisualDebugger;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_bhkVisualDebugger()
{
    fBS2HkScaleSC_bhkVisualDebugger = 1.0f / fHk2BSScaleSC_bhkVisualDebugger;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_bhkVisualDebugger

// @f4 0x142af8e00
namespace ns_init_bhkConvert_vBS2HkScaleSC_bhkVisualDebugger {
extern float fBS2HkScaleSC_bhkVisualDebugger;
extern float vBS2HkScaleSC_bhkVisualDebugger;
extern float vBS2HkScaleSC_m128_f32_1_bhkVisualDebugger;
extern float vBS2HkScaleSC_m128_f32_2_bhkVisualDebugger;

void init_bhkConvert_vBS2HkScaleSC_bhkVisualDebugger()
{
	vBS2HkScaleSC_bhkVisualDebugger = fBS2HkScaleSC_bhkVisualDebugger;
	vBS2HkScaleSC_m128_f32_1_bhkVisualDebugger = fBS2HkScaleSC_bhkVisualDebugger;
	vBS2HkScaleSC_m128_f32_2_bhkVisualDebugger = fBS2HkScaleSC_bhkVisualDebugger;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_bhkVisualDebugger

// @f4 0x142af8e30
namespace ns_init_bhkConvert_vHk2BSScaleSC_bhkVisualDebugger {
extern float fHk2BSScaleSC_bhkVisualDebugger;
extern float vHk2BSScaleSC_bhkVisualDebugger;
extern float vHk2BSScaleSC_m128_f32_1_bhkVisualDebugger;
extern float vHk2BSScaleSC_m128_f32_2_bhkVisualDebugger;

void init_bhkConvert_vHk2BSScaleSC_bhkVisualDebugger()
{
	vHk2BSScaleSC_bhkVisualDebugger = fHk2BSScaleSC_bhkVisualDebugger;
	vHk2BSScaleSC_m128_f32_1_bhkVisualDebugger = fHk2BSScaleSC_bhkVisualDebugger;
	vHk2BSScaleSC_m128_f32_2_bhkVisualDebugger = fHk2BSScaleSC_bhkVisualDebugger;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_bhkVisualDebugger
