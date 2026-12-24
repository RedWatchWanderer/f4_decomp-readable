// Functions of bsanimation/BShkbAnimationGraph in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include <cstdint>
#include <intrin.h>
#include <xmmintrin.h>
#include "BSScrapArray.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14163c060
namespace ns_BSTArray_BShkNonTransformController_BSTArrayHeapAllocator_Add {
struct BShkNonTransformController;  // BShkNonTransformController

// BSTArray<BShkNonTransformController*, BSTArrayHeapAllocator>
struct BShkNonTransformControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BShkNonTransformController* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BShkNonTransformControllerPtrArray::Add(BShkNonTransformController* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BShkNonTransformController*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BShkNonTransformController**>(data)[index]) BShkNonTransformController*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_BShkNonTransformController_BSTArrayHeapAllocator_Add

// @f4 0x14163c0c0
namespace ns_BSTArray_LoadedBehavior_BSTSmallArrayHeapAllocator_8_Add {
struct Functor {
    void* m_o0;
    void* m_o8;
};

struct Obj {
    uint32_t m_o0;
    uint32_t m_o4;
    void* m_o8;
    uint64_t m_o10;
};

extern void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable;
extern void* BSTArrayBase_IAllocatorFunctor_vftable;
extern uint32_t BSTArrayBase_AddUninitialized(void*, void*, uint32_t, uint32_t);
extern void LoadedBehavior_ctor_LoadedBehavior(void*, const void*);

uint32_t BSTArray_LoadedBehavior_BSTSmallArrayHeapAllocator_8_Add(Obj* pThis, const void* arg2) {
    Functor functor;
    functor.m_o0 = &BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable;
    functor.m_o8 = pThis;
    uint32_t idx = BSTArrayBase_AddUninitialized(&pThis->m_o10, &functor, pThis->m_o0 & 0x7FFFFFFF, 8);
    functor.m_o0 = &BSTArrayBase_IAllocatorFunctor_vftable;
    if (idx != (uint32_t)-1) {
        void** arr = (pThis->m_o0 & 0x80000000) ? (void**)&pThis->m_o8 : (void**)pThis->m_o8;
        void* slot = &arr[idx];
        if (slot) {
            LoadedBehavior_ctor_LoadedBehavior(slot, arg2);
        }
    }
    return idx;
}
}   // namespace ns_BSTArray_LoadedBehavior_BSTSmallArrayHeapAllocator_8_Add

// @f4 0x14163c150
namespace ns_BSTArray_Add_BShkbAnimationGraph_PushedSpeedContourInfo {
extern void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable;
extern void* BSTArrayBase_IAllocatorFunctor_vftable;
extern "C" uint32_t __fastcall BSTArrayBase_AddUninitialized(void* a1, void* a2, uint32_t a3, uint32_t a4);
extern "C" void __fastcall BSFixedString_ctor_BSFixedString(void* a1, void* a2);

struct Functor {
    void* vftable;
    void* allocator;
};

uint32_t __fastcall BSTArray_Add_BShkbAnimationGraph_PushedSpeedContourInfo(char* a1, char* a2) {
    Functor functor;
    functor.vftable = &BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable;
    functor.allocator = a1;
    uint32_t cap = *reinterpret_cast<uint32_t*>(a1) & 0x7FFFFFFF;
    uint32_t idx = BSTArrayBase_AddUninitialized(a1 + 0x20, &functor, cap, 0x18);
    functor.vftable = &BSTArrayBase_IAllocatorFunctor_vftable;
    if (idx != 0xFFFFFFFF) {
        char* base = (*reinterpret_cast<uint32_t*>(a1) & 0x80000000) ? (a1 + 8) : *reinterpret_cast<char**>(a1 + 8);
        char* elem = base + static_cast<size_t>(idx) * 0x18;
        if (elem) {
            *reinterpret_cast<uint64_t*>(elem) = *reinterpret_cast<uint64_t*>(a2);
            BSFixedString_ctor_BSFixedString(elem + 8, a2 + 8);
            *reinterpret_cast<uint8_t*>(elem + 0x10) = *reinterpret_cast<uint8_t*>(a2 + 0x10);
        }
    }
    return idx;
}
}   // namespace ns_BSTArray_Add_BShkbAnimationGraph_PushedSpeedContourInfo

// @f4 0x14163c1f0
namespace ns_BSTArray_BShkbUtils_SavedLayerData_BSScrapArrayAllocator_Add {
extern void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
extern void* BSTArrayBase_IAllocatorFunctor_vftable;

extern "C" uint32_t BSTArrayBase_AddUninitialized(void* a1, void* a2, uint32_t a3, uint32_t a4);
extern "C" void BSFixedString_ctor_BSFixedString(void* a1, const void* a2);

struct Functor {
    void* vftable;
    void* m_o8;
    Functor(void* a) : vftable(&BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable), m_o8(a) {}
    ~Functor() { vftable = &BSTArrayBase_IAllocatorFunctor_vftable; }
};

struct Elem {
    uint64_t m_o0;
    uint32_t m_o8;
    uint8_t m_oc;
};

struct Obj {
    uint64_t m_o0;
    Elem* m_o8;
    uint32_t m_o10;

