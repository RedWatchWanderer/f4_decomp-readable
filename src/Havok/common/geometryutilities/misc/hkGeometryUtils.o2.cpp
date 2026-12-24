// Functions of Havok/common/geometryutilities/misc/hkGeometryUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <new>

// @f4 0x141836070
namespace ns_hkArray_weldVerticesVirtualNs_VertexRef_hkContainerHeapAllocator_ctor {
class hkMemoryAllocator {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void* bufAlloc(int& reqNumBytesInOut);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;  // hkContainerHeapAllocator::s_alloc

inline hkMemoryAllocator& getAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct Element {
    char bytes[0x20];
};

struct Array {
    Element* m_data;   // 00
    int m_size;              // 08
    int m_capacityAndFlags;  // 0c
};

// src: PC_PDB_2019 0x141836070 (hkArray<weldVerticesVirtualNs::VertexRef,hkContainerHeapAllocator>::hkArray<weldVerticesVirtualNs::VertexRef,hkContainerHeapAllocator>)
// An array of n elements: a buffer from the container allocator (its capacity is what the allocator gave), or empty for 0.
Array* hkArray_weldVerticesVirtualNs_VertexRef_hkContainerHeapAllocator_ctor(Array* array, int n)
{
    array->m_data = 0;
    array->m_size = 0;
    array->m_capacityAndFlags = 0x80000000;
    int size = n;
    Element* data = 0;
    if (n) {
        int numBytes = n * (int)sizeof(Element);
        data = (Element*)getAllocator().bufAlloc(numBytes);
        n = numBytes / (int)sizeof(Element);
    }
    array->m_size = size;
    array->m_data = data;
    array->m_capacityAndFlags = n ? n : 0x80000000;
    return array;
}
}   // namespace ns_hkArray_weldVerticesVirtualNs_VertexRef_hkContainerHeapAllocator_ctor

// @f4 0x1418360f0
namespace ns_hkArray_triInfo_hkContainerTempAllocator_ctor {
class hkMemoryAllocator {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void* bufAlloc(int& reqNumBytesInOut);
};

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;  // hkContainerTempAllocator::s_alloc

inline hkMemoryAllocator& getAllocator()
{
    return hkContainerTempAllocator_s_alloc;
}

struct Element {
    char bytes[0x10];
};

struct Array {
    Element* m_data;   // 00
    int m_size;              // 08
    int m_capacityAndFlags;  // 0c
};

// src: PC_PDB_2019 0x1418360f0 (hkArray<triInfo,hkContainerTempAllocator>::hkArray<triInfo,hkContainerTempAllocator>)
// An array of n elements: a buffer from the container allocator (its capacity is what the allocator gave), or empty for 0.
Array* hkArray_triInfo_hkContainerTempAllocator_ctor(Array* array, int n)
{
    array->m_data = 0;
    array->m_size = 0;
    array->m_capacityAndFlags = 0x80000000;
    int size = n;
    Element* data = 0;
    if (n) {
        int numBytes = n * (int)sizeof(Element);
        data = (Element*)getAllocator().bufAlloc(numBytes);
        n = numBytes / (int)sizeof(Element);
    }
    array->m_size = size;
    array->m_data = data;
    array->m_capacityAndFlags = n ? n : 0x80000000;
    return array;
}
}   // namespace ns_hkArray_triInfo_hkContainerTempAllocator_ctor

// @f4 0x141836230
namespace ns_hkArray_hk1AxisSweep_AabbInt_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141836230)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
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
}   // namespace ns_hkArray_hk1AxisSweep_AabbInt_hkContainerHeapAllocator_dtor

// @f4 0x141836290
namespace ns_hkArray_hkGeometryUtils_Node_Edge_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x141836290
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

struct Inner24
{
	char m_pad[24];
};

class ArrInner
{
public:
	Inner24* m_data;
	int m_size;
	int m_capacityAndFlags;

	~ArrInner() throw()
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(Inner24));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

class ArrInt
{
public:
	int* m_data;
	int m_size;
	int m_capacityAndFlags;

	~ArrInt() throw()
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(int));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

struct Elem
{
	char m_pad0[8];
	ArrInner m_inner;
	ArrInt m_ints;
	char m_pad1[0x10];
};


