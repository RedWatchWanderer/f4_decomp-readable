// Functions of Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpCompressedMeshShape in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <emmintrin.h>
#include <xmmintrin.h>
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include "havok_base.h"
#include "hkcdRay.h"
#include <new>
#include <atomic>
#include "shared/HashSlot.h"
#include "shared/SlotPair.h"
#include "shared/hknpCompressedMeshShapeTreeDataRunData.h"
#include "hknpCollisionTypes.h"
#include "shared/hknpBodyIdDiscriminant.h"
#include "shared/hknpCollisionQueryContext.h"
#include "shared/hknpShapeKeyPath.h"
#include "shared/hknpQueryFilterData.h"
#include "shared/hknpSparseCompactMap.h"
#include "shared/hkBitFieldStorage.h"
#include "shared/hkBitFieldBase.h"
#include "hkAabb16.h"
#include "types/hknpShapeKeyMask.h"
#include "types/hkRefCountedProperties.h"
#include "types/hknpCollisionQueryType.h"

// @f4 0x1415df270  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.inl:916
namespace ns_hkcdSimdTree_clear {
struct hkcdSimdTree : public hkBaseObject
{
    struct Node
    {
        void clear()
        {
            m_lx = hkVector4f::getConstant<HK_QUADREAL_MAX>();
            m_ly = hkVector4f::getConstant<HK_QUADREAL_MAX>();
            m_lz = hkVector4f::getConstant<HK_QUADREAL_MAX>();
            m_hx = hkVector4f::getConstant<HK_QUADREAL_MINUS_MAX>();
            m_hy = hkVector4f::getConstant<HK_QUADREAL_MINUS_MAX>();
            m_hz = hkVector4f::getConstant<HK_QUADREAL_MINUS_MAX>();
            m_data[0] = m_data[1] = m_data[2] = m_data[3] = 0;
        }

        hkVector4f m_lx;
        hkVector4f m_hx;
        hkVector4f m_ly;
        hkVector4f m_hy;
        hkVector4f m_lz;
        hkVector4f m_hz;
        hkUint32 m_data[4];
    };

    void clear();

    hkArray<Node, hkContainerHeapAllocator> m_nodes;
};

// src: PC_PDB_2019 0x1415df270
void hkcdSimdTree::clear()
{
    m_nodes.setSize(2);
    m_nodes[0].clear();
    m_nodes[1].clear();
}
}   // namespace ns_hkcdSimdTree_clear

// @f4 0x1415df370  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_short_hkContainerTempAllocator_clearAndDeallocate {

class hkContainerTempAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void bufFree(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;
extern hkContainerTempAllocator hkContainerTempAllocator_s_alloc;


template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x1415df370
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerTempAllocator& alloc = hkContainerTempAllocator_s_alloc;
		alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x1415df370
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerTempAllocator& alloc = hkContainerTempAllocator_s_alloc;
		alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArray<short, hkContainerTempAllocator>::clearAndDeallocate();
}   // namespace ns_hkArray_short_hkContainerTempAllocator_clearAndDeallocate

// @f4 0x1415df3d0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_DynamicTree {
class Object;

// The heap every array's block comes from: an object with a virtual free entry.
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern Object hkContainerHeapAllocator_s_alloc;

// An array of pointers: its block, the number in use, and the capacity with its flag bits.
struct hkArray {
    void** m_data;
    uint32_t m_size;
    int32_t m_capacityAndFlags;
};

// Empties the array, frees its block when the array owns it, and marks it as owning nothing.
void hkArray_clearAndDeallocate_hkcdStaticMeshTree(hkArray* array)
{
    int32_t capacityAndFlags = array->m_capacityAndFlags;
    array->m_size = 0;
    if (capacityAndFlags >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(capacityAndFlags & 0x3fffffff) * sizeof(void*);
        hkMemoryAllocator* allocator = reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc);
        allocator->bufFree(array->m_data, bytes);
    }
    array->m_data = 0;
    array->m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_clearAndDeallocate_DynamicTree

// @f4 0x1415df430  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hknpCompressedMeshShapeInternals {
// src: PC_PDB_2019 0x140060630 (twin 0x1415df430)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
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
}   // namespace ns_hkArray_clearAndDeallocate_hknpCompressedMeshShapeInternals

// @f4 0x1415df490  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hknpCompressedMeshShapeTree {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1415df490)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[12];
};


template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hknpCompressedMeshShapeTree

// @f4 0x1415df4f0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hknpCompressedMeshShape {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1415df4f0)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f[3];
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
}   // namespace ns_hkArray_clearAndDeallocate_hknpCompressedMeshShape

// @f4 0x1415df550  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_Codec3Axis4 {
// src: PC_PDB_2019 0x140060630 (twin 0x1415df550)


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
}   // namespace ns_hkArray_clearAndDeallocate_Codec3Axis4

// @f4 0x1415df5b0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_Codec3Axis5 {
// addr: 0x1415d7160
// src: reasoned name; array clear-and-deallocate, element size 5

class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkArray_hkcdStaticTree_Codec3Axis5 {
    void* m_data;
    uint32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_clearAndDeallocate_hkcdStaticTree(hkArray_hkcdStaticTree_Codec3Axis5* buffer)
{
    int32_t count = buffer->m_capacityAndFlags;
    buffer->m_size = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 5;
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(buffer->m_data, bytes);
    }
    buffer->m_data = 0;
    buffer->m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_clearAndDeallocate_Codec3Axis5

// @f4 0x1415df610  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_HalfEdge {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1415df610)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f[3];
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
}   // namespace ns_hkArray_clearAndDeallocate_HalfEdge

// @f4 0x1415df670  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_InternalEdgeSortingStruct {
// src: PC_PDB_2019 0x140060630 (twin 0x1415df670)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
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
}   // namespace ns_hkArray_clearAndDeallocate_InternalEdgeSortingStruct

// @f4 0x1415df6d0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_Links {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get(const void*) {
        return hkContainerHeapAllocator_s_alloc;
    }
};

struct hkcdStaticMeshTreeBase {
    struct Links {
        uint8_t pad[0x0C];
    };
};

template <typename T>
class hkArrayBase {
public:
    enum {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    void _clearAndDeallocate(hkMemoryAllocator& alloc) {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
            int cap = m_capacityAndFlags & CAPACITY_MASK;
            alloc.bufFree(m_data, cap * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    void clearAndDeallocate();
};

// src: PC_PDB_2019 0x1415df6d0
template <typename T, typename Allocator>
void hkArray<T, Allocator>::clearAndDeallocate() {
    this->_clearAndDeallocate(Allocator::get(this));
}

template void hkArray<hkcdStaticMeshTreeBase::Links, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace ns_hkArray_clearAndDeallocate_Links

// @f4 0x1415df730  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkcdSimdTree_Node_hkContainerHeapAllocator_clearAndDeallocate {
// addr: 0x1400603a0
// src: reasoned name

class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkArray_hkcdSimdTree_Node {
    void* m_data;
    uint32_t m_size;
    int32_t m_capacityAndFlags;
};


void hkArray_hkcdSimdTree_Node_hkContainerHeapAllocator_clearAndDeallocate(hkArray_hkcdSimdTree_Node* buffer)
{
    int32_t count = buffer->m_capacityAndFlags;
    buffer->m_size = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 0x70;
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(buffer->m_data, bytes);
    }
    buffer->m_data = 0;
    buffer->m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_hkcdSimdTree_Node_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x1415df790  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_DynamicStoragePtr_NodeContext {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1415df790)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[6];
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
}   // namespace ns_hkArray_clearAndDeallocate_DynamicStoragePtr_NodeContext

// @f4 0x1415df7f0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_Primitive {
// src: PC_PDB_2019 0x140060630 (twin 0x1415df7f0)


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
}   // namespace ns_hkArray_clearAndDeallocate_Primitive

// @f4 0x1415df850  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_Quad {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1415df850)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f[3];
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
}   // namespace ns_hkArray_clearAndDeallocate_Quad

// @f4 0x1415df8b0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_RootToSectionData {
// src: PC_PDB_2019 0x1415df8b0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void bufFree(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;


struct Elem
{
	char m_pad[2096];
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

// src: PC_PDB_2019 0x1415df8b0
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArray<Elem, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_clearAndDeallocate_RootToSectionData

// @f4 0x1415df920  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkcdStaticMeshTreeBase_Section {
// src: PC_PDB_2019 0x1415df920
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void bufFree(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;


template <typename T, typename A>
class hkArrayIn
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayIn()
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
			alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

struct Inner
{
	char m_pad[4];
};

struct Elem
{
	hkArrayIn<Inner, hkContainerHeapAllocator> m_items;
	char m_pad[80];

	~Elem() {}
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

// src: PC_PDB_2019 0x1415df920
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
		alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArray<Elem, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_clearAndDeallocate_hkcdStaticMeshTreeBase_Section

// @f4 0x1415df9e0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_Connectivity {
// src: PC_PDB_2019 0x140060630 (twin 0x1415df9e0)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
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
}   // namespace ns_hkArray_clearAndDeallocate_Connectivity

// @f4 0x1415dfa40  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_DynamicStorage5 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1415dfa40)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[6];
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
}   // namespace ns_hkArray_clearAndDeallocate_DynamicStorage5

// @f4 0x1415dfaa0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_SubTree {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1415dfaa0)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[3];
};


template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_SubTree

// @f4 0x1415dfb00  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_VertexMap {
// src: PC_PDB_2019 0x140060630 (twin 0x1415dfb00)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};


template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_VertexMap

// @f4 0x1415dfb60  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hknpCompressedMeshShapeTreeDataRun_hkContainerHeapAllocator {
// src: PC_PDB_2019 0x140060630 (twin 0x1415dfb60)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f;
};


template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hknpCompressedMeshShapeTreeDataRun_hkContainerHeapAllocator

// @f4 0x1415dfbc0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hknpCompressedMeshShape_2 {
// src: PC_PDB_2019 0x1415d7ad0 (twin 0x1415dfbc0)

extern "C" void* hkContainerHeapAllocator_s_alloc;


struct InnerArr {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~InnerArr() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 12);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkArray {
    InnerArr* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray();
};

hkArray::~hkArray() {
    InnerArr* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~InnerArr();
    }
    m_size = 0;
    if ((m_capacityAndFlags & 0x80000000) == 0) {
        reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
            m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(InnerArr)));
    }
    m_data = nullptr;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_hknpCompressedMeshShape_2

// @f4 0x1415dfc80  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkPointerMap_int {
// src: PC_PDB_2019 0x1415dfc80
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void bufFree(void* p, int numBytes);
};

class hkContainerHeapAllocator : public hkMemoryAllocator
{
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;


template <typename K, typename V, typename OPS>
class hkMapBase
{
public:
	void clearAndDeallocate(hkMemoryAllocator& alloc) throw();
	~hkMapBase();

	char m_pad[16];
};

template <typename K, typename V, typename OPS>
class hkPointerMap : public hkMapBase<K, V, OPS>
{
public:
	~hkPointerMap()
	{
		this->clearAndDeallocate(hkContainerHeapAllocator_s_alloc);
	}
};

template <typename T, typename A>
class hkArrayOut
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayOut();
};

// src: PC_PDB_2019 0x1415dfc80
template <typename T, typename A>
hkArrayOut<T, A>::~hkArrayOut()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArrayOut<hkPointerMap<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> >, hkContainerHeapAllocator>::~hkArrayOut();
}   // namespace ns_hkArray_clearAndDeallocate_hkPointerMap_int

// @f4 0x1415dfd50  Havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.inl:1455
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr_collectLeaves {
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::collectLeaves: append the indices of all leaves under
// a node, found by a stackless left-to-right walk.
// Havok 2014.1 unit: /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkcdDynamicTree
{
public:
    // Private stand-in for the 64-byte pointer-indexed node: AABB, parent, two children (a leaf has no first
    // child and keeps its data in the second).
    struct NodePtr
    {
        hkAabb m_aabb;
        hkUint64 m_parent;

        hkUint64 m_children[2];
    };

    struct DynamicStoragePtr
    {
        typedef hkUint64 Index;
        typedef NodePtr Node;

        __forceinline const Node& getNode(Index i) const { return m_nodes[i]; }

        Node* m_nodes;
    };

    template <typename STORAGE>
    class Tree : public STORAGE
    {
    public:
        typedef typename STORAGE::Index Index;

        __forceinline bool isInternal(Index i) const { return (hkUint32)this->getNode(i).m_children[0] != 0; }
        __forceinline Index getChild(Index i, int c) const { return this->getNode(i).m_children[c]; }
        __forceinline Index getParent(Index i) const { return this->getNode(i).m_parent; }

        // Number of ancestors of a node.
        __forceinline int getDepth(Index i) const
        {
            int depth = 0;
            for (Index p = i; getParent(p); p = getParent(p))
            {
                ++depth;
            }
            return depth;
        }

        // Private stand-in: the next node of a left-to-right walk under root (0 when done).
        __forceinline Index nextLeftNode(Index root, Index node) const
        {
            if (!node)
            {
                return 0;
            }
            if (isInternal(node))
            {
                return getChild(node, 0);
            }
            Index prev = node;
            Index parent = this->getNode(node).m_parent;
            while (parent != root && getChild(parent, 1) == prev)
            {
                prev = parent;
                parent = this->getNode(parent).m_parent;
            }
            Index next = parent ? getChild(parent, 1) : prev;
            if (parent == root && next == prev)
            {
                return 0;
            }
            return next;
        }

        template <typename COLLECTOR>
        __forceinline void collectLeavesWithCollector(Index node, COLLECTOR& collector) const
        {
            if (node)
            {
                if (isInternal(node))
                {
                    const Index parent = node;
                    node = getChild(parent, 0);
                    while (node)
                    {
                        if (!isInternal(node))
                        {
                            collector.append(*this, node);
                        }
                        const Index next = nextLeftNode(parent, node);
                        node = next;
                    }
                }
                else
                {
                    collector.append(*this, node);
                }
            }
        }

        // Private stand-in for the leaf collector of collectLeaves: appends each leaf index.
        struct LeavesCollector
        {
            __forceinline LeavesCollector(hkArray<Index>& leaves) : m_leaves(leaves) {}
            __forceinline void append(const Tree& tree, Index leaf) { m_leaves.pushBack(leaf); }

            hkArray<Index>& m_leaves;
        };

        void collectLeaves(Index node, hkArray<Index>& indices) const;
    };
};

// src: PC_PDB_2019 0x1415dfd50
template <>
void hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::collectLeaves(Index node, hkArray<Index>& indices) const
{
    LeavesCollector collector(indices);
    collectLeavesWithCollector(node, collector);
}
}   // namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr_collectLeaves
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415dfec0  Havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.inl:1437
namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr_collectNodes {
struct CodecRawUlong {
    char pad[0x20];
    hkUint64 m_parent;
    hkUint64 m_left;
    hkUint64 m_right;
    char pad2[0x40 - 0x38];
};

struct Tree {
    CodecRawUlong* m_nodes;

    hkUint64 nextLeftNode(hkUint64 root, hkUint64 cur) const {
        if (!cur) return 0;
        if ((int)m_nodes[cur].m_left != 0) {
            return m_nodes[cur].m_left;
        }
        hkUint64 p = m_nodes[cur].m_parent;
        hkUint64 c = cur;
        while (p != root && m_nodes[p].m_right == c) {
            c = p;
            p = m_nodes[p].m_parent;
        }
        hkUint64 next = p ? m_nodes[p].m_right : c;
        if (p == root && next == c) {
            return 0;
        }
        return next;
    }

    void hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr_collectNodes(hkUint64 root, hkArray<hkUint64>& out) const;
};

void Tree::hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr_collectNodes(hkUint64 node, hkArray<hkUint64>& indices) const {
    if (!node) {
        return;
    }
    indices.pushBack(node);
    if ((int)m_nodes[node].m_left != 0) {
        hkUint64 cur = m_nodes[node].m_left;
        while (cur) {
            indices.pushBack(cur);
            cur = nextLeftNode(node, cur);
        }
    }
}
}   // namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr_collectNodes

// @f4 0x1415e0000  Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpcompressedmeshshapeinternalsqueries.inl:57
namespace ns_hknpCompressedMeshShapeInternals_KeyMask_commitChanges {


class hkcdStaticMeshTreeBase
{
public:
	bool commitFilterChanges(hkArray<unsigned int, hkContainerHeapAllocator>& arr) const;
};

struct hknpCompressedMeshShapeInternals_KeyMask
{
	char m_pad0[8];
	char* m_shape;
	char m_pad10[0x10];
};

// src: PC_PDB_2019 0x1415e0000
bool Commit(hknpCompressedMeshShapeInternals_KeyMask* pThis)
{
	hkcdStaticMeshTreeBase* pBase = (hkcdStaticMeshTreeBase*)(*(char**)(pThis->m_shape + 0x60) + 0x10);
	return pBase->commitFilterChanges(*(hkArray<unsigned int, hkContainerHeapAllocator>*)((char*)pThis + 0x10));
}
}   // namespace ns_hknpCompressedMeshShapeInternals_KeyMask_commitChanges

// @f4 0x1415e0020  Havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtreebuildtypes.inl:135
// src: PC_PDB_2019 0x1415e0020 (HalfEdge::compare)
struct LocalHalfEdge {
    int m_va;
    int m_vb;
    int m_e;
    int hkcdStaticMeshTree_HalfEdge_compare(const LocalHalfEdge& other) const;
};

int LocalHalfEdge::hkcdStaticMeshTree_HalfEdge_compare(const LocalHalfEdge& other) const
{
    if (m_va < other.m_va) return -1;
    if (m_va > other.m_va) return 1;
    if (m_vb < other.m_vb) return -1;
    return m_vb > other.m_vb ? 1 : 0;
}

// @f4 0x1415e0760  Havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.inl:286
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr_computeCost {
// src: PC_PDB_2019 0x1415e0760
// ref: Ghidra decompile of the Havok 2014 prebuilt hkcdInternal (debug), hkcdDynamicTree::Tree
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace hkcdDynamicTree
{
    typedef unsigned __int64 NodeId;

    template<class T> struct CodecRaw
    {
        hkAabb m_aabb;
        T m_parent;
        T m_children[2];

        inline unsigned int isInternal() const { return (unsigned int)m_children[0]; }
        inline T getChild(int i) const { return m_children[i]; }
    };

    struct CodecRawUlong : CodecRaw<NodeId> {};

    struct DynamicStoragePtr
    {
        hkArray<CodecRawUlong> m_nodes;
        NodeId m_firstFree;
    };

    template<class Storage> struct Tree : Storage
    {
        unsigned int m_numLeaves;
        unsigned int m_path;
        NodeId m_root;

        inline const CodecRawUlong* getNode(NodeId n) const
        {
            return m_nodes.begin() + n;
        }

        inline NodeId nextRightNode(NodeId n, NodeId stop) const
        {
            if (n)
            {
                NodeId parent = getNode(n)->m_parent;
                while (parent != stop && getNode(parent)->getChild(1) == n)
                {
                    n = parent;
                    parent = getNode(n)->m_parent;
                }
                NodeId rightNode = parent ? getNode(parent)->getChild(1) : n;
                if (parent != stop || rightNode != n)
                    return rightNode;
            }
            return 0;
        }

        inline NodeId nextLeftNode(NodeId n, NodeId stop = 0) const
        {
            if (!n)
                return 0;
            if (getNode(n)->isInternal())
                return getNode(n)->getChild(0);
            return nextRightNode(n, stop);
        }

        __forceinline int countLeaves(NodeId n) const
        {
            int count = 0;
            if (n)
            {
                const NodeId parent = n;
                if (getNode(n)->isInternal())
                {
                    for (n = getNode(n)->getChild(0); n; n = nextLeftNode(n, parent))
                        count += !getNode(n)->isInternal();
                }
                else
                    count = 1;
            }
            return count;
        }

        inline hkSimdFloat32 surfaceArea(NodeId n) const
        {
            const hkAabb& box = getNode(n)->m_aabb;
            hkVector4f l, u;
            l.setSub(box.m_max, box.m_min);
            u.setPermutation<hkVectorPermutation::YZXW>(l);
            return l.dot<3>(u);
        }

        hkSimdFloat32 computeCost() const;
    };

    // src: PC_PDB_2019 0x1415e0760 hkcdDynamicTree.inl
    template<> hkSimdFloat32 Tree<DynamicStoragePtr>::computeCost() const
    {
        hkSimdFloat32 cost;
        cost.setZero();
        hkSimdFloat32 minSA;
        minSA.setFromFloat(1.0e-7f);
        for (NodeId n = m_root; n; n = nextLeftNode(n))
        {
            const CodecRawUlong* node = getNode(n);
            if (node->isInternal())
            {
                const hkSimdFloat32 saN = surfaceArea(n);
                if (saN > minSA)
                {
                    const hkSimdFloat32 saL = surfaceArea(node->getChild(0));
                    const hkSimdFloat32 saR = surfaceArea(node->getChild(1));
                    hkSimdFloat32 cL, cR;
                    cL.setFromFloat(float(countLeaves(node->getChild(0))));
                    cR.setFromFloat(float(countLeaves(node->getChild(1))));
                    cost = cost + (saL / saN) * cL + (saR / saN) * cR;
                }
            }
        }
        return cost;
    }
}
}   // namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr_computeCost
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415e14a0  Havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.inl:1414
namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr_countLeaves {
namespace hkcdDynamicTree
{
    typedef unsigned __int64 Index;

    struct __declspec(align(16)) Node
    {
        float m_aabbMin[4];   // 0x00
        float m_aabbMax[4];   // 0x10
        Index m_parent;       // 0x20
        Index m_children[2];  // 0x28

        bool isLeaf() const { return static_cast<unsigned int>(m_children[0]) == 0; }
    };

    struct DynamicStoragePtr
    {
        Node* m_nodes;         // 0x00
        int m_nodeCount;       // 0x08
        int m_nodeCapacity;    // 0x0c
        Index m_firstFree;     // 0x10

        const Node& getNode(Index index) const { return m_nodes[index]; }
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        unsigned int m_numLeaves;  // 0x18
        unsigned int m_path;       // 0x1c
        Index m_root;              // 0x20

        int countLeaves(Index node) const;

        // Next node of a depth-first walk under root after leaving the leaf at node.
        Index nextAfterLeaf(Index node, Index root) const
        {
            Index child = node;
            Index parent = this->getNode(node).m_parent;
            while (parent != root && this->getNode(parent).m_children[1] == child)
            {
                child = parent;
                parent = this->getNode(parent).m_parent;
            }
            Index next = parent ? this->getNode(parent).m_children[1] : child;
            if (parent == root && next == child)
                return 0;
            return next;
        }
    };

    // src: PC_PDB_2019 0x1415e14a0
    template <>
    int Tree<DynamicStoragePtr>::countLeaves(Index node) const
    {
        int count = 0;
        if (node != 0)
        {
            if (!getNode(node).isLeaf())
            {
            Index current = getNode(node).m_children[0];
            while (current)
            {
                const Node& currentNode = getNode(current);
                count += currentNode.isLeaf();
                current = !currentNode.isLeaf() ? currentNode.m_children[0] : nextAfterLeaf(current, node);
            }
            }
            else
            {
                return 1;
            }
        }
        return count;
    }
}
}   // namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr_countLeaves

