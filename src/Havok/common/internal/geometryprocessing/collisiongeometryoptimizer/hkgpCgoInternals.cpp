// Functions of Havok/common/internal/geometryprocessing/collisiongeometryoptimizer/hkgpCgoInternals in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <stdint.h>
#include <new>
#include <intrin.h>

// @f4 0x1419f15a0
namespace ns_hkgpCgoInternal_getBestEdge {
extern float real_7f7fffee;

struct hkgpCgoInternal
{
    struct EdgeInfo
    {
        char unk00[0x20];
        float m_error;
    };
    struct TreeNode
    {
        EdgeInfo* m_key;
        int m_left;
        int m_right;
        int m_parent;
        int m_pad;
    };
    struct SortedTree
    {
        TreeNode* m_nodes;
        char pad[0xc];
        int m_root;
    };

    char unk00[0x120];
    SortedTree m_edgesTree;

    // src: PC_PDB_2019 0x1419f15a0
    EdgeInfo* getBestEdge();
};

// src: PC_PDB_2019 0x1419f15a0
hkgpCgoInternal::EdgeInfo* hkgpCgoInternal::getBestEdge()
{
    SortedTree* tree = &m_edgesTree;
    if (m_edgesTree.m_root != 0)
    {
        int node = tree->m_root;
        while (node != 0)
        {
            int left = tree->m_nodes[node].m_left;
            if (left == 0)
                break;
            node = left;
        }
        EdgeInfo* best = m_edgesTree.m_nodes[node].m_key;
        if (real_7f7fffee > best->m_error)
            return best;
    }
    return 0;
}
}   // namespace ns_hkgpCgoInternal_getBestEdge

// @f4 0x1419f1600
namespace ns_hkgpCgoInternal_getErrors {
namespace hkAlgorithm {
    template <typename T>
    class less {
    public:
        bool operator()(const T& a, const T& b) const { return a < b; }
    };

    template <typename T, typename Cmp>
    void quickSortRecursive(T* pArr, int lo, int hi, Cmp cmp);

    template <typename T, typename Cmp>
    inline void quickSort(T* pArr, int iSize, Cmp cmpLess) {
        if (iSize > 1) {
            quickSortRecursive(pArr, 0, iSize - 1, cmpLess);
        }
    }

    template <typename T>
    inline void quickSort(T* pArr, int iSize) {
        quickSort(pArr, iSize, less<T>());
    }
}

struct Item_9f1600 {
    char pad[0x20];
    float m_val;
};

struct Slot_9f1600 {
    Item_9f1600* m_ptr;
    int m_freeIdx;
    int m_pad0;
    hkUint64 m_pad1;
};

struct Obj_9f1600 {
    char pad[0x120];
    hkArray<Slot_9f1600> m_slots;
    int m_firstFree;
    int m_numActive;

    int getFirst() const {
        for (int i = 1; i < m_slots.getSize(); ++i) {
            if (m_slots[i].m_freeIdx != i) {
                return i;
            }
        }
        return 0;
    }

    int getNext(int idx) const {
        if (idx == 0) {
            return 0;
        }
        for (int i = idx + 1; i < m_slots.getSize(); ++i) {
            if (m_slots[i].m_freeIdx != i) {
                return i;
            }
        }
        return 0;
    }

    void collect(hkArray<float>& out) const;
};

void Obj_9f1600::collect(hkArray<float>& out) const {
    out.clear();
    if (m_numActive == 0) {
        return;
    }
    for (int i = getFirst(); i != 0; i = getNext(i)) {
        out.pushBack(m_slots[i].m_ptr->m_val);
    }
    hkAlgorithm::quickSort(out.begin(), out.getSize());
}
}   // namespace ns_hkgpCgoInternal_getErrors

