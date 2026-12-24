// Functions of Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141838590
namespace ns_hkcdSimdTree_buildFromAabbs_hkcdSimdTree_BuildContext_hkAabb {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char hkcdSimdTreeUtils_Build_RefitT_vftable[];
void hkcdSimdTreeUtils_Build_build(void*, void*, void*);

void hkcdSimdTree_buildFromAabbs(void* apArg1, void* apArg2, void* apArg3)
{
    StackObj20 tmp;
    tmp.m8 = apArg3;
    tmp.m0 = hkcdSimdTreeUtils_Build_RefitT_vftable;
    hkcdSimdTreeUtils_Build_build(apArg2, apArg1, &tmp);
}
}   // namespace ns_hkcdSimdTree_buildFromAabbs_hkcdSimdTree_BuildContext_hkAabb

// @f4 0x1418385d0
namespace ns_hkcdSimdTree_buildFromAabbs_hkcdSimdTree_BuildContext_hkIntSpaceUtil_hkAabb16_int {
// hkcdSimdTree::buildFromAabbs, Havok SimdTree builder entry point.
// src: PC_PDB_2019 0x1418385d0

__declspec(align(16)) struct hkVector4f
{
    float x, y, z, w;
};

struct hkAabb
{
    hkVector4f m_min;
    hkVector4f m_max;
};

struct hkAabb16
{
    unsigned short m_min[6];
    unsigned short m_key;
    unsigned short m_max[6];
    unsigned short m_key1;
};

class hkIntSpaceUtil
{
public:
    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

struct hkcdSimdTree
{

    struct Node;
    struct BuildContext;

    void buildFromAabbs(BuildContext& buildContext, const hkIntSpaceUtil& intSpace, const hkAabb16* aabbs, int stride);
};

class hkcdSimdTreeUtils
{
public:
    struct Build
    {
        struct IRefit
        {
            virtual void refitBranch(const hkVector4f* leaves, int numLeaves, unsigned int* keys, hkcdSimdTree::Node& node, int level, int numLevels) const = 0;
            virtual void refitNode(const hkVector4f* leaves, int numLeaves, const hkcdSimdTree::Node* nodes, unsigned int* keys, hkcdSimdTree::Node& out) const = 0;
        };

        struct GetLeafAabbFromAabbs16
        {
            hkIntSpaceUtil m_intSpace;
            const hkAabb16* m_aabbs;
            int m_stride;

            GetLeafAabbFromAabbs16(const hkIntSpaceUtil& intSpace, const hkAabb16* aabbs, int stride)
                : m_intSpace(intSpace), m_aabbs(aabbs), m_stride(stride) {}
        };

        template<class T>
        struct RefitT : IRefit
        {
            T m_getLeaf;

            RefitT(const T& getLeaf) : m_getLeaf(getLeaf) {}

            virtual void refitBranch(const hkVector4f*, int, unsigned int*, hkcdSimdTree::Node&, int, int) const;
            virtual void refitNode(const hkVector4f*, int, const hkcdSimdTree::Node*, unsigned int*, hkcdSimdTree::Node&) const;
        };

        static void build(hkcdSimdTree::BuildContext& buildContext, hkcdSimdTree& tree, const IRefit* refit);
    };
};

void hkcdSimdTree::buildFromAabbs(BuildContext& buildContext, const hkIntSpaceUtil& intSpace, const hkAabb16* aabbs, int stride)
{
    hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs16 getLeafAabb(intSpace, aabbs, stride);
    hkcdSimdTreeUtils::Build::RefitT<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs16> refit(getLeafAabb);
    hkcdSimdTreeUtils::Build::build(buildContext, *this, &refit);
}
}   // namespace ns_hkcdSimdTree_buildFromAabbs_hkcdSimdTree_BuildContext_hkIntSpaceUtil_hkAabb16_int

// @f4 0x141838670
namespace ns_hkcdSimdTree_buildFromSpheres {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char hkcdSimdTreeUtils_Build_RefitT_vftable_2[];
void hkcdSimdTreeUtils_Build_build(void*, void*, void*);

void hkcdSimdTree_buildFromSpheres(void* apArg1, void* apArg2, void* apArg3)
{
    StackObj20 tmp;
    tmp.m8 = apArg3;
    tmp.m0 = hkcdSimdTreeUtils_Build_RefitT_vftable_2;
    hkcdSimdTreeUtils_Build_build(apArg2, apArg1, &tmp);
}
}   // namespace ns_hkcdSimdTree_buildFromSpheres

// @f4 0x1418386b0
namespace ns_hkcdSimdTree_buildCustom {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char hkcdSimdTreeUtils_Build_RefitT_vftable_3[];
void hkcdSimdTreeUtils_Build_build(void*, void*, void*);

void hkcdSimdTree_buildCustom(void* apArg1, void* apArg2, void* apArg3)
{
    StackObj20 tmp;
    tmp.m8 = apArg3;
    tmp.m0 = hkcdSimdTreeUtils_Build_RefitT_vftable_3;
    hkcdSimdTreeUtils_Build_build(apArg2, apArg1, &tmp);
}
}   // namespace ns_hkcdSimdTree_buildCustom

// @f4 0x1418386f0
namespace ns_hkcdSimdTree_countLeaves_int_bool {
struct hkcdSimdTreeNode
{
    char pad[0x60];
    uint32_t m_data[4];             // 0x60
};

template <class T>
struct hkArray
{
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }

    T* m_data;                  // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0c
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject();
};

class hkcdSimdTree : public hkBaseObject
{
public:
    int countLeaves(int nodeIndex, bool recurse) const;

    hkArray<hkcdSimdTreeNode> m_nodes;     // 0x08
};

// src: PC_PDB_2019 0x1418386f0
int hkcdSimdTree::countLeaves(int nodeIndex, bool recurse) const
{
    const hkcdSimdTreeNode& node = m_nodes[nodeIndex];
    int count = 0;
    for (int i = 0; i < 4; i++)
    {
        uint32_t child = node.m_data[i];
        if (child & 1)
        {
            count++;
        }
        else if (child && recurse)
        {
            count += countLeaves(child >> 1, true);
        }
    }
    return count;
}
}   // namespace ns_hkcdSimdTree_countLeaves_int_bool

// @f4 0x141838770
namespace ns_hkcdSimdTree_countLeaves_hkArray_int_hkContainerHeapAllocator {
struct hkResult
{
    hkResult() {}
    int m_enum;
};

class hkMemoryAllocator;
class hkContainerHeapAllocator;

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

namespace hkArrayUtil
{
    hkResult hkArrayUtil_reserve(hkMemoryAllocator& alloc, void* array, int capacity, int sizeElem);   // hkArrayUtil::_reserve
}

template <class T>
struct hkArray
{
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    T* begin() { return m_data; }
    void clear() { m_size = 0; }

    void _setSize(int n)
    {
        int cap = getCapacity();
        if (cap < n)
        {
            int cap2 = 2 * cap;
            int newCap = (n < cap2) ? cap2 : n;
            hkArrayUtil::hkArrayUtil_reserve(hkContainerHeapAllocator_s_alloc, this, newCap, sizeof(T));
        }
    }

    void setSize(int n, const T& fill)
    {
        _setSize(n);
        int old = m_size;
        int diff = n - old;
        T* p = m_data + old;
        for (int i = 0; i < diff; ++i)
            p[i] = fill;
        m_size = n;
    }

    T* m_data;                  // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0c
};

struct hkcdSimdTreeNodes { char pad[0x70]; };

int hkcdSimdTreeUtils_countLeavesRecurse(const hkcdSimdTreeNodes* nodes, int nodeIndex, int* counters);   // hkcdSimdTreeUtils::countLeavesRecurse

class hkBaseObject
{
public:
    virtual ~hkBaseObject();
};

class hkcdSimdTree : public hkBaseObject
{
public:
    void countLeaves(hkArray<int>& counters) const;

    hkArray<hkcdSimdTreeNodes> m_nodes;     // 0x08
};

// src: PC_PDB_2019 0x141838770
void hkcdSimdTree::countLeaves(hkArray<int>& counters) const
{
    counters.clear();
    int numNodes = m_nodes.m_size;
    counters.setSize(numNodes, 0);
    int* data = counters.begin();
    *data = hkcdSimdTreeUtils_countLeavesRecurse(m_nodes.m_data, 1, data);
}
}   // namespace ns_hkcdSimdTree_countLeaves_hkArray_int_hkContainerHeapAllocator

// @f4 0x141838ac0
namespace ns_hkcdDynamicSimdTree_clear {
struct HashSlot;
struct HashTable;

struct State {
    uint32_t* data;
    int32_t count;
    int32_t flags;
};

struct Owner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint32_t unk24;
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
    uint64_t unk120;
    uint64_t unk128;
    uint32_t unk130;
    uint32_t unk134;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    State* state;
    uint64_t unk240;
    uint32_t* array;
    int32_t arrayCount;
    uint32_t unk254;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint32_t unk280;
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

void hkcdSimdTree_clear(Owner* owner);
void hkArrayUtil_reserve(HashSlot*,void*,HashTable*,int,int);

void hkcdDynamicSimdTree_clear(Owner* owner, bool flag)
{
    hkcdSimdTree_clear(owner);

    owner->unk130 = 0;
    State* state = (State *)(&owner->state);
    state->count = 0;

    int32_t flags = (&state->flags)[0] & 0x3fffffff;
    if (flags < 2) {
        int32_t doubled = flags * 2;
        int32_t count = 2;
        if (doubled > count)
            count = doubled;
        uint32_t local;
        hkArrayUtil_reserve((HashSlot*)&local, reinterpret_cast<uint8_t*>(&hkContainerHeapAllocator_s_alloc), (HashTable*)state, count, 4);
    }

    (&state->count)[0] = 2;
    uint32_t* buffer = state->data;
    *buffer = 0;
    buffer = state->data;
    buffer[1] = 0;

    if (!flag) {
        owner->arrayCount = 0;
        owner->unk20 = 0;
    }

    for (int32_t i = 0; i < owner->arrayCount; i++)
        owner->array[i] = 0;

    owner->unk280 = 0;
}
}   // namespace ns_hkcdDynamicSimdTree_clear

// @f4 0x141838ba0
namespace ns_hkcdDynamicSimdTree_reserveLeaves {
struct Elem70_838ba0 {
    char pad[0x70];
};

struct Obj {
    char pad[8];
    hkArray<Elem70_838ba0> m_arr8;
    char pad2[0x238 - 0x18];
    hkArray<int> m_arr238;
    hkArray<int> m_arr248;

    void hkcdDynamicSimdTree_reserveLeaves(int n, bool resizeFlag);
};

void Obj::hkcdDynamicSimdTree_reserveLeaves(int n, bool resizeFlag) {
    m_arr8.reserve(n + 2);
    m_arr238.reserve(m_arr8.getCapacity());
    int oldSize = m_arr248.getSize();
    if (resizeFlag) {
        m_arr248.setSize(n);
    } else {
        m_arr248.reserve(n);
    }
    for (int i = oldSize; i < m_arr248.getSize(); ++i) {
        m_arr248[i] = 0;
    }
}
}   // namespace ns_hkcdDynamicSimdTree_reserveLeaves

// @f4 0x141838d00
namespace ns_hkcdDynamicSimdTree_allocateLeaf {
// src: PC_PDB_2019 0x141838d00

template <int N>
struct hkIntInplaceArray : hkArray<int, hkContainerHeapAllocator> {
    int storage[N];
};

struct hkcdDynamicSimdTree {
    char pad[0x18];
    hkIntInplaceArray<64> m_freeLeaves;
    hkIntInplaceArray<64> m_freeNodes;
    hkArray<int, hkContainerHeapAllocator> m_nodesParents;
    hkArray<int, hkContainerHeapAllocator> m_leavesLocations;

    int allocateLeaf();
};

int hkcdDynamicSimdTree::allocateLeaf()
{
    int index;
    if (m_freeLeaves.getSize()) {
        index = m_freeLeaves.back();
        m_freeLeaves.popBack();
    } else {
        index = m_leavesLocations.getSize();
        m_leavesLocations.expandOne();
    }
    m_leavesLocations[index] = 0;
    return index;
}
}   // namespace ns_hkcdDynamicSimdTree_allocateLeaf

// @f4 0x141838d90
namespace ns_hkcdDynamicSimdTree_releaseLeaf {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
};

// The heap allocator behind hkContainerHeapAllocator (unnamed in the symbol map).
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

class hkArrayUtil {
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

template <typename T, typename Allocator>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T& operator[](int i) { return m_data[i]; }

    static void construct(T* p, int n, const T& e)
    {
        for (int i = 0; i < n; ++i)
            p[i] = e;
    }

    void pushBack(const T& t)
    {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(Allocator::get(), this, sizeof(T));
        construct(m_data + m_size, 1, t);
        m_size++;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, int N, typename Allocator>
class hkInplaceArray : public hkArray<T, Allocator> {
public:
    T m_storage[N];
};

class hkcdSimdTree {
public:
    void* m_nodes[2];
    int m_root;
    int m_pad;
};

class hkcdDynamicSimdTree : public hkcdSimdTree {
public:
    // Where a node or leaf sits in the tree: zero means nowhere.
    struct Location {
        void clear() { m_data = 0; }
        unsigned int m_data;
    };

    void releaseLeaf(int leaf);

    hkInplaceArray<int, 64, hkContainerHeapAllocator> m_freeLeaves;             // 18
    hkInplaceArray<int, 64, hkContainerHeapAllocator> m_freeNodes;              // 128
    hkArray<Location, hkContainerHeapAllocator> m_nodesParents;                 // 238
    hkArray<Location, hkContainerHeapAllocator> m_leavesLocations;              // 248
    char m_allocationLock[0x28];                                                // 258
    int m_numAllocations;                                                       // 280
};

// src: PC_PDB_2019 0x141838d90
void hkcdDynamicSimdTree::releaseLeaf(int leaf)
{
    m_leavesLocations[leaf].clear();
    m_freeLeaves.pushBack(leaf);
}
}   // namespace ns_hkcdDynamicSimdTree_releaseLeaf

// @f4 0x14183abd0
namespace ns_hkcdDynamicSimdTree_releaseThreadContexts {
class hkMemoryAllocator { public: virtual void v0(); };
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

template <typename T> struct hkArrayBase {
    void _append(hkMemoryAllocator& alloc, const T* src, int numElems);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, int N> struct hkInplaceArray : public hkArrayBase<T> {
    T m_storage[N];
};

struct hkcdSimdTree { char pad[0x18]; };

struct hkcdDynamicSimdTree : public hkcdSimdTree
{
    struct ThreadContext : public hkInplaceArray<int, 64> {};
    void releaseThreadContexts(ThreadContext* contexts, int numContexts);
    char pad0[0x128 - 0x18];
    hkInplaceArray<int, 64> m_freeNodes;
};

// src: PC_PDB_2019 0x14183abd0
void hkcdDynamicSimdTree::releaseThreadContexts(ThreadContext* contexts, int numContexts)
{
    for (int i = 0; i < numContexts; i++)
    {
        m_freeNodes._append(hkContainerHeapAllocator_s_alloc, contexts[i].m_data, contexts[i].m_size);
        contexts[i].m_size = 0;
    }
}
}   // namespace ns_hkcdDynamicSimdTree_releaseThreadContexts

// @f4 0x14183ae30
namespace ns_hkcdSimdTreeUtils_countLeavesRecurse {
struct Object
{
    uint32_t flags;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
    uint32_t unk34;
    uint32_t unk38;
    uint32_t unk3c;
    uint32_t unk40;
    uint32_t unk44;
    uint32_t unk48;
    uint32_t unk4c;
    uint32_t unk50;
    uint32_t unk54;
    uint32_t unk58;
    uint32_t unk5c;
    uint32_t unk60;
    uint32_t unk64;
    uint32_t unk68;
    uint32_t unk6c;
};

struct Table
{
    uint8_t unk00[0x60];
    Object entries[1];
};

int hkcdSimdTreeUtils_countLeavesRecurse(Table* table, int index, int* out);

int hkcdSimdTreeUtils_countLeavesRecurse(Table* table, int index, int* out)
{
    int total = 0;
    Object* entry = &table->entries[index];
    for (int i = 0; i < 4; ++i)
    {
        uint32_t flags = entry->flags;
        if (flags != 0)
        {
            if ((flags & 1) != 0)
            {
                ++total;
            }
            else
            {
                total += hkcdSimdTreeUtils_countLeavesRecurse(table, (int)(flags >> 1), out);
            }
        }
        entry = (Object*)((uint32_t*)entry + 1);
    }
    out[index] = total;
    return total;
}
}   // namespace ns_hkcdSimdTreeUtils_countLeavesRecurse

// @f4 0x14183aeb0
namespace ns_hkcdSimdTreeUtils_getMaxDepth {
namespace hkcdSimdTree {
struct Node {
    unsigned char data[112];
};
}

struct hkcdSimdTreeUtils {
    static int getMaxDepth(hkcdSimdTree::Node const* nodes, int nodeIndex, int depth);
};

int hkcdSimdTreeUtils::getMaxDepth(hkcdSimdTree::Node const* nodes, int nodeIndex, int depth)
{
    hkcdSimdTree::Node const* node = nodes + nodeIndex;
    int32_t maxDepth = depth;
    for (int i = 0; i < 4; ++i) {
        uint32_t child = *(uint32_t const*)((uint8_t const*)node + 0x60 + i * 4);
        if (child == 0)
            continue;
        if (0U != (1U & child))
            continue;
        int childDepth = getMaxDepth(nodes, (int)(child >> 1), depth + 1);
        maxDepth = maxDepth > childDepth ? maxDepth : childDepth;
    }
    return maxDepth;
}
}   // namespace ns_hkcdSimdTreeUtils_getMaxDepth

// @f4 0x14183af40
#pragma push_macro("IREFIT_GET_INLINE")
#pragma push_macro("IREFIT_NODE_INLINE")
#pragma push_macro("IREFIT_OP_INLINE")
#pragma push_macro("g_vectordConstants")
#pragma push_macro("g_vectorfConstants")
namespace ns_hkcdSimdTreeUtils_Build_IRefit_getAabb_hkcdSimdTree {
// src: PC_PDB_2019 0x14183af40
#define IREFIT_OP_INLINE __forceinline
#define IREFIT_GET_INLINE
#define IREFIT_NODE_INLINE __forceinline
#define g_vectorfConstants g_vectorfConstants_2
#define g_vectordConstants g_vectordConstants_2

struct hkAabb16 {
    hkUint16 m_min[3];
    hkUint16 m_key;
    hkUint16 m_max[3];
    hkUint16 m_key1;
};

class hkIntSpaceUtil {
public:
    __forceinline void restoreAabb(const hkAabb16& aabbI, hkAabb& aabbOut) const
    {
        hkIntVector iv;
        iv.load<4>(reinterpret_cast<const hkUint32*>(&aabbI));
        hkIntVector zero;
        zero.setZero();
        hkIntVector miI, maI;
        miI.setCombineHead16To32(zero, iv);
        maI.setCombineTail16To32(zero, iv);
        hkVector4f mi, ma;
        miI.convertS32ToF32(mi);
        maI.convertS32ToF32(ma);
        mi.mul(m_bitScaleInv);
        mi.sub(m_bitOffsetLow);
        ma.mul(m_bitScaleInv);
        ma.sub(m_bitOffsetLow);
        aabbOut.m_min = mi;
        aabbOut.m_max = ma;
    }

    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

struct hkcdFourAabb {
    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree {
    struct ICustomRefit {
        virtual ~ICustomRefit();
        virtual void getLeafAabb(hkUint32 leafKey, hkAabb* aabb) const = 0;
    };

    struct Node : public hkcdFourAabb {
        enum {
            FLAGS_IS_LEAF = 1
        };

        __forceinline void getCompoundAabb(hkAabb* __restrict aabb) const
        {
            const hkSimdFloat32 z0 = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
            aabb->m_min.set(m_lx.horizontalMin<4>(), m_ly.horizontalMin<4>(), m_lz.horizontalMin<4>(), z0);
            aabb->m_max.set(m_hx.horizontalMax<4>(), m_hy.horizontalMax<4>(), m_hz.horizontalMax<4>(), z0);
        }

        hkUint32 m_data[4];
    };
};

namespace hkcdSimdTreeUtils {
namespace Build {

struct GetLeafAabbFromAabbs {
    const hkAabb* m_aabbs;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        *aabb = m_aabbs[leafIdx];
    }
};

struct GetLeafAabbFromAabbs16 {
    const hkIntSpaceUtil m_intSpace;
    const hkUint8* m_aabbs;
    const int m_stride;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkAabb16* aabb16 = reinterpret_cast<const hkAabb16*>(m_aabbs + leafIdx * static_cast<hkUint32>(m_stride));
        m_intSpace.restoreAabb(*aabb16, *aabb);
    }
};

struct GetLeafAabbFromICustomRefit {
    const hkcdSimdTree::ICustomRefit* m_customRefit;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        m_customRefit->getLeafAabb(leafIdx, aabb);
    }
};

struct GetLeafAabbFromSpheres {
    const hkVector4f* m_spheres;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkVector4f s = m_spheres[leafIdx];
        const hkSimdFloat32 r = s.getW();
        aabb->m_min.setSub(s, r);
        aabb->m_max.setAdd(s, r);
    }
};

struct IRefit {
    virtual ~IRefit();

