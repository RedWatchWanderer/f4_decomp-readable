// Functions of game/misc/TextureManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdlib.h>
#include <xmmintrin.h>

// @f4 0x142aa4520
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TextureManager {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TextureManager();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TextureManager() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TextureManager);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TextureManager

// @f4 0x142aa4550
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TextureManager {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TextureManager()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TextureManager

// @f4 0x142aa4560
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TextureManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_TextureManager();
int atexit_atonexit(void (*cleanup)());

int init_BSResource_StreamerTraits_MaxKeyValue_TextureManager()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TextureManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TextureManager

// @f4 0x142aa4570
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TextureManager_2 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_TextureManager_2();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_TextureManager_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TextureManager_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TextureManager_2

// @f4 0x142aa4580
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TextureManager_3 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_TextureManager_3();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_TextureManager_3()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TextureManager_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TextureManager_3

// @f4 0x142aa4590
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TextureManager_4 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_TextureManager_4();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_TextureManager_4()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TextureManager_4);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TextureManager_4

// @f4 0x142aa45a0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TextureManager_5 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_TextureManager_5();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_TextureManager_5()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TextureManager_5);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TextureManager_5

// @f4 0x142aa45b0
namespace ns_init_TextureUpdateStage_TextureBatch {
extern unsigned char TextureUpdateStage_TextureBatch[];
void BSTextureStreamer_TextureModifyBatch_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_TextureUpdateStage_TextureBatch();

void init_TextureUpdateStage_TextureBatch()
{
    BSTextureStreamer_TextureModifyBatch_ctor(TextureUpdateStage_TextureBatch);
    atexit_atonexit(atexit_TextureUpdateStage_TextureBatch);
}
}   // namespace ns_init_TextureUpdateStage_TextureBatch

// @f4 0x142aa45d0
namespace ns_init_TextureUpdateStage_WorldCenter {
extern float NiPoint3_ZERO_2;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern float TextureUpdateStage_WorldCenter;
extern float TextureUpdateStage_WorldCenter_y;
extern float TextureUpdateStage_WorldCenter_z;

void init_TextureUpdateStage_WorldCenter()
{
    TextureUpdateStage_WorldCenter = NiPoint3_ZERO_2;
    TextureUpdateStage_WorldCenter_y = NiPoint3_ZERO_y;
    TextureUpdateStage_WorldCenter_z = NiPoint3_ZERO_z;
}
}   // namespace ns_init_TextureUpdateStage_WorldCenter

// @f4 0x142aa4610
namespace ns_init_TextureUpdateStage_bUseTextureUpgrade {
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
extern Setting TextureUpdateStage_bUseTextureUpgrade;   // INISetting "bUseTextureUpgrade:LOD"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_TextureUpdateStage_bUseTextureUpgrade();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseTextureUpgrade:LOD": registers it with the INISettingCollection.
// src: STRING "bUseTextureUpgrade:LOD" (the key of the setting at TextureUpdateStage_bUseTextureUpgrade)
void InitINISetting_bUseTextureUpgrade_LOD()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&TextureUpdateStage_bUseTextureUpgrade);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_TextureUpdateStage_bUseTextureUpgrade);
}
}   // namespace ns_init_TextureUpdateStage_bUseTextureUpgrade

// @f4 0x142aa4670
namespace ns_init_CellWatcher {
void atexit_CellWatcher();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object CellWatcher_2 is statically initialised with the `anonymous namespace'::CellDetachWatcher vtable)
// Registers the exit-time destructor of that `anonymous namespace'::CellDetachWatcher object.
int RegisterExitDestructor_CellDetachWatcher()
{
    return atexit_atonexit(atexit_CellWatcher);
}
}   // namespace ns_init_CellWatcher

// @f4 0x142aa4680
namespace ns_init_DEG_15_TextureManager {
extern float DEG_1_TextureManager;
extern float real_41700000;
extern float DEG_15_TextureManager;

void init_DEG_15_TextureManager()
{
	DEG_15_TextureManager = real_41700000 * DEG_1_TextureManager;
}
}   // namespace ns_init_DEG_15_TextureManager

