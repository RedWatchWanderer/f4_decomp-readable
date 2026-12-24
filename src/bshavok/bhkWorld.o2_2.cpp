// Functions of bshavok/bhkWorld in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "havok_base.h"
#include <stdint.h>
#include <new>

// @f4 0x141d6fcc0
namespace ns_bhkWorld_BuildClothJobsForStep {
namespace BSClothUtils {
struct BSTransformSet;
}

namespace BSClothJobs {
void SolveClothJob(void* apData);
}

namespace BSJobs {
enum SyncType {
    SYNC_NONE,
    SYNC_FENCE,
    SYNC_BARRIER
};

class JobList {
public:
    void AddJob(void (*apFunc)(void*), void* apData, const char* apName);
    void InsertSyncPoint(SyncType aeType);
    void* pJob;
};
}

struct hkMonitorStream {
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};

struct ClothTransformArray {
    BSClothUtils::BSTransformSet** m_data;
    int m_size;
};

struct ClothInstance {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    ClothTransformArray TransformSets;
};

struct ClothEntry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    ClothInstance* pInstance;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

extern unsigned long hkMonitorStream_m_instance;
extern unsigned int bhkWorld_uiNumClothStepsS;
extern int BSClothJobs_ClothJobA_m_size;
extern ClothEntry* BSClothJobs_ClothJobA;
extern const char string_92[];

struct hkMonitorTimerCommand {
    const char* m_commandAndMonitor;
    uint32_t m_time0;
    uint32_t m_time1;
    void setTime() { m_time0 = (uint32_t)__rdtsc(); }
};

static inline void MonitorTimer(hkMonitorStream* apStream, const char* apName)
{
    if (apStream->m_end < apStream->m_capacityMinus16) {
        hkMonitorTimerCommand* pCommand = (hkMonitorTimerCommand*)apStream->m_end;
        pCommand->m_commandAndMonitor = apName;
        pCommand->setTime();
        apStream->m_end = (char*)(pCommand + 1);
    }
}

class bhkWorld {
public:
    void BuildClothJobsForStep(BSJobs::JobList* apJobList, bool (*apFilter)(BSClothUtils::BSTransformSet*));
};

// src: PC_PDB_2019 0x141d6fcc0
void bhkWorld::BuildClothJobsForStep(BSJobs::JobList* apJobList, bool (*apFilter)(BSClothUtils::BSTransformSet*))
{
    hkMonitorStream* pStream = (hkMonitorStream*)TlsGetValue(hkMonitorStream_m_instance);
    MonitorTimer(pStream, "TtbhkWorld::BuildClothJobsForStep");
    if (apJobList) {
        for (unsigned int iIteration = 0; iIteration < bhkWorld_uiNumClothStepsS; ++iIteration) {
            for (int i = 0; i < BSClothJobs_ClothJobA_m_size; ++i) {
                ClothInstance* pInstance = BSClothJobs_ClothJobA[i].pInstance;
                BSClothUtils::BSTransformSet* pSet = pInstance->TransformSets.m_size ? pInstance->TransformSets.m_data[0] : nullptr;
                if (!apFilter || apFilter(pSet)) {
                    apJobList->AddJob(BSClothJobs::SolveClothJob, (void*)(int64_t)i, nullptr);
                }
            }
            if (iIteration < bhkWorld_uiNumClothStepsS - 1) {
                apJobList->InsertSyncPoint(BSJobs::SYNC_FENCE);
                apJobList->InsertSyncPoint(BSJobs::SYNC_BARRIER);
            }
        }
    }
    MonitorTimer(pStream, string_92);
}
}   // namespace ns_bhkWorld_BuildClothJobsForStep

// @f4 0x141d6fe20
namespace ns_bhkWorld_FinishClothStep {
void hclWorld_firePostSimulateCallback(void* target, float value);

struct Object {
    char unk000[0x148];
    void* target;  // 148
};

// src: reasoned; hclWorld_firePostSimulateCallback on the target with 0.016 (one 60 Hz frame), when there is one. Name unknown.
void bhkWorld_FinishClothStep(const Object* object)
{
    void* target = object->target;
    if (target) {
        hclWorld_firePostSimulateCallback(target, 0.016f);
    }
}
}   // namespace ns_bhkWorld_FinishClothStep

// @f4 0x141d7d160
namespace ns_hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpBodyManager_call {
struct Callback {
    void* unk00;   // 00
    void* unk08;   // 08
    void* unk10;   // 10
    void* (*function)(void* a, void* b);  // 18
};

// src: reasoned; calls the stored function with the two arguments. Name unknown.
void* hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpBodyManager_call(const Callback* callback, void* a, void* b)
{
    return callback->function(a, b);
}
}   // namespace ns_hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpBodyManager_call

// @f4 0x141d7d170
namespace ns_hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpConstraintManager_call {
struct Callback {
    void* unk00;   // 00
    void* unk08;   // 08
    void* unk10;   // 10
    void* (*function)(void* a, void* b);  // 18
};

// src: reasoned; calls the stored function with the two arguments (a second callback type). Name unknown.
void* hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpConstraintManager_call(const Callback* callback, void* a, void* b)
{
    return callback->function(a, b);
}
}   // namespace ns_hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpConstraintManager_call

// @f4 0x141d7d180
namespace ns_hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpMotionManager_call {
// Reasoned: a stored callback (function pointer at 0x18).
struct hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpMotionManager_call_Callback
{
    uint8_t unk00[0x18];
    void* (*function)(void* a, void* b); // 0x18