    template <typename TGetLeafAabb>
    struct GetClusterAabb {
        const TGetLeafAabb m_getLeafAabb;
        const hkVector4f* m_points;
        const int m_log2ClusterSize;
        const hkUint32 m_clusterSizeMask;

        IREFIT_OP_INLINE void operator()(hkUint32 cluster, hkAabb* __restrict aabb) const
        {
            const int clusterSize = static_cast<int>(cluster & m_clusterSizeMask) + 1;
            const int clusterOrigin = static_cast<int>(cluster >> m_log2ClusterSize);
            m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin].getInt24W()), aabb);
            for (int i = 1; i < clusterSize; ++i) {
                hkAabb tmp;
                m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin + i].getInt24W()), &tmp);
                aabb->includeAabb(tmp);
            }
        }
    };

protected:
    template <int IDX, typename TGetLeafAabb>
    static IREFIT_GET_INLINE void __cdecl _getAabb(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node,
        hkAabb* __restrict aabb)
    {
        const hkUint32 d = node->m_data[IDX];
        if (d != 0) {
            if (d & 1) {
                getLeafAabb(d >> 1, aabb);
            } else {
                const hkcdSimdTree::Node* __restrict child = nodes + (d >> 1);
                child->getCompoundAabb(aabb);
            }
        } else {
            aabb->setEmpty();
        }
    }

    template <typename TGetLeafAabb>
    static IREFIT_NODE_INLINE void __cdecl _refitNode(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node)
    {
        hkAabb aabb0, aabb1, aabb2, aabb3;
        _getAabb<0>(getLeafAabb, nodes, node, &aabb0);
        _getAabb<1>(getLeafAabb, nodes, node, &aabb1);
        _getAabb<2>(getLeafAabb, nodes, node, &aabb2);
        _getAabb<3>(getLeafAabb, nodes, node, &aabb3);

        hkVector4UtilImpl<float>::transpose(aabb0.m_min, aabb1.m_min, aabb2.m_min, aabb3.m_min);
        hkVector4UtilImpl<float>::transpose(aabb0.m_max, aabb1.m_max, aabb2.m_max, aabb3.m_max);

        node->m_lx = aabb0.m_min;
        node->m_ly = aabb1.m_min;
        node->m_lz = aabb2.m_min;
        node->m_hx = aabb0.m_max;
        node->m_hy = aabb1.m_max;
        node->m_hz = aabb2.m_max;
    }

    template <typename TGetLeafAabb>
    static void __cdecl _refitBranch(
        const TGetLeafAabb& getLeafAabb,
        hkcdSimdTree::Node* __restrict nodes,
        int firstNode,
        int numNodes)
    {
        if (numNodes > 0) {
            hkcdSimdTree::Node* stopNode = nodes + firstNode;
            hkcdSimdTree::Node* currentNode = stopNode + numNodes - 1;
            do {
                _refitNode(getLeafAabb, nodes, currentNode);
                --currentNode;
            } while (currentNode >= stopNode);
        }
    }
};

} // namespace Build
} // namespace hkcdSimdTreeUtils

template void hkcdSimdTreeUtils::Build::IRefit::_getAabb<1,hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs16> >(const hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs16> &, const hkcdSimdTree::Node*, hkcdSimdTree::Node* __restrict, hkAabb* __restrict);
}   // namespace ns_hkcdSimdTreeUtils_Build_IRefit_getAabb_hkcdSimdTree
#pragma pop_macro("IREFIT_GET_INLINE")
#pragma pop_macro("IREFIT_NODE_INLINE")
#pragma pop_macro("IREFIT_OP_INLINE")
#pragma pop_macro("g_vectordConstants")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14183b2e0
#pragma push_macro("IREFIT_GET_INLINE")
#pragma push_macro("IREFIT_NODE_INLINE")
#pragma push_macro("IREFIT_OP_INLINE")
#pragma push_macro("g_vectordConstants")
#pragma push_macro("g_vectorfConstants")
namespace ns_hkcdSimdTreeUtils_Build_IRefit_getAabb_hkcdSimdTree_2 {
// src: PC_PDB_2019 0x14183b2e0
#define IREFIT_OP_INLINE __forceinline
#define IREFIT_GET_INLINE
#define IREFIT_NODE_INLINE __forceinline
#define g_vectorfConstants g_vectorfConstants_2
#define g_vectordConstants g_vectordConstants_2

struct hkAabb16 {
    hkUint16 m_min[3];
    hkUint16 m_key;
    hkUint16 m_max[3];
    hkUint16 m_key1;
};

class hkIntSpaceUtil {
public:
    __forceinline void restoreAabb(const hkAabb16& aabbI, hkAabb& aabbOut) const
    {
        hkIntVector iv;
        iv.load<4>(reinterpret_cast<const hkUint32*>(&aabbI));
        hkIntVector zero;
        zero.setZero();
        hkIntVector miI, maI;
        miI.setCombineHead16To32(zero, iv);
        maI.setCombineTail16To32(zero, iv);
        hkVector4f mi, ma;
        miI.convertS32ToF32(mi);
        maI.convertS32ToF32(ma);
        mi.mul(m_bitScaleInv);
        mi.sub(m_bitOffsetLow);
        ma.mul(m_bitScaleInv);
        ma.sub(m_bitOffsetLow);
        aabbOut.m_min = mi;
        aabbOut.m_max = ma;
    }

    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

struct hkcdFourAabb {
    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree {
    struct ICustomRefit {
        virtual ~ICustomRefit();
        virtual void getLeafAabb(hkUint32 leafKey, hkAabb* aabb) const = 0;
    };

    struct Node : public hkcdFourAabb {
        enum {
            FLAGS_IS_LEAF = 1
        };

        __forceinline void getCompoundAabb(hkAabb* __restrict aabb) const
        {
            const hkSimdFloat32 z0 = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
            aabb->m_min.set(m_lx.horizontalMin<4>(), m_ly.horizontalMin<4>(), m_lz.horizontalMin<4>(), z0);
            aabb->m_max.set(m_hx.horizontalMax<4>(), m_hy.horizontalMax<4>(), m_hz.horizontalMax<4>(), z0);
        }

        hkUint32 m_data[4];
    };
};

namespace hkcdSimdTreeUtils {
namespace Build {

struct GetLeafAabbFromAabbs {
    const hkAabb* m_aabbs;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        *aabb = m_aabbs[leafIdx];
    }
};

struct GetLeafAabbFromAabbs16 {
    const hkIntSpaceUtil m_intSpace;
    const hkUint8* m_aabbs;
    const int m_stride;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkAabb16* aabb16 = reinterpret_cast<const hkAabb16*>(m_aabbs + leafIdx * static_cast<hkUint32>(m_stride));
        m_intSpace.restoreAabb(*aabb16, *aabb);
    }
};

struct GetLeafAabbFromICustomRefit {
    const hkcdSimdTree::ICustomRefit* m_customRefit;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        m_customRefit->getLeafAabb(leafIdx, aabb);
    }
};

struct GetLeafAabbFromSpheres {
    const hkVector4f* m_spheres;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkVector4f s = m_spheres[leafIdx];
        const hkSimdFloat32 r = s.getW();
        aabb->m_min.setSub(s, r);
        aabb->m_max.setAdd(s, r);
    }
};

struct IRefit {
    virtual ~IRefit();

    template <typename TGetLeafAabb>
    struct GetClusterAabb {
        const TGetLeafAabb m_getLeafAabb;
        const hkVector4f* m_points;
        const int m_log2ClusterSize;
        const hkUint32 m_clusterSizeMask;

        IREFIT_OP_INLINE void operator()(hkUint32 cluster, hkAabb* __restrict aabb) const
        {
            const int clusterSize = static_cast<int>(cluster & m_clusterSizeMask) + 1;
            const int clusterOrigin = static_cast<int>(cluster >> m_log2ClusterSize);
            m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin].getInt24W()), aabb);
            for (int i = 1; i < clusterSize; ++i) {
                hkAabb tmp;
                m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin + i].getInt24W()), &tmp);
                aabb->includeAabb(tmp);
            }
        }
    };

protected:
    template <int IDX, typename TGetLeafAabb>
    static IREFIT_GET_INLINE void __cdecl _getAabb(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node,
        hkAabb* __restrict aabb)
    {
        const hkUint32 d = node->m_data[IDX];
        if (d != 0) {
            if (d & 1) {
                getLeafAabb(d >> 1, aabb);
            } else {
                const hkcdSimdTree::Node* __restrict child = nodes + (d >> 1);
                child->getCompoundAabb(aabb);
            }
        } else {
            aabb->setEmpty();
        }
    }

    template <typename TGetLeafAabb>
    static IREFIT_NODE_INLINE void __cdecl _refitNode(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node)
    {
        hkAabb aabb0, aabb1, aabb2, aabb3;
        _getAabb<0>(getLeafAabb, nodes, node, &aabb0);
        _getAabb<1>(getLeafAabb, nodes, node, &aabb1);
        _getAabb<2>(getLeafAabb, nodes, node, &aabb2);
        _getAabb<3>(getLeafAabb, nodes, node, &aabb3);

        hkVector4UtilImpl<float>::transpose(aabb0.m_min, aabb1.m_min, aabb2.m_min, aabb3.m_min);
        hkVector4UtilImpl<float>::transpose(aabb0.m_max, aabb1.m_max, aabb2.m_max, aabb3.m_max);

        node->m_lx = aabb0.m_min;
        node->m_ly = aabb1.m_min;
        node->m_lz = aabb2.m_min;
        node->m_hx = aabb0.m_max;
        node->m_hy = aabb1.m_max;
        node->m_hz = aabb2.m_max;
    }

    template <typename TGetLeafAabb>
    static void __cdecl _refitBranch(
        const TGetLeafAabb& getLeafAabb,
        hkcdSimdTree::Node* __restrict nodes,
        int firstNode,
        int numNodes)
    {
        if (numNodes > 0) {
            hkcdSimdTree::Node* stopNode = nodes + firstNode;
            hkcdSimdTree::Node* currentNode = stopNode + numNodes - 1;
            do {
                _refitNode(getLeafAabb, nodes, currentNode);
                --currentNode;
            } while (currentNode >= stopNode);
        }
    }
};

} // namespace Build
} // namespace hkcdSimdTreeUtils

template void hkcdSimdTreeUtils::Build::IRefit::_getAabb<1,hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromICustomRefit> >(const hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromICustomRefit> &, const hkcdSimdTree::Node*, hkcdSimdTree::Node* __restrict, hkAabb* __restrict);
}   // namespace ns_hkcdSimdTreeUtils_Build_IRefit_getAabb_hkcdSimdTree_2
#pragma pop_macro("IREFIT_GET_INLINE")
#pragma pop_macro("IREFIT_NODE_INLINE")
#pragma pop_macro("IREFIT_OP_INLINE")
#pragma pop_macro("g_vectordConstants")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14183bb60
#pragma push_macro("IREFIT_GET_INLINE")
#pragma push_macro("IREFIT_NODE_INLINE")
#pragma push_macro("IREFIT_OP_INLINE")
#pragma push_macro("g_vectordConstants")
#pragma push_macro("g_vectorfConstants")
namespace ns_hkcdSimdTreeUtils_Build_IRefit_getAabb_hkcdSimdTree_3 {
// src: PC_PDB_2019 0x14183bb60
#define IREFIT_OP_INLINE __forceinline
#define IREFIT_GET_INLINE
#define IREFIT_NODE_INLINE __forceinline
#define g_vectorfConstants g_vectorfConstants_2
#define g_vectordConstants g_vectordConstants_2

struct hkAabb16 {
    hkUint16 m_min[3];
    hkUint16 m_key;
    hkUint16 m_max[3];
    hkUint16 m_key1;
};

class hkIntSpaceUtil {
public:
    __forceinline void restoreAabb(const hkAabb16& aabbI, hkAabb& aabbOut) const
    {
        hkIntVector iv;
        iv.load<4>(reinterpret_cast<const hkUint32*>(&aabbI));
        hkIntVector zero;
        zero.setZero();
        hkIntVector miI, maI;
        miI.setCombineHead16To32(zero, iv);
        maI.setCombineTail16To32(zero, iv);
        hkVector4f mi, ma;
        miI.convertS32ToF32(mi);
        maI.convertS32ToF32(ma);
        mi.mul(m_bitScaleInv);
        mi.sub(m_bitOffsetLow);
        ma.mul(m_bitScaleInv);
        ma.sub(m_bitOffsetLow);
        aabbOut.m_min = mi;
        aabbOut.m_max = ma;
    }

    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

struct hkcdFourAabb {
    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree {
    struct ICustomRefit {
        virtual ~ICustomRefit();
        virtual void getLeafAabb(hkUint32 leafKey, hkAabb* aabb) const = 0;
    };

    struct Node : public hkcdFourAabb {
        enum {
            FLAGS_IS_LEAF = 1
        };

        __forceinline void getCompoundAabb(hkAabb* __restrict aabb) const
        {
            const hkSimdFloat32 z0 = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
            aabb->m_min.set(m_lx.horizontalMin<4>(), m_ly.horizontalMin<4>(), m_lz.horizontalMin<4>(), z0);
            aabb->m_max.set(m_hx.horizontalMax<4>(), m_hy.horizontalMax<4>(), m_hz.horizontalMax<4>(), z0);
        }

        hkUint32 m_data[4];
    };
};

namespace hkcdSimdTreeUtils {
namespace Build {

struct GetLeafAabbFromAabbs {
    const hkAabb* m_aabbs;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        *aabb = m_aabbs[leafIdx];
    }
};

struct GetLeafAabbFromAabbs16 {
    const hkIntSpaceUtil m_intSpace;
    const hkUint8* m_aabbs;
    const int m_stride;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkAabb16* aabb16 = reinterpret_cast<const hkAabb16*>(m_aabbs + leafIdx * static_cast<hkUint32>(m_stride));
        m_intSpace.restoreAabb(*aabb16, *aabb);
    }
};

struct GetLeafAabbFromICustomRefit {
    const hkcdSimdTree::ICustomRefit* m_customRefit;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        m_customRefit->getLeafAabb(leafIdx, aabb);
    }
};

struct GetLeafAabbFromSpheres {
    const hkVector4f* m_spheres;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkVector4f s = m_spheres[leafIdx];
        const hkSimdFloat32 r = s.getW();
        aabb->m_min.setSub(s, r);
        aabb->m_max.setAdd(s, r);
    }
};

struct IRefit {
    virtual ~IRefit();

    template <typename TGetLeafAabb>
    struct GetClusterAabb {
        const TGetLeafAabb m_getLeafAabb;
        const hkVector4f* m_points;
        const int m_log2ClusterSize;
        const hkUint32 m_clusterSizeMask;

        IREFIT_OP_INLINE void operator()(hkUint32 cluster, hkAabb* __restrict aabb) const
        {
            const int clusterSize = static_cast<int>(cluster & m_clusterSizeMask) + 1;
            const int clusterOrigin = static_cast<int>(cluster >> m_log2ClusterSize);
            m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin].getInt24W()), aabb);
            for (int i = 1; i < clusterSize; ++i) {
                hkAabb tmp;
                m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin + i].getInt24W()), &tmp);
                aabb->includeAabb(tmp);
            }
        }
    };

protected:
    template <int IDX, typename TGetLeafAabb>
    static IREFIT_GET_INLINE void __cdecl _getAabb(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node,
        hkAabb* __restrict aabb)
    {
        const hkUint32 d = node->m_data[IDX];
        if (d != 0) {
            if (d & 1) {
                getLeafAabb(d >> 1, aabb);
            } else {
                const hkcdSimdTree::Node* __restrict child = nodes + (d >> 1);
                child->getCompoundAabb(aabb);
            }
        } else {
            aabb->setEmpty();
        }
    }

    template <typename TGetLeafAabb>
    static IREFIT_NODE_INLINE void __cdecl _refitNode(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node)
    {
        hkAabb aabb0, aabb1, aabb2, aabb3;
        _getAabb<0>(getLeafAabb, nodes, node, &aabb0);
        _getAabb<1>(getLeafAabb, nodes, node, &aabb1);
        _getAabb<2>(getLeafAabb, nodes, node, &aabb2);
        _getAabb<3>(getLeafAabb, nodes, node, &aabb3);

        hkVector4UtilImpl<float>::transpose(aabb0.m_min, aabb1.m_min, aabb2.m_min, aabb3.m_min);
        hkVector4UtilImpl<float>::transpose(aabb0.m_max, aabb1.m_max, aabb2.m_max, aabb3.m_max);

        node->m_lx = aabb0.m_min;
        node->m_ly = aabb1.m_min;
        node->m_lz = aabb2.m_min;
        node->m_hx = aabb0.m_max;
        node->m_hy = aabb1.m_max;
        node->m_hz = aabb2.m_max;
    }

    template <typename TGetLeafAabb>
    static void __cdecl _refitBranch(
        const TGetLeafAabb& getLeafAabb,
        hkcdSimdTree::Node* __restrict nodes,
        int firstNode,
        int numNodes)
    {
        if (numNodes > 0) {
            hkcdSimdTree::Node* stopNode = nodes + firstNode;
            hkcdSimdTree::Node* currentNode = stopNode + numNodes - 1;
            do {
                _refitNode(getLeafAabb, nodes, currentNode);
                --currentNode;
            } while (currentNode >= stopNode);
        }
    }
};

} // namespace Build
} // namespace hkcdSimdTreeUtils

