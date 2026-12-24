// Functions of game/ai/combat/MuzzleFlash in the original source (src: PDB 1.10.155).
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

// @f4 0x140fc6da0
namespace ns_MuzzleFlash_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool MuzzleFlash_lambda_3917b636_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_MuzzleFlash_lambda_3917b636_operator_call

// @f4 0x140fc6df0
namespace ns_MuzzleFlash_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MuzzleFlash_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_MuzzleFlash_lambda_4b841932_operator_call

// @f4 0x140fc6e40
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
class TESObjectWEAP;

struct ObjectRefHandle
{
    ObjectRefHandle() throw() : id(0) {}
    ObjectRefHandle& operator=(const ObjectRefHandle& other) throw() { id = other.id; return *this; }
    uint32_t id;
};

extern const ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;      // the null handle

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
    ObjectRefHandle hParentReference;   // 0x38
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

// @f4 0x140fc7180
namespace ns_MuzzleFlash_dtor {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class Counted
{
public:
    virtual void slot0();
    virtual void DeleteThis();
    volatile long count;        // 0x08
    uint32_t pad0c;
    virtual void slot2();
    virtual void slot3();
    virtual void* GetTarget();  // slot 4
};

class CountedBase
{
public:
    virtual void slot0();
    virtual void DeleteThis();
    volatile long count;        // 0x08
};

class Info
{
public:
    virtual void slot0();
    virtual void DeleteThis();
    volatile long count;        // 0x08
    unsigned char pad0c[0x28 - 0x0c];
    void* extra;                // 0x28
    virtual void slot2();
    virtual void slot3();
    virtual void* GetTarget();
};

extern void* BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData;
extern void* TaskQueueInterface_pInstance;
extern void* BSShaderManager_St;
void BSPrecomputedVisibility_MultiCellVisibilityData_UnregisterDynamicObject(void* owner, Info* info);
void TaskQueueInterface_QueueNodeDetach(void* owner, Info* info);
void TESObjectREFR_RemoveMasterParticleAddonNodes(void* target);
void ShadowSceneNode_RemoveLight_NiLight(void* owner, CountedBase* object);

class Holder
{
public:
    void MuzzleFlash_dtor();

    unsigned char pad00;
    unsigned char flag;                 // 0x01
    unsigned char pad02[0x10 - 2];
    Info* first;              // 0x10
    CountedBase* second;      // 0x18
    CountedBase* third;       // 0x20
};

void Holder::MuzzleFlash_dtor()
{
    if (first) {
        BSPrecomputedVisibility_MultiCellVisibilityData_UnregisterDynamicObject(BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData, first);
        if (first->extra)
            TaskQueueInterface_QueueNodeDetach(TaskQueueInterface_pInstance, first);
        if (flag)
            TESObjectREFR_RemoveMasterParticleAddonNodes(first->GetTarget());
    }
    Info* a = first;
    if (a) {
        first = 0;
        if (AtomicDecrement(&a->count) == 0)
            a->DeleteThis();
    }
    if (third) {
        ShadowSceneNode_RemoveLight_NiLight(BSShaderManager_St, third);
        CountedBase* c = third;
        if (c) {
            third = 0;
            if (AtomicDecrement(&c->count) == 0)
                c->DeleteThis();
        }
    }
    CountedBase* p3 = third;
    if (p3 && AtomicDecrement(&p3->count) == 0)
        p3->DeleteThis();
    CountedBase* p2 = second;
    if (p2 && AtomicDecrement(&p2->count) == 0)
        p2->DeleteThis();
    Info* p1 = first;
    if (p1 && AtomicDecrement(&p1->count) == 0)
        p1->DeleteThis();
}
}   // namespace ns_MuzzleFlash_dtor

// @f4 0x140fc7270
namespace ns_MuzzleFlash_Init {
struct Object;
struct Localm28;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
};

struct Localm28
{
	float f0;
	char pad04[0x4];
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned int u18;
	char pad1c[0x4];
};

extern float fCellAppTime;
void bhkUtilFunctions_RemoveHavokFromSceneGraph(unsigned __int64);
void MuzzleFlash_Position3D(Object*, unsigned __int64, unsigned int);
void MuzzleFlash_AttachLight(Object*);
void NiTimeController_StartAnimations(unsigned __int64);
void NiAVObject_Update(unsigned __int64, void*);

