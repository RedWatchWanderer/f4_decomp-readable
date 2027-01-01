// Functions of game/ai/combat/MuzzleFlash in the original source (src: PDB 1.10.155).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "TESObjectREFR.h"
#include <memory>
#include "MemoryManager.h"
#include <intrin.h>
#include <emmintrin.h>
#include <stdint.h>
#include <atomic>
#include <new>
#include "shared/Collector.h"
#include "shared/EntryManager.h"
#include "shared/Form.h"
#include "shared/ManagedObject.h"
#include "shared/TESObjectWEAP.h"
#include "shared/Counted.h"
#include "enums/BSContainer.h"
#include "types/BGSProjectileData.h"
#include "types/MuzzleFlash.h"
#include "layout/BGSProjectile.h"
#include "layout/BSResource_RHandleType_Entry_BSAnimationDBData.h"
#include "layout/BSResource_RHandleType_Entry_CpuBuffer.h"
#include "layout/BSResource_RHandleType_Entry_NiNode.h"
#include "NiPoint3.h"

// @f4 0x140fc6da0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_MuzzleFlash_lambda_3917b636_operator_call {
struct lambda_3917b636 { int aeNewPriority; };   // the members used here

extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool MuzzleFlash_lambda_3917b636_operator_call(lambda_3917b636* apValue, layout::BSResource_RHandleType_Entry_NiNode* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, aHandle->pEntry, apValue->aeNewPriority);
	return false;
}
}   // namespace ns_MuzzleFlash_lambda_3917b636_operator_call

// @f4 0x140fc6df0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MuzzleFlash_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MuzzleFlash_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_MuzzleFlash_lambda_4b841932_operator_call

// @f4 0x140fc6e40  game/ai/combat/MuzzleFlash.cpp:50
namespace ns_MuzzleFlash_ctor {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refCount;     // 0x08
};

class NiAVObject : public NiRefObject {};
class NiLight : public NiAVObject {};

template <class T> class NiPointer
{
public:
    NiPointer() throw() : m_pObject(0) {}
    void Clear() throw()
    {
        T* p = m_pObject;
        if (p)
        {
            m_pObject = 0;
            if (AtomicDecrement(&p->refCount) == 0)
                p->DeleteThis();
        }
    }
    T* m_pObject;
};

class BGSProjectile;

struct BSPointerHandle_TESObjectREFR
{
    BSPointerHandle_TESObjectREFR() throw() : iBits(0) {}
    BSPointerHandle_TESObjectREFR& operator=(const BSPointerHandle_TESObjectREFR& other) throw() { iBits = other.iBits; return *this; }
    uint32_t iBits;
};

extern const BSPointerHandle_TESObjectREFR BSUntypedPointerHandle_21_5_hNull;      // the null handle

class MuzzleFlash
{
public:
    MuzzleFlash();

    bool bEnabled;                      // 0x00
    bool bMPSEnabled;                   // 0x01
    bool bUpdateLight;                  // 0x02
    float fEnableTimer;                 // 0x04
    float fDurationTimer;               // 0x08
    NiPointer<NiAVObject> spAVObject;   // 0x10
    NiPointer<NiAVObject> spFireNode;   // 0x18
    NiPointer<NiLight> spLight;         // 0x20
    BGSProjectile* pProjectile;         // 0x28
    TESObjectWEAP* pWeaponSource;       // 0x30
    BSPointerHandle_TESObjectREFR hParentReference;   // 0x38
};

// src: PC_PDB_2019 0x140fc6e40
MuzzleFlash::MuzzleFlash()
{
    spAVObject.Clear();
    spLight.Clear();
    pProjectile = 0;
    hParentReference = BSUntypedPointerHandle_21_5_hNull;
    bEnabled = false;
    bUpdateLight = false;
    fEnableTimer = -3.402823466e+38f;
    fDurationTimer = 0.0f;
    spFireNode.Clear();
    bMPSEnabled = false;
    pWeaponSource = 0;
}
}   // namespace ns_MuzzleFlash_ctor

// @f4 0x140fc7180  game/ai/combat/MuzzleFlash.cpp:110
namespace ns_MuzzleFlash_dtor {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }


class NiRefObject
{
public:
    virtual void slot0();
    virtual void DeleteThis();
    volatile long m_uiRefCount;        // 0x08
};

class NiNode;
class NiAVObject
{
public:
    virtual void slot0();
    virtual void DeleteThis();
    volatile long m_uiRefCount;        // 0x08
    unsigned char pad0c[0x28 - 0x0c];
    NiNode* m_pkParent;                // 0x28
    virtual void GetRTTI();
    virtual void slot3();
    virtual void* IsNode();
};

extern void* BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData;
class TaskQueueInterface;
extern TaskQueueInterface* TaskQueueInterface_pInstance;
extern void* BSShaderManager_St;
void BSPrecomputedVisibility_MultiCellVisibilityData_UnregisterDynamicObject(void* owner, NiAVObject* info);
void TaskQueueInterface_QueueNodeDetach(void* owner, NiAVObject* info);
void TESObjectREFR_RemoveMasterParticleAddonNodes(void* target);
void ShadowSceneNode_RemoveLight_NiLight(void* owner, NiRefObject* object);

class MuzzleFlash
{
public:
    void MuzzleFlash_dtor();

    unsigned char bEnabled;
    unsigned char bMPSEnabled;                 // 0x01
    unsigned char pad02[0x10 - 2];
    NiAVObject* spAVObject;              // 0x10
    NiRefObject* spFireNode;      // 0x18
    NiRefObject* spLight;       // 0x20
};

void MuzzleFlash::MuzzleFlash_dtor()
{
    if (spAVObject) {
        BSPrecomputedVisibility_MultiCellVisibilityData_UnregisterDynamicObject(BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData, spAVObject);
        if (spAVObject->m_pkParent)
            TaskQueueInterface_QueueNodeDetach(TaskQueueInterface_pInstance, spAVObject);
        if (bMPSEnabled)
            TESObjectREFR_RemoveMasterParticleAddonNodes(spAVObject->IsNode());
    }
    NiAVObject* a = spAVObject;
    if (a) {
        spAVObject = 0;
        if (AtomicDecrement(&a->m_uiRefCount) == 0)
            a->DeleteThis();
    }
    if (spLight) {
        ShadowSceneNode_RemoveLight_NiLight(BSShaderManager_St, spLight);
        NiRefObject* c = spLight;
        if (c) {
            spLight = 0;
            if (AtomicDecrement(&c->m_uiRefCount) == 0)
                c->DeleteThis();
        }
    }
    NiRefObject* p3 = spLight;
    if (p3 && AtomicDecrement(&p3->m_uiRefCount) == 0)
        p3->DeleteThis();
    NiRefObject* p2 = spFireNode;
    if (p2 && AtomicDecrement(&p2->m_uiRefCount) == 0)
        p2->DeleteThis();
    NiAVObject* p1 = spAVObject;
    if (p1 && AtomicDecrement(&p1->m_uiRefCount) == 0)
        p1->DeleteThis();
}
}   // namespace ns_MuzzleFlash_dtor

// @f4 0x140fc7270  game/ai/combat/MuzzleFlash.cpp:131
namespace ns_MuzzleFlash_Init {
struct MuzzleFlash;
struct NiUpdateData;

struct MuzzleFlash
{
	char pad00[0x10];
	unsigned __int64 spAVObject;
    void Init(unsigned __int64 auiArg1);
};

struct NiUpdateData
{
	float fTime;
	char pad04[0x4];
	unsigned __int64 pCamera;
	unsigned __int64 u10;
	unsigned int FadeNodeDepth;
	char pad1c[0x4];
};

extern float fCellAppTime;
void bhkUtilFunctions_RemoveHavokFromSceneGraph(unsigned __int64);
void MuzzleFlash_Position3D(MuzzleFlash*, unsigned __int64, unsigned int);
void MuzzleFlash_AttachLight(MuzzleFlash*);
void NiTimeController_StartAnimations(unsigned __int64);
void NiAVObject_Update(unsigned __int64, void*);

void MuzzleFlash::Init(unsigned __int64 apParentRef)
{
	NiUpdateData UpdateData;
	unsigned __int64 u102 = spAVObject;
	if (u102)
	{
	bhkUtilFunctions_RemoveHavokFromSceneGraph(u102);
	MuzzleFlash_Position3D(this, apParentRef, 0);
	MuzzleFlash_AttachLight(this);
	NiTimeController_StartAnimations(spAVObject);
	unsigned __int64 u103 = spAVObject;
	float v2 = fCellAppTime - 0.033f;
	UpdateData.pCamera = 0;
	UpdateData.u10 = 1;
	UpdateData.fTime = v2;
	UpdateData.FadeNodeDepth = 0;
	NiAVObject_Update(u103, &UpdateData);
	unsigned __int64 u104 = spAVObject;
	float v4 = fCellAppTime;
	UpdateData.fTime = v4;
	NiAVObject_Update(u104, &UpdateData);
	}
}
}   // namespace ns_MuzzleFlash_Init