template void hkcdSimdTreeUtils::Build::IRefit::_getAabb<2,hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs16> >(const hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs16> &, const hkcdSimdTree::Node*, hkcdSimdTree::Node* __restrict, hkAabb* __restrict);
}   // namespace ns_hkcdSimdTreeUtils_Build_IRefit_getAabb_hkcdSimdTree_3
#pragma pop_macro("IREFIT_GET_INLINE")
#pragma pop_macro("IREFIT_NODE_INLINE")
#pragma pop_macro("IREFIT_OP_INLINE")
#pragma pop_macro("g_vectordConstants")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14183bf00
#pragma push_macro("IREFIT_GET_INLINE")
#pragma push_macro("IREFIT_NODE_INLINE")
#pragma push_macro("IREFIT_OP_INLINE")
#pragma push_macro("g_vectordConstants")
#pragma push_macro("g_vectorfConstants")
namespace ns_hkcdSimdTreeUtils_Build_IRefit_getAabb_hkcdSimdTree_4 {
// src: PC_PDB_2019 0x14183bf00
#define IREFIT_OP_INLINE __forceinline
#define IREFIT_GET_INLINE
#define IREFIT_NODE_INLINE __forceinline
#define g_vectorfConstants g_vectorfConstants_2
#define g_vectordConstants g_vectordConstants_2

struct hkAabb16 {
    hkUint16 m_min[3];
    hkUint16 m_key;
    hkUint16 m_max[3];
    hkUint16 m_key1;
};

class hkIntSpaceUtil {
public:
    __forceinline void restoreAabb(const hkAabb16& aabbI, hkAabb& aabbOut) const
    {
        hkIntVector iv;
        iv.load<4>(reinterpret_cast<const hkUint32*>(&aabbI));
        hkIntVector zero;
        zero.setZero();
        hkIntVector miI, maI;
        miI.setCombineHead16To32(zero, iv);
        maI.setCombineTail16To32(zero, iv);
        hkVector4f mi, ma;
        miI.convertS32ToF32(mi);
        maI.convertS32ToF32(ma);
        mi.mul(m_bitScaleInv);
        mi.sub(m_bitOffsetLow);
        ma.mul(m_bitScaleInv);
        ma.sub(m_bitOffsetLow);
        aabbOut.m_min = mi;
        aabbOut.m_max = ma;
    }

    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

struct hkcdFourAabb {
    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree {
    struct ICustomRefit {
        virtual ~ICustomRefit();
        virtual void getLeafAabb(hkUint32 leafKey, hkAabb* aabb) const = 0;
    };

    struct Node : public hkcdFourAabb {
        enum {
            FLAGS_IS_LEAF = 1
        };

        __forceinline void getCompoundAabb(hkAabb* __restrict aabb) const
        {
            const hkSimdFloat32 z0 = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
            aabb->m_min.set(m_lx.horizontalMin<4>(), m_ly.horizontalMin<4>(), m_lz.horizontalMin<4>(), z0);
            aabb->m_max.set(m_hx.horizontalMax<4>(), m_hy.horizontalMax<4>(), m_hz.horizontalMax<4>(), z0);
        }

        hkUint32 m_data[4];
    };
};

namespace hkcdSimdTreeUtils {
namespace Build {

struct GetLeafAabbFromAabbs {
    const hkAabb* m_aabbs;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        *aabb = m_aabbs[leafIdx];
    }
};

struct GetLeafAabbFromAabbs16 {
    const hkIntSpaceUtil m_intSpace;
    const hkUint8* m_aabbs;
    const int m_stride;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkAabb16* aabb16 = reinterpret_cast<const hkAabb16*>(m_aabbs + leafIdx * static_cast<hkUint32>(m_stride));
        m_intSpace.restoreAabb(*aabb16, *aabb);
    }
};

struct GetLeafAabbFromICustomRefit {
    const hkcdSimdTree::ICustomRefit* m_customRefit;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        m_customRefit->getLeafAabb(leafIdx, aabb);
    }
};

struct GetLeafAabbFromSpheres {
    const hkVector4f* m_spheres;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkVector4f s = m_spheres[leafIdx];
        const hkSimdFloat32 r = s.getW();
        aabb->m_min.setSub(s, r);
        aabb->m_max.setAdd(s, r);
    }
};

struct IRefit {
    virtual ~IRefit();

    template <typename TGetLeafAabb>
    struct GetClusterAabb {
        const TGetLeafAabb m_getLeafAabb;
        const hkVector4f* m_points;
        const int m_log2ClusterSize;
        const hkUint32 m_clusterSizeMask;

        IREFIT_OP_INLINE void operator()(hkUint32 cluster, hkAabb* __restrict aabb) const
        {
            const int clusterSize = static_cast<int>(cluster & m_clusterSizeMask) + 1;
            const int clusterOrigin = static_cast<int>(cluster >> m_log2ClusterSize);
            m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin].getInt24W()), aabb);
            for (int i = 1; i < clusterSize; ++i) {
                hkAabb tmp;
                m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin + i].getInt24W()), &tmp);
                aabb->includeAabb(tmp);
            }
        }
    };

protected:
    template <int IDX, typename TGetLeafAabb>
    static IREFIT_GET_INLINE void __cdecl _getAabb(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node,
        hkAabb* __restrict aabb)
    {
        const hkUint32 d = node->m_data[IDX];
        if (d != 0) {
            if (d & 1) {
                getLeafAabb(d >> 1, aabb);
            } else {
                const hkcdSimdTree::Node* __restrict child = nodes + (d >> 1);
                child->getCompoundAabb(aabb);
            }
        } else {
            aabb->setEmpty();
        }
    }

    template <typename TGetLeafAabb>
    static IREFIT_NODE_INLINE void __cdecl _refitNode(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node)
    {
        hkAabb aabb0, aabb1, aabb2, aabb3;
        _getAabb<0>(getLeafAabb, nodes, node, &aabb0);
        _getAabb<1>(getLeafAabb, nodes, node, &aabb1);
        _getAabb<2>(getLeafAabb, nodes, node, &aabb2);
        _getAabb<3>(getLeafAabb, nodes, node, &aabb3);

        hkVector4UtilImpl<float>::transpose(aabb0.m_min, aabb1.m_min, aabb2.m_min, aabb3.m_min);
        hkVector4UtilImpl<float>::transpose(aabb0.m_max, aabb1.m_max, aabb2.m_max, aabb3.m_max);

        node->m_lx = aabb0.m_min;
        node->m_ly = aabb1.m_min;
        node->m_lz = aabb2.m_min;
        node->m_hx = aabb0.m_max;
        node->m_hy = aabb1.m_max;
        node->m_hz = aabb2.m_max;
    }

    template <typename TGetLeafAabb>
    static void __cdecl _refitBranch(
        const TGetLeafAabb& getLeafAabb,
        hkcdSimdTree::Node* __restrict nodes,
        int firstNode,
        int numNodes)
    {
        if (numNodes > 0) {
            hkcdSimdTree::Node* stopNode = nodes + firstNode;
            hkcdSimdTree::Node* currentNode = stopNode + numNodes - 1;
            do {
                _refitNode(getLeafAabb, nodes, currentNode);
                --currentNode;
            } while (currentNode >= stopNode);
        }
    }
};

} // namespace Build
} // namespace hkcdSimdTreeUtils

template void hkcdSimdTreeUtils::Build::IRefit::_getAabb<2,hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromICustomRefit> >(const hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromICustomRefit> &, const hkcdSimdTree::Node*, hkcdSimdTree::Node* __restrict, hkAabb* __restrict);
}   // namespace ns_hkcdSimdTreeUtils_Build_IRefit_getAabb_hkcdSimdTree_4
#pragma pop_macro("IREFIT_GET_INLINE")
#pragma pop_macro("IREFIT_NODE_INLINE")
#pragma pop_macro("IREFIT_OP_INLINE")
#pragma pop_macro("g_vectordConstants")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14183c780
#pragma push_macro("IREFIT_GET_INLINE")
#pragma push_macro("IREFIT_NODE_INLINE")
#pragma push_macro("IREFIT_OP_INLINE")
#pragma push_macro("g_vectordConstants")
#pragma push_macro("g_vectorfConstants")
namespace ns_hkcdSimdTreeUtils_Build_IRefit_getAabb_hkcdSimdTree_5 {
// src: PC_PDB_2019 0x14183c780
#define IREFIT_OP_INLINE __forceinline
#define IREFIT_GET_INLINE
#define IREFIT_NODE_INLINE __forceinline
#define g_vectorfConstants g_vectorfConstants_2
#define g_vectordConstants g_vectordConstants_2

struct hkAabb16 {
    hkUint16 m_min[3];
    hkUint16 m_key;
    hkUint16 m_max[3];
    hkUint16 m_key1;
};

class hkIntSpaceUtil {
public:
    __forceinline void restoreAabb(const hkAabb16& aabbI, hkAabb& aabbOut) const
    {
        hkIntVector iv;
        iv.load<4>(reinterpret_cast<const hkUint32*>(&aabbI));
        hkIntVector zero;
        zero.setZero();
        hkIntVector miI, maI;
        miI.setCombineHead16To32(zero, iv);
        maI.setCombineTail16To32(zero, iv);
        hkVector4f mi, ma;
        miI.convertS32ToF32(mi);
        maI.convertS32ToF32(ma);
        mi.mul(m_bitScaleInv);
        mi.sub(m_bitOffsetLow);
        ma.mul(m_bitScaleInv);
        ma.sub(m_bitOffsetLow);
        aabbOut.m_min = mi;
        aabbOut.m_max = ma;
    }

    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

struct hkcdFourAabb {
    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree {
    struct ICustomRefit {
        virtual ~ICustomRefit();
        virtual void getLeafAabb(hkUint32 leafKey, hkAabb* aabb) const = 0;
    };

    struct Node : public hkcdFourAabb {
        enum {
            FLAGS_IS_LEAF = 1
        };

        __forceinline void getCompoundAabb(hkAabb* __restrict aabb) const
        {
            const hkSimdFloat32 z0 = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
            aabb->m_min.set(m_lx.horizontalMin<4>(), m_ly.horizontalMin<4>(), m_lz.horizontalMin<4>(), z0);
            aabb->m_max.set(m_hx.horizontalMax<4>(), m_hy.horizontalMax<4>(), m_hz.horizontalMax<4>(), z0);
        }

        hkUint32 m_data[4];
    };
};

namespace hkcdSimdTreeUtils {
namespace Build {

struct GetLeafAabbFromAabbs {
    const hkAabb* m_aabbs;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        *aabb = m_aabbs[leafIdx];
    }
};

struct GetLeafAabbFromAabbs16 {
    const hkIntSpaceUtil m_intSpace;
    const hkUint8* m_aabbs;
    const int m_stride;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkAabb16* aabb16 = reinterpret_cast<const hkAabb16*>(m_aabbs + leafIdx * static_cast<hkUint32>(m_stride));
        m_intSpace.restoreAabb(*aabb16, *aabb);
    }
};

struct GetLeafAabbFromICustomRefit {
    const hkcdSimdTree::ICustomRefit* m_customRefit;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        m_customRefit->getLeafAabb(leafIdx, aabb);
    }
};

struct GetLeafAabbFromSpheres {
    const hkVector4f* m_spheres;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkVector4f s = m_spheres[leafIdx];
        const hkSimdFloat32 r = s.getW();
        aabb->m_min.setSub(s, r);
        aabb->m_max.setAdd(s, r);
    }
};

struct IRefit {
    virtual ~IRefit();

    template <typename TGetLeafAabb>
    struct GetClusterAabb {
        const TGetLeafAabb m_getLeafAabb;
        const hkVector4f* m_points;
        const int m_log2ClusterSize;
        const hkUint32 m_clusterSizeMask;

        IREFIT_OP_INLINE void operator()(hkUint32 cluster, hkAabb* __restrict aabb) const
        {
            const int clusterSize = static_cast<int>(cluster & m_clusterSizeMask) + 1;
            const int clusterOrigin = static_cast<int>(cluster >> m_log2ClusterSize);
            m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin].getInt24W()), aabb);
            for (int i = 1; i < clusterSize; ++i) {
                hkAabb tmp;
                m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin + i].getInt24W()), &tmp);
                aabb->includeAabb(tmp);
            }
        }
    };

protected:
    template <int IDX, typename TGetLeafAabb>
    static IREFIT_GET_INLINE void __cdecl _getAabb(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node,
        hkAabb* __restrict aabb)
    {
        const hkUint32 d = node->m_data[IDX];
        if (d != 0) {
            if (d & 1) {
                getLeafAabb(d >> 1, aabb);
            } else {
                const hkcdSimdTree::Node* __restrict child = nodes + (d >> 1);
                child->getCompoundAabb(aabb);
            }
        } else {
            aabb->setEmpty();
        }
    }

    template <typename TGetLeafAabb>
    static IREFIT_NODE_INLINE void __cdecl _refitNode(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node)
    {
        hkAabb aabb0, aabb1, aabb2, aabb3;
        _getAabb<0>(getLeafAabb, nodes, node, &aabb0);
        _getAabb<1>(getLeafAabb, nodes, node, &aabb1);
        _getAabb<2>(getLeafAabb, nodes, node, &aabb2);
        _getAabb<3>(getLeafAabb, nodes, node, &aabb3);

        hkVector4UtilImpl<float>::transpose(aabb0.m_min, aabb1.m_min, aabb2.m_min, aabb3.m_min);
        hkVector4UtilImpl<float>::transpose(aabb0.m_max, aabb1.m_max, aabb2.m_max, aabb3.m_max);

        node->m_lx = aabb0.m_min;
        node->m_ly = aabb1.m_min;
        node->m_lz = aabb2.m_min;
        node->m_hx = aabb0.m_max;
        node->m_hy = aabb1.m_max;
        node->m_hz = aabb2.m_max;
    }

    template <typename TGetLeafAabb>
    static void __cdecl _refitBranch(
        const TGetLeafAabb& getLeafAabb,
        hkcdSimdTree::Node* __restrict nodes,
        int firstNode,
        int numNodes)
    {
        if (numNodes > 0) {
            hkcdSimdTree::Node* stopNode = nodes + firstNode;
            hkcdSimdTree::Node* currentNode = stopNode + numNodes - 1;
            do {
                _refitNode(getLeafAabb, nodes, currentNode);
                --currentNode;
            } while (currentNode >= stopNode);
        }
    }
};

} // namespace Build
} // namespace hkcdSimdTreeUtils

template void hkcdSimdTreeUtils::Build::IRefit::_getAabb<3,hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs16> >(const hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs16> &, const hkcdSimdTree::Node*, hkcdSimdTree::Node* __restrict, hkAabb* __restrict);
}   // namespace ns_hkcdSimdTreeUtils_Build_IRefit_getAabb_hkcdSimdTree_5
#pragma pop_macro("IREFIT_GET_INLINE")
#pragma pop_macro("IREFIT_NODE_INLINE")
#pragma pop_macro("IREFIT_OP_INLINE")
#pragma pop_macro("g_vectordConstants")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14183cb20
#pragma push_macro("IREFIT_GET_INLINE")
#pragma push_macro("IREFIT_NODE_INLINE")
#pragma push_macro("IREFIT_OP_INLINE")
#pragma push_macro("g_vectordConstants")
#pragma push_macro("g_vectorfConstants")
namespace ns_hkcdSimdTreeUtils_Build_IRefit_getAabb_hkcdSimdTree_6 {
// src: PC_PDB_2019 0x14183cb20
#define IREFIT_OP_INLINE __forceinline
#define IREFIT_GET_INLINE
#define IREFIT_NODE_INLINE __forceinline
#define g_vectorfConstants g_vectorfConstants_2
#define g_vectordConstants g_vectordConstants_2

struct hkAabb16 {
    hkUint16 m_min[3];
    hkUint16 m_key;
    hkUint16 m_max[3];
    hkUint16 m_key1;
};

class hkIntSpaceUtil {
public:
    __forceinline void restoreAabb(const hkAabb16& aabbI, hkAabb& aabbOut) const
    {
        hkIntVector iv;
        iv.load<4>(reinterpret_cast<const hkUint32*>(&aabbI));
        hkIntVector zero;
        zero.setZero();
        hkIntVector miI, maI;
        miI.setCombineHead16To32(zero, iv);
        maI.setCombineTail16To32(zero, iv);
        hkVector4f mi, ma;
        miI.convertS32ToF32(mi);
        maI.convertS32ToF32(ma);
        mi.mul(m_bitScaleInv);
        mi.sub(m_bitOffsetLow);
        ma.mul(m_bitScaleInv);
        ma.sub(m_bitOffsetLow);
        aabbOut.m_min = mi;
        aabbOut.m_max = ma;
    }

    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

struct hkcdFourAabb {
    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree {
    struct ICustomRefit {
        virtual ~ICustomRefit();
        virtual void getLeafAabb(hkUint32 leafKey, hkAabb* aabb) const = 0;
    };

    struct Node : public hkcdFourAabb {
        enum {
            FLAGS_IS_LEAF = 1
        };

        __forceinline void getCompoundAabb(hkAabb* __restrict aabb) const
        {
            const hkSimdFloat32 z0 = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
            aabb->m_min.set(m_lx.horizontalMin<4>(), m_ly.horizontalMin<4>(), m_lz.horizontalMin<4>(), z0);
            aabb->m_max.set(m_hx.horizontalMax<4>(), m_hy.horizontalMax<4>(), m_hz.horizontalMax<4>(), z0);
        }

        hkUint32 m_data[4];
    };
};

namespace hkcdSimdTreeUtils {
namespace Build {

struct GetLeafAabbFromAabbs {
    const hkAabb* m_aabbs;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        *aabb = m_aabbs[leafIdx];
    }
};

struct GetLeafAabbFromAabbs16 {
    const hkIntSpaceUtil m_intSpace;
    const hkUint8* m_aabbs;
    const int m_stride;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkAabb16* aabb16 = reinterpret_cast<const hkAabb16*>(m_aabbs + leafIdx * static_cast<hkUint32>(m_stride));
        m_intSpace.restoreAabb(*aabb16, *aabb);
    }
};

struct GetLeafAabbFromICustomRefit {
    const hkcdSimdTree::ICustomRefit* m_customRefit;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        m_customRefit->getLeafAabb(leafIdx, aabb);
    }
};

struct GetLeafAabbFromSpheres {
    const hkVector4f* m_spheres;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkVector4f s = m_spheres[leafIdx];
        const hkSimdFloat32 r = s.getW();
        aabb->m_min.setSub(s, r);
        aabb->m_max.setAdd(s, r);
    }
};

struct IRefit {
    virtual ~IRefit();