    void* hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpMotionManager_call(void* a, void* b) const;
};

void* hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpMotionManager_call_Callback::hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpMotionManager_call(void* a, void* b) const
{
    return function(a, b);
}
}   // namespace ns_hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpMotionManager_call

// @f4 0x141d7d190
namespace ns_hkSignal2_MemberSlot_call_bhkWorld {
// call: a Havok signal's member slot passes the fired arguments on to its subscriber: it calls the subscribed
// method on the subscribed object (the slot's call, vtable slot 2, named by its placeholder here).
// Written after the Havok 2014.1.0 SDK headers (hkSignalSlots.h and .hxx, hkPtrAndInt.h); private stand-ins of
// those classes until include/ has them. The signal, slot, subscriber and argument types are named by the RTTI of
// this slot's vtable.

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkPtrAndInt.h
template <class PTYPE, class ITYPE = unsigned, ITYPE MASK = 0x3>
class hkPtrAndInt
{
public:
    uintptr_t m_ptrAndInt;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.h
struct hkSlot
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    virtual ~hkSlot() {}
    virtual uint32_t matchMethod(const void* methodData, int methodLength) const = 0;

    mutable SlotList m_next;
    void* m_object;
};

struct hkSignal
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    mutable SlotList m_slots;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.hxx (the two-argument signal)
template <typename P0, typename P1>
struct hkSignal2 : hkSignal
{
    struct Slot : hkSlot
    {
        virtual ~Slot() {}
    };

    template <typename TYPE, typename METHOD>
    struct MemberSlot : Slot
    {
        // call: calls the subscribed method on the subscribed object.
        void call(P0 p0, P1 p1) { (reinterpret_cast<TYPE*>(Slot::m_object)->*m_method)(p0, p1); }

        METHOD m_method;
    };
};

// src: RTTI (type names, from the slot vtable of this signal)
class hknpWorld;  // src: RTTI

// src: RTTI (type name); a private stand-in, its contents are not used here
struct hknpBodyId
{
    uint32_t unknown000;
};

class __single_inheritance bhkTrapListener;  // src: RTTI

template void hkSignal2<hknpWorld*, hknpBodyId>::MemberSlot<bhkTrapListener, void (bhkTrapListener::*)(hknpWorld*, hknpBodyId)>::call(hknpWorld* p0, hknpBodyId p1);
}   // namespace ns_hkSignal2_MemberSlot_call_bhkWorld

// @f4 0x141d7d1b0
namespace ns_hkSignal2_MemberSlot_call_hknpWorld_hknpSolverData_bhkWorld {
struct Object
{
    void hkSignal2_MemberSlot_call_hknpWorld_hknpSolverData_bhkWorld();

    uint8_t unk00[0x10];
    void* context; // 0x10
    void (*callback)(void* context); // 0x18
};

// Calls the callback with the context.
void Object::hkSignal2_MemberSlot_call_hknpWorld_hknpSolverData_bhkWorld()
{
    callback(context);
}
}   // namespace ns_hkSignal2_MemberSlot_call_hknpWorld_hknpSolverData_bhkWorld

// @f4 0x141d7d1c0
namespace ns_hkSignal3_MemberSlot_call_bhkWorld {
class hknpWorld;
class hknpConstraintCinfo;
struct hknpConstraintIdDiscriminant;

// Typed integer handle (hkHandle<hkUint32, 0x7fffffff, Discriminant>).
template <class T, T InvalidValue, class Discriminant>
struct hkHandle
{
    T m_value;
};

typedef hkHandle<uint32_t, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;

// The Bethesda physics world that listens to constraint signals.
class hknpBSWorld
{
public:
    uint8_t data[8];
};

// A signal slot that calls a member function on an object (hkSignal3::MemberSlot).
struct ConstraintMemberSlot
{
    typedef void (hknpBSWorld::*Method)(hknpWorld*, const hknpConstraintCinfo*, hknpConstraintId);

    void* vtable;
    void* next;           // 0x08
    hknpBSWorld* object;  // 0x10
    Method method;        // 0x18

    void hkSignal3_MemberSlot_call_bhkWorld(hknpWorld* world, const hknpConstraintCinfo* cinfo, hknpConstraintId id);
};

// Forwards the signal to the bound member function.
void ConstraintMemberSlot::hkSignal3_MemberSlot_call_bhkWorld(hknpWorld* world, const hknpConstraintCinfo* cinfo, hknpConstraintId id)
{
    (object->*method)(world, cinfo, id);
}
}   // namespace ns_hkSignal3_MemberSlot_call_bhkWorld

// @f4 0x141d7d1e0
namespace ns_hkSignal2_MemberSlot_call_bhkWorld_2 {
// call: a Havok signal's member slot passes the fired arguments on to its subscriber: it calls the subscribed
// method on the subscribed object (the slot's call, vtable slot 2, named by its placeholder here).
// Written after the Havok 2014.1.0 SDK headers (hkSignalSlots.h and .hxx, hkPtrAndInt.h); private stand-ins of
// those classes until include/ has them. The signal, slot, subscriber and argument types are named by the RTTI of
// this slot's vtable.

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkPtrAndInt.h
template <class PTYPE, class ITYPE = unsigned, ITYPE MASK = 0x3>
class hkPtrAndInt
{
public:
    uintptr_t m_ptrAndInt;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.h
struct hkSlot
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    virtual ~hkSlot() {}
    virtual uint32_t matchMethod(const void* methodData, int methodLength) const = 0;

    mutable SlotList m_next;
    void* m_object;
};

struct hkSignal
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    mutable SlotList m_slots;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.hxx (the two-argument signal)
template <typename P0, typename P1>
struct hkSignal2 : hkSignal
{
    struct Slot : hkSlot
    {
        virtual ~Slot() {}
    };