void MuzzleFlash_Init(Object* apThis, unsigned __int64 auiArg1)
{
	Localm28 kLocalm28;
	unsigned __int64 v0 = apThis->u10;
	if (v0)
	{
	bhkUtilFunctions_RemoveHavokFromSceneGraph(v0);
	MuzzleFlash_Position3D(apThis, auiArg1, 0);
	MuzzleFlash_AttachLight(apThis);
	NiTimeController_StartAnimations(apThis->u10);
	unsigned __int64 v1 = apThis->u10;
	float v2 = fCellAppTime - 0.033f;
	kLocalm28.u8 = 0;
	kLocalm28.u10 = 1;
	kLocalm28.f0 = v2;
	kLocalm28.u18 = 0;
	NiAVObject_Update(v1, &kLocalm28);
	unsigned __int64 v3 = apThis->u10;
	float v4 = fCellAppTime;
	kLocalm28.f0 = v4;
	NiAVObject_Update(v3, &kLocalm28);
	}
}
}   // namespace ns_MuzzleFlash_Init

// @f4 0x140fc7320
namespace ns_MuzzleFlash_Update {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    unsigned char m0;
    unsigned char m1;
    unsigned char m2;
    uint8_t pad3[0x1];
    float m4;
    float m8;
    uint8_t padc[0x4];
    Object2* m10;
    uint8_t pad18[0x10];
    Object4* m28;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void* vf45(bool);
};

struct Object3
{
    uint8_t pad0[0x40];
    int m40;
};

struct Object4
{
    uint8_t pad0[0xf8];
    int mf8;
};

extern void* BSTSingletonSDMBase_pinstanceS_VATS;
extern float BSTimer_fGlobalTimeMultiplier;
extern void* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern void* TESObjectREFR_pPlayerRefr;
void TESObjectREFR_AddMasterParticleAddonNodes(void*, int);
void TESObjectREFR_RemoveMasterParticleAddonNodes(void*);
void MuzzleFlash_Position3D(Object*, void*, unsigned char);
void MuzzleFlash_UpdateLight(Object*, int);
unsigned char PlayerCamera_QCameraEquals(void*, int);

void MuzzleFlash_Update(Object* apArg1, float apArg2, void* apArg3)
{
    if (apArg1->m10 == 0)
    {
        return;
    }
    MuzzleFlash_Position3D(apArg1, apArg3, 1);
    apArg1->m10->vf45((apArg1->m0 == 0));
    unsigned char value4;
    if (apArg3 != 0 && apArg3 == TESObjectREFR_pPlayerRefr && PlayerCamera_QCameraEquals(BSTSingletonSDMBase_pinstanceS_PlayerCamera, 0) != 0)
    {
        value4 = 1;
    }
    else
    {
        value4 = 0;
    }
    if (apArg1->m0 != 0)
    {
        if (apArg1->m1 == 0)
        {
            void* result4 = apArg1->m10->vf4();
            TESObjectREFR_AddMasterParticleAddonNodes(result4, value4);
            apArg1->m1 = 1;
        }
    }
    if (apArg1->m0 == 0 && apArg1->m1 != 0)
    {
        void* result6 = apArg1->m10->vf4();
        TESObjectREFR_RemoveMasterParticleAddonNodes(result6);
        apArg1->m1 = 0;
    }
    if (apArg1->m2 != 0)
    {
        MuzzleFlash_UpdateLight(apArg1, value4);
    }
    float value11 = apArg2;
    Object3* settings = (Object3*)BSTSingletonSDMBase_pinstanceS_VATS;
    if (settings->m40 == 1 && BSTimer_fGlobalTimeMultiplier > 0.0f)
    {
        value11 = apArg2 / BSTimer_fGlobalTimeMultiplier;
    }
    apArg1->m4 = apArg1->m4 - value11;
    if (apArg1->m0 != 0)
    {
        float value13 = apArg1->m8 - value11;
        apArg1->m8 = value13;
        if (value13 > 0.0f)
        {
            return;
        }
        Object4* value12 = apArg1->m28;
        int value14 = value12->mf8;
        (*(int*)&apArg1->m4) = 0x3dcccccd;
        apArg1->m0 = 0;
        (*(int*)&apArg1->m8) = value14;
        apArg1->m2 = 1;
    }
}
}   // namespace ns_MuzzleFlash_Update