    template <typename TGetLeafAabb>
    struct GetClusterAabb {
        const TGetLeafAabb m_getLeafAabb;
        const hkVector4f* m_points;
        const int m_log2ClusterSize;
        const hkUint32 m_clusterSizeMask;

        IREFIT_OP_INLINE void operator()(hkUint32 cluster, hkAabb* __restrict aabb) const
        {
            const int clusterSize = static_cast<int>(cluster & m_clusterSizeMask) + 1;
            const int clusterOrigin = static_cast<int>(cluster >> m_log2ClusterSize);
            m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin].getInt24W()), aabb);
            for (int i = 1; i < clusterSize; ++i) {
                hkAabb tmp;
                m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin + i].getInt24W()), &tmp);
                aabb->includeAabb(tmp);
            }
        }
    };

protected:
    template <int IDX, typename TGetLeafAabb>
    static IREFIT_GET_INLINE void __cdecl _getAabb(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node,
        hkAabb* __restrict aabb)
    {
        const hkUint32 d = node->m_data[IDX];
        if (d != 0) {
            if (d & 1) {
                getLeafAabb(d >> 1, aabb);
            } else {
                const hkcdSimdTree::Node* __restrict child = nodes + (d >> 1);
                child->getCompoundAabb(aabb);
            }
        } else {
            aabb->setEmpty();
        }
    }

    template <typename TGetLeafAabb>
    static IREFIT_NODE_INLINE void __cdecl _refitNode(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node)
    {
        hkAabb aabb0, aabb1, aabb2, aabb3;
        _getAabb<0>(getLeafAabb, nodes, node, &aabb0);
        _getAabb<1>(getLeafAabb, nodes, node, &aabb1);
        _getAabb<2>(getLeafAabb, nodes, node, &aabb2);
        _getAabb<3>(getLeafAabb, nodes, node, &aabb3);

        hkVector4UtilImpl<float>::transpose(aabb0.m_min, aabb1.m_min, aabb2.m_min, aabb3.m_min);
        hkVector4UtilImpl<float>::transpose(aabb0.m_max, aabb1.m_max, aabb2.m_max, aabb3.m_max);

        node->m_lx = aabb0.m_min;
        node->m_ly = aabb1.m_min;
        node->m_lz = aabb2.m_min;
        node->m_hx = aabb0.m_max;
        node->m_hy = aabb1.m_max;
        node->m_hz = aabb2.m_max;
    }

    template <typename TGetLeafAabb>
    static void __cdecl _refitBranch(
        const TGetLeafAabb& getLeafAabb,
        hkcdSimdTree::Node* __restrict nodes,
        int firstNode,
        int numNodes)
    {
        if (numNodes > 0) {
            hkcdSimdTree::Node* stopNode = nodes + firstNode;
            hkcdSimdTree::Node* currentNode = stopNode + numNodes - 1;
            do {
                _refitNode(getLeafAabb, nodes, currentNode);
                --currentNode;
            } while (currentNode >= stopNode);
        }
    }
};

} // namespace Build
} // namespace hkcdSimdTreeUtils

template void hkcdSimdTreeUtils::Build::IRefit::_getAabb<3,hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromICustomRefit> >(const hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromICustomRefit> &, const hkcdSimdTree::Node*, hkcdSimdTree::Node* __restrict, hkAabb* __restrict);
}   // namespace ns_hkcdSimdTreeUtils_Build_IRefit_getAabb_hkcdSimdTree_6
#pragma pop_macro("IREFIT_GET_INLINE")
#pragma pop_macro("IREFIT_NODE_INLINE")
#pragma pop_macro("IREFIT_OP_INLINE")
#pragma pop_macro("g_vectordConstants")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14183d3a0
#pragma push_macro("IREFIT_GET_INLINE")
#pragma push_macro("IREFIT_NODE_INLINE")
#pragma push_macro("IREFIT_OP_INLINE")
#pragma push_macro("g_vectordConstants")
#pragma push_macro("g_vectorfConstants")
namespace ns_hkcdSimdTreeUtils_Build_IRefit_getAabb_hkcdSimdTree_7 {
// src: PC_PDB_2019 0x14183d3a0
#define IREFIT_OP_INLINE __forceinline
#define IREFIT_GET_INLINE
#define IREFIT_NODE_INLINE __forceinline
#define g_vectorfConstants g_vectorfConstants_2
#define g_vectordConstants g_vectordConstants_2

struct hkAabb16 {
    hkUint16 m_min[3];
    hkUint16 m_key;
    hkUint16 m_max[3];
    hkUint16 m_key1;
};

class hkIntSpaceUtil {
public:
    __forceinline void restoreAabb(const hkAabb16& aabbI, hkAabb& aabbOut) const
    {
        hkIntVector iv;
        iv.load<4>(reinterpret_cast<const hkUint32*>(&aabbI));
        hkIntVector zero;
        zero.setZero();
        hkIntVector miI, maI;
        miI.setCombineHead16To32(zero, iv);
        maI.setCombineTail16To32(zero, iv);
        hkVector4f mi, ma;
        miI.convertS32ToF32(mi);
        maI.convertS32ToF32(ma);
        mi.mul(m_bitScaleInv);
        mi.sub(m_bitOffsetLow);
        ma.mul(m_bitScaleInv);
        ma.sub(m_bitOffsetLow);
        aabbOut.m_min = mi;
        aabbOut.m_max = ma;
    }

    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

struct hkcdFourAabb {
    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree {
    struct ICustomRefit {
        virtual ~ICustomRefit();
        virtual void getLeafAabb(hkUint32 leafKey, hkAabb* aabb) const = 0;
    };

    struct Node : public hkcdFourAabb {
        enum {
            FLAGS_IS_LEAF = 1
        };

        __forceinline void getCompoundAabb(hkAabb* __restrict aabb) const
        {
            const hkSimdFloat32 z0 = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
            aabb->m_min.set(m_lx.horizontalMin<4>(), m_ly.horizontalMin<4>(), m_lz.horizontalMin<4>(), z0);
            aabb->m_max.set(m_hx.horizontalMax<4>(), m_hy.horizontalMax<4>(), m_hz.horizontalMax<4>(), z0);
        }

        hkUint32 m_data[4];
    };
};

namespace hkcdSimdTreeUtils {
namespace Build {

struct GetLeafAabbFromAabbs {
    const hkAabb* m_aabbs;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        *aabb = m_aabbs[leafIdx];
    }
};

struct GetLeafAabbFromAabbs16 {
    const hkIntSpaceUtil m_intSpace;
    const hkUint8* m_aabbs;
    const int m_stride;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkAabb16* aabb16 = reinterpret_cast<const hkAabb16*>(m_aabbs + leafIdx * static_cast<hkUint32>(m_stride));
        m_intSpace.restoreAabb(*aabb16, *aabb);
    }
};

struct GetLeafAabbFromICustomRefit {
    const hkcdSimdTree::ICustomRefit* m_customRefit;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        m_customRefit->getLeafAabb(leafIdx, aabb);
    }
};

struct GetLeafAabbFromSpheres {
    const hkVector4f* m_spheres;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkVector4f s = m_spheres[leafIdx];
        const hkSimdFloat32 r = s.getW();
        aabb->m_min.setSub(s, r);
        aabb->m_max.setAdd(s, r);
    }
};

struct IRefit {
    virtual ~IRefit();

    template <typename TGetLeafAabb>
    struct GetClusterAabb {
        const TGetLeafAabb m_getLeafAabb;
        const hkVector4f* m_points;
        const int m_log2ClusterSize;
        const hkUint32 m_clusterSizeMask;

        IREFIT_OP_INLINE void operator()(hkUint32 cluster, hkAabb* __restrict aabb) const
        {
            const int clusterSize = static_cast<int>(cluster & m_clusterSizeMask) + 1;
            const int clusterOrigin = static_cast<int>(cluster >> m_log2ClusterSize);
            m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin].getInt24W()), aabb);
            for (int i = 1; i < clusterSize; ++i) {
                hkAabb tmp;
                m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin + i].getInt24W()), &tmp);
                aabb->includeAabb(tmp);
            }
        }
    };

protected:
    template <int IDX, typename TGetLeafAabb>
    static IREFIT_GET_INLINE void __cdecl _getAabb(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node,
        hkAabb* __restrict aabb)
    {
        const hkUint32 d = node->m_data[IDX];
        if (d != 0) {
            if (d & 1) {
                getLeafAabb(d >> 1, aabb);
            } else {
                const hkcdSimdTree::Node* __restrict child = nodes + (d >> 1);
                child->getCompoundAabb(aabb);
            }
        } else {
            aabb->setEmpty();
        }
    }

    template <typename TGetLeafAabb>
    static IREFIT_NODE_INLINE void __cdecl _refitNode(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node)
    {
        hkAabb aabb0, aabb1, aabb2, aabb3;
        _getAabb<0>(getLeafAabb, nodes, node, &aabb0);
        _getAabb<1>(getLeafAabb, nodes, node, &aabb1);
        _getAabb<2>(getLeafAabb, nodes, node, &aabb2);
        _getAabb<3>(getLeafAabb, nodes, node, &aabb3);

        hkVector4UtilImpl<float>::transpose(aabb0.m_min, aabb1.m_min, aabb2.m_min, aabb3.m_min);
        hkVector4UtilImpl<float>::transpose(aabb0.m_max, aabb1.m_max, aabb2.m_max, aabb3.m_max);

        node->m_lx = aabb0.m_min;
        node->m_ly = aabb1.m_min;
        node->m_lz = aabb2.m_min;
        node->m_hx = aabb0.m_max;
        node->m_hy = aabb1.m_max;
        node->m_hz = aabb2.m_max;
    }

    template <typename TGetLeafAabb>
    static void __cdecl _refitBranch(
        const TGetLeafAabb& getLeafAabb,
        hkcdSimdTree::Node* __restrict nodes,
        int firstNode,
        int numNodes)
    {
        if (numNodes > 0) {
            hkcdSimdTree::Node* stopNode = nodes + firstNode;
            hkcdSimdTree::Node* currentNode = stopNode + numNodes - 1;
            do {
                _refitNode(getLeafAabb, nodes, currentNode);
                --currentNode;
            } while (currentNode >= stopNode);
        }
    }
};

} // namespace Build
} // namespace hkcdSimdTreeUtils

template void hkcdSimdTreeUtils::Build::IRefit::_getAabb<0,hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs16> >(const hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs16> &, const hkcdSimdTree::Node*, hkcdSimdTree::Node* __restrict, hkAabb* __restrict);
}   // namespace ns_hkcdSimdTreeUtils_Build_IRefit_getAabb_hkcdSimdTree_7
#pragma pop_macro("IREFIT_GET_INLINE")
#pragma pop_macro("IREFIT_NODE_INLINE")
#pragma pop_macro("IREFIT_OP_INLINE")
#pragma pop_macro("g_vectordConstants")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14183d740
#pragma push_macro("IREFIT_GET_INLINE")
#pragma push_macro("IREFIT_NODE_INLINE")
#pragma push_macro("IREFIT_OP_INLINE")
#pragma push_macro("g_vectordConstants")
#pragma push_macro("g_vectorfConstants")
namespace ns_hkcdSimdTreeUtils_Build_IRefit_getAabb_hkcdSimdTree_8 {
// src: PC_PDB_2019 0x14183d740
#define IREFIT_OP_INLINE __forceinline
#define IREFIT_GET_INLINE
#define IREFIT_NODE_INLINE __forceinline
#define g_vectorfConstants g_vectorfConstants_2
#define g_vectordConstants g_vectordConstants_2

struct hkAabb16 {
    hkUint16 m_min[3];
    hkUint16 m_key;
    hkUint16 m_max[3];
    hkUint16 m_key1;
};

class hkIntSpaceUtil {
public:
    __forceinline void restoreAabb(const hkAabb16& aabbI, hkAabb& aabbOut) const
    {
        hkIntVector iv;
        iv.load<4>(reinterpret_cast<const hkUint32*>(&aabbI));
        hkIntVector zero;
        zero.setZero();
        hkIntVector miI, maI;
        miI.setCombineHead16To32(zero, iv);
        maI.setCombineTail16To32(zero, iv);
        hkVector4f mi, ma;
        miI.convertS32ToF32(mi);
        maI.convertS32ToF32(ma);
        mi.mul(m_bitScaleInv);
        mi.sub(m_bitOffsetLow);
        ma.mul(m_bitScaleInv);
        ma.sub(m_bitOffsetLow);
        aabbOut.m_min = mi;
        aabbOut.m_max = ma;
    }

    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

struct hkcdFourAabb {
    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree {
    struct ICustomRefit {
        virtual ~ICustomRefit();
        virtual void getLeafAabb(hkUint32 leafKey, hkAabb* aabb) const = 0;
    };

    struct Node : public hkcdFourAabb {
        enum {
            FLAGS_IS_LEAF = 1
        };

        __forceinline void getCompoundAabb(hkAabb* __restrict aabb) const
        {
            const hkSimdFloat32 z0 = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
            aabb->m_min.set(m_lx.horizontalMin<4>(), m_ly.horizontalMin<4>(), m_lz.horizontalMin<4>(), z0);
            aabb->m_max.set(m_hx.horizontalMax<4>(), m_hy.horizontalMax<4>(), m_hz.horizontalMax<4>(), z0);
        }

        hkUint32 m_data[4];
    };
};

namespace hkcdSimdTreeUtils {
namespace Build {

struct GetLeafAabbFromAabbs {
    const hkAabb* m_aabbs;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        *aabb = m_aabbs[leafIdx];
    }
};

struct GetLeafAabbFromAabbs16 {
    const hkIntSpaceUtil m_intSpace;
    const hkUint8* m_aabbs;
    const int m_stride;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkAabb16* aabb16 = reinterpret_cast<const hkAabb16*>(m_aabbs + leafIdx * static_cast<hkUint32>(m_stride));
        m_intSpace.restoreAabb(*aabb16, *aabb);
    }
};

struct GetLeafAabbFromICustomRefit {
    const hkcdSimdTree::ICustomRefit* m_customRefit;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        m_customRefit->getLeafAabb(leafIdx, aabb);
    }
};

struct GetLeafAabbFromSpheres {
    const hkVector4f* m_spheres;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkVector4f s = m_spheres[leafIdx];
        const hkSimdFloat32 r = s.getW();
        aabb->m_min.setSub(s, r);
        aabb->m_max.setAdd(s, r);
    }
};

struct IRefit {
    virtual ~IRefit();

    template <typename TGetLeafAabb>
    struct GetClusterAabb {
        const TGetLeafAabb m_getLeafAabb;
        const hkVector4f* m_points;
        const int m_log2ClusterSize;
        const hkUint32 m_clusterSizeMask;

        IREFIT_OP_INLINE void operator()(hkUint32 cluster, hkAabb* __restrict aabb) const
        {
            const int clusterSize = static_cast<int>(cluster & m_clusterSizeMask) + 1;
            const int clusterOrigin = static_cast<int>(cluster >> m_log2ClusterSize);
            m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin].getInt24W()), aabb);
            for (int i = 1; i < clusterSize; ++i) {
                hkAabb tmp;
                m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin + i].getInt24W()), &tmp);
                aabb->includeAabb(tmp);
            }
        }
    };

protected:
    template <int IDX, typename TGetLeafAabb>
    static IREFIT_GET_INLINE void __cdecl _getAabb(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node,
        hkAabb* __restrict aabb)
    {
        const hkUint32 d = node->m_data[IDX];
        if (d != 0) {
            if (d & 1) {
                getLeafAabb(d >> 1, aabb);
            } else {
                const hkcdSimdTree::Node* __restrict child = nodes + (d >> 1);
                child->getCompoundAabb(aabb);
            }
        } else {
            aabb->setEmpty();
        }
    }

    template <typename TGetLeafAabb>
    static IREFIT_NODE_INLINE void __cdecl _refitNode(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node)
    {
        hkAabb aabb0, aabb1, aabb2, aabb3;
        _getAabb<0>(getLeafAabb, nodes, node, &aabb0);
        _getAabb<1>(getLeafAabb, nodes, node, &aabb1);
        _getAabb<2>(getLeafAabb, nodes, node, &aabb2);
        _getAabb<3>(getLeafAabb, nodes, node, &aabb3);

        hkVector4UtilImpl<float>::transpose(aabb0.m_min, aabb1.m_min, aabb2.m_min, aabb3.m_min);
        hkVector4UtilImpl<float>::transpose(aabb0.m_max, aabb1.m_max, aabb2.m_max, aabb3.m_max);

        node->m_lx = aabb0.m_min;
        node->m_ly = aabb1.m_min;
        node->m_lz = aabb2.m_min;
        node->m_hx = aabb0.m_max;
        node->m_hy = aabb1.m_max;
        node->m_hz = aabb2.m_max;
    }

    template <typename TGetLeafAabb>
    static void __cdecl _refitBranch(
        const TGetLeafAabb& getLeafAabb,
        hkcdSimdTree::Node* __restrict nodes,
        int firstNode,
        int numNodes)
    {
        if (numNodes > 0) {
            hkcdSimdTree::Node* stopNode = nodes + firstNode;
            hkcdSimdTree::Node* currentNode = stopNode + numNodes - 1;
            do {
                _refitNode(getLeafAabb, nodes, currentNode);
                --currentNode;
            } while (currentNode >= stopNode);
        }
    }
};

} // namespace Build
} // namespace hkcdSimdTreeUtils