// @f4 0x1415e1570  Havok/common/base/container/bitfield/hkBitField.inl:541
namespace ns_hkBitFieldBase_deallocate {
struct hkBitFieldBase;
struct hkMemoryAllocator;

struct hkBitFieldBase
{
    void* m_storage_m_words_m_data; // +0x0
    int m_storage_m_words_m_size; // +0x8
    int m_storage_m_words_m_capacityAndFlags; // +0xc
    int m_storage_m_numBits; // +0x10
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void*, int);
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

void hkBitFieldBase_deallocate(hkBitFieldBase* apArg1)
{
    apArg1->m_storage_m_numBits = 0;
    int value = (&apArg1->m_storage_m_words_m_capacityAndFlags)[0];
    apArg1->m_storage_m_words_m_size = 0;
    if (value >= 0)
    {
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(apArg1->m_storage_m_words_m_data, (value & 0x3fffffff) * 4);
        apArg1->m_storage_m_words_m_data = 0;
        apArg1->m_storage_m_words_m_capacityAndFlags = 0x80000000;
        return;
    }
    apArg1->m_storage_m_words_m_data = 0;
    apArg1->m_storage_m_words_m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkBitFieldBase_deallocate

// @f4 0x1415e15e0  Havok/common/base/container/bitfield/hkBitField.h:96
namespace ns_hkBitFieldStorage_deallocate {

extern void* hkContainerHeapAllocator_s_alloc[];




template <class Storage>
class hkBitFieldStorage
{
public:
    void deallocate();

    Storage m_words;
    int m_numBits;
};

// src: PC_PDB_2019 0x1415e15e0
template <>
void hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> >::deallocate()
{
    m_numBits = 0;
    m_words.clearAndDeallocate();
}
}   // namespace ns_hkBitFieldStorage_deallocate

// @f4 0x1415e3890  Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpcompressedmeshshapeinternalsqueries.inl:778
namespace ns_hknpCompressedMeshShapeInternals_GetClosestPointsToMeshQueryScaled_distanceSquared {
namespace hkAabbUtil
{
    void calcAabb(const hkTransformf& transform, const hkAabb& aabb, hkAabb& result);
}

extern const __m128 g_vectorfConstants_18_m128_f32_0;

struct ScaledMeshTransformData
{
    hkTransformf m_transform;
    __m128 m_scale;
};

namespace hknpCompressedMeshShapeInternals
{

struct GetClosestPointsToMeshQueryBase
{
    uint8_t m_unk00[0x148];
    const ScaledMeshTransformData* m_transformData;
    uint8_t m_unk150[0x70];
};

struct GetClosestPointsToMeshQueryScaled : GetClosestPointsToMeshQueryBase
{
    hkTransformf m_targetToQuery;
    uint8_t m_unk200[0x10];

    hkSimdFloat32 distanceSquared(const hkAabb& aabbA, const hkAabb& aabbB) const;
};

// src: PC_PDB_2019 0x1415e3890
hkSimdFloat32 GetClosestPointsToMeshQueryScaled::distanceSquared(const hkAabb& aabbA, const hkAabb& aabbB) const
{
    const ScaledMeshTransformData* transformData = m_transformData;
    hkAabb scaledAabbA;
    scaledAabbA.m_max.m_quad = _mm_mul_ps(aabbA.m_max.m_quad, transformData->m_scale);
    scaledAabbA.m_min.m_quad = _mm_mul_ps(aabbA.m_min.m_quad, transformData->m_scale);

    hkAabb aabbBinA;
    hkAabbUtil::calcAabb(m_targetToQuery, aabbB, aabbBinA);

    __m128 centerB = _mm_mul_ps(_mm_add_ps(aabbBinA.m_max.m_quad, aabbBinA.m_min.m_quad), g_vectorfConstants_18_m128_f32_0);
    __m128 halfExtents = _mm_mul_ps(_mm_sub_ps(aabbBinA.m_max.m_quad, aabbBinA.m_min.m_quad), g_vectorfConstants_18_m128_f32_0);

    hkAabb aabbSum;
    aabbSum.m_min.m_quad = _mm_sub_ps(scaledAabbA.m_min.m_quad, halfExtents);
    aabbSum.m_max.m_quad = _mm_add_ps(halfExtents, scaledAabbA.m_max.m_quad);

    __m128 projection = _mm_min_ps(aabbSum.m_max.m_quad, _mm_max_ps(aabbSum.m_min.m_quad, centerB));
    __m128 diff = _mm_sub_ps(centerB, projection);
    __m128 diffSq = _mm_mul_ps(diff, diff);

    hkSimdFloat32 result;
    result.m_real = _mm_add_ps(
        _mm_add_ps(
            _mm_shuffle_ps(diffSq, diffSq, 0x55),
            _mm_shuffle_ps(diffSq, diffSq, 0x00)),
        _mm_shuffle_ps(diffSq, diffSq, 0xaa));
    return result;
}

}
}   // namespace ns_hknpCompressedMeshShapeInternals_GetClosestPointsToMeshQueryScaled_distanceSquared

// @f4 0x1415e3930  Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpcompressedmeshshapeinternalsqueries.inl:749
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpCompressedMeshShapeInternals_GetClosestPointsToMeshQueryUnscaled_distanceSquared {
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace hkAabbUtil {
    void calcAabb(const hkTransformf& BvToWorld, const hkAabb& aabb, hkAabb& aabbOut);
}

struct GetClosestPointsToMeshQueryUnscaled {
    char pad[0x1c0];
    hkTransformf m_targetToQuery;

    hkSimdFloat32 hknpCompressedMeshShapeInternals_GetClosestPointsToMeshQueryUnscaled_distanceSquared(const hkAabb& queryAabb, const hkAabb& localAabb);
};

hkSimdFloat32 GetClosestPointsToMeshQueryUnscaled::hknpCompressedMeshShapeInternals_GetClosestPointsToMeshQueryUnscaled_distanceSquared(const hkAabb& aabbA, const hkAabb& aabbB) {
    hkAabb aabbBinA;
    hkAabbUtil::calcAabb(m_targetToQuery, aabbB, aabbBinA);
    hkVector4f center;
    center.setAdd(aabbBinA.m_max, aabbBinA.m_min);
    center.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
    hkVector4f halfExtents;
    halfExtents.setSub(aabbBinA.m_max, aabbBinA.m_min);
    halfExtents.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
    hkVector4f minV, maxV;
    minV.setSub(aabbA.m_min, halfExtents);
    maxV.setAdd(aabbA.m_max, halfExtents);
    hkVector4f projection;
    projection.setMax(minV, center);
    projection.setMin(maxV, projection);
    hkVector4f diff;
    diff.setSub(center, projection);
    return diff.lengthSquared<3>();
}
}   // namespace ns_hknpCompressedMeshShapeInternals_GetClosestPointsToMeshQueryUnscaled_distanceSquared
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415e3a40  Havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtreecodec.inl:40
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hkcdStaticMeshTreeBase_VertexCODEC_unsigned_short_5_5_encode {
// src: reasoned from the zero, one, and two vectors used by the codec.
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#undef hkSse_floatTwo
#undef g_vectorfConstants

// src: PC_PDB_2019 0x1415e3a40
class hkcdStaticMeshTreeBase
{
public:
    template <typename Storage, int XBits, int YBits>
    struct VertexCODEC
    {
        static void encode(const hkAabb& aabb, const hkVector4f& vertex, Storage& output);
    };
};

// src: PC_PDB_2019 0x1415e3a40
template <>
void hkcdStaticMeshTreeBase::VertexCODEC<unsigned short, 5, 5>::encode(
    const hkAabb& aabb, const hkVector4f& vertex, unsigned short& output)
{
    hkVector4f delta;
    delta.setSub(aabb.m_max, aabb.m_min);
    delta.setMax(delta, hkVector4f::getConstant<HK_QUADREAL_0>());

    hkVector4f invDelta;
    invDelta.setReciprocal<HK_ACC_MID, HK_DIV_SET_ZERO>(delta);

    hkVector4f offset;
    offset.setSub(vertex, aabb.m_min);

    hkVector4f fractions;
    fractions.setMul(offset, invDelta);
    fractions.setClampedZeroOne(fractions);

    const unsigned short x = static_cast<unsigned short>(fractions.getComponent<0>().getReal() * 31.0f + 0.5f);
    const unsigned short y = static_cast<unsigned short>(fractions.getComponent<1>().getReal() * 31.0f + 0.5f);
    const unsigned short z = static_cast<unsigned short>(fractions.getComponent<2>().getReal() * 63.0f + 0.5f);
    output = static_cast<unsigned short>(((z << 5 | y) << 5) | x);
}
}   // namespace ns_hkcdStaticMeshTreeBase_VertexCODEC_unsigned_short_5_5_encode
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x1415e3e10  Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpcompressedmeshshapeinternalsqueries.inl:86
namespace ns_hknpCompressedMeshShapeInternals_BaseUnaryQuery_enterSubTree {
// Private layouts: the shared headers do not define these Havok types yet.
template <typename T>
struct hkcdStaticMeshArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    ~hkcdStaticMeshArray() {}
};

struct hknpCompressedMeshShapeData {
    float m_header[22];
    int m_meshTree_m_sections_m_size;
};

struct hkcdStaticMeshBitOwner {
    float m_header[24];
    hknpCompressedMeshShapeData* m_storage;
};

namespace hknpCompressedMeshShapeInternals {
struct KeyMask {
    void* m_vtable;
    hkcdStaticMeshBitOwner* m_shape;
    unsigned int* m_filter_m_data;
};
} // namespace hknpCompressedMeshShapeInternals

namespace hkcdStaticMeshTreeBase {
struct Section {
    float m_domain[12];
    float m_codecParms[6];
    uint32_t m_firstPackedVertex;
    unsigned int m_sharedVertices;
    unsigned int m_primitives;
    unsigned int m_dataRuns;
    unsigned char m_numPackedVertices;
    unsigned char m_numSharedIndices;
    unsigned short m_leafIndex;
    unsigned char m_page;
    unsigned char m_flags;
    unsigned char m_layerData;
    unsigned char m_unusedData;
    Section& operator=(const Section& rhs_) { m_firstPackedVertex = rhs_.m_firstPackedVertex; m_sharedVertices = rhs_.m_sharedVertices; m_primitives = rhs_.m_primitives; m_dataRuns = rhs_.m_dataRuns; m_numPackedVertices = rhs_.m_numPackedVertices; m_numSharedIndices = rhs_.m_numSharedIndices; m_leafIndex = rhs_.m_leafIndex; m_page = rhs_.m_page; m_flags = rhs_.m_flags; m_layerData = rhs_.m_layerData; m_unusedData = rhs_.m_unusedData; memcpy(m_domain, rhs_.m_domain, sizeof(m_domain)); memcpy(m_codecParms, rhs_.m_codecParms, sizeof(m_codecParms)); return *this; }
};
} // namespace hkcdStaticMeshTreeBase

struct hknpCompressedMeshShapeTree {
    float m_header[16];
    hkcdStaticMeshArray<hkcdStaticMeshTreeBase::Section> m_sections;
    hkcdStaticMeshArray<unsigned int> m_primitives;
    hkcdStaticMeshArray<unsigned short> m_sharedVerticesIndex;
    hkcdStaticMeshArray<unsigned int> m_packedVertices;
    hkcdStaticMeshArray<unsigned long long> m_sharedVertices;
    hkcdStaticMeshArray<unsigned int> m_primitiveDataRuns;
};

namespace hkcdStaticTree {
struct Slot {
    float m_aabb[8];
    int m_index;
    Slot& operator=(const Slot& rhs_) { m_index = rhs_.m_index; memcpy(m_aabb, rhs_.m_aabb, sizeof(m_aabb)); return *this; }
    Slot(const Slot& rhs_) { m_index = rhs_.m_index; memcpy(m_aabb, rhs_.m_aabb, sizeof(m_aabb)); }
    Slot() {}
};
} // namespace hkcdStaticTree

namespace hknpCompressedMeshShapeInternals {
struct BaseUnaryQuery {
    float m_pad0[8];
    __m128 m_decoder_m_packedParms_m_origin;
    __m128 m_decoder_m_packedParms_m_scale;
    const hknpCompressedMeshShapeTree* m_decoder_m_mesh;
    const hkcdStaticMeshTreeBase::Section* m_section;
    const unsigned int* volatile m_primitives;
    const unsigned int* m_packedVertices;
    const unsigned long long* m_decoder_m_sharedVertices;
    const unsigned short* m_decoder_m_sharedVerticesIndex;
    const unsigned int* m_decoder_m_primitiveDataRuns;
    int m_decoder_m_firstSharedIndex;
    int m_sectionIndex;
    int m_decoder_m_nodeSectionIndex;
    char m_pad1[0xc];
    int m_bitsShift;
    const KeyMask* m_mask;

    unsigned int enterSubTree(const hknpCompressedMeshShapeTree& from, const hkcdStaticMeshTreeBase::Section*& to,
                              const hkcdStaticTree::Slot& ctx);
};
} // namespace hknpCompressedMeshShapeInternals

// src: PC_PDB_2019 0x1415e3e10
uint32_t hknpCompressedMeshShapeInternals::BaseUnaryQuery::enterSubTree(
    const hknpCompressedMeshShapeTree& from, const hkcdStaticMeshTreeBase::Section*& to, const hkcdStaticTree::Slot& ctx)
{
    unsigned int ret_p2;
    if (m_mask) {
        int bit = (&ctx.m_index)[0];

        auto t1 = m_mask->m_shape->m_storage->m_meshTree_m_sections_m_size;
        long long wordBase = (t1) << 3;

        if (!((m_mask->m_filter_m_data[wordBase + (bit / 32)] >> (bit % 32)) & 1)) {
            { ret_p2 = 0; {
              return ret_p2;
            } }
        }
    }
    const hknpCompressedMeshShapeTree* tree = m_decoder_m_mesh;
    {
      int32_t index = (int32_t)(to - ((const hkcdStaticMeshTreeBase::Section*)((&tree->m_sections.m_data)[0])));
      if (index != m_sectionIndex || m_decoder_m_nodeSectionIndex != index) {
          m_section = ((const hkcdStaticMeshTreeBase::Section*)(tree->m_sections.m_data)) + index;
          m_decoder_m_nodeSectionIndex = index;
          m_sectionIndex = index;
          __declspec(align(16)) const hkcdStaticMeshTreeBase::Section* sec = m_section;
          m_packedVertices = (&tree->m_packedVertices.m_data)[0] + sec->m_firstPackedVertex;
          m_decoder_m_sharedVertices = ((&tree->m_sharedVertices.m_data)[0]) + (sec->m_page << 16);
          m_decoder_m_sharedVerticesIndex = ((tree->m_sharedVerticesIndex.m_data)) + ((&sec->m_sharedVertices)[0] >> 8);
          m_decoder_m_primitiveDataRuns = (&tree->m_primitiveDataRuns.m_data)[0] + ((&sec->m_dataRuns)[0] >> 8);
          m_decoder_m_firstSharedIndex = (&sec->m_sharedVertices)[0] & 0xff;
          m_primitives = (&tree->m_primitives.m_data)[0] + (sec->m_primitives >> 8);
          m_decoder_m_packedParms_m_origin = _mm_loadu_ps(&sec->m_codecParms[0]);
          {
            __m128 hi = _mm_movelh_ps(_mm_castpd_ps(_mm_load_sd((const double*)&sec->m_codecParms[3])),
                                      _mm_load_ss(&sec->m_codecParms[5]));
            m_decoder_m_packedParms_m_scale = hi;
          }
          _mm_store_si128((__m128i*)&m_decoder_m_packedParms_m_scale, _mm_srli_si128(_mm_slli_si128(_mm_castps_si128(m_decoder_m_packedParms_m_scale), 4), 4));
          const uint16_t* indices = m_decoder_m_sharedVerticesIndex;
          m_decoder_m_sharedVerticesIndex = indices - (unsigned char)m_section->m_sharedVertices;
      }
    }
    ret_p2 = 1;

    return ret_p2;
}
}   // namespace ns_hknpCompressedMeshShapeInternals_BaseUnaryQuery_enterSubTree

// @f4 0x1415e3f90  Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpcompressedmeshshapeinternalsqueries.inl:251
namespace ns_hknpCompressedMeshShapeInternals_RayCastQueryBase_enterSubTree {
struct hkcdRay;

// Private layouts: the shared headers do not define these Havok types yet.
template <typename T>
struct hkcdStaticMeshArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    ~hkcdStaticMeshArray() {}
};

struct hknpCompressedMeshShapeData {
    float m_header[22];
    int m_meshTree_m_sections_m_size;
};

struct hkcdStaticMeshBitOwner {
    float m_header[24];
    hknpCompressedMeshShapeData* m_storage;
};

namespace hknpCompressedMeshShapeInternals {
struct KeyMask {
    void* m_vtable;
    hkcdStaticMeshBitOwner* m_shape;
    unsigned int* m_filter_m_data;
};
} // namespace hknpCompressedMeshShapeInternals

namespace hkcdStaticMeshTreeBase {
struct Section {
    float m_domain[12];
    float m_codecParms[6];
    uint32_t m_firstPackedVertex;
    unsigned int m_sharedVertices;
    unsigned int m_primitives;
    unsigned int m_dataRuns;
    unsigned char m_numPackedVertices;
    unsigned char m_numSharedIndices;
    unsigned short m_leafIndex;
    unsigned char m_page;
    unsigned char m_flags;
    unsigned char m_layerData;
    unsigned char m_unusedData;

};
} // namespace hkcdStaticMeshTreeBase

struct hknpCompressedMeshShapeTree {
    float m_header[16];
    hkcdStaticMeshArray<hkcdStaticMeshTreeBase::Section> m_sections;
    hkcdStaticMeshArray<unsigned int> m_primitives;
    hkcdStaticMeshArray<unsigned short> m_sharedVerticesIndex;
    hkcdStaticMeshArray<unsigned int> m_packedVertices;
    hkcdStaticMeshArray<unsigned long long> m_sharedVertices;
    hkcdStaticMeshArray<unsigned int> m_primitiveDataRuns;
};

namespace hkcdStaticTree {
class DynamicStorage5;

template <class Storage>
struct Tree {
    struct Slot {
        float m_bounds[8];
        int m_index;
    };

    struct NodeContext : Slot {};
};
} // namespace hkcdStaticTree

namespace hknpCompressedMeshShapeInternals {
struct BaseUnaryQuery {
    float m_pad0[8];
    __m128 m_codecLow;
    __m128 m_codecHigh;
    const hknpCompressedMeshShapeTree* m_tree;
    const hkcdStaticMeshTreeBase::Section* m_section;
    const unsigned int* volatile m_primitives;
    const unsigned int* m_packedVertices;
    const unsigned long long* m_dataRunBase;
    const unsigned short* m_sharedIndices;
    const unsigned int* m_dataRuns;
    int m_numShared;
    int m_sectionIndex;
    int m_lastIndex;
    char m_pad1[0xc];
    int m_bitsShift;
    const KeyMask* m_mask;
};

struct RayCastQueryBase : BaseUnaryQuery {
    unsigned int enterSubTree(const hknpCompressedMeshShapeTree& from, const hkcdStaticMeshTreeBase::Section*& to,
                              const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& ctx, hkcdRay& ray);
};
} // namespace hknpCompressedMeshShapeInternals

// src: PC_PDB_2019 0x1415e3f90
uint32_t hknpCompressedMeshShapeInternals::RayCastQueryBase::enterSubTree(
    const hknpCompressedMeshShapeTree& from, const hkcdStaticMeshTreeBase::Section*& to, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& ctx, hkcdRay& ray)
{
    if (m_mask) {
        int bit = ctx.m_index;

        const long long wordBase = m_mask->m_shape->m_storage->m_meshTree_m_sections_m_size << 3;

        if (!((m_mask->m_filter_m_data[wordBase + bit / 32] >> (bit % 32)) & 1))
            return 0;
    }
    const hknpCompressedMeshShapeTree* tree = m_tree;
    const int32_t index = static_cast<int32_t>(to - tree->m_sections.m_data);
    if (index != m_sectionIndex || m_lastIndex != index) {
        m_section = tree->m_sections.m_data + index;
        m_lastIndex = index;
        m_sectionIndex = index;
        const hkcdStaticMeshTreeBase::Section* sec = m_section;
        m_packedVertices = tree->m_packedVertices.m_data + sec->m_firstPackedVertex;
        m_dataRunBase = tree->m_sharedVertices.m_data + (sec->m_page << 16);
        m_sharedIndices = tree->m_sharedVerticesIndex.m_data + (sec->m_sharedVertices >> 8);
        m_dataRuns = tree->m_primitiveDataRuns.m_data + (sec->m_dataRuns >> 8);
        m_numShared = sec->m_sharedVertices & 0xff;
        m_primitives = tree->m_primitives.m_data + (sec->m_primitives >> 8);
        m_codecLow = _mm_loadu_ps(&sec->m_codecParms[0]);
        {
          __m128 hi = _mm_movelh_ps(_mm_castpd_ps(_mm_load_sd((const double*)&sec->m_codecParms[3])),
                                    _mm_load_ss(&sec->m_codecParms[5]));
          m_codecHigh = hi;
        }
        _mm_store_si128((__m128i*)&m_codecHigh, _mm_srli_si128(_mm_slli_si128(_mm_castps_si128(m_codecHigh), 4), 4));
        const uint16_t* indices = m_sharedIndices;
        m_sharedIndices = indices - (unsigned char)m_section->m_sharedVertices;
    }
    return 1;
}
}   // namespace ns_hknpCompressedMeshShapeInternals_RayCastQueryBase_enterSubTree

// @f4 0x1415e4110  Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpcompressedmeshshapeinternalsqueries.inl:535
namespace ns_hknpCompressedMeshShapeInternals_ShapeCastQueryBase_enterSubTree {
// Private layouts: the shared headers do not define these Havok types yet.
template <typename T>
struct hkcdStaticMeshArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    ~hkcdStaticMeshArray() {}
};

struct hknpCompressedMeshShapeData {
    float m_header[22];
    int m_meshTree_m_sections_m_size;
};

struct hkcdStaticMeshBitOwner {
    float m_header[24];
    hknpCompressedMeshShapeData* m_storage;
};

namespace hknpCompressedMeshShapeInternals {
struct KeyMask {
    void* m_vtable;
    hkcdStaticMeshBitOwner* m_shape;
    unsigned int* m_filter_m_data;
};
} // namespace hknpCompressedMeshShapeInternals

namespace hkcdStaticMeshTreeBase {
struct Section {
    float m_domain[12];
    float m_codecParms[6];
    uint32_t m_firstPackedVertex;
    unsigned int m_sharedVertices;
    unsigned int m_primitives;
    unsigned int m_dataRuns;
    unsigned char m_numPackedVertices;
    unsigned char m_numSharedIndices;
    unsigned short m_leafIndex;
    unsigned char m_page;
    unsigned char m_flags;
    unsigned char m_layerData;
    unsigned char m_unusedData;

};
} // namespace hkcdStaticMeshTreeBase

struct hknpCompressedMeshShapeTree {
    float m_header[16];
    hkcdStaticMeshArray<hkcdStaticMeshTreeBase::Section> m_sections;
    hkcdStaticMeshArray<unsigned int> m_primitives;
    hkcdStaticMeshArray<unsigned short> m_sharedVerticesIndex;
    hkcdStaticMeshArray<unsigned int> m_packedVertices;
    hkcdStaticMeshArray<unsigned long long> m_sharedVertices;
    hkcdStaticMeshArray<unsigned int> m_primitiveDataRuns;
};

namespace hkcdStaticTree {
class DynamicStorage5;

template <class Storage>
struct Tree {
    struct Slot {
        float m_bounds[8];
        int m_index;
    };

    struct NodeContext : Slot {};
};
} // namespace hkcdStaticTree

namespace hknpCompressedMeshShapeInternals {
struct BaseUnaryQuery {
    float m_pad0[8];
    __m128 m_codecLow;
    __m128 m_codecHigh;
    const hknpCompressedMeshShapeTree* m_tree;
    const hkcdStaticMeshTreeBase::Section* m_section;
    const unsigned int* volatile m_primitives;
    const unsigned int* m_packedVertices;
    const unsigned long long* m_dataRunBase;
    const unsigned short* m_sharedIndices;
    const unsigned int* m_dataRuns;
    int m_numShared;
    int m_sectionIndex;
    int m_lastIndex;
    char m_pad1[0xc];
    int m_bitsShift;
    const KeyMask* m_mask;
};

struct ShapeCastQueryBase : BaseUnaryQuery {
    unsigned int enterSubTree(const hknpCompressedMeshShapeTree& from, const hkcdStaticMeshTreeBase::Section*& to,
                              const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& ctx);
};
} // namespace hknpCompressedMeshShapeInternals

// src: PC_PDB_2019 0x1415e4110
uint32_t hknpCompressedMeshShapeInternals::ShapeCastQueryBase::enterSubTree(
    const hknpCompressedMeshShapeTree& from, const hkcdStaticMeshTreeBase::Section*& to, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& ctx)
{
    if (m_mask) {
        int bit = ctx.m_index;

        const long long wordBase = m_mask->m_shape->m_storage->m_meshTree_m_sections_m_size << 3;

        if (!((m_mask->m_filter_m_data[wordBase + bit / 32] >> (bit % 32)) & 1))
            return 0;
    }
    const hknpCompressedMeshShapeTree* tree = m_tree;
    const int32_t index = static_cast<int32_t>(to - tree->m_sections.m_data);
    if (index != m_sectionIndex || m_lastIndex != index) {
        m_section = tree->m_sections.m_data + index;
        m_lastIndex = index;
        m_sectionIndex = index;
        const hkcdStaticMeshTreeBase::Section* sec = m_section;
        m_packedVertices = tree->m_packedVertices.m_data + sec->m_firstPackedVertex;
        m_dataRunBase = tree->m_sharedVertices.m_data + (sec->m_page << 16);
        m_sharedIndices = tree->m_sharedVerticesIndex.m_data + (sec->m_sharedVertices >> 8);
        m_dataRuns = tree->m_primitiveDataRuns.m_data + (sec->m_dataRuns >> 8);
        m_numShared = sec->m_sharedVertices & 0xff;
        m_primitives = tree->m_primitives.m_data + (sec->m_primitives >> 8);
        m_codecLow = _mm_loadu_ps(&sec->m_codecParms[0]);
        {
          __m128 hi = _mm_movelh_ps(_mm_castpd_ps(_mm_load_sd((const double*)&sec->m_codecParms[3])),
                                    _mm_load_ss(&sec->m_codecParms[5]));
          m_codecHigh = hi;
        }
        _mm_store_si128((__m128i*)&m_codecHigh, _mm_srli_si128(_mm_slli_si128(_mm_castps_si128(m_codecHigh), 4), 4));
        const uint16_t* indices = m_sharedIndices;
        m_sharedIndices = indices - (unsigned char)m_section->m_sharedVertices;
    }
    return 1;
}
}   // namespace ns_hknpCompressedMeshShapeInternals_ShapeCastQueryBase_enterSubTree

// @f4 0x1415e46d0  Havok/common/base/container/array/hkarray.h:352
namespace ns_hkArray_unsigned_char_hkContainerHeapAllocator_expandBy {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <class T>
    void _bufFree(T* p, int numElements) { bufFree(p, numElements * int(sizeof(T))); }

    // Allocates room for at least numInOut elements and returns how many fit.
    template <class T>
    T* _bufAlloc(int& numInOut)
    {
        int numBytes = numInOut * int(sizeof(T));
        T* p = bufAlloc(numBytes);
        numInOut = numBytes / int(sizeof(T));
        return p;
    }
};

namespace hkTrait
{
template <bool B>
struct TraitBool
{
    enum
    {
        result = B
    };
};
}


struct hkArrayUtil
{
    // Destroys n elements, last first.
    template <class T>
    static __forceinline void destruct(T* ptr, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
            ptr[i].~T();
    }

    // Copy-constructs n plain-data elements from one value.
    template <class T>
    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }

    // Copies n plain-data elements.
    template <class T>
    static __forceinline void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }

    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill);

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<true>);

public:

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template <class T>
__forceinline void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(T)));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template <class T>
__forceinline void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n, const T& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, int(sizeof(T)));
    }
    hkArrayUtil::destruct<T>(m_data + n, m_size - n);
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, n - m_size, fill);
    m_size = n;
}

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& t);
    void clearAndDeallocate();
    T* expandBy(int n);
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::pushBack(const T& t)
{
    this->_pushBack(Allocator::get(), t);
}

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    this->_clearAndDeallocate(Allocator::get());
}

template <class T, class Allocator>
__forceinline T* hkArray<T, Allocator>::expandBy(int n)
{
    const int oldSize = this->m_size;
    const int newSize = oldSize + n;
    const int cap = this->getCapacity();
    if (cap < newSize)
    {
        int cap2 = 2 * cap;
        hkArrayUtil::_reserve(Allocator::get(), this, (newSize < cap2) ? cap2 : newSize, int(sizeof(T)));
    }
    this->m_size += n;
    return this->m_data + oldSize;
}

// src: PC_PDB_2019 0x1415e46d0
template <>
unsigned char* hkArray<unsigned char, hkContainerHeapAllocator>::expandBy(int n)
{
    const int oldSize = this->m_size;
    const int newSize = oldSize + n;
    const int cap = this->getCapacity();
    if (cap < newSize)
    {
        int cap2 = 2 * cap;
        hkArrayUtil::_reserve(hkContainerHeapAllocator::get(), this, (newSize < cap2) ? cap2 : newSize, int(sizeof(unsigned char)));
    }
    this->m_size += n;
    return this->m_data + oldSize;
}
}   // namespace ns_hkArray_unsigned_char_hkContainerHeapAllocator_expandBy

// @f4 0x1415e4740  Havok/common/base/container/array/hkarray.h:352
namespace ns_hkArray_unsigned_int_hkContainerHeapAllocator_expandBy {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
};

// The heap allocator behind hkContainerHeapAllocator (unnamed in the symbol map).
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};



struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    hkResult _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n) {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            return hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
        return HK_SUCCESS;
    }

    T* _expandBy(hkMemoryAllocator& alloc, int n)
    {
        int oldsize = m_size;
        _reserve(alloc, oldsize + n);
        m_size += n;
        return m_data + oldsize;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    T* expandBy(int n) { return this->_expandBy(Allocator::get(), n); }
};

// src: PC_PDB_2019 0x1415e4740
template unsigned int* hkArray<unsigned int, hkContainerHeapAllocator>::expandBy(int);
}   // namespace ns_hkArray_unsigned_int_hkContainerHeapAllocator_expandBy

// @f4 0x1415e47b0  Havok/common/base/container/array/hkarray.h:352
namespace ns_hkArray_unsigned_int64_hkContainerHeapAllocator_expandBy {
// src: placeholder name hkArray_unsigned_int64_hkContainerHeapAllocator_expandBy (the real member is an hkArray method; shape and callee from local disassembly)
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct hkArrayUtil { static hkResult _reserve(hkMemoryAllocator &allocator, void *array, int numElem, int sizeElem); };
struct hkArray_unsigned___int64 {
    unsigned long long *m_data; int m_size; int m_capacityAndFlags;
    unsigned long long *hkArray_unsigned_int64_hkContainerHeapAllocator_expandBy(int n);
};
unsigned long long *hkArray_unsigned___int64::hkArray_unsigned_int64_hkContainerHeapAllocator_expandBy(int n)
{
    int oldSize = m_size;
    int newSize = oldSize + n;
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int want = cap * 2;
        hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, newSize < want ? want : newSize, 8);
    }
    unsigned long long *p = m_data + oldSize;
    m_size += n;
    return p;
}
}   // namespace ns_hkArray_unsigned_int64_hkContainerHeapAllocator_expandBy

// @f4 0x1415e4820  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_unsigned_int_hkContainerHeapAllocator_expandOne {
struct hkArray_unsigned_int
{
    int32_t* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lockBase, hkArray_unsigned_int* array, uint32_t allocatorTag);

int32_t* hkArray_unsigned_int_hkContainerHeapAllocator_expandOne(hkArray_unsigned_int* array)
{
    if (array->m_size == (int32_t)(array->m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 4);

    int64_t index = (int64_t)(int32_t)array->m_size;
    int32_t* slot = array->m_data + index;
    array->m_size = (int32_t)array->m_size + 1;
    return slot;
}
}   // namespace ns_hkArray_unsigned_int_hkContainerHeapAllocator_expandOne

// @f4 0x1415e4870  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_expandOne_Section {
struct Entry
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
};

struct hkArray
{
    Entry* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

extern uint8_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lock, void* owner, int size);

Entry* hkArray_expandOne_Section(hkArray* array)
{
    if (array->m_size == (int32_t)(array->m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 0x60);

    return array->m_data + array->m_size++;
}
}   // namespace ns_hkArray_expandOne_Section

// @f4 0x1415e48c0  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_expandOne_hknpCompressedMeshShapeTree {
namespace hkcdTreeQueriesStacks
{
    struct Dynamic;
}

template <class Stack, int Capacity, int Flags>
class hkcdTreeQueries
{
public:
    template <class FirstTree, class SecondTree>
    struct SlotPair;
};
struct hknpCompressedMeshShapeTree;

class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;


class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};


template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    Element& expandOne();
};