// @f4 0x1419f51c0
namespace ns_hkAlgorithm_quickSortRecursive_hkgpCgoInternals_2 {
namespace hkgpCgoInternal {

struct Triangle {
    uint64_t uiPad00[8];
    uint64_t uiKey;
};

struct HTriangle {
    Triangle* pTriangle;
};

}

namespace hkAlgorithm {

template <typename T>
struct less {
    bool operator()(const T& arA, const T& arB) const {
        return arA.pTriangle->uiKey < arB.pTriangle->uiKey;
    }
};

void quickSortRecursive(
    hkgpCgoInternal::HTriangle* pArr,
    int d,
    int h,
    less<hkgpCgoInternal::HTriangle> cmpLess)
{
    begin:
    int i = h;
    int j = d;
    hkgpCgoInternal::HTriangle str = pArr[(d + h) >> 1];

    do
    {
        while (cmpLess(pArr[j], str)) j++;
        while (cmpLess(str, pArr[i])) i--;

        if (i >= j)
        {
            if (i != j)
            {
                hkgpCgoInternal::HTriangle zal = pArr[i];
                pArr[i] = pArr[j];
                pArr[j] = zal;
            }
            i--;
            j++;
        }
    } while (j <= i);

    if (d < i)
    {
        quickSortRecursive(pArr, d, i, cmpLess);
    }
    if (j < h)
    {
        d = j;
        goto begin;
    }
}

}
}   // namespace ns_hkAlgorithm_quickSortRecursive_hkgpCgoInternals_2

// @f4 0x1419f53a0
namespace ns_hkSortedTree_traverseMinMax {
extern const float real_7f7fffee;

namespace hkgpCgoInternal
{
    // src: PDB 1.10.155
    struct EdgeInfo
    {
        char m_edge[0x10];       // hkgpIndexedMeshDefinitions::Edge
        hkVector4f m_vertex;     // midpoint of the edge
        float m_error;           // collapse error
    };

    // src: PDB 1.10.155
    struct ErrorCollector
    {
        hkArray<float, hkContainerHeapAllocator> m_values;
    };
}

// src: PDB 1.10.155
template <typename T, typename COMP, typename INDEX, int GROWTH>
struct hkSortedTree
{
    struct Node
    {
        T m_value;
        INDEX m_children[2];
        INDEX m_parent;
    };

    hkArray<Node, hkContainerHeapAllocator> m_nodes;
    int m_size;
    INDEX m_root;
};

typedef hkSortedTree<hkgpCgoInternal::EdgeInfo*, hkgpCgoInternal::EdgeInfo, int, 16> Tree;

void hkSortedTree_traverseMinMax(const Tree* tree, hkgpCgoInternal::ErrorCollector* functor, int root)
{
    const float maxError = real_7f7fffee;

    for (;;)
    {
        if (root == 0)
            root = tree->m_root;

        if (root == 0)
            return;

        const Tree::Node& node = tree->m_nodes[root];

        if (node.m_children[0] != 0)
            hkSortedTree_traverseMinMax(tree, functor, node.m_children[0]);

        if (node.m_value->m_error < maxError)
            functor->m_values.pushBack(node.m_value->m_error);

        if (node.m_children[1] == 0)
            return;

        root = node.m_children[1];
    }
}
}   // namespace ns_hkSortedTree_traverseMinMax

