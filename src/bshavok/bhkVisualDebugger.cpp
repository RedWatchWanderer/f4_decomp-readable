// Functions of bshavok/bhkVisualDebugger in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141dc92b0
namespace ns_bhkVisualDebugger_KillSDM {
// Does nothing (an empty override or callback).
void bhkVisualDebugger_KillSDM()
{
}
}   // namespace ns_bhkVisualDebugger_KillSDM

// @f4 0x141dc92c0
namespace ns_bhkVisualDebugger_AddWorld {
// Does nothing (an empty override or callback).
void bhkVisualDebugger_AddWorld()
{
}
}   // namespace ns_bhkVisualDebugger_AddWorld

// @f4 0x141dc92d0
namespace ns_bhkVisualDebugger_RemoveWorld {
// Does nothing (an empty override or callback).
void bhkVisualDebugger_RemoveWorld()
{
}
}   // namespace ns_bhkVisualDebugger_RemoveWorld

// @f4 0x141dc92e0
namespace ns_bhkVisualDebugger_Step {
// Does nothing (an empty override or callback).
void bhkVisualDebugger_Step()
{
}
}   // namespace ns_bhkVisualDebugger_Step

// @f4 0x141dc92f0
namespace ns_bhkVisualDebugger_SetObjectColor {
extern __declspec(thread) volatile int etMemContextS;

// src: reasoned; touches the thread-local value (reads it and writes it back). Name unknown.
void bhkVisualDebugger_SetObjectColor()
{
    etMemContextS = etMemContextS;
}
}   // namespace ns_bhkVisualDebugger_SetObjectColor

// @f4 0x141dc9320
namespace ns_bhkVisualDebugger_UpdateCamera {
// Does nothing (an empty override or callback).
void bhkVisualDebugger_UpdateCamera()
{
}
}   // namespace ns_bhkVisualDebugger_UpdateCamera

// @f4 0x141dc9330
namespace ns_bhkVisualDebugger_CaptureMovie {
// Does nothing (an empty override or callback).
void bhkVisualDebugger_CaptureMovie()
{
}
}   // namespace ns_bhkVisualDebugger_CaptureMovie

// @f4 0x141dc9340
namespace ns_bhkVisualDebugger_EndCurrentCapture {
// Does nothing (an empty override or callback).
void bhkVisualDebugger_EndCurrentCapture()
{
}
}   // namespace ns_bhkVisualDebugger_EndCurrentCapture

// @f4 0x141dc9350
namespace ns_bhkVisualDebugger_SetPortNumber {
// Does nothing (an empty override or callback).
void bhkVisualDebugger_SetPortNumber()
{
}
}   // namespace ns_bhkVisualDebugger_SetPortNumber

// @f4 0x141dc9360
namespace ns_bhkVisualDebugger_QPortNumber {
// Always returns -1.
int32_t bhkVisualDebugger_QPortNumber()
{
    return -1;
}
}   // namespace ns_bhkVisualDebugger_QPortNumber

// @f4 0x141dc9370
namespace ns_bhkVisualDebugger_SetColorQuery {
extern void* pColorQuery;

void bhkVisualDebugger_SetColorQuery(void* rcx)
{
    pColorQuery = rcx;
}
}   // namespace ns_bhkVisualDebugger_SetColorQuery

// @f4 0x141dc9380
namespace ns_bhkVisualDebugger_QIsActive {
// Always false (a trivial override).
bool bhkVisualDebugger_QIsActive()
{
    return false;
}
}   // namespace ns_bhkVisualDebugger_QIsActive

// @f4 0x141dc9390
namespace ns_bhkVisualDebugger_QShowDisabledAsserts {
// Always false (a trivial override).
bool bhkVisualDebugger_QShowDisabledAsserts()
{
    return false;
}
}   // namespace ns_bhkVisualDebugger_QShowDisabledAsserts

// @f4 0x141dc93a0
namespace ns_bhkVisualDebugger_DrawFootIKGeometry {
// Does nothing (an empty override or callback).
void bhkVisualDebugger_DrawFootIKGeometry()
{
}
}   // namespace ns_bhkVisualDebugger_DrawFootIKGeometry