// src: PC_PDB_2019 0x1415e48c0
template <>
hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::SlotPair<hknpCompressedMeshShapeTree, hknpCompressedMeshShapeTree>&
hkArray<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::SlotPair<hknpCompressedMeshShapeTree, hknpCompressedMeshShapeTree>, hkContainerHeapAllocator>::expandOne()
{
    const int elementSize = 96;
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, elementSize);
    char* data = reinterpret_cast<char*>(m_data);
    const __int64 index = m_size;
    auto* element = reinterpret_cast<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::SlotPair<hknpCompressedMeshShapeTree, hknpCompressedMeshShapeTree>*>(data + index * elementSize);
    ++m_size;
    return *element;
}
}   // namespace ns_hkArray_expandOne_hknpCompressedMeshShapeTree

// @f4 0x1415e4910  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_InternalEdgeSortingStruct_hkContainerHeapAllocator_expandOne {
struct IntArray;

struct QwordArray {
    uint64_t* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*, IntArray*, uint32_t);

uint64_t* hkArray_InternalEdgeSortingStruct_hkContainerHeapAllocator_expandOne(QwordArray* array)
{
    if (array->m_size == (int32_t)(array->m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, reinterpret_cast<IntArray*>(array), 8);

    uint64_t* slot = &array->m_data[array->m_size];
    array->m_size++;
    return slot;
}
}   // namespace ns_hkArray_InternalEdgeSortingStruct_hkContainerHeapAllocator_expandOne

// @f4 0x1415e4960  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_hkcdSimdTree_Node_hkContainerHeapAllocator_expandOne {
struct IntArray;

struct Node
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
};

struct hkArray_hkcdSimdTree_Node
{
    Node* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,IntArray*,uint32_t);

Node* hkArray_hkcdSimdTree_Node_hkContainerHeapAllocator_expandOne(hkArray_hkcdSimdTree_Node* array)
{
    if (array->m_size == (int32_t)(array->m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (IntArray*)array, 0x70);

    Node* entry = array->m_data + array->m_size;
    ++array->m_size;
    return entry;
}
}   // namespace ns_hkArray_hkcdSimdTree_Node_hkContainerHeapAllocator_expandOne

// @f4 0x1415e49b0  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_expandOne_DynamicStoragePtr_NodeContext {
struct Entry
{
    uint8_t data[0x30];
};

struct hkArray
{
    Entry* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

void hkArrayUtil_reserveMore(void* source, hkArray* array, int entrySize);

Entry* hkArray_expandOne_DynamicStoragePtr_NodeContext(hkArray* array)
{
    if (array->m_size == (array->m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, array, sizeof(Entry));
    return array->m_data + array->m_size++;
}
}   // namespace ns_hkArray_expandOne_DynamicStoragePtr_NodeContext

// @f4 0x1415e4a00  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_expandOne_Primitive {
struct IntArray;

struct hkArray_hkcdStaticMeshTreeBase_Primitive
{
    int32_t* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,IntArray*,uint32_t);

int32_t* hkArray_expandOne_Primitive(hkArray_hkcdStaticMeshTreeBase_Primitive* array)
{
    if (array->m_size == (int32_t)(array->m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (IntArray*)array, 4);

    int64_t index = (int64_t)(int32_t)array->m_size;
    int32_t* slot = array->m_data + index;
    array->m_size = (int32_t)array->m_size + 1;
    return slot;
}
}   // namespace ns_hkArray_expandOne_Primitive

// @f4 0x1415e4a50  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_expandOne_hkcdStaticMeshTree {
// addr: 0x1414b88f0
// src: reasoned

struct Elem12
{
    float v[3];
};

struct hkArray
{
    Elem12* m_data;
    int m_size;
    int m_capacityAndFlags;
};

extern uint8_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(uint8_t& alloc, void* array, int sizeElem);

Elem12* hkArray_expandOne_hkcdStaticMeshTree(hkArray* array)
{
    if (array->m_size == (array->m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, array, sizeof(Elem12));
    return &array->m_data[array->m_size++];
}
}   // namespace ns_hkArray_expandOne_hkcdStaticMeshTree

// @f4 0x1415e4aa0  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_expandOne_DynamicStorage4 {
struct Entry
{
    uint8_t data[0x30];
};

struct hkArray_hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage4_Slot
{
    Entry* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

void hkArrayUtil_reserveMore(void* source, hkArray_hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage4_Slot* array, int entrySize);

Entry* hkArray_expandOne_DynamicStorage4(hkArray_hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage4_Slot* array)
{
    if (array->m_size == (array->m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, array, sizeof(Entry));
    return array->m_data + array->m_size++;
}
}   // namespace ns_hkArray_expandOne_DynamicStorage4

// @f4 0x1415e4af0  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_expandOne_DynamicStorage5 {
struct Entry
{
    uint8_t data[0x30];
};

struct hkArray_hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage5_Slot
{
    Entry* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

void hkArrayUtil_reserveMore(void* source, hkArray_hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage5_Slot* array, int entrySize);

Entry* hkArray_expandOne_DynamicStorage5(hkArray_hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage5_Slot* array)
{
    if (array->m_size == (array->m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, array, sizeof(Entry));
    return array->m_data + array->m_size++;
}
}   // namespace ns_hkArray_expandOne_DynamicStorage5

// @f4 0x1415e4b40  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_expandOne_hknpCompressedMeshShapeTreeDataRun_hkContainerHeapAllocator {
struct hkArray_hknpCompressedMeshShapeTreeDataRun
{
    int32_t* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lockBase, hkArray_hknpCompressedMeshShapeTreeDataRun* array, uint32_t allocatorTag);

int32_t* hkArray_expandOne_hknpCompressedMeshShapeTreeDataRun_hkContainerHeapAllocator(hkArray_hknpCompressedMeshShapeTreeDataRun* array)
{
    if (array->m_size == (int32_t)(array->m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 4);

    int64_t index = (int64_t)(int32_t)array->m_size;
    int32_t* slot = array->m_data + index;
    array->m_size = (int32_t)array->m_size + 1;
    return slot;
}
}   // namespace ns_hkArray_expandOne_hknpCompressedMeshShapeTreeDataRun_hkContainerHeapAllocator

// @f4 0x1415e4b90  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_unsigned_int64_hkContainerHeapAllocator_expandOne {
struct IntArray;

struct hkArray_unsigned___int64 {
    uint64_t* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,IntArray*,uint32_t);

uint64_t* hkArray_unsigned_int64_hkContainerHeapAllocator_expandOne(hkArray_unsigned___int64* array)
{
    if (array->m_size == (int32_t)(array->m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (IntArray*)array, 8);

    uint64_t* slot = &array->m_data[array->m_size];
    array->m_size++;
    return slot;
}
}   // namespace ns_hkArray_unsigned_int64_hkContainerHeapAllocator_expandOne

// @f4 0x1415e4cb0  Havok/geometry/internal/datastructures/statictree/hkcdStaticTree.inl:263
#pragma push_macro("g_vectorfConstants")
namespace ns_hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage4_fetchChildren {
#define g_vectorfConstants g_vectorfConstants_2

extern const __m128i hkcdStaticTree_Codec3Axis_v_mask;

namespace hkcdStaticTree
{
struct Codec3Axis4
{
    hkUint32 m_packed;

    int getDelta() const { return reinterpret_cast<const hkUint8*>(&m_packed)[3] & 0xfe; }

    static void unpack(const hkAabb& parent, const Codec3Axis4& left, const Codec3Axis4& right,
                       hkAabb& leftBounds, hkAabb& rightBounds);
};

class DynamicStorage4
{
protected:
    hkArray<Codec3Axis4> m_nodes;
    hkAabb m_domain;
};

template <class Storage>
class Tree : public Storage
{
public:
    struct NodeContext
    {
        hkAabb m_aabb;
        int m_index;
        __declspec(align(16)) const Codec3Axis4* m_node;
    };

    void fetchChildren(const NodeContext& parent, NodeContext* children, bool useParentBounds) const;
};

inline void Codec3Axis4::unpack(const hkAabb& parent, const Codec3Axis4& leftNode, const Codec3Axis4& rightNode,
                              hkAabb& leftBounds, hkAabb& rightBounds)
{
    hkVector4f scale;
    scale.setSub(parent.m_max, parent.m_min);
    scale.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_226>());

    hkIntVector leftAxes, rightAxes;
    leftAxes.loadNotAligned<1>(&leftNode.m_packed);
    leftAxes.setSplit8To32(leftAxes);
    rightAxes.loadNotAligned<1>(&rightNode.m_packed);
    rightAxes.setSplit8To32(rightAxes);

    hkIntVector nibbleMask;
    nibbleMask.m_quad = hkcdStaticTree_Codec3Axis_v_mask;
    hkIntVector highNibbles, lowNibbles;
    hkVector4f leftLower, leftUpper, rightLower, rightUpper;

    highNibbles.setShiftRight32<4>(leftAxes);
    lowNibbles.setAnd(leftAxes, nibbleMask);
    highNibbles.convertS32ToF32(leftLower);
    lowNibbles.convertS32ToF32(leftUpper);
    leftLower.mul(leftLower);
    leftUpper.mul(leftUpper);
    leftLower.mul(scale);
    leftUpper.mul(scale);

    highNibbles.setShiftRight32<4>(rightAxes);
    lowNibbles.setAnd(rightAxes, nibbleMask);
    highNibbles.convertS32ToF32(rightLower);
    lowNibbles.convertS32ToF32(rightUpper);
    rightLower.mul(rightLower);
    rightUpper.mul(rightUpper);
    rightLower.mul(scale);
    rightUpper.mul(scale);

    leftBounds.m_min.setAdd(parent.m_min, leftLower);
    leftBounds.m_max.setSub(parent.m_max, leftUpper);
    rightBounds.m_min.setAdd(parent.m_min, rightLower);
    rightBounds.m_max.setSub(parent.m_max, rightUpper);
}

// src: PC_PDB_2019 0x1415e4cb0
template <>
void Tree<DynamicStorage4>::fetchChildren(const NodeContext& context, NodeContext* children, bool) const
{
    children[0].m_index = context.m_index + 1;
    children[1].m_index = context.m_node->getDelta() + context.m_index;
    children[0].m_node = &m_nodes[children[0].m_index];
    children[1].m_node = &m_nodes[children[1].m_index];
    Codec3Axis4::unpack(context.m_aabb, *children[0].m_node, *children[1].m_node, children[0].m_aabb, children[1].m_aabb);
}
}
}   // namespace ns_hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage4_fetchChildren
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1415e4db0  Havok/geometry/internal/datastructures/statictree/hkcdStaticTree.inl:263
namespace ns_hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage5_fetchChildren {
// hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::fetchChildren(const NodeContext&, NodeContext*, bool) const
// src: PC_PDB_2019 0x1415e4db0 (function and parameter names)
// src: PDB 1.10.155 (hkcdStaticTree::Tree, DynamicStorage5, Codec3Axis, Codec3Axis5, Slot and NodeContext: their members and
//      layouts; the unpack and getDelta bodies are read from the game's code, no header of them is shipped)

// v_mask (Codec3Axis::v_mask, the 4-bit mask) has no name in the symbol map: its address is the placeholder below.
extern const hkIntVector hkcdStaticTree_Codec3Axis_v_mask;

namespace hkcdStaticTree
{
    // src: PDB 1.10.155 (Codec3Axis: m_xyz, the static unpack)
    struct Codec3Axis
    {
        hkUint8 m_xyz[3];

        /// the children's boxes: A takes the high nibbles of its three bytes, B the same of its own; the squared nibble
        /// scales the parent's extent
        static void unpack(const hkAabb& parent, const Codec3Axis& a, const Codec3Axis& b, hkAabb& aabbA, hkAabb& aabbB)
        {
            hkVector4 extent;
            extent.setSub(parent.m_max, parent.m_min);
            extent.mul(hkVector4::getConstant<HK_QUADREAL_INV_226>());

            hkIntVector bitsA;
            hkIntVector bitsB;
            {
                hkIntVector bytes;
                bytes.load<1>((const hkUint32*)&a);
                bitsA.setSplit8To32(bytes);
                bytes.load<1>((const hkUint32*)&b);
                bitsB.setSplit8To32(bytes);
            }

            hkIntVector iminA, imaxA, iminB, imaxB;
            iminA.setShiftRight32<4>(bitsA);
            imaxA.setAnd(bitsA, hkcdStaticTree_Codec3Axis_v_mask);
            iminB.setShiftRight32<4>(bitsB);
            imaxB.setAnd(bitsB, hkcdStaticTree_Codec3Axis_v_mask);

            hkVector4 minA, maxA, minB, maxB;
            iminA.convertS32ToF32(minA);
            imaxA.convertS32ToF32(maxA);
            iminB.convertS32ToF32(minB);
            imaxB.convertS32ToF32(maxB);
            minA.mul(minA);
            maxA.mul(maxA);
            minB.mul(minB);
            maxB.mul(maxB);

            aabbA.m_min.setAddMul(parent.m_min, minA, extent);
            aabbA.m_max.setSubMul(parent.m_max, maxA, extent);
            aabbB.m_min.setAddMul(parent.m_min, minB, extent);
            aabbB.m_max.setSubMul(parent.m_max, maxB, extent);
        }
    };

    struct Codec3Axis5 : public Codec3Axis
    {
        hkUint8 m_hiData;
        hkUint8 m_loData;

        int getDelta() const { return ((m_hiData & 0x7f) << 8) | m_loData; }
    };

    struct DynamicStorage5Base
    {
        const Codec3Axis5* getNode(int index, bool) const { return &m_nodes[index]; }

        hkArray<Codec3Axis5, hkContainerHeapAllocator> m_nodes;
    };

    class DynamicStorage5 : public DynamicStorage5Base
    {
    };

    template <typename StorageType>
    class Tree : public StorageType
    {
    public:
        struct Slot
        {
            hkAabb m_aabb;
            hkPadSpu<int> m_index;
        };

        struct NodeContext : public Slot
        {
            const Codec3Axis5* m_node;
        };

        void fetchChildren(const NodeContext& context, NodeContext* children, bool useCache) const;

        hkAabb m_domain;
    };
}

template <>
void hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::fetchChildren(const NodeContext& context, NodeContext* children, bool useCache) const
{
    children[0].m_index = context.m_index + 1;
    children[1].m_index = context.m_index + 2 * context.m_node->getDelta();
    children[0].m_node = getNode(children[0].m_index, useCache);
    children[1].m_node = getNode(children[1].m_index, useCache);
    hkcdStaticTree::Codec3Axis::unpack(context.m_aabb, *children[0].m_node, *children[1].m_node, children[0].m_aabb, children[1].m_aabb);
}
}   // namespace ns_hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage5_fetchChildren

// @f4 0x1415e4eb0  Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpcompressedmeshshapeinternalsqueries.inl:80
namespace ns_hknpCompressedMeshShapeInternals_BaseUnaryQuery_filterPrimitiveKey {
struct BaseUnaryQuery
{
    uint8_t unknown000[0x90];
    uint32_t m_bitsShift;
};

struct hknpShapeKeyMask
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void setShapeKeyEnabled() = 0;
    virtual void commitChanges() = 0;
    virtual bool isShapeKeyEnabled(uint32_t value) = 0;
};

bool hknpCompressedMeshShapeInternals_BaseUnaryQuery_filterPrimitiveKey(BaseUnaryQuery* object, hknpShapeKeyMask* mask, uint32_t key)
{
    return mask == NULL || mask->isShapeKeyEnabled(key << object->m_bitsShift);
}
}   // namespace ns_hknpCompressedMeshShapeInternals_BaseUnaryQuery_filterPrimitiveKey

// @f4 0x1415e4ef0  Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpcompressedmeshshapeinternalsqueries.inl:734
namespace ns_hknpCompressedMeshShapeInternals_BaseBinaryQuery_filterPrimitiveKeyInA {
struct hknpShapeKeyMask {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void setShapeKeyEnabled() = 0;
    virtual void commitChanges() = 0;
    virtual bool isShapeKeyEnabled(uint32_t value) = 0;
};

struct BaseBinaryQuery {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint32_t m_bitsShiftA;
    bool filterPrimitiveKeyInA(hknpShapeKeyMask* checker, uint32_t value) const;
};

bool BaseBinaryQuery::filterPrimitiveKeyInA(hknpShapeKeyMask* mask, uint32_t key) const
{
    if (mask == 0 || mask->isShapeKeyEnabled(key << m_bitsShiftA))
        return true;
    return false;
}
}   // namespace ns_hknpCompressedMeshShapeInternals_BaseBinaryQuery_filterPrimitiveKeyInA

// @f4 0x1415e4f30  Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpcompressedmeshshapeinternalsqueries.inl:740
namespace ns_hknpCompressedMeshShapeInternals_BaseBinaryQuery_filterPrimitiveKeyInB {


namespace hknpCompressedMeshShapeInternals
{
    struct BaseBinaryQuery
    {
        bool filterPrimitiveKeyInB(const hknpShapeKeyMask* mask, unsigned int key) const;

        char pad00[0x124];
        int m_bitsShiftB;       // 0x124
    };
}

// src: PC_PDB_2019 0x1415e4f30
bool hknpCompressedMeshShapeInternals::BaseBinaryQuery::filterPrimitiveKeyInB(const hknpShapeKeyMask* mask, unsigned int key) const
{
    if (mask && !mask->isShapeKeyEnabled(key << m_bitsShiftB))
        return false;
    return true;
}
}   // namespace ns_hknpCompressedMeshShapeInternals_BaseBinaryQuery_filterPrimitiveKeyInB

// @f4 0x1415e4f90  Havok/geometry/internal/datastructures/statictree/hkcdStaticTree.inl:134
struct RecordArray
{
    uint8_t* m_nodes_m_data;
    int m_nodes_m_size;
};

int hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage4_findLeafByValue(const RecordArray* array, uint32_t value)
{
    int64_t count = array->m_nodes_m_size;
    int32_t index = 0;
    int64_t i = 0;
    if (count > 0) {
        const uint8_t* record = array->m_nodes_m_data + 3;
        do {
            uint8_t flags = *record;
            if ((flags & 1) == 0 && value == (flags >> 1))
                return index;
            ++i;
            ++index;
            record += 4;
        } while (i < count);
    }
    return -1;
}

// @f4 0x1415e4fd0  Havok/common/base/container/pointermap/hkpointermap.h:191
namespace ns_hkPointerMap_int_int_hkContainerHeapAllocator_get {





template <typename K, typename V, typename A>
class hkPointerMap
{
public:
    hkResult get(K key, V* out) const;

    hkMap<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64>, A> m_map;
};

// src: PC_PDB_2019 0x1415e4fd0
template <>
hkResult hkPointerMap<int, int, hkContainerHeapAllocator>::get(int key, int* out) const
{
    unsigned __int64 tmp;
    if (m_map.get((unsigned __int64)(__int64)key, &tmp) == HK_SUCCESS)
    {
        *out = (int)tmp;
        return HK_SUCCESS;
    }
    return HK_FAILURE;
}
}   // namespace ns_hkPointerMap_int_int_hkContainerHeapAllocator_get

// @f4 0x1415e5f90  Havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.inl:1387
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr_getHeight {
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::getHeight: height of the subtree under root (the
// deepest leaf's depth relative to root), found by a stackless left-to-right leaf walk with a depth collector.
// Havok 2014.1 unit: /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkcdDynamicTree
{
public:
    // Private stand-in for the 64-byte pointer-indexed node: AABB, parent, two children (a leaf has no first
    // child and keeps its data in the second).
    struct NodePtr
    {
        hkAabb m_aabb;
        hkUint64 m_parent;

        hkUint64 m_children[2];
    };

    struct DynamicStoragePtr
    {
        typedef hkUint64 Index;
        typedef NodePtr Node;

        __forceinline const Node& getNode(Index i) const { return m_nodes[i]; }

        Node* m_nodes;
    };

    template <typename STORAGE>
    class Tree : public STORAGE
    {
    public:
        typedef typename STORAGE::Index Index;

        __forceinline bool isInternal(Index i) const { return (hkUint32)this->getNode(i).m_children[0] != 0; }
        __forceinline Index getChild(Index i, int c) const { return this->getNode(i).m_children[c]; }
        __forceinline Index getParent(Index i) const { return this->getNode(i).m_parent; }

        // Number of ancestors of a node.
        __forceinline int getLevel(Index i) const
        {
            int depth = 0;
            for (Index p = i; getParent(p); p = getParent(p))
            {
                ++depth;
            }
            return depth;
        }

        // Private stand-in: the next node of a left-to-right walk under root (0 when done).
        __forceinline Index nextLeftNode(Index root, Index node) const
        {
            if (isInternal(node))
            {
                return getChild(node, 0);
            }
            Index prev = node;
            Index parent = this->getNode(node).m_parent;
            while (parent != root && getChild(parent, 1) == prev)
            {
                prev = parent;
                parent = this->getNode(parent).m_parent;
            }
            Index next = parent ? getChild(parent, 1) : prev;
            if (parent == root && next == prev)
            {
                return 0;
            }
            return next;
        }

        template <typename COLLECTOR>
        __forceinline void collectLeavesWithCollector(Index node, COLLECTOR& collector) const
        {
            if (node)
            {
                if (isInternal(node))
                {
                    const Index parent = node;
                    node = getChild(parent, 0);
                    while (node)
                    {
                        if (!isInternal(node))
                        {
                            collector.append(*this, node);
                        }
                        const Index next = nextLeftNode(parent, node);
                        node = next;
                    }
                }
                else
                {
                    collector.append(*this, node);
                }
            }
        }

        // Private stand-in for the leaf collector of getHeight: tracks the deepest leaf below a base depth.
        struct HeightCollector
        {
            __forceinline void append(const Tree& tree, Index leaf)
            {
                const int height = tree.getLevel(leaf) - m_baseDepth;
                m_height = hkMath::max2(m_height, height);
            }

            int m_baseDepth;
            int m_height;
        };

        int getHeight(Index root) const;
    };
};

// src: PC_PDB_2019 0x1415e5f90
template <>
int hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::getHeight(Index node) const
{
    HeightCollector collector;
    collector.m_height = 0;
    if (node)
    {
        collector.m_baseDepth = getLevel(node);
        collectLeavesWithCollector(node, collector);
    }
    return collector.m_height;
}
}   // namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr_getHeight
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415e60e0  Havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtreebuildtypes.inl:66
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);

int hkcdStaticMeshTree_BuildGeometryProvider_getIndex(int64_t self,uint64_t ti,int vi)
{
  int64_t value1;
  int i [4];

  ((Callback3V)(*(uint64_t *)(*(int64_t *)**(uint64_t **)(self + 8) + 0x20)))((uint64_t)((int64_t *)**(uint64_t **)(self + 8)), (uint64_t)(ti), (uint64_t)(i));
  value1 = *(int64_t *)(self + 0x10);
  i[0] = *(int *)(value1 + (int64_t)i[0] * 4);
  i[1] = *(uint32_t *)(value1 + (int64_t)i[1] * 4);
  i[2] = *(uint32_t *)(value1 + (int64_t)i[2] * 4);
  return i[vi];
}

// @f4 0x1415e6150  Havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtreebuildtypes.inl:53
namespace ns_hkcdStaticMeshTree_BuildGeometryProvider_getIndices {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hknpCompressedMeshShapeCinfo
{
    virtual void unknown000(int, int*);
    virtual void unknown008(int, int*);
    virtual void unknown010(int, int*);
    virtual void unknown018(int, int*);
    virtual void getIndices(int, int*);
};

struct GeometryProvider
{
    hknpCompressedMeshShapeCinfo* m_cInfo;
    uint8_t unknown008[8];
};

struct hkArray_int
{
    int* m_data;
    uint8_t unknown008[8];
};

struct BuildGeometryProvider
{
    uint8_t unknown000[8];
    GeometryProvider* m_provider;
    hkArray_int m_vMap;
    uint8_t unknown020[0x18];
    void getIndices(int ti, int* indices) const;
};

void BuildGeometryProvider::getIndices(int ti, int* indices) const
{
    m_provider->m_cInfo->getIndices(ti, indices);
    indices[0] = m_vMap.m_data[indices[0]];
    indices[1] = m_vMap.m_data[indices[1]];
    indices[2] = m_vMap.m_data[indices[2]];
}
}   // namespace ns_hkcdStaticMeshTree_BuildGeometryProvider_getIndices

// @f4 0x1415e62f0  Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpCompressedMeshShapeInternals.inl:231
namespace ns_hknpCompressedMeshShapeInternals_getMesh {
struct hknpCompressedMeshShape;
struct hknpCompressedMeshShapeData;

struct hknpCompressedMeshShape
{
    uint8_t pad0[0x60];
    hknpCompressedMeshShapeData* m_data; // +0x60
};

struct hknpCompressedMeshShapeData
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};


void* hknpCompressedMeshShapeInternals_getMesh(hknpCompressedMeshShape& shape)
{
    return &shape.m_data->m10;
}
}   // namespace ns_hknpCompressedMeshShapeInternals_getMesh

// @f4 0x1415e6300  Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpCompressedMeshShapeInternals.inl:238
namespace ns_hknpCompressedMeshShapeInternals_getMesh_2 {
struct hknpCompressedMeshShape;
struct hknpCompressedMeshShapeData;

struct hknpCompressedMeshShape
{
    uint8_t pad0[0x60];
    hknpCompressedMeshShapeData* m_data; // +0x60
};

struct hknpCompressedMeshShapeData
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};


void* hknpCompressedMeshShapeInternals_getMesh_2(const hknpCompressedMeshShape& shape)
{
    return &shape.m_data->m10;
}
}   // namespace ns_hknpCompressedMeshShapeInternals_getMesh_2

// @f4 0x1415e6310  Havok/geometry/internal/datastructures/staticmeshtree/hkcdStaticMeshTree.inl:716
namespace ns_hkcdStaticMeshTree_getNextKey {
// src: PC_PDB_2019 0x1415e6310

extern "C" int hkcdStaticMeshTreeBase_Primitive_g_typeToNumTriangles[4];

struct Section {
    uint8_t f0[0x50];
    uint32_t m_primitives;
    uint8_t f54[0xc];
};

struct hkcdStaticMeshTreeBase_Primitive {
    uint8_t m_indices[4];
};

struct hkcdStaticMeshTree {
    uint8_t f0[0x40];
    Section* m_sections_m_data;
    int32_t m_sections_m_size;
    uint32_t m_sections_m_capacityAndFlags;
    hkcdStaticMeshTreeBase_Primitive* m_primitives_m_data;
};

uint32_t __cdecl LocalF4(const hkcdStaticMeshTree* self, uint32_t primitiveKey) {
    int secIdx = static_cast<int>(primitiveKey >> 8);
    int quadIdx = static_cast<int>((primitiveKey >> 1) & 0x7f);
    int triIdx = static_cast<int>(primitiveKey & 1);

    uint32_t info = self->m_sections_m_data[secIdx].m_primitives;
    const hkcdStaticMeshTreeBase_Primitive& q = self->m_primitives_m_data[static_cast<int>(info >> 8) + quadIdx];
    int b1 = q.m_indices[1];
    int b3 = q.m_indices[3];
    int b2 = q.m_indices[2];

    int type;
    if (b3 == b2) {
        type = (b2 == b1) ? 3 : 1;
    } else if (q.m_indices[0] == 0xde && b1 == 0xad && b2 == 0xde && b3 == b1) {
        type = 0;
    } else {
        type = 2;
    }

    int count = hkcdStaticMeshTreeBase_Primitive_g_typeToNumTriangles[type];
    if (triIdx++ >= count - 1) {
        ++quadIdx;
        triIdx = 0;
        if (quadIdx >= static_cast<int>(info & 0xff)) {
            ++secIdx;
            quadIdx = 0;
            if (secIdx >= self->m_sections_m_size) {
                return 0xffffffffu;
            }
        }
    }
    return (secIdx >= 0) ? static_cast<uint32_t>((secIdx << 8) | (quadIdx << 1) | triIdx) : 0xffffffffu;
}
}   // namespace ns_hkcdStaticMeshTree_getNextKey

// @f4 0x1415e6460  Havok/geometry/internal/datastructures/statictree/hkcdStaticTree.inl:149
namespace ns_hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage4_getNodeAabb {
namespace hkcdStaticTree
{
	struct Codec3Axis
	{
		static void unpack(const hkAabb& parent, const Codec3Axis& codec, hkAabb& aabbOut);

		int getDelta() const { return m_data & 0xfe; }

		unsigned char m_xyz[3];
		unsigned char m_data;
	};

	class DynamicStorage4
	{
	public:
		Codec3Axis* m_nodes;
	};

	template <typename STORAGE> class Tree : public STORAGE
	{
	public:
		void getNodeAabb(int node, hkAabb& aabb) const;

		hkAabb m_domain;
	};