// @f4 0x1419f5660
namespace ns_hkInplaceArray_float_128_hkContainerHeapAllocator_dtor {
// The heap every buffer's block comes from: an object with a virtual free entry.
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

// A block of values with the count of them and the flags that count carries.
struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

// Frees the buffer's block and marks the buffer empty.
void hkInplaceArray_float_128_hkContainerHeapAllocator_dtor(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkInplaceArray_float_128_hkContainerHeapAllocator_dtor

// @f4 0x1419f56d0
namespace ns_hkgpCgoInternal_ErrorCollector_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1419f56d0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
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
}   // namespace ns_hkgpCgoInternal_ErrorCollector_dtor

// @f4 0x1419f5740
namespace ns_hkgpCgoInternal_ProcessConfig_dtor {
extern unsigned char hkContainerHeapAllocator_s_alloc[];

class hkMemoryAllocator
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void bufFree(void* p, int numBytes);
};

struct hkVector4f_9f5740
{
    uint8_t data[16];
};

struct HTriangle
{
    uint8_t data[8];
};

template <typename T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate()
    {
        int capacityAndFlags = m_capacityAndFlags;
        m_size = 0;
        if (capacityAndFlags >= 0)
        {
            reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->bufFree(m_data, (capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkSimdFloat32;
enum hkgpCgoInternal_Action;

namespace hkgpCgoInternal
{

struct ProcessConfig
{
    hkArray<HTriangle> m_ring;
    hkArray<hkVector4f_9f5740> m_planes;
    hkSimdFloat32* m_vtxError;
    hkSimdFloat32* m_vertexW;
    uint8_t pad40[0x60];
    hkgpCgoInternal_Action* m_action;
    hkSimdFloat32* m_maxError;
    hkVector4f_9f5740* m_vertex;

    ~ProcessConfig();
};

// src: PC_PDB_2019 0x1419f5740
ProcessConfig::~ProcessConfig()
{
    m_planes.clearAndDeallocate();
    m_ring.clearAndDeallocate();
}

}
}   // namespace ns_hkgpCgoInternal_ProcessConfig_dtor

// @f4 0x1419f57d0
namespace ns_hkgpJobQueue_Box_hkgpCgoInternal_UpdateJob_operator_new {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkgpJobQueue_Box_hkgpCgoInternal_UpdateJob_operator_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x58));
  return;
}
}   // namespace ns_hkgpJobQueue_Box_hkgpCgoInternal_UpdateJob_operator_new

// @f4 0x1419f5800
namespace ns_hkgpJobQueue_Box_hkgpCgoInternal_UpdateJob_operator_delete {
// hkgpIndexedMesh::EdgeBarrier::operator delete  // src: PC_PDB_2019 0x1419f5800

extern unsigned hkMemoryRouter_s_memoryRouter;               // hkMemoryRouter::s_memoryRouter.m_slotID

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

// Allocator vtable (Havok memory allocator interface)
struct AllocatorVtable
{
    void* reserved;
    void* (__fastcall* allocate)(void* allocator, unsigned __int64 size);
    void (__fastcall* deallocate)(void* allocator, void* p, unsigned __int64 size);
};

// Allocator object (vtable pointer + implementation data)
struct Allocator
{
    AllocatorVtable* vtable;
};

namespace hkgpIndexedMesh
{
    struct EdgeBarrier
    {
        static void operator delete(void* p, unsigned __int64 nbytes);
    };
}

void hkgpIndexedMesh::EdgeBarrier::operator delete(void* p, unsigned __int64 nbytes) // src: PC_PDB_2019 0x1419f5800
{
    if (p != nullptr)
    {
        Allocator** router = (Allocator**)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        Allocator* allocator = router[11];
        allocator->vtable->deallocate(allocator, p, 88);
    }
}
}   // namespace ns_hkgpJobQueue_Box_hkgpCgoInternal_UpdateJob_operator_delete

// @f4 0x1419f5840
namespace ns_hkgpIndexedMesh_EdgeBarrier_operator_delete {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkgpIndexedMesh_EdgeBarrier_operator_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return;
}
}   // namespace ns_hkgpIndexedMesh_EdgeBarrier_operator_delete

// @f4 0x1419f5880
namespace ns_hkgpCgoInternal_ICollapse_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

void hkgpCgoInternal_ICollapse_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkgpCgoInternal_ICollapse_operator_delete

// @f4 0x1419f5a40
namespace ns_hkgpCgoInternal_ArrayCollector_int_operator_call {
struct PtrArray_1419f5d30;

void hkArrayUtil_reserveMore(void*,PtrArray_1419f5d30*,int32_t);
extern uint8_t hkContainerHeapAllocator_s_alloc;

struct IntArray
{
    int* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
inline void constructWithCopy(T* p, int n, const T& value)
{
    for (int i = 0; i < n; ++i)
    {
        p[i] = value;
    }
}

namespace hkgpCgoInternal
{
    // src: PC_PDB_2019 0x1419f5a40
    template <typename T>
    struct ArrayCollector
    {
        void operator()(const T& item);

        IntArray& m_items;
    };
}

// src: PC_PDB_2019 0x1419f5a40
template <>
void hkgpCgoInternal::ArrayCollector<int>::operator()(const int& item)
{
    IntArray& items = m_items;
    if (items.m_size == (items.m_capacityAndFlags & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (PtrArray_1419f5d30*)&items, sizeof(int));
    }
    constructWithCopy(items.m_data + items.m_size, 1, item);
    items.m_size++;
}
}   // namespace ns_hkgpCgoInternal_ArrayCollector_int_operator_call

// @f4 0x1419f5a90
namespace ns_hkgpCgoInternal_ArrayCollector_hkgpCgoInternal_HTriangle_operator_call {
struct PtrArray_1419f5d30;

struct PtrArray_1419f5a90 {
    uint64_t* data;
    int32_t size;
    uint32_t sizeAndFlags;
};

struct PtrArrayOwner {
    PtrArray_1419f5a90* array;
};

extern uint8_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,PtrArray_1419f5d30*,int32_t);

void hkgpCgoInternal_ArrayCollector_hkgpCgoInternal_HTriangle_operator_call(PtrArrayOwner* owner, const uint64_t* value)
{
    PtrArray_1419f5a90* array = owner->array;

    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (PtrArray_1419f5d30*)array, 8);