// @f4 0x140fc7320  game/ai/combat/MuzzleFlash.cpp:154
namespace ns_MuzzleFlash_Update {
class TESObjectREFR;
struct MuzzleFlash;
struct NiAVObject;
struct Object3;
struct BGSProjectile;

struct MuzzleFlash
{
    unsigned char bEnabled;
    unsigned char bMPSEnabled;
    unsigned char bUpdateLight;
    uint8_t pad3[0x1];
    float fEnableTimer;
    float fDurationTimer;
    uint8_t padc[0x4];
    NiAVObject* spAVObject;
    uint8_t pad18[0x10];
    BGSProjectile* pProjectile;
    void Update(float apArg2, TESObjectREFR* apArg3);
};

struct NiAVObject
{
    virtual void vf0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void vf3();
    virtual void* IsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void* SetAppCulled(bool);
};

struct Object3
{
    uint8_t pad0[0x40];
    int m40;
};

struct BGSProjectile
{
    uint8_t pad0[0xf8];
    int Data_fMuzzleFlashDuration;
};

extern void* BSTSingletonSDMBase_pinstanceS_VATS;
extern float BSTimer_fGlobalTimeMultiplier;
extern void* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;
void TESObjectREFR_AddMasterParticleAddonNodes(void*, int);
void TESObjectREFR_RemoveMasterParticleAddonNodes(void*);
void MuzzleFlash_Position3D(MuzzleFlash*, void*, unsigned char);
void MuzzleFlash_UpdateLight(MuzzleFlash*, int);
unsigned char PlayerCamera_QCameraEquals(void*, int);

void MuzzleFlash::Update(float afDelta, TESObjectREFR* apParentRef)
{
    if (spAVObject == 0)
    {
        return;
    }
    MuzzleFlash_Position3D(this, apParentRef, 1);
    spAVObject->SetAppCulled((bEnabled == 0));
    bool badjust1stPerson;
    if (apParentRef != 0 && apParentRef == TESObjectREFR_pPlayerRefr && PlayerCamera_QCameraEquals(BSTSingletonSDMBase_pinstanceS_PlayerCamera, 0) != 0)
    {
        badjust1stPerson = true;
    }
    else
    {
        badjust1stPerson = false;
    }
    if (bEnabled != 0)
    {
        if (bMPSEnabled == 0)
        {
            void* result4 = spAVObject->IsNode();
            TESObjectREFR_AddMasterParticleAddonNodes(result4, badjust1stPerson);
            bMPSEnabled = 1;
        }
    }
    if (bEnabled == 0 && bMPSEnabled != 0)
    {
        void* result6 = spAVObject->IsNode();
        TESObjectREFR_RemoveMasterParticleAddonNodes(result6);
        bMPSEnabled = 0;
    }
    if (bUpdateLight != 0)
    {
        MuzzleFlash_UpdateLight(this, badjust1stPerson);
    }
    float value11 = afDelta;
    Object3* settings = (Object3*)BSTSingletonSDMBase_pinstanceS_VATS;
    if (settings->m40 == 1 && BSTimer_fGlobalTimeMultiplier > 0.0f)
    {
        value11 = afDelta / BSTimer_fGlobalTimeMultiplier;
    }
    fEnableTimer = fEnableTimer - value11;
    if (bEnabled != 0)
    {
        float value13 = fDurationTimer - value11;
        fDurationTimer = value13;
        if (value13 > 0.0f)
        {
            return;
        }
        BGSProjectile* value12 = pProjectile;
        int value14 = value12->Data_fMuzzleFlashDuration;
        (*(int*)&fEnableTimer) = 0x3dcccccd;
        bEnabled = 0;
        (*(int*)&fDurationTimer) = value14;
        bUpdateLight = 1;
    }
}
}   // namespace ns_MuzzleFlash_Update