// @f4 0x140fc7920
namespace ns_MuzzleFlash_Enable {
__m128 MuzzleFlash_Enable(uint64_t arg1)
{
    const float value1 = *reinterpret_cast<const float*>(arg1 + 0x4);
    if (!(!(_mm_cvtss_f32(_mm_setzero_ps()) >= value1))) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
        *reinterpret_cast<uint8_t*>(arg1) = 1;
        *reinterpret_cast<uint8_t*>(arg1 + 0x2) = 1;
        const uint32_t value5 = *reinterpret_cast<const uint32_t*>(value2 + 0xf8);
        *reinterpret_cast<uint32_t*>(arg1 + 0x8) = value5;
        return _mm_setzero_ps();
    }
    return _mm_setzero_ps();
}
}   // namespace ns_MuzzleFlash_Enable

// @f4 0x140fc7950
namespace ns_MuzzleFlash_AttachLight {
struct SpawnContext;
struct SpawnParent;
struct SpawnTemplate;

struct SpawnedObject {
    virtual void Destroy();
    virtual void DeleteThis();

    long referenceCount;
    unsigned char referenceState[0x172];
    bool pendingActivation;
};

struct SpawnedObjectPtr {
    SpawnedObject* object;

    void Release()
    {
        SpawnedObject* value = object;
        if (value && _InterlockedDecrement(&value->referenceCount) == 0)
            value->DeleteThis();
    }

    void Set(SpawnedObject* value)
    {
        SpawnedObject* old = object;
        if (old != value)
        {
            if (value)
                _InterlockedIncrement(&value->referenceCount);
            object = value;
            if (old && _InterlockedDecrement(&old->referenceCount) == 0)
                old->DeleteThis();
        }
    }
};

struct SpawnSource {
    unsigned char sourceState[0xd8];
    SpawnContext* context;
};

struct SpawnRequest {
    unsigned char requestState[0x10];
    SpawnTemplate* objectTemplate;
    SpawnParent* owner;
    SpawnedObjectPtr spawned;
    SpawnSource* source;

    void MuzzleFlash_AttachLight(SpawnParent*);
};

extern float appTimer_fDelta;
extern float fHitEffectThresholdMod_uValue_str;

SpawnedObject* TESObjectLIGH_GenDynamic(SpawnContext* context, SpawnParent* owner, SpawnTemplate* objectTemplate,
    bool createEnabled, bool persistent, bool deferred, SpawnedObjectPtr* secondary,
    float placementOffset, bool canDuplicate);

void SpawnRequest::MuzzleFlash_AttachLight(SpawnParent*)
{
    if (appTimer_fDelta >= fHitEffectThresholdMod_uValue_str)
        return;

    SpawnTemplate* form = objectTemplate;
    if (!form)
        return;

    SpawnContext* context = source->context;
    if (!context)
        return;

    SpawnedObjectPtr secondary = { 0 };
    spawned.Set(TESObjectLIGH_GenDynamic(context, 0, form, true, false, false, &secondary, 0.0f, false));

    SpawnedObject* created = secondary.object;
    if (created)
        created->pendingActivation = true;
    secondary.Release();
}
}   // namespace ns_MuzzleFlash_AttachLight