template void hkcdSimdTreeUtils::Build::IRefit::_getAabb<0,hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromICustomRefit> >(const hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromICustomRefit> &, const hkcdSimdTree::Node*, hkcdSimdTree::Node* __restrict, hkAabb* __restrict);
}   // namespace ns_hkcdSimdTreeUtils_Build_IRefit_getAabb_hkcdSimdTree_8
#pragma pop_macro("IREFIT_GET_INLINE")
#pragma pop_macro("IREFIT_NODE_INLINE")
#pragma pop_macro("IREFIT_OP_INLINE")
#pragma pop_macro("g_vectordConstants")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14183dfc0
#pragma push_macro("IREFIT_GET_INLINE")
#pragma push_macro("IREFIT_NODE_INLINE")
#pragma push_macro("IREFIT_OP_INLINE")
#pragma push_macro("g_vectordConstants")
#pragma push_macro("g_vectorfConstants")
namespace ns_hkcdSimdTreeUtils_Build_IRefit_refitBranch_hkcdSimdTree {
// src: PC_PDB_2019 0x14183dfc0
#define IREFIT_OP_INLINE __forceinline
#define IREFIT_GET_INLINE __forceinline
#define IREFIT_NODE_INLINE __forceinline
#define g_vectorfConstants g_vectorfConstants_2
#define g_vectordConstants g_vectordConstants_2

struct hkAabb16 {
    hkUint16 m_min[3];
    hkUint16 m_key;
    hkUint16 m_max[3];
    hkUint16 m_key1;
};

class hkIntSpaceUtil {
public:
    __forceinline void restoreAabb(const hkAabb16& aabbI, hkAabb& aabbOut) const
    {
        hkIntVector iv;
        iv.load<4>(reinterpret_cast<const hkUint32*>(&aabbI));
        hkIntVector zero;
        zero.setZero();
        hkIntVector miI, maI;
        miI.setCombineHead16To32(zero, iv);
        maI.setCombineTail16To32(zero, iv);
        hkVector4f mi, ma;
        miI.convertS32ToF32(mi);
        maI.convertS32ToF32(ma);
        mi.mul(m_bitScaleInv);
        mi.sub(m_bitOffsetLow);
        ma.mul(m_bitScaleInv);
        ma.sub(m_bitOffsetLow);
        aabbOut.m_min = mi;
        aabbOut.m_max = ma;
    }

    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

struct hkcdFourAabb {
    __forceinline void setFromAabbs(const hkAabb& aabb0, const hkAabb& aabb1, const hkAabb& aabb2, const hkAabb& aabb3)
    {
        hkVector4f lx = aabb0.m_min;
        hkVector4f ly = aabb1.m_min;
        hkVector4f lz = aabb2.m_min;
        hkVector4f lw = aabb3.m_min;
        hkVector4UtilImpl<float>::transpose(lx, ly, lz, lw);
        m_lx = lx;
        m_ly = ly;
        m_lz = lz;

        hkVector4f hx = aabb0.m_max;
        hkVector4f hy = aabb1.m_max;
        hkVector4f hz = aabb2.m_max;
        hkVector4f hw = aabb3.m_max;
        hkVector4UtilImpl<float>::transpose(hx, hy, hz, hw);
        m_hx = hx;
        m_hy = hy;
        m_hz = hz;
    }

    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree {
    struct ICustomRefit {
        virtual ~ICustomRefit();
        virtual void getLeafAabb(hkUint32 leafKey, hkAabb* aabb) const = 0;
    };

    struct Node : public hkcdFourAabb {
        enum {
            FLAGS_IS_LEAF = 1
        };

        __forceinline void getCompoundAabb(hkAabb* __restrict aabb) const
        {
            const hkSimdFloat32 z0 = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
            aabb->m_min.set(m_lx.horizontalMin<4>(), m_ly.horizontalMin<4>(), m_lz.horizontalMin<4>(), z0);
            aabb->m_max.set(m_hx.horizontalMax<4>(), m_hy.horizontalMax<4>(), m_hz.horizontalMax<4>(), z0);
        }

        hkUint32 m_data[4];
    };
};

namespace hkcdSimdTreeUtils {
namespace Build {

struct GetLeafAabbFromAabbs {
    const hkAabb* m_aabbs;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        *aabb = m_aabbs[leafIdx];
    }
};

struct GetLeafAabbFromAabbs16 {
    const hkIntSpaceUtil m_intSpace;
    const hkUint8* m_aabbs;
    const int m_stride;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkAabb16* aabb16 = reinterpret_cast<const hkAabb16*>(m_aabbs + leafIdx * static_cast<hkUint32>(m_stride));
        m_intSpace.restoreAabb(*aabb16, *aabb);
    }
};

struct GetLeafAabbFromICustomRefit {
    const hkcdSimdTree::ICustomRefit* m_customRefit;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        m_customRefit->getLeafAabb(leafIdx, aabb);
    }
};

struct GetLeafAabbFromSpheres {
    const hkVector4f* m_spheres;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkVector4f& s = m_spheres[leafIdx];
        const hkSimdFloat32 r = s.getW();
        aabb->m_min.setSub(s, r);
        aabb->m_max.setAdd(s, r);
    }
};

struct IRefit {
    virtual ~IRefit();

    template <typename TGetLeafAabb>
    struct GetClusterAabb {
        const TGetLeafAabb m_getLeafAabb;
        const hkVector4f* m_points;
        const int m_log2ClusterSize;
        const hkUint32 m_clusterSizeMask;

        IREFIT_OP_INLINE void operator()(hkUint32 cluster, hkAabb* __restrict aabb) const
        {
            const int clusterSize = static_cast<int>(cluster & m_clusterSizeMask) + 1;
            const int clusterOrigin = static_cast<int>(cluster >> m_log2ClusterSize);
            m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin].getInt24W()), aabb);
            for (int i = 1; i < clusterSize; ++i) {
                hkAabb tmp;
                m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin + i].getInt24W()), &tmp);
                aabb->includeAabb(tmp);
            }
        }
    };

protected:
    template <int IDX, typename TGetLeafAabb>
    static IREFIT_GET_INLINE void __cdecl _getAabb(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node,
        hkAabb* __restrict aabb)
    {
        const hkUint32 d = node->m_data[IDX];
        if (d != 0) {
            if (d & 1) {
                getLeafAabb(d >> 1, aabb);
            } else {
                const hkcdSimdTree::Node* __restrict child = nodes + (d >> 1);
                child->getCompoundAabb(aabb);
            }
        } else {
            aabb->setEmpty();
        }
    }

    template <typename TGetLeafAabb>
    static IREFIT_NODE_INLINE void __cdecl _refitNode(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node)
    {
        hkAabb aabb0, aabb1, aabb2, aabb3;
        _getAabb<0>(getLeafAabb, nodes, node, &aabb0);
        _getAabb<1>(getLeafAabb, nodes, node, &aabb1);
        _getAabb<2>(getLeafAabb, nodes, node, &aabb2);
        _getAabb<3>(getLeafAabb, nodes, node, &aabb3);

        hkVector4UtilImpl<float>::transpose(aabb0.m_min, aabb1.m_min, aabb2.m_min, aabb3.m_min);
        hkVector4UtilImpl<float>::transpose(aabb0.m_max, aabb1.m_max, aabb2.m_max, aabb3.m_max);

        node->m_lx = aabb0.m_min;
        node->m_ly = aabb1.m_min;
        node->m_lz = aabb2.m_min;
        node->m_hx = aabb0.m_max;
        node->m_hy = aabb1.m_max;
        node->m_hz = aabb2.m_max;
    }

    template <typename TGetLeafAabb>
    static void __cdecl _refitBranch(
        const TGetLeafAabb& getLeafAabb,
        hkcdSimdTree::Node* __restrict nodes,
        int firstNode,
        int numNodes)
    {
        if (numNodes != 0) {
            const hkcdSimdTree::Node* stopNode = nodes + firstNode;
            hkcdSimdTree::Node* currentNode = nodes + firstNode + numNodes - 1;
            do {
                _refitNode(getLeafAabb, nodes, currentNode);
                --currentNode;
            } while (currentNode >= stopNode);
        }
    }
};

} // namespace Build
} // namespace hkcdSimdTreeUtils

template void hkcdSimdTreeUtils::Build::IRefit::_refitBranch<hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs16> >(const hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs16> &, hkcdSimdTree::Node* __restrict, int, int);
}   // namespace ns_hkcdSimdTreeUtils_Build_IRefit_refitBranch_hkcdSimdTree
#pragma pop_macro("IREFIT_GET_INLINE")
#pragma pop_macro("IREFIT_NODE_INLINE")
#pragma pop_macro("IREFIT_OP_INLINE")
#pragma pop_macro("g_vectordConstants")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14183e850
#pragma push_macro("IREFIT_GET_INLINE")
#pragma push_macro("IREFIT_NODE_INLINE")
#pragma push_macro("IREFIT_OP_INLINE")
#pragma push_macro("g_vectordConstants")
#pragma push_macro("g_vectorfConstants")
namespace ns_hkcdSimdTreeUtils_Build_IRefit_refitBranch_hkcdSimdTree_2 {
// src: PC_PDB_2019 0x14183e850
#define IREFIT_OP_INLINE __forceinline
#define IREFIT_GET_INLINE __forceinline
#define IREFIT_NODE_INLINE __forceinline
#define g_vectorfConstants g_vectorfConstants_2
#define g_vectordConstants g_vectordConstants_2

struct hkAabb16 {
    hkUint16 m_min[3];
    hkUint16 m_key;
    hkUint16 m_max[3];
    hkUint16 m_key1;
};

class hkIntSpaceUtil {
public:
    __forceinline void restoreAabb(const hkAabb16& aabbI, hkAabb& aabbOut) const
    {
        hkIntVector iv;
        iv.load<4>(reinterpret_cast<const hkUint32*>(&aabbI));
        hkIntVector zero;
        zero.setZero();
        hkIntVector miI, maI;
        miI.setCombineHead16To32(zero, iv);
        maI.setCombineTail16To32(zero, iv);
        hkVector4f mi, ma;
        miI.convertS32ToF32(mi);
        maI.convertS32ToF32(ma);
        mi.mul(m_bitScaleInv);
        mi.sub(m_bitOffsetLow);
        ma.mul(m_bitScaleInv);
        ma.sub(m_bitOffsetLow);
        aabbOut.m_min = mi;
        aabbOut.m_max = ma;
    }

    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

struct hkcdFourAabb {
    __forceinline void setFromAabbs(const hkAabb& aabb0, const hkAabb& aabb1, const hkAabb& aabb2, const hkAabb& aabb3)
    {
        hkVector4f lx = aabb0.m_min;
        hkVector4f ly = aabb1.m_min;
        hkVector4f lz = aabb2.m_min;
        hkVector4f lw = aabb3.m_min;
        hkVector4UtilImpl<float>::transpose(lx, ly, lz, lw);
        m_lx = lx;
        m_ly = ly;
        m_lz = lz;

        hkVector4f hx = aabb0.m_max;
        hkVector4f hy = aabb1.m_max;
        hkVector4f hz = aabb2.m_max;
        hkVector4f hw = aabb3.m_max;
        hkVector4UtilImpl<float>::transpose(hx, hy, hz, hw);
        m_hx = hx;
        m_hy = hy;
        m_hz = hz;
    }

    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree {
    struct ICustomRefit {
        virtual ~ICustomRefit();
        virtual void getLeafAabb(hkUint32 leafKey, hkAabb* aabb) const = 0;
    };

    struct Node : public hkcdFourAabb {
        enum {
            FLAGS_IS_LEAF = 1
        };

        __forceinline void getCompoundAabb(hkAabb* __restrict aabb) const
        {
            const hkSimdFloat32 z0 = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
            aabb->m_min.set(m_lx.horizontalMin<4>(), m_ly.horizontalMin<4>(), m_lz.horizontalMin<4>(), z0);
            aabb->m_max.set(m_hx.horizontalMax<4>(), m_hy.horizontalMax<4>(), m_hz.horizontalMax<4>(), z0);
        }

        hkUint32 m_data[4];
    };
};

namespace hkcdSimdTreeUtils {
namespace Build {

struct GetLeafAabbFromAabbs {
    const hkAabb* m_aabbs;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        *aabb = m_aabbs[leafIdx];
    }
};

struct GetLeafAabbFromAabbs16 {
    const hkIntSpaceUtil m_intSpace;
    const hkUint8* m_aabbs;
    const int m_stride;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkAabb16* aabb16 = reinterpret_cast<const hkAabb16*>(m_aabbs + leafIdx * static_cast<hkUint32>(m_stride));
        m_intSpace.restoreAabb(*aabb16, *aabb);
    }
};

struct GetLeafAabbFromICustomRefit {
    const hkcdSimdTree::ICustomRefit* m_customRefit;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        m_customRefit->getLeafAabb(leafIdx, aabb);
    }
};

struct GetLeafAabbFromSpheres {
    const hkVector4f* m_spheres;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkVector4f& s = m_spheres[leafIdx];
        const hkSimdFloat32 r = s.getW();
        aabb->m_min.setSub(s, r);
        aabb->m_max.setAdd(s, r);
    }
};

struct IRefit {
    virtual ~IRefit();

    template <typename TGetLeafAabb>
    struct GetClusterAabb {
        const TGetLeafAabb m_getLeafAabb;
        const hkVector4f* m_points;
        const int m_log2ClusterSize;
        const hkUint32 m_clusterSizeMask;

        IREFIT_OP_INLINE void operator()(hkUint32 cluster, hkAabb* __restrict aabb) const
        {
            const int clusterSize = static_cast<int>(cluster & m_clusterSizeMask) + 1;
            const int clusterOrigin = static_cast<int>(cluster >> m_log2ClusterSize);
            m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin].getInt24W()), aabb);
            for (int i = 1; i < clusterSize; ++i) {
                hkAabb tmp;
                m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin + i].getInt24W()), &tmp);
                aabb->includeAabb(tmp);
            }
        }
    };

protected:
    template <int IDX, typename TGetLeafAabb>
    static IREFIT_GET_INLINE void __cdecl _getAabb(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node,
        hkAabb* __restrict aabb)
    {
        const hkUint32 d = node->m_data[IDX];
        if (d != 0) {
            if (d & 1) {
                getLeafAabb(d >> 1, aabb);
            } else {
                const hkcdSimdTree::Node* __restrict child = nodes + (d >> 1);
                child->getCompoundAabb(aabb);
            }
        } else {
            aabb->setEmpty();
        }
    }

    template <typename TGetLeafAabb>
    static IREFIT_NODE_INLINE void __cdecl _refitNode(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node)
    {
        hkAabb aabb0, aabb1, aabb2, aabb3;
        _getAabb<0>(getLeafAabb, nodes, node, &aabb0);
        _getAabb<1>(getLeafAabb, nodes, node, &aabb1);
        _getAabb<2>(getLeafAabb, nodes, node, &aabb2);
        _getAabb<3>(getLeafAabb, nodes, node, &aabb3);

        hkVector4UtilImpl<float>::transpose(aabb0.m_min, aabb1.m_min, aabb2.m_min, aabb3.m_min);
        hkVector4UtilImpl<float>::transpose(aabb0.m_max, aabb1.m_max, aabb2.m_max, aabb3.m_max);

        node->m_lx = aabb0.m_min;
        node->m_ly = aabb1.m_min;
        node->m_lz = aabb2.m_min;
        node->m_hx = aabb0.m_max;
        node->m_hy = aabb1.m_max;
        node->m_hz = aabb2.m_max;
    }

    template <typename TGetLeafAabb>
    static void __cdecl _refitBranch(
        const TGetLeafAabb& getLeafAabb,
        hkcdSimdTree::Node* __restrict nodes,
        int firstNode,
        int numNodes)
    {
        if (numNodes != 0) {
            const hkcdSimdTree::Node* stopNode = nodes + firstNode;
            hkcdSimdTree::Node* currentNode = nodes + firstNode + numNodes - 1;
            do {
                _refitNode(getLeafAabb, nodes, currentNode);
                --currentNode;
            } while (currentNode >= stopNode);
        }
    }
};

} // namespace Build
} // namespace hkcdSimdTreeUtils

template void hkcdSimdTreeUtils::Build::IRefit::_refitBranch<hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs> >(const hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs> &, hkcdSimdTree::Node* __restrict, int, int);
}   // namespace ns_hkcdSimdTreeUtils_Build_IRefit_refitBranch_hkcdSimdTree_2
#pragma pop_macro("IREFIT_GET_INLINE")
#pragma pop_macro("IREFIT_NODE_INLINE")
#pragma pop_macro("IREFIT_OP_INLINE")
#pragma pop_macro("g_vectordConstants")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14183f720
#pragma push_macro("IREFIT_GET_INLINE")
#pragma push_macro("IREFIT_NODE_INLINE")
#pragma push_macro("IREFIT_OP_INLINE")
#pragma push_macro("g_vectordConstants")
#pragma push_macro("g_vectorfConstants")
namespace ns_hkcdSimdTreeUtils_Build_IRefit_refitBranch_hkcdSimdTree_4 {
// src: PC_PDB_2019 0x14183f720
#define IREFIT_OP_INLINE __forceinline
#define IREFIT_GET_INLINE __forceinline
#define IREFIT_NODE_INLINE __forceinline
#define g_vectorfConstants g_vectorfConstants_2
#define g_vectordConstants g_vectordConstants_2

struct hkAabb16 {
    hkUint16 m_min[3];
    hkUint16 m_key;
    hkUint16 m_max[3];
    hkUint16 m_key1;
};

class hkIntSpaceUtil {
public:
    __forceinline void restoreAabb(const hkAabb16& aabbI, hkAabb& aabbOut) const
    {
        hkIntVector iv;
        iv.load<4>(reinterpret_cast<const hkUint32*>(&aabbI));
        hkIntVector zero;
        zero.setZero();
        hkIntVector miI, maI;
        miI.setCombineHead16To32(zero, iv);
        maI.setCombineTail16To32(zero, iv);
        hkVector4f mi, ma;
        miI.convertS32ToF32(mi);
        maI.convertS32ToF32(ma);
        mi.mul(m_bitScaleInv);
        mi.sub(m_bitOffsetLow);
        ma.mul(m_bitScaleInv);
        ma.sub(m_bitOffsetLow);
        aabbOut.m_min = mi;
        aabbOut.m_max = ma;
    }

    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

struct hkcdFourAabb {
    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree {
    struct ICustomRefit {
        virtual ~ICustomRefit();
        virtual void getLeafAabb(hkUint32 leafKey, hkAabb* aabb) const = 0;
    };

    struct Node : public hkcdFourAabb {
        enum {
            FLAGS_IS_LEAF = 1
        };

        __forceinline void getCompoundAabb(hkAabb* __restrict aabb) const
        {
            const hkSimdFloat32 z0 = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
            aabb->m_min.set(m_lx.horizontalMin<4>(), m_ly.horizontalMin<4>(), m_lz.horizontalMin<4>(), z0);
            aabb->m_max.set(m_hx.horizontalMax<4>(), m_hy.horizontalMax<4>(), m_hz.horizontalMax<4>(), z0);
        }

        hkUint32 m_data[4];
    };
};

namespace hkcdSimdTreeUtils {
namespace Build {

struct GetLeafAabbFromAabbs {
    const hkAabb* m_aabbs;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        *aabb = m_aabbs[leafIdx];
    }
};

struct GetLeafAabbFromAabbs16 {
    const hkIntSpaceUtil m_intSpace;
    const hkUint8* m_aabbs;
    const int m_stride;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkAabb16* aabb16 = reinterpret_cast<const hkAabb16*>(m_aabbs + leafIdx * static_cast<hkUint32>(m_stride));
        m_intSpace.restoreAabb(*aabb16, *aabb);
    }
};

struct GetLeafAabbFromICustomRefit {
    const hkcdSimdTree::ICustomRefit* m_customRefit;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        m_customRefit->getLeafAabb(leafIdx, aabb);
    }
};

struct GetLeafAabbFromSpheres {
    const hkVector4f* m_spheres;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkVector4f s = m_spheres[leafIdx];
        const hkSimdFloat32 r = s.getW();
        aabb->m_min.setSub(s, r);
        aabb->m_max.setAdd(s, r);
    }
};

struct IRefit {
    virtual ~IRefit();
    virtual void refitNode(
        const hkVector4f* points,
        int log2ClusterSize,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node) const = 0;
    virtual void refitBranch(
        const hkVector4f* points,
        int log2ClusterSize,
        hkcdSimdTree::Node* __restrict nodes,
        int firstNode,
        int numNodes) const = 0;