// @f4 0x140fc7920  game/ai/combat/MuzzleFlash.cpp:268
void MuzzleFlash_Enable(MuzzleFlash* self)
{
    const float value1 = self->fEnableTimer;
    if (!(!(_mm_cvtss_f32(_mm_setzero_ps()) >= value1))) {
        layout::BGSProjectile* value2 = reinterpret_cast<layout::BGSProjectile*>(self->pProjectile);
        self->bEnabled = true;
        self->bUpdateLight = true;
        const uint32_t value5 = *reinterpret_cast<uint32_t*>(&value2->Data.fMuzzleFlashDuration);
        *reinterpret_cast<uint32_t*>(&self->fDurationTimer) = value5;
        _mm_setzero_ps();
        return;
    }
    _mm_setzero_ps();
}

// @f4 0x140fc7950  game/ai/combat/MuzzleFlash.cpp:308
namespace ns_MuzzleFlash_AttachLight {
struct TESObjectLIGH;
struct SpawnParent;
struct SpawnTemplate;

struct BSLight {
    virtual void Destroy();
    virtual void DeleteThis();

    long m_uiRefCount;
    unsigned char referenceState[0x172];
    bool bTemporary;
};

struct SpawnedObjectPtr {
    BSLight* object;

    void Release()
    {
        BSLight* value = object;
        if (value && _InterlockedDecrement(&value->m_uiRefCount) == 0)
            value->DeleteThis();
    }

    void Set(BSLight* value)
    {
        BSLight* old = object;
        if (old != value)
        {
            if (value)
                _InterlockedIncrement(&value->m_uiRefCount);
            object = value;
            if (old && _InterlockedDecrement(&old->m_uiRefCount) == 0)
                old->DeleteThis();
        }
    }
};

struct BGSProjectile {
    unsigned char sourceState[0xd8];
    TESObjectLIGH* Data_pMuzzleFlashLight;
};

struct MuzzleFlash {
    unsigned char requestState[0x10];
    SpawnTemplate* spAVObject;
    SpawnParent* spFireNode;
    SpawnedObjectPtr spLight;
    BGSProjectile* pProjectile;

    void MuzzleFlash_AttachLight(SpawnParent*);
};

extern float appTimer_fDelta;
extern float fHitEffectThresholdMod_uValue_str;

BSLight* TESObjectLIGH_GenDynamic(TESObjectLIGH* context, SpawnParent* owner, SpawnTemplate* objectTemplate,
    bool createEnabled, bool persistent, bool deferred, SpawnedObjectPtr* secondary,
    float placementOffset, bool canDuplicate);

void MuzzleFlash::MuzzleFlash_AttachLight(SpawnParent*)
{
    if (appTimer_fDelta >= fHitEffectThresholdMod_uValue_str)
        return;

    SpawnTemplate* form = spAVObject;
    if (!form)
        return;

    TESObjectLIGH* context = pProjectile->Data_pMuzzleFlashLight;
    if (!context)
        return;

    SpawnedObjectPtr spbsLight = { 0 };
    spLight.Set(TESObjectLIGH_GenDynamic(context, 0, form, true, false, false, &spbsLight, 0.0f, false));

    BSLight* created = spbsLight.object;
    if (created)
        created->bTemporary = true;
    spbsLight.Release();
}
}   // namespace ns_MuzzleFlash_AttachLight