// @f4 0x142aa46a0
namespace ns_init_DEG_1_TextureManager {
extern float DEG_TO_RAD_TextureManager;
extern float DEG_1_TextureManager;

void init_DEG_1_TextureManager()
{
    DEG_1_TextureManager = DEG_TO_RAD_TextureManager;
}
}   // namespace ns_init_DEG_1_TextureManager

// @f4 0x142aa46c0
namespace ns_init_DetachedCellIDA {
// One element of the global array: an allocator block followed by the element
// count (the BSTArray layout).  src: reasoned name
struct GlobalArray
{
    uint8_t m_auAllocator[0x10];  // 0x00
    uint8_t m_auBase[8];          // 0x10
};

// The global array being constructed.  src: reasoned name
extern "C" uint8_t DetachedCellIDA_2[];

// BSTArray constructors.  src: reasoned name
extern "C" void BSTArrayHeapAllocator_ctor(void* allocator);
extern "C" void BSTArrayBase_ctor(void* base);

// The array's atexit destructor and the registration routine.  src: reasoned name
extern "C" void atexit_DetachedCellIDA(void);
extern "C" void atexit_atonexit(void (*function)(void));

// src: reasoned name — constructs the two global arrays and registers their
// destructor.
void init_DetachedCellIDA()
{
    GlobalArray* array = (GlobalArray*)DetachedCellIDA_2;
    int i = 1;
    do
    {
        BSTArrayHeapAllocator_ctor(array->m_auAllocator);
        BSTArrayBase_ctor(array->m_auBase);
        ++array;
    } while (--i >= 0);

    atexit_atonexit(atexit_DetachedCellIDA);
}
}   // namespace ns_init_DetachedCellIDA

// @f4 0x142aa4710
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TextureManager {
extern unsigned char EmptyIdentifierSC_TextureManager[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TextureManager()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_TextureManager, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TextureManager

// @f4 0x142aa4720
namespace ns_init_TextureUpdateInProgress {
extern int TextureUpdateInProgress_uiLockCount;

void init_TextureUpdateInProgress()
{
    TextureUpdateInProgress_uiLockCount = 0;
}
}   // namespace ns_init_TextureUpdateInProgress

// @f4 0x142aa4730
namespace ns_init_UDObjects0 {
void atexit_UDObjects0();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object UDObjects0 is statically initialised with the ProcessObjectsDetached vtable)
// Registers the exit-time destructor of that ProcessObjectsDetached object.
int RegisterExitDestructor_ProcessObjectsDetached()
{
    return atexit_atonexit(atexit_UDObjects0);
}
}   // namespace ns_init_UDObjects0

// @f4 0x142aa4740
namespace ns_init_UDObjects1 {
void atexit_UDObjects1();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object UDObjects1 is statically initialised with the ProcessObjects1 vtable)
// Registers the exit-time destructor of that ProcessObjects1 object.
int RegisterExitDestructor_ProcessObjects1()
{
    return atexit_atonexit(atexit_UDObjects1);
}
}   // namespace ns_init_UDObjects1

// @f4 0x142aa4750
namespace ns_init_UDObjects2 {
void atexit_UDObjects2();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object UDObjects2 is statically initialised with the ProcessObjects2 vtable)
// Registers the exit-time destructor of that ProcessObjects2 object.
int RegisterExitDestructor_ProcessObjects2()
{
    return atexit_atonexit(atexit_UDObjects2);
}
}   // namespace ns_init_UDObjects2

// @f4 0x142aa4760
namespace ns_init_UDObjects3 {
void atexit_UDObjects3();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object UDObjects3 is statically initialised with the ProcessObjects3 vtable)
// Registers the exit-time destructor of that ProcessObjects3 object.
int RegisterExitDestructor_ProcessObjects3()
{
    return atexit_atonexit(atexit_UDObjects3);
}
}   // namespace ns_init_UDObjects3

// @f4 0x142aa4770
namespace ns_init_UDObjects4 {
void atexit_UDObjects4();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object UDObjects4 is statically initialised with the ProcessObjects4 vtable)
// Registers the exit-time destructor of that ProcessObjects4 object.
int RegisterExitDestructor_ProcessObjects4()
{
    return atexit_atonexit(atexit_UDObjects4);
}
}   // namespace ns_init_UDObjects4

