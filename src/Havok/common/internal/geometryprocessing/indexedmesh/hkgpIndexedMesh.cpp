// Functions of Havok/common/internal/geometryprocessing/indexedmesh/hkgpIndexedMesh in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"

// @f4 0x14197b070
namespace ns_hkAlgorithm_quickSortRecursive_hkgpIndexedMesh_2 {
namespace hkgpIndexedMeshDefinitions
{
    struct Triangle
    {
        uint64_t         unk00;
        uint64_t         unk08;
        uint64_t         unk10;
        uint64_t         unk18;
        uint64_t         unk20;
        uint64_t         unk28;
        uint64_t         unk30;
        uint64_t         unk38;
        unsigned __int64 m_index;
        int              m_set;
        int              m_material;
        int              m_flags;
        int              m_lidx;
    };
}

namespace hkgpIndexedMeshInternals
{
    class TriangleSortLess
    {
    public:
        bool operator()(const hkgpIndexedMeshDefinitions::Triangle* a, const hkgpIndexedMeshDefinitions::Triangle* b) const
        {
            return a->m_index < b->m_index;
        }
    };
}

namespace hkAlgorithm
{
    template<typename T>
    inline void swap(T& x, T& y)
    {
        T t(x);
        x = y;
        y = t;
    }

    template<typename T>
    class less
    {
    public:
        bool operator()(const T& a, const T& b) { return a < b; }
    };

    // Sorts pArr[d..h] (inclusive): partition around the middle element, recurse left, loop right.
    // src: PC_PDB_2019 0x14197b070
    template<typename T, typename L>
    void quickSortRecursive(T* pArr, int d, int h, L cmpLess)
    {
        int i;
        int j;
        T str;
    begin:
        i = d;
        j = h;
        str = pArr[(d + h) >> 1];
        do
        {
            while (cmpLess(pArr[i], str))
            {
                i++;
            }
            while (cmpLess(str, pArr[j]))
            {
                j--;
            }
            if (j >= i)
            {
                if (j != i)
                {
                    swap(pArr[j], pArr[i]);
                }
                j--;
                i++;
            }
        } while (i <= j);

        if (d < j)
        {
            quickSortRecursive(pArr, d, j, cmpLess);
        }
        if (i < h)
        {
            d = i;
            goto begin;
        }
    }

    typedef hkgpIndexedMeshDefinitions::Triangle* TrianglePtr;
    template void quickSortRecursive<TrianglePtr, hkgpIndexedMeshInternals::TriangleSortLess>(
        TrianglePtr* pArr, int d, int h, hkgpIndexedMeshInternals::TriangleSortLess cmpLess);
}
}   // namespace ns_hkAlgorithm_quickSortRecursive_hkgpIndexedMesh_2