    uint32_t BSTArray_BShkbUtils_SavedLayerData_BSScrapArrayAllocator_Add(const Elem* src);
};

uint32_t Obj::BSTArray_BShkbUtils_SavedLayerData_BSScrapArrayAllocator_Add(const Elem* src) {
    uint32_t idx;
    {
        Functor f(this);
        idx = BSTArrayBase_AddUninitialized(reinterpret_cast<char*>(this) + 0x18, &f, m_o10, 0x10);
    }
    if (idx != 0xFFFFFFFF) {
        Elem* dst = reinterpret_cast<Elem*>(reinterpret_cast<char*>(m_o8) + (static_cast<uint64_t>(idx) << 4));
        if (dst) {
            BSFixedString_ctor_BSFixedString(dst, src);
            dst->m_o8 = src->m_o8;
            dst->m_oc = src->m_oc;
        }
    }
    return idx;
}
}   // namespace ns_BSTArray_BShkbUtils_SavedLayerData_BSScrapArrayAllocator_Add

// @f4 0x14163c2a0
namespace ns_BSTArray_Add_BShkbUtils_SavedLookAtModifierBoneData {
class BSScrapArrayAllocator;
uint64_t BSTArray_ConstructItems_u_int_u_int_BShkbUtils_SavedLookAtModifierBoneData(uint64_t, uint32_t, uint32_t, uint64_t);

uint32_t BSTArray_Add_BShkbUtils_SavedLookAtModifierBoneData(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value281 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocatorFunctor1(reinterpret_cast<BSScrapArrayAllocator*>(arg1));
    const uint32_t callResult571 = reinterpret_cast<BSTArrayBase*>((arg1 + 0x18))->AddUninitialized(allocatorFunctor1, static_cast<uint32_t>(value281), static_cast<uint32_t>(0xfc));
    if (!(callResult571 == 0xffffffffu)) {
        BSTArray_ConstructItems_u_int_u_int_BShkbUtils_SavedLookAtModifierBoneData(arg1, callResult571, 1, arg2);
    }
    return callResult571;
}
}   // namespace ns_BSTArray_Add_BShkbUtils_SavedLookAtModifierBoneData

// @f4 0x14163c310
namespace ns_BSTArray_Add_BShkbAnimationGraph {
// The ragdoll-driver interface of the havok animation graph; its vtable is the graph's first member.
// src: PDB 1.10.155 (BShkbAnimationGraph_vtbl)
class BSIRagdollDriver
{
public:
    virtual ~BSIRagdollDriver();
};

// The engine's intrusive reference-count base; BShkbAnimationGraph keeps it right after the
// interface vtable, so the count sits at 0x08.  src: PDB 1.10.155
class BSIntrusiveRefCounted
{
public:
    volatile long uiRefCount;
};

// The runtime havok animation graph.  src: PDB 1.10.155 (BShkbAnimationGraph : BSIRagdollDriver, BSIntrusiveRefCounted, ...)
class BShkbAnimationGraph : public BSIRagdollDriver, public BSIntrusiveRefCounted
{
};

// Reference policy of BSTSmartPointer: acquiring a reference bumps the pointee's count.  src: PDB 1.10.155
template <class T>
class BSTSmartPointerIntrusiveRefCount
{
public:
    static void Acquire(T* a_ptr)
    {
        _InterlockedIncrement(&a_ptr->uiRefCount);
    }
};

// The engine's intrusive smart pointer.  src: PDB 1.10.155
template <class T, template <class> class TAllocator>
class BSTSmartPointer
{
public:
    BSTSmartPointer& operator=(const BSTSmartPointer& a_rhs)
    {
        pPtr = a_rhs.pPtr;
        if (a_rhs.pPtr != nullptr)
        {
            TAllocator<T>::Acquire(a_rhs.pPtr);
        }
        return *this;
    }