template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x141836290
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArray<Elem, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_hkGeometryUtils_Node_Edge_hkContainerHeapAllocator_dtor

// @f4 0x141836390
namespace ns_hkArray_hkGeometryUtils_Node_hkContainerTempAllocator_dtor {
// hkArray<hkGeometryUtils::Node, hkContainerTempAllocator>::~hkArray
// src: PDB 1.10.155


namespace hkGeometryUtils
{
    struct Node
    {
        float m_position[4];
        uint32_t m_flags;
        uint32_t m_index;

        ~Node();
    };
}

class hkTempAllocator
{
public:
    virtual ~hkTempAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkTempAllocator hkContainerTempAllocator_s_alloc;

class hkArray
{
public:
    hkGeometryUtils::Node* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArray_hkGeometryUtils_Node_hkContainerTempAllocator_dtor(hkArray* array)
{
    hkGeometryUtils::Node* data = array->m_data;

    for (int i = array->m_size - 1; i >= 0; --i)
    {
        data[i].~Node();
    }

    array->m_size = 0;

    if (array->m_capacityAndFlags >= 0)
    {
        hkTempAllocator& allocator = hkContainerTempAllocator_s_alloc;
        allocator.bufFree(array->m_data, (array->m_capacityAndFlags & 0x3fffffff) * (int)sizeof(hkGeometryUtils::Node));
    }

    array->m_data = 0;
    array->m_capacityAndFlags = (int)0x80000000;
}
}   // namespace ns_hkArray_hkGeometryUtils_Node_hkContainerTempAllocator_dtor

// @f4 0x141836410
namespace ns_hkArray_hkGeometryUtils_Node_Triangle_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141836410)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[3];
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
}   // namespace ns_hkArray_hkGeometryUtils_Node_Triangle_hkContainerHeapAllocator_dtor

// @f4 0x141836470
namespace ns_hkArray_weldVerticesVirtualNs_VertexRef_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141836470)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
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
}   // namespace ns_hkArray_weldVerticesVirtualNs_VertexRef_hkContainerHeapAllocator_dtor

// @f4 0x1418364d0
namespace ns_hkArray_triInfo_hkContainerTempAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1418364d0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_triInfo_hkContainerTempAllocator_dtor

// @f4 0x141836590
namespace ns_hkGeometryUtils_Node_Edge_dtor {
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

namespace hkGeometryUtils
{

namespace Node
{

struct Triangle
{
    uint8_t data[24];
};

struct Edge
{
    unsigned int m_endpointIndex;
    uint8_t pad04[4];
    hkArray<Triangle> m_triangles;
    hkArray<unsigned int> m_triangleIndices;
    int m_numIncoming;
    int m_numOutgoing;
    bool m_nonManifold;
    bool m_inconsistentWinding;
    bool m_processed;

    ~Edge();
};

// src: PC_PDB_2019 0x141836590
Edge::~Edge()
{
    m_triangleIndices.clearAndDeallocate();
    m_triangles.clearAndDeallocate();
}

}

}
}   // namespace ns_hkGeometryUtils_Node_Edge_dtor

// @f4 0x141836620
namespace ns_hkGeometryUtils_Node_dtor {
// src: PC_PDB_2019 0x141836620
//
// Destroys a geometry node: every edge's two arrays are released in reverse
// element order through the global heap allocator, then the edge block itself.

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int);
    virtual void blockFree(void*,int);
    virtual void* bufAlloc(int&);
    virtual void bufFree(void*,int);
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };

template <class T>
class hkArray {
public:
    T* m_data;              // +0x00
    int m_size;             // +0x08
    int m_capacityAndFlags; // +0x0C

    void clearAndDeallocate(hkMemoryAllocator& allocator) {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
            allocator.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * (int)sizeof(T));
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

namespace hkGeometryUtils {
    struct EdgeRef {
        unsigned __int64 m_value0;   // +0x00
        unsigned __int64 m_value1;   // +0x08
        unsigned __int64 m_value2;   // +0x10
    };

    struct Edge {
        unsigned __int64 m_unknown00;        // +0x00  not touched by the destructor
        hkArray<EdgeRef> m_references;       // +0x08  destroyed second
        hkArray<unsigned int> m_indices;     // +0x18  destroyed first
        unsigned __int64 m_unknown28;        // +0x28  not touched by the destructor
        unsigned __int64 m_unknown30;        // +0x30  not touched by the destructor