    uint64_t* slot = &array->data[array->size];
    if (slot != 0)
        *slot = *value;
    ++array->size;
}
}   // namespace ns_hkgpCgoInternal_ArrayCollector_hkgpCgoInternal_HTriangle_operator_call

// @f4 0x1419f5b50
namespace ns_hkgpCgoInternal_ErrorCollector_operator_call {
struct PtrArray_1419f5d30;

struct IntArray {
    int32_t* data;
    uint32_t size;
    uint32_t capacity;
};

struct FloatHolder {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t value;
};

extern uint8_t hkContainerHeapAllocator_s_alloc;
extern float real_7f7fffee;
void hkArrayUtil_reserveMore(void*,PtrArray_1419f5d30*,int32_t);

void hkgpCgoInternal_ErrorCollector_operator_call(IntArray* array, uint32_t unused, FloatHolder* holder)
{
    if (real_7f7fffee > *(float*)&holder->value)
    {
        if (array->size == (array->capacity & 0x3fffffff))
            hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (PtrArray_1419f5d30*)array, 4);

        array->data[(int64_t)(int32_t)array->size] = holder->value;
        array->size++;
    }
}
}   // namespace ns_hkgpCgoInternal_ErrorCollector_operator_call

// @f4 0x1419f5bc0
namespace ns_hkgpJobQueue_Box_hkgpCgoInternal_UpdateJob_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkgpJobQueue_IJob_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target(void* self, uint32_t flags) {
    hkgpJobQueue_IJob_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x58);
    }
    return self;
}
}   // namespace ns_hkgpJobQueue_Box_hkgpCgoInternal_UpdateJob_scalar_deleting_dtor

// @f4 0x1419f5c10
namespace ns_hkgpIndexedMesh_EdgeBarrier_scalar_deleting_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hkgpIndexedMesh_EdgeBarrier_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hkgpIndexedMesh_EdgeBarrier_scalar_deleting_dtor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(hkgpIndexedMesh_EdgeBarrier_vftable);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return argument1;
}
}   // namespace ns_hkgpIndexedMesh_EdgeBarrier_scalar_deleting_dtor

// @f4 0x1419f5c50
namespace ns_hkgpCgoInternal_ICollapse_scalar_deleting_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hkgpIndexedMesh_IVertexRemoval_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hkgpCgoInternal_ICollapse_scalar_deleting_dtor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(hkgpIndexedMesh_IVertexRemoval_vftable);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x18));
  }
  return argument1;
}
}   // namespace ns_hkgpCgoInternal_ICollapse_scalar_deleting_dtor

// @f4 0x1419f5c90
namespace ns_hkArrayBase_hkgpCgoInternal_TriangleInfo_expandOne {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Appends one uninitialized element and returns it.
    // src: PC_PDB_2019 0x1419f5c90
    T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        return m_data[m_size++];
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkgpCgoInternal {
struct TriangleInfo
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};
}

template hkgpCgoInternal::TriangleInfo& hkArrayBase<hkgpCgoInternal::TriangleInfo>::_expandOne(hkMemoryAllocator& alloc);
}   // namespace ns_hkArrayBase_hkgpCgoInternal_TriangleInfo_expandOne

// @f4 0x1419f5ce0
namespace ns_hkArrayBase_hkgpCgoInternal_EdgeInfo_pushBack {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

namespace hkgpCgoInternal { struct EdgeInfo; }

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x1419f5ce0
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkgpCgoInternal::EdgeInfo*>::_pushBack(hkMemoryAllocator& alloc, hkgpCgoInternal::EdgeInfo* const& t);
}   // namespace ns_hkArrayBase_hkgpCgoInternal_EdgeInfo_pushBack

// @f4 0x1419f5d30
namespace ns_hkArrayBase_hkgpCgoInternal_HTriangle_pushBack {
struct PtrArray_1419f5d30 {
    void** items;
    int32_t size;
    uint32_t sizeAndFlags;
};

void hkArrayUtil_reserveMore(void* lock, PtrArray_1419f5d30* array, int32_t itemSize);

void hkArrayBase_hkgpCgoInternal_HTriangle_pushBack(PtrArray_1419f5d30* array, void* lock, void** value)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, array, 8);

    void** slot = &array->items[array->size];
    if (slot != 0)
        *slot = *value;
    ++array->size;
}
}   // namespace ns_hkArrayBase_hkgpCgoInternal_HTriangle_pushBack