// @f4 0x140fc7a30
namespace ns_MuzzleFlash_UpdateLight {
struct Vec3
{
    float x;
    float y;
    float z;

    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct Object2;

struct Object
{
    bool bEnabled;
    uint8_t pad1[0x1f];
    Object2* spLight;
};

struct Object2
{
    uint8_t pad0[0xa0];
    Vec3 pos;
    uint8_t padac[0x98];
    float m144;
};

extern float NiTransform_PlayerAdjust;
extern float NiTransform_PlayerAdjust_y;
extern float NiTransform_PlayerAdjust_z;
extern void* BSShaderManager_St;
extern float real_3f800000;

void* ShadowSceneNode_GetLight_NiLight(void*, void*);
Object2* ShadowSceneNode_AddLight_NiLight(void*, void*, unsigned char);

void MuzzleFlash_UpdateLight(Object* apThis, bool abPlayerAdjust)
{
    if (apThis->spLight == nullptr)
    {
        return;
    }

    if (abPlayerAdjust)
    {
        apThis->spLight->pos = Vec3(NiTransform_PlayerAdjust + apThis->spLight->pos.x,
                                    NiTransform_PlayerAdjust_y + apThis->spLight->pos.y,
                                    NiTransform_PlayerAdjust_z + apThis->spLight->pos.z);
    }

    if (apThis->bEnabled)
    {
        if (ShadowSceneNode_GetLight_NiLight(BSShaderManager_St, apThis->spLight) == nullptr)
        {
            ShadowSceneNode_AddLight_NiLight(BSShaderManager_St, apThis->spLight, (unsigned char)1);
        }
    }

    apThis->spLight->m144 = apThis->bEnabled ? real_3f800000 : 0.0f;
}
}   // namespace ns_MuzzleFlash_UpdateLight

// @f4 0x140fc7b00
namespace ns_MuzzleFlash_DetachLight {
uint64_t ShadowSceneNode_RemoveLight_NiLight(uint64_t, uint64_t);
class DispatchInterface_3d {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

extern uint64_t BSShaderManager_St;

void MuzzleFlash_DetachLight(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    if (value1 == 0) {
        return;
    }
    const uint64_t value2 = BSShaderManager_St;
    ShadowSceneNode_RemoveLight_NiLight(value2, value1);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    if (value4 == 0) {
        return;
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = 0;
    const uint32_t atomicValue6 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value4 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue6 != 0) {
        return;
    }
    reinterpret_cast<DispatchInterface_3d*>(value4)->Invoke();
    return;
}
}   // namespace ns_MuzzleFlash_DetachLight

// @f4 0x140fc7c00
namespace ns_MuzzleFlash_lambda_e0fdcdc5_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int MuzzleFlash_lambda_e0fdcdc5_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_MuzzleFlash_lambda_e0fdcdc5_operator_call

// @f4 0x140fc7c30
namespace ns_MuzzleFlash_lambda_f54da212_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int MuzzleFlash_lambda_f54da212_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_MuzzleFlash_lambda_f54da212_operator_call

// @f4 0x140fc7c60
namespace ns_MuzzleFlash_lambda_52853042_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool MuzzleFlash_lambda_52853042_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_MuzzleFlash_lambda_52853042_operator_call

// @f4 0x140fc7ce0
namespace ns_MuzzleFlash_lambda_72c0b50a_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool MuzzleFlash_lambda_72c0b50a_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_MuzzleFlash_lambda_72c0b50a_operator_call

// @f4 0x140fc7d70
namespace ns_MuzzleFlash_lambda_67f15132_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool MuzzleFlash_lambda_67f15132_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_MuzzleFlash_lambda_67f15132_operator_call

// @f4 0x140fc7dc0
namespace ns_MuzzleFlash_lambda_67f15132_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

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
}   // namespace ns_MuzzleFlash_lambda_67f15132_helper_func_cdecl

// @f4 0x140fc7e40
namespace ns_MuzzleFlash_lambda_2b8df501_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool MuzzleFlash_lambda_2b8df501_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_MuzzleFlash_lambda_2b8df501_operator_call

// @f4 0x140fc7e60
namespace ns_MuzzleFlash_lambda_2b8df501_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool MuzzleFlash_lambda_2b8df501_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_MuzzleFlash_lambda_2b8df501_helper_func_cdecl

// @f4 0x140fc7f10
namespace ns_MuzzleFlash_lambda_db231d64_operator_call {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int MuzzleFlash_lambda_db231d64_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, slot);
    return 1;
}
}   // namespace ns_MuzzleFlash_lambda_db231d64_operator_call

// @f4 0x140fc7f50
namespace ns_MuzzleFlash_lambda_9433961b_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int MuzzleFlash_lambda_9433961b_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}
}   // namespace ns_MuzzleFlash_lambda_9433961b_operator_call

// @f4 0x140fc7f90
namespace ns_MuzzleFlash_lambda_0cbf6b6e_operator_call {
struct Form
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector
{
    void* unk00;
};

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

uint32_t MuzzleFlash_lambda_0cbf6b6e_operator_call(Functor* self, Form** form)
{
    return (*self)(form);
}
}   // namespace ns_MuzzleFlash_lambda_0cbf6b6e_operator_call

// @f4 0x142ab5990
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MuzzleFlash {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MuzzleFlash();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MuzzleFlash() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MuzzleFlash);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MuzzleFlash

// @f4 0x142ab59c0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_MuzzleFlash {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_MuzzleFlash()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_MuzzleFlash

// @f4 0x142ab59d0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MuzzleFlash {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MuzzleFlash();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MuzzleFlash()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MuzzleFlash);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MuzzleFlash

// @f4 0x142ab59e0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_MuzzleFlash {
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_MuzzleFlash;
void atexit_atonexit(void *object);

void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_MuzzleFlash() { atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_MuzzleFlash); }
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_MuzzleFlash

