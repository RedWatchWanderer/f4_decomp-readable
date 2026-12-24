// Functions of Havok/behavior/behavior/statemachine/hkbStateMachine in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <windows.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418a4080
namespace ns_hkArray_unsigned_char_hkContainerHeapAllocator_reserveExactly {
// Havok success/failure code (hkResult); returned in memory because it has constructors.
struct HavokResult
{
    HavokResult() {}
    HavokResult(int value) : result(value) {}

    int result;  // 0 = success
};

struct HavokAllocator;

// Havok dynamic array of bytes (hkArray layout): data, size, capacity with flags in the top two bits.
struct HavokByteArray
{
    uint8_t* data;
    int size;
    int capacityAndFlags;

    HavokResult hkArray_unsigned_char_hkContainerHeapAllocator_reserveExactly(int count);
};

extern HavokAllocator hkContainerHeapAllocator_s_alloc;

HavokResult hkArrayUtil_reserve(HavokAllocator* allocator, void* array, int count, int elementSize);

// Makes room for count bytes, growing the storage only when the capacity is too small.
HavokResult HavokByteArray::hkArray_unsigned_char_hkContainerHeapAllocator_reserveExactly(int count)
{
    if ((capacityAndFlags & 0x3fffffff) < count)
        return hkArrayUtil_reserve(&hkContainerHeapAllocator_s_alloc, this, count, 1);
    return HavokResult(0);
}
}   // namespace ns_hkArray_unsigned_char_hkContainerHeapAllocator_reserveExactly

// @f4 0x1418a40d0
namespace ns_hkArray_reserveExactly_hkbStateMachine {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray64 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* hkArray_reserveExactly_hkbStateMachine(hkArray64* self, int32_t* res, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        hkArrayUtil_reserve(res, hkContainerHeapAllocator_s_alloc, self, numElem, 8);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArray_reserveExactly_hkbStateMachine

// @f4 0x1418a4120
namespace ns_hkRefPtr_hkbStateMachine_EventPropertyArray_setAndDontIncrementRefCount {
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

void hkRefPtr_hkbStateMachine_EventPropertyArray_setAndDontIncrementRefCount(RefCountedObject** slot, RefCountedObject* object)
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
}   // namespace ns_hkRefPtr_hkbStateMachine_EventPropertyArray_setAndDontIncrementRefCount

// @f4 0x1418a4190
namespace ns_hkArray_hkbStateListener_hkContainerHeapAllocator_setSize {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray16 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void hkArray_hkbStateListener_hkContainerHeapAllocator_setSize(hkArray16* self, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int32_t res;
        int cap2 = cap + cap;
        hkArrayUtil_reserve(&res, hkContainerHeapAllocator_s_alloc, self, (numElem < cap2) ? cap2 : numElem, 8);
    }
    self->m_size = numElem;
}
}   // namespace ns_hkArray_hkbStateListener_hkContainerHeapAllocator_setSize

// @f4 0x1418a41f0
namespace ns_hkArray_setSize_hkbStateMachine {
struct Allocator;extern Allocator hkContainerHeapAllocator_s_alloc;
struct Triple {short a,b,c;Triple():a(-2),b(-1),c(-1){} };
struct Element_hkbStateMachine_ActiveTransitionInfo_dtor {void* unknown;void* pointer;Triple first,second;char rest[12];Element_hkbStateMachine_ActiveTransitionInfo_dtor():pointer(0){}~Element_hkbStateMachine_ActiveTransitionInfo_dtor();};
struct Array_hkArray_setSize_hkbStateMachine;void hkArrayUtil_reserve(int*,Allocator*,Array_hkArray_setSize_hkbStateMachine*,int,int);
struct Array_hkArray_setSize_hkbStateMachine {Element_hkbStateMachine_ActiveTransitionInfo_dtor* data;int count,capacity;void hkArray_setSize_hkbStateMachine(int);};
void Array_hkArray_setSize_hkbStateMachine::hkArray_setSize_hkbStateMachine(int n){int cap=capacity&0x3fffffff;if(cap<n){int twice=cap*2;int next=n<twice?twice:n;int status;hkArrayUtil_reserve(&status,&hkContainerHeapAllocator_s_alloc,this,next,40);}int removed=count-n;Element_hkbStateMachine_ActiveTransitionInfo_dtor* end=data+n;while(--removed>=0)end[removed].~Element_hkbStateMachine_ActiveTransitionInfo_dtor();int added=n-count;Element_hkbStateMachine_ActiveTransitionInfo_dtor* first=data+count;for(int i=0;i<added;++i)new(first+i)Element_hkbStateMachine_ActiveTransitionInfo_dtor;count=n;}
}   // namespace ns_hkArray_setSize_hkbStateMachine

// @f4 0x1418a42f0
namespace ns_hkArray_setSize_hkbStateMachine_2 {
struct Allocator;extern Allocator hkContainerHeapAllocator_s_alloc;
struct Triple{short a,b,c;Triple(){a=-2;b=-1;c=-1;}};struct Element{Triple first,second;unsigned field0c,field10,field14;Element(){}};
struct Array;void hkArrayUtil_reserve(int*,Allocator*,Array*,int,int);
struct Array{Element* data;int count,capacity;void hkArray_setSize_hkbStateMachine_2(int);};
void Array::hkArray_setSize_hkbStateMachine_2(int n){int cap=capacity&0x3fffffff;if(cap<n){int twice=cap*2;int next=n<twice?twice:n;int status;hkArrayUtil_reserve(&status,&hkContainerHeapAllocator_s_alloc,this,next,24);}int added=n-count;Element* first=data+count;for(int i=0;i<added;++i)new(first+i)Element;count=n;}
}   // namespace ns_hkArray_setSize_hkbStateMachine_2

// @f4 0x1418a43a0
namespace ns_hkArray_setSize_hkbStateMachine_3 {
struct BoundPoint
{
    int16_t x, y, z;

    BoundPoint(int16_t first, int16_t other) throw() : x(first), y(other), z(other) {}
};

struct PackedBounds
{
    BoundPoint minimum;
    BoundPoint maximum;
    uint32_t key;

    PackedBounds() throw() : minimum(-2, -1), maximum(-2, -1) {}
};

struct BoundsArray
{
    PackedBounds* data;
    int32_t size;
    int32_t capacityAndFlags;
};
struct Allocator;
struct Result
{
    int32_t status;
};
extern Allocator hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(Result* result, Allocator* allocator, BoundsArray* array, int32_t capacity, int32_t elementSize);

void hkArray_setSize_hkbStateMachine_3(BoundsArray* bounds, int32_t size)
{
    int32_t capacity = bounds->capacityAndFlags & 0x3fffffff;
    if (capacity < size)
    {
        int32_t doubledCapacity = capacity * 2;
        int32_t newCapacity = size < doubledCapacity ? doubledCapacity : size;
        Result result;
        hkArrayUtil_reserve(&result, &hkContainerHeapAllocator_s_alloc, bounds, newCapacity, sizeof(PackedBounds));
    }

    int32_t count = size - bounds->size;
    PackedBounds* entry = bounds->data + bounds->size;
    for (int32_t index = 0; index < count; ++index)
        new (&entry[index]) PackedBounds();
    bounds->size = size;
}
}   // namespace ns_hkArray_setSize_hkbStateMachine_3