// @f4 0x1419f5d90
namespace ns_hkArrayBase_hkgpCgoInternal_EdgeInfo_reserve_hkgpCgoInternals {
struct HashSlot_1419f5d90
{
    uint32_t value;
};

struct HashTable_1419f5d90
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot_1419f5d90* slot, void* key, HashTable_1419f5d90* table, int capacity, int mode);

HashSlot_1419f5d90* hkArrayBase_hkgpCgoInternal_EdgeInfo_reserve(HashTable_1419f5d90* table, HashSlot_1419f5d90* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, key, table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkgpCgoInternal_EdgeInfo_reserve_hkgpCgoInternals

// @f4 0x1419f5de0
namespace ns_hkArrayBase_hkgpIndexedMeshDefinitions_Edge_reserve {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1419f5de0
template <>
hkResult hkArrayBase<Elem>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_hkgpIndexedMeshDefinitions_Edge_reserve

// @f4 0x1419f5e30
namespace ns_hkArrayBase_hkgpCgoInternal_EdgeInfo_reserve_hkgpCgoInternals_2 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[48];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1419f5e30
template <>
hkResult hkArrayBase<Elem>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_hkgpCgoInternal_EdgeInfo_reserve_hkgpCgoInternals_2

// @f4 0x1419f5e80
namespace ns_hkArrayBase_hkgpCgoInternal_HTriangle_reserve {
struct HashSlot_1419f5d90;
struct HashTable_1419f5d90;

struct HashSlot_1419f5e80
{
    uint32_t value;
};

struct HashTable_1419f5e80
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_1419f5d90*,void*,HashTable_1419f5d90*,int,int);

HashSlot_1419f5e80* hkArrayBase_hkgpCgoInternal_HTriangle_reserve(HashTable_1419f5e80* table, HashSlot_1419f5e80* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_1419f5d90*)slot, key, (HashTable_1419f5d90*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkgpCgoInternal_HTriangle_reserve

// @f4 0x1419f5ed0
namespace ns_hkArrayBase_hkgpCgoInternal_Set_reserve {
struct HashSlot_1419f5d90;
struct HashTable_1419f5d90;

struct HashSlot_1419f5ed0
{
    uint32_t value;
};

struct HashTable_1419f5ed0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_1419f5d90*,void*,HashTable_1419f5d90*,int,int);

HashSlot_1419f5ed0* hkArrayBase_hkgpCgoInternal_Set_reserve(HashTable_1419f5ed0* table, HashSlot_1419f5ed0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_1419f5d90*)slot, key, (HashTable_1419f5d90*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkgpCgoInternal_Set_reserve

// @f4 0x1419f5f20
namespace ns_hkArrayBase_hkgpCgoInternal_TriangleInfo_reserve {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[64];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1419f5f20
template <>
hkResult hkArrayBase<Elem>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_hkgpCgoInternal_TriangleInfo_reserve

// @f4 0x1419f5f70
namespace ns_hkArrayBase_hkgpCgoInternal_VertexInfo_reserve {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[64];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1419f5f70
template <>
hkResult hkArrayBase<Elem>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_hkgpCgoInternal_VertexInfo_reserve

// @f4 0x1419f5fc0
namespace ns_hkArrayBase_hkAabb_reserve {
struct HashSlot_1419f5d90;
struct HashTable_1419f5d90;

struct HashSlot_1419f5fc0
{
    uint32_t value;
};

struct HashTable_1419f5fc0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_1419f5d90*,void*,HashTable_1419f5d90*,int,int);

HashSlot_1419f5fc0* hkArrayBase_hkAabb_reserve(HashTable_1419f5fc0* table, HashSlot_1419f5fc0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_1419f5d90*)slot, key, (HashTable_1419f5d90*)table, capacity, 0x20);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkAabb_reserve

// @f4 0x1419f7020
namespace ns_hkArray_hkgpCgoInternal_VertexInfo_hkContainerHeapAllocator_setSize {
// src: PC_PDB_2019 0x1419f7020 (hkArray<hkgpCgoInternal::VertexInfo,hkContainerHeapAllocator>::setSize)

class hkMemoryAllocator;

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc

// src: Havok (hkResult)
class hkResult
{
public:
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;
};

// src: Havok (hkArrayUtil::_reserve)
hkResult hkArrayUtil_reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

// src: Havok (hkArrayUtil)
namespace hkArrayUtil
{
    template <class T>
    inline void destruct(T* p, int numElements)
    {
        for (int i = numElements - 1; i >= 0; i--)
            p[i].~T();
    }

    template <class T>
    inline void construct(T* p, int numElements)
    {
        for (int i = 0; i < numElements; i++)
            new (p + i) T;
    }
}

// src: Havok (hkContainerHeapAllocator)
struct hkContainerHeapAllocator
{
    struct Allocator
    {
        static hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
    };
};

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase
{
public:
    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }

    __forceinline void _setSize(hkMemoryAllocator& alloc, int n)
    {
        if (getCapacity() < n) {
            int capacity2 = 2 * getCapacity();
            int newCapacity = (n < capacity2) ? capacity2 : n;
            hkArrayUtil_reserve(alloc, this, newCapacity, sizeof(T));
        }
        hkArrayUtil::destruct<T>(m_data + n, m_size - n);
        hkArrayUtil::construct<T>(m_data + m_size, n - m_size);
        m_size = n;
    }

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkArray<T, Allocator>)
template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void setSize(int size);
};

template <class T, class Allocator>
void hkArray<T, Allocator>::setSize(int size)
{
    this->_setSize(Allocator::Allocator::get(this), size);
}

namespace hkgpCgoInternal
{
    // src: PC_PDB_2019 (hkgpCgoInternal::VertexInfo); member names are reasoned
    struct VertexInfo
    {
        ~VertexInfo();

        hkArrayBase<int> m_triangles;   // 00
        hkArrayBase<int> m_edges;       // 10
        hkArrayBase<int> m_vertices;    // 20
        float m_cost[4];                // 30
    };
}

template void hkArray<hkgpCgoInternal::VertexInfo, hkContainerHeapAllocator>::setSize(int size);
}   // namespace ns_hkArray_hkgpCgoInternal_VertexInfo_hkContainerHeapAllocator_setSize

// @f4 0x1419f71b0
namespace ns_hkArray_int_hkContainerHeapAllocator_swap {
void hkArray_int_hkContainerHeapAllocator_swap(uint64_t *argument1,uint64_t *argument2)
{
  uint32_t value1;
  uint64_t value2;

  value2 = *argument1;
  *argument1 = *argument2;
  *argument2 = value2;
  value1 = *(uint32_t *)(argument1 + 1);
  *(uint32_t *)(argument1 + 1) = *(uint32_t *)(argument2 + 1);
  *(uint32_t *)(argument2 + 1) = value1;
  value1 = *(uint32_t *)((int64_t)argument1 + 0xc);
  *(uint32_t *)((int64_t)argument1 + 0xc) = *(uint32_t *)((int64_t)argument2 + 0xc);
  *(uint32_t *)((int64_t)argument2 + 0xc) = value1;
  return;
}
}   // namespace ns_hkArray_int_hkContainerHeapAllocator_swap

// @f4 0x1419f71e0
namespace ns_hkArray_hkgpCgoInternal_HTriangle_hkContainerHeapAllocator_swap {
void hkArray_hkgpCgoInternal_HTriangle_hkContainerHeapAllocator_swap(uint64_t *argument1,uint64_t *argument2)
{
  uint32_t value1;
  uint64_t value2;

  value2 = *argument1;
  *argument1 = *argument2;
  *argument2 = value2;
  value1 = *(uint32_t *)(argument1 + 1);
  *(uint32_t *)(argument1 + 1) = *(uint32_t *)(argument2 + 1);
  *(uint32_t *)(argument2 + 1) = value1;
  value1 = *(uint32_t *)((int64_t)argument1 + 0xc);
  *(uint32_t *)((int64_t)argument1 + 0xc) = *(uint32_t *)((int64_t)argument2 + 0xc);
  *(uint32_t *)((int64_t)argument2 + 0xc) = value1;
  return;
}
}   // namespace ns_hkArray_hkgpCgoInternal_HTriangle_hkContainerHeapAllocator_swap

// @f4 0x1419f7210
namespace ns_hkgpCgoInternal_HTriangle_triangle {
namespace hkgpIndexedMeshDefinitions
{
    struct Triangle;
}

namespace hkgpCgoInternal
{
    struct HTriangle
    {
        hkgpIndexedMeshDefinitions::Triangle* m_triangle;

        hkgpIndexedMeshDefinitions::Triangle* triangle() const;
    };

    // src: PC_PDB_2019 0x1419f7210
    hkgpIndexedMeshDefinitions::Triangle* HTriangle::triangle() const
    {
        return m_triangle;
    }
}
}   // namespace ns_hkgpCgoInternal_HTriangle_triangle
