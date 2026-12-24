// Functions of shared/havok/HeightFieldCaster in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <xmmintrin.h>
#include <windows.h>

// @f4 0x140065150
namespace ns_BSTBTreePolicy_dtor_HeightFieldCaster {
// addr: 0x140065150
// src: public symbol PC_PDB_2019 0x140065150

struct Node {
    char pad[0x30];
    Node* next;
};

struct Block {
    char pad[0x30];
    Node* slots[8];
    char pad2[0x68 - 0x70 + 0x40];
    unsigned int count;
};

struct Policy {
    void* arena;
    unsigned int size;
    int used;
    Block* root;
    Node* nodes;
};

struct NoOp {
};

extern "C" void BSTBTreePolicy_ClearNode_HeightFieldCaster(Policy* self, Node** node, NoOp& functor, bool freeMemory);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(const Policy* self, void* p);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(Policy* self);

void BSTBTreePolicy_dtor_HeightFieldCaster(Policy* self)
{
    Block* block = self->root;
    if (block) {
        NoOp functor;
        unsigned int n = *(unsigned int*)((char*)block + 0x68);
        if (n) {
            Node** p = (Node**)((char*)block + 0x30);
            do {
                BSTBTreePolicy_ClearNode_HeightFieldCaster(self, p, functor, true);
                ++p;
                --n;
            } while (n);
            BSTBTreePolicy_ClearNode_HeightFieldCaster(self, p, functor, true);
        }
        BSTObjectArenaScrapAlloc_Deallocate(self, block);
        self->used += -6;
    }
    Node** pp = (Node**)&self->root;
    *pp = 0;
    Node* node = self->nodes;
    while (node) {
        Node* cur = node;
        node = node->next;
        BSTObjectArenaScrapAlloc_Deallocate(self, cur);
    }
    self->size = 0;
    BSTObjectArenaScrapAllocBase_dtor(self);
}
}   // namespace ns_BSTBTreePolicy_dtor_HeightFieldCaster