// @f4 0x140fc7a30  game/ai/combat/MuzzleFlash.cpp:342
namespace ns_MuzzleFlash_UpdateLight {

struct NiLight;

struct MuzzleFlash
{
    bool bEnabled;
    uint8_t pad1[0x1f];
    NiLight* spLight;
    void UpdateLight(bool abPlayerAdjust);
};

struct NiLight
{
    uint8_t pad0[0xa0];
    NiPoint3 m_kWorld_m_Translate;
    uint8_t padac[0x98];
    float m_fDimmer;
};

extern float NiTransform_PlayerAdjust;
extern float NiTransform_PlayerAdjust_y;
extern float NiTransform_PlayerAdjust_z;
extern void* BSShaderManager_St;

void* ShadowSceneNode_GetLight_NiLight(void*, void*);
NiLight* ShadowSceneNode_AddLight_NiLight(void*, void*, unsigned char);

void MuzzleFlash::UpdateLight(bool abPlayerAdjust)
{
    if (spLight == nullptr)
    {
        return;
    }

    if (abPlayerAdjust)
    {
        spLight->m_kWorld_m_Translate = NiPoint3(NiTransform_PlayerAdjust + spLight->m_kWorld_m_Translate.x,
                                    NiTransform_PlayerAdjust_y + spLight->m_kWorld_m_Translate.y,
                                    NiTransform_PlayerAdjust_z + spLight->m_kWorld_m_Translate.z);
    }

    if (bEnabled)
    {
        if (ShadowSceneNode_GetLight_NiLight(BSShaderManager_St, spLight) == nullptr)
        {
            ShadowSceneNode_AddLight_NiLight(BSShaderManager_St, spLight, (unsigned char)1);
        }
    }

    spLight->m_fDimmer = bEnabled ? 1.0f : 0.0f;
}
}   // namespace ns_MuzzleFlash_UpdateLight

// @f4 0x140fc7b00  game/ai/combat/MuzzleFlash.cpp:329
namespace ns_MuzzleFlash_DetachLight {
struct NiLight { char pad00[0x8]; unsigned int m_uiRefCount; };   // the members used here
struct NiPointer_NiLight { NiLight* m_pObject; };   // the members used here
struct MuzzleFlash { char pad00[0x20]; NiPointer_NiLight spLight; };   // the members used here

uint64_t ShadowSceneNode_RemoveLight_NiLight(uint64_t, NiLight*);
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};

extern uint64_t BSShaderManager_St;

void MuzzleFlash_DetachLight(MuzzleFlash* self)
{
    NiLight* value1 = self->spLight.m_pObject;
    if (value1 == 0) {
        return;
    }
    const uint64_t value2 = BSShaderManager_St;
    ShadowSceneNode_RemoveLight_NiLight(value2, value1);
    NiLight* value4 = self->spLight.m_pObject;
    if (value4 == 0) {
        return;
    }
    self->spLight.m_pObject = nullptr;
    const uint32_t atomicValue6 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(&value4->m_uiRefCount)->fetch_sub(1) - 1);
    if (atomicValue6 != 0) {
        return;
    }
    reinterpret_cast<NiRefObject*>(value4)->DeleteThis();
    return;
}
}   // namespace ns_MuzzleFlash_DetachLight

// @f4 0x140fc7c00  game/ai/AIProcess.h:1380
namespace ns_MuzzleFlash_lambda_e0fdcdc5_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int MuzzleFlash_lambda_e0fdcdc5_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_MuzzleFlash_lambda_e0fdcdc5_operator_call

// @f4 0x140fc7c30  game/ai/AIProcess.h:1395
namespace ns_MuzzleFlash_lambda_f54da212_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int MuzzleFlash_lambda_f54da212_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_MuzzleFlash_lambda_f54da212_operator_call

// @f4 0x140fc7c60  bsmain/BSQueuedResourceCollection.h:216
namespace ns_MuzzleFlash_lambda_52853042_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool MuzzleFlash_lambda_52853042_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_BSAnimationDBData* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, aHandle->pEntry, *apValue);
	return false;
}
}   // namespace ns_MuzzleFlash_lambda_52853042_operator_call

// @f4 0x140fc7ce0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_MuzzleFlash_lambda_72c0b50a_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool MuzzleFlash_lambda_72c0b50a_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_CpuBuffer* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, aHandle->pEntry, *apValue);
	return false;
}
}   // namespace ns_MuzzleFlash_lambda_72c0b50a_operator_call

// @f4 0x140fc7d70  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MuzzleFlash_lambda_67f15132_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t Ctrl;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool MuzzleFlash_lambda_67f15132_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->Ctrl & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->Ctrl;
    }
    return true;
}
}   // namespace ns_MuzzleFlash_lambda_67f15132_operator_call