        void clear() {
            m_indices.clearAndDeallocate(hkContainerHeapAllocator::get());
            m_references.clearAndDeallocate(hkContainerHeapAllocator::get());
        }
    };

    struct Node {
        unsigned int m_vertexIndex;   // +0x00
        unsigned int m_pad04;         // +0x04
        hkArray<Edge> m_edges;        // +0x08

        ~Node();
    };
}

hkGeometryUtils::Node::~Node()
{
    Edge* edges = m_edges.m_data;
    for (int i = m_edges.m_size - 1; i >= 0; --i)
        edges[i].clear();
    m_edges.clearAndDeallocate(hkContainerHeapAllocator::get());
}
}   // namespace ns_hkGeometryUtils_Node_dtor

// @f4 0x141836730
namespace ns_hkGeometryUtils_Node_Edge_operator_delete {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkGeometryUtils_Node_Edge_operator_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x38));
  }
  return;
}
}   // namespace ns_hkGeometryUtils_Node_Edge_operator_delete

// @f4 0x141836770
namespace ns_hkGeometryUtils_Node_operator_delete {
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

void hkGeometryUtils_Node_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkGeometryUtils_Node_operator_delete

// @f4 0x141836940
namespace ns_hkArray_operator_assign_hkGeometryUtils {
class hkMemoryAllocator;

struct hkResult
{
    hkResult() {}

    int m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

// hkContainerHeapAllocator::s_alloc
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

namespace hkGeometryUtils
{
struct Node
{
    struct Triangle
    {
        int m_indices[3];
        int m_edgeIds[3];
    };
};
}

template <typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff
    };

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            const int cap2 = 2 * capacity;
            const int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    hkArray& operator=(const hkArray& a);
};

namespace hkArrayUtilHelpers
{
template <typename T>
inline void copy(T* dst, const T* src, int n)
{
    for (int i = 0; i < n; ++i)
    {
        dst[i] = src[i];
    }
}

template <typename T>
inline void constructWithArray(T* t, int n, const T* tcopy)
{
    for (int i = 0; i < n; ++i)
    {
        new (t + i) T(tcopy[i]);
    }
}
}

typedef hkArray<hkGeometryUtils::Node::Triangle, hkContainerHeapAllocator> TriangleArray;

// src: PC_PDB_2019 0x141836940
template <>
TriangleArray& TriangleArray::operator=(const TriangleArray& a)
{
    const int newSize = a.getSize();
    const int copiedSize = (newSize > m_size) ? m_size : newSize;

    _reserve(hkContainerHeapAllocator::get(), newSize);

    hkArrayUtilHelpers::copy(m_data, a.m_data, copiedSize);
    hkArrayUtilHelpers::constructWithArray(m_data + copiedSize, newSize - copiedSize, a.m_data + copiedSize);

    m_size = newSize;
    return *this;
}
}   // namespace ns_hkArray_operator_assign_hkGeometryUtils

// @f4 0x141836b40
namespace ns_hkGeometryUtils_Node_Edge_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkGeometryUtils_Node_Edge_dtor(void* self);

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
    hkGeometryUtils_Node_Edge_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x38);
    }
    return self;
}
}   // namespace ns_hkGeometryUtils_Node_Edge_scalar_deleting_dtor

// @f4 0x141836b90
namespace ns_hkGeometryUtils_Node_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkGeometryUtils_Node_dtor(void* self);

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
    hkGeometryUtils_Node_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace ns_hkGeometryUtils_Node_scalar_deleting_dtor

// @f4 0x141836be0
namespace ns_hkArrayBase_hk1AxisSweep_AabbInt_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141836be0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint64_t f[4];
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_hk1AxisSweep_AabbInt_clearAndDeallocate

// @f4 0x141836d40
namespace ns_hkArrayBase_hkGeometryUtils_Node_clearAndDeallocate {
// src: PC_PDB_2019 0x141836d40
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkSignal
{
public:
	void destroy();
};

namespace hkGeometryUtils
{
	class Node
	{
	public:
		~Node();