// @f4 0x140065230
namespace ns_BSTScatterTableBase_dtor_HeightFieldCaster {
class TESObjectCELL;

class MemoryManager;
MemoryManager& GetMemoryManager();
class MemoryManager {
public:
protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
    friend MemoryManager& GetMemoryManager();
public:
    void Deallocate(void* apMemory, bool abAligned);
};
extern char MemoryManager_Instance_cbuffer[];       // MemoryManager singleton buffer
extern uint32_t MemoryManager_Instance_uiinitFence;     // MemoryManager init fence
inline MemoryManager& GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

struct CellSetEntry {
    const TESObjectCELL* value;   // 00
    CellSetEntry* next;           // 08
};

class CellSetKernel {   // BSTScatterTableKernel<...TESObjectCELL const*...>
public:
    static void BSTScatterTableKernel_NoOpFunctor_TESObjectCELL_TESObjectCELL(const TESObjectCELL* const& arKey, const TESObjectCELL* const& arValue);   // BSTScatterTableKernel<...>::NoOpFunctor
};

// BSTScatterTableBase<BSTScatterTableTraits<TESObjectCELL const*, TESObjectCELL const*, BSTSetKeyValuePolicy, ...>>
class CellSetBase {
public:
    ~CellSetBase();
    uint32_t pad00;
    uint32_t uiCapacity;    // 04
    uint32_t uiFree;        // 08
    uint32_t uiFreeIndex;   // 0c
    const void* pSentinel;  // 10
    uint64_t pad18;
    CellSetEntry* pEntries; // 20
};

CellSetBase::~CellSetBase() {
    if (pEntries) {
        CellSetEntry* pEntry = pEntries;
        uint32_t uiRemaining = uiCapacity;
        while (uiRemaining) {
            --uiRemaining;
            if (pEntry->next) {
                CellSetKernel::BSTScatterTableKernel_NoOpFunctor_TESObjectCELL_TESObjectCELL(pEntry->value, pEntry->value);
                pEntry->next = 0;
            }
            ++pEntry;
        }
        void* pMemory = pEntries;
        GetMemoryManager().Deallocate(pMemory, false);
        uiCapacity = 0;
        uiFree = 0;
        pEntries = 0;
        uiFreeIndex = 0;
    } else {
        uiCapacity = 0;
        uiFree = 0;
        uiFreeIndex = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_HeightFieldCaster

// @f4 0x1400653a0
namespace ns_hkArray_hknpCollisionResult_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1400653a0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[12];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hknpCollisionResult_hkContainerHeapAllocator_dtor

// @f4 0x140065410
namespace ns_hkInplaceArray_hknpCollisionResult_10_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x1400653a0 (twin 0x140065410)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[12];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkInplaceArray_hknpCollisionResult_10_hkContainerHeapAllocator_dtor

// @f4 0x140065470
namespace ns_hkRefPtr_hknpSphereShape_dtor {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr {
    hkReferencedObject* m_pntr;
    ~hkRefPtr();
};

hkRefPtr::~hkRefPtr() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace ns_hkRefPtr_hknpSphereShape_dtor

// @f4 0x140065550
namespace ns_hknpAllHitsCollector_dtor {
// addr: 0x140065550
// src: PC_PDB_2019 0x140065550
// src: RTTI hknpAllHitsCollector::~hknpAllHitsCollector


extern "C" const __m128 g_vectorfConstants_34_m128_f32_0;   // hkSimdReal max constant
extern void* hknpAllHitsCollector_vftable[];             // hknpAllHitsCollector vftable
extern void* hkBaseObject_vftable[];             // hkBaseObject vftable

struct hkMemoryAllocator;

struct hkMemoryAllocatorVtbl
{
    void* slots[4];
    void (*BufFree)(hkMemoryAllocator* self, void* memory, int bytes);   // 0x20
};

struct hkMemoryAllocator
{
    hkMemoryAllocatorVtbl* vtbl;
    void BufFree(void* memory, int bytes) { vtbl->BufFree(this, memory, bytes); }
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkBaseObject_140065550
{
    void* vftable;

    ~hkBaseObject_140065550()
    {
        vftable = hkBaseObject_vftable;
    }
};

struct hknpCollisionQueryCollector : hkBaseObject_140065550
{
    uint32_t earlyOutThreshold;     // 0x08
    uint32_t pad0c;
    __m128 earlyOutDistance;        // 0x10
};

struct hkHitArray
{
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void* data;                 // 0x20
    int size;                   // 0x28
    int capacityAndFlags;       // 0x2c

    void clear() { size = 0; }
    int getCapacity() const { return capacityAndFlags & CAPACITY_MASK; }

    ~hkHitArray()
    {
        if ((capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            hkContainerHeapAllocator_s_alloc.BufFree(data, getCapacity() * 96);
        data = 0;
        capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
};

// hknpAllHitsCollector
struct hknpAllHitsCollector_140065550 : hknpCollisionQueryCollector
{
    hkHitArray hits;  // 0x20

    void hknpAllHitsCollector_dtor();
};

void hknpAllHitsCollector_140065550::hknpAllHitsCollector_dtor()
{
    vftable = hknpAllHitsCollector_vftable;
    _mm_store_ps((float*)&earlyOutDistance, g_vectorfConstants_34_m128_f32_0);
    hits.clear();
    hits.~hkHitArray();
    hkBaseObject_140065550::~hkBaseObject_140065550();
}
}   // namespace ns_hknpAllHitsCollector_dtor

// @f4 0x1400655f0
namespace ns_hknpAllHitsCollector_operator_delete {
extern DWORD hkMemoryRouter_s_memoryRouter;

struct ThreadPoolState
{
    uint8_t unk00[0x58];
    void* unk58;
};

struct PoolInterface
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

void hknpAllHitsCollector_operator_delete(void* object)
{
    if (object == 0)
        return;
    ThreadPoolState* state = (ThreadPoolState*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    PoolInterface* pool = (PoolInterface*)state->unk58;
    pool->unk10(object, 0x3f0);
}
}   // namespace ns_hknpAllHitsCollector_operator_delete

// @f4 0x140065630
namespace ns_hknpBSCustomCollisionFilter_operator_delete {
// The heap a thread frees its objects to.
class Heap {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* block, int32_t bytes);
};

// The per-thread set of heaps; only the general heap is used here.
struct MemoryRouter {
    uint8_t unk00[0x58];
    Heap* heap;
};

// The start of every object that records its own allocation size.
struct SizedObject {
    void* vtable;
    uint16_t unk08;
    uint16_t memSize;
};

// The thread-local slot that holds the current thread's memory router.
extern DWORD hkMemoryRouter_s_memoryRouter;

// Returns an object's block to the current thread's heap, using the size the object
// recorded when it has one and the caller's size otherwise.
void hknpBSCustomCollisionFilter_operator_delete(void* block, uint64_t bytes)
{
    SizedObject* object = static_cast<SizedObject*>(block);
    int32_t size = static_cast<int32_t>((object->memSize == 0xffff) ? bytes : object->memSize);
    MemoryRouter* router = static_cast<MemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    router->heap->unk10(block, size);
}
}   // namespace ns_hknpBSCustomCollisionFilter_operator_delete

// @f4 0x140065680
namespace ns_hknpCollisionFilter_operator_delete {
// The heap a thread frees its objects to.
class Heap {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* block, int32_t bytes);
};

// The per-thread set of heaps; only the general heap is used here.
struct MemoryRouter {
    uint8_t unk00[0x58];
    Heap* heap;
};

// The start of every object that records its own allocation size.
struct SizedObject {
    void* vtable;
    uint16_t unk08;
    uint16_t memSize;
};

// The thread-local slot that holds the current thread's memory router.
extern DWORD hkMemoryRouter_s_memoryRouter;

// Returns an object's block to the current thread's heap, using the size the object
// recorded when it has one and the caller's size otherwise.
void hknpCollisionFilter_operator_delete(void* block, uint64_t bytes)
{
    SizedObject* object = static_cast<SizedObject*>(block);
    int32_t size = static_cast<int32_t>((object->memSize == 0xffff) ? bytes : object->memSize);
    MemoryRouter* router = static_cast<MemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    router->heap->unk10(block, size);
}
}   // namespace ns_hknpCollisionFilter_operator_delete

// @f4 0x1400656d0
namespace ns_hknpFlippedGetClosestPointsQueryCollector_operator_delete {
// addr: 0x1400656d0
// src: reasoned

extern unsigned int hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned int index);

struct ThreadData
{
    uint8_t unk00[0x58];
    void* unk58;
};

struct Allocator
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

void hknpFlippedGetClosestPointsQueryCollector_operator_delete(void* object)
{
    if (object != nullptr)
    {
        void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        ThreadData* threadData = (ThreadData*)tls;
        Allocator* allocator = (Allocator*)threadData->unk58;
        allocator->unk10(object, 0x30);
    }
}
}   // namespace ns_hknpFlippedGetClosestPointsQueryCollector_operator_delete