// @f4 0x14197b510
namespace ns_hkArray_dtor_hkgpIndexedMesh {
// The heap every array's block comes from: an object with a virtual free entry.
class Object {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

// An array of pointers: its block, the number in use, and the capacity with its flag bits.
struct PointerArray {
    void** data;
    uint32_t size;
    int32_t capacityAndFlags;
};

// Empties the array, frees its block when the array owns it, and marks it as owning nothing.
void hkArray_dtor_hkgpIndexedMesh(PointerArray* array)
{
    int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(capacityAndFlags & 0x3fffffff) * sizeof(void*);
        Object* allocator = reinterpret_cast<Object*>(&hkContainerHeapAllocator_s_alloc);
        allocator->unk20(array->data, bytes);
    }
    array->data = 0;
    array->capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_dtor_hkgpIndexedMesh

// @f4 0x14197b570
namespace ns_hkArray_hkgpIndexedMeshDefinitions_Edge_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x14197b570
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

namespace hkgpIndexedMeshDefinitions
{
	struct Edge
	{
	public:
		char m_pad[16];
	};
}

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x14197b570
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArray<hkgpIndexedMeshDefinitions::Edge, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_hkgpIndexedMeshDefinitions_Edge_hkContainerHeapAllocator_dtor

// @f4 0x14197b5f0
namespace ns_hkInplaceArray_dtor_hkgpIndexedMesh {
// The heap every array's block comes from: an object with a virtual free entry.
class Object {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

// An array of pointers: its block, the number in use, and the capacity with its flag bits.
struct PointerArray {
    void** data;
    uint32_t size;
    int32_t capacityAndFlags;
};

// Empties the array, frees its block when the array owns it, and marks it as owning nothing.
void hkInplaceArray_dtor_hkgpIndexedMesh(PointerArray* array)
{
    int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(capacityAndFlags & 0x3fffffff) * sizeof(void*);
        Object* allocator = reinterpret_cast<Object*>(&hkContainerHeapAllocator_s_alloc);
        allocator->unk20(array->data, bytes);
    }
    array->data = 0;
    array->capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkInplaceArray_dtor_hkgpIndexedMesh

// @f4 0x14197b650
namespace ns_hkInplaceArray_dtor_hkgpIndexedMesh_2 {
// The heap every array's block comes from: an object with a virtual free entry.
class Object {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

// An array of pointers: its block, the number in use, and the capacity with its flag bits.
struct PointerArray {
    void** data;
    uint32_t size;
    int32_t capacityAndFlags;
};

// Empties the array, frees its block when the array owns it, and marks it as owning nothing.
void hkInplaceArray_dtor_hkgpIndexedMesh_2(PointerArray* array)
{
    int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(capacityAndFlags & 0x3fffffff) * sizeof(void*);
        Object* allocator = reinterpret_cast<Object*>(&hkContainerHeapAllocator_s_alloc);
        allocator->unk20(array->data, bytes);
    }
    array->data = 0;
    array->capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkInplaceArray_dtor_hkgpIndexedMesh_2

// @f4 0x14197b6b0
namespace ns_hkPointerMap_dtor_hkgpIndexedMesh {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_hkMap(void*);
void hkMapBase_clearAndDeallocate_hkMap(void*, void*);

void hkPointerMap_dtor_hkgpIndexedMesh(void* apArg1)
{
    hkMapBase_clearAndDeallocate_hkMap(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_hkMap(apArg1);
}
}   // namespace ns_hkPointerMap_dtor_hkgpIndexedMesh

// @f4 0x14197b760
namespace ns_hkgpIndexedMesh_IEdgeCollapse_operator_delete {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkgpIndexedMesh_IEdgeCollapse_operator_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return;
}
}   // namespace ns_hkgpIndexedMesh_IEdgeCollapse_operator_delete

// @f4 0x14197b7a0
namespace ns_hkgpIndexedMesh_ITriangleRemoval_operator_delete {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkgpIndexedMesh_ITriangleRemoval_operator_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return;
}
}   // namespace ns_hkgpIndexedMesh_ITriangleRemoval_operator_delete

// @f4 0x14197b7e0
namespace ns_hkgpIndexedMesh_IVertexRemoval_operator_delete {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkgpIndexedMesh_IVertexRemoval_operator_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return;
}
}   // namespace ns_hkgpIndexedMesh_IVertexRemoval_operator_delete

// @f4 0x14197b820
namespace ns_hkgpIndexedMesh_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkgpIndexedMesh_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkgpIndexedMesh_operator_delete

// @f4 0x14197b960
namespace ns_hkgpIndexedMeshInternals_RingCollector_operator_call {
struct PtrArray_14197c4a0;

struct PtrArray_14197b960 {
    void** data;
    uint32_t size;
    uint32_t capacityBits;
};

struct PtrArrayOwner {
    PtrArray_14197b960* array;
    uint32_t unk08;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,PtrArray_14197c4a0*,uint32_t);

bool hkgpIndexedMeshInternals_RingCollector_operator_call(PtrArrayOwner* owner, void** source)
{
    owner->unk08++;
    PtrArray_14197b960* array = owner->array;
    void* value = *source;

    if (array->size == (array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (PtrArray_14197c4a0*)array, 8);

    array->data[(int64_t)(int32_t)array->size] = value;
    array->size++;
    return true;
}
}   // namespace ns_hkgpIndexedMeshInternals_RingCollector_operator_call

// @f4 0x14197ba10
namespace ns_hkgpIndexedMeshInternals_DefaultEdgeCollapseInterface_scalar_deleting_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hkgpIndexedMesh_IVertexRemoval_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hkgpIndexedMeshInternals_DefaultEdgeCollapseInterface_scalar_deleting_dtor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(hkgpIndexedMesh_IVertexRemoval_vftable);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return argument1;
}
}   // namespace ns_hkgpIndexedMeshInternals_DefaultEdgeCollapseInterface_scalar_deleting_dtor

// @f4 0x14197ba50
namespace ns_hkgpIndexedMesh_IEdgeCollapse_scalar_deleting_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hkgpIndexedMesh_IVertexRemoval_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hkgpIndexedMesh_IEdgeCollapse_scalar_deleting_dtor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(hkgpIndexedMesh_IVertexRemoval_vftable);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return argument1;
}
}   // namespace ns_hkgpIndexedMesh_IEdgeCollapse_scalar_deleting_dtor

// @f4 0x14197ba90
namespace ns_hkgpIndexedMesh_ITriangleRemoval_scalar_deleting_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hkgpIndexedMesh_IVertexRemoval_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hkgpIndexedMesh_ITriangleRemoval_scalar_deleting_dtor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(hkgpIndexedMesh_IVertexRemoval_vftable);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return argument1;
}
}   // namespace ns_hkgpIndexedMesh_ITriangleRemoval_scalar_deleting_dtor

