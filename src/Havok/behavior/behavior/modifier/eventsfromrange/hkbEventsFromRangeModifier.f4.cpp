// Functions of Havok/behavior/behavior/modifier/eventsfromrange/hkbEventsFromRangeModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include "havok_base.h"
#include "types/hkbEventPayload.h"

// @f4 0x141ed3d80  Havok/behavior/behavior/modifier/eventsfromrange/hkbEventsFromRangeModifier.cpp:17
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkbEventRangeDataArray_ctor {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (blockAlloc is slot 1)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;



class hkbVariableBindingSet : public hkReferencedObject {
};
// An object whose properties can be bound to behavior variables.  src: modding community (Buffout 4 PDB)
class hkbBindable : public hkReferencedObject {
public:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;  // +10
    uint8_t m_cachedBindables[0x10];                       // +18
    bool m_areBindablesCached;                             // +28
    bool m_hasEnableChanged;                               // +29
};
// A node of a behavior graph.  src: modding community (Buffout 4 PDB)
class hkbNode : public hkbBindable {
protected:
    // src: PC_PDB_2019 (bound name)
    hkbNode(const hkbNode& other);
public:
    uint64_t m_userData;    // +30
    const char* m_name;     // +38
    uint8_t pad40[0x10];
};
// A node that changes the pose or the character.  src: modding community (Buffout 4 PDB)
class hkbModifier : public hkbNode {
protected:
    hkbModifier(const hkbModifier& other) : hkbNode(other), m_enable(other.m_enable) {}
public:
    bool m_enable;          // +50
};
class hkbEventPayload : public hkReferencedObject {
};
// An event with its payload.  src: modding community (Buffout 4 PDB)
class hkbEventBase {
public:
    HK_FORCE_INLINE hkbEventBase(int id) { m_id = id; }
    int m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};
// An event as stored in a behavior file.  src: modding community (Buffout 4 PDB)
class hkbEventProperty : public hkbEventBase {
public:
    HK_FORCE_INLINE hkbEventProperty(const hkbEventProperty& other) : hkbEventBase(other.m_id) { m_payload = other.m_payload.val(); }
};
// An event sent when a value enters a range.  src: PC_PDB_2019 (struct name)
struct hkbEventRangeData {
    enum EventRangeMode { EVENT_MODE_SEND_ON_ENTER_RANGE = 0, EVENT_MODE_SEND_WHEN_IN_RANGE = 1 };
    // src: PC_PDB_2019 (bound name)
    hkbEventRangeData(const hkbEventRangeData& other);
    // src: PC_PDB_2019 (bound name)
    hkbEventRangeData& operator=(const hkbEventRangeData& other);
    float m_upperBound;                                 // +00
    hkbEventProperty m_event;                           // +08
    hkEnum<EventRangeMode, signed char> m_eventMode;    // +18
};

// The ranges of an event-driven modifier.  src: PC_PDB_2019 (class name)
class hkbEventRangeDataArray : public hkReferencedObject {
public:
    // src: PC_PDB_2019 0x141ed3d80
    hkbEventRangeDataArray(const hkbEventRangeDataArray& dataArray);

    hkArray<hkbEventRangeData, hkContainerHeapAllocator> m_eventData;  // +10
};

// src: PC_PDB_2019 0x141ed3d80
hkbEventRangeDataArray::hkbEventRangeDataArray(const hkbEventRangeDataArray& dataArray) : hkReferencedObject(dataArray)
{
    m_eventData = dataArray.m_eventData;
}
}   // namespace ns_hkbEventRangeDataArray_ctor
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141ed47c0  Havok/common/base/container/array/hkarray.inl:583
namespace ns_hkArray_hkbEventRangeData_hkContainerHeapAllocator_operator_assign {
class hkbEventBase
{
public:
    int m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};
class hkbEventProperty : public hkbEventBase
{
};
struct hkbEventRangeData
{
    enum EventRangeMode
    {
    };

    hkbEventRangeData(const hkbEventRangeData& other);
    hkbEventRangeData& operator=(const hkbEventRangeData& other);

    float m_upperBound;
    hkbEventProperty m_event;
    hkEnum<EventRangeMode, signed char> m_eventMode;
};
}   // namespace ns_hkArray_hkbEventRangeData_hkContainerHeapAllocator_operator_assign
template hkArray<ns_hkArray_hkbEventRangeData_hkContainerHeapAllocator_operator_assign::hkbEventRangeData,hkContainerHeapAllocator>& hkArray<ns_hkArray_hkbEventRangeData_hkContainerHeapAllocator_operator_assign::hkbEventRangeData, hkContainerHeapAllocator>::operator=(const hkArray<ns_hkArray_hkbEventRangeData_hkContainerHeapAllocator_operator_assign::hkbEventRangeData,hkContainerHeapAllocator>&);

// @f4 0x141ed4c40  Havok/common/base/container/array/hkarray.inl:137
namespace ns_hkArrayBase_hkbEventRangeData_copyFromArray {
struct hkbEventRangeData {
    uint8_t unk00[0x10];
    hkRefPtr<hkReferencedObject> m_eventPayload;
    uint64_t unk18;
    hkbEventRangeData(const hkbEventRangeData& other);
    hkbEventRangeData& operator=(const hkbEventRangeData& other);
};
}   // namespace ns_hkArrayBase_hkbEventRangeData_copyFromArray
template hkArrayBase<ns_hkArrayBase_hkbEventRangeData_copyFromArray::hkbEventRangeData>& hkArrayBase<ns_hkArrayBase_hkbEventRangeData_copyFromArray::hkbEventRangeData>::copyFromArray(hkMemoryAllocator&, const hkArrayBase<ns_hkArrayBase_hkbEventRangeData_copyFromArray::hkbEventRangeData>&, hkTrait::TraitBool<0>);