	// Walk the tree from the root to the requested node, narrowing the box at each step.
	// src: PC_PDB_2019 0x1415e6460
	template <typename STORAGE> void Tree<STORAGE>::getNodeAabb(int node, hkAabb& aabb) const
	{
		hkAabb currentAabb = m_domain;
		int currentNode = 0;
		if (node != 0)
		{
			do
			{
				hkAabb childAabb;
				int childrenIndex[2];
				childrenIndex[0] = currentNode + 1;
				childrenIndex[1] = currentNode + this->m_nodes[currentNode].getDelta();
				int nextNode = childrenIndex[node >= childrenIndex[1] ? 1 : 0];
				Codec3Axis::unpack(currentAabb, this->m_nodes[nextNode], childAabb);
				currentNode = nextNode;
				currentAabb = childAabb;
			} while (currentNode != node);
			aabb = currentAabb;
		}
		else
		{
			aabb = currentAabb;
		}
	}

	template class Tree<DynamicStorage4>;
}
}   // namespace ns_hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage4_getNodeAabb

// @f4 0x1415e6630  Havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtreebuildtypes.inl:50
namespace ns_hkcdStaticMeshTree_BuildGeometryProvider_getNumVertices {
struct hkcdStaticMeshTree_BuildGeometryProvider;
struct GeometryProvider;
struct hknpCompressedMeshShapeCinfo;

struct hkcdStaticMeshTree_BuildGeometryProvider
{
    uint8_t pad0[0x8];
    GeometryProvider* m_provider; // +0x8
};

struct GeometryProvider
{
    hknpCompressedMeshShapeCinfo* m_cInfo; // +0x0
};

struct hknpCompressedMeshShapeCinfo
{
    virtual void vf0();
    virtual void getNumVertices();
};


void hkcdStaticMeshTree_BuildGeometryProvider_getNumVertices(hkcdStaticMeshTree_BuildGeometryProvider* apArg1)
{
    apArg1->m_provider->m_cInfo->getNumVertices();
}
}   // namespace ns_hkcdStaticMeshTree_BuildGeometryProvider_getNumVertices

// @f4 0x1415e6640  Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpCompressedMeshShapeInternals.inl:35
namespace ns_hknpCompressedMeshShapeInternals_GeometryProvider_getNumVertices {
struct GeometryProvider;
struct hknpCompressedMeshShapeCinfo;

struct GeometryProvider
{
    hknpCompressedMeshShapeCinfo* m_cInfo; // +0x0
    void getNumVertices();
};

struct hknpCompressedMeshShapeCinfo
{
    virtual void vf0();
    virtual void getNumVertices();
};


void GeometryProvider::getNumVertices()
{
    m_cInfo->getNumVertices();
}
}   // namespace ns_hknpCompressedMeshShapeInternals_GeometryProvider_getNumVertices

// @f4 0x1415e6650  Havok/geometry/internal/datastructures/staticmeshtree/hkcdStaticMeshTree.inl:368
struct Table
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t m_mesh;
    uint64_t m_section;
    uint32_t* m_primitives;
};

uint32_t* hkcdStaticMeshTree_Decoder_getPrimitive(Table* table, int localIndex)
{
    return table->m_primitives + localIndex;
}

// @f4 0x1415e6700  Havok/geometry/internal/datastructures/staticmeshtree/hkcdStaticMeshTree.inl:542
namespace ns_hkcdStaticMeshTree_Decoder_getPrimitiveData {
struct hknpCompressedMeshShapeTreeDataRun
{
    uint16_t m_value;
    uint8_t m_index;
    uint8_t m_count;
};

struct Meta
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint32_t unk50;
    uint8_t count;
};

struct hkcdStaticMeshTree_Decoder
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t m_mesh;
    Meta* m_section;
    uint64_t m_primitives;
    uint64_t m_packedVertices;
    uint64_t m_sharedVertices;
    uint64_t m_sharedVerticesIndex;
    hknpCompressedMeshShapeTreeDataRun* m_primitiveDataRuns;
};

uint16_t* hkcdStaticMeshTree_Decoder_getPrimitiveData(hkcdStaticMeshTree_Decoder* context, uint16_t* out, int localIndex)
{
    int lower = 0;
    Meta* meta = context->m_section;
    hknpCompressedMeshShapeTreeDataRun* data = 0;
    uint8_t count = meta->count;
    int upper = (int)count - 1;
    hknpCompressedMeshShapeTreeDataRun* entries = context->m_primitiveDataRuns;
    int remaining = upper - lower + 1;

    if (remaining > 4)
    {
        do
        {
            int midPoint = (upper + lower) >> 1;
            hknpCompressedMeshShapeTreeDataRun* entry = &entries[midPoint];
            int delta = localIndex - entries[midPoint].m_index;
            if (delta >= 0)
            {
                if (delta < entry->m_count)
                {
                    data = &entries[midPoint];
                    goto tail;
                }
                lower = midPoint + 1;
            }
            else
            {
                upper = midPoint;
            }
            remaining = upper - lower + 1;
        } while (remaining > 4);
    }

    {
        hknpCompressedMeshShapeTreeDataRun* entry = &entries[lower];
        for (int i = 0; i < remaining; ++i)
        {
            int delta = localIndex - entry->m_index;
            if (0 <= delta && delta < entry->m_count)
            {
                data = entry;
                break;
            }
            ++entry;
        }
    }

tail:
    *out = data->m_value;
    return out;
}
}   // namespace ns_hkcdStaticMeshTree_Decoder_getPrimitiveData

// @f4 0x1415e6990  Havok/geometry/internal/datastructures/staticmeshtree/hkcdStaticMeshTree.inl:405
namespace ns_hkcdStaticMeshTree_Decoder_getPrimitiveVerticesIds {
struct Primitive {
    uint8_t m_indices[4];
};

struct hkcdStaticMeshTree {
    uint64_t m_nodes_m_data;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t m_sections_m_data;
    uint32_t m_sections_m_size;
};

struct hkcdStaticMeshTree_Decoder {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    hkcdStaticMeshTree* m_mesh;
    uint64_t m_section;
    const Primitive* m_primitives;
    uint64_t m_packedVertices;
    uint64_t m_sharedVertices;
    const uint16_t* m_sharedVerticesIndex;
    uint64_t m_primitiveDataRuns;
    int32_t m_firstSharedIndex;
    uint32_t m_sectionIndex;
};

void hkcdStaticMeshTree_Decoder_getPrimitiveVerticesIds(hkcdStaticMeshTree_Decoder* obj, int localIndex, uint32_t* ids)
{
    const Primitive* primitive = &obj->m_primitives[localIndex];
    uint32_t packedBase = (uint32_t)obj->m_sectionIndex << 16;
    uint32_t sharedBase = (uint32_t)obj->m_mesh->m_sections_m_size << 16;

    for (int i = 0; i < 4; ++i) {
        uint32_t index = primitive->m_indices[i];
        if ((int32_t)index >= obj->m_firstSharedIndex)
            ids[i] = (uint32_t)obj->m_sharedVerticesIndex[index] + sharedBase;
        else
            ids[i] = index + packedBase;
    }
}
}   // namespace ns_hkcdStaticMeshTree_Decoder_getPrimitiveVerticesIds

// @f4 0x1415e75a0  Havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtreebuildtypes.inl:52
namespace ns_hkcdStaticMeshTree_BuildGeometryProvider_getVertex {
struct Object;
struct GeometryProvider;
struct hknpCompressedMeshShapeCinfo;

struct Object
{
    uint8_t pad0[0x8];
    GeometryProvider* m8; // +0x8
};

struct GeometryProvider
{
    hknpCompressedMeshShapeCinfo* m_cInfo; // +0x0
};

struct hknpCompressedMeshShapeCinfo
{
    virtual void vf0();
    virtual void getNumVertices();
    virtual void getNumTriangles();
    virtual void getVertex();
};


void hkcdStaticMeshTree_BuildGeometryProvider_getVertex(Object* apArg1)
{
    apArg1->m8->m_cInfo->getVertex();
}
}   // namespace ns_hkcdStaticMeshTree_BuildGeometryProvider_getVertex

// @f4 0x1415e75b0  Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpCompressedMeshShapeInternals.inl:45
namespace ns_hknpCompressedMeshShapeInternals_GeometryProvider_getVertex {
struct hknpCompressedMeshShapeCinfo
{
    virtual void unk00();
    virtual void getNumVertices();
    virtual void getNumTriangles();
    virtual void Call(); // slot 3
};

struct GeometryProvider
{
    void hknpCompressedMeshShapeInternals_GeometryProvider_getVertex();

    hknpCompressedMeshShapeCinfo* target; // 0x00
};

// Forwards to the target.
void GeometryProvider::hknpCompressedMeshShapeInternals_GeometryProvider_getVertex()
{
    target->Call();
}
}   // namespace ns_hknpCompressedMeshShapeInternals_GeometryProvider_getVertex

// @f4 0x1415e75c0  Havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtreebuildtypes.inl:65
class DispatchInterface_1f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint64_t, uint64_t, uint64_t) = 0;
};
class DispatchInterface_56 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke(uint32_t, uint64_t, uint64_t) = 0;
};
class DispatchInterface_67 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke(uint32_t, uint64_t) = 0;
};
class DispatchInterface_78 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke(uint32_t, uint64_t) = 0;
};

uint64_t hkcdStaticMeshTree_BuildGeometryProvider_getVertices(uint64_t self, uint64_t ti, uint64_t verticesOut, uint64_t arg4)
{
    struct LocalHelperState1 {
        uint32_t value1;
        uint32_t value2;
        uint32_t value3;
    };
    LocalHelperState1 localState1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2);
    reinterpret_cast<DispatchInterface_1f*>(value2)->Invoke(ti, reinterpret_cast<uintptr_t>(&localState1), arg4);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    const uint32_t value12 = localState1.value1;
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(value5 + (static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(value12))) * 4));
    const uint32_t value22 = localState1.value2;
    localState1.value1 = value7;
    const uint32_t value10 = *reinterpret_cast<const uint32_t*>(value5 + (static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(value22))) * 4));
    const uint32_t value32 = localState1.value3;
    localState1.value2 = value10;
    const uint32_t value13 = *reinterpret_cast<const uint32_t*>(value5 + (static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(value32))) * 4));
    localState1.value3 = value13;
    reinterpret_cast<DispatchInterface_56*>(self)->Invoke(value7, verticesOut, value5);
    const uint32_t value23 = localState1.value2;
    reinterpret_cast<DispatchInterface_67*>(self)->Invoke(value23, verticesOut + 0x10);
    const uint32_t value33 = localState1.value3;
    const uint64_t callResult4 = reinterpret_cast<DispatchInterface_78*>(self)->Invoke(value33, verticesOut + 0x20);
    return callResult4;
}

// @f4 0x1415e7650  Havok/common/base/container/pointermap/hkMap.h:125
namespace ns_hkMapBase_hasKey_uint64 {
int hkMapBase_findKey_uint64(void* object, long long key);

struct hkMapBase {
    char unk00[0xc];
    int m_hashMod;  // 0c
};

// src: reasoned; writes whether hkMapBase_findKey_uint64's value stays within the limit to *result and returns result. Name unknown.
bool* hkMapBase_hasKey_uint64(hkMapBase* object, bool* result, long long key)
{
    *result = hkMapBase_findKey_uint64(object, key) <= object->m_hashMod;
    return result;
}
}   // namespace ns_hkMapBase_hasKey_uint64

// @f4 0x1415e7680  Havok/common/base/container/pointermap/hkpointermap.h:179
namespace ns_hkPointerMap_int_int_hkContainerHeapAllocator_hasKey {
int hkMapBase_findKey_uint64(void* object, long long key);

struct hkPointerMap_int_int {
    char unk00[0xc];
    int m_map_m_hashMod;  // 0c
};

// src: reasoned; writes whether hkMapBase_findKey_uint64's value for the widened index stays within the limit to *result. Name unknown.
bool* hkPointerMap_int_int_hkContainerHeapAllocator_hasKey(hkPointerMap_int_int* object, bool* result, int key)
{
    *result = hkMapBase_findKey_uint64(object, key) <= object->m_map_m_hashMod;
    return result;
}
}   // namespace ns_hkPointerMap_int_int_hkContainerHeapAllocator_hasKey

// @f4 0x1415e86f0  Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpcompressedmeshshapeinternalsqueries.inl:110
namespace ns_hknpCompressedMeshShapeInternals_AabbOverlaps_initialize_hknpCollisionQueryCollector {
struct hknpCollisionQueryContext
{
    const struct hknpCollisionQueryDispatcherBase* m_dispatcher;
    const struct hknpShapeTagCodec* m_shapeTagCodec;
};


struct hknpShapeQueryInfo
{
    hkPadSpu<const struct hknpBody*> m_body;
    hkPadSpu<const class hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const struct hknpShapeKeyMask*> m_shapeKeyMask;
};

struct hknpAabbQuery;
class hknpCollisionQueryCollector;
class hknpCompressedMeshShape;

namespace hkcdStaticTree
{
    struct Codec3Axis5;
    class DynamicStorage5
    {
    public:
        hkArray<Codec3Axis5, hkContainerHeapAllocator> m_nodes;
    };

    template <class Storage>
    struct Tree : Storage
    {
        hkAabb m_domain;
    };
}

struct hkcdStaticMeshTreeBase : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
    struct CodecParameters
    {
        hkVector4f m_origin;
        hkVector4f m_scale;
    };

    struct Primitive;
    struct Section;
    int m_numPrimitiveKeys;
    int m_bitsPerKey;
};

struct hknpCompressedMeshShapeTree;
struct hknpCompressedMeshShapeTreeDataRun;
struct hkcdSimdTree
{
    struct LeafCollector
    {
        virtual ~LeafCollector();
    };
};

extern const __declspec(align(16)) float hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_uint64[4]; // invBitScalesBuffer

template <class Config, class DataRun>
struct hkcdStaticMeshTree : hkcdStaticMeshTreeBase
{
    // Decoder member names inferred from their use when entering a mesh section.
    struct Decoder
    {
        CodecParameters m_meshParams;
        CodecParameters m_sectionParams;
        const hkcdStaticMeshTree* m_mesh;
        const hkcdStaticMeshTreeBase::Section* m_section;
        const hkcdStaticMeshTreeBase::Primitive* m_primitives;
        const hkUint32* m_packedVertices;
        const hkUint64* m_sharedVertices;
        const hkUint16* m_sharedVerticesIndex;
        const DataRun* m_dataRuns;
        int m_numPackedVertices;
        int m_cachedSectionIndex;
        int m_sectionIndex;

        // Name inferred from the mesh bounds and quantization factors.
        static void setupParameters(const hkAabb& domain, CodecParameters& params)
        {
            hkVector4f invBitScales;
            invBitScales.load<4>(hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_uint64);
            domain.getExtents(params.m_scale);
            params.m_origin = domain.m_min;
            params.m_scale.mul(invBitScales);
        }

        void initialize(const hkcdStaticMeshTree* mesh)
        {
            m_mesh = mesh;
            m_section = 0;
            m_primitives = 0;
            m_packedVertices = 0;
            m_sharedVertices = 0;
            m_sharedVerticesIndex = 0;
            m_dataRuns = 0;
            m_numPackedVertices = 0;
            m_cachedSectionIndex = m_sectionIndex = -1;
            setupParameters(mesh->m_domain, m_meshParams);
        }
    };

    struct BaseUnaryQuery : Decoder {};
};

template <class Packed, class Shared, int X, int Y> struct hkcdStaticMeshTreeCommonConfig;
typedef hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>,
                           hknpCompressedMeshShapeTreeDataRun> MeshTree;

struct hknpCompressedMeshShapeTree : MeshTree {};

struct hknpCompressedMeshShapeInternals
{
    struct BaseUnaryQuery : MeshTree::BaseUnaryQuery
    {
        int m_keyShift;
        const hknpShapeKeyMask* m_shapeKeyMask;

        void initialize(const hknpCompressedMeshShapeTree* mesh, const hknpShapeKeyMask* mask)
        {
            MeshTree::BaseUnaryQuery::initialize(mesh);
            m_keyShift = 32 - mesh->m_bitsPerKey;
            m_shapeKeyMask = mask;
        }
    };

    template <class T>
    struct AabbOverlaps : hkcdSimdTree::LeafCollector, BaseUnaryQuery
    {
        hknpCollisionQueryContext* m_queryContext;
        const hknpAabbQuery* m_query;
        const hknpShapeQueryInfo* m_queryShapeInfo;
        const hknpCompressedMeshShape* m_targetShape;
        const hknpShapeQueryInfo* m_targetShapeInfo;
        const hknpShapeTagCodec* m_shapeTagCodec;
        const hknpQueryFilterData* m_targetShapeFilterData;
        hkPadSpu<T*> m_collector;

        void initialize(hknpCollisionQueryContext*, const hknpAabbQuery&, const hknpShapeQueryInfo&,
                        const hknpCompressedMeshShape&, const hknpCompressedMeshShapeTree*,
                        const hknpShapeQueryInfo&, const hknpQueryFilterData&, T*);
    };

    typedef hkArray<unsigned int, hkContainerHeapAllocator> KeyArray;
};

// src: PC_PDB_2019 0x1415e86f0
template <>
void hknpCompressedMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector>::initialize(
    hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query, const hknpShapeQueryInfo& queryShapeInfo,
    const hknpCompressedMeshShape& targetShape, const hknpCompressedMeshShapeTree* mesh,
    const hknpShapeQueryInfo& targetShapeInfo, const hknpQueryFilterData& targetShapeFilterData,
    hknpCollisionQueryCollector* collector)
{
    BaseUnaryQuery::initialize(mesh, targetShapeInfo.m_shapeKeyMask);
    m_queryContext = queryContext;
    m_query = &query;
    m_queryShapeInfo = &queryShapeInfo;
    m_targetShape = &targetShape;
    m_targetShapeInfo = &targetShapeInfo;
    m_shapeTagCodec = queryContext->m_shapeTagCodec;
    m_targetShapeFilterData = &targetShapeFilterData;
    m_collector = collector;
}
}   // namespace ns_hknpCompressedMeshShapeInternals_AabbOverlaps_initialize_hknpCollisionQueryCollector

// @f4 0x1415e8980  Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpcompressedmeshshapeinternalsqueries.inl:236
extern __declspec(align(16)) __m128 hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_uint64;

int hknpCompressedMeshShapeInternals_RayCastQueryBase_initialize(__int64 self, __int64 queryContext, __int64 query, __int64 targetShape, __int64 mesh, __int64 targetShapeInfo, __int64 targetShapeFilterData, __int64 collector)
{
    __int64 v1002;
    __int64 v1003;
    __int64 v1004;

    unsigned int v1006;
    unsigned int v1012;
    __int64 v1013;
    __int64 v1015;
    __int64 v1016;

    v1002 = (__int64)((__int64)(mesh));
    v1004 = (unsigned int)((unsigned int)0);
    v1003 = (__int64)((__int64)(targetShapeInfo));
    __int64 v1005;
    v1005 = (__int64)(*(__int64*)((char*)(v1003) + 40));
    *(__int64*)((char*)((__int64)(self)) + 72) = (__int64)(v1004);
    *(__int64*)((char*)((__int64)(self)) + 80) = (__int64)(v1004);
    *(__int64*)((char*)((__int64)(self)) + 88) = (__int64)(v1004);
    *(__int64*)((char*)((__int64)(self)) + 96) = (__int64)(v1004);
    *(__int64*)((char*)((__int64)(self)) + 104) = (__int64)(v1004);
    *(__int64*)((char*)((__int64)(self)) + 112) = (__int64)(v1004);
    *(__int64*)((char*)((__int64)(self)) + 64) = (__int64)(v1002);
    *(int*)((char*)((__int64)(self)) + 120) = (int)((unsigned int)(v1004));
    *(__int64*)((char*)((__int64)(self)) + 124) = (__int64)((__int64)(-1));
    v1006 = (unsigned int)((int)32);
    __m128 scale = (__m128)((__m128)(hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_uint64));
    *(__m128*)((char*)((__int64)(self)) + 16) = _mm_sub_ps(*(__m128*)((char*)(v1002) + 32), *(__m128*)((char*)(v1002) + 16));
    *(__m128*)((char*)((__int64)(self))) = *(__m128*)((char*)(v1002) + 16);
    *(__m128*)((char*)((__int64)(self)) + 16) = _mm_mul_ps(scale, *(__m128*)((char*)((__int64)(self)) + 16));
    v1012 = (unsigned int)(v1006 - (unsigned int)*(int*)((char*)(v1002) + 52));
    *(__int64*)((char*)((__int64)(self)) + 152) = (__int64)(v1005);
    *(__int64*)((char*)((__int64)(self)) + 0xa0) = (__int64)((__int64)(queryContext));
    *(int*)((char*)((__int64)(self)) + 144) = (int)(v1012);
    *(__int64*)((char*)((__int64)(self)) + 168) = (__int64)((__int64)(query));
    *(__int64*)((char*)((__int64)(self)) + 176) = (__int64)((__int64)(targetShape));
    v1013 = (__int64)(*(__int64*)((char*)((__int64)(queryContext)) + 8));
    *(__int64*)((char*)((__int64)(self)) + 192) = (__int64)(v1003);
    *(__int64*)((char*)((__int64)(self)) + 184) = (__int64)(v1013);
    v1015 = (__int64)((__int64)(targetShapeFilterData));
    *(__int64*)((char*)((__int64)(self)) + 200) = (__int64)(v1015);
    v1016 = (__int64)((__int64)(collector));
    *(__int64*)((char*)((__int64)(self)) + 208) = (__int64)(v1016);
    unsigned int v1017;
    v1017 = (unsigned int)(*(int*)((char*)((__int64)(query)) + 80));
    *(int*)((char*)((__int64)(self)) + 216) = (int)(v1017);
    return (int)((int)(v1017));
}