    template <typename TGetLeafAabb>
    struct GetClusterAabb {
        const TGetLeafAabb m_getLeafAabb;
        const hkVector4f* m_points;
        const int m_log2ClusterSize;
        const hkUint32 m_clusterSizeMask;

        __forceinline GetClusterAabb(const TGetLeafAabb& getLeafAabb, const hkVector4f* points, int log2ClusterSize)
            : m_getLeafAabb(getLeafAabb)
            , m_points(points)
            , m_log2ClusterSize(log2ClusterSize)
            , m_clusterSizeMask(static_cast<hkUint32>((1 << log2ClusterSize) - 1))
        {
        }

        IREFIT_OP_INLINE void operator()(hkUint32 cluster, hkAabb* __restrict aabb) const
        {
            const int clusterSize = static_cast<int>(cluster & m_clusterSizeMask) + 1;
            const int clusterOrigin = static_cast<int>(cluster >> m_log2ClusterSize);
            m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin].getInt24W()), aabb);
            for (int i = 1; i < clusterSize; ++i) {
                hkAabb tmp;
                m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin + i].getInt24W()), &tmp);
                aabb->includeAabb(tmp);
            }
        }
    };

protected:
    template <int IDX, typename TGetLeafAabb>
    static IREFIT_GET_INLINE void __cdecl _getAabb(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node,
        hkAabb* __restrict aabb)
    {
        const hkUint32 d = node->m_data[IDX];
        if (d != 0) {
            if (d & 1) {
                getLeafAabb(d >> 1, aabb);
            } else {
                const hkcdSimdTree::Node* __restrict child = nodes + (d >> 1);
                child->getCompoundAabb(aabb);
            }
        } else {
            aabb->setEmpty();
        }
    }

    template <typename TGetLeafAabb>
    static IREFIT_NODE_INLINE void __cdecl _refitNode(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node)
    {
        hkAabb aabb0, aabb1, aabb2, aabb3;
        _getAabb<0>(getLeafAabb, nodes, node, &aabb0);
        _getAabb<1>(getLeafAabb, nodes, node, &aabb1);
        _getAabb<2>(getLeafAabb, nodes, node, &aabb2);
        _getAabb<3>(getLeafAabb, nodes, node, &aabb3);

        hkVector4UtilImpl<float>::transpose(aabb0.m_min, aabb1.m_min, aabb2.m_min, aabb3.m_min);
        hkVector4UtilImpl<float>::transpose(aabb0.m_max, aabb1.m_max, aabb2.m_max, aabb3.m_max);

        node->m_lx = aabb0.m_min;
        node->m_ly = aabb1.m_min;
        node->m_lz = aabb2.m_min;
        node->m_hx = aabb0.m_max;
        node->m_hy = aabb1.m_max;
        node->m_hz = aabb2.m_max;
    }

    template <typename TGetLeafAabb>
    static void __cdecl _refitBranch(
        const TGetLeafAabb& getLeafAabb,
        hkcdSimdTree::Node* __restrict nodes,
        int firstNode,
        int numNodes)
    {
        if (numNodes != 0) {
            const hkcdSimdTree::Node* stopNode = nodes + firstNode;
            hkcdSimdTree::Node* currentNode = nodes + firstNode + numNodes - 1;
            do {
                _refitNode(getLeafAabb, nodes, currentNode);
                --currentNode;
            } while (currentNode >= stopNode);
        }
    }
};

template <typename TGetLeafAabb>
struct RefitT : public IRefit {
    const TGetLeafAabb m_getLeafAabb;

    virtual void refitNode(
        const hkVector4f* points,
        int log2ClusterSize,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node) const
    {
        if (log2ClusterSize != 0) {
            const GetClusterAabb<TGetLeafAabb> getClusterAabb(m_getLeafAabb, points, log2ClusterSize);
            _refitNode(getClusterAabb, nodes, node);
        } else {
            _refitNode(m_getLeafAabb, nodes, node);
        }
    }

    virtual void refitBranch(
        const hkVector4f* points,
        int log2ClusterSize,
        hkcdSimdTree::Node* __restrict nodes,
        int firstNode,
        int numNodes) const;
};

} // namespace Build
} // namespace hkcdSimdTreeUtils

template void hkcdSimdTreeUtils::Build::IRefit::_refitBranch<hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromSpheres> >(const hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromSpheres> &, hkcdSimdTree::Node* __restrict, int, int);
}   // namespace ns_hkcdSimdTreeUtils_Build_IRefit_refitBranch_hkcdSimdTree_4
#pragma pop_macro("IREFIT_GET_INLINE")
#pragma pop_macro("IREFIT_NODE_INLINE")
#pragma pop_macro("IREFIT_OP_INLINE")
#pragma pop_macro("g_vectordConstants")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14183fe80
#pragma push_macro("IREFIT_GET_INLINE")
#pragma push_macro("IREFIT_NODE_INLINE")
#pragma push_macro("IREFIT_OP_INLINE")
#pragma push_macro("g_vectordConstants")
#pragma push_macro("g_vectorfConstants")
namespace ns_hkcdSimdTreeUtils_Build_IRefit_refitBranch_hkcdSimdTree_5 {
// src: PC_PDB_2019 0x14183fe80
#define IREFIT_OP_INLINE __forceinline
#define IREFIT_GET_INLINE __forceinline
#define IREFIT_NODE_INLINE __forceinline
#define g_vectorfConstants g_vectorfConstants_2
#define g_vectordConstants g_vectordConstants_2

struct hkAabb16 {
    hkUint16 m_min[3];
    hkUint16 m_key;
    hkUint16 m_max[3];
    hkUint16 m_key1;
};

class hkIntSpaceUtil {
public:
    __forceinline void restoreAabb(const hkAabb16& aabbI, hkAabb& aabbOut) const
    {
        hkIntVector zero;
        zero.setZero();
        hkIntVector iv;
        iv.load<4>(reinterpret_cast<const hkUint32*>(&aabbI));
        hkIntVector miI, maI;
        miI.setCombineHead16To32(zero, iv);
        maI.setCombineTail16To32(zero, iv);
        hkVector4f mi, ma;
        miI.convertS32ToF32(mi);
        maI.convertS32ToF32(ma);
        mi.mul(m_bitScaleInv);
        mi.sub(m_bitOffsetLow);
        ma.mul(m_bitScaleInv);
        ma.sub(m_bitOffsetLow);
        aabbOut.m_min = mi;
        aabbOut.m_max = ma;
    }

    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

struct hkcdFourAabb {
    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree {
    struct ICustomRefit {
        virtual ~ICustomRefit();
        virtual void getLeafAabb(hkUint32 leafKey, hkAabb* aabb) const = 0;
    };

    struct Node : public hkcdFourAabb {
        enum {
            FLAGS_IS_LEAF = 1
        };

        __forceinline void getCompoundAabb(hkAabb* __restrict aabb) const
        {
            const hkSimdFloat32 z0 = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
            aabb->m_min.set(m_lx.horizontalMin<4>(), m_ly.horizontalMin<4>(), m_lz.horizontalMin<4>(), z0);
            aabb->m_max.set(m_hx.horizontalMax<4>(), m_hy.horizontalMax<4>(), m_hz.horizontalMax<4>(), z0);
        }

        hkUint32 m_data[4];
    };
};

namespace hkcdSimdTreeUtils {
namespace Build {

struct GetLeafAabbFromAabbs {
    const hkAabb* m_aabbs;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        *aabb = m_aabbs[leafIdx];
    }
};

struct GetLeafAabbFromAabbs16 {
    const hkIntSpaceUtil m_intSpace;
    const hkUint8* m_aabbs;
    const int m_stride;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkAabb16* aabb16 = reinterpret_cast<const hkAabb16*>(m_aabbs + leafIdx * static_cast<hkUint32>(m_stride));
        m_intSpace.restoreAabb(*aabb16, *aabb);
    }
};

struct GetLeafAabbFromICustomRefit {
    const hkcdSimdTree::ICustomRefit* m_customRefit;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        m_customRefit->getLeafAabb(leafIdx, aabb);
    }
};

struct GetLeafAabbFromSpheres {
    const hkVector4f* m_spheres;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkVector4f s = m_spheres[leafIdx];
        const hkSimdFloat32 r = s.getW();
        aabb->m_min.setSub(s, r);
        aabb->m_max.setAdd(s, r);
    }
};

struct IRefit {
    virtual ~IRefit();
    virtual void refitNode(
        const hkVector4f* points,
        int log2ClusterSize,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node) const = 0;
    virtual void refitBranch(
        const hkVector4f* points,
        int log2ClusterSize,
        hkcdSimdTree::Node* __restrict nodes,
        int firstNode,
        int numNodes) const = 0;

    template <typename TGetLeafAabb>
    struct GetClusterAabb {
        const TGetLeafAabb m_getLeafAabb;
        const hkVector4f* m_points;
        const int m_log2ClusterSize;
        const hkUint32 m_clusterSizeMask;

        __forceinline GetClusterAabb(const TGetLeafAabb& getLeafAabb, const hkVector4f* points, int log2ClusterSize)
            : m_getLeafAabb(getLeafAabb)
            , m_points(points)
            , m_log2ClusterSize(log2ClusterSize)
            , m_clusterSizeMask(static_cast<hkUint32>((1 << log2ClusterSize) - 1))
        {
        }

        IREFIT_OP_INLINE void operator()(hkUint32 cluster, hkAabb* __restrict aabb) const
        {
            const int clusterSize = static_cast<int>(cluster & m_clusterSizeMask) + 1;
            const int clusterOrigin = static_cast<int>(cluster >> m_log2ClusterSize);
            m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin].getInt24W()), aabb);
            for (int i = 1; i < clusterSize; ++i) {
                hkAabb tmp;
                m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin + i].getInt24W()), &tmp);
                aabb->includeAabb(tmp);
            }
        }
    };

protected:
    template <int IDX, typename TGetLeafAabb>
    static IREFIT_GET_INLINE void __cdecl _getAabb(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node,
        hkAabb* __restrict aabb)
    {
        const hkUint32 d = node->m_data[IDX];
        if (d != 0) {
            if (d & 1) {
                getLeafAabb(d >> 1, aabb);
            } else {
                const hkcdSimdTree::Node* __restrict child = nodes + (d >> 1);
                child->getCompoundAabb(aabb);
            }
        } else {
            aabb->setEmpty();
        }
    }

    template <typename TGetLeafAabb>
    static IREFIT_NODE_INLINE void __cdecl _refitNode(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node)
    {
        hkAabb aabb0, aabb1, aabb2, aabb3;
        _getAabb<0>(getLeafAabb, nodes, node, &aabb0);
        _getAabb<1>(getLeafAabb, nodes, node, &aabb1);
        _getAabb<2>(getLeafAabb, nodes, node, &aabb2);
        _getAabb<3>(getLeafAabb, nodes, node, &aabb3);

        hkVector4UtilImpl<float>::transpose(aabb0.m_min, aabb1.m_min, aabb2.m_min, aabb3.m_min);
        hkVector4UtilImpl<float>::transpose(aabb0.m_max, aabb1.m_max, aabb2.m_max, aabb3.m_max);

        node->m_lx = aabb0.m_min;
        node->m_ly = aabb1.m_min;
        node->m_lz = aabb2.m_min;
        node->m_hx = aabb0.m_max;
        node->m_hy = aabb1.m_max;
        node->m_hz = aabb2.m_max;
    }

    template <typename TGetLeafAabb>
    static void __cdecl _refitBranch(
        const TGetLeafAabb& getLeafAabb,
        hkcdSimdTree::Node* __restrict nodes,
        int firstNode,
        int numNodes)
    {
        if (numNodes != 0) {
            const hkcdSimdTree::Node* stopNode = nodes + firstNode;
            hkcdSimdTree::Node* currentNode = nodes + firstNode + numNodes - 1;
            do {
                _refitNode(getLeafAabb, nodes, currentNode);
                --currentNode;
            } while (currentNode >= stopNode);
        }
    }
};

template <typename TGetLeafAabb>
struct RefitT : public IRefit {
    const TGetLeafAabb m_getLeafAabb;

    virtual void refitNode(
        const hkVector4f* points,
        int log2ClusterSize,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node) const
    {
        if (log2ClusterSize != 0) {
            const GetClusterAabb<TGetLeafAabb> getClusterAabb(m_getLeafAabb, points, log2ClusterSize);
            _refitNode(getClusterAabb, nodes, node);
        } else {
            _refitNode(m_getLeafAabb, nodes, node);
        }
    }

    virtual void refitBranch(
        const hkVector4f* points,
        int log2ClusterSize,
        hkcdSimdTree::Node* __restrict nodes,
        int firstNode,
        int numNodes) const;
};

} // namespace Build
} // namespace hkcdSimdTreeUtils

template void hkcdSimdTreeUtils::Build::IRefit::_refitBranch<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs16>(const hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs16&, hkcdSimdTree::Node* __restrict, int, int);
}   // namespace ns_hkcdSimdTreeUtils_Build_IRefit_refitBranch_hkcdSimdTree_5
#pragma pop_macro("IREFIT_GET_INLINE")
#pragma pop_macro("IREFIT_NODE_INLINE")
#pragma pop_macro("IREFIT_OP_INLINE")
#pragma pop_macro("g_vectordConstants")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141840490
#pragma push_macro("IREFIT_GET_INLINE")
#pragma push_macro("IREFIT_NODE_INLINE")
#pragma push_macro("IREFIT_OP_INLINE")
#pragma push_macro("g_vectordConstants")
#pragma push_macro("g_vectorfConstants")
namespace ns_hkcdSimdTreeUtils_Build_IRefit_refitBranch_hkcdSimdTree_6 {
// src: PC_PDB_2019 0x141840490
#define IREFIT_OP_INLINE __forceinline
#define IREFIT_GET_INLINE __forceinline
#define IREFIT_NODE_INLINE __forceinline
#define g_vectorfConstants g_vectorfConstants_2
#define g_vectordConstants g_vectordConstants_2

struct hkAabb16 {
    hkUint16 m_min[3];
    hkUint16 m_key;
    hkUint16 m_max[3];
    hkUint16 m_key1;
};

class hkIntSpaceUtil {
public:
    __forceinline void restoreAabb(const hkAabb16& aabbI, hkAabb& aabbOut) const
    {
        hkIntVector iv;
        iv.load<4>(reinterpret_cast<const hkUint32*>(&aabbI));
        hkIntVector zero;
        zero.setZero();
        hkIntVector miI, maI;
        miI.setCombineHead16To32(zero, iv);
        maI.setCombineTail16To32(zero, iv);
        hkVector4f mi, ma;
        miI.convertS32ToF32(mi);
        maI.convertS32ToF32(ma);
        mi.mul(m_bitScaleInv);
        mi.sub(m_bitOffsetLow);
        ma.mul(m_bitScaleInv);
        ma.sub(m_bitOffsetLow);
        aabbOut.m_min = mi;
        aabbOut.m_max = ma;
    }

    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

struct hkcdFourAabb {
    __forceinline void setFromAabbs(const hkAabb& aabb0, const hkAabb& aabb1, const hkAabb& aabb2, const hkAabb& aabb3)
    {
        hkVector4f lx = aabb0.m_min;
        hkVector4f ly = aabb1.m_min;
        hkVector4f lz = aabb2.m_min;
        hkVector4f lw = aabb3.m_min;
        hkVector4UtilImpl<float>::transpose(lx, ly, lz, lw);
        m_lx = lx;
        m_ly = ly;
        m_lz = lz;

        hkVector4f hx = aabb0.m_max;
        hkVector4f hy = aabb1.m_max;
        hkVector4f hz = aabb2.m_max;
        hkVector4f hw = aabb3.m_max;
        hkVector4UtilImpl<float>::transpose(hx, hy, hz, hw);
        m_hx = hx;
        m_hy = hy;
        m_hz = hz;
    }

    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree {
    struct ICustomRefit {
        virtual ~ICustomRefit();
        virtual void getLeafAabb(hkUint32 leafKey, hkAabb* aabb) const = 0;
    };

    struct Node : public hkcdFourAabb {
        enum {
            FLAGS_IS_LEAF = 1
        };

        __forceinline void getCompoundAabb(hkAabb* __restrict aabb) const
        {
            const hkSimdFloat32 z0 = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
            aabb->m_min.set(m_lx.horizontalMin<4>(), m_ly.horizontalMin<4>(), m_lz.horizontalMin<4>(), z0);
            aabb->m_max.set(m_hx.horizontalMax<4>(), m_hy.horizontalMax<4>(), m_hz.horizontalMax<4>(), z0);
        }

        hkUint32 m_data[4];
    };
};

namespace hkcdSimdTreeUtils {
namespace Build {

struct GetLeafAabbFromAabbs {
    const hkAabb* m_aabbs;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        *aabb = m_aabbs[leafIdx];
    }
};

struct GetLeafAabbFromAabbs16 {
    const hkIntSpaceUtil m_intSpace;
    const hkUint8* m_aabbs;
    const int m_stride;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkAabb16* aabb16 = reinterpret_cast<const hkAabb16*>(m_aabbs + leafIdx * static_cast<hkUint32>(m_stride));
        m_intSpace.restoreAabb(*aabb16, *aabb);
    }
};

struct GetLeafAabbFromICustomRefit {
    const hkcdSimdTree::ICustomRefit* m_customRefit;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        m_customRefit->getLeafAabb(leafIdx, aabb);
    }
};

struct GetLeafAabbFromSpheres {
    const hkVector4f* m_spheres;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkVector4f& s = m_spheres[leafIdx];
        const hkSimdFloat32 r = s.getW();
        aabb->m_min.setSub(s, r);
        aabb->m_max.setAdd(s, r);
    }
};

struct IRefit {
    virtual ~IRefit();

    template <typename TGetLeafAabb>
    struct GetClusterAabb {
        const TGetLeafAabb m_getLeafAabb;
        const hkVector4f* m_points;
        const int m_log2ClusterSize;
        const hkUint32 m_clusterSizeMask;

        IREFIT_OP_INLINE void operator()(hkUint32 cluster, hkAabb* __restrict aabb) const
        {
            const int clusterSize = static_cast<int>(cluster & m_clusterSizeMask) + 1;
            const int clusterOrigin = static_cast<int>(cluster >> m_log2ClusterSize);
            m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin].getInt24W()), aabb);
            for (int i = 1; i < clusterSize; ++i) {
                hkAabb tmp;
                m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin + i].getInt24W()), &tmp);
                aabb->includeAabb(tmp);
            }
        }
    };

