// Functions of shared/tesforms/objects/TESObjectDOOR in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "NiRefObject.h"

// @f4 0x14033f100
namespace ns_TESObjectDOOR_ClearRandomTeleportList {
struct FormHeader;
struct DoorTemplateItem;
struct PreviewTransform;
struct MaterialSwap;
struct DestructibleData;
struct Keyword;
struct Terminal;
struct SoundDescriptor;

struct TeleportStorage
{
    FormHeader** destinations;
    uint32_t capacity;
};

struct RandomTeleports
{
    TeleportStorage storage;
    uint32_t count;

    void Clear();
};

struct FormHeader
{
    const void* formVtable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint16_t loadState;
    uint8_t formType;
};

struct BoundedDoor
{
    FormHeader form;
    int16_t boundsMin[3];
    int16_t boundsMax[3];
    const void* templateVtable;
    DoorTemplateItem* templateItems;
    uint32_t templateCapacity;
    uint32_t templateCount;
    const char* templateName;
    const void* previewVtable;
    PreviewTransform* previewTransform;
    const void* soundTagVtable;
};

struct DoorModel
{
    const void* vtable;
    const char* path;
    void* textureResources;
    void* materialResources;
    uint32_t* addons;
    uint8_t textureCount;
    uint8_t srgbTextureCount;
    uint8_t addonCount;
    uint8_t materialCount;
    uint8_t flags;
    MaterialSwap* materialSwap;
    float colorRemap;
};

struct MagicCasterForm {};
struct MagicTargetForm {};

struct DoorForm
{
    BoundedDoor base;
    const void* nameVtable;
    const char* fullName;
    DoorModel model;
    const void* destructibleVtable;
    DestructibleData* destructibleData;
    const void* openCloseVtable;
    const void* keywordComponentVtable;
    const void* keywordInterfaceVtable;
    Keyword** keywords;
    uint32_t keywordCount;
    const void* terminalVtable;
    Terminal* terminal;
    MagicCasterForm magicCaster;
    MagicTargetForm magicTarget;
    const char* alternateOpenText;
    const char* alternateCloseText;
    SoundDescriptor* openSound;
    SoundDescriptor* closeSound;
    SoundDescriptor* loopSound;
    uint8_t doorFlags;
    RandomTeleports randomTeleports;
};

void BSTArrayHeapAllocator_Deallocate(TeleportStorage* storage);
extern __declspec(thread) int32_t etMemContextS_2;

inline void RandomTeleports::Clear()
{
    if (storage.destinations)
    {
        BSTArrayHeapAllocator_Deallocate(&storage);
        count = 0;
    }
}

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS_2;
        etMemContextS_2 = context;
    }

    void Leave()
    {
        etMemContextS_2 = previous;
    }
};

void TESObjectDOOR_ClearRandomTeleportList(DoorForm* door)
{
    AllocationContextScope scope;
    scope.Enter(0x62);
    door->randomTeleports.Clear();
    scope.Leave();
}
}   // namespace ns_TESObjectDOOR_ClearRandomTeleportList

// @f4 0x14033f3d0
namespace ns_TESObjectDOOR_LinkRandomTeleportDoors {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &other) : x(other.x), y(other.y), z(other.z) {}
  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
};
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
  NiPoint3A(const NiPoint3 &p) : NiPoint3(p) {}
  NiPoint3A(__m128 v) { _mm_store_ps(&x, v); }
  NiPoint3A operator+(const NiPoint3A &rhs) const {
    return _mm_add_ps(_mm_load_ps(&x), _mm_load_ps(&rhs.x));
  }
};
template <unsigned, unsigned> class BSUntypedPointerHandle;
template <class T, class H> class BSPointerHandle {
public:
  unsigned value;
  BSPointerHandle(const BSPointerHandle &rhs) : value(rhs.value) {}
};
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
class DoorTeleportData {
public:
  void *state;
  RefHandle linkedDoor;
  void SetTeleportPosition(const NiPoint3 &);
  void SetTeleportRotation(const NiPoint3 &);
};
class TESObjectDOOR {
  char doorState[0x130];
  unsigned char cFlags;

public:
  static void LinkRandomTeleportDoors(TESObjectREFR *, TESObjectREFR *);
};
class TESObjectREFR {
public:
  char refState[0xc0];
  NiPoint3A angle, location;
  TESObjectDOOR *objectReference;
  DoorTeleportData *GetTeleport() const;
  DoorTeleportData *AddTeleport();
  RefHandle GetHandle();
  NiPoint3 GetDeltaForAngle(float);
};
extern TESObjectREFR *TESObjectREFR_GetRandomTeleportMarker(TESObjectREFR *);
extern float fAutoDoorActivateDistance_uValue_str, fRandomDoorDistance_uValue_str, DEG_TO_RAD_TESObjectDOOR;