// @f4 0x1415e8a50  Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpcompressedmeshshapeinternalsqueries.inl:516
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpCompressedMeshShapeInternals_ShapeCastQueryBase_initialize {
// src: PC_PDB_2019 0x1415e8a50
// target: ?initialize@ShapeCastQueryBase@hknpCompressedMeshShapeInternals@@QEAAXPEAUhknpCollisionQueryContext@@AEBUhknpShapeCastQuery@@AEBUhknpShapeQueryInfo@@AEBVhknpCompositeShape@@PEBUhknpCompressedMeshShapeTree@@AEBUhknpQueryFilterData@@2AEBVhkTransformf@@_NPEAVhknpCollisionQueryCollector@@8@Z
// unit: /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR
// source: Havok/Physics/Physics/Collide/Shape/Composite/Mesh/Compressed/hknpCompressedMeshShape.cpp
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
extern __declspec(align(16)) hkFloat32 hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_uint64[4];
template<class T0, class T1, int V2, int V3> struct hkcdStaticMeshTreeCommonConfig;
namespace hkcdStaticTree {
	template<class T0> struct DynamicStorage;
}
namespace hkcdStaticTree {
	template<class T0> class Tree;
}
template<class T0, class T1> struct hkcdStaticMeshTree;
class hkBitField;
class hkRefCountedProperties;
struct hkcdFourAabb;
struct hkcdSimdTree;
struct hkcdStaticMeshTreeBase;
namespace hkcdStaticTree {
	struct Codec3Axis;
}
namespace hkcdStaticTree {
	struct Codec3Axis4;
}
namespace hkcdStaticTree {
	struct Codec3Axis5;
}
namespace hkcdStaticTree {
	class DynamicStorage4;
}
namespace hkcdStaticTree {
	class DynamicStorage5;
}
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyQualityIdBaseDiscriminant;
struct hknpClosestPointsQuery;
class hknpCollisionFilter;
struct hknpCollisionQuery;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryContext;
class hknpCollisionQueryDispatcherBase;
class hknpCompositeShape;
class hknpCompressedMeshShape;
struct hknpCompressedMeshShapeData;
struct hknpCompressedMeshShapeInternals;
struct hknpCompressedMeshShapeTree;
struct hknpCompressedMeshShapeTreeDataRun;
struct hknpMaterialIdBaseDiscriminant;
struct hknpMotionIdBaseDiscriminant;
struct hknpShapeCastQuery;
struct hknpShapeKeyMask;
struct hknpShapeQueryInfo;
class hknpShapeTagCodec;
namespace hkcdStaticTree {
	struct Codec3Axis
	{
		unsigned char m_xyz[3];
	};
}
namespace hkcdStaticTree {
	struct Codec3Axis4 : public hkcdStaticTree::Codec3Axis
	{
		unsigned char m_data;
	};
}
namespace hkcdStaticTree {
	template<> struct DynamicStorage<hkcdStaticTree::Codec3Axis4>
	{
		hkArray<hkcdStaticTree::Codec3Axis4,hkContainerHeapAllocator> m_nodes;
	};
}
namespace hkcdStaticTree {
	class DynamicStorage4 : public hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis4>
	{
	public:
	};
}
namespace hkcdStaticTree {
	struct Codec3Axis5 : public hkcdStaticTree::Codec3Axis
	{
		unsigned char m_hiData;
		unsigned char m_loData;
	};
}
namespace hkcdStaticTree {
	template<> struct DynamicStorage<hkcdStaticTree::Codec3Axis5>
	{
		hkArray<hkcdStaticTree::Codec3Axis5,hkContainerHeapAllocator> m_nodes;
	};
}
namespace hkcdStaticTree {
	class DynamicStorage5 : public hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis5>
	{
	public:
	};
}
namespace hkcdStaticTree {
	template<> class Tree<hkcdStaticTree::DynamicStorage4> : public hkcdStaticTree::DynamicStorage4
	{
	public:
		hkAabb m_domain;
	};
}
namespace hkcdStaticTree {
	template<> class Tree<hkcdStaticTree::DynamicStorage5> : public hkcdStaticTree::DynamicStorage5
	{
	public:
		hkAabb m_domain;
	};
}
struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
	struct CodecParameters;
	struct Primitive;
	struct Section;
	template<class T0> struct PrimitiveDataRunBase
	{
		T0 m_value;
		unsigned char m_index;
		unsigned char m_count;
	};
	struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
	{
		struct DataRuns;
		struct Primitives;
		struct SharedVertices;
		struct SharedVertices
		{
			unsigned int m_data;
		};
		struct Primitives
		{
			unsigned int m_data;
		};
		struct DataRuns
		{
			unsigned int m_data;
		};
		float m_codecParms[6];
		unsigned int m_firstPackedVertex;
		hkcdStaticMeshTreeBase::Section::SharedVertices m_sharedVertices;
		hkcdStaticMeshTreeBase::Section::Primitives m_primitives;
		hkcdStaticMeshTreeBase::Section::DataRuns m_dataRuns;
		unsigned char m_numPackedVertices;
		unsigned char m_numSharedIndices;
		unsigned short m_leafIndex;
		unsigned char m_page;
		unsigned char m_flags;
		unsigned char m_layerData;
		unsigned char m_unusedData;
	};
	struct Primitive
	{
		unsigned char m_indices[4];
	};
	struct CodecParameters
	{
		hkVector4f m_origin;
		hkVector4f m_scale;
	};
	template<class T, int XBITS, int YBITS>
	struct VertexCODEC
	{
		static inline void setupParameters(const hkAabb& domain, CodecParameters& params)
		{
			hkVector4f invBitScales;
			invBitScales.m_quad = _mm_load_ps(hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_uint64);
			params.m_scale.setSub(domain.m_max, domain.m_min);
			// Q14: statement order and mul operand order for scale/origin emission
			params.m_origin = domain.m_min;
			invBitScales.mul(params.m_scale);
			params.m_scale = invBitScales;
		}
	};
	int m_numPrimitiveKeys;
	int m_bitsPerKey;
	unsigned int m_maxKeyValue;
	hkArray<hkcdStaticMeshTreeBase::Section,hkContainerHeapAllocator> m_sections;
	hkArray<hkcdStaticMeshTreeBase::Primitive,hkContainerHeapAllocator> m_primitives;
	hkArray<unsigned short,hkContainerHeapAllocator> m_sharedVerticesIndex;
};
template<> struct hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>
{
};
struct hknpCompressedMeshShapeTreeDataRun : public hkcdStaticMeshTreeBase::PrimitiveDataRunBase<hknpCompressedMeshShapeTreeDataRunData>
{
};
template<> struct hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun> : public hkcdStaticMeshTreeBase
{
	struct BaseUnaryQuery;
	struct Decoder;
	struct Decoder
	{
		hkcdStaticMeshTreeBase::CodecParameters m_sharedParms;
		hkcdStaticMeshTreeBase::CodecParameters m_packedParms;
		const hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun>* m_mesh;
		const hkcdStaticMeshTreeBase::Section* m_section;
		const hkcdStaticMeshTreeBase::Primitive* m_primitives;
		const unsigned int* m_packedVertices;
		const unsigned __int64* m_sharedVertices;
		const unsigned short* m_sharedVerticesIndex;
		const hknpCompressedMeshShapeTreeDataRun* m_primitiveDataRuns;
		int m_firstSharedIndex;
		int m_sectionIndex;
		int m_nodeSectionIndex;
		void initialize(const hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun>* mesh);
	};
	struct BaseUnaryQuery
	{
		hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun>::Decoder m_decoder;
	};
	hkArray<unsigned int,hkContainerHeapAllocator> m_packedVertices;
	hkArray<unsigned __int64,hkContainerHeapAllocator> m_sharedVertices;
	hkArray<hknpCompressedMeshShapeTreeDataRun,hkContainerHeapAllocator> m_primitiveDataRuns;
};
template<> struct hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> >
{
	hkArray<unsigned int,hkContainerHeapAllocator> m_words;
	int m_numBits;
};
template<> class hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >
{
public:
	hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > m_storage;
};
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >
{
public:
};
template<> class hknpSparseCompactMap<unsigned short>
{
public:
	unsigned int m_secondaryKeyMask;
	unsigned int m_sencondaryKeyBits;
	hkArray<unsigned short,hkContainerHeapAllocator> m_primaryKeyToIndex;
	hkArray<unsigned short,hkContainerHeapAllocator> m_valueAndSecondaryKeys;
};
class hknpCompositeShape : public hknpShape
{
public:
	hknpSparseCompactMap<unsigned short> m_edgeWeldingMap;
	unsigned int m_shapeTagCodecInfo;
};
class hknpCompressedMeshShape : public hknpCompositeShape
{
public:
	hknpCompressedMeshShapeData* m_data;
	hkBitField m_quadIsFlat;
	hkBitField m_triangleIsInterior;
	int m_numTriangles;
	int m_numConvexShapes;
};
struct hknpShapeKeyMask : public hkBaseObject
{
};
struct hknpCompressedMeshShapeInternals : public hknpCompressedMeshShape
{
	struct BaseUnaryQuery;
	struct KeyMask;
	struct ShapeCastQueryBase;
	struct BaseUnaryQuery : public hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun>::BaseUnaryQuery
	{
		int m_bitsShift;
		const hknpCompressedMeshShapeInternals::KeyMask* m_mask;
		void initialize(const hknpCompressedMeshShapeTree* mesh, const hknpCompressedMeshShapeInternals::KeyMask* mask);
	};
	struct ShapeCastQueryBase : public hknpCompressedMeshShapeInternals::BaseUnaryQuery
	{
		void initialize(hknpCollisionQueryContext * queryContext, hknpShapeCastQuery const & query, hknpShapeQueryInfo const & queryShapeInfo, hknpCompositeShape const & targetShape, hknpCompressedMeshShapeTree const * mesh, hknpQueryFilterData const & targetShapeFilterData, hknpShapeQueryInfo const & targetShapeInfo, hkTransformf const & queryToMesh, bool queryAndTargetSwapped, hknpCollisionQueryCollector * collector, hknpCollisionQueryCollector * startCollector);
		hkTransformf m_queryToMesh;
		hknpCollisionQueryContext* m_queryContext;
		const hknpShapeCastQuery* m_query;
		const hknpShapeQueryInfo* m_queryShapeInfo;
		const hknpQueryFilterData* m_targetShapeFilterData;
		const hknpShapeTagCodec* m_targetShapeTagCodec;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		const hknpCompositeShape* m_targetShape;
		bool m_queryAndTargetSwapped;
		hknpCollisionQueryCollector* m_collector;
		hknpCollisionQueryCollector* m_startCollector;
	};
	struct KeyMask : public hknpShapeKeyMask
	{
		const hknpCompressedMeshShape* m_shape;
		hkArray<unsigned int,hkContainerHeapAllocator> m_filter;
	};
};
struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun>
{
};
struct hknpCollisionQueryContext
{
	const hknpCollisionQueryDispatcherBase* m_dispatcher;
	const hknpShapeTagCodec* m_shapeTagCodec;
	hknpTriangleShape* m_queryTriangle;
	hknpTriangleShape* m_targetTriangle;
	unsigned int m_externallyAllocatedTriangles;
};
class hknpShapeTagCodec : public hkReferencedObject
{
public:
	enum Type {};
	hkEnum<hknpShapeTagCodec::Type,unsigned char> m_type;
};
struct hknpCollisionQuery
{
	hkPadSpu<hknpCollisionFilter *> m_filter;
	hknpQueryFilterData m_filterData;
	unsigned char m_levelOfDetail;
};
struct hknpShapeCastQuery : public hknpCollisionQuery
{
	hkPadSpu<hknpShape const *> m_shape;
	hkcdRay m_ray;
	hkPadSpu<float> m_accuracy;
	hkPadSpu<float> m_startTolerance;
	hkPadSpu<float> m_hitTolerance;
	hkPadSpu<hknpBody const *> m_body;
};
struct hknpMaterialIdBaseDiscriminant
{
};
struct hknpShapeQueryInfo
{
	hkPadSpu<hknpBody const *> m_body;
	hkPadSpu<hknpShape const *> m_rootShape;
	hkPadSpu<hknpShape const *> m_parentShape;
	hknpShapeKeyPath m_shapeKeyPath;
	hkPadSpu<hkTransformf const *> m_shapeToWorld;
	hkPadSpu<hknpShapeKeyMask const *> m_shapeKeyMask;
	hkPadSpu<float> m_shapeConvexRadius;
	hkPadSpu<unsigned int> m_shapeIsScaled;
	hkPadSpu<unsigned int> m_shapeScaleMode;
	hkVector4f m_shapeScale;
	hkVector4f m_shapeScaleOffset;
};
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
	int m_hints;
	hkSimdFloat32 m_earlyOutThreshold;
};
inline void hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun>::Decoder::initialize(const hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun>* mesh)
{
    m_mesh = mesh;
    m_section = 0;
    m_primitives = 0;
    m_packedVertices = 0;
    m_sharedVertices = 0;
    m_sharedVerticesIndex = 0;
    m_primitiveDataRuns = 0;
    m_firstSharedIndex = 0;
    m_sectionIndex = -1;
    m_nodeSectionIndex = -1;
    hkcdStaticMeshTreeBase::VertexCODEC<unsigned __int64, 21, 21>::setupParameters(mesh->m_domain, m_sharedParms);
}
inline void hknpCompressedMeshShapeInternals::BaseUnaryQuery::initialize(const hknpCompressedMeshShapeTree* mesh, const hknpCompressedMeshShapeInternals::KeyMask* mask)
{
    m_decoder.initialize(mesh);
    m_bitsShift = 32 - mesh->m_bitsPerKey;
    m_mask = mask;
}
void hknpCompressedMeshShapeInternals::ShapeCastQueryBase::initialize(hknpCollisionQueryContext * queryContext, hknpShapeCastQuery const & query, hknpShapeQueryInfo const & queryShapeInfo, hknpCompositeShape const & targetShape, hknpCompressedMeshShapeTree const * mesh, hknpQueryFilterData const & targetShapeFilterData, hknpShapeQueryInfo const & targetShapeInfo, hkTransformf const & queryToMesh, bool queryAndTargetSwapped, hknpCollisionQueryCollector * collector, hknpCollisionQueryCollector * startCollector)
{
    BaseUnaryQuery::initialize(mesh, static_cast<const hknpCompressedMeshShapeInternals::KeyMask*>((const hknpShapeKeyMask*)targetShapeInfo.m_shapeKeyMask));
    m_targetShapeInfo = &targetShapeInfo;
    m_targetShapeFilterData = &targetShapeFilterData;
    m_query = &query; m_targetShape = &targetShape; m_queryContext = queryContext; m_queryShapeInfo = &queryShapeInfo;
    m_targetShapeTagCodec = queryContext->m_shapeTagCodec;
    m_queryAndTargetSwapped = queryAndTargetSwapped;
    m_collector = collector;
    m_startCollector = startCollector;
    m_queryToMesh = queryToMesh;
}
}   // namespace ns_hknpCompressedMeshShapeInternals_ShapeCastQueryBase_initialize
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415e8cb0  Havok/geometry/internal/datastructures/staticmeshtree/hkcdStaticMeshTree.h:833
// Always true (a trivial override).
bool hkcdStaticMeshTree_CustomGeometryConverter_isKeyConvertionAllowed()
{
    return true;
}

// @f4 0x1415e8cc0  Havok/geometry/internal/datastructures/staticmeshtree/hkcdStaticMeshTree.inl:356
namespace ns_hkcdStaticMeshTree_Decoder_isPrimitiveTriangleOrQuad {
// One primitive of a compressed mesh: up to four vertex indices.  A triangle repeats its last index, a custom
// primitive repeats it twice, and the bytes DE AD DE AD mark an unused slot.
struct Primitive {
    enum Type { INVALID, TRIANGLE, QUAD, CUSTOM };

    Type getType() const
    {
        const int b = m_indices[1];
        const int c = m_indices[2];
        const int d = m_indices[3];
        if (d == c) {
            return c == b ? CUSTOM : TRIANGLE;
        }
        if (m_indices[0] == 0xDE && b == 0xAD && c == 0xDE && d == 0xAD) {
            return INVALID;
        }
        return QUAD;
    }

    uint8_t m_indices[4];
};

// The part of a compressed mesh that holds its primitives.
struct hkcdStaticMeshTree_Decoder {
    bool hkcdStaticMeshTree_Decoder_isPrimitiveTriangleOrQuad(int32_t index) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t m_mesh;
    uint64_t m_section;
    Primitive* m_primitives;
};

// Whether the primitive at the index is a triangle or a quad: the two types that follow INVALID.
bool hkcdStaticMeshTree_Decoder::hkcdStaticMeshTree_Decoder_isPrimitiveTriangleOrQuad(int32_t localIndex) const
{
    return static_cast<uint32_t>(m_primitives[localIndex].getType() - Primitive::TRIANGLE) <= 1;
}
}   // namespace ns_hkcdStaticMeshTree_Decoder_isPrimitiveTriangleOrQuad

// @f4 0x1415e8d30  Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpcompressedmeshshapeinternalsqueries.inl:52
namespace ns_hknpCompressedMeshShapeInternals_KeyMask_isShapeKeyEnabled {
class hkcdStaticMeshTreeBase {
public:
    bool getKeyFilter(const hkArray<hkUint32, hkContainerHeapAllocator>& filter, hkUint32 key) const;
};

struct hknpCompressedMeshShapeTree {
    unsigned char treeStoragePrefix[0x10];
    hkcdStaticMeshTreeBase m_meshTree;
};

class hknpShape : public hkReferencedObject {
public:
    unsigned char getNumShapeKeyBits() const { return m_numShapeKeyBits; }

private:
    unsigned short m_flags;
    unsigned char m_numShapeKeyBits;
};

class hknpCompositeShape : public hknpShape {};

class hknpCompressedMeshShape : public hknpCompositeShape {
public:
    unsigned char precedingTree[0x60 - sizeof(hknpCompositeShape)];
    const hknpCompressedMeshShapeTree* m_tree;
};


namespace hknpCompressedMeshShapeInternals {
struct KeyMask : hknpShapeKeyMask {
    bool isShapeKeyEnabled(hkUint32 key) const override;

    const hknpCompressedMeshShape* m_shape;
    hkArray<hkUint32, hkContainerHeapAllocator> m_filter;
};
}

// src: PC_PDB_2019 0x1415e8d30
bool hknpCompressedMeshShapeInternals::KeyMask::isShapeKeyEnabled(hkUint32 key) const
{
    const hknpCompressedMeshShapeTree* tree = m_shape->m_tree;
    const unsigned char shift = static_cast<unsigned char>(32 - m_shape->getNumShapeKeyBits());
    const hkUint32 index = (key >> shift) & ((1u << m_shape->getNumShapeKeyBits()) - 1);
    return tree->m_meshTree.getKeyFilter(m_filter, index);
}
}   // namespace ns_hknpCompressedMeshShapeInternals_KeyMask_isShapeKeyEnabled

// @f4 0x1415e8d70  Havok/common/base/math/vector/sse/hkssesimdreal.inl:236

unsigned int hkSimdFloat32_isSignBitSet(hkSimdFloat32 const* this_ptr)
{
    return _mm_movemask_ps(this_ptr->m_real);
}

// @f4 0x1415e8d80  Havok/physics/physics/collide/shape/composite/mesh/compressed/hknpCompressedMeshShape.inl:18
namespace ns_hknpCompressedMeshShape_isTriangleInterior {
// src: PC_PDB_2019 0x1415e8d80

class hknpCompressedMeshShape
{
public:
    char cPad0[0x80];
    unsigned int* m_triangleIsInterior_m_storage_m_words_m_data;         // 0x80
    char cPad1[8];
    unsigned int m_triangleIsInterior_m_storage_m_numBits;        // 0x90

    int IsSet(int aiIndex) const;
};

int hknpCompressedMeshShape::IsSet(int primitiveKey) const
{
    if (this->m_triangleIsInterior_m_storage_m_numBits != 0)
    {
        if (((this->m_triangleIsInterior_m_storage_m_words_m_data[primitiveKey >> 5] >> (primitiveKey & 0x1F)) & 1) != 0)
            return 1;
    }

    return 0;
}
}   // namespace ns_hknpCompressedMeshShape_isTriangleInterior

// @f4 0x1415e8dc0  Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpCompressedMeshShapeInternals.inl:286
// src: PC_PDB_2019 0x1415e8dc0
struct BitWords { unsigned int m_words[8]; };
struct Shape {
    char m_gap0[0x80];
    BitWords* m_data;
    char m_gap1[8];
    unsigned int m_triangleIsInterior_m_storage_m_numBits;
};

unsigned int isTriangleInterior(Shape const* shape, unsigned int primitiveKey)
{
    if (shape->m_triangleIsInterior_m_storage_m_numBits != 0)
    {
        unsigned int bit = primitiveKey & 0x1f;
        __int64 idx = (__int64)(int)primitiveKey >> 5;
        unsigned int w = shape->m_data->m_words[idx];
        w >>= bit;
        if (w & 1) return 1;
    }
    return 0;
}

// @f4 0x1415e8e00  Havok/physics/physics/collide/shape/composite/mesh/compressed/hknpCompressedMeshShape.inl:24
namespace ns_hknpCompressedMeshShape_isTrianglePartOfQuad {
// src: PC_PDB_2019 0x1415e8e00

class hknpCompressedMeshShape
{
public:
    char cPad0[0x68];
    unsigned int* m_quadIsFlat_m_storage_m_words_m_data;         // 0x68
    char cPad1[8];
    unsigned int m_quadIsFlat_m_storage_m_numBits;        // 0x78

    int IsSet(unsigned int auiIndex) const;
};

int hknpCompressedMeshShape::IsSet(unsigned int primitiveKey) const
{
    if (this->m_quadIsFlat_m_storage_m_numBits != 0)
    {
        int iBit = primitiveKey >> 1;

        if (((this->m_quadIsFlat_m_storage_m_words_m_data[iBit >> 5] >> (iBit & 0x1F)) & 1) != 0)
            return 1;
    }

    return 0;
}
}   // namespace ns_hknpCompressedMeshShape_isTrianglePartOfQuad

// @f4 0x1415e8e30  Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpCompressedMeshShapeInternals.inl:256
namespace ns_hknpCompressedMeshShapeInternals_isTrianglePartOfQuad {
class hkBitField {
public:
    int get(int index) const { return (m_words.m_data[index >> 5] >> (index & 0x1f)) & 1; }
    struct { uint32_t* m_data; int m_size; int m_capacityAndFlags; } m_words;   // 00
    int m_numBits;                                                             // 10
};
class hknpCompressedMeshShape {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t m_userData;
    uint64_t m_properties;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t m_edgeWeldingMap_m_primaryKeyToIndex_m_data;
    uint64_t unk40;
    uint64_t m_edgeWeldingMap_m_valueAndSecondaryKeys_m_data;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t m_data;
    hkBitField m_quadIsFlat;   // 68
};
namespace hknpCompressedMeshShapeInternals {
    unsigned isTrianglePartOfQuad(const hknpCompressedMeshShape* shape, unsigned key);
}

// src: PC_PDB_2019 0x1415e8e30
unsigned hknpCompressedMeshShapeInternals::isTrianglePartOfQuad(const hknpCompressedMeshShape* shape, unsigned primitiveKey) {
    if (shape->m_quadIsFlat.m_numBits != 0 && shape->m_quadIsFlat.get(primitiveKey >> 1))
        return 1;
    return 0;
}
}   // namespace ns_hknpCompressedMeshShapeInternals_isTrianglePartOfQuad

// @f4 0x1415e8e60  Havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtreebuildtypes.inl:67
namespace ns_hkcdStaticMeshTree_BuildGeometryProvider_isValid {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class BuildGeometryProvider
{
public:
    int isValid(int index) const;

    unsigned char unknown000[0x20];
    uint32_t* m_validTriangles_m_storage_m_words_m_data;
};

int BuildGeometryProvider::isValid(int ti) const
{
    return (m_validTriangles_m_storage_m_words_m_data[ti >> 5] >> (ti & 31)) & 1;
}
}   // namespace ns_hkcdStaticMeshTree_BuildGeometryProvider_isValid

// @f4 0x1415e8e80  Havok/geometry/internal/datastructures/staticmeshtree/hkcdStaticMeshTree.h:209
namespace ns_hkcdStaticMeshTreeBase_Edge_isValid {
struct Edge;

struct Edge
{
    int m0; // +0x0
    bool isValid();
};


bool Edge::isValid()
{
    return ((m0 & 0xc0000000) != 0xc0000000);
}
}   // namespace ns_hkcdStaticMeshTreeBase_Edge_isValid

// @f4 0x1415e8ea0  Havok/geometry/internal/datastructures/staticmeshtree/hkcdStaticMeshTree.inl:614
namespace ns_hkcdStaticMeshTree_Iterator_isValid {
struct hkcdStaticMeshTree_Iterator;
struct hkBool;

struct hkcdStaticMeshTree_Iterator
{
    uint8_t pad0[0x9c];
    unsigned char m_valid; // +0x9c
};

struct hkBool
{
    unsigned char m_bool; // +0x0
};


hkBool* hkcdStaticMeshTree_Iterator_isValid(hkcdStaticMeshTree_Iterator* apArg1, hkBool* apArg2)
{
    apArg2->m_bool = apArg1->m_valid;
    return apArg2;
}
}   // namespace ns_hkcdStaticMeshTree_Iterator_isValid

// @f4 0x1415e8eb0  Havok/common/geometryutilities/misc/hkGeometryUtils.h:54
// A query that always answers "nothing went wrong".
// src: PC_PDB_2019 0x1415e8eb0
extern "C" bool hkGeometryUtils_IVertices_isWeldingAllowed()
{
    return true;
}

// @f4 0x1415e8ec0  Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpcompressedmeshshapeinternalsqueries.inl:41
// addr: 0x1415e8ec0
// src: Fallout 4 PC compressed mesh data layout

// The key mask object holds a pointer to its data at offset 8. The data byte at
// offset 0x12 is the number of bits used by the key part; the remaining high
// bits of the key select the mask part.
int hknpCompressedMeshShapeInternals_KeyMask_keyToIndex(const unsigned char* self, unsigned int key)
{
    const unsigned char* data = *reinterpret_cast<const unsigned char* const*>(self + 8);
    const unsigned char shift = static_cast<unsigned char>(32u - data[0x12]);
    return static_cast<int>((key >> shift) & ((1u << data[0x12]) - 1u));
}

// @f4 0x1415e8ee0  Havok/geometry/internal/datastructures/staticmeshtree/hkcdStaticMeshTree.h:865
namespace ns_hkcdStaticMeshTree_BaseUnaryQuery_leaveSubTree {
namespace hkcdStaticMeshTreeBase { struct Section; }
struct hknpCompressedMeshShapeTree;

namespace hknpCompressedMeshShapeInternals {
struct ShapeCastQueryBase
{
    void leaveSubTree(const hkcdStaticMeshTreeBase::Section& from, const hknpCompressedMeshShapeTree& to) const;
};

// src: PC_PDB_2019 0x1415e8ee0
void ShapeCastQueryBase::leaveSubTree(const hkcdStaticMeshTreeBase::Section& section, const hknpCompressedMeshShapeTree& mesh) const
{
}
}
}   // namespace ns_hkcdStaticMeshTree_BaseUnaryQuery_leaveSubTree

// @f4 0x1415e8ef0  Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpcompressedmeshshapeinternalsqueries.inl:257
namespace ns_hknpCompressedMeshShapeInternals_RayCastQueryBase_leaveSubTree {
namespace hkcdStaticMeshTreeBase { struct Section; }
struct hknpCompressedMeshShapeTree;
struct hkcdRay;

namespace hknpCompressedMeshShapeInternals {
struct RayCastQueryBase
{
    void leaveSubTree(const hkcdStaticMeshTreeBase::Section& from, const hknpCompressedMeshShapeTree& to, const hkcdRay& ray) const;
};

// src: PC_PDB_2019 0x1415e8ef0
void RayCastQueryBase::leaveSubTree(const hkcdStaticMeshTreeBase::Section& from, const hknpCompressedMeshShapeTree& to, const hkcdRay& ray) const
{
}
}
}   // namespace ns_hknpCompressedMeshShapeInternals_RayCastQueryBase_leaveSubTree

// @f4 0x1415e8f00  Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpcompressedmeshshapeinternalsqueries.inl:542
// Closing a binary-query section leaves the shared subtree state alone.
// src: PC_PDB_2019 0x1415e8f00
extern "C" void hknpCompressedMeshShapeInternals_ShapeCastQueryBase_leaveSubTree()
{
}

// @f4 0x1415e8f10  Havok/geometry/internal/datastructures/staticmeshtree/hkcdStaticMeshTree.h:878
struct MeshTreeSection;
struct MeshTreeBinaryQuery
{
    void hkcdStaticMeshTree_BaseBinaryQuery_leaveSubTrees(const MeshTreeSection& sectionA, const void* meshA, const MeshTreeSection& sectionB, const void* meshB) const;
};

void MeshTreeBinaryQuery::hkcdStaticMeshTree_BaseBinaryQuery_leaveSubTrees(const MeshTreeSection&, const void*, const MeshTreeSection&, const void*) const
{
}

// @f4 0x1415e8f20  Havok/geometry/internal/datastructures/staticmeshtree/hkcdStaticMeshTree.h:88
namespace ns_hkcdStaticMeshTreeBase_CodecParameters_load {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct CodecParameters
{
    __m128 m_origin;
    __m128 m_scale;
    void load(const float* const source);
};

void CodecParameters::load(const float* const data)
{
    m_origin = _mm_loadu_ps(data);
    __m128 lo = _mm_castpd_ps(_mm_load_sd((const double*)(data + 3)));
    __m128 hi = _mm_load_ss(data + 5);
    m_scale = _mm_movelh_ps(lo, hi);
    _mm_store_si128((__m128i*)&m_scale, _mm_srli_si128(_mm_slli_si128(_mm_castps_si128(m_scale), 4), 4));
}
}   // namespace ns_hkcdStaticMeshTreeBase_CodecParameters_load