protected:
    template <int IDX, typename TGetLeafAabb>
    static IREFIT_GET_INLINE void __cdecl _getAabb(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node,
        hkAabb* __restrict aabb)
    {
        const hkUint32 d = node->m_data[IDX];
        if (d != 0) {
            if (d & 1) {
                getLeafAabb(d >> 1, aabb);
            } else {
                const hkcdSimdTree::Node* __restrict child = nodes + (d >> 1);
                child->getCompoundAabb(aabb);
            }
        } else {
            aabb->setEmpty();
        }
    }

    template <typename TGetLeafAabb>
    static IREFIT_NODE_INLINE void __cdecl _refitNode(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node)
    {
        hkAabb aabb0, aabb1, aabb2, aabb3;
        _getAabb<0>(getLeafAabb, nodes, node, &aabb0);
        _getAabb<1>(getLeafAabb, nodes, node, &aabb1);
        _getAabb<2>(getLeafAabb, nodes, node, &aabb2);
        _getAabb<3>(getLeafAabb, nodes, node, &aabb3);

        hkVector4UtilImpl<float>::transpose(aabb0.m_min, aabb1.m_min, aabb2.m_min, aabb3.m_min);
        hkVector4UtilImpl<float>::transpose(aabb0.m_max, aabb1.m_max, aabb2.m_max, aabb3.m_max);

        node->m_lx = aabb0.m_min;
        node->m_ly = aabb1.m_min;
        node->m_lz = aabb2.m_min;
        node->m_hx = aabb0.m_max;
        node->m_hy = aabb1.m_max;
        node->m_hz = aabb2.m_max;
    }

    template <typename TGetLeafAabb>
    static void __cdecl _refitBranch(
        const TGetLeafAabb& getLeafAabb,
        hkcdSimdTree::Node* __restrict nodes,
        int firstNode,
        int numNodes)
    {
        if (numNodes != 0) {
            const hkcdSimdTree::Node* stopNode = nodes + firstNode;
            hkcdSimdTree::Node* currentNode = nodes + firstNode + numNodes - 1;
            do {
                _refitNode(getLeafAabb, nodes, currentNode);
                --currentNode;
            } while (currentNode >= stopNode);
        }
    }
};

} // namespace Build
} // namespace hkcdSimdTreeUtils

template void hkcdSimdTreeUtils::Build::IRefit::_refitBranch<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs>(const hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs&, hkcdSimdTree::Node* __restrict, int, int);
}   // namespace ns_hkcdSimdTreeUtils_Build_IRefit_refitBranch_hkcdSimdTree_6
#pragma pop_macro("IREFIT_GET_INLINE")
#pragma pop_macro("IREFIT_NODE_INLINE")
#pragma pop_macro("IREFIT_OP_INLINE")
#pragma pop_macro("g_vectordConstants")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141840ff0
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
namespace ns_hkcdSimdTreeUtils_Build_IRefit_refitBranch_hkcdSimdTree_8 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// src: PC_PDB_2019 hkcdFourAabb
struct hkcdFourAabb {
    hkVector4f m_lx, m_hx, m_ly, m_hy, m_lz, m_hz;

    // Reasoned name for reducing the four stored boxes to their enclosing box.
    void getAabb(hkAabb &bounds) const {
        bounds.m_min.set(m_lx.horizontalMin<4>(), m_ly.horizontalMin<4>(), m_lz.horizontalMin<4>(),
                         hkSimdFloat32::getConstant<HK_QUADREAL_0>());
        bounds.m_max.set(m_hx.horizontalMax<4>(), m_hy.horizontalMax<4>(), m_hz.horizontalMax<4>(),
                         hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    }
};

struct hkcdSimdTree {
    struct Node : hkcdFourAabb {
        unsigned int m_data[4];
    };
};

namespace hkcdSimdTreeUtils {
namespace Build {
// src: PC_PDB_2019 hkcdSimdTreeUtils::Build::GetLeafAabbFromSpheres
struct GetLeafAabbFromSpheres {
    const hkVector4f *m_spheres;

    // The functor interface is reconstructed from the leaf branch.
    void operator()(unsigned int index, hkAabb *bounds) const {
        const hkVector4f &sphere = m_spheres[index];
        bounds->m_max.setBroadcast<3>(sphere);
        bounds->m_min.setSub(sphere, bounds->m_max);
        bounds->m_max.add(sphere);
    }
};

// src: PC_PDB_2019 hkcdSimdTreeUtils::Build::IRefit
struct IRefit {
    virtual ~IRefit();

  protected:
    // The generic signature is also mapped for the GetClusterAabb instantiations.
    template <int I, class GetLeafAabb>
    static void _getAabb(const GetLeafAabb &getLeafAabb, const hkcdSimdTree::Node *nodes,
                         hkcdSimdTree::Node *__restrict node, hkAabb *__restrict bounds) {
        unsigned int data = node->m_data[I];
        if (data) {
            if (data & 1)
                getLeafAabb(data >> 1, bounds);
            else {
                const hkcdSimdTree::Node *child = nodes + (data >> 1);
                child->getAabb(*bounds);
            }
        } else {
            bounds->setEmpty();
        }
    }

    template <class GetLeafAabb>
    static void _refitNode(const GetLeafAabb &getLeafAabb, const hkcdSimdTree::Node *nodes,
                           hkcdSimdTree::Node *__restrict node);

    template <class GetLeafAabb>
    static void _refitBranch(const GetLeafAabb &getLeafAabb, hkcdSimdTree::Node *__restrict nodes,
                             int firstNode, int numNodes);
};

// src: PC_PDB_2019 0x141840ff0
template <>
void IRefit::_refitBranch<GetLeafAabbFromSpheres>(const GetLeafAabbFromSpheres &getLeafAabb,
                                                  hkcdSimdTree::Node *__restrict nodes,
                                                  int firstNode, int numNodes) {
    if (numNodes) {
        hkcdSimdTree::Node *stopNode = nodes + firstNode;
        hkcdSimdTree::Node *currentNode = nodes + firstNode + numNodes - 1;
        do {
            hkcdSimdTree::Node *node = currentNode;

            hkAabb aabb0, aabb1, aabb2, aabb3;
            _getAabb<0>(getLeafAabb, nodes, node, &aabb0);
            _getAabb<1>(getLeafAabb, nodes, node, &aabb1);
            _getAabb<2>(getLeafAabb, nodes, node, &aabb2);
            _getAabb<3>(getLeafAabb, nodes, node, &aabb3);

            {
                // Shared SDK four-vector transpose, retaining all four output lanes.
                __m128 tmp3, tmp2, tmp1, tmp0;
                tmp0 = _mm_shuffle_ps(aabb0.m_min.m_quad, aabb1.m_min.m_quad, 0x44);
                tmp2 = _mm_shuffle_ps(aabb0.m_min.m_quad, aabb1.m_min.m_quad, 0xee);
                tmp1 = _mm_shuffle_ps(aabb2.m_min.m_quad, aabb3.m_min.m_quad, 0x44);
                tmp3 = _mm_shuffle_ps(aabb2.m_min.m_quad, aabb3.m_min.m_quad, 0xee);
                aabb0.m_min.m_quad = _mm_shuffle_ps(tmp0, tmp1, 0x88);
                aabb1.m_min.m_quad = _mm_shuffle_ps(tmp0, tmp1, 0xdd);
                aabb2.m_min.m_quad = _mm_shuffle_ps(tmp2, tmp3, 0x88);
                aabb3.m_min.m_quad = _mm_shuffle_ps(tmp2, tmp3, 0xdd);
            }
            {
                // Shared SDK four-vector transpose, retaining all four output lanes.
                __m128 tmp3, tmp2, tmp1, tmp0;
                tmp0 = _mm_shuffle_ps(aabb0.m_max.m_quad, aabb1.m_max.m_quad, 0x44);
                tmp2 = _mm_shuffle_ps(aabb0.m_max.m_quad, aabb1.m_max.m_quad, 0xee);
                tmp1 = _mm_shuffle_ps(aabb2.m_max.m_quad, aabb3.m_max.m_quad, 0x44);
                tmp3 = _mm_shuffle_ps(aabb2.m_max.m_quad, aabb3.m_max.m_quad, 0xee);
                aabb0.m_max.m_quad = _mm_shuffle_ps(tmp0, tmp1, 0x88);
                aabb1.m_max.m_quad = _mm_shuffle_ps(tmp0, tmp1, 0xdd);
                aabb2.m_max.m_quad = _mm_shuffle_ps(tmp2, tmp3, 0x88);
                aabb3.m_max.m_quad = _mm_shuffle_ps(tmp2, tmp3, 0xdd);
            }
            node->m_lx = aabb0.m_min;
            node->m_hx = aabb0.m_max;
            node->m_ly = aabb1.m_min;
            node->m_hy = aabb1.m_max;
            node->m_lz = aabb2.m_min;
            node->m_hz = aabb2.m_max;

            --currentNode;
        } while (currentNode >= stopNode);
    }
}
} // namespace Build
} // namespace hkcdSimdTreeUtils

static_assert(sizeof(hkAabb) == 32, "shared box layout");
static_assert(sizeof(hkcdFourAabb) == 96, "four-box layout");
static_assert(sizeof(hkcdSimdTree::Node) == 112, "tree node layout");
static_assert(sizeof(hkcdSimdTreeUtils::Build::IRefit) == 8, "refit interface layout");
static_assert(sizeof(hkcdSimdTreeUtils::Build::GetLeafAabbFromSpheres) == 8,
              "sphere functor layout");
}   // namespace ns_hkcdSimdTreeUtils_Build_IRefit_refitBranch_hkcdSimdTree_8
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")

// @f4 0x141841590
#pragma push_macro("IREFIT_GET_INLINE")
#pragma push_macro("IREFIT_NODE_INLINE")
#pragma push_macro("IREFIT_OP_INLINE")
#pragma push_macro("g_vectordConstants")
#pragma push_macro("g_vectorfConstants")
namespace ns_hkcdSimdTreeUtils_Build_IRefit_refitNode_hkcdSimdTree {
// src: PC_PDB_2019 0x141841590
#define IREFIT_OP_INLINE __forceinline
#define IREFIT_GET_INLINE __forceinline
#define IREFIT_NODE_INLINE
#define g_vectorfConstants g_vectorfConstants_2
#define g_vectordConstants g_vectordConstants_2

struct hkAabb16 {
    hkUint16 m_min[3];
    hkUint16 m_key;
    hkUint16 m_max[3];
    hkUint16 m_key1;
};

class hkIntSpaceUtil {
public:
    __forceinline void restoreAabb(const hkAabb16& aabbI, hkAabb& aabbOut) const
    {
        hkIntVector iv;
        iv.load<4>(reinterpret_cast<const hkUint32*>(&aabbI));
        hkIntVector zero;
        zero.setZero();
        hkIntVector miI, maI;
        miI.setCombineHead16To32(zero, iv);
        maI.setCombineTail16To32(zero, iv);
        hkVector4f mi, ma;
        miI.convertS32ToF32(mi);
        maI.convertS32ToF32(ma);
        mi.mul(m_bitScaleInv);
        mi.sub(m_bitOffsetLow);
        ma.mul(m_bitScaleInv);
        ma.sub(m_bitOffsetLow);
        aabbOut.m_min = mi;
        aabbOut.m_max = ma;
    }

    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

struct hkcdFourAabb {
    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree {
    struct ICustomRefit {
        virtual ~ICustomRefit();
        virtual void getLeafAabb(hkUint32 leafKey, hkAabb* aabb) const = 0;
    };

    struct Node : public hkcdFourAabb {
        enum {
            FLAGS_IS_LEAF = 1
        };

        __forceinline void getCompoundAabb(hkAabb* __restrict aabb) const
        {
            const hkSimdFloat32 z0 = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
            aabb->m_min.set(m_lx.horizontalMin<4>(), m_ly.horizontalMin<4>(), m_lz.horizontalMin<4>(), z0);
            aabb->m_max.set(m_hx.horizontalMax<4>(), m_hy.horizontalMax<4>(), m_hz.horizontalMax<4>(), z0);
        }

        hkUint32 m_data[4];
    };
};

namespace hkcdSimdTreeUtils {
namespace Build {

struct GetLeafAabbFromAabbs {
    const hkAabb* m_aabbs;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        *aabb = m_aabbs[leafIdx];
    }
};

struct GetLeafAabbFromAabbs16 {
    const hkIntSpaceUtil m_intSpace;
    const hkUint8* m_aabbs;
    const int m_stride;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkAabb16* aabb16 = reinterpret_cast<const hkAabb16*>(m_aabbs + leafIdx * static_cast<hkUint32>(m_stride));
        m_intSpace.restoreAabb(*aabb16, *aabb);
    }
};

struct GetLeafAabbFromICustomRefit {
    const hkcdSimdTree::ICustomRefit* m_customRefit;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        m_customRefit->getLeafAabb(leafIdx, aabb);
    }
};

struct GetLeafAabbFromSpheres {
    const hkVector4f* m_spheres;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkVector4f s = m_spheres[leafIdx];
        const hkSimdFloat32 r = s.getW();
        aabb->m_min.setSub(s, r);
        aabb->m_max.setAdd(s, r);
    }
};

struct IRefit {
    virtual ~IRefit();

    template <typename TGetLeafAabb>
    struct GetClusterAabb {
        const TGetLeafAabb m_getLeafAabb;
        const hkVector4f* m_points;
        const int m_log2ClusterSize;
        const hkUint32 m_clusterSizeMask;

        IREFIT_OP_INLINE void operator()(hkUint32 cluster, hkAabb* __restrict aabb) const
        {
            const int clusterSize = static_cast<int>(cluster & m_clusterSizeMask) + 1;
            const int clusterOrigin = static_cast<int>(cluster >> m_log2ClusterSize);
            m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin].getInt24W()), aabb);
            for (int i = 1; i < clusterSize; ++i) {
                hkAabb tmp;
                m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin + i].getInt24W()), &tmp);
                aabb->includeAabb(tmp);
            }
        }
    };

protected:
    template <int IDX, typename TGetLeafAabb>
    static IREFIT_GET_INLINE void __cdecl _getAabb(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node,
        hkAabb* __restrict aabb)
    {
        const hkUint32 d = node->m_data[IDX];
        if (d != 0) {
            if (d & 1) {
                getLeafAabb(d >> 1, aabb);
            } else {
                const hkcdSimdTree::Node* __restrict child = nodes + (d >> 1);
                child->getCompoundAabb(aabb);
            }
        } else {
            aabb->setEmpty();
        }
    }

    template <typename TGetLeafAabb>
    static IREFIT_NODE_INLINE void __cdecl _refitNode(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node)
    {
        hkAabb aabb0, aabb1, aabb2, aabb3;
        _getAabb<0>(getLeafAabb, nodes, node, &aabb0);
        _getAabb<1>(getLeafAabb, nodes, node, &aabb1);
        _getAabb<2>(getLeafAabb, nodes, node, &aabb2);
        _getAabb<3>(getLeafAabb, nodes, node, &aabb3);

        hkVector4UtilImpl<float>::transpose(aabb0.m_min, aabb1.m_min, aabb2.m_min, aabb3.m_min);
        hkVector4UtilImpl<float>::transpose(aabb0.m_max, aabb1.m_max, aabb2.m_max, aabb3.m_max);

        node->m_lx = aabb0.m_min;
        node->m_ly = aabb1.m_min;
        node->m_lz = aabb2.m_min;
        node->m_hx = aabb0.m_max;
        node->m_hy = aabb1.m_max;
        node->m_hz = aabb2.m_max;
    }

    template <typename TGetLeafAabb>
    static void __cdecl _refitBranch(
        const TGetLeafAabb& getLeafAabb,
        hkcdSimdTree::Node* __restrict nodes,
        int firstNode,
        int numNodes)
    {
        if (numNodes > 0) {
            hkcdSimdTree::Node* stopNode = nodes + firstNode;
            hkcdSimdTree::Node* currentNode = stopNode + numNodes - 1;
            do {
                _refitNode(getLeafAabb, nodes, currentNode);
                --currentNode;
            } while (currentNode >= stopNode);
        }
    }
};

} // namespace Build
} // namespace hkcdSimdTreeUtils

template void hkcdSimdTreeUtils::Build::IRefit::_refitNode<hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs16> >(const hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs16> &, const hkcdSimdTree::Node*, hkcdSimdTree::Node* __restrict);
}   // namespace ns_hkcdSimdTreeUtils_Build_IRefit_refitNode_hkcdSimdTree
#pragma pop_macro("IREFIT_GET_INLINE")
#pragma pop_macro("IREFIT_NODE_INLINE")
#pragma pop_macro("IREFIT_OP_INLINE")
#pragma pop_macro("g_vectordConstants")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141841da0
#pragma push_macro("IREFIT_GET_INLINE")
#pragma push_macro("IREFIT_NODE_INLINE")
#pragma push_macro("IREFIT_OP_INLINE")
#pragma push_macro("g_vectordConstants")
#pragma push_macro("g_vectorfConstants")
namespace ns_hkcdSimdTreeUtils_Build_IRefit_refitNode_hkcdSimdTree_2 {
// src: PC_PDB_2019 0x141841da0
#define IREFIT_OP_INLINE __forceinline
#define IREFIT_GET_INLINE __forceinline
#define IREFIT_NODE_INLINE
#define g_vectorfConstants g_vectorfConstants_2
#define g_vectordConstants g_vectordConstants_2

struct hkAabb16 {
    hkUint16 m_min[3];
    hkUint16 m_key;
    hkUint16 m_max[3];
    hkUint16 m_key1;
};

class hkIntSpaceUtil {
public:
    __forceinline void restoreAabb(const hkAabb16& aabbI, hkAabb& aabbOut) const
    {
        hkIntVector iv;
        iv.load<4>(reinterpret_cast<const hkUint32*>(&aabbI));
        hkIntVector zero;
        zero.setZero();
        hkIntVector miI, maI;
        miI.setCombineHead16To32(zero, iv);
        maI.setCombineTail16To32(zero, iv);
        hkVector4f mi, ma;
        miI.convertS32ToF32(mi);
        maI.convertS32ToF32(ma);
        mi.mul(m_bitScaleInv);
        mi.sub(m_bitOffsetLow);
        ma.mul(m_bitScaleInv);
        ma.sub(m_bitOffsetLow);
        aabbOut.m_min = mi;
        aabbOut.m_max = ma;
    }

    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

struct hkcdFourAabb {
    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree {
    struct ICustomRefit {
        virtual ~ICustomRefit();
        virtual void getLeafAabb(hkUint32 leafKey, hkAabb* aabb) const = 0;
    };

    struct Node : public hkcdFourAabb {
        enum {
            FLAGS_IS_LEAF = 1
        };

        __forceinline void getCompoundAabb(hkAabb* __restrict aabb) const
        {
            const hkSimdFloat32 z0 = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
            aabb->m_min.set(m_lx.horizontalMin<4>(), m_ly.horizontalMin<4>(), m_lz.horizontalMin<4>(), z0);
            aabb->m_max.set(m_hx.horizontalMax<4>(), m_hy.horizontalMax<4>(), m_hz.horizontalMax<4>(), z0);
        }

        hkUint32 m_data[4];
    };
};

namespace hkcdSimdTreeUtils {
namespace Build {

struct GetLeafAabbFromAabbs {
    const hkAabb* m_aabbs;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        *aabb = m_aabbs[leafIdx];
    }
};

struct GetLeafAabbFromAabbs16 {
    const hkIntSpaceUtil m_intSpace;
    const hkUint8* m_aabbs;
    const int m_stride;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkAabb16* aabb16 = reinterpret_cast<const hkAabb16*>(m_aabbs + leafIdx * static_cast<hkUint32>(m_stride));
        m_intSpace.restoreAabb(*aabb16, *aabb);
    }
};

struct GetLeafAabbFromICustomRefit {
    const hkcdSimdTree::ICustomRefit* m_customRefit;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        m_customRefit->getLeafAabb(leafIdx, aabb);
    }
};

struct GetLeafAabbFromSpheres {
    const hkVector4f* m_spheres;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkVector4f s = m_spheres[leafIdx];
        const hkSimdFloat32 r = s.getW();
        aabb->m_min.setSub(s, r);
        aabb->m_max.setAdd(s, r);
    }
};

struct IRefit {
    virtual ~IRefit();