    T* pPtr;
};

// The engine's dynamic array: the allocator (element buffer, capacity) first, then the size.  src: PDB 1.10.155 (BSTArray<T, Allocator> : Allocator, BSTArrayBase)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t Add(const T& aValue);
};

// BSTArray<BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>,
// BSTArrayHeapAllocator>::Add: appends one element as uninitialized storage and copy-assigns the
// value into the new slot.  src: PDB 1.10.155
template <class T, class Allocator>
uint32_t BSTArray<T, Allocator>::Add(const T& aValue)
{
    unsigned int iAllocSize = this->capacity;
    BSTArrayAllocatorFunctor<Allocator> arFunctor(this);
    uint32_t result = this->AddUninitialized(arFunctor, iAllocSize, sizeof(T));
    if (result != UINT32_MAX)
    {
        T* pResult = (T*)this->data + result;
        if (pResult != nullptr)
        {
            *pResult = aValue;
        }
    }
    return result;
}

template class BSTArray<BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>;
}   // namespace ns_BSTArray_Add_BShkbAnimationGraph

// @f4 0x14163c380
namespace ns_BSTArray_Add_BShkbAnimationGraph_2 {
struct Owned {
    __forceinline Owned(Owned& other) {
        void* moved = other.object;
        other.object = 0;
        object = moved;
    }
    void* object;
};

struct OwnedArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_BShkbAnimationGraph_2(Owned& value);
};

// Moves value onto the end of the array.
uint32_t OwnedArray::BSTArray_Add_BShkbAnimationGraph_2(Owned& value) {
    uint32_t cap = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    uint32_t index = AddUninitialized(functor, cap, sizeof(Owned));
    if (index != 0xffffffff) {
        new (&static_cast<Owned*>(data)[index]) Owned(value);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BShkbAnimationGraph_2

// @f4 0x14163c3f0
namespace ns_BSTArray_hkRefPtr_hkbEventPayload_BSTSmallArrayHeapAllocator_8_Add {
// src: PDB 1.10.155

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    union {
        struct {
            uint16_t m_memSizeAndRefCount;
            uint16_t m_refCount;
        } parts;
        long m_combined;
    } m_ref;

    __forceinline void addReference() {
        if (m_ref.parts.m_refCount != 0) {
            long cur;
            long next;
            do {
                cur = m_ref.m_combined;
                uint32_t diff = static_cast<uint32_t>((cur + 1) ^ cur);
                next = static_cast<long>((diff & 0xffffu) ^ static_cast<uint32_t>(cur));
            } while (_InterlockedCompareExchange(&m_ref.m_combined, next, cur) != cur);
        }
    }
};

class hkbEventPayload : public hkReferencedObject {};

template <class T>
class hkRefPtr {
public:
    T* m_pntr;
    __forceinline hkRefPtr(const hkRefPtr& o) {
        if (o.m_pntr) {
            o.m_pntr->addReference();
        }
        m_pntr = o.m_pntr;
    }
};

template <uint32_t SIZE>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unk04;
    union {
        void* heap;
        uint8_t local[SIZE];
    } storage;
    __forceinline uint32_t GetCapacity() const { return capacity & 0x7fffffffu; }
    __forceinline void* GetData() { return (capacity & 0x80000000u) ? static_cast<void*>(storage.local) : storage.heap; }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
};

template <>
uint32_t BSTArray<hkRefPtr<hkbEventPayload>, BSTSmallArrayHeapAllocator<8>>::Add(const hkRefPtr<hkbEventPayload>& item) {
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8>> func(this);
    uint32_t idx = AddUninitialized(func, GetCapacity(), sizeof(hkRefPtr<hkbEventPayload>));
    if (idx != 0xffffffffu) {
        ::new (static_cast<hkRefPtr<hkbEventPayload>*>(GetData()) + idx) hkRefPtr<hkbEventPayload>(item);
    }
    return idx;
}
}   // namespace ns_BSTArray_hkRefPtr_hkbEventPayload_BSTSmallArrayHeapAllocator_8_Add