// @f4 0x1415e9390  Havok/common/base/container/array/hkarray.h:344
namespace ns_hkArray_unsigned_char_hkContainerHeapAllocator_optimizeCapacity {
inline unsigned int hkNextPowerOf2(unsigned int n)
{
    --n;
    n |= n >> 16;
    n |= n >> 8;
    n |= n >> 4;
    n |= n >> 2;
    n |= n >> 1;
    return n + 1;
}
extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reduce(void* lock, void* array, uint32_t growBy, uint32_t frontCount, uint32_t newCapacity);

struct hkArray_unsigned_char {
    void* m_data;
    uint32_t m_size;
    uint32_t m_capacityAndFlags;
};

void hkArray_unsigned_char_hkContainerHeapAllocator_optimizeCapacity(hkArray_unsigned_char* array, uint32_t numFreeElemsLeft, uint32_t shrinkExact)
{
    uint32_t newCapacity;
    if (shrinkExact != 0) {
        newCapacity = numFreeElemsLeft + array->m_size;
    } else {
        newCapacity = hkNextPowerOf2(numFreeElemsLeft + array->m_size);
    }

    if ((int32_t)newCapacity < (int32_t)(array->m_capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil_reduce(&hkContainerHeapAllocator_s_alloc, array, 1, 0, newCapacity);
    }
}
}   // namespace ns_hkArray_unsigned_char_hkContainerHeapAllocator_optimizeCapacity

// @f4 0x1415e9400  Havok/common/base/container/array/hkarray.h:344
namespace ns_hkArray_unsigned_short_hkContainerHeapAllocator_optimizeCapacity {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

struct hkArrayUtil
{
    static void _reduce(hkMemoryAllocator& alloc, void* array, int sizeElem, char* backup, int newCapacity);
};

template <class T, class A>
class hkArray
{
public:
    void optimizeCapacity(int numFreeElemsLeft, unsigned int shrinkExact);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

static inline int hkNextPowerOf2(unsigned int v)
{
    v |= v >> 16;
    v |= v >> 8;
    v |= v >> 4;
    v |= v >> 2;
    v |= v >> 1;
    return v + 1;
}

// src: PC_PDB_2019 0x1415e9400
template <>
void hkArray<unsigned short, hkContainerHeapAllocator>::optimizeCapacity(int numFreeElemsLeft, unsigned int shrinkExact)
{
    int newCapacity;
    if (shrinkExact)
        newCapacity = m_size + numFreeElemsLeft;
    else
        newCapacity = hkNextPowerOf2(m_size + numFreeElemsLeft - 1);
    if (newCapacity < (m_capacityAndFlags & 0x3FFFFFFF))
        hkArrayUtil::_reduce(hkContainerHeapAllocator::get(), this, sizeof(unsigned short), 0, newCapacity);
}
}   // namespace ns_hkArray_unsigned_short_hkContainerHeapAllocator_optimizeCapacity

// @f4 0x1415e9470  Havok/common/base/container/array/hkarray.h:344
namespace ns_hkArray_unsigned_int_hkContainerHeapAllocator_optimizeCapacity {
extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reduce(void* lock, void* array, uint32_t itemSize, uint32_t unused, uint32_t minCount);

struct hkArray_unsigned_int
{
    void* m_data;
    uint32_t m_size;
    uint32_t m_capacityAndFlags;
};

void hkArray_unsigned_int_hkContainerHeapAllocator_optimizeCapacity(hkArray_unsigned_int* array, uint32_t numFreeElemsLeft, uint32_t shrinkExact)
{
    uint32_t required;
    if (shrinkExact != 0)
    {
        required = numFreeElemsLeft + array->m_size;
    }
    else
    {
        uint32_t v = numFreeElemsLeft - 1 + array->m_size;
        v |= v >> 16;
        v |= v >> 8;
        v |= v >> 4;
        v |= v >> 2;
        v |= v >> 1;
        required = v + 1;
    }

    uint32_t capacity = array->m_capacityAndFlags & 0x3fffffff;
    if ((int32_t)required < (int32_t)capacity)
    {
        hkArrayUtil_reduce(&hkContainerHeapAllocator_s_alloc, array, 4, 0, required);
    }
}
}   // namespace ns_hkArray_unsigned_int_hkContainerHeapAllocator_optimizeCapacity

// @f4 0x1415e94e0  Havok/common/base/container/array/hkarray.h:344
namespace ns_hkArray_optimizeCapacity_Codec3Axis4 {
extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reduce(void* lock, void* array, uint32_t itemSize, uint32_t unused, uint32_t minCount);

struct hkArray_hkcdStaticTree_Codec3Axis4
{
    void* m_data;
    uint32_t m_size;
    uint32_t m_capacityAndFlags;
};

void hkArray_optimizeCapacity_hkcdStaticTree(hkArray_hkcdStaticTree_Codec3Axis4* array, uint32_t numFreeElemsLeft, uint32_t shrinkExact)
{
    uint32_t required;
    if (shrinkExact != 0)
    {
        required = numFreeElemsLeft + array->m_size;
    }
    else
    {
        uint32_t v = numFreeElemsLeft - 1 + array->m_size;
        v |= v >> 16;
        v |= v >> 8;
        v |= v >> 4;
        v |= v >> 2;
        v |= v >> 1;
        required = v + 1;
    }

    uint32_t capacity = array->m_capacityAndFlags & 0x3fffffff;
    if ((int32_t)required < (int32_t)capacity)
    {
        hkArrayUtil_reduce(&hkContainerHeapAllocator_s_alloc, array, 4, 0, required);
    }
}
}   // namespace ns_hkArray_optimizeCapacity_Codec3Axis4

// @f4 0x1415e9550  Havok/common/base/container/array/hkarray.h:344
namespace ns_hkArray_optimizeCapacity_Codec3Axis5 {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;


class hkArrayUtil
{
public:
    static void _reduce(hkMemoryAllocator& allocator, void* array, int elementSize, char* destructor, int newCapacity);
};

namespace hkcdStaticTree
{
    struct Codec3Axis5
    {
        unsigned char m_data[5];
    };
}


template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    void optimizeCapacity(int numFreeElemsLeft, unsigned int shrinkExact);
};

// src: PC_PDB_2019 0x1415e9550
template <>
void hkArray<hkcdStaticTree::Codec3Axis5, hkContainerHeapAllocator>::optimizeCapacity(int numFreeElemsLeft, unsigned int shrinkExact)
{
    int newCapacity;
    if (shrinkExact)
    {
        newCapacity = m_size + numFreeElemsLeft;
    }
    else
    {
        unsigned int n = m_size + numFreeElemsLeft - 1;
        n |= n >> 16;
        n |= n >> 8;
        n |= n >> 4;
        n |= n >> 2;
        n |= n >> 1;
        newCapacity = n + 1;
    }
    if (newCapacity < (m_capacityAndFlags & 0x3fffffff))
    {
        hkArrayUtil::_reduce(hkContainerHeapAllocator_s_alloc, this, sizeof(hkcdStaticTree::Codec3Axis5), 0, newCapacity);
    }
}
}   // namespace ns_hkArray_optimizeCapacity_Codec3Axis5

// @f4 0x1415e95c0  Havok/common/base/container/array/hkarray.h:344
namespace ns_hkArray_optimizeCapacity_Primitive {
extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reduce(void* lock, void* array, uint32_t itemSize, uint32_t unused, uint32_t minCount);

struct hkArray_hkcdStaticMeshTreeBase_Primitive
{
    void* m_data;
    uint32_t m_size;
    uint32_t m_capacityAndFlags;
};

void hkArray_optimizeCapacity_Primitive(hkArray_hkcdStaticMeshTreeBase_Primitive* array, uint32_t numFreeElemsLeft, uint32_t shrinkExact)
{
    uint32_t required;
    if (shrinkExact != 0)
    {
        required = numFreeElemsLeft + array->m_size;
    }
    else
    {
        uint32_t v = numFreeElemsLeft - 1 + array->m_size;
        v |= v >> 16;
        v |= v >> 8;
        v |= v >> 4;
        v |= v >> 2;
        v |= v >> 1;
        required = v + 1;
    }

    uint32_t capacity = array->m_capacityAndFlags & 0x3fffffff;
    if ((int32_t)required < (int32_t)capacity)
    {
        hkArrayUtil_reduce(&hkContainerHeapAllocator_s_alloc, array, 4, 0, required);
    }
}
}   // namespace ns_hkArray_optimizeCapacity_Primitive

// @f4 0x1415e9630  Havok/common/base/container/array/hkarray.h:344
namespace ns_hkArray_optimizeCapacity_Connectivity {
inline unsigned int hkNextPowerOf2(unsigned int n)
{
    --n;
    n |= n >> 16;
    n |= n >> 8;
    n |= n >> 4;
    n |= n >> 2;
    n |= n >> 1;
    return n + 1;
}
extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reduce(void* lock, void* owner, uint32_t itemSize, uint32_t unused, uint32_t newCapacity);

struct hkArray_hkcdStaticMeshTreeBase_Connectivity_SectionHeader
{
    void* m_data;
    uint32_t m_size;
    uint32_t m_capacityAndFlags;
};

void hkArray_optimizeCapacity_Connectivity(hkArray_hkcdStaticMeshTreeBase_Connectivity_SectionHeader* table, uint32_t numFreeElemsLeft, uint32_t shrinkExact)
{
    uint32_t newCapacity;
    if (shrinkExact)
    {
        newCapacity = numFreeElemsLeft + table->m_size;
    }
    else
    {
        newCapacity = hkNextPowerOf2(numFreeElemsLeft + table->m_size);
    }

    if ((int32_t)newCapacity < (int32_t)(table->m_capacityAndFlags & 0x3fffffff))
    {
        hkArrayUtil_reduce(&hkContainerHeapAllocator_s_alloc, table, 8, 0, newCapacity);
    }
}
}   // namespace ns_hkArray_optimizeCapacity_Connectivity

// @f4 0x1415e96a0  Havok/common/base/container/array/hkarray.h:344
namespace ns_hkArray_optimizeCapacity_hknpCompressedMeshShapeTreeDataRun {
inline unsigned int hkNextPowerOf2(unsigned int n)
{
    --n;
    n |= n >> 16;
    n |= n >> 8;
    n |= n >> 4;
    n |= n >> 2;
    n |= n >> 1;
    return n + 1;
}
extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reduce(void* lock, void* array, uint32_t itemSize, uint32_t unused, uint32_t minCount);

struct hkArray_hknpCompressedMeshShapeTreeDataRun
{
    void* m_data;
    uint32_t m_size;
    uint32_t m_capacityAndFlags;
};

void hkArray_optimizeCapacity_hknpCompressedMeshShapeTreeDataRun(hkArray_hknpCompressedMeshShapeTreeDataRun* array, uint32_t numFreeElemsLeft, uint32_t shrinkExact)
{
    uint32_t required;
    if (shrinkExact != 0)
    {
        required = numFreeElemsLeft + array->m_size;
    }
    else
    {
        required = hkNextPowerOf2(numFreeElemsLeft + array->m_size);
    }

    uint32_t capacity = array->m_capacityAndFlags & 0x3fffffff;
    if ((int32_t)required < (int32_t)capacity)
    {
        hkArrayUtil_reduce(&hkContainerHeapAllocator_s_alloc, array, 4, 0, required);
    }
}
}   // namespace ns_hkArray_optimizeCapacity_hknpCompressedMeshShapeTreeDataRun

// @f4 0x1415e9710  Havok/common/base/container/array/hkarray.h:344
namespace ns_hkArray_unsigned_int64_hkContainerHeapAllocator_optimizeCapacity {
// src: PC_PDB_2019 0x1415e9710

class MemoryAllocator {
public:
    char m_pad[8];
};

extern MemoryAllocator hkContainerHeapAllocator_s_alloc;
extern void hkArrayUtil_reduce(MemoryAllocator& allocator, void* array, int elementSize, char* context,
    int newCapacity);

class hkArray_unsigned___int64 {
public:
    unsigned long long* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArray_unsigned_int64_hkContainerHeapAllocator_optimizeCapacity(hkArray_unsigned___int64* self, int numFreeElemsLeft, unsigned int shrinkExact) {
    int newCapacity;
    if (shrinkExact) {
        newCapacity = numFreeElemsLeft + self->m_size;
    } else {
        unsigned int value = static_cast<unsigned int>(numFreeElemsLeft - 1 + self->m_size);
        value |= value >> 16;
        value |= value >> 8;
        value |= value >> 4;
        value |= value >> 2;
        value |= value >> 1;
        newCapacity = static_cast<int>(value + 1);
    }
    if (newCapacity < (self->m_capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil_reduce(hkContainerHeapAllocator_s_alloc, self, static_cast<int>(sizeof(unsigned long long)), 0,
            newCapacity);
    }
}
}   // namespace ns_hkArray_unsigned_int64_hkContainerHeapAllocator_optimizeCapacity

// @f4 0x1415e98b0  Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpCompressedMeshShapeInternals.h:227
namespace ns_hknpCompressedMeshShapeInternals_BaseUnaryQuery_prepareSimdTreeLeaf {
namespace hkcdStaticTree {
struct Codec3Axis4 {
  unsigned char m_bounds[3], m_data;
};
struct Codec3Axis5;
template <class Codec> struct DynamicStorage {
  hkArray<Codec> m_nodes;
};
class DynamicStorage5 : public DynamicStorage<Codec3Axis5> {};
class DynamicStorage4 : public DynamicStorage<Codec3Axis4> {};
template <class Storage> class Tree : public Storage {
public:
  hkAabb m_domain;
  void getNodeAabb(int node, hkAabb &aabb) const;
  int findLeafByValue(int value) const {
    for (int i = 0; i < this->m_nodes.getSize(); ++i) {
      unsigned char data = this->m_nodes[i].m_data;
      if (!(data & 1) && value == int(data >> 1))
        return i;
    }
    return -1;
  }
};
} // namespace hkcdStaticTree

struct hkcdStaticMeshTreeBase
    : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5> {
  struct CodecParameters {
    hkVector4f m_origin, m_scale;
    void load(const float *p) {
      m_origin.load<4, HK_IO_NATIVE_ALIGNED>(p);
      m_scale.load<3, HK_IO_NATIVE_ALIGNED>(p + 3);
      m_scale.zeroComponent<3>();
    }
  };
  struct Primitive {
    enum Type { INVALID, TRIANGLE, QUAD, CUSTOM };
    unsigned char m_indices[4];
    Type getType() const {
      const int d = m_indices[3], c = m_indices[2], b = m_indices[1];
      if (d == c) {
        if (c == b)
          return CUSTOM;
        return TRIANGLE;
      }
      if (m_indices[0] == 0xde && b == 0xad && c == 0xde && d == b)
        return INVALID;
      return QUAD;
    }
  };
  struct Section : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4> {
    float m_codecParms[6];
    unsigned m_firstPackedVertex;
    struct SharedVertices {
      unsigned m_data;
    } m_sharedVertices;
    struct Primitives {
      unsigned m_data;
    } m_primitives;
    struct DataRuns {
      unsigned m_data;
    } m_dataRuns;
    unsigned char m_numPackedVertices, m_numSharedIndices;
    unsigned short m_leafIndex;
    unsigned char m_page, m_flags, m_layerData, m_unusedData;
  };
  int m_numPrimitiveKeys, m_bitsPerKey;
  unsigned m_maxKeyValue;
  hkArray<Section> m_sections;
  hkArray<Primitive> m_primitives;
  hkArray<unsigned short> m_sharedVerticesIndex;
};

struct hknpCompressedMeshShapeTree : hkcdStaticMeshTreeBase {
  hkArray<unsigned> m_packedVertices;
  hkArray<hkUint64> m_sharedVertices;
  hkArray<unsigned> m_primitiveDataRuns;
};

namespace hknpCompressedMeshShapeInternals {
struct Decoder {
  hkcdStaticMeshTreeBase::CodecParameters m_sharedParms, m_packedParms;
  const hknpCompressedMeshShapeTree *m_mesh;
  const hkcdStaticMeshTreeBase::Section *m_section;
  const hkcdStaticMeshTreeBase::Primitive *m_primitives;
  const unsigned *m_packedVertices;
  const hkUint64 *m_sharedVertices;
  const unsigned short *m_sharedVerticesIndex;
  const unsigned *m_primitiveDataRuns;
  int m_firstSharedIndex, m_sectionIndex, m_nodeSectionIndex;
  __forceinline void getPrimitiveAabb(int primitiveIndex, hkAabb &aabb) const {
    if (m_primitives[primitiveIndex].getType() ==
        hkcdStaticMeshTreeBase::Primitive::CUSTOM)
      m_section->getNodeAabb(m_primitives[primitiveIndex].m_indices[1], aabb);
    else
      m_section->getNodeAabb(m_section->findLeafByValue(primitiveIndex), aabb);
  }
  __forceinline void setSection(unsigned index) {
    if (index == m_sectionIndex && m_nodeSectionIndex == index)
      return;
    m_section = m_mesh->m_sections.begin() + index;
    m_sectionIndex = m_nodeSectionIndex = index;
    m_packedVertices =
        m_mesh->m_packedVertices.begin() + m_section->m_firstPackedVertex;
    m_sharedVertices =
        m_mesh->m_sharedVertices.begin() + (m_section->m_page << 16);
    m_sharedVerticesIndex = m_mesh->m_sharedVerticesIndex.begin() +
                            (hkUlong(m_section->m_sharedVertices.m_data) >> 8);
    m_primitiveDataRuns = m_mesh->m_primitiveDataRuns.begin() +
                          (hkUlong(m_section->m_dataRuns.m_data) >> 8);
    m_firstSharedIndex = m_section->m_sharedVertices.m_data & 255;
    m_primitives = m_mesh->m_primitives.begin() +
                   (hkUlong(m_section->m_primitives.m_data) >> 8);
    const float *parms = m_section->m_codecParms;
    m_packedParms.load(parms);
    m_sharedVerticesIndex =
        m_sharedVerticesIndex - int(m_section->m_sharedVertices.m_data & 255);
  }
};
struct BaseUnaryQuery {
  Decoder m_decoder;
  int prepareSimdTreeLeaf(unsigned key, hkAabb *aabb);
};

// src: PC_PDB_2019 0x1415e98b0
int BaseUnaryQuery::prepareSimdTreeLeaf(unsigned key, hkAabb *leafAabb) {
  const int primitiveIndex = (key >> 1) & 127;
  m_decoder.setSection(key >> 8);
  if (leafAabb) {
    const hkcdStaticMeshTreeBase::Primitive &primitive =
        m_decoder.m_primitives[primitiveIndex];
    if (primitive.getType() == hkcdStaticMeshTreeBase::Primitive::CUSTOM) {
      m_decoder.getPrimitiveAabb(primitiveIndex, *leafAabb);
    } else {
      leafAabb->setEmpty();
    }
  }
  return primitiveIndex;
}
} // namespace hknpCompressedMeshShapeInternals
}   // namespace ns_hknpCompressedMeshShapeInternals_BaseUnaryQuery_prepareSimdTreeLeaf

// @f4 0x1415ea750  Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpcompressedmeshshapeinternalsqueries.inl:127
namespace ns_hknpCompressedMeshShapeInternals_AabbOverlaps_processLeaf_hknpCollisionQueryCollector_int {
// hknpShapeKeyPath: masks of the bits already used, by path length
extern "C" const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

class hknpBody;

class hknpShape : public hkReferencedObject
{
public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
    void* m_mutationSignals;
};

class hknpShapeKeyMask : public hkReferencedObject
{
public:
    virtual bool isShapeKeyEnabled(hkUint32 key) const = 0;
};

struct hknpShapeKeyPath
{
    __forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    __forceinline void appendSubKey(hkUint32 subKey, int numSubKeyBits)
    {
        m_key = makeKey(subKey, numSubKeyBits);
        m_size += numSubKeyBits;
    }

    __forceinline hkUint32 makeKey(hkUint32 subKey, int numSubKeyBits) const
    {
        return (((subKey + 1) << (sizeof(hkUint32) * 8 - (m_size + numSubKeyBits))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    __forceinline hkUint32 getKey() const { return m_key; }

    hkUint32 m_key;
    int m_size;
};


struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId.m_value = 0xffff; }

    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};


struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQueryType
{
    enum Enum
    {
        RAY_CAST,
        GET_CLOSEST_POINTS,
        SHAPE_CAST,
        POINT_QUERY,
        UNDEFINED4,
        QUERY_AABB
    };
};

typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;

class hknpBody
{
public:
    hkUint8 m_pad0[0x60];
    hknpBodyId m_id;
};

__forceinline hknpBodyId getBodyIdOrInvalid(const hknpBody* body)
{
    return body ? body->m_id : hknpBodyId::invalid();
}

class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        hkPadSpu<const hknpBody*> m_body;
        hkPadSpu<const hknpShape*> m_rootShape;
        hkPadSpu<const hknpShape*> m_parentShape;
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<const hknpShape*> m_shape;
    };

    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
        const FilterInput& shapeInputA, const FilterInput& shapeInputB) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpBody* bodyA,
        const hknpBody* bodyB) const = 0;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
        const hknpShape* rootShape, const hknpShape* parentShape, hkUint32 shapeKey, const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const = 0;
    virtual void decode(hkUint16 shapeTag, const void* context, hkUint32* collisionFilterInfo, hknpMaterialId* materialId,
        hkUint64* userData) const = 0;
};

class hknpCollisionQueryDispatcherBase;


struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpAabbQuery : hknpCollisionQuery
{
    hkAabb m_aabb;
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkUint32 m_shapeKey;
        hkUint32 m_shapeCollisionFilterInfo;
        hkUint64 m_shapeUserData;
    };

    __forceinline hknpCollisionResult()
    {
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e38f;
        m_queryBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_queryBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_hitBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
        m_queryType = ::hknpCollisionQueryType::UNDEFINED;
        m_hitResult = 0;
    }

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    int m_queryType;
    int m_hitResult;
};

class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();
    virtual void vf01();
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
};

class hkBitField
{
public:
    __forceinline int getSize() const { return m_numBits; }
    __forceinline int get(int index) const { return (m_words[index >> 5] >> (index & 0x1f)) & 1; }

    hkUint32* m_words;
    int m_storage_m_words_m_size;
    int m_storage_m_words_m_capacityAndFlags;
    int m_numBits;
};

class hknpCompositeShape : public hknpShape
{
public:
    hkUint32 m_shapeTagCodecInfo;
    hkUint32 m_numPrimitiveKeyBits;
};

class hknpCompressedMeshShape : public hknpCompositeShape
{
public:
    hkUint8 m_pad38[0x30];
    hkBitField m_quadIsFlat;
};

namespace hkcdStaticTree
{
class DynamicStorage4
{
public:
    void* m_nodes;
    int m_nodesSize;
    int m_nodesCapacityAndFlags;
};

class DynamicStorage5
{
public:
    void* m_nodes;
    int m_nodesSize;
    int m_nodesCapacityAndFlags;
};

template <typename STORAGE>
class Tree : public STORAGE
{
public:
    hkAabb m_domain;
};
}

namespace hkcdSimdTree
{
struct LeafCollector
{
    hkUint8 m_pad0[0x10];
};
}

struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
    struct Primitive
    {
        enum Type
        {
            INVALID,
            TRIANGLE,
            QUAD,
            CUSTOM
        };

        __forceinline Type getType() const
        {
            const int d = m_indices[3];
            const int c = m_indices[2];
            const int b = m_indices[1];
            const int a = m_indices[0];
            if (d == c)
            {
                if (c == b)
                {
                    return CUSTOM;
                }
                return TRIANGLE;
            }
            if (a == 0xde && b == 0xad && c == 0xde && d == 0xad)
            {
                return INVALID;
            }
            return QUAD;
        }

        hkUint8 m_indices[4];
    };

    struct DataRun
    {
        hkUint16 m_value;
        hkUint8 m_index;
        hkUint8 m_count;
    };

    struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
    {
        hkReal m_codecParms[6];
        hkUint32 m_firstPackedVertex;
        hkUint32 m_sharedVertices;
        hkUint32 m_primitives;
        hkUint32 m_dataRuns;
        hkUint8 m_numPackedVertices;
        hkUint8 m_numSharedIndices;
        hkUint16 m_leafIndex;
        hkUint8 m_page;
        hkUint8 m_flags;
        hkUint8 m_layerData;
        hkUint8 m_unusedData;
    };

    int m_numPrimitiveKeys;
    int m_bitsPerKey;
    hkUint32 m_maxKeyValue;
};

struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTreeBase
{
};

namespace hknpCompressedMeshShapeInternals
{
struct BaseUnaryQuery
{
    __forceinline hkcdStaticMeshTreeBase::Primitive::Type getPrimitiveType(int primitiveIndex) const
    {
        return m_primitives[primitiveIndex].getType();
    }

    __forceinline hkUint32 getPrimitiveKey(int primitiveIndex) const
    {
        return (m_sectionIndex << 8) | (primitiveIndex << 1);
    }

    __forceinline const hkcdStaticMeshTreeBase::DataRun* getPrimitiveData(int primitiveIndex) const
    {
        const hkcdStaticMeshTreeBase::DataRun* runs = m_dataRuns;
        const hkcdStaticMeshTreeBase::DataRun* result = 0;
        int lo = 0;
        int hi = int(m_section->m_dataRuns & 0xff) - 1;
        int numRuns = hi - lo + 1;
        while (numRuns > 4)
        {
            const int mid = (lo + hi) >> 1;
            const int delta = primitiveIndex - runs[mid].m_index;
            if (delta >= 0)
            {
                if (delta < runs[mid].m_count)
                {
                    return &runs[mid];
                }
                lo = mid + 1;
            }
            else
            {
                hi = mid;
            }
            numRuns = hi - lo + 1;
        }
        const hkcdStaticMeshTreeBase::DataRun* run = &runs[lo];
        for (int i = 0; i < numRuns; i++, run++)
        {
            const int delta = primitiveIndex - run->m_index;
            if (delta >= 0 && delta < run->m_count)
            {
                result = run;
                break;
            }
        }
        return result;
    }

    hkVector4f m_sharedOffset;
    hkVector4f m_sharedScale;
    hkVector4f m_packedOffset;
    hkVector4f m_packedScale;
    const hknpCompressedMeshShapeTree* m_tree;
    const hkcdStaticMeshTreeBase::Section* m_section;
    const hkcdStaticMeshTreeBase::Primitive* m_primitives;
    const hkUint32* m_packedVertices;
    const hkUint64* m_sharedVertices;
    const hkUint16* m_sharedVerticesIndex;
    const hkcdStaticMeshTreeBase::DataRun* m_dataRuns;
    int m_numPackedVertices;
    hkUint32 m_sectionIndex;
    int m_lastSectionIndex;
    hkUint8 m_pad74[0xc];
    int m_keyShift;
    hkUint8 m_pad84[0xc];
};

template <typename COLLECTOR>
struct AabbOverlaps : public hkcdSimdTree::LeafCollector, public BaseUnaryQuery
{
    hkUint32 processLeaf(int primitiveIndex);

    __forceinline bool filterPrimitiveKey(hkUint32 primitiveKey) const
    {
        const hknpShapeKeyMask* shapeKeyMask = m_targetShapeInfo->m_shapeKeyMask;
        return !shapeKeyMask || shapeKeyMask->isShapeKeyEnabled(primitiveKey << m_keyShift);
    }

    static __forceinline void addHit(const hknpBody* queryBody, const hknpBody* targetBody, hkUint32 shapeKey,
        const hknpQueryFilterData& queryFilterData, const hknpQueryFilterData& targetFilterData, COLLECTOR* collector)
    {
        hknpCollisionResult hit;
        hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
        hit.m_queryBodyInfo.m_bodyId = getBodyIdOrInvalid(queryBody);
        hit.m_queryBodyInfo.m_shapeMaterialId = queryFilterData.m_materialId;
        hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = queryFilterData.m_collisionFilterInfo;
        hit.m_queryBodyInfo.m_shapeUserData = queryFilterData.m_userData;
        hit.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(targetBody);
        hit.m_hitBodyInfo.m_shapeKey = shapeKey;
        hit.m_hitBodyInfo.m_shapeMaterialId = targetFilterData.m_materialId;
        hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetFilterData.m_collisionFilterInfo;
        hit.m_hitBodyInfo.m_shapeUserData = targetFilterData.m_userData;
        collector->addHit(hit);
    }

    static __forceinline void addHit(const hknpBody* queryBody, const hknpBody* targetBody, hkUint32 shapeKey,
        COLLECTOR* collector)
    {
        hknpCollisionResult hit;
        hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
        hit.m_queryBodyInfo.m_bodyId = getBodyIdOrInvalid(queryBody);
        hit.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(targetBody);
        hit.m_hitBodyInfo.m_shapeKey = shapeKey;
        collector->addHit(hit);
    }

    hknpCollisionQueryContext* m_queryContext;
    const hknpAabbQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpCompressedMeshShape* m_targetShape;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    const hknpShapeTagCodec* m_shapeTagCodec;
    const hknpQueryFilterData* m_targetShapeFilterData;
    hkPadSpu<COLLECTOR*> m_collector;
};
}

// src: PC_PDB_2019 0x1415ea750
template <>
hkUint32 hknpCompressedMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector>::processLeaf(int primitiveIndex)
{
    const hkcdStaticMeshTreeBase::Primitive::Type pType = getPrimitiveType(primitiveIndex);
    if (pType == hkcdStaticMeshTreeBase::Primitive::INVALID)
    {
        return 1;
    }

    int numKeys = 1;
    hkUint32 primitiveKey = getPrimitiveKey(primitiveIndex);
    if (pType == hkcdStaticMeshTreeBase::Primitive::QUAD)
    {
        if (!m_targetShape->m_quadIsFlat.getSize() || !m_targetShape->m_quadIsFlat.get(int(primitiveKey >> 1)))
        {
            numKeys = 2;
        }
    }

    for (int i = 0; i < numKeys; i++, primitiveKey++)
    {
        if (!filterPrimitiveKey(primitiveKey))
        {
            continue;
        }

        const hkUint32 targetShapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(primitiveKey, m_tree->m_bitsPerKey);

        if (m_queryContext->m_shapeTagCodec)
        {
            const hkUint16 targetShapeTag = getPrimitiveData(primitiveIndex)->m_value;
            hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;
            m_shapeTagCodec->decode(targetShapeTag, hknpCollisionQueryType::QUERY_AABB, m_targetShapeInfo->m_body,
                m_targetShapeInfo->m_rootShape, m_targetShape, targetShapeKey, 0, &targetChildShapeFilterData);

            if (m_query->m_filter)
            {
                hknpCollisionFilter::FilterInput shapeFilterInputA;
                shapeFilterInputA.m_filterData = m_query->m_filterData;
                shapeFilterInputA.m_body = m_queryShapeInfo->m_body;
                shapeFilterInputA.m_rootShape = m_queryShapeInfo->m_rootShape;
                shapeFilterInputA.m_parentShape = m_queryShapeInfo->m_parentShape;
                shapeFilterInputA.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
                shapeFilterInputA.m_shape = 0;

                hknpCollisionFilter::FilterInput shapeFilterInputB;
                shapeFilterInputB.m_filterData = targetChildShapeFilterData;
                shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
                shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
                shapeFilterInputB.m_parentShape = m_targetShape;
                shapeFilterInputB.m_shapeKey = targetShapeKey;
                shapeFilterInputB.m_shape = 0;

                if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true,
                        shapeFilterInputA, shapeFilterInputB))
                {
                    continue;
                }
            }

            addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, targetShapeKey, m_query->m_filterData,
                targetChildShapeFilterData, m_collector);
        }
        else
        {
            addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, targetShapeKey, m_collector);
        }
    }
    return 1;
}
}   // namespace ns_hknpCompressedMeshShapeInternals_AabbOverlaps_processLeaf_hknpCollisionQueryCollector_int

// @f4 0x1415fa1a0  Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpCompressedMeshShapeInternals.h:271
namespace ns_hknpCompressedMeshShapeInternals_AabbOverlaps_processLeafNmp_hknpCollisionQueryCollector {
// hknpShapeKeyPath: masks of the bits already used, by path length
extern "C" const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

class hknpBody;

class hknpShape : public hkReferencedObject
{
public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
    void* m_mutationSignals;
};

class hknpShapeKeyMask : public hkReferencedObject
{
public:
    virtual bool isShapeKeyEnabled(hkUint32 key) const = 0;
};

struct hknpShapeKeyPath
{
    __forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    __forceinline void appendSubKey(hkUint32 subKey, int numSubKeyBits)
    {
        m_key = makeKey(subKey, numSubKeyBits);
        m_size += numSubKeyBits;
    }