// @f4 0x142ab59f0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MuzzleFlash {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MuzzleFlash();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MuzzleFlash()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MuzzleFlash);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MuzzleFlash

// @f4 0x142ab5a00
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_MuzzleFlash {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_MuzzleFlash();

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_MuzzleFlash()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_MuzzleFlash);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_MuzzleFlash

// @f4 0x142ab5a10
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_MuzzleFlash {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_MuzzleFlash();

void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_MuzzleFlash()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_MuzzleFlash);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_MuzzleFlash

// @f4 0x142ab5a20
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MuzzleFlash {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MuzzleFlash();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MuzzleFlash()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MuzzleFlash);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MuzzleFlash

// @f4 0x142ab5a30
namespace ns_init_DEG_15_MuzzleFlash {
extern float DEG_1_MuzzleFlash;
extern float DEG_15_MuzzleFlash;

// Derives one global setting from another at startup.
void init_DEG_15_MuzzleFlash()
{
    DEG_15_MuzzleFlash = DEG_1_MuzzleFlash * 15.0f;
}
}   // namespace ns_init_DEG_15_MuzzleFlash

// @f4 0x142ab5a50
namespace ns_init_DEG_1_MuzzleFlash {
extern float DEG_TO_RAD_MuzzleFlash;
extern float DEG_1_MuzzleFlash;

void init_DEG_1_MuzzleFlash()
{
    DEG_1_MuzzleFlash = DEG_TO_RAD_MuzzleFlash;
}
}   // namespace ns_init_DEG_1_MuzzleFlash

// @f4 0x142ab5a70
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_MuzzleFlash {
extern unsigned char EmptyIdentifierSC_MuzzleFlash[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_MuzzleFlash()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_MuzzleFlash, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_MuzzleFlash

// @f4 0x142ab5a80
namespace ns_init_bhkConvert_fBS2HkScaleSC_MuzzleFlash {
extern float fHk2BSScaleSC_MuzzleFlash;
extern float fBS2HkScaleSC_MuzzleFlash;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_MuzzleFlash()
{
    fBS2HkScaleSC_MuzzleFlash = 1.0f / fHk2BSScaleSC_MuzzleFlash;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_MuzzleFlash

// @f4 0x142ab5aa0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MuzzleFlash {
extern float DEG_15_MuzzleFlash;
extern float fMaxAngleToConsiderForwardC_MuzzleFlash;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_MuzzleFlash()
{
    fMaxAngleToConsiderForwardC_MuzzleFlash = DEG_15_MuzzleFlash;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MuzzleFlash

// @f4 0x142ab5ac0
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_MuzzleFlash {
extern float DEG_15_MuzzleFlash;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_MuzzleFlash;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_MuzzleFlash()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_MuzzleFlash = DEG_15_MuzzleFlash;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_MuzzleFlash

// @f4 0x142ab5ae0
namespace ns_init_Movement_Constants_fSmallAngleS_MuzzleFlash {
extern float DEG_1_MuzzleFlash;
extern float fSmallAngleS_MuzzleFlash;

void init_Movement_Constants_fSmallAngleS_MuzzleFlash()
{
    fSmallAngleS_MuzzleFlash = DEG_1_MuzzleFlash;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_MuzzleFlash

// @f4 0x142ab5b00
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MuzzleFlash {
extern float DEG_1_MuzzleFlash;
extern float fSmallAngleSpeedS_MuzzleFlash;

void init_Movement_Constants_fSmallAngleSpeedS_MuzzleFlash()
{
    fSmallAngleSpeedS_MuzzleFlash = DEG_1_MuzzleFlash;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MuzzleFlash

// @f4 0x142ab5b20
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

// @f4 0x142ab5b50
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
class HandleRefObject {
public:
    virtual ~HandleRefObject();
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

    HandleRefObject* object;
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
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MuzzleFlash()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MuzzleFlash

// @f4 0x142be8b60
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_MuzzleFlash {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_MuzzleFlash()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_MuzzleFlash

// @f4 0x142be8b70
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MuzzleFlash {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MuzzleFlash()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MuzzleFlash

// @f4 0x142be8b80
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_MuzzleFlash {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_MuzzleFlash()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_MuzzleFlash

// @f4 0x142be8b90
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_MuzzleFlash {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_MuzzleFlash()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_MuzzleFlash

// @f4 0x142be8ba0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MuzzleFlash {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MuzzleFlash()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MuzzleFlash
