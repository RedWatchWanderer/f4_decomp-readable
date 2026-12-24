// Functions of shared/havok/TESTrapListener in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <stdint.h>
#include <emmintrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <type_traits>

// @f4 0x1406407f0
namespace ns_lambda_3917b636_operator_call_TESTrapListener {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3917b636_operator_call_TESTrapListener(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(&BSTSingletonSDMBase_pinstanceS_4->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_lambda_3917b636_operator_call_TESTrapListener

// @f4 0x140640840
namespace ns_lambda_4b841932_operator_call_TESTrapListener {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(DispatchSink* sink, Record* record);

bool lambda_4b841932_operator_call_TESTrapListener(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_4;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_lambda_4b841932_operator_call_TESTrapListener

// @f4 0x140640890
namespace ns_TrapEntry_Run {
typedef void (*StoredCallback1)(uint64_t, uint64_t, uint64_t, uint64_t);

void TrapEntry_Run(int64_t argument1,uint64_t argument2,uint64_t argument3)

{

  int64_t *value1;

  int64_t *value2;

  value2 = *(int64_t **)(argument1 + 0x20);

  while (value2 != (int64_t *)0x0) {

    value1 = (int64_t *)value2[2];

    (*reinterpret_cast<const StoredCallback1*>((*value2 + 8)))((uint64_t)(value2), (uint64_t)(argument2), (uint64_t)(argument1), (uint64_t)(argument3));

    value2 = value1;

  }

  return;

}
}   // namespace ns_TrapEntry_Run

// @f4 0x140640900
namespace ns_TrapTargetEntry_Run {
extern "C" bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const uint32_t* handle, void** out);

struct Cls {
    uint8_t unk00[0x1c];
    uint32_t unk1c;
};

struct RefCounted {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void TrapTargetEntry_Run(Cls* self, void* a2, void* a3, bool* out)
{
    uint32_t handle = self->unk1c;
    void* result = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&handle, &result);
    void* ptr = result;
    if (ptr != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(ptr);
        reinterpret_cast<void(*)(void*, void*, void*)>(vtbl[0x71])(ptr, a3, self);
        RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl2 = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl2[1])(rc);
        }
    } else {
        *out = true;
    }
}
}   // namespace ns_TrapTargetEntry_Run

// @f4 0x140640d40
namespace ns_ActiveTriggers_ClearCurrentRefs {
extern "C" void BSSpinLock_Lock(BSSpinLock* self, uint32_t flag);
extern "C" void BSTArray_ConditionalRemove_ActiveTriggers_RemoveFoundTrigger_bool(void* self, void* ptr, bool flag);
extern "C" BSSpinLock ActiveTriggers_TriggerDataLock;
extern "C" char ActiveTriggers_ActiveTriggersA;
extern "C" volatile long ActiveTriggers_TriggerDataLock_uiLockCount;

extern "C" void ActiveTriggers_ClearCurrentRefs(void* self)
{
    uint32_t value = *reinterpret_cast<uint32_t*>(self);
    BSSpinLock_Lock(&ActiveTriggers_TriggerDataLock, 0);
    BSTArray_ConditionalRemove_ActiveTriggers_RemoveFoundTrigger_bool(&ActiveTriggers_ActiveTriggersA, &value, false);
    long count = ActiveTriggers_TriggerDataLock_uiLockCount;
    long next = count - 1;
    if (next == 0) {
        ActiveTriggers_TriggerDataLock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange(&ActiveTriggers_TriggerDataLock_uiLockCount, next, count);
    } else {
        _InterlockedDecrement(&ActiveTriggers_TriggerDataLock_uiLockCount);
    }
}
}   // namespace ns_ActiveTriggers_ClearCurrentRefs

// @f4 0x140640ef0
namespace ns_ActiveTriggers_IgnoreActiveTriggerDeletion {
extern __declspec(thread) uint64_t ActiveTriggers_pIgnoreTriggerExitRefr;

void ActiveTriggers_IgnoreActiveTriggerDeletion(uint64_t arg1)
{
    ActiveTriggers_pIgnoreTriggerExitRefr = arg1;
}
}   // namespace ns_ActiveTriggers_IgnoreActiveTriggerDeletion

// @f4 0x140640f20
namespace ns_TESTrapListener_ctor {
// src: PC_PDB_2019 0x140640f20 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class BGSZoneTargetListener
{
public:
    BGSZoneTargetListener();
    virtual ~BGSZoneTargetListener();
    uint8_t pad08[0x8];
};

class bhkTrapListener
{
public:
    bhkTrapListener() : unk08(0) {}
    virtual ~bhkTrapListener();

    uint64_t unk08;   // 08
};

class TESTrapListener : public BGSZoneTargetListener, public bhkTrapListener
{
public:
    TESTrapListener();

    bool bForceUpdateAll;   // 20
};

TESTrapListener::TESTrapListener()
    : BGSZoneTargetListener(), bForceUpdateAll(false)
{
}
}   // namespace ns_TESTrapListener_ctor

// @f4 0x140641000
namespace ns_TESTrapListener_GetListener_TESObjectREFR {
extern "C" void* TESObjectCELL_GetbhkWorld(void* self);

struct Cell {
    uint8_t unk00[0xB8];
    void* cell;
};

extern "C" void* TESTrapListener_GetListener(Cell* self)
{
    if (self != nullptr) {
        void* cell = self->cell;
        if (cell != nullptr) {
            void* world = TESObjectCELL_GetbhkWorld(cell);
            if (world != nullptr) {
                void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(world) + 0x160);
                if (p != nullptr) {
                    return reinterpret_cast<uint8_t*>(p) - 0x10;
                }
            }
        }
    }
    return nullptr;
}
}   // namespace ns_TESTrapListener_GetListener_TESObjectREFR

// @f4 0x140641050
namespace ns_TESTrapListener_CheckTargetValid {
// The state object reached through the owner's slot at 0xe0.  src: reasoned name
struct TargetState {
    char pad00[0x1a];
    uint8_t kind;  // 0x1a
};

// The owner of one target state.  src: reasoned name
struct TargetOwner {
    char pad00[0xe0];
    TargetState* target;  // 0xe0
};

extern "C" bool TESObjectACTI_GetCanInteract(void* arg, TargetOwner* owner);

// Hands the check to the target's own handler for the interactive kind, otherwise succeeds.  src: reasoned name
bool TargetOwner_Check(TargetOwner* owner, void* arg)
{
    if (owner->target->kind == 0x1b)
        return TESObjectACTI_GetCanInteract(arg, owner);
    return true;
}
}   // namespace ns_TESTrapListener_CheckTargetValid

// @f4 0x1406411d0
namespace ns_TESTrapListener_Revert {
// src: PC_PDB_2019 0x1406411d0
// static void TESTrapListener::Revert() (Shared/Havok/TESTrapListener.cpp): under the active-trigger lock, forgets
// every active trap trigger.

// BSTArrayBase / BSTArrayHeapAllocator destructors (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// Storage access and allocator teardown for each allocator kind.
inline void* GetArrayBuffer(const BSTArrayHeapAllocator& arAllocator)
{
    return arAllocator.data;
}

template <unsigned int N>
inline void* GetArrayBuffer(const BSTSmallArrayHeapAllocator<N>& arAllocator)
{
    return arAllocator.GetBuffer();
}

inline void DestroyAllocator(BSTArrayHeapAllocator* apAllocator)
{
    BSTArrayHeapAllocator_dtor(apAllocator);
}

template <unsigned int N>
inline void DestroyAllocator(BSTSmallArrayHeapAllocator<N>*)
{
}

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (GetArrayBuffer(*this)) {
            unsigned int count = this->size;
            T* items = (T*)GetArrayBuffer(*this);
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
        DestroyAllocator(this);
    }