// @f4 0x142aa4780
namespace ns_init_UDObjectsDecals {
void atexit_UDObjectsDecals();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object UDObjectsDecals is statically initialised with the ProcessObjectsDecals vtable)
// Registers the exit-time destructor of that ProcessObjectsDecals object.
int RegisterExitDestructor_ProcessObjectsDecals()
{
    return atexit_atonexit(atexit_UDObjectsDecals);
}
}   // namespace ns_init_UDObjectsDecals

// @f4 0x142aa4790
namespace ns_init_UDObjectsGrass {
void atexit_UDObjectsGrass();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object UDObjectsGrass is statically initialised with the ProcessObjectsGrass vtable)
// Registers the exit-time destructor of that ProcessObjectsGrass object.
int RegisterExitDestructor_ProcessObjectsGrass()
{
    return atexit_atonexit(atexit_UDObjectsGrass);
}
}   // namespace ns_init_UDObjectsGrass

// @f4 0x142aa47a0
namespace ns_init_UDObjectsLOD {
void atexit_UDObjectsLOD();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object UDObjectsLOD is statically initialised with the ProcessObjectsLOD vtable)
// Registers the exit-time destructor of that ProcessObjectsLOD object.
int RegisterExitDestructor_ProcessObjectsLOD()
{
    return atexit_atonexit(atexit_UDObjectsLOD);
}
}   // namespace ns_init_UDObjectsLOD

// @f4 0x142aa47b0
namespace ns_init_bDegradeDetachedTextures {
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
extern Setting bDegradeDetachedTextures_2;   // INISetting "bDegradeDetachedTextures:General"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bDegradeDetachedTextures();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bDegradeDetachedTextures:General": registers it with the INISettingCollection.
// src: STRING "bDegradeDetachedTextures:General" (the key of the setting at bDegradeDetachedTextures_2)
void InitINISetting_bDegradeDetachedTextures_General()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bDegradeDetachedTextures_2);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_bDegradeDetachedTextures);
}
}   // namespace ns_init_bDegradeDetachedTextures

// @f4 0x142aa4810
namespace ns_init_bForceUpdateDiffuseOnly {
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
extern Setting bForceUpdateDiffuseOnly_2;   // INISetting "bForceUpdateDiffuseOnly:General"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bForceUpdateDiffuseOnly();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bForceUpdateDiffuseOnly:General": registers it with the INISettingCollection.
// src: STRING "bForceUpdateDiffuseOnly:General" (the key of the setting at bForceUpdateDiffuseOnly_2)
void InitINISetting_bForceUpdateDiffuseOnly_General()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bForceUpdateDiffuseOnly_2);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_bForceUpdateDiffuseOnly);
}
}   // namespace ns_init_bForceUpdateDiffuseOnly