// @f4 0x14197bad0
namespace ns_hkgpIndexedMesh_IVertexRemoval_scalar_deleting_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hkgpIndexedMesh_IVertexRemoval_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hkgpIndexedMesh_IVertexRemoval_scalar_deleting_dtor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(hkgpIndexedMesh_IVertexRemoval_vftable);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return argument1;
}
}   // namespace ns_hkgpIndexedMesh_IVertexRemoval_scalar_deleting_dtor

// @f4 0x14197bb10
namespace ns_hkgpIndexedMesh_scalar_deleting_dtor {
// src: PC_PDB_2019 0x14197bb10
// hkgpIndexedMesh's vector deleting destructor: runs the destructor, then (when asked) returns the object to the thread's
// Havok heap using its recorded allocation size (or the class size when none was recorded).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance();
    hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;
};

extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS index)

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

class __declspec(novtable) hkgpIndexedMesh : public hkReferencedObject
{
public:
    virtual ~hkgpIndexedMesh();

    void operator delete(void* p)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        int size = (b->m_memSizeAndFlags == 0xffff) ? (int)sizeof(hkgpIndexedMesh) : b->m_memSizeAndFlags;
        hkMemoryRouter::getInstance().heap().blockFree(p, size);
    }

    void* hkgpIndexedMesh_scalar_deleting_dtor(unsigned int auiFlags);

    uint8_t unk10[0x90 - 0x10];
};

// The compiler-generated vector deleting destructor, written out under the placeholder name.
void* hkgpIndexedMesh::hkgpIndexedMesh_scalar_deleting_dtor(unsigned int auiFlags)
{
    this->hkgpIndexedMesh::~hkgpIndexedMesh();
    if (auiFlags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_hkgpIndexedMesh_scalar_deleting_dtor

// @f4 0x14197bba0
namespace ns_hkArrayBase_hkgpIndexedMeshDefinitions_Triangle_append {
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
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    template<typename T>
    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
    }
};

namespace hkgpIndexedMeshDefinitions { struct Triangle; }

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // src: PC_PDB_2019 0x14197bba0
    void _append(hkMemoryAllocator& alloc, const T* a, int numtoinsert)
    {
        const int newsize = m_size + numtoinsert;
        if (newsize > getCapacity())
        {
            _reserve(alloc, newsize);
        }
        hkArrayUtil::copy<T>(m_data + m_size, a, numtoinsert);
        m_size = newsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkgpIndexedMeshDefinitions::Triangle*>::_append(hkMemoryAllocator& alloc, hkgpIndexedMeshDefinitions::Triangle* const* a, int numtoinsert);
}   // namespace ns_hkArrayBase_hkgpIndexedMeshDefinitions_Triangle_append

// @f4 0x14197bc40
namespace ns_hkArrayBase_hkgpIndexedMeshDefinitions_Triangle_clearAndDeallocate {
// addr: 0x141505ed0
// src: reasoned name

class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void hkArrayBase_hkgpIndexedMeshDefinitions_Triangle_clearAndDeallocate(ValueBuffer* buffer, Allocator* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_hkgpIndexedMeshDefinitions_Triangle_clearAndDeallocate

// @f4 0x14197bca0
namespace ns_hkArrayBase_hkgpIndexedMeshDefinitions_Edge_clearAndDeallocate {
// src: PC_PDB_2019 0x14197bca0
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

namespace hkgpIndexedMeshDefinitions
{
	struct Edge
	{
		char m_pad[16];
	};
}

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x14197bca0
template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template class hkArrayBase<hkgpIndexedMeshDefinitions::Edge>;
}   // namespace ns_hkArrayBase_hkgpIndexedMeshDefinitions_Edge_clearAndDeallocate

// @f4 0x14197bd00
namespace ns_hkArrayBase_hkgpIndexedMesh_EdgeMatch_expandOne {
// addr: 0x1414f8f70
// src: reasoned name -- Havok array expand-by-one for a 16-byte element type

class hkMemoryAllocator;

// Grows the array storage when it is full.
void hkArrayUtil_reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);

struct hkVector4f {
    float x;
    float y;
    float z;
    float w;
};

struct hkArrayBase {
    hkVector4f* m_data;
    int m_size;
    int m_capacityAndFlags;
};

hkVector4f& hkArrayBase_hkgpIndexedMesh_EdgeMatch_expandOne(hkArrayBase* array, hkMemoryAllocator& allocator)
{
    if (array->m_size == (array->m_capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil_reserveMore(allocator, array, sizeof(hkVector4f));
    }
    return array->m_data[array->m_size++];
}
}   // namespace ns_hkArrayBase_hkgpIndexedMesh_EdgeMatch_expandOne

// @f4 0x14197bd50
namespace ns_hkArrayBase_hkgpIndexedMesh_SetInfos_expandOne {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h
// src: PC_PDB_2019 0x14197bd50 (the real name: struct hkgpIndexedMesh::SetInfos & hkArrayBase<struct hkgpIndexedMesh::SetInfos>::_expandOne(class hkMemoryAllocator &)); 0x1414d7200 (hkArrayUtil::_reserveMore)

class hkMemoryAllocator;

namespace hkTrait
{
    struct TypeIsClass
    {
    };
}

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);

    template <typename T>
    static void construct(T* t, int n, hkTrait::TypeIsClass)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T;
        }
    }
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF), DONT_DEALLOCATE_FLAG = int(0x80000000) };

    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    T& _expandOne(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// hkArrayBase<T>::_expandOne (src: PC_PDB_2019 0x14197bd50); f4check binds no target at this address under the map's name, so the function keeps its placeholder.
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
    if (m_size == getCapacity())
    {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
    }
    hkArrayUtil::construct(m_data + m_size, 1, hkTrait::TypeIsClass());
    return m_data[m_size++];
}