    void Clear(bool abFreeMemory)
    {
        if (GetArrayBuffer(*this)) {
            unsigned int count = this->size;
            T* items = (T*)GetArrayBuffer(*this);
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            if (abFreeMemory)
                this->Deallocate();
            this->size = 0;
        }
    }
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

class ActiveTriggers
{
public:
    // src: PC_PDB_2019 (ActiveTriggers::TrapTriggerInfo, reduced)
    struct TrapTriggerInfo
    {
        void* pTrap;                       // 00
        BSTSmallArray<void*, 1> TargetsA;  // 08
        char unk20[0x28 - 0x20];
    };
};

extern BSTArray<ActiveTriggers::TrapTriggerInfo, BSTArrayHeapAllocator> ActiveTriggers_ActiveTriggersA;   // the active trap triggers
extern BSSpinLock ActiveTriggers_TriggerDataLock;                                                         // their lock

// src: PC_PDB_2019 (TESTrapListener, reduced)
class TESTrapListener
{
public:
    static void Revert();
};

void TESTrapListener::Revert()
{
    ActiveTriggers_TriggerDataLock.Lock();
    ActiveTriggers_ActiveTriggersA.Clear(true);
    ActiveTriggers_TriggerDataLock.Unlock();
}
}   // namespace ns_TESTrapListener_Revert

// @f4 0x1406412a0
namespace ns_TESTrapListener_contactPointAddedCallback {
class TESObjectREFR;
class hknpBSWorld;
class ZoneEntry;

struct hknpBodyId
{
    uint32_t m_serialAndIndex;
};

template <uint32_t A, uint32_t B>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : uiHandle(aRhs.uiHandle) {}
    uint32_t uiHandle;
};

template <class T, class H>
class BSPointerHandle : public H
{
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;                    // +0x00
        uint32_t m_shapeKey;                    // +0x04
        uint16_t m_shapeMaterialId;             // +0x08
        uint32_t m_shapeCollisionFilterInfo;    // +0x0c
        uint64_t m_shapeUserData;               // +0x10
    };

