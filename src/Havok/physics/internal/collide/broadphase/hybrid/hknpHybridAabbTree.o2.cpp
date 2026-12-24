// Functions of Havok/physics/internal/collide/broadphase/hybrid/hknpHybridAabbTree in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <stddef.h>
#include <stdint.h>
#include <intrin.h>

// @f4 0x141918500
namespace ns_hknpHybridAabbTree_unsigned_int_unsigned_int_hkAabb16_clear {
struct __declspec(align(16)) hkAabb16 {
    hkUint16 m_min[3], m_key, m_max[3], m_key1;
};
template<class Key, class Object, class Bounds> class hknpHybridAabbTree {
public:
    struct Node;
    struct NodeManager {
        hkArray<Node> m_nodes;
        hkArray<hkUint32> m_freeList;
        void clear();
    };
    struct LeafData {
        int m_numAabbs;
        hkUint32 m_age;
        Bounds m_aabbs[31];
    };
    NodeManager m_nodeManager;
    hkUint32 m_rootNodeIdx;
    int m_numLeaves, m_numObjects;
    hkArray<LeafData> m_leafDatas;
    hkArray<hkUint32> m_freeLeafDataIdx;
    int m_numObjPerLeaf;
    void clear();
};
// src: PC_PDB_2019 0x141918500
template<> void hknpHybridAabbTree<hkUint32, hkUint32, hkAabb16>::clear() {
    if (m_rootNodeIdx != 0x7fffffffu) m_nodeManager.clear();
    m_rootNodeIdx = 0x7fffffffu;
    m_numLeaves = 0;
    m_numObjects = 0;
    m_freeLeafDataIdx.setSize(128);
    m_leafDatas.setSize(128);
    for (int i = 0; i < 128; ++i) m_freeLeafDataIdx[i] = 127 - i;
}
}   // namespace ns_hknpHybridAabbTree_unsigned_int_unsigned_int_hkAabb16_clear

// @f4 0x141918600
namespace ns_hknpHybridAabbTree_NodeManager_clear {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0xc];
    int m18; // +0x18
};


int hknpHybridAabbTree_NodeManager_clear(Object* apArg1)
{
    apArg1->m8 = 0;
    apArg1->m18 = 0;
    return 0;
}
}   // namespace ns_hknpHybridAabbTree_NodeManager_clear

// @f4 0x141918610
namespace ns_hkArray_clearAndDeallocate_hknpHybridAabbTree {
// src: PC_PDB_2019 0x140060630 (twin 0x141918610)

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
}   // namespace ns_hkArray_clearAndDeallocate_hknpHybridAabbTree

// @f4 0x141918670
namespace ns_hkArray_clearAndDeallocate_hknpHybridAabbTree_2 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
    virtual void* bufRealloc(void* pold, int oldNumBytes, int& reqNumBytesInOut);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc

struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};


template <typename T, typename Allocator>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    void clearAndDeallocate();
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkAabb16 {
    uint16_t m_min[4];
    uint16_t m_max[4];
};

template <typename K, typename V, typename A>
class hknpHybridAabbTree {
public:
    struct LeafData {
        uint8_t m_data[512];
    };
};