    template <typename TYPE, typename METHOD>
    struct MemberSlot : Slot
    {
        // call: calls the subscribed method on the subscribed object.
        void call(P0 p0, P1 p1) { (reinterpret_cast<TYPE*>(Slot::m_object)->*m_method)(p0, p1); }

        METHOD m_method;
    };
};

// src: RTTI (type names, from the slot vtable of this signal)
class hknpWorld;  // src: RTTI

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkHandle.h
template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE m_value;
};

struct hknpConstraintIdDiscriminant;  // src: RTTI
typedef hkHandle<unsigned int, 0x7FFFFFFF, hknpConstraintIdDiscriminant> hknpConstraintId;

class __single_inheritance hknpBSWorld;  // src: RTTI

template void hkSignal2<hknpWorld*, hknpConstraintId>::MemberSlot<hknpBSWorld, void (hknpBSWorld::*)(hknpWorld*, hknpConstraintId)>::call(hknpWorld* p0, hknpConstraintId p1);
}   // namespace ns_hkSignal2_MemberSlot_call_bhkWorld_2

// @f4 0x141d7d200
namespace ns_hkSignal2_MemberSlot_call_bhkWorld_3 {
// call: a Havok signal's member slot passes the fired arguments on to its subscriber: it calls the subscribed
// method on the subscribed object (the slot's call, vtable slot 2, named by its placeholder here).
// Written after the Havok 2014.1.0 SDK headers (hkSignalSlots.h and .hxx, hkPtrAndInt.h); private stand-ins of
// those classes until include/ has them. The signal, slot, subscriber and argument types are named by the RTTI of
// this slot's vtable.

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkPtrAndInt.h
template <class PTYPE, class ITYPE = unsigned, ITYPE MASK = 0x3>
class hkPtrAndInt
{
public:
    uintptr_t m_ptrAndInt;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.h
struct hkSlot
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    virtual ~hkSlot() {}
    virtual uint32_t matchMethod(const void* methodData, int methodLength) const = 0;

    mutable SlotList m_next;
    void* m_object;
};

struct hkSignal
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    mutable SlotList m_slots;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.hxx (the two-argument signal)
template <typename P0, typename P1>
struct hkSignal2 : hkSignal
{
    struct Slot : hkSlot
    {
        virtual ~Slot() {}
    };

    template <typename TYPE, typename METHOD>
    struct MemberSlot : Slot
    {
        // call: calls the subscribed method on the subscribed object.
        void call(P0 p0, P1 p1) { (reinterpret_cast<TYPE*>(Slot::m_object)->*m_method)(p0, p1); }

        METHOD m_method;
    };
};

// src: RTTI (type names, from the slot vtable of this signal)
class hknpWorld;  // src: RTTI

// src: RTTI (type name); a private stand-in, its contents are not used here
struct hknpBodyId
{
    uint32_t unknown000;
};

class __single_inheritance hknpBSWorld;  // src: RTTI

template void hkSignal2<hknpWorld*, hknpBodyId>::MemberSlot<hknpBSWorld, void (hknpBSWorld::*)(hknpWorld*, hknpBodyId)>::call(hknpWorld* p0, hknpBodyId p1);
}   // namespace ns_hkSignal2_MemberSlot_call_bhkWorld_3

// @f4 0x141d7d270
namespace ns_hkTaskGraph_clear {
class hkTask;

// src: Havok (hkReferencedObject, reduced: 16-bit reference count in the low half of the word at +8, memory size
// and flags in the high half; a size of 0 marks an object that is never freed)
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void deleteThisReferencedObject() const;   // slot 3