// @f4 0x140fc7dc0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MuzzleFlash_lambda_67f15132_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x140fc7e40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MuzzleFlash_lambda_2b8df501_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool MuzzleFlash_lambda_2b8df501_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_MuzzleFlash_lambda_2b8df501_operator_call

// @f4 0x140fc7e60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MuzzleFlash_lambda_2b8df501_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool MuzzleFlash_lambda_2b8df501_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_MuzzleFlash_lambda_2b8df501_helper_func_cdecl

// @f4 0x140fc7f10  game/ai/AIProcess.h:1441
namespace ns_MuzzleFlash_lambda_db231d64_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int MuzzleFlash_lambda_db231d64_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_MuzzleFlash_lambda_db231d64_operator_call

// @f4 0x140fc7f50  game/ai/AIProcess.h:1453
namespace ns_MuzzleFlash_lambda_9433961b_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int MuzzleFlash_lambda_9433961b_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_MuzzleFlash_lambda_9433961b_operator_call

// @f4 0x140fc7f90  game/ai/AIProcess.h:1441
namespace ns_MuzzleFlash_lambda_0cbf6b6e_operator_call {

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* collector, Form** form);

struct Functor
{
    const uint8_t* formType;
    Collector** collector;

    uint32_t operator()(Form** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add((*collector)->unk00, form);
        return 1;
    }
};

uint32_t MuzzleFlash_lambda_0cbf6b6e_operator_call(Functor* self, Form** arEquippedItem)
{
    return (*self)(arEquippedItem);
}
}   // namespace ns_MuzzleFlash_lambda_0cbf6b6e_operator_call

// @f4 0x142ab5990  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MuzzleFlash {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MuzzleFlash();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MuzzleFlash() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MuzzleFlash);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MuzzleFlash

// @f4 0x142ab59c0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_MuzzleFlash()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142ab59d0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MuzzleFlash {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MuzzleFlash();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MuzzleFlash()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MuzzleFlash);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MuzzleFlash

// @f4 0x142ab59e0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_MuzzleFlash {
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_MuzzleFlash;
void atexit_atonexit(void *object);

void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_MuzzleFlash() { atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_MuzzleFlash); }
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_MuzzleFlash

// @f4 0x142ab59f0  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MuzzleFlash();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MuzzleFlash()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MuzzleFlash);
}

// @f4 0x142ab5a00  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_MuzzleFlash {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_MuzzleFlash();

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_MuzzleFlash()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_MuzzleFlash);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_MuzzleFlash

// @f4 0x142ab5a10  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_MuzzleFlash {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_MuzzleFlash();

void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_MuzzleFlash()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_MuzzleFlash);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_MuzzleFlash

// @f4 0x142ab5a20  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MuzzleFlash {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MuzzleFlash();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MuzzleFlash()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MuzzleFlash);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MuzzleFlash

// @f4 0x142ab5a30  bscore/bscoremath.h:47
namespace ns_init_DEG_15_MuzzleFlash {
extern float DEG_1_MuzzleFlash;
extern float DEG_15_MuzzleFlash;

// Derives one global setting from another at startup.
void init_DEG_15_MuzzleFlash()
{
    DEG_15_MuzzleFlash = DEG_1_MuzzleFlash * 15.0f;
}
}   // namespace ns_init_DEG_15_MuzzleFlash

// @f4 0x142ab5a50  bscore/bscoremath.h:44
namespace ns_init_DEG_1_MuzzleFlash {
extern float DEG_TO_RAD_MuzzleFlash;
extern float DEG_1_MuzzleFlash;

void init_DEG_1_MuzzleFlash()
{
    DEG_1_MuzzleFlash = DEG_TO_RAD_MuzzleFlash;
}
}   // namespace ns_init_DEG_1_MuzzleFlash

// @f4 0x142ab5a70  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_MuzzleFlash[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_MuzzleFlash()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_MuzzleFlash, 0);
}