    char m_position[0x10];              // 0x00 hkVector4f
    char m_normal[0x10];                // 0x10 hkVector4f
    float m_fraction;                   // 0x20 hkPadSpu<float>
    BodyInfo m_queryBodyInfo;           // 0x28
    BodyInfo m_hitBodyInfo;             // 0x40
    uint32_t m_queryType;               // 0x58
    uint32_t m_hitResult;               // 0x5c
};

class TESForm
{
public:
    char pad00[0x1a];
    uint8_t formType;                   // 0x1a
};

class TESObjectREFR : public TESForm
{
public:
    ObjectRefHandle GetHandle();

    char pad1b[0xe0 - 0x1b];
    TESForm* pObjectReference;          // 0xe0 (data.objectReference)
};

class TESObjectACTI
{
public:
    static bool GetCanInteract(TESObjectREFR& arActivator, TESObjectREFR& arActionRef);
};

namespace TESHavokUtilities
{
TESObjectREFR* FindBodyIdRef(const hknpBSWorld& arWorld, hknpBodyId aBodyId);
}

class bhkWorld
{
public:
    char pad00[0x60];
    hknpBSWorld* pWorld;                // 0x60
};

class BGSZoneTargetListener
{
public:
    virtual ~BGSZoneTargetListener();
    ZoneEntry* AddZoneTargetPair(const hknpBSWorld& arWorld, const hknpCollisionResult& arCollision, ObjectRefHandle aZone, ObjectRefHandle aTarget, unsigned int auiFlags, bool abAdded);

    void* pad08;
};

class bhkTrapListener
{
public:
    virtual ~bhkTrapListener();
protected:
    virtual bool contactPointAddedCallback(const hknpCollisionResult& arCollision) = 0;
public:
    bhkWorld* pWorld;                   // 0x08
};