// src: PC_PDB_2019 0x141918670
template <>
void hkArray<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData, hkContainerHeapAllocator>::clearAndDeallocate() {
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArray_clearAndDeallocate_hknpHybridAabbTree_2

// @f4 0x1419186d0
namespace ns_hkArray_clearAndDeallocate_hknpHybridAabbTree_3 {
struct hkAabb16
{
    unsigned char m_padding[0x20];
};

template <class T, class N, class S>
struct hknpHybridAabbTree
{
    struct Node
    {
        unsigned char m_padding[0x20];
    };
};

// Heap allocator singleton; its first member is the vtable.  // src: PDB 1.10.155
struct hkContainerHeapAllocator
{
    void* vtable;
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

template <class T, class A>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void clearAndDeallocate();
};

// bufFree(allocator, data, byteCount) is vtable slot 4 (offset 0x20).
typedef void (*BufFreeFn)(void* allocator, void* data, uint32_t byteCount);

// Empties the node array and returns its backing buffer to the heap.
template <>
void hkArray<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node,
             hkContainerHeapAllocator>::clearAndDeallocate()  // src: PC_PDB_2019 0x1419186d0
{
    int capacityAndFlags = this->m_capacityAndFlags;
    this->m_size = 0;
    if (capacityAndFlags >= 0)
    {
        ((BufFreeFn*)hkContainerHeapAllocator_s_alloc.vtable)[4](&hkContainerHeapAllocator_s_alloc, this->m_data,
                                              32u * (capacityAndFlags & 0x3FFFFFFF));
        this->m_data = nullptr;
        this->m_capacityAndFlags = (int)0x80000000;
    }
    else
    {
        this->m_data = nullptr;
        this->m_capacityAndFlags = (int)0x80000000;
    }
}
}   // namespace ns_hkArray_clearAndDeallocate_hknpHybridAabbTree_3

// @f4 0x141918730
namespace ns_hkArray_clearAndDeallocate_hknpHybridAabbTree_4 {
// src: PC_PDB_2019 0x140060630 (twin 0x141918730)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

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
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hknpHybridAabbTree_4

// @f4 0x141918790
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpHybridAabbTree_unsigned_int_unsigned_int_hkAabb16_collectLeaves_hknpHybridAabbTree {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?collectLeaves@?$hknpHybridAabbTree@IIUhkAabb16@@@@SAXIPEBV1@AEAV?$hkArray@IUhkContainerHeapAllocator@@@@@Z
// unit:   -Zi -W4 -WX -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Internal/hknpInternal.h -Gd -TP
// source: Havok/Physics/Internal/Collide/BroadPhase/Hybrid/hknpHybridAabbTree.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
template<class T0, class T1, class T2> class hknpHybridAabbTree;
struct hkAabb16;
struct hkAabb16
{
	unsigned short m_min[3];
	unsigned short m_key;
	unsigned short m_max[3];
	unsigned short m_key1;
};
template<> class hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>
{
public:
	struct LeafData;
	struct Node;
	class NodeManager;
	class NodeManager
	{
	public:
		hkArray<hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::Node,hkContainerHeapAllocator> m_nodes;
		hkArray<unsigned int,hkContainerHeapAllocator> m_freeList;
	};
	static void collectLeaves(unsigned int rootIdx, hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16> const * tree, hkArray<unsigned int,hkContainerHeapAllocator> & leafIdxOut);
	hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::NodeManager m_nodeManager;
	unsigned int m_rootNodeIdx;
	int m_numLeaves;
	int m_numObjects;
	hkArray<hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::LeafData,hkContainerHeapAllocator> m_leafDatas;
	hkArray<unsigned int,hkContainerHeapAllocator> m_freeLeafDataIdx;
	int m_numObjPerLeaf;
};
struct hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::Node
{
    unsigned char pad_0000[0x10];
    unsigned int m_children[2];   // 0x10
    unsigned char pad_0018[0x8];
    bool isLeaf() const { return m_children[1] == 0x7fffffff; }
};

void hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::collectLeaves(unsigned int rootIdx, hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16> const * tree, hkArray<unsigned int,hkContainerHeapAllocator> & leafIdxOut) throw()
{
    if (rootIdx != 0x7fffffff)
    {
        hkInplaceArray<unsigned int,128,hkContainerHeapAllocator> stack;
        stack.pushBack(rootIdx);
        while (stack.getSize() != 0)
        {
            unsigned int nodeIdx = stack.back();
            stack.popBack();
            const Node& node = tree->m_nodeManager.m_nodes[(int)nodeIdx];
            if (node.isLeaf())
            {
                leafIdxOut.pushBack(nodeIdx);
            }
            else
            {
                unsigned int l = node.m_children[0];
                stack.pushBack(l);
                unsigned int r = node.m_children[1];
                stack.pushBack(r);
            }
        }
    }
}
}   // namespace ns_hknpHybridAabbTree_unsigned_int_unsigned_int_hkAabb16_collectLeaves_hknpHybridAabbTree
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141918920
namespace ns_hknpHybridAabbTree_unsigned_int_unsigned_int_hkAabb16_collectLeaves_hknpHybridAabbTree_2 {
extern "C" {
extern unsigned __int64 hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void* alloc, void* array, int elemSize);
}

// src: PDB 1.10.155
struct hkAabb16 {
    unsigned __int64 m_pad[2];
};

// src: PDB 1.10.155
struct hkContainerHeapAllocator {
};

template <typename T, typename Alloc>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct StackArray {
    const void** m_data;
    int m_size;
    int m_capacityAndFlags;
    const void* m_storage[128];
};

typedef void (*FreeFn)(void*, void*, int);

template <typename I, typename S, typename A>
struct __declspec(align(8)) hknpHybridAabbTree {
    // src: PDB 1.10.155
    struct Node {
        unsigned __int64 m_volume[2];
        int m_childIdx[2];
        int m_totalNumberOfLeafs;
    };

    // src: PC_PDB_2019 0x141918920
    static void collectLeaves(const Node* root,
                              const hknpHybridAabbTree* tree,
                              hkArray<const Node*, hkContainerHeapAllocator>& leaves)
    {
        if (root == nullptr)
            return;

        StackArray stack;
        stack.m_storage[0] = root;
        stack.m_data = stack.m_storage;
        stack.m_capacityAndFlags = 0x80000080;
        stack.m_size = 1;

        for (;;)
        {
            const Node* node = (const Node*)stack.m_data[stack.m_size - 1];
            --stack.m_size;

            if (node->m_childIdx[1] == 0x7fffffff)
            {
                if (leaves.m_size == (leaves.m_capacityAndFlags & 0x3fffffff))
                    hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, &leaves, 8);
                leaves.m_data[leaves.m_size++] = node;
            }
            else
            {
                const Node* child0 = &tree->m_nodes.m_data[node->m_childIdx[0]];
                if (stack.m_size == (stack.m_capacityAndFlags & 0x3fffffff))
                    hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, &stack, 8);
                stack.m_data[stack.m_size++] = child0;

                const Node* child1 = &tree->m_nodes.m_data[node->m_childIdx[1]];
                if (stack.m_size == (stack.m_capacityAndFlags & 0x3fffffff))
                    hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, &stack, 8);
                stack.m_data[stack.m_size++] = child1;
            }

            if (stack.m_size == 0)
                break;
        }

        stack.m_size = 0;
        if (stack.m_capacityAndFlags >= 0)
        {
            ((FreeFn*)hkContainerHeapAllocator_s_alloc)[4](&hkContainerHeapAllocator_s_alloc, (void*)stack.m_data,
                                        (stack.m_capacityAndFlags & 0x3fffffff) * 8);
        }
    }

    hkArray<Node, hkContainerHeapAllocator> m_nodes;
};