    template <typename TGetLeafAabb>
    struct GetClusterAabb {
        const TGetLeafAabb m_getLeafAabb;
        const hkVector4f* m_points;
        const int m_log2ClusterSize;
        const hkUint32 m_clusterSizeMask;

        IREFIT_OP_INLINE void operator()(hkUint32 cluster, hkAabb* __restrict aabb) const
        {
            const int clusterSize = static_cast<int>(cluster & m_clusterSizeMask) + 1;
            const int clusterOrigin = static_cast<int>(cluster >> m_log2ClusterSize);
            m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin].getInt24W()), aabb);
            for (int i = 1; i < clusterSize; ++i) {
                hkAabb tmp;
                m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin + i].getInt24W()), &tmp);
                aabb->includeAabb(tmp);
            }
        }
    };

protected:
    template <int IDX, typename TGetLeafAabb>
    static IREFIT_GET_INLINE void __cdecl _getAabb(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node,
        hkAabb* __restrict aabb)
    {
        const hkUint32 d = node->m_data[IDX];
        if (d != 0) {
            if (d & 1) {
                getLeafAabb(d >> 1, aabb);
            } else {
                const hkcdSimdTree::Node* __restrict child = nodes + (d >> 1);
                child->getCompoundAabb(aabb);
            }
        } else {
            aabb->setEmpty();
        }
    }

    template <typename TGetLeafAabb>
    static IREFIT_NODE_INLINE void __cdecl _refitNode(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node)
    {
        hkAabb aabb0, aabb1, aabb2, aabb3;
        _getAabb<0>(getLeafAabb, nodes, node, &aabb0);
        _getAabb<1>(getLeafAabb, nodes, node, &aabb1);
        _getAabb<2>(getLeafAabb, nodes, node, &aabb2);
        _getAabb<3>(getLeafAabb, nodes, node, &aabb3);

        hkVector4UtilImpl<float>::transpose(aabb0.m_min, aabb1.m_min, aabb2.m_min, aabb3.m_min);
        hkVector4UtilImpl<float>::transpose(aabb0.m_max, aabb1.m_max, aabb2.m_max, aabb3.m_max);

        node->m_lx = aabb0.m_min;
        node->m_ly = aabb1.m_min;
        node->m_lz = aabb2.m_min;
        node->m_hx = aabb0.m_max;
        node->m_hy = aabb1.m_max;
        node->m_hz = aabb2.m_max;
    }

    template <typename TGetLeafAabb>
    static void __cdecl _refitBranch(
        const TGetLeafAabb& getLeafAabb,
        hkcdSimdTree::Node* __restrict nodes,
        int firstNode,
        int numNodes)
    {
        if (numNodes > 0) {
            hkcdSimdTree::Node* stopNode = nodes + firstNode;
            hkcdSimdTree::Node* currentNode = stopNode + numNodes - 1;
            do {
                _refitNode(getLeafAabb, nodes, currentNode);
                --currentNode;
            } while (currentNode >= stopNode);
        }
    }
};

} // namespace Build
} // namespace hkcdSimdTreeUtils

template void hkcdSimdTreeUtils::Build::IRefit::_refitNode<hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs> >(const hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs> &, const hkcdSimdTree::Node*, hkcdSimdTree::Node* __restrict);
}   // namespace ns_hkcdSimdTreeUtils_Build_IRefit_refitNode_hkcdSimdTree_2
#pragma pop_macro("IREFIT_GET_INLINE")
#pragma pop_macro("IREFIT_NODE_INLINE")
#pragma pop_macro("IREFIT_OP_INLINE")
#pragma pop_macro("g_vectordConstants")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141842b60
#pragma push_macro("IREFIT_GET_INLINE")
#pragma push_macro("IREFIT_NODE_INLINE")
#pragma push_macro("IREFIT_OP_INLINE")
#pragma push_macro("g_vectordConstants")
#pragma push_macro("g_vectorfConstants")
namespace ns_hkcdSimdTreeUtils_Build_IRefit_refitNode_hkcdSimdTree_4 {
// src: PC_PDB_2019 0x141842b60
#define IREFIT_OP_INLINE __forceinline
#define IREFIT_GET_INLINE __forceinline
#define IREFIT_NODE_INLINE
#define g_vectorfConstants g_vectorfConstants_2
#define g_vectordConstants g_vectordConstants_2

struct hkAabb16 {
    hkUint16 m_min[3];
    hkUint16 m_key;
    hkUint16 m_max[3];
    hkUint16 m_key1;
};

class hkIntSpaceUtil {
public:
    __forceinline void restoreAabb(const hkAabb16& aabbI, hkAabb& aabbOut) const
    {
        hkIntVector iv;
        iv.load<4>(reinterpret_cast<const hkUint32*>(&aabbI));
        hkIntVector zero;
        zero.setZero();
        hkIntVector miI, maI;
        miI.setCombineHead16To32(zero, iv);
        maI.setCombineTail16To32(zero, iv);
        hkVector4f mi, ma;
        miI.convertS32ToF32(mi);
        maI.convertS32ToF32(ma);
        mi.mul(m_bitScaleInv);
        mi.sub(m_bitOffsetLow);
        ma.mul(m_bitScaleInv);
        ma.sub(m_bitOffsetLow);
        aabbOut.m_min = mi;
        aabbOut.m_max = ma;
    }

    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

struct hkcdFourAabb {
    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree {
    struct ICustomRefit {
        virtual ~ICustomRefit();
        virtual void getLeafAabb(hkUint32 leafKey, hkAabb* aabb) const = 0;
    };

    struct Node : public hkcdFourAabb {
        enum {
            FLAGS_IS_LEAF = 1
        };

        __forceinline void getCompoundAabb(hkAabb* __restrict aabb) const
        {
            const hkSimdFloat32 z0 = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
            aabb->m_min.set(m_lx.horizontalMin<4>(), m_ly.horizontalMin<4>(), m_lz.horizontalMin<4>(), z0);
            aabb->m_max.set(m_hx.horizontalMax<4>(), m_hy.horizontalMax<4>(), m_hz.horizontalMax<4>(), z0);
        }

        hkUint32 m_data[4];
    };
};

namespace hkcdSimdTreeUtils {
namespace Build {

struct GetLeafAabbFromAabbs {
    const hkAabb* m_aabbs;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        *aabb = m_aabbs[leafIdx];
    }
};

struct GetLeafAabbFromAabbs16 {
    const hkIntSpaceUtil m_intSpace;
    const hkUint8* m_aabbs;
    const int m_stride;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkAabb16* aabb16 = reinterpret_cast<const hkAabb16*>(m_aabbs + leafIdx * static_cast<hkUint32>(m_stride));
        m_intSpace.restoreAabb(*aabb16, *aabb);
    }
};

struct GetLeafAabbFromICustomRefit {
    const hkcdSimdTree::ICustomRefit* m_customRefit;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        m_customRefit->getLeafAabb(leafIdx, aabb);
    }
};

struct GetLeafAabbFromSpheres {
    const hkVector4f* m_spheres;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkVector4f s = m_spheres[leafIdx];
        const hkSimdFloat32 r = s.getW();
        aabb->m_min.setSub(s, r);
        aabb->m_max.setAdd(s, r);
    }
};

struct IRefit {
    virtual ~IRefit();

    template <typename TGetLeafAabb>
    struct GetClusterAabb {
        const TGetLeafAabb m_getLeafAabb;
        const hkVector4f* m_points;
        const int m_log2ClusterSize;
        const hkUint32 m_clusterSizeMask;

        IREFIT_OP_INLINE void operator()(hkUint32 cluster, hkAabb* __restrict aabb) const
        {
            const int clusterSize = static_cast<int>(cluster & m_clusterSizeMask) + 1;
            const int clusterOrigin = static_cast<int>(cluster >> m_log2ClusterSize);
            m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin].getInt24W()), aabb);
            for (int i = 1; i < clusterSize; ++i) {
                hkAabb tmp;
                m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin + i].getInt24W()), &tmp);
                aabb->includeAabb(tmp);
            }
        }
    };

protected:
    template <int IDX, typename TGetLeafAabb>
    static IREFIT_GET_INLINE void __cdecl _getAabb(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node,
        hkAabb* __restrict aabb)
    {
        const hkUint32 d = node->m_data[IDX];
        if (d != 0) {
            if (d & 1) {
                getLeafAabb(d >> 1, aabb);
            } else {
                const hkcdSimdTree::Node* __restrict child = nodes + (d >> 1);
                child->getCompoundAabb(aabb);
            }
        } else {
            aabb->setEmpty();
        }
    }

    template <typename TGetLeafAabb>
    static IREFIT_NODE_INLINE void __cdecl _refitNode(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node)
    {
        hkAabb aabb0, aabb1, aabb2, aabb3;
        _getAabb<0>(getLeafAabb, nodes, node, &aabb0);
        _getAabb<1>(getLeafAabb, nodes, node, &aabb1);
        _getAabb<2>(getLeafAabb, nodes, node, &aabb2);
        _getAabb<3>(getLeafAabb, nodes, node, &aabb3);

        hkVector4UtilImpl<float>::transpose(aabb0.m_min, aabb1.m_min, aabb2.m_min, aabb3.m_min);
        hkVector4UtilImpl<float>::transpose(aabb0.m_max, aabb1.m_max, aabb2.m_max, aabb3.m_max);

        node->m_lx = aabb0.m_min;
        node->m_ly = aabb1.m_min;
        node->m_lz = aabb2.m_min;
        node->m_hx = aabb0.m_max;
        node->m_hy = aabb1.m_max;
        node->m_hz = aabb2.m_max;
    }

    template <typename TGetLeafAabb>
    static void __cdecl _refitBranch(
        const TGetLeafAabb& getLeafAabb,
        hkcdSimdTree::Node* __restrict nodes,
        int firstNode,
        int numNodes)
    {
        if (numNodes > 0) {
            hkcdSimdTree::Node* stopNode = nodes + firstNode;
            hkcdSimdTree::Node* currentNode = stopNode + numNodes - 1;
            do {
                _refitNode(getLeafAabb, nodes, currentNode);
                --currentNode;
            } while (currentNode >= stopNode);
        }
    }
};

} // namespace Build
} // namespace hkcdSimdTreeUtils

template void hkcdSimdTreeUtils::Build::IRefit::_refitNode<hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromSpheres> >(const hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromSpheres> &, const hkcdSimdTree::Node*, hkcdSimdTree::Node* __restrict);
}   // namespace ns_hkcdSimdTreeUtils_Build_IRefit_refitNode_hkcdSimdTree_4
#pragma pop_macro("IREFIT_GET_INLINE")
#pragma pop_macro("IREFIT_NODE_INLINE")
#pragma pop_macro("IREFIT_OP_INLINE")
#pragma pop_macro("g_vectordConstants")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141843810
#pragma push_macro("IREFIT_GET_INLINE")
#pragma push_macro("IREFIT_NODE_INLINE")
#pragma push_macro("IREFIT_OP_INLINE")
#pragma push_macro("g_vectordConstants")
#pragma push_macro("g_vectorfConstants")
namespace ns_hkcdSimdTreeUtils_Build_IRefit_refitNode_hkcdSimdTree_6 {
// src: PC_PDB_2019 0x141843810
#define IREFIT_OP_INLINE __forceinline
#define IREFIT_GET_INLINE __forceinline
#define IREFIT_NODE_INLINE
#define g_vectorfConstants g_vectorfConstants_2
#define g_vectordConstants g_vectordConstants_2

struct hkAabb16 {
    hkUint16 m_min[3];
    hkUint16 m_key;
    hkUint16 m_max[3];
    hkUint16 m_key1;
};

class hkIntSpaceUtil {
public:
    __forceinline void restoreAabb(const hkAabb16& aabbI, hkAabb& aabbOut) const
    {
        hkIntVector iv;
        iv.load<4>(reinterpret_cast<const hkUint32*>(&aabbI));
        hkIntVector zero;
        zero.setZero();
        hkIntVector miI, maI;
        miI.setCombineHead16To32(zero, iv);
        maI.setCombineTail16To32(zero, iv);
        hkVector4f mi, ma;
        miI.convertS32ToF32(mi);
        maI.convertS32ToF32(ma);
        mi.mul(m_bitScaleInv);
        mi.sub(m_bitOffsetLow);
        ma.mul(m_bitScaleInv);
        ma.sub(m_bitOffsetLow);
        aabbOut.m_min = mi;
        aabbOut.m_max = ma;
    }

    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

struct hkcdFourAabb {
    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree {
    struct ICustomRefit {
        virtual ~ICustomRefit();
        virtual void getLeafAabb(hkUint32 leafKey, hkAabb* aabb) const = 0;
    };

    struct Node : public hkcdFourAabb {
        enum {
            FLAGS_IS_LEAF = 1
        };

        __forceinline void getCompoundAabb(hkAabb* __restrict aabb) const
        {
            const hkSimdFloat32 z0 = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
            aabb->m_min.set(m_lx.horizontalMin<4>(), m_ly.horizontalMin<4>(), m_lz.horizontalMin<4>(), z0);
            aabb->m_max.set(m_hx.horizontalMax<4>(), m_hy.horizontalMax<4>(), m_hz.horizontalMax<4>(), z0);
        }

        hkUint32 m_data[4];
    };
};

namespace hkcdSimdTreeUtils {
namespace Build {

struct GetLeafAabbFromAabbs {
    const hkAabb* m_aabbs;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        *aabb = m_aabbs[leafIdx];
    }
};

struct GetLeafAabbFromAabbs16 {
    const hkIntSpaceUtil m_intSpace;
    const hkUint8* m_aabbs;
    const int m_stride;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkAabb16* aabb16 = reinterpret_cast<const hkAabb16*>(m_aabbs + leafIdx * static_cast<hkUint32>(m_stride));
        m_intSpace.restoreAabb(*aabb16, *aabb);
    }
};

struct GetLeafAabbFromICustomRefit {
    const hkcdSimdTree::ICustomRefit* m_customRefit;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        m_customRefit->getLeafAabb(leafIdx, aabb);
    }
};

struct GetLeafAabbFromSpheres {
    const hkVector4f* m_spheres;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkVector4f s = m_spheres[leafIdx];
        const hkSimdFloat32 r = s.getW();
        aabb->m_min.setSub(s, r);
        aabb->m_max.setAdd(s, r);
    }
};

struct IRefit {
    virtual ~IRefit();

    template <typename TGetLeafAabb>
    struct GetClusterAabb {
        const TGetLeafAabb m_getLeafAabb;
        const hkVector4f* m_points;
        const int m_log2ClusterSize;
        const hkUint32 m_clusterSizeMask;

        IREFIT_OP_INLINE void operator()(hkUint32 cluster, hkAabb* __restrict aabb) const
        {
            const int clusterSize = static_cast<int>(cluster & m_clusterSizeMask) + 1;
            const int clusterOrigin = static_cast<int>(cluster >> m_log2ClusterSize);
            m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin].getInt24W()), aabb);
            for (int i = 1; i < clusterSize; ++i) {
                hkAabb tmp;
                m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin + i].getInt24W()), &tmp);
                aabb->includeAabb(tmp);
            }
        }
    };

protected:
    template <int IDX, typename TGetLeafAabb>
    static IREFIT_GET_INLINE void __cdecl _getAabb(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node,
        hkAabb* __restrict aabb)
    {
        const hkUint32 d = node->m_data[IDX];
        if (d != 0) {
            if (d & 1) {
                getLeafAabb(d >> 1, aabb);
            } else {
                const hkcdSimdTree::Node* __restrict child = nodes + (d >> 1);
                child->getCompoundAabb(aabb);
            }
        } else {
            aabb->setEmpty();
        }
    }

    template <typename TGetLeafAabb>
    static IREFIT_NODE_INLINE void __cdecl _refitNode(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node)
    {
        hkAabb aabb0, aabb1, aabb2, aabb3;
        _getAabb<0>(getLeafAabb, nodes, node, &aabb0);
        _getAabb<1>(getLeafAabb, nodes, node, &aabb1);
        _getAabb<2>(getLeafAabb, nodes, node, &aabb2);
        _getAabb<3>(getLeafAabb, nodes, node, &aabb3);

        hkVector4UtilImpl<float>::transpose(aabb0.m_min, aabb1.m_min, aabb2.m_min, aabb3.m_min);
        hkVector4UtilImpl<float>::transpose(aabb0.m_max, aabb1.m_max, aabb2.m_max, aabb3.m_max);

        node->m_lx = aabb0.m_min;
        node->m_ly = aabb1.m_min;
        node->m_lz = aabb2.m_min;
        node->m_hx = aabb0.m_max;
        node->m_hy = aabb1.m_max;
        node->m_hz = aabb2.m_max;
    }

    template <typename TGetLeafAabb>
    static void __cdecl _refitBranch(
        const TGetLeafAabb& getLeafAabb,
        hkcdSimdTree::Node* __restrict nodes,
        int firstNode,
        int numNodes)
    {
        if (numNodes > 0) {
            hkcdSimdTree::Node* stopNode = nodes + firstNode;
            hkcdSimdTree::Node* currentNode = stopNode + numNodes - 1;
            do {
                _refitNode(getLeafAabb, nodes, currentNode);
                --currentNode;
            } while (currentNode >= stopNode);
        }
    }
};

} // namespace Build
} // namespace hkcdSimdTreeUtils

template void hkcdSimdTreeUtils::Build::IRefit::_refitNode<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs>(const hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs&, const hkcdSimdTree::Node*, hkcdSimdTree::Node* __restrict);
}   // namespace ns_hkcdSimdTreeUtils_Build_IRefit_refitNode_hkcdSimdTree_6
#pragma pop_macro("IREFIT_GET_INLINE")
#pragma pop_macro("IREFIT_NODE_INLINE")
#pragma pop_macro("IREFIT_OP_INLINE")
#pragma pop_macro("g_vectordConstants")
#pragma pop_macro("g_vectorfConstants")