class TESTrapListener : public BGSZoneTargetListener, public bhkTrapListener
{
protected:
    virtual bool contactPointAddedCallback(const hknpCollisionResult& arCollision);
public:
    bool bForceUpdateAll;               // 0x20
};

// src: PC_PDB_2019 0x1406412a0
bool TESTrapListener::contactPointAddedCallback(const hknpCollisionResult& arCollision)
{
    const hknpBSWorld& world = *pWorld->pWorld;
    TESObjectREFR* pTrap = TESHavokUtilities::FindBodyIdRef(world, arCollision.m_hitBodyInfo.m_bodyId);
    TESObjectREFR* pTarget = TESHavokUtilities::FindBodyIdRef(world, arCollision.m_queryBodyInfo.m_bodyId);
    bool bResult = false;
    if (pTrap && pTarget) {
        TESObjectREFR* pActor = pTarget->formType == 0x41 ? pTarget : 0;
        if (pActor && (pTrap->pObjectReference->formType != 0x1b || TESObjectACTI::GetCanInteract(*pTarget, *pTrap)))
            bResult = AddZoneTargetPair(world, arCollision, pTrap->GetHandle(), pTarget->GetHandle(), 0, true) != 0;
    }
    return bResult;
}
}   // namespace ns_TESTrapListener_contactPointAddedCallback

// @f4 0x140641510
namespace ns_TESTrapListener_onBodyRemovedSignalImpl {
// src: PC_PDB_2019 0x140641510
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant> {};

// src: Havok body and material layouts
class hknpBody {
public:
    hkTransformf m_transform;
    std::aligned_storage<48, 16>::type m_collisionState;
    uint16_t m_materialId;
    std::aligned_storage<16, 16>::type m_motionState;
};

class hknpMaterial {
public:
    std::aligned_storage<16, 8>::type m_surfaceProperties;
    uint8_t m_triggerType;
    std::aligned_storage<56, 8>::type m_responseProperties;
};

class hknpMaterialLibrary {
public:
    const hknpMaterial& getEntry(uint16_t id) const { return m_entries[id]; }

    std::aligned_storage<40, 8>::type m_libraryState;
    const hknpMaterial* m_entries;
};

// src: PC_PDB_2019 0x1414b2500, 0x1414b2640
class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

struct hknpEventHandlerInput;
struct hknpEvent;

// src: PC_PDB_2019 0x1416a52e0
class hkSignal {
public:
    hkBool unsubscribeInternal(void* object, const void* callback, int callbackSize);
};

template <class Arg1, class Arg2>
class hkSignal2 : public hkSignal {
public:
    template <class Object, class Callback>
    bool hasSubscription(Object* object, Callback callback);

    void unsubscribe(void* object, void (*callback)(Arg1, Arg2)) {
        unsubscribeInternal(object, &callback, sizeof(callback));
    }
};

struct hknpEventSignal : hkSignal2<const hknpEventHandlerInput&, const hknpEvent&> {};

// src: PC_PDB_2019 0x1414c1bb0
struct hknpEventType {
    enum Enum { CONTACT };
};

class hknpWorld {
public:
    const hknpBody& getBody(hknpBodyId id) const {
        m_threadSafetyCheck.acquireReadAccess();
        const hknpBody& body = m_bodies[static_cast<int>(id.value())];
        m_threadSafetyCheck.releaseReadAccess();
        return body;
    }

    const hknpMaterialLibrary* getMaterialLibrary() const {
        m_threadSafetyCheck.acquireReadAccess();
        const hknpMaterialLibrary* library = m_materialLibrary;
        m_threadSafetyCheck.releaseReadAccess();
        return library;
    }

    hknpEventSignal& getEventSignal(hknpEventType::Enum eventType, hknpBodyId id);