// @f4 0x142aa4870
namespace ns_init_bhkConvert_fBS2HkScaleSC_TextureManager {
extern float fHk2BSScaleSC_TextureManager;
extern float fBS2HkScaleSC_TextureManager;

float init_bhkConvert_fBS2HkScaleSC_TextureManager()
{
    fBS2HkScaleSC_TextureManager = 1.0f / fHk2BSScaleSC_TextureManager;
    return 1.0f / fHk2BSScaleSC_TextureManager;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_TextureManager

// @f4 0x142aa4890
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TextureManager {
extern float DEG_15_TextureManager;
extern float fMaxAngleToConsiderForwardC_TextureManager;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TextureManager()
{
    fMaxAngleToConsiderForwardC_TextureManager = DEG_15_TextureManager;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TextureManager

// @f4 0x142aa48b0
namespace ns_init_Movement_Constants_fSmallAngleS_TextureManager {
extern float DEG_1_TextureManager;
extern float fSmallAngleS_TextureManager;

void init_Movement_Constants_fSmallAngleS_TextureManager()
{
    fSmallAngleS_TextureManager = DEG_1_TextureManager;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_TextureManager

// @f4 0x142aa48d0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TextureManager {
extern float DEG_1_TextureManager;
extern float fSmallAngleSpeedS_TextureManager;

void init_Movement_Constants_fSmallAngleSpeedS_TextureManager()
{
    fSmallAngleSpeedS_TextureManager = DEG_1_TextureManager;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TextureManager

// @f4 0x142aa49d0
namespace ns_init_iTextureDegradeDistance0 {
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
extern Setting iTextureDegradeDistance0_2;   // INISetting "iTextureDegradeDistance0:General"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_iTextureDegradeDistance0();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iTextureDegradeDistance0:General": registers it with the INISettingCollection.
// src: STRING "iTextureDegradeDistance0:General" (the key of the setting at iTextureDegradeDistance0_2)
void InitINISetting_iTextureDegradeDistance0_General()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&iTextureDegradeDistance0_2);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_iTextureDegradeDistance0);
}
}   // namespace ns_init_iTextureDegradeDistance0

// @f4 0x142aa4a30
namespace ns_init_iTextureDegradeDistance1 {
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
extern Setting iTextureDegradeDistance1_2;   // INISetting "iTextureDegradeDistance1:General"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_iTextureDegradeDistance1();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iTextureDegradeDistance1:General": registers it with the INISettingCollection.
// src: STRING "iTextureDegradeDistance1:General" (the key of the setting at iTextureDegradeDistance1_2)
void InitINISetting_iTextureDegradeDistance1_General()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&iTextureDegradeDistance1_2);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_iTextureDegradeDistance1);
}
}   // namespace ns_init_iTextureDegradeDistance1

// @f4 0x142aa4a90
namespace ns_init_iTextureUpgradeDistance0 {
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
extern Setting iTextureUpgradeDistance0_2;   // INISetting "iTextureUpgradeDistance0:General"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_iTextureUpgradeDistance0();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iTextureUpgradeDistance0:General": registers it with the INISettingCollection.
// src: STRING "iTextureUpgradeDistance0:General" (the key of the setting at iTextureUpgradeDistance0_2)
void InitINISetting_iTextureUpgradeDistance0_General()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&iTextureUpgradeDistance0_2);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_iTextureUpgradeDistance0);
}
}   // namespace ns_init_iTextureUpgradeDistance0

// @f4 0x142aa4af0
namespace ns_init_iTextureUpgradeDistance1 {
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
extern Setting iTextureUpgradeDistance1_2;   // INISetting "iTextureUpgradeDistance1:General"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_iTextureUpgradeDistance1();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iTextureUpgradeDistance1:General": registers it with the INISettingCollection.
// src: STRING "iTextureUpgradeDistance1:General" (the key of the setting at iTextureUpgradeDistance1_2)
void InitINISetting_iTextureUpgradeDistance1_General()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&iTextureUpgradeDistance1_2);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_iTextureUpgradeDistance1);
}
}   // namespace ns_init_iTextureUpgradeDistance1

// @f4 0x142aa4b50
namespace ns_init_bhkConvert_vBS2HkScaleSC_TextureManager {
extern float fBS2HkScaleSC_TextureManager;
extern float vBS2HkScaleSC_TextureManager;
extern float vBS2HkScaleSC_m128_f32_1_TextureManager;
extern float vBS2HkScaleSC_m128_f32_2_TextureManager;

void init_bhkConvert_vBS2HkScaleSC_TextureManager()
{
	vBS2HkScaleSC_TextureManager = fBS2HkScaleSC_TextureManager;
	vBS2HkScaleSC_m128_f32_1_TextureManager = fBS2HkScaleSC_TextureManager;
	vBS2HkScaleSC_m128_f32_2_TextureManager = fBS2HkScaleSC_TextureManager;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_TextureManager

// @f4 0x142aa4b80
namespace ns_init_bhkConvert_vHk2BSScaleSC_TextureManager {
extern float fHk2BSScaleSC_TextureManager;
extern float vHk2BSScaleSC_TextureManager;
extern float vHk2BSScaleSC_m128_f32_1_TextureManager;
extern float vHk2BSScaleSC_m128_f32_2_TextureManager;

void init_bhkConvert_vHk2BSScaleSC_TextureManager()
{
	vHk2BSScaleSC_TextureManager = fHk2BSScaleSC_TextureManager;
	vHk2BSScaleSC_m128_f32_1_TextureManager = fHk2BSScaleSC_TextureManager;
	vHk2BSScaleSC_m128_f32_2_TextureManager = fHk2BSScaleSC_TextureManager;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_TextureManager