// @f4 0x141dc93b0
namespace ns_bhkVisualDebugger_SetDebugDisplayNode {
void bhkVisualDebugger_SetDebugDisplayNode()
{
}
}   // namespace ns_bhkVisualDebugger_SetDebugDisplayNode

// @f4 0x141dc93c0
namespace ns_bhkVisualDebugger_UpdateDebugDisplay {
// Does nothing (an empty override or callback).
void bhkVisualDebugger_UpdateDebugDisplay()
{
}
}   // namespace ns_bhkVisualDebugger_UpdateDebugDisplay

// @f4 0x141dc93d0
namespace ns_bhkVisualDebugger_RefreshBody {
// Does nothing (an empty override or callback).
void bhkVisualDebugger_RefreshBody()
{
}
}   // namespace ns_bhkVisualDebugger_RefreshBody

// @f4 0x141dc93e0
namespace ns_bhkVisualDebugger_ToggleLocalProcess {
// Does nothing (an empty override or callback).
void bhkVisualDebugger_ToggleLocalProcess()
{
}
}   // namespace ns_bhkVisualDebugger_ToggleLocalProcess

// @f4 0x141dc93f0
namespace ns_bhkVisualDebugger_AddThread {
// Does nothing (an empty override or callback).
void bhkVisualDebugger_AddThread()
{
}
}   // namespace ns_bhkVisualDebugger_AddThread

// @f4 0x141dc9400
namespace ns_bhkVisualDebugger_RemoveThread {
// Does nothing (an empty override or callback).
void bhkVisualDebugger_RemoveThread()
{
}
}   // namespace ns_bhkVisualDebugger_RemoveThread

// @f4 0x141dc9410
namespace ns_UpdateDebugColor {
// Does nothing (an empty override or callback).
void UpdateDebugColor()
{
}
}   // namespace ns_UpdateDebugColor

// @f4 0x141dc9770
namespace ns_GetLocalShapeViewer {
class Node
{
public:
    virtual void Dummy();
    virtual int GetId();
};

struct Result
{
    char pad[0x10];
    Node node;
};

extern Node** LocalProcessA;
extern int LocalProcessA_m_size;
extern void* hkSingleton_hkProcessFactory_s_instance;

int hkProcessFactory_getProcessId(void* table, const char* name);

extern const char str_NP_Shapes_All[];  // "NP Shapes (All)"
extern const char str_NP_Shapes[];  // "NP Shapes"

inline bool HasShapeId(int i, const char* name)
{
    Node* node = LocalProcessA[i];
    int id = hkProcessFactory_getProcessId(hkSingleton_hkProcessFactory_s_instance, name);
    return node->GetId() == id;
}

Result* GetLocalShapeViewer()
{
    Result* result = 0;
    int i = 0;
    do
    {
        if (i >= LocalProcessA_m_size)
            break;
        if (HasShapeId(i, str_NP_Shapes_All) || HasShapeId(i, str_NP_Shapes))
        {
            Node* n = LocalProcessA[i];
            result = n ? (Result*)((char*)n - 0x10) : 0;
        }
        ++i;
    } while (!result);
    return result;
}
}   // namespace ns_GetLocalShapeViewer