    std::aligned_storage<32, 8>::type m_worldObjectState;
    hknpBody* m_bodies;
    std::aligned_storage<1440, 8>::type m_simulationState;
    const hknpMaterialLibrary* m_materialLibrary;
    std::aligned_storage<192, 8>::type m_libraryAndDispatchState;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

class hknpBSWorld : public hknpWorld {};

// src: PC_PDB_2019 0x140640ae0, 0x140641850, 0x1406426a0
class TESObjectREFR;

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public Handle {};

namespace ActiveTriggers {
void ContactEvent(const hknpEventHandlerInput& input, const hknpEvent& event);

struct TrapBodiesStorage {
    uint32_t capacity;
    union {
        hknpBodyId* heapBodies;
        uint32_t inlineBodies[2];
    };
};

struct TrapTriggerInfo {
    BSPointerHandle<TESObjectREFR> trigger;
    TrapBodiesStorage bodiesStorage;
    uint32_t bodyCount;
    uint64_t triggerState;

    int FindBody(hknpBodyId id) const {
        int found = -1;
        for (uint32_t index = 0; index < bodyCount && found == -1; ++index) {
            const uint32_t* bodies = bodiesStorage.inlineBodies;
            if ((bodiesStorage.capacity & 0x80000000) == 0)
                bodies = reinterpret_cast<const uint32_t*>(bodiesStorage.heapBodies);
            if (bodies[index] == id.value())
                found = index;
        }
        return found;
    }
};

class TrapTriggerInfoArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    const TrapTriggerInfo* begin() const {
        const auto* first = static_cast<const TrapTriggerInfo*>(data);
        if (!size)
            first = nullptr;
        return first;
    }

    const TrapTriggerInfo* end() const {
        if (!size)
            return nullptr;
        return static_cast<const TrapTriggerInfo*>(data) + size;
    }
};
}

extern ActiveTriggers::TrapTriggerInfoArray ActiveTriggers_ActiveTriggersA;
extern BSSpinLock ActiveTriggers_TriggerDataLock;

// src: PC_PDB_2019 0x141b13830, 0x141b138a0
class BSTObjectArenaScrapAllocBase {
public:
    BSTObjectArenaScrapAllocBase();

    void* scrapHeap;
};

struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
    explicit BSTObjectArenaScrapAlloc(uint32_t alignment) : allocationCount(0), alignment(alignment) {}

    void* Allocate(unsigned int bytes) const;

    uint32_t allocationCount;
    uint32_t alignment;
};

// src: PC_PDB_2019 0x1400ab100, 0x1403dded0
template <class T>
class BSTScrapSet {
public:
    struct Entry;
};

template <class Key, class Value, class Entry, class Allocator, int NodeSize, int Flags>
class BSTBTreePolicy : public Allocator {
public:
    struct Node {
        std::aligned_storage<32, 8>::type keys;
        Node* child;
        std::aligned_storage<64, 8>::type entries;
        uint32_t count;
    };

    BSTBTreePolicy() : Allocator(8), root(0), lastNode(0) {
        Node* node = static_cast<Node*>(this->Allocate(NodeSize));
        node->count = 0;
        node->child = 0;
        root = node;
    }

    bool SetAtImpl(const Key& key, const Value& value);