// @f4 0x14163c4a0
namespace ns_BSTObjectArena_Add_BSTTuple_BSFixedString_BSFixedString {
extern "C" void* BSTObjectArena_Reserve_BShkbAnimationGraph(void* self);
extern "C" void BSFixedString_ctor_BSFixedString(void* dst, void* src);

struct Cls {
    uint8_t unk00[0x38];
    uint32_t count;
};

extern "C" uint32_t BSTObjectArena_Add_BSTTuple_BSFixedString_BSFixedString(Cls* self, void* src)
{
    void* p = BSTObjectArena_Reserve_BShkbAnimationGraph(self);
    if (p != nullptr) {
        BSFixedString_ctor_BSFixedString(p, src);
        BSFixedString_ctor_BSFixedString(static_cast<uint8_t*>(p) + 8, static_cast<uint8_t*>(src) + 8);
    }
    return self->count - 1;
}
}   // namespace ns_BSTObjectArena_Add_BSTTuple_BSFixedString_BSFixedString

// @f4 0x14163c690
namespace ns_BSTArray_BShkbAnimationGraph_DeferredMove_BSTArrayHeapAllocator_AddN {
// A 3x4 transform stored as three aligned rows.
struct __declspec(align(16)) Transform {
    __m128 rows[3];
};

typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> TransformAllocator;

// A growable array of transforms with room for the number of live elements.
struct TransformArray : BSTArrayHeapAllocator {
    uint32_t count;
};

bool BSTArrayBase_SetAllocSize(uint32_t* count, TransformAllocator* allocator, uint32_t capacity, uint32_t requested,
                   uint32_t elementSize);

// Appends copies of the transform, returning the index of the first one, or -1 when growing fails.
uint32_t BSTArray_BShkbAnimationGraph_DeferredMove_BSTArrayHeapAllocator_AddN(TransformArray* array, const Transform* source, uint32_t copies)
{
    uint32_t firstIndex = array->count;
    TransformAllocator allocator(array);
    if (!BSTArrayBase_SetAllocSize(&array->count, &allocator, array->capacity, firstIndex + copies, sizeof(Transform)))
        return static_cast<uint32_t>(-1);

    Transform* destination = static_cast<Transform*>(array->data) + array->count;
    if (copies)
    {
        size_t remaining = copies;
        do
        {
            new (destination) Transform(*source);
            ++destination;
            --remaining;
        } while (remaining);
    }
    array->count += copies;
    return firstIndex;
}
}   // namespace ns_BSTArray_BShkbAnimationGraph_DeferredMove_BSTArrayHeapAllocator_AddN

// @f4 0x14163c750
namespace ns_BSTArray_AddUninitialized_BShkbAnimationGraph {
struct BShkNonTransformController;  // BShkNonTransformController

// BSTArray<BShkNonTransformController*, BSTArrayHeapAllocator>
struct BShkNonTransformControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BShkNonTransformControllerPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BShkNonTransformController*));
}
}   // namespace ns_BSTArray_AddUninitialized_BShkbAnimationGraph

// @f4 0x14163c790
namespace ns_BSTArray_LoadedBehavior_BSTSmallArrayHeapAllocator_8_AddUninitialized {
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
	uint32_t capacity;
	char pad04[4];
	char local[N];
};

struct SmallArray
{
	BSTSmallArrayHeapAllocator<8> kAlloc;
	BSTArrayBase kBase;
};

uint32_t BSTArray_LoadedBehavior_BSTSmallArrayHeapAllocator_8_AddUninitialized(SmallArray* apThis)
{
	BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> > kFunctor(&apThis->kAlloc);
	return apThis->kBase.AddUninitialized(kFunctor, apThis->kAlloc.capacity & 0x7fffffff, 8);
}
}   // namespace ns_BSTArray_LoadedBehavior_BSTSmallArrayHeapAllocator_8_AddUninitialized