    void removeReference() const
    {
        if (m_memSizeAndFlags != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_countAndSize;
                newValue = ((oldValue - 1) ^ oldValue) & 0xffff ^ oldValue;
            } while (_InterlockedCompareExchange(&m_countAndSize, newValue, oldValue) != oldValue);
            if ((short)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union
    {
        mutable volatile long m_countAndSize;   // 08
        struct
        {
            short m_referenceCount;             // 08
            unsigned short m_memSizeAndFlags;   // 0a
        };
    };
};

// src: Havok (hkRefPtr<T>)
template <class T>
class hkRefPtr
{
public:
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

class hkTask : public hkReferencedObject
{
};

// src: Havok (hkContainerHeapAllocator)
struct hkContainerHeapAllocator
{
};

// src: Havok (hkArrayUtil)
namespace hkArrayUtil
{
    template <class T>
    __forceinline void destruct(T* t, int numElements)   // HK_FORCE_INLINE in Havok
    {
        for (int i = numElements - 1; i >= 0; --i)
            t[i].~T();
    }
}

// src: Havok (hkArray<T, Allocator>, reduced to what clear() needs)
template <class T, class Allocator>
class hkArray
{
public:
    __forceinline void clear()   // HK_FORCE_INLINE in Havok
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: PC_PDB_2019 (hkTaskGraph)
class hkTaskGraph
{
public:
    // src: Havok (hkTaskGraph::TaskInfo)
    struct TaskInfo
    {
        hkRefPtr<hkTask> m_task;   // 00
        void* m_userData;          // 08
    };

    // src: Havok (hkTaskGraph::Dependency)
    struct Dependency
    {
        unsigned short m_parentId;
        unsigned short m_childId;
    };

    void clear();

    hkArray<TaskInfo, hkContainerHeapAllocator> m_tasks;                // 00
    hkArray<Dependency, hkContainerHeapAllocator> m_dependencies;       // 10
};

// src: PC_PDB_2019 0x141d7d270
void hkTaskGraph::clear()
{
    m_tasks.clear();
    m_dependencies.clear();
}
}   // namespace ns_hkTaskGraph_clear

// @f4 0x141d7d310
namespace ns_hkArray_clearAndDeallocate_bhkWorld {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_clearAndDeallocate_bhkWorld(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 48);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_bhkWorld

// @f4 0x141d7d370
namespace ns_hkArray_hclFullClothJob_hkContainerHeapAllocator_clearAndDeallocate {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_hclFullClothJob_hkContainerHeapAllocator_clearAndDeallocate(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 64);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hclFullClothJob_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141d7d7f0
namespace ns_bhkBlockStreamAllocator_2048_getBytesUsed {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
};
int bhkBlockStreamAllocator_2048_getBytesUsed(const UnknownRecord* record)
{
    return record->unk2c;
}
}   // namespace ns_bhkBlockStreamAllocator_2048_getBytesUsed

// @f4 0x141d7d850
namespace ns_hkArrayBase_hclFullClothJob_getCapacity {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t hkArrayBase_hclFullClothJob_getCapacity(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace ns_hkArrayBase_hclFullClothJob_getCapacity

// @f4 0x141d7d860
namespace ns_hclClothData_getClothState {
// Reasoned: pointer i of the array at 0x58.
struct hclClothData_getClothState_Object
{
    void* hclClothData_getClothState(int32_t index) const;

    uint8_t unk00[0x58];
    void**  items; // 0x58
};

void* hclClothData_getClothState_Object::hclClothData_getClothState(int32_t index) const
{
    return items[index];
}
}   // namespace ns_hclClothData_getClothState

// @f4 0x141d7d870
namespace ns_hclClothInstance_getCurrentState {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
};
int hclClothInstance_getCurrentState(const UnknownRecord* record)
{
    return record->unk18;
}
}   // namespace ns_hclClothInstance_getCurrentState

// @f4 0x141d7d880
namespace ns_bhkBlockStreamAllocator_2048_getMaxBytesUsed {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
};
int bhkBlockStreamAllocator_2048_getMaxBytesUsed(const UnknownRecord* record)
{
    return record->unk30;
}
}   // namespace ns_bhkBlockStreamAllocator_2048_getMaxBytesUsed

// @f4 0x141d7d890
namespace ns_bhkBlockStreamAllocator_2048_getMemoryStatistics {
namespace hkMemoryAllocator
{
struct MemoryStatistics
{
    long long m_allocated;
    long long m_inUse;
    long long m_peakInUse;
    long long m_available;
    long long m_totalAvailable;
    long long m_largestBlock;
};
}

class hkBlockStreamAllocator
{
public:
    virtual ~hkBlockStreamAllocator();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf30();
    virtual void vf38();
    virtual int getBlockCount() const;
};

template <int BLOCK_SIZE>
class bhkBlockStreamAllocator : public hkBlockStreamAllocator
{
public:
    void getMemoryStatistics(hkMemoryAllocator::MemoryStatistics& statsOut) const;

private:
    uint8_t pad10[0x24];
    volatile int iAllocatedBytes;
    volatile int iMaxAllocatedBytes;
    volatile int iNonRootsOnQueue;
};

template <int BLOCK_SIZE>
void bhkBlockStreamAllocator<BLOCK_SIZE>::getMemoryStatistics(hkMemoryAllocator::MemoryStatistics& statsOut) const
{
    statsOut.m_allocated = getBlockCount();
    statsOut.m_inUse = iAllocatedBytes;
    statsOut.m_peakInUse = iMaxAllocatedBytes;
    statsOut.m_available = getBlockCount() - iAllocatedBytes;
    statsOut.m_totalAvailable = getBlockCount();
    statsOut.m_largestBlock = 0x1000;
}

// src: PC_PDB_2019 0x141d7d890
void bhkBlockStreamAllocator_2048_getMemoryStatistics(bhkBlockStreamAllocator<2048>* obj, hkMemoryAllocator::MemoryStatistics& statsOut)
{
    obj->getMemoryStatistics(statsOut);
}
}   // namespace ns_bhkBlockStreamAllocator_2048_getMemoryStatistics

// @f4 0x141d7d900
namespace ns_hkMultiMap_getNext_Dummy_u_int {
class Dummy;

template <class KEY>
struct hkMultiMapOperations;

template <class KEY, class VAL, class OPS, class ALLOCATOR>
class hkMultiMap
{
public:
    Dummy* getNext(Dummy* iterator, KEY key) const;

private:
    struct MapElement
    {
        KEY key;
        VAL value;
    };

    MapElement* m_elem;
    int m_numElems;
    int m_hashMod;
};

// src: PC_PDB_2019 0x141d7d900
template <>
Dummy* hkMultiMap<unsigned int, unsigned int, hkMultiMapOperations<unsigned int>, hkContainerHeapAllocator>::getNext(
    Dummy* iterator, unsigned int key) const
{
    int index = static_cast<int>(reinterpret_cast<intptr_t>(iterator)) + 1;
    for (;;) {
        for (; index <= m_hashMod; ++index) {
            const unsigned int entryKey = m_elem[index].key;
            if (entryKey == static_cast<unsigned int>(-1)) {
                return reinterpret_cast<Dummy*>(static_cast<intptr_t>(m_hashMod + 1));
            }
            if (entryKey == key) {
                return reinterpret_cast<Dummy*>(static_cast<intptr_t>(index));
            }
        }
        index = 0;
    }
}
}   // namespace ns_hkMultiMap_getNext_Dummy_u_int

// @f4 0x141d7da20
namespace ns_hkMultiMap_insert_u_int_u_int {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

namespace hkMath
{
    template<typename T>
    inline T max2(T x, T y)
    {
        return (x > y) ? x : y;
    }
}

template<typename KEY>
struct hkMultiMapOperations
{
    static hkUint32 hash(KEY key, hkUint32 mod)
    {
        return hkUint32(hkUlong(key) >> 4) * 2654435761U & mod;
    }

    static void invalidate(KEY& key)
    {
        key = KEY(-1);
    }

    static hkBool32 isValid(KEY key)
    {
        return key != KEY(-1);
    }

    static hkBool32 equal(KEY key0, KEY key1)
    {
        return key0 == key1;
    }
};

template<typename KEY, typename VAL, typename OPS, typename Allocator>
class hkMultiMap
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    typedef class Dummy* Iterator;

    enum
    {
        DONT_DEALLOCATE_FLAG = 0x80000000,
        s_minimumCapacity = 8
    };

    enum
    {
        NUM_ELEMS_MASK = 0x7FFFFFFF
    };

protected:
    hkResult resizeTable(int newcap);

public:
    // Adds key/val (duplicate keys are kept).
    // src: PC_PDB_2019 0x141d7da20
    void insert(KEY key, VAL val)
    {
        {
            int numElems = m_numElems & static_cast<int>(NUM_ELEMS_MASK);
            if ((numElems + numElems) > m_hashMod)
            {
                resizeTable(m_hashMod + m_hashMod + 2);
            }
        }

        hkUint32 i;
        for (i = OPS::hash(key, m_hashMod); OPS::isValid(m_elem[i].key); i = (i + 1) & m_hashMod)
        {
        }

        m_numElems += 1;
        m_elem[i].key = key;
        m_elem[i].val = val;
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

struct hkContainerHeapAllocator;

template void hkMultiMap<unsigned int, unsigned int, hkMultiMapOperations<unsigned int>, hkContainerHeapAllocator>::insert(unsigned int key, unsigned int val);
}   // namespace ns_hkMultiMap_insert_u_int_u_int

// @f4 0x141d7daf0
namespace ns_hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpBodyManager_matchMethod {
int hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpBodyManager_matchMethod(void* a, void* b, int c)
{
    if (c == 8)
    {
        void* value = *(void**)((uint8_t*)a + 0x18);
        if (*(void**)b == value)
        {
            return 1;
        }
    }
    return 0;
}
}   // namespace ns_hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpBodyManager_matchMethod

// @f4 0x141d7db10
namespace ns_hkSignal2_GlobalSlot_matchMethod_bhkWorld {
int hkSignal2_GlobalSlot_matchMethod(void* a, void* b, int c)
{
    if (c == 8)
    {
        void* value = *(void**)((uint8_t*)a + 0x18);
        if (*(void**)b == value)
        {
            return 1;
        }
    }
    return 0;
}
}   // namespace ns_hkSignal2_GlobalSlot_matchMethod_bhkWorld

// @f4 0x141d7db30
namespace ns_hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpMotionManager_matchMethod {
int hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpMotionManager_matchMethod(void* a, void* b, int c)
{
    if (c == 8)
    {
        void* value = *(void**)((uint8_t*)a + 0x18);
        if (*(void**)b == value)
        {
            return 1;
        }
    }
    return 0;
}
}   // namespace ns_hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpMotionManager_matchMethod

// @f4 0x141d7db50
namespace ns_hkSignal2_MemberSlot_matchMethod_bhkWorld {
int hkSignal2_MemberSlot_matchMethod_bhkWorld(void* a, void* b, int c)
{
    if (c == 8)
    {
        void* value = *(void**)((uint8_t*)a + 0x18);
        if (*(void**)b == value)
        {
            return 1;
        }
    }
    return 0;
}
}   // namespace ns_hkSignal2_MemberSlot_matchMethod_bhkWorld

// @f4 0x141d7db70
namespace ns_hkSignal2_MemberSlot_matchMethod_bhkWorld_2 {
int hkSignal2_MemberSlot_matchMethod_bhkWorld_2(void* a, void* b, int c)
{
    if (c == 8)
    {
        void* value = *(void**)((uint8_t*)a + 0x18);
        if (*(void**)b == value)
        {
            return 1;
        }
    }
    return 0;
}
}   // namespace ns_hkSignal2_MemberSlot_matchMethod_bhkWorld_2

// @f4 0x141d7db90
namespace ns_hkSignal3_MemberSlot_matchMethod_bhkWorld {
int hkSignal3_MemberSlot_matchMethod_bhkWorld(void* a, void* b, int c)
{
    if (c == 8)
    {
        void* value = *(void**)((uint8_t*)a + 0x18);
        if (*(void**)b == value)
        {
            return 1;
        }
    }
    return 0;
}
}   // namespace ns_hkSignal3_MemberSlot_matchMethod_bhkWorld

// @f4 0x141d7dbb0
namespace ns_hkSignal2_MemberSlot_matchMethod_bhkWorld_3 {
int hkSignal2_MemberSlot_matchMethod_bhkWorld_3(void* a, void* b, int c)
{
    if (c == 8)
    {
        void* value = *(void**)((uint8_t*)a + 0x18);
        if (*(void**)b == value)
        {
            return 1;
        }
    }
    return 0;
}
}   // namespace ns_hkSignal2_MemberSlot_matchMethod_bhkWorld_3

// @f4 0x141d7dbd0
namespace ns_hkSignal2_MemberSlot_matchMethod_bhkWorld_4 {
int hkSignal2_MemberSlot_matchMethod_bhkWorld_4(void* a, void* b, int c)
{
    if (c == 8)
    {
        void* value = *(void**)((uint8_t*)a + 0x18);
        if (*(void**)b == value)
        {
            return 1;
        }
    }
    return 0;
}
}   // namespace ns_hkSignal2_MemberSlot_matchMethod_bhkWorld_4

// @f4 0x141d7dbf0
namespace ns_bhkTrapListener_onBodyAddedSignal {
// An interface with a function in its fifth virtual slot.
struct Interface
{
	virtual void Unk00();
	virtual void Unk08();
	virtual void Unk10();
	virtual void Unk18();
	virtual void Unk20();  // 20
};

// A handle passed by value whose destructor does nothing in this build; the callee owns its copy.
struct Handle
{
	void* m_object;  // 00

	~Handle() {}
};

// Calls the object's fifth virtual function; the handle argument is unused.
void bhkTrapListener_onBodyAddedSignal(Interface* a_object, Handle a_handle)
{
	a_object->Unk20();
}
}   // namespace ns_bhkTrapListener_onBodyAddedSignal

// @f4 0x141d7dc00
namespace ns_bhkTrapListener_onBodyRemovedSignal {
// An interface with a function in its fifth virtual slot.
struct Interface
{
	virtual void Unk00();
	virtual void Unk08();
	virtual void Unk10();
	virtual void Unk18();
	virtual void Unk20();  // 20
};

// A handle passed by value whose destructor does nothing in this build; the callee owns its copy.
struct Handle
{
	void* m_object;  // 00

	~Handle() {}
};

// Calls the object's fourth virtual function; the handle argument is unused.
void bhkTrapListener_onBodyRemovedSignal(Interface* a_object, Handle a_handle)
{
	a_object->Unk18();
}
}   // namespace ns_bhkTrapListener_onBodyRemovedSignal

// @f4 0x141d7dc10
namespace ns_hkMultiMap_remove_u_int_u_int {
// Success/failure result type.  // src: PDB 1.10.155
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

// src: PDB 1.10.155
struct hkResult
{
    hkResultEnum m_enum;
};

// One (key, value) slot of the multi map.  // src: PDB 1.10.155
struct hkMultiMapPair
{
    unsigned int key;
    unsigned int val;
};

// Hash table header of hkMultiMap<unsigned int, unsigned int, ...>.  // src: PDB 1.10.155
struct hkMultiMapUint
{
    hkMultiMapPair* m_elem;
    int m_numElems;
    int m_hashMod;
};

class Dummy;
typedef Dummy* Iterator;

// Removes the pair stored at the given iterator.  // src: PDB 1.10.155
extern "C" void hkMultiMap_remove_bhkWorld(hkMultiMapUint* self, Iterator it);

// Returns the iterator of the pair, or the end iterator when absent.  // src: PDB 1.10.155
static Iterator findKeyWithValue(const hkMultiMapUint* self, unsigned int key, unsigned int val)
{
    for (unsigned int i = (key >> 4) * 2654435761U & self->m_hashMod;
         self->m_elem[i].key != (unsigned int)-1;
         i = (i + 1) & self->m_hashMod)
    {
        const hkMultiMapPair& pair = self->m_elem[i];
        if (pair.key == key && pair.val == val)
        {
            return (Iterator)(unsigned __int64)i;
        }
    }
    return (Iterator)(__int64)(self->m_hashMod + 1);
}

// Removes the pair with this key and value, reporting the outcome.  // src: PDB 1.10.155
// hkMultiMap<unsigned int, unsigned int>::remove(key, val)       // src: PDB 1.10.155
hkResult* hkMultiMap_remove_u_int_u_int(hkMultiMapUint* self, hkResult* result, unsigned int key, unsigned int val)
{
    Iterator it = findKeyWithValue(self, key, val);

    if ((int)(__int64)it <= self->m_hashMod)
    {
        hkMultiMap_remove_bhkWorld(self, it);
        result->m_enum = HK_SUCCESS;
    }
    else
    {
        result->m_enum = HK_FAILURE;
    }
    return result;
}
}   // namespace ns_hkMultiMap_remove_u_int_u_int

// @f4 0x141d7dcb0
namespace ns_hkMultiMap_remove_bhkWorld {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

namespace hkMath
{
    template<typename T>
    inline T max2(T x, T y)
    {
        return (x > y) ? x : y;
    }
}

template<typename KEY>
struct hkMultiMapOperations
{
    static hkUint32 hash(KEY key, hkUint32 mod)
    {
        return hkUint32(hkUlong(key) >> 4) * 2654435761U & mod;
    }

    static void invalidate(KEY& key)
    {
        key = KEY(-1);
    }

    static hkBool32 isValid(KEY key)
    {
        return key != KEY(-1);
    }

    static hkBool32 equal(KEY key0, KEY key1)
    {
        return key0 == key1;
    }
};

template<typename KEY, typename VAL, typename OPS, typename Allocator>
class hkMultiMap
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    typedef class Dummy* Iterator;

    enum
    {
        DONT_DEALLOCATE_FLAG = 0x80000000,
        s_minimumCapacity = 8
    };

    enum
    {
        NUM_ELEMS_MASK = 0x7FFFFFFF
    };

protected:
    hkResult resizeTable(hkMemoryAllocator& alloc, int newcap);

public:
    // Removes the entry at it, shifting later entries of the same run back to close the gap.
    // src: PC_PDB_2019 0x141d7dcb0
    void remove(Iterator it)
    {
        hkUint32 i = static_cast<hkUint32>(reinterpret_cast<hkUlong>(it));

        --m_numElems;
        OPS::invalidate(m_elem[i].key);

        // find lowest free slot
        hkUint32 lo = (i + m_hashMod) & m_hashMod;
        while (OPS::isValid(m_elem[lo].key))
        {
            lo = (lo + m_hashMod) & m_hashMod;
        }
        lo = (lo + 1) & m_hashMod;

        // the slot which has become empty
        hkUint32 empty = i;

        // shift up, closing any gaps we find
        for (i = (i + 1) & m_hashMod; OPS::isValid(m_elem[i].key); i = (i + 1) & m_hashMod)
        {
            hkUint32 hash = OPS::hash(m_elem[i].key, m_hashMod);
            if ((i >= lo) && (hash > empty))
            {
                continue;
            }
            else if ((i < empty) && (hash > empty || hash <= i))
            {
                continue;
            }
            else if (hash > empty && hash < lo)
            {
                continue;
            }
            m_elem[empty].key = m_elem[i].key;
            m_elem[empty].val = m_elem[i].val;
            OPS::invalidate(m_elem[i].key);
            empty = i;
        }
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

struct hkContainerHeapAllocator;

template void hkMultiMap<unsigned int, unsigned int, hkMultiMapOperations<unsigned int>, hkContainerHeapAllocator>::remove(Dummy* it);
}   // namespace ns_hkMultiMap_remove_bhkWorld

// @f4 0x141d7dda0
namespace ns_hkArray_hclFullClothJob_hkContainerHeapAllocator_reserve {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray32 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* hkArray_hclFullClothJob_hkContainerHeapAllocator_reserve(hkArray32* self, int32_t* res, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, hkContainerHeapAllocator_s_alloc, self, (numElem < cap2) ? cap2 : numElem, 0x40);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArray_hclFullClothJob_hkContainerHeapAllocator_reserve

// @f4 0x141d7de00
namespace ns_hkMultiMap_resizeTable_bhkWorld {
// src: PC_PDB_2019 0x141d7de00 hkMultiMap<u32,u32,...>::resizeTable
struct hkResult { int res; };
struct hkAllocObj;
struct hkAllocVT { void* v0; void* (*bufAlloc)(hkAllocObj*, int); void (*bufFree)(hkAllocObj*, void*, int); };
struct hkAllocObj { hkAllocVT* vt; };
extern hkAllocObj hkContainerHeapAllocator_s_alloc;
struct hkPair { uint32_t key; uint32_t value; };
struct hkMultiMapU32 { hkPair* m_elem; int m_numElems; int m_hashMod; };
void hkMultiMap_insert_u_int_u_int(hkMultiMapU32* self, uint32_t key, uint32_t value);
hkResult* hkMultiMap_resizeTable_bhkWorld(hkMultiMapU32* self, hkResult* ret, int newcap)
{
  int numElems = self->m_numElems & 0x80000000;
  int oldcap = self->m_hashMod + 1;
  hkPair* oldElem = self->m_elem;
  hkPair* e = (hkPair*)hkContainerHeapAllocator_s_alloc.vt->bufAlloc(&hkContainerHeapAllocator_s_alloc, newcap * 8);
  if (!e) { ret->res = 1; return ret; }
  self->m_elem = e;
  for (int64_t i = 0; i < newcap; i++) self->m_elem[i].key = 0xffffffff;
  self->m_numElems = 0;
  self->m_hashMod = newcap - 1;
  for (int64_t i = 0; i < oldcap; i++) {
    if (oldElem[i].key != 0xffffffff) hkMultiMap_insert_u_int_u_int(self, oldElem[i].key, oldElem[i].value);
  }
  if (!numElems) hkContainerHeapAllocator_s_alloc.vt->bufFree(&hkContainerHeapAllocator_s_alloc, oldElem, oldcap * 8);
  ret->res = 0;
  return ret;
}
}   // namespace ns_hkMultiMap_resizeTable_bhkWorld

// @f4 0x141d7df20
namespace ns_hkRefPtr_hclBSClothParameterizedWindAction_setAndDontIncrementRefCount {
class hkClass;

// src: Havok 2014.1.0 SDK
namespace hkAtomic {
template <typename T>
inline bool compareAndSwap(T* address, const T& oldValue, const T& newValue) {
    return _InterlockedCompareExchange(reinterpret_cast<long*>(address), static_cast<long>(newValue),
                                       static_cast<long>(oldValue)) == static_cast<long>(oldValue);
}
}

// src: Havok 2014.1.0 SDK
class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

// src: Havok 2014.1.0 SDK
class hkReferencedObject : public hkBaseObject {
public:
    virtual const hkClass* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    int getMemorySizeAndFlags() const {
        return (m_memSizeAndRefCount >> 16) & 0xFFFF;
    }

    void removeReference() const {
        if (getMemorySizeAndFlags() != 0) {
            unsigned int* addr = const_cast<unsigned int*>(&m_memSizeAndRefCount);
            unsigned int oldVal, newVal;
            do {
                oldVal = *addr;
                newVal = (oldVal & 0xFFFF0000) | (((oldVal & 0xFFFF) - 1) & 0xFFFF);
            } while (!hkAtomic::compareAndSwap<unsigned int>(addr, oldVal, newVal));

            if ((newVal & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    unsigned int m_memSizeAndRefCount;
};

// src: Havok 2014.1.0 SDK
template <class TYPE>
class hkRefPtr {
public:
    void setAndDontIncrementRefCount(TYPE* e);

    TYPE* m_pntr;
};

// Releases the object currently held, unless it is the one being set, and takes over the new pointer without
// adding a reference.
// src: Havok 2014.1.0 SDK
template <class TYPE>
void hkRefPtr<TYPE>::setAndDontIncrementRefCount(TYPE* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}

template void hkRefPtr<hkReferencedObject>::setAndDontIncrementRefCount(hkReferencedObject* e);
}   // namespace ns_hkRefPtr_hclBSClothParameterizedWindAction_setAndDontIncrementRefCount

// @f4 0x141d7df90
namespace ns_hkRefPtr_hclBSWorld_setAndDontIncrementRefCount {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_hclBSWorld_setAndDontIncrementRefCount(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace ns_hkRefPtr_hclBSWorld_setAndDontIncrementRefCount

// @f4 0x141d7e000
namespace ns_hkRefPtr_hkTaskQueue_setAndDontIncrementRefCount {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_hkTaskQueue_setAndDontIncrementRefCount(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace ns_hkRefPtr_hkTaskQueue_setAndDontIncrementRefCount

// @f4 0x141d7e070
namespace ns_hkRefPtr_hkbnpPhysicsInterface_setAndDontIncrementRefCount {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_hkbnpPhysicsInterface_setAndDontIncrementRefCount(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace ns_hkRefPtr_hkbnpPhysicsInterface_setAndDontIncrementRefCount

// @f4 0x141d7e0e0
namespace ns_hkRefPtr_hknpBSWorld_setAndDontIncrementRefCount {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_hknpBSWorld_setAndDontIncrementRefCount(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace ns_hkRefPtr_hknpBSWorld_setAndDontIncrementRefCount

// @f4 0x141d7e150
namespace ns_hkRefPtr_hknpBroadPhaseConfig_setAndDontIncrementRefCount {
struct hkRefPtr_hknpBroadPhaseConfig_setAndDontIncrementRefCount_Object {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Destroy();
    volatile long bits;
};

struct hkRefPtr_hknpBroadPhaseConfig_setAndDontIncrementRefCount_Pointer {
    hkRefPtr_hknpBroadPhaseConfig_setAndDontIncrementRefCount_Object* object;
};

// Assigns a new object to the pointer: atomically drops the low 16-bit count of the previous one, destroying it at zero.
void hkRefPtr_hknpBroadPhaseConfig_setAndDontIncrementRefCount(hkRefPtr_hknpBroadPhaseConfig_setAndDontIncrementRefCount_Pointer* pointer, hkRefPtr_hknpBroadPhaseConfig_setAndDontIncrementRefCount_Object* object)
{
    hkRefPtr_hknpBroadPhaseConfig_setAndDontIncrementRefCount_Object* previous = pointer->object;
    if (previous && previous != object && *((uint16_t*)&previous->bits + 1)) {
        long oldBits;
        long newBits;
        do {
            oldBits = previous->bits;
            newBits = (oldBits & 0xffff0000) | ((oldBits - 1) & 0xffff);
        } while (_InterlockedCompareExchange(&previous->bits, newBits, oldBits) != oldBits);
        if ((uint16_t)newBits == 0) {
            previous->Destroy();
        }
    }
    pointer->object = object;
}
}   // namespace ns_hkRefPtr_hknpBroadPhaseConfig_setAndDontIncrementRefCount

// @f4 0x141d7e280
namespace ns_hknpBodyQualityLibrary_updateEntry {
struct hknpBodyQualityId {
    unsigned char m_value;
};

class hknpBodyQuality {
public:
    int m_priority;
    hkUint32 m_supportedFlags;
    hkUint32 m_requestedFlags;
    float m_motionWeldTolerance;
};

class hkString {
public:
    static int memCmp(const void* left, const void* right, int numBytes);
};

template <class Arg>
class hkSignal1 {
    struct Slot {
        virtual ~Slot();
        virtual void* getObject() const = 0;
        virtual void call(Arg arg) = 0;
        hkUlong m_next;

        bool isDisconnected() const
        {
            return (reinterpret_cast<const unsigned char&>(m_next) & 3) != 0;
        }
    };

    hkUlong m_slots;

public:
    __forceinline void _fire(Arg arg)
    {
        const unsigned mask = 3;
        m_slots &= ~hkUlong(2);
        m_slots |= 1;
        hkUlong* link = &m_slots;
        for (Slot* slot = reinterpret_cast<Slot*>(m_slots & ~hkUlong(mask)); slot;) {
            Slot* next = reinterpret_cast<Slot*>(slot->m_next & ~hkUlong(mask));
            if (slot->isDisconnected()) {
                delete slot;
                *link = (static_cast<unsigned>(*link) & mask) | reinterpret_cast<hkUlong>(next);
            } else {
                slot->call(arg);
                if (slot->isDisconnected()) {
                    delete slot;
                    *link = (static_cast<unsigned>(*link) & mask) | reinterpret_cast<hkUlong>(next);
                } else {
                    link = &slot->m_next;
                }
            }
            slot = next;
        }
        m_slots &= ~hkUlong(mask);
    }
};

class hknpBodyQualityLibrary : public hkReferencedObject {
public:
    void updateEntry(hknpBodyQualityId id, const hknpBodyQuality& quality);

private:
    hkSignal1<hknpBodyQualityId> m_entryModifiedSignal;
    unsigned char m_entryAlignment[8];
    hknpBodyQuality m_entries[32];
};

// src: PC_PDB_2019 0x141d7e280
void hknpBodyQualityLibrary::updateEntry(hknpBodyQualityId id, const hknpBodyQuality& quality)
{
    if (hkString::memCmp(&m_entries[id.m_value], &quality, sizeof quality) != 0) {
        const unsigned char index = id.m_value;
        m_entries[index] = quality;
        const hknpBodyQualityId modifiedId = {index};
        m_entryModifiedSignal._fire(modifiedId);
    }
}
}   // namespace ns_hknpBodyQualityLibrary_updateEntry