struct hkContainerHeapAllocator;

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
};

// src: PDB 1.10.155 (the member of hkgpIndexedMesh::SetInfos)
class hkgpIndexedMesh
{
public:
    struct SetInfos
    {
        hkArray<int, hkContainerHeapAllocator> m_links;
    };
};

template hkgpIndexedMesh::SetInfos& hkArrayBase<hkgpIndexedMesh::SetInfos>::_expandOne(hkMemoryAllocator& alloc);
}   // namespace ns_hkArrayBase_hkgpIndexedMesh_SetInfos_expandOne

// @f4 0x14197bdb0
namespace ns_hkArrayBase_hkArray_int_hkContainerHeapAllocator_expandOne {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h
// src: PC_PDB_2019 0x14197bd50 (the real name: struct hkgpIndexedMesh::SetInfos & hkArrayBase<struct hkgpIndexedMesh::SetInfos>::_expandOne(class hkMemoryAllocator &)); 0x1414d7200 (hkArrayUtil::_reserveMore)

class hkMemoryAllocator;

namespace hkTrait
{
    struct TypeIsClass
    {
    };
}

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);

    template <typename T>
    static void construct(T* t, int n, hkTrait::TypeIsClass)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T;
        }
    }
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF), DONT_DEALLOCATE_FLAG = int(0x80000000) };

    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    T& _expandOne(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// hkArrayBase<T>::_expandOne (src: PC_PDB_2019 0x14197bd50); f4check binds no target at this address under the map's name, so the function keeps its placeholder.
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
    if (m_size == getCapacity())
    {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
    }
    hkArrayUtil::construct(m_data + m_size, 1, hkTrait::TypeIsClass());
    return m_data[m_size++];
}

struct hkContainerHeapAllocator;

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
};

// src: PDB 1.10.155 (the member of hkgpIndexedMesh::SetInfos)
class hkgpIndexedMesh
{
public:
    struct SetInfos
    {
        hkArray<int, hkContainerHeapAllocator> m_links;
    };
};

template hkgpIndexedMesh::SetInfos& hkArrayBase<hkgpIndexedMesh::SetInfos>::_expandOne(hkMemoryAllocator& alloc);
}   // namespace ns_hkArrayBase_hkArray_int_hkContainerHeapAllocator_expandOne