// src: PC_PDB_2019 0x14033f3d0
void TESObjectDOOR::LinkRandomTeleportDoors(TESObjectREFR *apDoor1,
                                            TESObjectREFR *apDoor2) {
  if (!apDoor1 || !apDoor2 || apDoor1 == apDoor2)
    return;
  TESObjectDOOR *base1 = apDoor1->objectReference,
                *base2 = apDoor2->objectReference;
  if (!base1 || !base2 || apDoor1->GetTeleport() || apDoor2->GetTeleport())
    return;
  DoorTeleportData *first = apDoor1->AddTeleport(),
                   *second = apDoor2->AddTeleport();
  if (!first || !second)
    return;
  float distance = fRandomDoorDistance_uValue_str;
  float automatic = fAutoDoorActivateDistance_uValue_str + 100.0f;
  if (distance > automatic)
    automatic = distance;
  float turn = DEG_TO_RAD_TESObjectDOOR * 180.0f;

  first->linkedDoor = apDoor2->GetHandle();
  if (TESObjectREFR *marker = TESObjectREFR_GetRandomTeleportMarker(apDoor2)) {
    first->SetTeleportPosition(marker->location);
    first->SetTeleportRotation(marker->angle);
  } else {
    NiPoint3 delta = apDoor2->GetDeltaForAngle(turn);
    if (base2->cFlags & 2)
      delta *= automatic;
    else
      delta *= distance;
    first->SetTeleportPosition(apDoor2->location + NiPoint3A(delta));
    first->SetTeleportRotation(NiPoint3(0, 0, apDoor2->angle.z + turn));
  }

  second->linkedDoor = apDoor1->GetHandle();
  if (TESObjectREFR *marker = TESObjectREFR_GetRandomTeleportMarker(apDoor1)) {
    second->SetTeleportPosition(marker->location);
    second->SetTeleportRotation(marker->angle);
  } else {
    NiPoint3 delta = apDoor1->GetDeltaForAngle(turn);
    if (base1->cFlags & 2)
      delta *= automatic;
    else
      delta *= distance;
    second->SetTeleportPosition(apDoor1->location + NiPoint3A(delta));
    second->SetTeleportRotation(NiPoint3(0, 0, apDoor1->angle.z + turn));
  }
}
}   // namespace ns_TESObjectDOOR_LinkRandomTeleportDoors

// @f4 0x14033f6d0
namespace ns_TESObjectDOOR_BreakTeleportLink {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


void* BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(void*, void*);
void* TESObjectREFR_RemoveTeleport(void*);
Object* TESObjectREFR_GetTeleport(void*);

void TESObjectDOOR_BreakTeleportLink(void* apDoor)
{
    void* tmp;
    int tmp2;
    if (apDoor != 0)
    {
        Object* result = (Object*)TESObjectREFR_GetTeleport(apDoor);
        if (result != 0)
        {
            int value2 = result->m8;
            tmp = 0;
            tmp2 = value2;
            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&tmp2, &tmp);
            Object2* value6 = (Object2*)tmp;
            if (tmp != 0)
            {
                void* value4 = tmp;
                TESObjectREFR_RemoveTeleport(tmp);
                value6 = (Object2*)value4;
            }
            TESObjectREFR_RemoveTeleport(apDoor);
            if (value6 != 0)
            {
                Object3* sub = (Object3*)&value6->m20;
                long result5 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
                if (((result5 - 1) & 0x3ff) == 0)
                {
                    sub->vf1();
                }
            }
        }
    }
}
}   // namespace ns_TESObjectDOOR_BreakTeleportLink

// @f4 0x14033f770
namespace ns_lambda_4635e7ac_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_4635e7ac_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_lambda_4635e7ac_operator_call

// @f4 0x14033f7a0
namespace ns_lambda_30743647_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_30743647_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_lambda_30743647_operator_call