// @f4 0x14163c7d0
namespace ns_BSTArray_AddUninitialized_BShkbAnimationGraph_2 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x18>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized_BShkbAnimationGraph();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized_BShkbAnimationGraph()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x18> > functor(this);
    return AddUninitialized(functor, oldCapacity, 24);
}
}   // namespace ns_BSTArray_AddUninitialized_BShkbAnimationGraph_2

// @f4 0x14163c810
namespace ns_BSTArray_AddUninitialized_BShkbAnimationGraph_3 {
struct BShkbUtils_SavedLayerData;  // BShkbUtils::SavedLayerData
class ScrapHeap;

// BSTArray<BShkbUtils::SavedLayerData, BSScrapArrayAllocator>
struct BShkbUtils_SavedLayerDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BShkbUtils_SavedLayerDataArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BShkbUtils::SavedLayerData) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BShkbAnimationGraph_3

// @f4 0x14163c850
namespace ns_BSTArray_AddUninitialized_BShkbAnimationGraph_4 {
struct BShkbUtils_SavedLookAtModifierBoneData;  // BShkbUtils::SavedLookAtModifierBoneData
class ScrapHeap;

// BSTArray<BShkbUtils::SavedLookAtModifierBoneData, BSScrapArrayAllocator>
struct BShkbUtils_SavedLookAtModifierBoneDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BShkbUtils_SavedLookAtModifierBoneDataArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 252  /* sizeof(BShkbUtils::SavedLookAtModifierBoneData) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BShkbAnimationGraph_4

// @f4 0x14163c890
namespace ns_BSTArray_AddUninitialized_BShkbAnimationGraph_5 {
struct BSTSmartPointerBShkbAnimationGraphBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<BShkbAnimationGraph,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<BShkbAnimationGraph,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerBShkbAnimationGraphBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerBShkbAnimationGraphBSTSmartPointerIntrusiveRefCountArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<BShkbAnimationGraph,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BShkbAnimationGraph_5

// @f4 0x14163c8d0
namespace ns_BSTArray_AddUninitialized_BShkbAnimationGraph_6 {
struct BSResource_RHandleTypeBSResource_EntryBSAnimationDBDataBSResource_EntryDBTraitsBShkbHkxDB_DBTraitsBSResource_EntryDBBShkbHkxDB_DBTraits_CArgsBSResource_EntryDBBShkbHkxDB_DBTraits;  // BSResource::RHandleType<BSResource::Entry<BSAnimationDBData*,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>,BSResource::EntryDB<BShkbHkxDB::DBTraits>>

// BSTArray<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData*,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>,BSResource::EntryDB<BShkbHkxDB::DBTraits>>, BSTArrayHeapAllocator>
struct BSResource_RHandleTypeBSResource_EntryBSAnimationDBDataBSResource_EntryDBTraitsBShkbHkxDB_DBTraitsBSResource_EntryDBBShkbHkxDB_DBTraits_CArgsBSResource_EntryDBBShkbHkxDB_DBTraitsArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSResource_RHandleTypeBSResource_EntryBSAnimationDBDataBSResource_EntryDBTraitsBShkbHkxDB_DBTraitsBSResource_EntryDBBShkbHkxDB_DBTraits_CArgsBSResource_EntryDBBShkbHkxDB_DBTraitsArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSResource::RHandleType<BSResource::Entry<BSAnimationDBData*,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits>>::CArgs>,BSResource::EntryDB<BShkbHkxDB::DBTraits>>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BShkbAnimationGraph_6

// @f4 0x14163c910
namespace ns_BSTArray_AddUninitialized_BShkbAnimationGraph_7 {
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
	uint32_t capacity;
	char pad04[4];
	char local[N];
};

struct SmallArray
{
	BSTSmallArrayHeapAllocator<8> kAlloc;
	BSTArrayBase kBase;
};

uint32_t BSTArray_AddUninitialized_BShkbAnimationGraph_2(SmallArray* apThis)
{
	BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> > kFunctor(&apThis->kAlloc);
	return apThis->kBase.AddUninitialized(kFunctor, apThis->kAlloc.capacity & 0x7fffffff, 8);
}
}   // namespace ns_BSTArray_AddUninitialized_BShkbAnimationGraph_7

// @f4 0x14163c950
namespace ns_GraphPhysicsStepListener_AfterWholePhysicsUpdate_FinishImpl {
// src: PC_PDB_2019 0x14163c950

extern uint32_t hkMonitorStream_m_instance;
extern void* (*imp_TlsGetValue)(uint32_t tlsIndex);
extern uint8_t string_1406;
extern uint8_t string_92;

struct CharacterState
{
    uint8_t unk00[0x1e];
    uint8_t animated;
};

struct AnimationGraph
{
    virtual void Release(int flags) = 0;

    long refCount;
    uint8_t unk0c[0x1fc];
    CharacterState* character;
};

struct Transform
{
    uint8_t unk00[0x30];
};

void BShkbAnimationGraph_MoveCharacter(AnimationGraph* graph, const Transform& transform);

struct ProfileEntry
{
    void* marker;
    uint32_t timestamp;
    uint32_t unk0c;
};

struct ThreadLog
{
    uint64_t unk00;
    ProfileEntry* current;
    uint64_t unk10;
    ProfileEntry* end;
};

static inline void PushProfileEntry(ThreadLog* log, void* marker)
{
    ProfileEntry* entry = log->current;
    if (entry < log->end)
    {
        entry->marker = marker;
        uint32_t* ts = &entry->timestamp;
        *ts = static_cast<uint32_t>(__rdtsc());
        log->current = entry + 1;
    }
}

static inline void ReleaseGraph(AnimationGraph* graph)
{
    if (_InterlockedDecrement(&graph->refCount) == 0)
        graph->Release(1);
}

struct AnimationState
{
    uint8_t unk00[0x10];
    uint32_t activeCount;
    AnimationGraph* activeGraphs[1];
    uint8_t unk20[0xe8];
    BSTArrayHeapAllocator pendingGraphs;
    uint32_t pendingCount;
    uint8_t unk11c[0xc];
    Transform* transforms;
    uint8_t unk130[8];
    uint32_t transformCount;
};

void GraphPhysicsStepListener_AfterWholePhysicsUpdate_FinishImpl(AnimationState* state)
{
    ThreadLog* log = static_cast<ThreadLog*>(imp_TlsGetValue(hkMonitorStream_m_instance));
    PushProfileEntry(log, &string_1406);

    uint32_t pendingCount = state->pendingCount;

    for (uint32_t index = 0; index < state->activeCount; ++index)
    {
        AnimationGraph* graph = state->activeGraphs[index];
        BShkbAnimationGraph_MoveCharacter(graph, state->transforms[index]);
        graph->character->animated = 0;
        AnimationGraph* stored = state->activeGraphs[index];
        if (stored != 0)
        {
            state->activeGraphs[index] = 0;
            ReleaseGraph(stored);
        }
    }

    for (uint32_t index = 0; index < pendingCount; ++index)
    {
        AnimationGraph* graph = static_cast<AnimationGraph**>(state->pendingGraphs.data)[index];
        BShkbAnimationGraph_MoveCharacter(graph, state->transforms[state->activeCount + index]);
        graph->character->animated = 0;
    }

    (&state->activeCount)[0] = 0;

    if (state->pendingGraphs.data != 0)
    {
        AnimationGraph** slots = static_cast<AnimationGraph**>(state->pendingGraphs.data);
        uint32_t count = state->pendingCount;
        if (count != 0)
        {
            for (size_t remaining = count; remaining != 0; --remaining)
            {
                AnimationGraph* graph = *slots;
                if (graph != 0)
                    ReleaseGraph(graph);
                ++slots;
            }
        }
        state->pendingGraphs.Deallocate();
        state->pendingCount = 0;
    }

    if (state->transforms != 0)
        state->transformCount = 0;

    PushProfileEntry(log, &string_92);
}
}   // namespace ns_GraphPhysicsStepListener_AfterWholePhysicsUpdate_FinishImpl

// @f4 0x14163cb10
namespace ns_GraphPhysicsStepListener_AfterWholePhysicsUpdate_GenerateGraphImpl {
extern unsigned long hkMonitorStream_m_instance;
extern const char string_92[];
struct hkMonitorStream {
  struct TimerCommand {
    const char *name;
    unsigned ticks;
  };
  char *m_start;
  TimerCommand *m_end;
  char *m_capacity;
  TimerCommand *m_capacityMinus16;
  void timer(const char *name) throw() {
    if (m_end < m_capacityMinus16) {
      TimerCommand *entry = m_end;
      entry->name = name;
      entry->ticks = static_cast<unsigned>(__rdtsc());
      m_end = entry + 1;
    }
  }
  static hkMonitorStream &getInstance() throw() {
    return *static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
  }
};

extern const char string_1405[];
extern const hkVector4f g_vectorfConstants_32_m128_f32_0, g_vectorfConstants_3_m128_f32_0;
class BShkbAnimationGraph {
public:
  struct DeferredMove {
    hkVector4f translation, rotation, scale;
  };
};
template <class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
  unsigned AddN(const T &, unsigned);
  T *begin() { return static_cast<T *>(data); }
  T &operator[](unsigned i) { return static_cast<T *>(data)[i]; }
};
namespace {
class hkBSFinishGraphPhysicsUpdateTask : public hkReferencedObject {
  BShkbAnimationGraph *m_graph;
  BShkbAnimationGraph::DeferredMove *m_move;

public:
  hkBSFinishGraphPhysicsUpdateTask(BShkbAnimationGraph *graph,
                                   BShkbAnimationGraph::DeferredMove *move)
      : m_graph(graph), m_move(move) {}
  virtual void process();
};
} // namespace
struct hkTaskGraph {
  struct Task {
    hkRefPtr<hkReferencedObject> m_task;
    int m_multiplicity;
  };
  hkArray<Task> m_tasks;
};
class GraphPhysicsStepListener {
  void *m_world;
  unsigned m_numGraphs;
  BShkbAnimationGraph *m_graphs[30];
  BSTArray<BShkbAnimationGraph *, BSTArrayHeapAllocator> m_otherGraphs;
  void *m_graphState;
  BSTArray<BShkbAnimationGraph::DeferredMove, BSTArrayHeapAllocator>
      m_deferredMoves;

public:
  virtual void AfterWholePhysicsUpdate_GenerateGraphImpl(int, hkTaskGraph *);
};
// src: PC_PDB_2019 0x14163cb10
void GraphPhysicsStepListener::AfterWholePhysicsUpdate_GenerateGraphImpl(
    int aiNumThreads, hkTaskGraph *apTaskGraphOut) {
  hkMonitorStream &stream = hkMonitorStream::getInstance();
  stream.timer(string_1405);
  unsigned count = m_otherGraphs.size;
  BShkbAnimationGraph::DeferredMove identityMove;
  identityMove.translation.setZero();
  identityMove.rotation = g_vectorfConstants_32_m128_f32_0;
  identityMove.scale = g_vectorfConstants_3_m128_f32_0;
  m_deferredMoves.AddN(identityMove, m_numGraphs + count);
  for (unsigned i = 0; i < m_numGraphs; ++i) {
    hkReferencedObject *task = new hkBSFinishGraphPhysicsUpdateTask(
        m_graphs[i], m_deferredMoves.begin() + i);
    hkTaskGraph::Task &info = apTaskGraphOut->m_tasks.expandOne();
    info.m_task.setAndDontIncrementRefCount(task);
    info.m_multiplicity = 1;
  }
  for (unsigned i = 0; i < count; ++i) {
    hkReferencedObject *task = new hkBSFinishGraphPhysicsUpdateTask(
        m_otherGraphs[i], &m_deferredMoves[m_numGraphs + i]);
    hkTaskGraph::Task &info = apTaskGraphOut->m_tasks.expandOne();
    info.m_task.setAndDontIncrementRefCount(task);
    info.m_multiplicity = 1;
  }
  stream.timer(string_92);
}
}   // namespace ns_GraphPhysicsStepListener_AfterWholePhysicsUpdate_GenerateGraphImpl