    __forceinline hkUint32 makeKey(hkUint32 subKey, int numSubKeyBits) const
    {
        return (((subKey + 1) << (sizeof(hkUint32) * 8 - (m_size + numSubKeyBits))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    __forceinline hkUint32 getKey() const { return m_key; }

    hkUint32 m_key;
    int m_size;
};


struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId.m_value = 0xffff; }

    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};


struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQueryType
{
    enum Enum
    {
        RAY_CAST,
        GET_CLOSEST_POINTS,
        SHAPE_CAST,
        POINT_QUERY,
        UNDEFINED4,
        QUERY_AABB
    };
};

typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;

class hknpBody
{
public:
    hkUint8 m_pad0[0x60];
    hknpBodyId m_id;
};

__forceinline hknpBodyId getBodyIdOrInvalid(const hknpBody* body)
{
    return body ? body->m_id : hknpBodyId::invalid();
}

class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        hkPadSpu<const hknpBody*> m_body;
        hkPadSpu<const hknpShape*> m_rootShape;
        hkPadSpu<const hknpShape*> m_parentShape;
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<const hknpShape*> m_shape;
    };

    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
        const FilterInput& shapeInputA, const FilterInput& shapeInputB) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpBody* bodyA,
        const hknpBody* bodyB) const = 0;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
        const hknpShape* rootShape, const hknpShape* parentShape, hkUint32 shapeKey, const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const = 0;
    virtual void decode(hkUint16 shapeTag, const void* context, hkUint32* collisionFilterInfo, hknpMaterialId* materialId,
        hkUint64* userData) const = 0;
};

class hknpCollisionQueryDispatcherBase;


struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpAabbQuery : hknpCollisionQuery
{
    hkAabb m_aabb;
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkUint32 m_shapeKey;
        hkUint32 m_shapeCollisionFilterInfo;
        hkUint64 m_shapeUserData;
    };

    __forceinline hknpCollisionResult()
    {
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e38f;
        m_queryBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_queryBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_hitBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
        m_queryType = ::hknpCollisionQueryType::UNDEFINED;
        m_hitResult = 0;
    }

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    int m_queryType;
    int m_hitResult;
};

class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();
    virtual void vf01();
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
};

class hkBitField
{
public:
    __forceinline int getSize() const { return m_numBits; }
    __forceinline int get(int index) const { return (m_words[index >> 5] >> (index & 0x1f)) & 1; }

    hkUint32* m_words;
    int m_storage_m_words_m_size;
    int m_storage_m_words_m_capacityAndFlags;
    int m_numBits;
};

class hknpCompositeShape : public hknpShape
{
public:
    hkUint32 m_shapeTagCodecInfo;
    hkUint32 m_numPrimitiveKeyBits;
};

class hknpCompressedMeshShape : public hknpCompositeShape
{
public:
    hkUint8 m_pad38[0x30];
    hkBitField m_quadIsFlat;
};

namespace hkcdStaticTree
{
class Codec3Axis4
{
public:
    __forceinline int getData() const { return m_data >> 1; }

    hkUint8 m_xyz[3];
    hkUint8 m_data;
};

class DynamicStorage4
{
public:
    typedef Codec3Axis4 Node;

    Node* m_nodes;
    int m_nodesSize;
    int m_nodesCapacityAndFlags;
};

class DynamicStorage5
{
public:
    void* m_nodes;
    int m_nodesSize;
    int m_nodesCapacityAndFlags;
};

template <typename STORAGE>
class Tree : public STORAGE
{
public:
    struct Slot
    {
        hkAabb m_aabb;
        int m_index;
    };

    struct NodeContext : public Slot
    {
        const typename STORAGE::Node* m_node;
    };

    hkAabb m_domain;
};
}

namespace hkcdSimdTree
{
struct LeafCollector
{
    hkUint8 m_pad0[0x10];
};
}

struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
    struct Primitive
    {
        enum Type
        {
            INVALID,
            TRIANGLE,
            QUAD,
            CUSTOM
        };

        __forceinline Type getType() const
        {
            const int d = m_indices[3];
            const int c = m_indices[2];
            const int b = m_indices[1];
            const int a = m_indices[0];
            if (d == c)
            {
                if (c == b)
                {
                    return CUSTOM;
                }
                return TRIANGLE;
            }
            if (a == 0xde && b == 0xad && c == 0xde && d == 0xad)
            {
                return INVALID;
            }
            return QUAD;
        }

        hkUint8 m_indices[4];
    };

    struct DataRun
    {
        hkUint16 m_value;
        hkUint8 m_index;
        hkUint8 m_count;
    };

    struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
    {
        hkReal m_codecParms[6];
        hkUint32 m_firstPackedVertex;
        hkUint32 m_sharedVertices;
        hkUint32 m_primitives;
        hkUint32 m_dataRuns;
        hkUint8 m_numPackedVertices;
        hkUint8 m_numSharedIndices;
        hkUint16 m_leafIndex;
        hkUint8 m_page;
        hkUint8 m_flags;
        hkUint8 m_layerData;
        hkUint8 m_unusedData;
    };

    int m_numPrimitiveKeys;
    int m_bitsPerKey;
    hkUint32 m_maxKeyValue;
};

struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTreeBase
{
};

namespace hknpCompressedMeshShapeInternals
{
struct BaseUnaryQuery
{
    __forceinline hkcdStaticMeshTreeBase::Primitive::Type getPrimitiveType(int primitiveIndex) const
    {
        return m_primitives[primitiveIndex].getType();
    }

    __forceinline hkUint32 getPrimitiveKey(int primitiveIndex) const
    {
        return (m_sectionIndex << 8) | (primitiveIndex << 1);
    }

    __forceinline const hkcdStaticMeshTreeBase::DataRun* getPrimitiveData(int primitiveIndex) const
    {
        const hkcdStaticMeshTreeBase::DataRun* runs = m_dataRuns;
        const hkcdStaticMeshTreeBase::DataRun* result = 0;
        int lo = 0;
        int hi = int(m_section->m_dataRuns & 0xff) - 1;
        int numRuns = hi - lo + 1;
        while (numRuns > 4)
        {
            const int mid = (lo + hi) >> 1;
            const int delta = primitiveIndex - runs[mid].m_index;
            if (delta >= 0)
            {
                if (delta < runs[mid].m_count)
                {
                    return &runs[mid];
                }
                lo = mid + 1;
            }
            else
            {
                hi = mid;
            }
            numRuns = hi - lo + 1;
        }
        const hkcdStaticMeshTreeBase::DataRun* run = &runs[lo];
        for (int i = 0; i < numRuns; i++, run++)
        {
            const int delta = primitiveIndex - run->m_index;
            if (delta >= 0 && delta < run->m_count)
            {
                result = run;
                break;
            }
        }
        return result;
    }

    hkVector4f m_sharedOffset;
    hkVector4f m_sharedScale;
    hkVector4f m_packedOffset;
    hkVector4f m_packedScale;
    const hknpCompressedMeshShapeTree* m_tree;
    const hkcdStaticMeshTreeBase::Section* m_section;
    const hkcdStaticMeshTreeBase::Primitive* m_primitives;
    const hkUint32* m_packedVertices;
    const hkUint64* m_sharedVertices;
    const hkUint16* m_sharedVerticesIndex;
    const hkcdStaticMeshTreeBase::DataRun* m_dataRuns;
    int m_numPackedVertices;
    hkUint32 m_sectionIndex;
    int m_lastSectionIndex;
    hkUint8 m_pad74[0xc];
    int m_keyShift;
    hkUint8 m_pad84[0xc];
};

template <typename COLLECTOR>
struct AabbOverlaps : public hkcdSimdTree::LeafCollector, public BaseUnaryQuery
{
    __forceinline hkUint32 processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext& leaf)
    {
        return processLeaf(leaf.m_node->getData());
    }

    hkUint32 processLeafNmp(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext& leaf, hkAabb* nmpAabb);

    __forceinline hkUint32 processLeaf(int primitiveIndex);

    __forceinline bool filterPrimitiveKey(hkUint32 primitiveKey) const
    {
        const hknpShapeKeyMask* shapeKeyMask = m_targetShapeInfo->m_shapeKeyMask;
        return !shapeKeyMask || shapeKeyMask->isShapeKeyEnabled(primitiveKey << m_keyShift);
    }

    static __forceinline void addHit(const hknpBody* queryBody, const hknpBody* targetBody, hkUint32 shapeKey,
        const hknpQueryFilterData& queryFilterData, const hknpQueryFilterData& targetFilterData, COLLECTOR* collector)
    {
        hknpCollisionResult hit;
        hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
        hit.m_queryBodyInfo.m_bodyId = getBodyIdOrInvalid(queryBody);
        hit.m_queryBodyInfo.m_shapeMaterialId = queryFilterData.m_materialId;
        hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = queryFilterData.m_collisionFilterInfo;
        hit.m_queryBodyInfo.m_shapeUserData = queryFilterData.m_userData;
        hit.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(targetBody);
        hit.m_hitBodyInfo.m_shapeKey = shapeKey;
        hit.m_hitBodyInfo.m_shapeMaterialId = targetFilterData.m_materialId;
        hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetFilterData.m_collisionFilterInfo;
        hit.m_hitBodyInfo.m_shapeUserData = targetFilterData.m_userData;
        collector->addHit(hit);
    }

    static __forceinline void addHit(const hknpBody* queryBody, const hknpBody* targetBody, hkUint32 shapeKey,
        COLLECTOR* collector)
    {
        hknpCollisionResult hit;
        hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
        hit.m_queryBodyInfo.m_bodyId = getBodyIdOrInvalid(queryBody);
        hit.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(targetBody);
        hit.m_hitBodyInfo.m_shapeKey = shapeKey;
        collector->addHit(hit);
    }

    hknpCollisionQueryContext* m_queryContext;
    const hknpAabbQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpCompressedMeshShape* m_targetShape;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    const hknpShapeTagCodec* m_shapeTagCodec;
    const hknpQueryFilterData* m_targetShapeFilterData;
    hkPadSpu<COLLECTOR*> m_collector;
};
}

template <typename COLLECTOR>
__forceinline hkUint32 hknpCompressedMeshShapeInternals::AabbOverlaps<COLLECTOR>::processLeaf(int primitiveIndex)
{
    const hkcdStaticMeshTreeBase::Primitive::Type pType = getPrimitiveType(primitiveIndex);
    if (pType == hkcdStaticMeshTreeBase::Primitive::INVALID)
    {
        return 1;
    }

    int numKeys = 1;
    hkUint32 primitiveKey = getPrimitiveKey(primitiveIndex);
    if (pType == hkcdStaticMeshTreeBase::Primitive::QUAD)
    {
        if (!m_targetShape->m_quadIsFlat.getSize() || !m_targetShape->m_quadIsFlat.get(int(primitiveKey >> 1)))
        {
            numKeys = 2;
        }
    }

    for (int i = 0; i < numKeys; i++, primitiveKey++)
    {
        if (!filterPrimitiveKey(primitiveKey))
        {
            continue;
        }

        const hkUint32 targetShapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(primitiveKey, m_tree->m_bitsPerKey);

        if (m_queryContext->m_shapeTagCodec)
        {
            const hkUint16 targetShapeTag = getPrimitiveData(primitiveIndex)->m_value;
            hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;
            m_shapeTagCodec->decode(targetShapeTag, hknpCollisionQueryType::QUERY_AABB, m_targetShapeInfo->m_body,
                m_targetShapeInfo->m_rootShape, m_targetShape, targetShapeKey, 0, &targetChildShapeFilterData);

            if (m_query->m_filter)
            {
                hknpCollisionFilter::FilterInput shapeFilterInputA;
                shapeFilterInputA.m_filterData = m_query->m_filterData;
                shapeFilterInputA.m_body = m_queryShapeInfo->m_body;
                shapeFilterInputA.m_rootShape = m_queryShapeInfo->m_rootShape;
                shapeFilterInputA.m_parentShape = m_queryShapeInfo->m_parentShape;
                shapeFilterInputA.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
                shapeFilterInputA.m_shape = 0;

                hknpCollisionFilter::FilterInput shapeFilterInputB;
                shapeFilterInputB.m_filterData = targetChildShapeFilterData;
                shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
                shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
                shapeFilterInputB.m_parentShape = m_targetShape;
                shapeFilterInputB.m_shapeKey = targetShapeKey;
                shapeFilterInputB.m_shape = 0;

                if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true,
                        shapeFilterInputA, shapeFilterInputB))
                {
                    continue;
                }
            }

            addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, targetShapeKey, m_query->m_filterData,
                targetChildShapeFilterData, m_collector);
        }
        else
        {
            addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, targetShapeKey, m_collector);
        }
    }
    return 1;
}

// src: PC_PDB_2019 0x1415fa1a0
template <>
hkUint32 hknpCompressedMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector>::processLeafNmp(
    const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext& leaf, hkAabb* nmpAabb)
{
    return processLeaf(leaf);
}
}   // namespace ns_hknpCompressedMeshShapeInternals_AabbOverlaps_processLeafNmp_hknpCollisionQueryCollector

// @f4 0x1415ff550  Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpcompressedmeshshapeinternalsqueries.inl:1092
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpCompressedMeshShapeInternals_GetClosestPointsToConvexQueryUnscaled_processSimdTreeLeaf {
// src: PC_PDB_2019 0x1415ff550
// hknpCompressedMeshShapeInternals::GetClosestPointsToConvexQueryUnscaled::processSimdTreeLeaf: switch the section
// cache to the leaf's section when needed, process the primitive, and return the squared early-out distance.
// Havok 2014.1 unit (hknpCompressedMeshShape.obj): /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkcdStaticTree
{
public:
    class Codec3Axis4;
    class Codec3Axis5;

    class DynamicStorage4
    {
    public:
        typedef Codec3Axis4 Node;
        hkArray<Codec3Axis4> m_nodes;
    };

    class DynamicStorage5
    {
    public:
        typedef Codec3Axis5 Node;
        hkArray<Codec3Axis5> m_nodes;
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        // Private stand-in for Slot (0x30 bytes): node AABB, then the leaf value.
        struct Slot
        {
            hkAabb m_aabb;
            int m_index;
            hkUint8 m_pad24[0xc];
        };

        struct NodeContext : public Slot
        {
            const typename STORAGE::Node* m_node;
        };

        hkAabb m_domain;
    };
};

struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
    struct Primitive
    {
        hkUint8 m_indices[4];
    };

    struct DataRun
    {
        hkUint16 m_value;
        hkUint8 m_index;
        hkUint8 m_count;
    };

    struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
    {
        hkReal m_codecParms[6];
        hkUint32 m_firstPackedVertex;
        hkUint32 m_sharedVertices;
        hkUint32 m_primitives;
        hkUint32 m_dataRuns;
        hkUint8 m_numPackedVertices;
        hkUint8 m_numSharedIndices;
        hkUint16 m_leafIndex;
        hkUint8 m_page;
        hkUint8 m_flags;
        hkUint8 m_layerData;
        hkUint8 m_unusedData;
    };

    int m_numPrimitiveKeys;
    int m_bitsPerKey;
    hkUint32 m_maxKeyValue;
    hkUint32 m_pad3c;
    hkArray<Section> m_sections;
    hkArray<Primitive> m_primitives;
    hkArray<hkUint16> m_sharedVerticesIndex;
};

struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTreeBase
{
    hkArray<hkUint32> m_packedVertices;
    hkArray<hkUint64> m_sharedVertices;
    hkArray<DataRun> m_primitiveDataRuns;
};

// Private stand-in: only m_earlyOutHitFraction (+0x10) is read here.
class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();

    hkUint32 m_hints;
    hkSimdReal m_earlyOutHitFraction;
};

namespace hknpCompressedMeshShapeInternals
{
    // Private stand-in for the unary query's section cache (layout as in the matched processSubTree queries).
    struct GetClosestPointsToConvexQueryBase
    {
        __forceinline void setSection(int sectionIndex)
        {
            if (sectionIndex != m_sectionIndex || m_lastSectionIndex != sectionIndex)
            {
                const hknpCompressedMeshShapeTree* tree = m_tree;
                m_section = &tree->m_sections[sectionIndex];
                m_lastSectionIndex = sectionIndex;
                m_sectionIndex = sectionIndex;
                const hkcdStaticMeshTreeBase::Section* section = m_section;
                m_packedVertices = tree->m_packedVertices.begin() + section->m_firstPackedVertex;
                m_sharedVertices = tree->m_sharedVertices.begin() + (section->m_page << 16);
                m_sharedVerticesIndex = tree->m_sharedVerticesIndex.begin() + (section->m_sharedVertices >> 8);
                m_dataRuns = tree->m_primitiveDataRuns.begin() + (section->m_dataRuns >> 8);
                m_numPackedVertices = section->m_sharedVertices & 0xff;
                m_primitives = tree->m_primitives.begin() + (section->m_primitives >> 8);
                m_packedOffset.load<4, HK_IO_NATIVE_ALIGNED>(&section->m_codecParms[0]);
                m_packedScale.load<3, HK_IO_NATIVE_ALIGNED>(&section->m_codecParms[3]);
                m_packedScale.zeroComponent<3>();
                m_sharedVerticesIndex = m_sharedVerticesIndex - int(m_section->m_sharedVertices & 0xff);
            }
        }

        hkUint32 processLeaf(int primitiveIndex);

        hkVector4 m_sharedOffset;
        hkVector4 m_sharedScale;
        hkVector4 m_packedOffset;
        hkVector4 m_packedScale;
        const hknpCompressedMeshShapeTree* m_tree;
        const hkcdStaticMeshTreeBase::Section* m_section;
        const hkcdStaticMeshTreeBase::Primitive* m_primitives;
        const hkUint32* m_packedVertices;
        const hkUint64* m_sharedVertices;
        const hkUint16* m_sharedVerticesIndex;
        const hkcdStaticMeshTreeBase::DataRun* m_dataRuns;
        int m_numPackedVertices;
        int m_sectionIndex;
        int m_lastSectionIndex;
        hkUint8 m_pad84[0xa4];
        hknpCollisionQueryCollector* m_collector;
    };

    struct GetClosestPointsToConvexQueryUnscaled : public GetClosestPointsToConvexQueryBase
    {
        hkUint32 processSimdTreeLeaf(hkUint32 leafKey, const hkAabb& leafAabb, hkSimdReal& closestDistanceSquaredOut);
    };
}

hkUint32 hknpCompressedMeshShapeInternals::GetClosestPointsToConvexQueryUnscaled::processSimdTreeLeaf(
    hkUint32 key, const hkAabb& leafAabb, hkSimdReal& distanceSquaredOut)
{
    const int sectionIndex = key >> 8;
    const int primitiveIndex = (key >> 1) & 0x7f;
    setSection(sectionIndex);
    const hkUint32 result = processLeaf(primitiveIndex);
    hkSimdReal distance;
    distance.setMax(hkSimdReal::getConstant<HK_QUADREAL_0>(), m_collector->m_earlyOutHitFraction);
    distanceSquaredOut = distance * distance;
    return result;
}
}   // namespace ns_hknpCompressedMeshShapeInternals_GetClosestPointsToConvexQueryUnscaled_processSimdTreeLeaf
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141600b00  Havok/geometry/internal/algorithms/treequeries/hkcdTreeQueriesStacks.inl:64
namespace ns_hkcdTreeQueriesStacks_Dynamic_push_hkcdStaticMeshTreeBase {
// src: PC_PDB_2019 0x141600b00
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkContainerHeapAllocator : public hkMemoryAllocator
{
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& expandOne();
};

// src: PC_PDB_2019 0x141600b00
template <typename T, typename A>
T& hkArray<T, A>::expandOne()
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArray<SlotPair, hkContainerHeapAllocator>;
}   // namespace ns_hkcdTreeQueriesStacks_Dynamic_push_hkcdStaticMeshTreeBase

// @f4 0x141600b50  Havok/geometry/internal/algorithms/treequeries/hkcdTreeQueriesStacks.inl:64
namespace ns_hkcdTreeQueriesStacks_Dynamic_push_hknpCompressedMeshShapeTree {
// src: PC_PDB_2019 0x141600b50
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkContainerHeapAllocator : public hkMemoryAllocator
{
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& expandOne();
};

// src: PC_PDB_2019 0x141600b50
template <typename T, typename A>
T& hkArray<T, A>::expandOne()
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArray<SlotPair, hkContainerHeapAllocator>;
}   // namespace ns_hkcdTreeQueriesStacks_Dynamic_push_hknpCompressedMeshShapeTree

// @f4 0x141600ba0  Havok/geometry/internal/algorithms/treequeries/hkcdTreeQueriesStacks.inl:64
namespace ns_hkcdTreeQueriesStacks_Dynamic_push_DynamicStorage4 {
struct Entry
{
    uint8_t data[0x30];
};

struct hkcdTreeQueriesStacks_Dynamic
{
    Entry* m_stack_m_data;
    int32_t m_stack_m_size;
    int32_t m_stack_m_capacityAndFlags;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

void hkArrayUtil_reserveMore(void* source, hkcdTreeQueriesStacks_Dynamic* array, int entrySize);

Entry* hkcdTreeQueriesStacks_Dynamic_push_DynamicStorage4(hkcdTreeQueriesStacks_Dynamic* array)
{
    if (array->m_stack_m_size == (array->m_stack_m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, array, sizeof(Entry));
    return array->m_stack_m_data + array->m_stack_m_size++;
}
}   // namespace ns_hkcdTreeQueriesStacks_Dynamic_push_DynamicStorage4

// @f4 0x141600bf0  Havok/geometry/internal/algorithms/treequeries/hkcdTreeQueriesStacks.inl:64
namespace ns_hkcdTreeQueriesStacks_Dynamic_push_DynamicStorage5 {
struct Entry
{
    uint8_t data[0x30];
};

struct hkcdTreeQueriesStacks_Dynamic
{
    Entry* m_stack_m_data;
    int32_t m_stack_m_size;
    int32_t m_stack_m_capacityAndFlags;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

void hkArrayUtil_reserveMore(void* source, hkcdTreeQueriesStacks_Dynamic* array, int entrySize);

Entry* hkcdTreeQueriesStacks_Dynamic_push_DynamicStorage5(hkcdTreeQueriesStacks_Dynamic* array)
{
    if (array->m_stack_m_size == (array->m_stack_m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, array, sizeof(Entry));
    return array->m_stack_m_data + array->m_stack_m_size++;
}
}   // namespace ns_hkcdTreeQueriesStacks_Dynamic_push_DynamicStorage5

// @f4 0x141600c40  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_pushBack_BuildEdge {
// Append an element to a hkArray, growing the storage first when the element count has
// reached the stored capacity. The capacity lives in the low 30 bits of the capacity-and-flags
// word; the element size is handed to the growth helper so it can allocate the right block.
// src: PC_PDB_2019 0x141600c40

class hkMemoryAllocator {
public:
    void* vtbl;
};

class hkArrayUtil {
public:
    static void _reserveMore(hkMemoryAllocator& arAllocator, void* pArray, int iElementSize);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;


template<class T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct BuildEdge {
    unsigned int m_packed;
    unsigned int m_data;
    unsigned int m_extra;
};

template<class T, class Allocator>
class hkArray : public hkArrayBase<T> {
};

extern "C" void hkArray_pushBack_BuildEdge(hkArray<BuildEdge, hkContainerHeapAllocator>* pArray, const BuildEdge& e) {
    const int iCapacity = pArray->m_capacityAndFlags & 0x3fffffff;

    if (pArray->m_size == iCapacity) {
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, pArray, 12);
    }

    BuildEdge* pDest = &pArray->m_data[pArray->m_size];
    if (pDest) {
        *pDest = e;
    }
    pArray->m_size++;
}
}   // namespace ns_hkArray_pushBack_BuildEdge

// @f4 0x141600cb0  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_pushBack_hkcdDynamicTree {
extern "C" {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserveMore(void* alloc, void** data, int elemSize);
}




namespace hkcdDynamicTree
{
    struct DynamicStoragePtr
    {
    };

    template <typename T>
    struct Tree
    {
        struct NodeContext
        {
            hkAabb m_aabb;
            const void* m_node;
            unsigned __int64 m_index;
        };
    };
}

template <typename T, typename Allocator>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void pushBack(const T& e);
};

typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext NodeContextT;

// hkArray<NodeContext, hkContainerHeapAllocator>::pushBack  // src: PC_PDB_2019 0x141600cb0
void hkArray<NodeContextT, hkContainerHeapAllocator>::pushBack(const NodeContextT& e)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (void**)&m_data, 48);

    NodeContextT* slot = &m_data[m_size];
    slot->m_aabb = e.m_aabb;
    slot->m_node = e.m_node;
    slot->m_index = e.m_index;
    ++m_size;
}
}   // namespace ns_hkArray_pushBack_hkcdDynamicTree

// @f4 0x141600d20  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_pushBack_SubTree {
struct Object {
    uint64_t m_node;
    uint64_t unk08;
    uint64_t unk10;
};

struct hkArray {
    Object* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

extern uint64_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lock, hkArray* array, int32_t itemSize);

void hkArray_pushBack_SubTree(hkArray* array, const Object* e)
{
    if (array->m_size == (int32_t)(array->m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 0x18);

    Object* slot = &array->m_data[array->m_size];
    if (slot != 0)
    {
        slot->m_node = e->m_node;
        slot->unk08 = e->unk08;
        slot->unk10 = e->unk10;
    }
    ++array->m_size;
}
}   // namespace ns_hkArray_pushBack_SubTree

// @f4 0x141600d90  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkVector4f_hkContainerHeapAllocator_pushBack {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;


class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};




template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    void pushBack(const Element& e);
};

// src: PC_PDB_2019 0x141600d90
template <>
void hkArray<hkVector4f, hkContainerHeapAllocator>::pushBack(const hkVector4f& e)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hkVector4f));
    _mm_store_ps(reinterpret_cast<float*>(m_data + m_size), e.m_quad);
    ++m_size;
}
}   // namespace ns_hkArray_hkVector4f_hkContainerHeapAllocator_pushBack

// @f4 0x141600ea0  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.inl:429
namespace ns_hkcdSimdTreeUtils_rayCastFourAabbs {
struct hkcdRay;
namespace hkcdSimdTree {
struct TransposedPoint { hkVector4f m_x, m_y, m_z; };
}
struct hkcdFourAabb { hkVector4f m_lx, m_hx, m_ly, m_hy, m_lz, m_hz; };

namespace hkcdSimdTreeUtils {
// src: PC_PDB_2019 0x141600ea0
hkVector4fComparison rayCastFourAabbs(const hkcdRay& ray, const hkcdSimdTree::TransposedPoint& orgT,
    const hkcdSimdTree::TransposedPoint& invDirT, const hkVector4f& fractionsIn,
    const hkcdFourAabb* node, hkVector4f* __restrict fractionsOut)
{
    hkVector4f lx, hx, ly, hy, lz, hz;
    lx.setSub(node->m_lx, orgT.m_x);
    hx.setSub(node->m_hx, orgT.m_x);
    ly.setSub(node->m_ly, orgT.m_y);
    hy.setSub(node->m_hy, orgT.m_y);
    lz.setSub(node->m_lz, orgT.m_z);
    hz.setSub(node->m_hz, orgT.m_z);

    hkVector4f nearXt, farXt, nearYt, farYt, nearZt, farZt;
    nearXt.setMul(lx, invDirT.m_x);
    farXt.setMul(hx, invDirT.m_x);
    nearYt.setMul(ly, invDirT.m_y);
    farYt.setMul(hy, invDirT.m_y);
    nearZt.setMul(lz, invDirT.m_z);
    farZt.setMul(hz, invDirT.m_z);

    hkVector4f nearX, farX, nearY, farY, nearZ, farZ;
    nearX.setMin(nearXt, farXt);
    farX.setMax(nearXt, farXt);
    nearY.setMin(nearYt, farYt);
    farY.setMax(nearYt, farYt);
    nearZ.setMin(nearZt, farZt);
    farZ.setMax(nearZt, farZt);

    hkVector4f nearMax, farMin;
    nearMax.setMax(nearX, nearY);
    farMin.setMin(farX, farY);
    nearMax.setMax(nearMax, nearZ);
    farMin.setMin(farMin, farZ);
    farMin.setMin(farMin, fractionsIn);
    nearMax.setMax(nearMax, hkVector4f::getZero());
    hkVector4fComparison result;
    result.setAnd(nearMax.lessEqual(farMin), node->m_lx.lessEqual(node->m_hx));
    *fractionsOut = nearMax;
    return result;
}
}
}   // namespace ns_hkcdSimdTreeUtils_rayCastFourAabbs