    Node* root;
    Node* lastNode;
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;
typedef BSTBTreePolicy<ObjectRefHandle, ObjectRefHandle, BSTScrapSet<ObjectRefHandle>::Entry,
                       BSTObjectArenaScrapAlloc, 128, 0> TriggerSet;

// src: PC_PDB_2019 0x140642cc0
struct RemoveBodyFromTrigger {
    const hknpBody& body;
};

template <class Callback>
struct TriggerVisitor {
    const Callback& callback;
};

void BSTBTreePolicy_IterateNode_TESTrapListener(TriggerSet::Node* node, const void* visitor);
void BSTBTreePolicy_dtor_ExtraDataList(TriggerSet* set);

// src: PC_PDB_2019 0x140641510
class TESTrapListener {
protected:
    virtual void onBodyRemovedSignalImpl(hknpBSWorld* apWorld, hknpBodyId aBodyID);
};

// src: PC_PDB_2019 0x140641510
void TESTrapListener::onBodyRemovedSignalImpl(hknpBSWorld* apWorld, hknpBodyId aBodyID) {
    const hknpBody& body = apWorld->getBody(aBodyID);
    const hknpMaterialLibrary* materials = apWorld->getMaterialLibrary();
    if (materials->getEntry(body.m_materialId).m_triggerType != 0) {
        hknpEventSignal& signal = apWorld->getEventSignal(hknpEventType::CONTACT, aBodyID);
        if (signal.hasSubscription(static_cast<void*>(0), ActiveTriggers::ContactEvent))
            signal.unsubscribe(0, ActiveTriggers::ContactEvent);
    }

    ActiveTriggers_TriggerDataLock.Lock();
    TriggerSet triggerSet;
    auto entry = ActiveTriggers_ActiveTriggersA.begin();
    const auto end = ActiveTriggers_ActiveTriggersA.end();
    for (; entry != end; ++entry) {
        if (entry->FindBody(aBodyID) != -1)
            triggerSet.SetAtImpl(entry->trigger, entry->trigger);
    }

    const RemoveBodyFromTrigger removeBody = {body};
    TriggerVisitor<RemoveBodyFromTrigger> visitor = {removeBody};
    if (triggerSet.root)
        BSTBTreePolicy_IterateNode_TESTrapListener(triggerSet.root, &visitor);
    BSTBTreePolicy_dtor_ExtraDataList(&triggerSet);
    ActiveTriggers_TriggerDataLock.Unlock();
}
}   // namespace ns_TESTrapListener_onBodyRemovedSignalImpl

// @f4 0x140641740
namespace ns_TESTrapListener_onBodyAddedSignalImpl {
struct hknpBodyId
{
    int m_serialAndIndex;
};

struct hknpEventHandlerInput;
struct hknpEvent;

namespace hknpEventType
{
    enum Enum
    {
        kContactImpulse = 0
    };
}

namespace ActiveTriggers
{
    void ContactEvent(const hknpEventHandlerInput& input, const hknpEvent& event);
}

template <class A, class B>
class hkSignal2
{
public:
    struct Slot;

    template <class T, class Fn>
    bool hasSubscription(T* object, Fn func);

    template <class Fn>
    Slot* subscribe(Fn func, const char* name);
};

struct hknpEventSignal : public hkSignal2<const hknpEventHandlerInput&, const hknpEvent&>
{
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

struct hknpBody
{
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
    unsigned int unk40;
    unsigned int m_collisionFilterInfo;
    unsigned long long unk48;
    unsigned long long unk50;
    unsigned long long unk58;
    unsigned long long unk60;
    unsigned long long unk68;
    unsigned short m_materialId;
    unsigned short unk72;
    unsigned int unk74;
    unsigned long long unk78;
    unsigned long long unk80;
    unsigned long long unk88;
};

struct hknpMaterial
{
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned char m_triggerType;
    unsigned char unk11;
    unsigned short unk12;
    unsigned int unk14;
    unsigned long long unk18;
    unsigned long long unk20;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
    unsigned long long unk40;
    unsigned long long unk48;
};

struct hknpMaterialPalette
{
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    hknpMaterial* m_entries;
};

struct Block64
{
    unsigned long long q0, q1, q2, q3, q4, q5, q6, q7;
};

class hknpWorld
{
public:
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    hknpBody* m_bodies;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
    Block64 blk040;
    Block64 blk080;
    Block64 blk0c0;
    Block64 blk100;
    Block64 blk140;
    Block64 blk180;
    Block64 blk1c0;
    Block64 blk200;
    Block64 blk240;
    Block64 blk280;
    Block64 blk2c0;
    Block64 blk300;
    Block64 blk340;
    Block64 blk380;
    Block64 blk3c0;
    Block64 blk400;
    Block64 blk440;
    Block64 blk480;
    Block64 blk4c0;
    Block64 blk500;
    Block64 blk540;
    Block64 blk580;
    unsigned long long unk5c0;
    hknpMaterialPalette* m_materialPalette;
    unsigned long long unk5d0;
    unsigned long long unk5d8;
    unsigned long long unk5e0;
    unsigned long long unk5e8;
    unsigned long long unk5f0;
    unsigned long long unk5f8;
    Block64 blk600;
    Block64 blk640;
    unsigned long long unk680;
    unsigned long long unk688;
    hknpThreadSafetyCheck m_threadSafetyCheck;