// @f4 0x142ab5a80  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_MuzzleFlash {
extern float fHk2BSScaleSC_MuzzleFlash;
extern float fBS2HkScaleSC_MuzzleFlash;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_MuzzleFlash()
{
    fBS2HkScaleSC_MuzzleFlash = 1.0f / fHk2BSScaleSC_MuzzleFlash;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_MuzzleFlash

// @f4 0x142ab5aa0  bspathfinding/MovementDefines.h:247
extern float DEG_15_MuzzleFlash;
extern float fMaxAngleToConsiderForwardC_MuzzleFlash;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_MuzzleFlash()
{
    fMaxAngleToConsiderForwardC_MuzzleFlash = DEG_15_MuzzleFlash;
}

// @f4 0x142ab5ac0  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_MuzzleFlash {
extern float DEG_15_MuzzleFlash;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_MuzzleFlash;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_MuzzleFlash()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_MuzzleFlash = DEG_15_MuzzleFlash;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_MuzzleFlash

// @f4 0x142ab5ae0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_MuzzleFlash {
extern float DEG_1_MuzzleFlash;
extern float fSmallAngleS_MuzzleFlash;

void init_Movement_Constants_fSmallAngleS_MuzzleFlash()
{
    fSmallAngleS_MuzzleFlash = DEG_1_MuzzleFlash;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_MuzzleFlash

// @f4 0x142ab5b00  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MuzzleFlash {
extern float DEG_1_MuzzleFlash;
extern float fSmallAngleSpeedS_MuzzleFlash;

void init_Movement_Constants_fSmallAngleSpeedS_MuzzleFlash()
{
    fSmallAngleSpeedS_MuzzleFlash = DEG_1_MuzzleFlash;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MuzzleFlash

// @f4 0x142ab5b20  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_MuzzleFlash {
extern float fBS2HkScaleSC_MuzzleFlash;
extern float vBS2HkScaleSC_MuzzleFlash;
extern float vBS2HkScaleSC_m128_f32_1_MuzzleFlash;
extern float vBS2HkScaleSC_m128_f32_2_MuzzleFlash;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_MuzzleFlash()
{
    vBS2HkScaleSC_MuzzleFlash = fBS2HkScaleSC_MuzzleFlash;
    vBS2HkScaleSC_m128_f32_1_MuzzleFlash = fBS2HkScaleSC_MuzzleFlash;
    vBS2HkScaleSC_m128_f32_2_MuzzleFlash = fBS2HkScaleSC_MuzzleFlash;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_MuzzleFlash

// @f4 0x142ab5b50  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_MuzzleFlash {
extern float fHk2BSScaleSC_MuzzleFlash;
extern float vHk2BSScaleSC_MuzzleFlash;
extern float vHk2BSScaleSC_m128_f32_1_MuzzleFlash;
extern float vHk2BSScaleSC_m128_f32_2_MuzzleFlash;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_MuzzleFlash()
{
    vHk2BSScaleSC_MuzzleFlash = fHk2BSScaleSC_MuzzleFlash;
    vHk2BSScaleSC_m128_f32_1_MuzzleFlash = fHk2BSScaleSC_MuzzleFlash;
    vHk2BSScaleSC_m128_f32_2_MuzzleFlash = fHk2BSScaleSC_MuzzleFlash;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_MuzzleFlash

// @f4 0x142be8af0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MuzzleFlash {
// An object referred to by handle: the low ten bits of the word after the vtable count its references.
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;
};

// One entry of the handle table: the object and the handle's current number.
struct HandleEntry {
    ~HandleEntry()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    NiRefObject* object;
    uint32_t handle;
};

// The handle table.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// Exit-time teardown of the handle table: releases every entry's object, from the last entry to the first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MuzzleFlash()
{
    int32_t remaining = 0x1FFFFF;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; remaining >= 0; --remaining) {
        --entry;
        entry->~HandleEntry();
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MuzzleFlash

// @f4 0x142be8b50
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MuzzleFlash {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::Entr...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MuzzleFlash()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MuzzleFlash

// @f4 0x142be8b60
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_MuzzleFlash {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTr...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_MuzzleFlash()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_MuzzleFlash

// @f4 0x142be8b70
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BS...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MuzzleFlash()
{
}

// @f4 0x142be8b80
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_MuzzleFlash {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSync...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_MuzzleFlash()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_MuzzleFlash

// @f4 0x142be8b90
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_MuzzleFlash {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVis...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_MuzzleFlash()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_MuzzleFlash

// @f4 0x142be8ba0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MuzzleFlash {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSMo...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MuzzleFlash()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MuzzleFlash