// @f4 0x14197be10
namespace ns_hkArrayBase_hkgpIndexedMeshDefinitions_Triangle_pushBack {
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

namespace hkgpIndexedMeshDefinitions { struct Triangle; }

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x14197be10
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

template void hkArrayBase<hkgpIndexedMeshDefinitions::Triangle*>::_pushBack(hkMemoryAllocator& alloc, hkgpIndexedMeshDefinitions::Triangle* const& t);
}   // namespace ns_hkArrayBase_hkgpIndexedMeshDefinitions_Triangle_pushBack

// @f4 0x14197be60
namespace ns_hkArrayBase_hkgpIndexedMeshDefinitions_Vertex_pushBack {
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

namespace hkgpIndexedMeshDefinitions { struct Vertex; }

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x14197be60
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

template void hkArrayBase<hkgpIndexedMeshDefinitions::Vertex*>::_pushBack(hkMemoryAllocator& alloc, hkgpIndexedMeshDefinitions::Vertex* const& t);
}   // namespace ns_hkArrayBase_hkgpIndexedMeshDefinitions_Vertex_pushBack

// @f4 0x14197beb0
namespace ns_hkArrayBase_hkgpIndexedMeshDefinitions_Edge_pushBack {
struct PtrArray_14197c4a0;

struct TwoQwordEntry
{
    uint64_t unk00;
    uint64_t unk08;
};

struct TwoQwordEntryArray
{
    TwoQwordEntry* data;
    int32_t size;
    uint32_t capacityBits;
};
void hkArrayUtil_reserveMore(void*,PtrArray_14197c4a0*,uint32_t);

void hkArrayBase_hkgpIndexedMeshDefinitions_Edge_pushBack(TwoQwordEntryArray* array, void* lock, const TwoQwordEntry* entry)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, (PtrArray_14197c4a0*)array, 0x10);

    TwoQwordEntry* slot = array->data + array->size;
    if (slot != 0)
        *slot = *entry;

    array->size++;
}
}   // namespace ns_hkArrayBase_hkgpIndexedMeshDefinitions_Edge_pushBack

// @f4 0x14197bf10
namespace ns_hkArrayBase_hkgpIndexedMeshDefinitions_Triangle_reserve {
struct HashSlot
{
    uint32_t value;
};

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot* slot, void* key, HashTable* table, int capacity, int mode);

HashSlot* hkArrayBase_hkgpIndexedMeshDefinitions_Triangle_reserve(HashTable* table, HashSlot* slot, void* key, int capacity)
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
}   // namespace ns_hkArrayBase_hkgpIndexedMeshDefinitions_Triangle_reserve

// @f4 0x14197bf60
namespace ns_hkArrayBase_reserve_hkgpIndexedMesh {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xc];
    int mc; // +0xc
};

struct Object2
{
    int m0; // +0x0
};

void hkArrayUtil_reserve(void*, void*, Object*, int, int);

void* hkArrayBase_reserve_hkgpIndexedMesh(Object* apArg1, Object2* apArg2, void* apArg3, int apArg4)
{
    if (((int)(apArg1->mc & 0x3fffffff)) < apArg4)
    {
        hkArrayUtil_reserve(apArg2, apArg3, apArg1, (apArg4 < ((int)((apArg1->mc & 0x3fffffff) + (apArg1->mc & 0x3fffffff))) ? (apArg1->mc & 0x3fffffff) + (apArg1->mc & 0x3fffffff) : apArg4), 0x10);
        return apArg2;
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace ns_hkArrayBase_reserve_hkgpIndexedMesh

// @f4 0x14197bfb0
namespace ns_hkArrayBase_hkgpIndexedMeshDefinitions_Triangle_reserveExactly {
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
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Grows the capacity to exactly n when it is smaller.
    // src: PC_PDB_2019 0x14197bfb0
    hkResult _reserveExactly(hkMemoryAllocator& alloc, int n)
    {
        if (getCapacity() < n)
        {
            return hkArrayUtil::_reserve(alloc, this, n, sizeof(T));
        }
        return HK_SUCCESS;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkgpIndexedMeshDefinitions {
struct Triangle;
}

template hkResult hkArrayBase<hkgpIndexedMeshDefinitions::Triangle*>::_reserveExactly(hkMemoryAllocator& alloc, int n);
}   // namespace ns_hkArrayBase_hkgpIndexedMeshDefinitions_Triangle_reserveExactly