// @f4 0x141601230  Havok/common/base/container/array/hkarray.h:346
namespace ns_hkArray_reserve_HalfEdge {
struct hkResult
{
    uint32_t m_enum;
};

struct hkArray
{
    int unk00;
    int unk04;
    int m_size;
    uint32_t m_capacityAndFlags;
};

extern uint64_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserve(hkResult* slot, uint64_t* key, hkArray* table, int capacity, int mode);

hkResult* hkArray_reserve_HalfEdge(hkArray* table, hkResult* slot, int size)
{
    const int count = table->m_capacityAndFlags & 0x3FFFFFFF;
    if (count < size)
    {
        const int doubled = count * 2;
        if (size < doubled)
            size = doubled;
        hkArrayUtil_reserve(slot, &hkContainerHeapAllocator_s_alloc, table, size, 0xc);
    }
    else
    {
        slot->m_enum = 0;
    }
    return slot;
}
}   // namespace ns_hkArray_reserve_HalfEdge

// @f4 0x141601290  Havok/common/base/container/array/hkarray.h:346
namespace ns_hkArray_InternalEdgeSortingStruct_hkContainerHeapAllocator_reserve {
struct LocalHashSlot;
struct LocalHashTable;

struct HashTable
{
    int unk00;
    int unk04;
    int m_size;
    uint32_t m_capacityAndFlags;
};
extern uint64_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(LocalHashSlot*,uint64_t*,LocalHashTable*,int,int);

HashSlot* hkArray_InternalEdgeSortingStruct_hkContainerHeapAllocator_reserve(HashTable* table, HashSlot* slot, int size)
{
    const int count = table->m_capacityAndFlags & 0x3FFFFFFF;
    if (count < size)
    {
        const int doubled = count * 2;
        if (size < doubled)
            size = doubled;
        hkArrayUtil_reserve((LocalHashSlot*)slot, (uint64_t*)&hkContainerHeapAllocator_s_alloc, (LocalHashTable*)table, size, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArray_InternalEdgeSortingStruct_hkContainerHeapAllocator_reserve

// @f4 0x1416012f0  Havok/common/base/container/array/hkarray.h:346
namespace ns_hkArray_reserve_hkcdStaticMeshTreeBase {
struct LocalHashSlot;
struct LocalHashTable;

struct hkArray_hkcdStaticMeshTreeBase_Primitive
{
    int unk00;
    int unk04;
    int m_size;
    uint32_t m_capacityAndFlags;
};
extern uint64_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(LocalHashSlot*,uint64_t*,LocalHashTable*,int,int);

HashSlot* hkArray_reserve_hkcdStaticMeshTreeBase(hkArray_hkcdStaticMeshTreeBase_Primitive* table, HashSlot* slot, int size)
{
    const int count = table->m_capacityAndFlags & 0x3FFFFFFF;
    if (count < size)
    {
        const int doubled = count * 2;
        if (size < doubled)
            size = doubled;
        hkArrayUtil_reserve((LocalHashSlot*)slot, (uint64_t*)&hkContainerHeapAllocator_s_alloc, (LocalHashTable*)table, size, 4);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArray_reserve_hkcdStaticMeshTreeBase

// @f4 0x141601350  Havok/common/base/container/array/hkarray.h:346
namespace ns_hkArray_reserve_Quad {
struct LocalHashSlot;
struct LocalHashTable;

struct hkArray
{
    int unk00;
    int unk04;
    int m_size;
    uint32_t m_capacityAndFlags;
};

extern uint64_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(LocalHashSlot*, uint64_t*, LocalHashTable*, int, int);

HashSlot* hkArray_reserve_Quad(hkArray* table, HashSlot* slot, int size)
{
    const int count = table->m_capacityAndFlags & 0x3FFFFFFF;
    if (count < size)
    {
        const int doubled = count * 2;
        if (size < doubled)
            size = doubled;
        hkArrayUtil_reserve(reinterpret_cast<LocalHashSlot*>(slot), &hkContainerHeapAllocator_s_alloc, reinterpret_cast<LocalHashTable*>(table), size, 0xc);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArray_reserve_Quad

// @f4 0x1416013b0  Havok/common/base/container/array/hkarray.h:346
namespace ns_hkArray_hkGeometry_Triangle_hkContainerHeapAllocator_reserve {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[16];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x1416013b0
template <>
hkResult hkArray<Elem, LocalAlloc>::reserve(int size) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < size) {
        int cap2 = 2 * cap;
        int newCap = (size < cap2) ? cap2 : size;
        return hkArrayUtil::_reserve(LocalAlloc::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArray_hkGeometry_Triangle_hkContainerHeapAllocator_reserve

// @f4 0x141601430  Havok/geometry/internal/datastructures/statictree/hkcdstatictreestorages.h:44
namespace ns_hkcdStaticTree_DynamicStorage_hkcdStaticTree_Codec3Axis4_reserveNodes {
class hkMemoryAllocator {};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[4];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141601430
template <>
void hkArray<Elem, LocalAlloc>::setSize(int numNodes) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < numNodes) {
        int cap2 = 2 * cap;
        int newCap = (numNodes < cap2) ? cap2 : numNodes;
        hkArrayUtil::_reserve(LocalAlloc::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = numNodes;
}
}   // namespace ns_hkcdStaticTree_DynamicStorage_hkcdStaticTree_Codec3Axis4_reserveNodes

// @f4 0x141601490  Havok/geometry/internal/datastructures/statictree/hkcdstatictreestorages.h:44
namespace ns_hkcdStaticTree_DynamicStorage_hkcdStaticTree_Codec3Axis5_reserveNodes {
class hkMemoryAllocator {};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[5];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141601490
template <>
void hkArray<Elem, LocalAlloc>::setSize(int numNodes) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < numNodes) {
        int cap2 = 2 * cap;
        int newCap = (numNodes < cap2) ? cap2 : numNodes;
        hkArrayUtil::_reserve(LocalAlloc::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = numNodes;
}
}   // namespace ns_hkcdStaticTree_DynamicStorage_hkcdStaticTree_Codec3Axis5_reserveNodes

// @f4 0x1416014f0  Havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.inl:912
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr_rotateLeft {
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace hkcdDynamicTree
{
    // Tree node of the pointer-sized storage: bounds, parent index and two child indices (0 = none).
    // Field names are plain guesses; only the offsets are known.
    struct CodecRawUlong
    {
        hkAabb aabb;
        hkUlong parent;
        hkUlong children[2];
        hkUlong uiUnknown38;   // meaning unknown

        // Name is a guess: only the low 32 bits of the first child are tested.
        hkBool32 isInternal() const { return (hkBool32)children[0]; }
    };

    struct DynamicStoragePtr
    {
        typedef CodecRawUlong Node;

        Node* nodes;
        hkUint64 uiUnknown08;   // meaning unknown
        hkUint64 uiUnknown10;   // meaning unknown
    };

    template <class STORAGE>
    struct Tree : public STORAGE
    {
        typedef typename STORAGE::Node Node;

        unsigned int m_numLeaves;
        unsigned int m_path;
        unsigned __int64 m_root;

        Node* getNode(hkUlong index) { return this->nodes + index; }
        hkUlong internalIndex(const Node* node) const { return (hkUlong)(node - this->nodes); }
        hkUlong getIndex(const Node* node) const { return internalIndex(node); }
        hkUlong getParent(const Node* node) const { return node->parent; }
        void setParent(Node* node, hkUlong index) { node->parent = index; }
        void setChild(Node* node, int i, hkUlong index) { node->children[i] = index; }
        void updateAabbFromChildren(hkUlong index)
        {
            Node* node = getNode(index);
            const Node* child0 = getNode(node->children[0]);
            const Node* child1 = getNode(node->children[1]);
            hkAabb aabb0 = child0->aabb;
            hkAabb aabb1 = child1->aabb;
            node->aabb.setUnion(aabb0, aabb1);
        }

        unsigned __int64 rotateLeft(unsigned __int64 node);
    };

    // Rotates the right child l of node up into node's place; returns l's index, or 0 when node or l is a leaf.
    // src: PC_PDB_2019 0x1416014f0
    template <class STORAGE>
    unsigned __int64 Tree<STORAGE>::rotateLeft(unsigned __int64 node)
    {
        Node* n = getNode(node);
        if (!n->isInternal())
            return 0;
        Node* l = getNode(n->children[1]);
        if (!l->isInternal())
            return 0;

        hkUlong parent = getParent(n);
        Node* lr = getNode(l->children[0]);
        setParent(lr, getIndex(n));
        setChild(n, 1, getIndex(lr));
        setParent(n, getIndex(l));
        setChild(l, 0, getIndex(n));
        setParent(l, parent);
        updateAabbFromChildren(getIndex(n));
        updateAabbFromChildren(getIndex(l));

        if (parent)
            setChild(getNode(parent), getNode(parent)->children[1] == node ? 1 : 0, getIndex(l));
        else
            m_root = getIndex(l);
        return getIndex(l);
    }

    template unsigned __int64 Tree<DynamicStoragePtr>::rotateLeft(unsigned __int64 node);
}
}   // namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr_rotateLeft
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141601650  Havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.inl:941
namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr_rotateRight {
namespace hkcdDynamicTree {

struct Aabb {
    __m128 m_min;
    __m128 m_max;

    void setUnion(const Aabb& a, const Aabb& b) {
        __m128 maxA = a.m_max;
        __m128 minA = a.m_min;
        __m128 maxB = b.m_max;
        __m128 minB;
        minB = b.m_min;
        __m128 minVal = _mm_min_ps((a.m_min), minB);
        m_min = minVal;
        __m128 maxVal = _mm_max_ps(maxA, maxB);
        m_min = minVal;
        m_max = maxVal;
    }
};

struct CodecRawUint64 {
    Aabb m_aabb;
    uint64_t m_parent;
    uint64_t m_children[2];

    bool isLeaf() const {
        return static_cast<uint32_t>(m_children[0]) == 0;
    }
};

struct DynamicStoragePtr {
    CodecRawUint64* m_nodes;
    int m_size;
    int m_capacityAndFlags;
    uint64_t m_firstFree;

    CodecRawUint64* getNode(uint64_t handle) {
        return &m_nodes[handle];
    }

    uint64_t getIndex(const CodecRawUint64* node) const {
        return static_cast<uint64_t>(node - m_nodes);
    }

    void setChild(uint64_t parent, int idx, uint64_t child) {
        getNode(parent)->m_children[idx] = child;
    }
};

template <class Storage>
struct Tree : public Storage {
    uint32_t m_numLeaves;
    uint32_t m_path;
    uint64_t m_root;

    void updateAabbFromChildren(uint64_t handle) {
        CodecRawUint64* n = getNode(handle);
        const CodecRawUint64* c0 = getNode(n->m_children[0]);
        const CodecRawUint64* c1 = getNode(n->m_children[1]);
        auto t1 = c0->m_aabb;
        auto t2 = c1->m_aabb;
        n->m_aabb.setUnion(t1, t2);
    }

    uint64_t rotateRight(uint64_t node);
};

// src: PC_PDB_2019 0x141601650
template <>
uint64_t Tree<DynamicStoragePtr>::rotateRight(uint64_t node) {
    CodecRawUint64* n = getNode(node);
    if (n->isLeaf()) {
        return 0;
    }

    CodecRawUint64* l = getNode(n->m_children[0]);
    if (l->isLeaf()) {
        return 0;
    }

    CodecRawUint64* lr = getNode(l->m_children[1]);
    uint64_t parent = n->m_parent;

    lr->m_parent = getIndex(n);
    n->m_children[0] = getIndex(lr);
    n->m_parent = getIndex(l);
    l->m_children[1] = getIndex(n);
    std::atomic_signal_fence(std::memory_order_seq_cst);
    l->m_parent = parent;

    updateAabbFromChildren(getIndex(n));
    updateAabbFromChildren(getIndex(l));

    if (parent != 0) {
        int childIndex = (getNode(parent)->m_children[1] == node) ? 1 : 0;
        setChild(parent, childIndex, getIndex(l));
    } else {
        m_root = getIndex(l);
    }

    return getIndex(l);
}

}
}   // namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr_rotateRight

// @f4 0x141601fc0  Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpcompressedmeshshapeinternalsqueries.inl:47
namespace ns_hknpCompressedMeshShapeInternals_KeyMask_setShapeKeyEnabled {
struct hkcdStaticMeshTreeBase
{
    uint64_t m_nodes_m_data;
    uint64_t unk08;
};

struct hknpCompressedMeshShape
{
    uint8_t unk00[0x12];
    uint8_t m_numShapeKeyBits;
    uint8_t unk13[0x4d];
    hkcdStaticMeshTreeBase* m_data;
};

struct KeyMask
{
    uint64_t unk00;
    hknpCompressedMeshShape* m_shape;
};

void hkcdStaticMeshTreeBase_setKeyFilter(hkcdStaticMeshTreeBase* buffer, KeyMask* context, uint32_t field, bool flag);

void hknpCompressedMeshShapeInternals_KeyMask_setShapeKeyEnabled(KeyMask* context, uint32_t key, bool isEnabled)
{
    hknpCompressedMeshShape* inner = context->m_shape;
    uint8_t shift = 32 - inner->m_numShapeKeyBits;
    uint32_t field = (key >> shift) & ((1u << inner->m_numShapeKeyBits) - 1);
    hkcdStaticMeshTreeBase_setKeyFilter(inner->m_data + 1, context + 1, field, isEnabled);
}
}   // namespace ns_hknpCompressedMeshShapeInternals_KeyMask_setShapeKeyEnabled

// @f4 0x141602000  Havok/common/base/container/array/hkarray.h:349
namespace ns_hkArray_unsigned_char_hkContainerHeapAllocator_setSize_hknpCompressedMeshShape {
struct hkArray_unsigned_char
{
    char* m_data;                 // 0x00
    int m_size;                   // 0x08
    int m_capacityAndFlags;       // 0x0c
};

extern char hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(int* result, void* info, hkArray_unsigned_char* array, int newCapacity, int elemSize);

void hkArray_unsigned_char_hkContainerHeapAllocator_setSize(hkArray_unsigned_char* array, int newSize, const char* fill)
{
    int capacity = array->m_capacityAndFlags & 0x3fffffff;
    if (capacity < newSize)
    {
        int result;
        int doubled = capacity * 2;
        int newCap = newSize < doubled ? doubled : newSize;
        hkArrayUtil_reserve(&result, &hkContainerHeapAllocator_s_alloc, array, newCap, 1);
    }
    int count = newSize - array->m_size;
    char* p = array->m_data + array->m_size;
    for (int i = 0; i < count; ++i)
        p[i] = *fill;
    array->m_size = newSize;
}
}   // namespace ns_hkArray_unsigned_char_hkContainerHeapAllocator_setSize_hknpCompressedMeshShape

// @f4 0x141602090  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_int_hkContainerHeapAllocator_setSize_hknpCompressedMeshShape {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray_int { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void hkArray_int_hkContainerHeapAllocator_setSize(hkArray_int* self, int size) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < size) {
        int32_t res;
        int cap2 = cap + cap;
        hkArrayUtil_reserve(&res, hkContainerHeapAllocator_s_alloc, self, (size < cap2) ? cap2 : size, 4);
    }
    self->m_size = size;
}
}   // namespace ns_hkArray_int_hkContainerHeapAllocator_setSize_hknpCompressedMeshShape

// @f4 0x1416020f0  Havok/common/base/container/array/hkarray.h:349
namespace ns_hkArray_setSize_DynamicTree {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray { uint64_t* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void hkArray_setSize_DynamicTree(hkArray* self, int size, const uint64_t& fill) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < size) {
        int32_t res;
        int cap2 = cap + cap;
        hkArrayUtil_reserve(&res, hkContainerHeapAllocator_s_alloc, self, (size < cap2) ? cap2 : size, 8);
    }
    int oldSize = self->m_size;
    int count = size - oldSize;
    uint64_t* dst = &self->m_data[oldSize];
    for (int i = 0; i < count; ++i) {
        dst[i] = fill;
    }
    self->m_size = size;
}
}   // namespace ns_hkArray_setSize_DynamicTree

// @f4 0x141602190  Havok/common/base/container/array/hkarray.h:349
namespace ns_hkArray_setSize_hknpCompressedMeshShapeInternals {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray { uint64_t* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void hkArray_setSize_hknpCompressedMeshShapeInternals(hkArray* self, int size, const uint64_t& fill) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < size) {
        int32_t res;
        int cap2 = cap + cap;
        hkArrayUtil_reserve(&res, hkContainerHeapAllocator_s_alloc, self, (size < cap2) ? cap2 : size, 8);
    }
    int oldSize = self->m_size;
    int count = size - oldSize;
    uint64_t* dst = &self->m_data[oldSize];
    for (int i = 0; i < count; ++i) {
        dst[i] = fill;
    }
    self->m_size = size;
}
}   // namespace ns_hkArray_setSize_hknpCompressedMeshShapeInternals

// @f4 0x141602230  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_hkcdStaticTree_Codec3Axis4_hkContainerHeapAllocator_setSize {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray_hkcdStaticTree_Codec3Axis4 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void hkArray_hkcdStaticTree_Codec3Axis4_hkContainerHeapAllocator_setSize(hkArray_hkcdStaticTree_Codec3Axis4* self, int size) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < size) {
        int32_t res;
        int cap2 = cap + cap;
        hkArrayUtil_reserve(&res, hkContainerHeapAllocator_s_alloc, self, (size < cap2) ? cap2 : size, 4);
    }
    self->m_size = size;
}
}   // namespace ns_hkArray_hkcdStaticTree_Codec3Axis4_hkContainerHeapAllocator_setSize

// @f4 0x141602290  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_hkcdStaticTree_Codec3Axis5_hkContainerHeapAllocator_setSize {
struct hkArray
{
    char* m_data;                 // 0x00
    int m_size;                   // 0x08
    int m_capacityAndFlags;       // 0x0c
};

extern char hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(int* result, void* info, hkArray* array, int newCapacity, int elemSize);

void hkArray_hkcdStaticTree_Codec3Axis5_hkContainerHeapAllocator_setSize(hkArray* array, int newSize)
{
    int capacity = array->m_capacityAndFlags & 0x3fffffff;
    if (capacity < newSize)
    {
        int result;
        int doubled = capacity * 2;
        int newCap = newSize < doubled ? doubled : newSize;
        hkArrayUtil_reserve(&result, &hkContainerHeapAllocator_s_alloc, array, newCap, 5);
    }
    array->m_size = newSize;
}
}   // namespace ns_hkArray_hkcdStaticTree_Codec3Axis5_hkContainerHeapAllocator_setSize

// @f4 0x1416022f0  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_hkcdStaticMeshTreeBase_Links_hkContainerHeapAllocator_setSize {
// hkArray<hkcdStaticMeshTreeBase::Links, hkContainerHeapAllocator>::setSize (0x1416022f0): the header's force-inlined
// setSize (hkArrayBase::_setSize: reserve, then default-construct the new links) kept out of line for this array.

enum
{
    HK_INVALID_INDEX = -1
};

// Three links of a static mesh tree node; a new node is unlinked (all -1).
struct hkcdStaticMeshTreeBase
{
    struct Links
    {
        hkInt32 m_parent;
        hkInt32 m_left;

        // Q14: the constructor stores the right link one byte at a time, so the field is also declared as four bytes.
        union
        {
            hkInt32 m_right;
            struct
            {
                hkUint8 m_rightByte0;
                hkUint8 m_rightByte1;
                hkUint8 m_rightByte2;
                hkUint8 m_rightByte3;
            };
        };

        Links() : m_parent(HK_INVALID_INDEX), m_left(HK_INVALID_INDEX), m_rightByte0(0xff), m_rightByte1(0xff),
                  m_rightByte2(0xff), m_rightByte3(0xff) {}
    };
};

// The links array; its out-of-line copy of the header's force-inlined setSize is 0x1416022f0.
struct hkcdLinksArray : hkArray<hkcdStaticMeshTreeBase::Links, hkContainerHeapAllocator>
{
    void hkArray_hkcdStaticMeshTreeBase_Links_hkContainerHeapAllocator_setSize(int size);
};

// hkArray<hkcdStaticMeshTreeBase::Links, hkContainerHeapAllocator>::setSize, kept out of line for this array.
void hkcdLinksArray::hkArray_hkcdStaticMeshTreeBase_Links_hkContainerHeapAllocator_setSize(int size)
{
    hkArrayBase<hkcdStaticMeshTreeBase::Links>::_reserve(AllocatorType().get(this), size);

    // Q14: the new links are constructed by an unsigned index; the signed count only guards the loop.
    int count = size - m_size;
    hkcdStaticMeshTreeBase::Links* t = m_data + m_size;
    if (count > 0)
    {
        for (unsigned int i = 0; i < (unsigned int)count; ++i)
        {
            new (t + i) hkcdStaticMeshTreeBase::Links();
        }
    }
    m_size = size;
}
}   // namespace ns_hkArray_hkcdStaticMeshTreeBase_Links_hkContainerHeapAllocator_setSize

// @f4 0x141602380  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_hkcdSimdTree_Node_hkContainerHeapAllocator_setSize {
struct ArrayAllocator;
struct ConstraintRecord;
struct hkArray_hkcdSimdTree_Node;

extern ArrayAllocator hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(int32_t* result, ArrayAllocator* allocator,
                  hkArray_hkcdSimdTree_Node* array, int32_t capacity, int32_t elementSize);

struct hkArray_hkcdSimdTree_Node
{
    ConstraintRecord* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    void hkArray_hkcdSimdTree_Node_hkContainerHeapAllocator_setSize(int32_t count);
};

void hkArray_hkcdSimdTree_Node::hkArray_hkcdSimdTree_Node_hkContainerHeapAllocator_setSize(int32_t count)
{
    const int32_t capacity = m_capacityAndFlags & 0x3fffffff;
    if (capacity < count)
    {
        const int32_t grownCapacity = capacity * 2;
        int32_t result;
        hkArrayUtil_reserve(&result, &hkContainerHeapAllocator_s_alloc, this,
                      count < grownCapacity ? grownCapacity : count, 0x70);
    }
    m_size = count;
}
}   // namespace ns_hkArray_hkcdSimdTree_Node_hkContainerHeapAllocator_setSize

// @f4 0x1416023e0  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_setSize_Primitive {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray_hkcdStaticMeshTreeBase_Primitive { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void hkArray_setSize_Primitive(hkArray_hkcdStaticMeshTreeBase_Primitive* self, int size) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < size) {
        int32_t res;
        int cap2 = cap + cap;
        hkArrayUtil_reserve(&res, hkContainerHeapAllocator_s_alloc, self, (size < cap2) ? cap2 : size, 4);
    }
    self->m_size = size;
}
}   // namespace ns_hkArray_setSize_Primitive

// @f4 0x141602440  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_setSize_Quad {
struct hkArray {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

struct GrowResult {
    uint32_t m_enum;
};

extern const uint8_t hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserve(GrowResult* result, const void* heap, hkArray* array, int32_t capacity, uint32_t elementSize);

// Sets the array's size, first growing the 12-byte-element buffer (at least doubling it) when needed.
void hkArray_setSize_Quad(hkArray* array, int32_t size) {
    int32_t capacity = static_cast<int32_t>(array->m_capacityAndFlags & 0x3fffffff);
    if (capacity < size) {
        int32_t doubled = capacity * 2;
        GrowResult result;
        hkArrayUtil_reserve(&result, hkContainerHeapAllocator_s_alloc, array, size < doubled ? doubled : size, 12);
    }
    array->m_size = size;
}
}   // namespace ns_hkArray_setSize_Quad

// @f4 0x1416024a0  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_hkcdStaticMeshTreeBase_Section_hkContainerHeapAllocator_setSize {


class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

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

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    // Resizes to n elements, destroying removed ones and default-constructing new ones.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x1416024a0
    void setSize(int size)
    {
        this->_setSize(Allocator::get(this), size);
    }

    hkArray()
    {
        this->m_data = 0;
        this->m_size = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};



// The (HK_REAL_MAX x4) hkVector4f constant in the game's data.
extern const hkVector4f g_vectorfConstants_33_m128_f32_0;


namespace hkcdStaticTree
{
    // A 4-byte compressed tree node.
    struct Codec3Axis4
    {
        unsigned char m_xyz[3];
        unsigned char m_data;
    };
}

class hkcdStaticMeshTreeBase
{
public:
    struct Section
    {
        Section()
        {
            m_domain.setEmpty();
        }

        hkArray<hkcdStaticTree::Codec3Axis4, hkContainerHeapAllocator> m_nodes;
        hkAabb                                                         m_domain;
        uint64_t                                                       unk30;
        uint64_t                                                       unk38;
        uint64_t                                                       unk40;
        uint64_t                                                       unk48;
        uint64_t                                                       unk50;
        uint64_t                                                       unk58;
    };
};

template void hkArray<hkcdStaticMeshTreeBase::Section, hkContainerHeapAllocator>::setSize(int n);
}   // namespace ns_hkArray_hkcdStaticMeshTreeBase_Section_hkContainerHeapAllocator_setSize

// @f4 0x1416025e0  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_setSize_Connectivity {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray_hkcdStaticMeshTreeBase_Connectivity_SectionHeader { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void hkArray_setSize_Connectivity(hkArray_hkcdStaticMeshTreeBase_Connectivity_SectionHeader* self, int size) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < size) {
        int32_t res;
        int cap2 = cap + cap;
        hkArrayUtil_reserve(&res, hkContainerHeapAllocator_s_alloc, self, (size < cap2) ? cap2 : size, 8);
    }
    self->m_size = size;
}
}   // namespace ns_hkArray_setSize_Connectivity

// @f4 0x141602640  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_setSize_hkPointerMap_hkContainerHeapAllocator {
struct Allocator;extern Allocator hkContainerHeapAllocator_s_alloc;
struct hkPointerMap_int_int {void* m_map_m_elem;int m_map_m_numElems,m_map_m_hashMod;hkPointerMap_int_int():m_map_m_elem(0),m_map_m_numElems(0),m_map_m_hashMod(-1){}void hkMapBase_clearAndDeallocate_uint64(Allocator*);void hkMapBase_dtor_uint64();~hkPointerMap_int_int(){hkMapBase_clearAndDeallocate_uint64(&hkContainerHeapAllocator_s_alloc);hkMapBase_dtor_uint64();}};
struct hkArray_hkPointerMap_int_int_hkContainerHeapAllocator;void hkArrayUtil_reserve(int*,Allocator*,hkArray_hkPointerMap_int_int_hkContainerHeapAllocator*,int,int);
struct hkArray_hkPointerMap_int_int_hkContainerHeapAllocator {hkPointerMap_int_int* m_data;int m_size,m_capacityAndFlags;void hkArray_setSize_hkPointerMap(int);};
void hkArray_hkPointerMap_int_int_hkContainerHeapAllocator::hkArray_setSize_hkPointerMap(int size){int cap=m_capacityAndFlags&0x3fffffff;if(cap<size){int twice=cap*2;int next=size<twice?twice:size;int status;hkArrayUtil_reserve(&status,&hkContainerHeapAllocator_s_alloc,this,next,16);}int removed=m_size-size;hkPointerMap_int_int* end=m_data+size;while(--removed>=0)end[removed].~hkPointerMap_int_int();int added=size-m_size;hkPointerMap_int_int* first=m_data+m_size;for(int i=0;i<added;++i)new(first+i)hkPointerMap_int_int;m_size=size;}
}   // namespace ns_hkArray_setSize_hkPointerMap_hkContainerHeapAllocator

// @f4 0x141602720  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_hkVector4f_hkContainerHeapAllocator_setSize_hknpCompressedMeshShape {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray_hkVector4f { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void hkArray_hkVector4f_hkContainerHeapAllocator_setSize(hkArray_hkVector4f* self, int size) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < size) {
        int32_t res;
        int cap2 = cap + cap;
        hkArrayUtil_reserve(&res, hkContainerHeapAllocator_s_alloc, self, (size < cap2) ? cap2 : size, 0x10);
    }
    self->m_size = size;
}
}   // namespace ns_hkArray_hkVector4f_hkContainerHeapAllocator_setSize_hknpCompressedMeshShape

// @f4 0x141602780  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_unsigned_int64_hkContainerHeapAllocator_setSize_hknpCompressedMeshShape {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray_unsigned___int64 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void hkArray_unsigned_int64_hkContainerHeapAllocator_setSize(hkArray_unsigned___int64* self, int size) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < size) {
        int32_t res;
        int cap2 = cap + cap;
        hkArrayUtil_reserve(&res, hkContainerHeapAllocator_s_alloc, self, (size < cap2) ? cap2 : size, 8);
    }
    self->m_size = size;
}
}   // namespace ns_hkArray_unsigned_int64_hkContainerHeapAllocator_setSize_hknpCompressedMeshShape