    struct ReadGuard
    {
        hknpThreadSafetyCheck* check;
        ReadGuard(hknpThreadSafetyCheck* c) : check(c) { check->acquireReadAccess(); }
        ~ReadGuard() { check->releaseReadAccess(); }
    };

    const hknpBody& getBody(hknpBodyId bodyId)
    {
        ReadGuard g(&m_threadSafetyCheck);
        return m_bodies[bodyId.m_serialAndIndex];
    }

    const hknpMaterialPalette* getMaterialPalette()
    {
        ReadGuard g(&m_threadSafetyCheck);
        return m_materialPalette;
    }
    hknpEventSignal& getEventSignal(hknpEventType::Enum type, hknpBodyId bodyId);
};

class hknpBSWorld : public hknpWorld
{
};

class bhkCollisionFilter
{
public:
    Block64 blk000;
    Block64 blk040;
    Block64 blk080;
    Block64 blk0c0;
    Block64 blk100;
    Block64 blk140;
    Block64 blk180;
    Block64 blk1c0;
    Block64 blk200;
    Block64 blk240;
    Block64 blk280;
    Block64 blk2c0;
    Block64 blk300;
    Block64 blk340;
    unsigned long long unk380;
    unsigned long long unk388;
    unsigned long long unk390;
    unsigned long long unk398;
    unsigned long long m_trapLayerMask;
};

extern bhkCollisionFilter* BSTSingletonSDMBase_pinstanceS_53;

class TESTrapListener
{
protected:
    virtual void onBodyAddedSignalImpl(hknpBSWorld* apWorld, hknpBodyId aBodyID);
};

// src: PC_PDB_2019 0x140641740
void TESTrapListener::onBodyAddedSignalImpl(hknpBSWorld* apWorld, hknpBodyId aBodyID)
{
    const hknpBody& body = apWorld->getBody(aBodyID);
    const hknpMaterialPalette* palette = apWorld->getMaterialPalette();
    if (palette->m_entries[body.m_materialId].m_triggerType != 0)
    {
        unsigned int filterInfo = body.m_collisionFilterInfo;
        hknpEventSignal& signal = apWorld->getEventSignal(hknpEventType::kContactImpulse, aBodyID);
        unsigned int layer = filterInfo & 0x7f;
        if ((BSTSingletonSDMBase_pinstanceS_53->m_trapLayerMask & (1ULL << layer)) != 0)
        {
            if (!signal.hasSubscription<void>(0, &ActiveTriggers::ContactEvent))
            {
                signal.subscribe(&ActiveTriggers::ContactEvent, "TrapListener");
            }
        }
    }
}
}   // namespace ns_TESTrapListener_onBodyAddedSignalImpl

// @f4 0x140641850
namespace ns_ActiveTriggers_CompareTrapTriggerInfo {
struct Value
{
    uint32_t component1;
    uint32_t component2;
};

bool ActiveTriggers_CompareTrapTriggerInfo(const Value& left, const Value& right)
{
    return (left.component2 == right.component2)
        && (left.component1 == right.component1);
}
}   // namespace ns_ActiveTriggers_CompareTrapTriggerInfo