template struct hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>;
}   // namespace ns_hknpHybridAabbTree_unsigned_int_unsigned_int_hkAabb16_collectLeaves_hknpHybridAabbTree_2

// @f4 0x141918ec0
namespace ns_hkArray_expandOne_hknpHybridAabbTree {
struct hkAabb16;

template <class Key, class Value, class Bounds>
class hknpHybridAabbTree
{
public:
    struct PtrPair;
};

class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator {};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    Element& expandOne();
};

// src: PC_PDB_2019 0x141918ec0
template <>
hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::PtrPair& hkArray<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::PtrPair, hkContainerHeapAllocator>::expandOne()
{
    const int elementSize = 16;
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, elementSize);
    unsigned char* data = reinterpret_cast<unsigned char*>(m_data);
    return *reinterpret_cast<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::PtrPair*>(data + elementSize * static_cast<ptrdiff_t>(m_size++));
}
}   // namespace ns_hkArray_expandOne_hknpHybridAabbTree

// @f4 0x141918f10
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpHybridAabbTree_unsigned_int_unsigned_int_hkAabb16_fixupVolume {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?fixupVolume@?$hknpHybridAabbTree@IIUhkAabb16@@@@QEAAHPEAUNode@1@@Z
// unit:   -Zi -W4 -WX -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Internal/hknpInternal.h -Gd -TP
// source: Havok/Physics/Internal/Collide/BroadPhase/Hybrid/hknpHybridAabbTree.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
template<class T0, class T1, class T2> class hknpHybridAabbTree;
struct hkAabb16;
struct hkAabb16
{
	unsigned short m_min[3];
	unsigned short m_key;
	unsigned short m_max[3];
	unsigned short m_key1;
};
template<> class hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>
{
public:
	struct LeafData;
	struct Node;
	class NodeManager;
	class NodeManager
	{
	public:
		hkArray<hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::Node,hkContainerHeapAllocator> m_nodes;
		hkArray<unsigned int,hkContainerHeapAllocator> m_freeList;
	};
	struct Node
	{
		struct NodeDataType;
		struct NodeLeafType;
		struct NodeDataType
		{
			unsigned int m_childIdx[2];
		};
		struct NodeLeafType
		{
			unsigned int m_leafArrayIdx;
			unsigned int m_leafFlg;
		};
		hkAabb16 m_volume;
		union
		{
			hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::Node::NodeDataType m_nodeData;
			hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::Node::NodeLeafType m_leafData;
		};
		int m_totalNumberOfLeafs;
		unsigned char pad_001c[0x4];
	};
	int fixupVolume(hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::Node * __restrict node) throw();
	hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::NodeManager m_nodeManager;
	unsigned int m_rootNodeIdx;
	int32_t m_numLeaves;
	int m_numObjects;
	hkArray<hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::LeafData,hkContainerHeapAllocator> m_leafDatas;
	hkArray<unsigned int,hkContainerHeapAllocator> m_freeLeafDataIdx;
	int m_numObjPerLeaf;
};
inline void hknpHybridAabbTreeUtil_combine(hkAabb16 & out, hkAabb16 const & a, hkAabb16 const & b)
{
	_mm_store_si128((__m128i *)&out, _mm_castps_si128(_mm_load_ps((float const *)&a)));
	out.m_max[0] = (out.m_max[0] > b.m_max[0]) ? out.m_max[0] : b.m_max[0];
	out.m_max[1] = (out.m_max[1] > b.m_max[1]) ? out.m_max[1] : b.m_max[1];
	out.m_max[2] = (out.m_max[2] > b.m_max[2]) ? out.m_max[2] : b.m_max[2];
	out.m_min[0] = (out.m_min[0] < b.m_min[0]) ? out.m_min[0] : b.m_min[0];
	out.m_min[1] = (out.m_min[1] < b.m_min[1]) ? out.m_min[1] : b.m_min[1];
	unsigned short t2 = out.m_min[2];
	out.m_min[2] = (t2 < b.m_min[2]) ? t2 : b.m_min[2];
}int hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::fixupVolume(hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::Node * __restrict node)
{
	if (node->m_leafData.m_leafFlg == 0x7fffffff)
	{
		return 1;
	}
	Node & child0 = m_nodeManager.m_nodes[(int)node->m_nodeData.m_childIdx[0]];
	Node & child1 = m_nodeManager.m_nodes[(int)node->m_nodeData.m_childIdx[1]];
	int32_t numA = fixupVolume(&child0);
	int numB = fixupVolume(&child1);
	int sum = numA + numB;
	node->m_totalNumberOfLeafs = sum;
	hknpHybridAabbTreeUtil_combine(node->m_volume, child0.m_volume, child1.m_volume);
	return sum;
}
}   // namespace ns_hknpHybridAabbTree_unsigned_int_unsigned_int_hkAabb16_fixupVolume
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1419190e0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpHybridAabbTree_unsigned_int_unsigned_int_hkAabb16_leafLeafCollision {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?leafLeafCollision@?$hknpHybridAabbTree@IIUhkAabb16@@@@SAHAEBULeafData@1@0PEBUNode@1@1PEAUKeyPair@1@H@Z
// unit:   -Zi -W4 -WX -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Internal/hknpInternal.h -Gd -TP
// source: Havok/Physics/Internal/Collide/BroadPhase/Hybrid/hknpHybridAabbTree.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
template<class T0, class T1, class T2> class hknpHybridAabbTree;
template<class T0, class T1> class hk1AxisSweepT;
struct hkAabb16;
struct hkAabb16
{
	unsigned short m_min[3];
	unsigned short m_key;
	unsigned short m_max[3];
	unsigned short m_key1;
};
template<> class hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>
{
public:
	struct KeyPair;
	struct LeafData;
	struct Node;
	class NodeManager;
	class NodeManager
	{
	public:
		hkArray<hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::Node,hkContainerHeapAllocator> m_nodes;
		hkArray<unsigned int,hkContainerHeapAllocator> m_freeList;
	};
	struct LeafData
	{
		int m_numAabbs;
		unsigned int m_age;
		unsigned char pad_0008[0x8];
		hkAabb16 m_aabbs[32];
	};
	struct Node
	{
		struct NodeDataType;
		struct NodeLeafType;
		struct NodeDataType
		{
			unsigned int m_childIdx[2];
		};
		struct NodeLeafType
		{
			unsigned int m_leafArrayIdx;
			unsigned int m_leafFlg;
		};
		hkAabb16 m_volume;
		union
		{
			hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::Node::NodeDataType m_nodeData;
			hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::Node::NodeLeafType m_leafData;
		};
		int m_totalNumberOfLeafs;
		unsigned char pad_001c[0x4];
	};
	struct KeyPair
	{
		unsigned int m_a;
		unsigned int m_b;
	};
	static int leafLeafCollision(hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::LeafData const & leafDataA, hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::LeafData const & leafDataB, hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::Node const * nodeA, hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::Node const * nodeB, hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::KeyPair * currentPair, int capacity);
	hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::NodeManager m_nodeManager;
	unsigned int m_rootNodeIdx;
	int m_numLeaves;
	int m_numObjects;
	hkArray<hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::LeafData,hkContainerHeapAllocator> m_leafDatas;
	hkArray<unsigned int,hkContainerHeapAllocator> m_freeLeafDataIdx;
	int m_numObjPerLeaf;
};
template<> class hk1AxisSweepT<unsigned int,hkAabb16>
{
public:
	struct KeyPair;
	static int collidePadding2(hkAabb16 const * pa, int numA, hk1AxisSweepT<unsigned int,hkAabb16>::KeyPair * __restrict pairsOut, int maxNumPairs, hkPadSpu<int> & numPairsSkippedOut);
	static int collidePadding2(hkAabb16 const * pa, int numA, hkAabb16 const * pb, int numB, hk1AxisSweepT<unsigned int,hkAabb16>::KeyPair * __restrict pairsOut, int maxNumPairs, hkPadSpu<int> & numPairsSkipped);
};
int hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::leafLeafCollision(LeafData const & leafDataA, LeafData const & leafDataB, Node const * __restrict nodeA, Node const * nodeB, KeyPair * currentPair, int capacity)
{
	typedef hk1AxisSweepT<unsigned int,hkAabb16> Sweep;
	if (nodeA == nodeB)
	{
		hkPadSpu<int> numPairsSkipped(0);
		return Sweep::collidePadding2(leafDataA.m_aabbs, leafDataA.m_numAabbs, (Sweep::KeyPair*)currentPair, capacity, numPairsSkipped);
	}
	__m128i va;
	va = _mm_load_si128((const __m128i*)&nodeA->m_volume);
	__m128i isect;
	isect = _mm_min_epi16(va, *(const __m128i*)&nodeB->m_volume);
	__m128i vmax = _mm_max_epi16(va, *(const __m128i*)&nodeB->m_volume);
	_mm_store_si128(&isect, _mm_min_epi16(va, *(const __m128i*)&nodeB->m_volume));
	*(__m128i*)&isect = _mm_castpd_si128(_mm_load_sd((const double*)&vmax));
	const unsigned short* im;
	hkAabb16 aabbDataA[31];
	im = (const uint16_t*)&isect;
	hkAabb16 aabbDataB[31];
	const hkAabb16* a = leafDataA.m_aabbs;
	const hkAabb16* __restrict b = leafDataB.m_aabbs;
	while (a->m_max[0] < b->m_min[0])
	{
		++a;
	}
	hkAabb16* dest = aabbDataA;
	while (a->m_min[0] <= im[4])
	{
		unsigned int d0 = *(const unsigned int*)&im[5] - *(const unsigned int*)&a->m_min[1];
		unsigned int d1 = *(const unsigned int*)&a->m_max[1] - *(const uint32_t*)&im[1];
		if (!((d0 | d1) & 0x80008000))
		{
			_mm_store_ps((float*)dest, _mm_load_ps((const float*)a));
			dest++;
		}
		++a;
	}
	dest[0].m_min[0] = 0xffff;
	dest[1].m_min[0] = 0xffff;
	dest[0].m_max[0] = 0;
	unsigned int numA;
	numA = (int)(dest - aabbDataA);
	while (b->m_max[0] < im[0])
	{
		++b;
	}
	hkAabb16* destB = aabbDataB;
	while (b->m_min[0] <= im[4])
	{
		unsigned int d0 = *(const unsigned int*)&im[5] - *(const unsigned int*)&b->m_min[1];
		unsigned int d1 = *(const unsigned int*)&b->m_max[1u] - *(const unsigned int*)&im[1];
		if (!((d0 | d1) & 0x80008000))
		{
			_mm_store_ps((float*)destB, _mm_load_ps((const float*)b));
			++destB;
		}
		++b;
	}
	destB[0].m_min[0] = 0xffff;
	destB[1].m_min[0] = 0xffff;
	int numB;
	numB = (int)(destB - aabbDataB);
	hkPadSpu<int> numPairsSkipped(0);
	return Sweep::collidePadding2(aabbDataA, numA, aabbDataB, numB, (Sweep::KeyPair*)currentPair, capacity, numPairsSkipped);
}
}   // namespace ns_hknpHybridAabbTree_unsigned_int_unsigned_int_hkAabb16_leafLeafCollision
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1419192d0
namespace ns_hknpHybridAabbTree_NodeManager_newNode {
struct __declspec(align(16)) hkAabb16
{
    hkUint16 m_min[3];
    hkUint16 m_key;
    hkUint16 m_max[3];
    hkUint16 m_key1;
};

template <class Index, class Key, class Aabb>
class hknpHybridAabbTree
{
public:
    struct Node
    {
        Aabb m_aabb;
        Index m_children[2];
        int m_numLeaves;
    };