// @f4 0x141dc9850
namespace ns_bhkVisualDebugger_lambda_c9146813_operator_call {
struct Target {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual void Unused33();
    virtual void Unused34();
    virtual void Unused35();
    virtual void Unused36();
    virtual void Unused37();
    virtual void Unused38();
    virtual void Unused39();
    virtual void Unused40();
    virtual void Unused41();
    virtual void Unused42();
    virtual void Unused43();
    virtual void Unused44();
    virtual void Unused45();
    virtual void Unused46();
    virtual void Unused47();
    virtual void Unused48();
    virtual void Unused49();
    virtual void Unused50();
    virtual void Unused51();
    virtual void Unused52();
    virtual void Unused53();
    virtual void Unused54();
    virtual void Unused55();
    virtual void Unused56();
    virtual void Unused57();
    virtual void Apply(void* value, bool flag);
};

// Applies the value the second holder points to on the target the first holder points to (its virtual function 58,
// flag set); returns 1.
uint32_t bhkVisualDebugger_lambda_c9146813_operator_call(Target** target, void** value)
{
    (*target)->Apply(*value, true);
    return 1;
}
}   // namespace ns_bhkVisualDebugger_lambda_c9146813_operator_call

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

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bhavokDebugS;   // INISetting "bHavokDebug:HAVOK"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bhavokDebugS();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bHavokDebug:HAVOK": registers it with the INISettingCollection.
// src: STRING "bHavokDebug:HAVOK" (the key of the setting at bhavokDebugS)
void InitINISetting_bHavokDebug_HAVOK()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bhavokDebugS);
    etMemContextS = uiSaved;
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

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bregisterAllVDBViewersS;   // INISetting "bRegisterAllVDBViewers:HAVOK"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bregisterAllVDBViewersS();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bRegisterAllVDBViewers:HAVOK": registers it with the INISettingCollection.
// src: STRING "bRegisterAllVDBViewers:HAVOK" (the key of the setting at bregisterAllVDBViewersS)
void InitINISetting_bRegisterAllVDBViewers_HAVOK()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bregisterAllVDBViewersS);
    etMemContextS = uiSaved;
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

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bshowDisabledAsserts;   // INISetting "bshowDisabledAsserts:HAVOK"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bshowDisabledAsserts();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bshowDisabledAsserts:HAVOK": registers it with the INISettingCollection.
// src: STRING "bshowDisabledAsserts:HAVOK" (the key of the setting at bshowDisabledAsserts)
void InitINISetting_bshowDisabledAsserts_HAVOK()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bshowDisabledAsserts);
    etMemContextS = uiSaved;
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

// @f4 0x142c00760
namespace ns_atexit_LocalProcessA {
// Stand-in (Q5 flagged until include/ has the class).
class Obj {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4(void*, uint32_t);
};

extern Obj hkContainerHeapAllocator_s_alloc;
extern void* LocalProcessA;
extern uint32_t LocalProcessA_m_size;
extern uint32_t LocalProcessA_m_capacityAndFlags;

void atexit_LocalProcessA()
{
    uint32_t v = LocalProcessA_m_capacityAndFlags;
    LocalProcessA_m_size = 0;
    if ((int)v >= 0) {
        Obj* gp = &hkContainerHeapAllocator_s_alloc;
        gp->Slot4(LocalProcessA, (v & 0x3fffffff) * 8);
    }
    LocalProcessA = 0;
    LocalProcessA_m_capacityAndFlags = 0x80000000u;
}
}   // namespace ns_atexit_LocalProcessA

// @f4 0x142c007c0
namespace ns_atexit_bhavokDebugS {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* bhavokDebugS;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bHavokDebug:HAVOK" (the key of the setting at bhavokDebugS)
void DestroyINISetting_bHavokDebug_HAVOK()
{
	bhavokDebugS = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bhavokDebugS));
	Setting_dtor(&bhavokDebugS);
}
}   // namespace ns_atexit_bhavokDebugS

// @f4 0x142c00800
namespace ns_atexit_bregisterAllVDBViewersS {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* bregisterAllVDBViewersS;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bRegisterAllVDBViewers:HAVOK" (the key of the setting at bregisterAllVDBViewersS)
void DestroyINISetting_bRegisterAllVDBViewers_HAVOK()
{
	bregisterAllVDBViewersS = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bregisterAllVDBViewersS));
	Setting_dtor(&bregisterAllVDBViewersS);
}
}   // namespace ns_atexit_bregisterAllVDBViewersS

// @f4 0x142c00840
namespace ns_atexit_bshowDisabledAsserts {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* bshowDisabledAsserts;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bshowDisabledAsserts:HAVOK" (the key of the setting at bshowDisabledAsserts)
void DestroyINISetting_bshowDisabledAsserts_HAVOK()
{
	bshowDisabledAsserts = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bshowDisabledAsserts));
	Setting_dtor(&bshowDisabledAsserts);
}
}   // namespace ns_atexit_bshowDisabledAsserts