		char m_pad[24];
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

// src: PC_PDB_2019 0x141836d40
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

template class hkArrayBase<hkGeometryUtils::Node>;
}   // namespace ns_hkArrayBase_hkGeometryUtils_Node_clearAndDeallocate

// @f4 0x141836dd0
namespace ns_hkArrayBase_hkGeometryUtils_Node_Triangle_clearAndDeallocate {
// src: PC_PDB_2019 0x141836dd0

struct hkMemoryAllocator {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target(hkArrayBase* self, hkMemoryAllocator* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 24u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace ns_hkArrayBase_hkGeometryUtils_Node_Triangle_clearAndDeallocate

// @f4 0x141836e20
namespace ns_hkArrayBase_weldVerticesVirtualNs_VertexRef_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141836e20)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint64_t f[4];
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_weldVerticesVirtualNs_VertexRef_clearAndDeallocate

// @f4 0x141836e80
namespace ns_hkArrayBase_triInfo_clearAndDeallocate {
// src: PC_PDB_2019 0x141836e80

// One triangle of a Havok geometry: three vertex indices and a flag word.
struct triInfo
{
    int m_vertexIndex[3];
    int m_flags;
};

class hkMemoryAllocator
{
public:
    virtual void vtable00() = 0;
    virtual void vtable08() = 0;
    virtual void vtable10() = 0;
    virtual void vtable18() = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template <typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    void _clearAndDeallocate(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    m_size = 0;

    if (m_capacityAndFlags >= 0)
    {
        alloc.blockFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
    }

    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template class hkArrayBase<triInfo>;
}   // namespace ns_hkArrayBase_triInfo_clearAndDeallocate

// @f4 0x141836ee0
namespace ns_hkArrayBase_hkGeometryUtils_Node_Edge_pushBack {
struct ItemArray_141837cd0;

struct Item
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

struct ItemArray_141836ee0
{
    Item* data;
    int32_t size;
    uint32_t capacityBits;
};
void hkArrayUtil_reserveMore(void*,ItemArray_141837cd0*,int);
void hkGeometryUtils_Node_Edge_ctor(void*,void*);

void hkArrayBase_hkGeometryUtils_Node_Edge_pushBack(ItemArray_141836ee0* array, void* owner, const Item* source)
{
    uint32_t capacity = array->capacityBits & 0x3fffffff;
    if (array->size == (int32_t)capacity)
        hkArrayUtil_reserveMore(owner, (ItemArray_141837cd0*)array, 0x38);

    Item* slot = array->data + array->size;
    if (slot != 0)
        hkGeometryUtils_Node_Edge_ctor((void*)slot, (void*)source);

    array->size++;
}
}   // namespace ns_hkArrayBase_hkGeometryUtils_Node_Edge_pushBack

// @f4 0x141836f40
namespace ns_hkArrayBase_hkGeometryUtils_Node_pushBack {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

void* hkArrayUtil_reserveMore(void*, Object*, int);
void* hkGeometryUtils_Node_ctor(void*, void*);

void hkArrayBase_hkGeometryUtils_Node_pushBack(Object* apArg1, void* apArg2, void* apArg3)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(apArg2, apArg1, 0x18);
    }
    if (((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 24) != 0)
    {
        hkGeometryUtils_Node_ctor((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 24, apArg3);
    }
    ++apArg1->m8;
}
}   // namespace ns_hkArrayBase_hkGeometryUtils_Node_pushBack

// @f4 0x141836fa0
namespace ns_hkArrayBase_hkGeometryUtils_Node_Triangle_pushBack {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
    int m14; // +0x14
};

struct Object3
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
    int m14; // +0x14
};

void hkArrayUtil_reserveMore(void*, Object*, int);

void hkArrayBase_hkGeometryUtils_Node_Triangle_pushBack(Object* apArg1, void* apArg2, Object2* apArg3)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(apArg2, apArg1, 0x18);
    }
    if (((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 24) != 0)
    {
        Object3* sub = (Object3*)((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 24);
        sub->m0 = apArg3->m0;
        sub->m4 = apArg3->m4;
        sub->m8 = apArg3->m8;
        sub->mc = apArg3->mc;
        sub->m10 = apArg3->m10;
        sub->m14 = apArg3->m14;
    }
    ++apArg1->m8;
}
}   // namespace ns_hkArrayBase_hkGeometryUtils_Node_Triangle_pushBack