// @f4 0x14033f7c0
namespace ns_GetComponentsDOOR {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object;

struct Object
{
    uint8_t pad0[0xf0];
    unsigned char mf0; // +0xf0
};


void* GetComponentsDOOR(Object* apArg1, int apArg2)
{
    if (apArg2 == 0x52544e43 && apArg1 != 0)
    {
        return &apArg1->mf0;
    }
    return 0;
}
}   // namespace ns_GetComponentsDOOR

// @f4 0x14033f7e0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_DoorLockpick_QEventSource {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState evtSource_TESObjectDOOR;
extern uint32_t S20_TESObjectDOOR;
extern void atexit_DoorLockpick_anonymous_namespace_QEventSource_evtSource();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* DoorLockpick_QEventSource()
{
    const uint32_t initialized = 1;
    if ((S20_TESObjectDOOR & initialized) == 0) {
        S20_TESObjectDOOR |= initialized;
        evtSource_TESObjectDOOR.Initialize();
        atexit_atonexit(&atexit_DoorLockpick_anonymous_namespace_QEventSource_evtSource);
    }
    return &evtSource_TESObjectDOOR;
}
}   // namespace ns_DoorLockpick_QEventSource
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x14033f880
namespace ns_DoorLockpick_NotifyOfLockpick {
uint64_t DoorLockpick_QEventSource();
void BSTEventSource_DoorLockpick_Event_Notify(uint64_t object, uint64_t* values);

void DoorLockpick_NotifyOfLockpick(uint64_t first, uint64_t second)
{
    uint64_t values[2] = { first, second };
    uint64_t object = DoorLockpick_QEventSource();
    BSTEventSource_DoorLockpick_Event_Notify(object, values);
}
}   // namespace ns_DoorLockpick_NotifyOfLockpick

// @f4 0x14033f8b0
namespace ns_HasKeyframedDoorLayer {
extern "C" void BSVisit_TraverseScenegraphNPCollision_lambda_1c064025(void* self, void** out);

extern "C" uint8_t HasKeyframedDoorLayer(void* self)
{
    uint8_t result = 0;
    if (self != nullptr) {
        void* ptr = &result;
        BSVisit_TraverseScenegraphNPCollision_lambda_1c064025(self, &ptr);
        return result;
    }
    return 0;
}
}   // namespace ns_HasKeyframedDoorLayer

// @f4 0x14033f900
namespace ns_lambda_1c064025_operator_call {
struct hknpBodyId  // src: symbol registry
{
	uint32_t serialAndIndex;
};

class CFilter  // src: symbol registry
{
public:
	int32_t GetCollisionLayer() const { return filter & 0x7F; }

	uint32_t filter;
};

class hknpBody  // src: symbol registry
{
public:
	uint8_t  unk00[0x40];
	uint32_t flags;  // 40
};

class bhkNPCollisionObject  // src: RTTI
{
public:
	hknpBodyId GetBodyId() const;
	CFilter GetCollisionFilterInfo() const;
	const hknpBody* GetBody() const;
};

struct BipedLayerCheck
{
	int operator()(bhkNPCollisionObject* a_object);

	bool* result;  // 00
};

int BipedLayerCheck::operator()(bhkNPCollisionObject* a_object)
{
	if (a_object && a_object->GetBodyId().serialAndIndex != 0x7FFFFFFF) {
		CFilter filter = a_object->GetCollisionFilterInfo();
		int32_t layer;
		*result = (a_object->GetBody()->flags & 4) && ((unsigned)((layer = filter.GetCollisionLayer()) - 2) <= 1);
	}
	return *result != false ? 1 : 0;
}
}   // namespace ns_lambda_1c064025_operator_call

// @f4 0x14033f9b0
namespace ns_lambda_2be1e6d6_operator_call {
uint64_t TESForm_GetFile(uint64_t, uint32_t);
uint64_t TESForm_AddCompileIndex(uint64_t, uint64_t);
uint64_t TESForm_GetFormByNumericID(uint32_t);

uint32_t lambda_2be1e6d6_operator_call(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg2);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1);
    *reinterpret_cast<uint32_t*>(value1) = value2;
    if (!(value2 == 0)) {
        if (!(value3 == 0)) {
            const uint64_t callResult1 = TESForm_GetFile(value3, (static_cast<uint32_t>(arg2) | 0xffffffffu));
            TESForm_AddCompileIndex(value1, callResult1);
            const uint32_t value7 = *reinterpret_cast<const uint32_t*>(value1);
            const uint64_t callResult3 = TESForm_GetFormByNumericID(value7);
            *reinterpret_cast<uint64_t*>(arg2) = callResult3;
            if (!(callResult3 != 0)) {
                *reinterpret_cast<uint8_t*>(arg3) = static_cast<uint8_t>(1);
                return 1;
            }
            return 1;
        }
        return 1;
    }
    return 1;
}
}   // namespace ns_lambda_2be1e6d6_operator_call