    class NodeManager
    {
    public:
        Node* newNode(Index& newNodeIdx);
        void reserve(Index size);

    private:
        hkArray<Node, hkContainerHeapAllocator> m_nodes;
        hkArray<Index, hkContainerHeapAllocator> m_freeList;
    };
};

// src: PC_PDB_2019 0x1419192d0
template <>
hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node*
hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::NodeManager::newNode(unsigned int& newNodeIdx)
{
    if (m_freeList.getSize() == 0)
        reserve(m_nodes.getSize() + 128);

    newNodeIdx = m_freeList[m_freeList.getSize() - 1];
    m_freeList.popBack();
    return &m_nodes[newNodeIdx];
}
}   // namespace ns_hknpHybridAabbTree_NodeManager_newNode

// @f4 0x141919340
namespace ns_hkArray_pushBack_hknpHybridAabbTree {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_pushBack_hknpHybridAabbTree

// @f4 0x1419193a0
namespace ns_hkArray_pushBack_OptimizeStruct_u_int_u_int_hkAabb16 {
// addr: 0x1418a60a0
// src: reasoned from Havok hkArray pushBack of a 32-byte element

struct Entry
{
    __m128 unk00;
    __m128 unk10;
};

struct EntryArray
{
    Entry* data;
    int32_t size;
    uint32_t capacity;
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserveMore(void*, void*, int);

void hkArray_pushBack_OptimizeStruct_u_int_u_int_hkAabb16(EntryArray* array, const Entry* entry)
{
    if (array->size == (int32_t)(array->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 0x20);

    Entry* slot = array->data + array->size;
    if (slot != 0)
    {
        slot->unk00 = entry->unk00;
        slot->unk10 = entry->unk10;
    }

    ++array->size;
}
}   // namespace ns_hkArray_pushBack_OptimizeStruct_u_int_u_int_hkAabb16

// @f4 0x141919400
namespace ns_hknpHybridAabbTree_NodeManager_pushBack {
struct __declspec(align(16)) hkAabb16
{
    hkUint16 m_min[4];
    hkUint16 m_max[4];
};

template <typename TKey, typename TValue, typename TAabb>
class hknpHybridAabbTree
{
public:
    struct Node
    {
        TAabb m_aabb;
        TValue m_data[4];
    };

    class NodeManager
    {
    public:
        unsigned int pushBack(Node& node);
        void reserve(unsigned int newCapacity);

    private:
        hkArray<Node, hkContainerHeapAllocator> m_nodes;
        hkArray<unsigned int, hkContainerHeapAllocator> m_freeList;
    };
};

// src: PC_PDB_2019 0x141919400
template <>
unsigned int hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::NodeManager::pushBack(Node& node)
{
    if (m_freeList.isEmpty())
    {
        reserve(m_nodes.getSize() + 128);
    }

    unsigned int myIdx = m_freeList.back();
    m_freeList.popBack();
    m_nodes[myIdx] = node;
    return myIdx;
}
}   // namespace ns_hknpHybridAabbTree_NodeManager_pushBack