// @f4 0x14033fc50
namespace ns_ShouldRefMoveWithTransCell {
enum ENUM_FORM_ID { FORM_ID_DUMMY };

class NiObjectNET;

class TESForm
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual NiObjectNET* Get3D();

    char pad08[0x1a - 8];
    uint8_t formType;           // 0x1a
    char pad1b[0xe0 - 0x1b];
    TESForm* pBaseForm;         // 0xe0
};

typedef TESForm TESObjectREFR;

class TESContainer
{
public:
    static bool ContainerCanHoldType(ENUM_FORM_ID aeType);
};

class BSXFlags
{
public:
    static BSXFlags* Find(NiObjectNET* apObject);

    bool IsFlagSet() const { return (iFlags >> 6) & 1; }

    char pad00[0x18];
    uint32_t iFlags;            // 0x18
};

namespace {

// src: PC_PDB_2019 0x14033fc50
bool ShouldRefMoveWithTransCell(TESObjectREFR& arRef)
{
    TESObjectREFR* actor = arRef.formType == 0x41 ? &arRef : 0;
    bool isActor = actor != 0;
    if (isActor)
        return isActor;
    TESForm* base = arRef.pBaseForm;
    if (!TESContainer::ContainerCanHoldType((ENUM_FORM_ID)base->formType) || arRef.pBaseForm->formType == 0x22) {
        if (!arRef.Get3D())
            return false;
        BSXFlags* xflags = BSXFlags::Find(arRef.Get3D());
        if (!xflags || !xflags->IsFlagSet())
            return false;
    }
    return true;
}

}
}   // namespace ns_ShouldRefMoveWithTransCell

// @f4 0x14033fff0
namespace ns_DetachTransitionCell {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast

// src: PDB 1.10.155 (DetachTransitionCell)

class TESObject {};

class TESObjectCELL;

class DoorTeleportData {
public:
    void Copy(DoorTeleportData* source);
    TESObjectCELL* GetCell() const { return cell; }

    TESObjectCELL* cell;
};

class TESObjectCELL : public TESObject {
public:
};

// the real callee, called by address (free form: same registers as the member call)
TESObject* TESObjectCELL_GetFirstRefr_TESObject_bool(TESObjectCELL* self, TESObject* filter, bool skipDisabled);

class TESObjectREFR : public TESObject {
public:
    DoorTeleportData* GetTeleport() const;
    DoorTeleportData* AddTeleport();

    uint8_t reserved[0xe0];
    TESObject* filter;
};

class BGSOpenCloseForm {
public:
    static bool SetOpenState(TESObjectREFR* refr, bool open, bool playAnim);
};

namespace {

void DetachTransitionCell(TESObjectREFR* refr)
{
    DoorTeleportData* teleport = refr->GetTeleport();
    TESObjectCELL* cell = teleport ? teleport->GetCell() : nullptr;
    if (!cell)
        return;

    TESObject* first = TESObjectCELL_GetFirstRefr_TESObject_bool(cell, refr->filter, true);
    if (!first)
        return;

    TESObjectREFR* other = static_cast<TESObjectREFR*>(first);
    DoorTeleportData* target = other->AddTeleport();
    target->Copy(teleport);
    BGSOpenCloseForm::SetOpenState(other, false, true);
}

}  // namespace
}   // namespace ns_DetachTransitionCell

// @f4 0x140344000
namespace ns_BSTEventSource_DoorLockpick_Event_UnregisterSink {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_TESObjectDOOR_3(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_DoorLockpick_Event_UnregisterSink(ObjectLists* lists, ListedObject* object)
{
    if (!object) {
        return;
    }
    BSSpinLock_Lock(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = object;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_RemoveFast_TESObjectDOOR_3(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == object) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_DoorLockpick_Event_UnregisterSink
