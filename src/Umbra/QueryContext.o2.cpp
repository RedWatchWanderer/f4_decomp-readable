// Functions of Umbra/QueryContext in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <new>
#include <stdint.h>

// @f4 0x142902930
namespace ns_Umbra_QueryContext_ctor {
// Umbra visibility query context. Layout matches the destructor at
// 0x142902c00; field names other than the callee are guesses.
namespace Umbra
{
// Bump allocator that takes its block from the top of a parent allocator.
struct StackAlloc
{
    StackAlloc(StackAlloc* pParent) :
        parent(pParent)
    {
        size_t size = (pParent->end - pParent->current - 16) & ~(size_t)15;
        start = (uint8_t*)pParent->allocate(size, NULL);
        current = start;
        end = start + size;
        capacity = end - start;
    }
    void* allocate(size_t size, const char* info)
    {
        size = (size + 15) & ~(size_t)15;
        if (current + size > end)
            return NULL;
        uint8_t* p = current;
        current += size;
        return p;
    }

    StackAlloc* parent;    // 00
    uint8_t* start;        // 08
    uint8_t* end;          // 10
    uint8_t* current;      // 18
    size_t capacity;       // 20
};

class TagManager
{
public:
    uint32_t uiUnknown00;  // meaning unknown
    int iTag;              // 04
};

struct QueryState
{
    TagManager getTagManager() const;

    uint64_t uiUnknown00;  // meaning unknown
    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
    uint64_t uiUnknown30;  // meaning unknown
    uint64_t uiUnknown38;  // meaning unknown
    uint64_t uiUnknown40;  // meaning unknown
    uint64_t uiUnknown48;  // meaning unknown
    uint64_t uiUnknown50;  // meaning unknown
    uint64_t uiUnknown58;  // meaning unknown
    uint64_t uiUnknown60;  // meaning unknown
    uint64_t uiUnknown68;  // meaning unknown
    uint64_t uiUnknown70;  // meaning unknown
    uint64_t uiUnknown78;  // meaning unknown
    uint64_t uiUnknown80;  // meaning unknown
    uint64_t uiUnknown88;  // meaning unknown
    uint64_t uiUnknown90;  // meaning unknown
    StackAlloc* allocator; // 98
};

// Saves the current tag and restores it on destruction.
struct ScopedTag
{
    ScopedTag() :
        pManager(NULL),
        iSavedTag(-1)
    {
    }

    TagManager* pManager;  // 00
    int iSavedTag;         // 08
};

// Holds the old SSE exception mask bits.
struct FPUStateScope
{
    uint32_t uiSavedState; // 00
};

class QueryContext
{
public:
    enum
    {
        kNumStats = 13
    };

    QueryContext(QueryState* pState, uint32_t uiFlags);

    QueryState* state;           // 00
    StackAlloc allocator;        // 08
    int iUnknown30;              // meaning unknown
    int error;                   // 34
    uint32_t flags;              // 38
    ScopedTag kSavedTag;         // 40
    TagManager kTagManager;      // 50
    FPUStateScope kFPUState;     // 58
    uint64_t uiUnknown60;        // meaning unknown
    int* stats;                  // 68
};
}

// src: reasoned name (constructor of the context torn down at 0x142902c00)
Umbra::QueryContext::QueryContext(QueryState* pState, uint32_t uiFlags) :
    state(pState),
    allocator(pState->allocator),
    iUnknown30(0),
    error(0),
    flags(uiFlags),
    kTagManager(pState->getTagManager()),
    uiUnknown60(0)
{
    // Mask all SSE exceptions for the query; keep the old mask bits.
    uint32_t uiState = _mm_getcsr() & 0x1f80;
    _mm_setcsr(_mm_getcsr() | 0x1f80);
    kFPUState.uiSavedState = uiState;
    // Counter block with a 16-byte header that holds the element count.
    int* pBlock = (int*)allocator.allocate(16 + kNumStats * sizeof(int), NULL);
    pBlock[0] = kNumStats;
    stats = pBlock + 4;
    for (int i = 0; i < kNumStats; i++)
        stats[i] = -1;
}
}   // namespace ns_Umbra_QueryContext_ctor

// @f4 0x142902c00
namespace ns_Umbra_QueryContext_dtor {
extern const char string_3615[];
extern const char string_3616[];
extern const char string_3617[];
extern const char string_3618[];
extern const char string_3619[];
extern const char string_3620[];
extern const char string_3621[];

namespace Umbra
{

// Receiver of the per-query counters; the game's class has more slots before the reporting one.
class QueryStats
{
public:
    virtual void unused00();
    virtual void unused08();
    virtual void unused10();
    virtual void unused18();
    virtual void unused20();
    virtual void report(const char* name, int value);
};

struct QueryState
{
    void* unused00;
    void* unused08;
    void* unused10;
    void* unused18;
    void* unused20;
    void* unused28;
    void* unused30;
    void* unused38;
    QueryStats* stats;
};

// A sub-allocator carved out of another StackAlloc: allocations bump m_current towards m_end,
// and releasing rewinds m_current to the block's start. Blocks that can be released while the
// context is alive carry a 16-byte header in front of the returned pointer (the element count).
struct StackAlloc
{
    StackAlloc* m_parent;
    void* m_base;
    void* m_end;
    void* m_current;
    size_t m_size;

    ~StackAlloc()
    {
        if (m_parent)
            m_parent->deallocate(m_base);
    }

    void deallocate(void* ptr)
    {
        if (ptr)
            m_current = ptr;
    }
};

// Destroys the elements of an array allocated with a header and releases the block it lives in.
template <typename T>
inline void deleteArray(StackAlloc& alloc, T* ptr)
{
    if (ptr)
    {
        int* header = (int*)((char*)ptr - 16);
        int count = *header;
        for (int i = 0; i < count; ++i)
            ptr[i].~T();
        alloc.deallocate(header);
    }
}

struct TagManager
{
    int m_baseTag;
    int m_currentTag;
};

struct TagScope
{
    TagManager* m_manager;
    int m_savedTag;

    ~TagScope()
    {
        if (m_manager)
            m_manager->m_currentTag = m_savedTag;
    }
};

class QueryContext
{
public:
    ~QueryContext();

    QueryState* m_state;           // 0x00
    StackAlloc m_allocator;        // 0x08 .. 0x30
    void* m_unk30;                 // 0x30
    unsigned int m_flags;          // 0x38
    unsigned int m_pad3c;          // 0x3c
    TagScope m_tagScope;           // 0x40 .. 0x50
    TagManager m_tagManager;       // 0x50 .. 0x58
    unsigned int m_mxcsr;          // 0x58
    unsigned int m_pad5c;          // 0x5c
    void* m_unk60;                 // 0x60
    int* m_stats;                  // 0x68: the query's counters, the block starts 16 bytes earlier
};

// src: PC_PDB_2019 0x142902c00, paired with ??0QueryContext@Umbra@@QEAA@PEAUQueryState@1@I@Z
QueryContext::~QueryContext()
{
    if (m_state->stats != NULL && (m_flags & 0x400) != 0)
    {
        if (m_stats[0] >= 0)
            m_state->stats->report(string_3615, m_stats[0]);
        if (m_stats[1] >= 0)
            m_state->stats->report(string_3616, m_stats[1]);
        if (m_stats[2] >= 0)
            m_state->stats->report(string_3617, m_stats[2]);
        if (m_stats[3] >= 0)
            m_state->stats->report(string_3618, m_stats[3]);
        if (m_stats[6] >= 0)
            m_state->stats->report(string_3619, m_stats[6]);
        if (m_stats[4] >= 0)
            m_state->stats->report(string_3620, m_stats[4]);
        if (m_stats[11] >= 0)
            m_state->stats->report(string_3621, m_stats[11]);
    }

    deleteArray(m_allocator, m_stats);

    _mm_setcsr((_mm_getcsr() & 0xFFFFE07F) | m_mxcsr);
}

}
}   // namespace ns_Umbra_QueryContext_dtor

// @f4 0x142904120
namespace ns_Umbra_QueryContext_findSlot {
// src: reasoned layouts from the point locator constructor and traversal initializer.
namespace Umbra
{
class Vector3
{
public:
    Vector3() : x(0.0f), y(0.0f), z(0.0f) {}
    Vector3& operator=(const Vector3& v)
    {
        x = v.x;
        y = v.y;
        z = v.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

class AABB
{
public:
    AABB() {}

    Vector3 m_min;
    Vector3 m_max;
};

class KDTree
{
public:
    KDTree() : m_numNodes(0), m_treeData(0) {}
    // Q14: the bit-vector dword count is used unsigned (the game zero-extends the shifted count for the pointer)
    KDTree(int numNodes, const uint32_t* treeData)
        : m_numNodes(numNodes), m_treeData(treeData), m_lut(treeData + (uint32_t)((numNodes * 2 + 31) >> 5))
    {
    }

    static int getLUTSize(int numNodes) throw(); // Q14: the query does not unwind through the lookup-size calculation.

    int m_numNodes;
    const uint32_t* m_treeData;
    const uint32_t* m_lut;
};

class DataArray
{
public:
    DataArray() : m_base(0), m_layout(0, 0, 0) {}
    DataArray(const void* base, uint32_t offset, uint32_t elemSize, int count)
        : m_base(base), m_layout(offset, elemSize, count)
    {
    }

    const void* getPtr() const
    {
        const void* p = 0;
        if (m_layout.element.offset)
            p = (const uint8_t*)m_base + m_layout.element.offset;
        return p;
    }

    const void* m_base;
    struct Layout
    {
        Layout(uint32_t offset, uint32_t elemSize, int count)
            : element(offset, elemSize), count(count)
        {
        }

        // Q14: The offset and stride are initialized together.
        struct Element
        {
            Element(uint32_t offset, uint32_t elemSize) : offset(offset), elemSize(elemSize) {}
            uint32_t offset;
            uint32_t elemSize;
        } element;
        int count;
    } m_layout;
};

}

// A box on the traversal stack: bounds, node index, split side and axis, and a face mask.
struct TraversalBox
{
    TraversalBox() : nodeIndex(-1) {}

    Umbra::Vector3 minimum;
    int32_t nodeIndex;
    Umbra::Vector3 maximum;
    uint8_t side;
    uint8_t axis;
    uint8_t faceMask;
    uint8_t reserved;
};

struct TraversalEntry
{
    TraversalBox box;
    uint32_t childFlags;
    uint32_t pointMask;
};

// The tree a traversal walks: the node bits and the split-plane values.
struct TreeData
{
    Umbra::KDTree tree;
    Umbra::DataArray splits;
};

struct TraversalStack
{
    TreeData data;
    int32_t top;
    TraversalEntry entries[40];
};

// The point locator of the tome's tile tree (layout from its kept constructor 0x1429028d0 and find 0x1428e2450).
namespace Umbra
{
class ImpTome
{
public:
    int getNumNodes() const { return m_treeHeader >> 5; }
    AABB getAABB() const
    {
        AABB bounds;
        bounds.m_min = m_aabb.m_min;
        // Q14: Transfer the upper corner's scalar lanes.
        const Vector3& maximum = m_aabb.m_max;
        const __m128 x = _mm_load_ss(&maximum.x);
        _mm_store_ss(&bounds.m_max.x, x);
        const __m128 y = _mm_load_ss(&maximum.y);
        _mm_store_ss(&bounds.m_max.y, y);
        bounds.m_max.z = maximum.z;
        return bounds;
    }
    DataArray getTreeData() const
    {
        const int numNodes = getNumNodes();
        return DataArray(this, m_treeDataOffset, 4, ((numNodes * 2 + 31) >> 5) + (KDTree::getLUTSize(numNodes) >> 2));
    }
    DataArray getSplitValues() const { return DataArray(this, m_splitValueOffset, 4, getNumNodes()); }

    uint32_t headerMagic;
    uint32_t dataSize;
    uint32_t headerChecksum;
    uint32_t version;
    uint32_t tileCount;
    AABB m_aabb;
    uint32_t m_treeHeader;
    uint32_t m_treeDataOffset;
    uint32_t auxiliaryDataOffset;
    uint32_t auxiliaryDataCount;
    uint32_t m_splitValueOffset;
};

class StackAlloc
{
public:
    void* allocate(size_t size, const char* info)
    {
        uint8_t* p = m_cur;
        uint8_t* next = p + ((size + 15) & ~(size_t)15);
        if (next > m_end)
            return 0;
        m_cur = next;
        return p;
    }
    void deallocate(void* p)
    {
        if (p)
            m_cur = (uint8_t*)p;
    }

    void* m_allocationBase;
    void* m_allocationOwner;
    uint8_t* m_end;
    uint8_t* m_cur;
};

// src: reasoned name for the stack allocator's scoped rewind.
class ScopedStackRewind
{
public:
    ScopedStackRewind(StackAlloc& allocator, void* allocation)
        : m_allocator(allocator), m_allocation(allocation)
    {
    }
    ~ScopedStackRewind() { m_allocator.deallocate(m_allocation); }

private:
    StackAlloc& m_allocator;
    void* m_allocation;
};

class KDTreePointLocator
{
public:
    KDTreePointLocator();

    bool Umbra_NodeLocator_findNode(const TreeData& data, const AABB& bounds, const Vector3& point, TraversalBox& node) throw(); // Q14: the query does not unwind through traversal.

    Vector3 m_point;
    TraversalStack m_stack;
    bool m_first;
};

inline KDTreePointLocator::KDTreePointLocator()
{
}

struct QueryState
{
    const ImpTome* m_tome;
};

class QueryContext
{
public:
    int findSlot(const Vector3& point);

    QueryState* m_state;
    StackAlloc m_stackAlloc;
};

// src: reasoned name (unknown; finds the index of the tome tree leaf that holds a point, with a point locator taken
// from the query's stack allocator)
int QueryContext::findSlot(const Vector3& point)
{
    int result = -1;
    KDTreePointLocator* locator = new (m_stackAlloc.allocate(sizeof(KDTreePointLocator), 0)) KDTreePointLocator();
    if (!locator)
        return result;
    {
        const DataArray treeData = m_state->m_tome->getTreeData();
        const uint32_t* nodes = (const uint32_t*)treeData.getPtr();
        ScopedStackRewind rewind(m_stackAlloc, locator);
        if (!nodes)
            return result;
        const DataArray splits = m_state->m_tome->getSplitValues();
        TreeData data = {KDTree(m_state->m_tome->getNumNodes(), nodes), splits};
        TraversalBox node;
        if (locator->Umbra_NodeLocator_findNode(data, m_state->m_tome->getAABB(), point, node))
            result = node.nodeIndex;
    }
    return result;
}
}
}   // namespace ns_Umbra_QueryContext_findSlot

// @f4 0x1429045d0
namespace ns_Umbra_QueryContext_getGateCost_Umbra_MappedTile_Umbra_Portal {
namespace Umbra
{
    // Private stand-ins; layouts as in QueryState::mapTome (0x142905060). Names: src: reasoned.
    struct ImpTile
    {
        uint8_t unknown000[0x78];
        unsigned int gateIndexOffset;
    };

    struct TileEntry
    {
        uint8_t unknown000[0x10];
        unsigned int gateRemapOffset;
    };

    // src: reasoned
    template <class T> struct DataArray
    {
        const void* m_base;
        unsigned int m_ofs;
        DataArray(const void* b, unsigned int o) : m_base(b), m_ofs(o) {}
        const T& operator[](int i) const { return ((const T*)((const char*)m_base + m_ofs))[i]; }
    };


    // src: PDB 1.10.155 (class name)
    class MappedTile
    {
    public:
        int index;
        int unknown004;
        const TileEntry* entry;
        const ImpTile* tile;
        const char* base;
        int start;
        int nextStart;
        int length;
        int unknown02c;
        // src: reasoned (portal gate index, remapped through the tile entry when there is one)
        int getGate(int idx) const
        {
            const ImpTile* t = tile;
            int gate = DataArray<int>(t, t->gateIndexOffset)[idx];
            return entry ? DataArray<int>(base, entry->gateRemapOffset)[gate] : gate;
        }
    };

    // src: PDB 1.10.155 (class name)
    class Portal
    {
    public:
        uint64_t unknown000;
        unsigned int gates;
    };

    struct QueryState
    {
        uint64_t unknown000[4];
        const float* gateCosts;

        uint8_t unknown028[0x88];
        MappedTile mappedTile;
    };

    // src: PDB 1.10.155 (class and method names)
    class QueryContext
    {
    public:
        float getGateCost(const MappedTile& mapped, const Portal& portal);
        float getGateCost(const Portal& portal);

    private:
        QueryState* m_state;
    };

    float QueryContext::getGateCost(const MappedTile& mapped, const Portal& portal)
    {
        if (m_state->gateCosts == 0)
            return 0.0f;
        float cost = 0.0f;
        int count = portal.gates & 0xfff;
        for (int i = 0; i < count; i++)
        {
            int start = portal.gates >> 12;
            int gate = mapped.getGate(start + i);
            cost += m_state->gateCosts[gate];
        }
        return cost;
    }
}
}   // namespace ns_Umbra_QueryContext_getGateCost_Umbra_MappedTile_Umbra_Portal

// @f4 0x142904770
namespace ns_Umbra_QueryContext_getGateCost_Umbra_Portal {
namespace Umbra
{
    // Private stand-ins; layouts as in QueryState::mapTome (0x142905060). Names: src: reasoned.
    struct ImpTile
    {
        uint8_t unknown000[0x78];
        unsigned int gateIndexOffset;
    };

    struct TileEntry
    {
        uint8_t unknown000[0x10];
        unsigned int gateRemapOffset;
    };

    // src: reasoned
    template <class T> struct DataArray
    {
        const void* m_base;
        unsigned int m_ofs;
        DataArray(const void* b, unsigned int o) : m_base(b), m_ofs(o) {}
        const T& operator[](int i) const { return ((const T*)((const char*)m_base + m_ofs))[i]; }
    };


    // src: PDB 1.10.155 (class name)
    class MappedTile
    {
    public:
        int index;
        int unknown004;
        const TileEntry* entry;
        const ImpTile* tile;
        const char* base;
        int start;
        int nextStart;
        int length;
        int unknown02c;
        // src: reasoned (portal gate index, remapped through the tile entry when there is one)
        int getGate(int idx) const
        {
            const ImpTile* t = tile;
            int gate = DataArray<int>(t, t->gateIndexOffset)[idx];
            return entry ? DataArray<int>(base, entry->gateRemapOffset)[gate] : gate;
        }
    };

    // src: PDB 1.10.155 (class name)
    class Portal
    {
    public:
        uint64_t unknown000;
        unsigned int gates;
    };

    struct QueryState
    {
        uint64_t unknown000[4];
        const float* gateCosts;
        uint8_t unknown028[0x88];
        MappedTile mappedTile;
    };

    // src: PDB 1.10.155 (class and method names)
    class QueryContext
    {
    public:
        float getGateCost(const MappedTile& mapped, const Portal& portal);
        float getGateCost(const Portal& portal);

    private:
        QueryState* m_state;
    };

    float QueryContext::getGateCost(const Portal& portal)
    {
        if (m_state->gateCosts == 0)
            return 0.0f;
        float cost = 0.0f;
        int count = portal.gates & 0xfff;
        for (int i = 0; i < count; i++)
        {
            int start = portal.gates >> 12;
            int gate = m_state->mappedTile.getGate(start + i);
            cost += m_state->gateCosts[gate];
        }
        return cost;
    }
}
}   // namespace ns_Umbra_QueryContext_getGateCost_Umbra_Portal

// @f4 0x142904c60
namespace ns_Umbra_QueryContext_isGateOpen_Umbra_MappedTile_Umbra_Portal {
namespace Umbra
{
    // Private stand-ins; layouts as in QueryState::mapTome (0x142905060). Names: src: reasoned.
    struct ImpTile
    {
        uint8_t unknown000[0x78];
        unsigned int gateIndexOffset;
    };

    struct TileEntry
    {
        uint8_t unknown000[0x10];
        unsigned int gateRemapOffset;
    };

    // src: reasoned
    template <class T> struct DataArray
    {
        const void* m_base;
        unsigned int m_ofs;
        DataArray(const void* b, unsigned int o) : m_base(b), m_ofs(o) {}
        const T& operator[](int i) const { return ((const T*)((const char*)m_base + m_ofs))[i]; }
    };


    // src: PDB 1.10.155 (class name)
    class MappedTile
    {
    public:
        int index;
        int unknown004;
        const TileEntry* entry;
        const ImpTile* tile;
        const char* base;
        int start;
        int nextStart;
        int length;
        int unknown02c;
        // src: reasoned (portal gate index, remapped through the tile entry when there is one)
        int getGate(int idx) const
        {
            const ImpTile* t = tile;
            int gate = DataArray<int>(t, t->gateIndexOffset)[idx];
            return entry ? DataArray<int>(base, entry->gateRemapOffset)[gate] : gate;
        }
    };

    // src: PDB 1.10.155 (class name)
    class Portal
    {
    public:
        uint64_t unknown000;
        unsigned int gates;
    };

    struct QueryState
    {
        uint64_t unknown000[3];
        const uint32_t* gateBits;
        const float* gateCosts;
        // src: reasoned (inline gate-bit test; the bool result is kept for the bytes)
        bool isGateOpen(int gate) const
        {
            bool open = true;
            if (gateBits && gate >= 0)
                open = (gateBits[gate >> 5] & (1u << (gate & 31))) != 0;
            return open;
        }
        uint8_t unknown028[0x88];
        MappedTile mappedTile;
    };

    // src: PDB 1.10.155 (class and method names)
    class QueryContext
    {
    public:
        bool isGateOpen(const MappedTile& mapped, const Portal& portal); // src: PDB 1.10.155

    private:
        QueryState* m_state;
    };

    bool QueryContext::isGateOpen(const MappedTile& mapped, const Portal& portal)
    {
        int count = portal.gates & 0xfff;
        for (int i = 0; i < count; i++)
        {
            int start = portal.gates >> 12;
            int gate = mapped.getGate(start + i);
            if (!m_state->isGateOpen(gate))
                return false;
        }
        return true;
    }
}
}   // namespace ns_Umbra_QueryContext_isGateOpen_Umbra_MappedTile_Umbra_Portal

// @f4 0x142904d20
namespace ns_Umbra_QueryContext_isGateOpen_Umbra_Portal {
// Class and method names: src: PDB 1.10.155. Members are private stand-ins by offset
// (layouts as in QueryState::mapTome 0x142905060 and getGateCost 0x1429045d0); src: reasoned.
namespace Umbra
{
	struct ImpTile
	{
		uint8_t unknown000[0x78];
		unsigned int gateIndexOffset;
	};

	struct TileEntry
	{
		uint8_t unknown000[0x10];
		unsigned int gateRemapOffset;
	};

	class MappedTile
	{
	public:
		int index;
		int unknown004;
		const TileEntry* entry;
		const ImpTile* tile;
		const char* base;
		int start;
		int nextStart;
		int length;
		int unknown02c;
	};

	class Portal
	{
	public:
		uint64_t unknown000;
		unsigned int gates;
	};

	struct QueryState
	{
		uint64_t unknown000[3];
		const uint32_t* gateBits;
		const float* gateCosts;
		// src: reasoned (inline gate-bit test; the bool result is kept for the bytes)
		bool isGateOpen(int gate) const
		{
			bool open = true;
			if (gateBits && gate >= 0)
				open = (gateBits[gate >> 5] & (1u << (gate & 31))) != 0;
			return open;
		}
		uint8_t unknown028[0x88];
		MappedTile mappedTile;
	};

	// src: reasoned (Umbra-style "base + byte offset, then index" accessor)
	template <class T> struct DataArray
	{
		const void* m_base;
		unsigned int m_ofs;
		DataArray(const void* b, unsigned int o) : m_base(b), m_ofs(o) {}
		const T& operator[](int i) const { return ((const T*)((const char*)m_base + m_ofs))[i]; }
	};

	class QueryContext
	{
	public:
		bool isGateOpen(const MappedTile& mapped, const Portal& portal);
		bool isGateOpen(const Portal& portal); // src: PDB 1.10.155

	private:
		QueryState* m_state;
	};

	bool QueryContext::isGateOpen(const Portal& portal)
	{
		int count = portal.gates & 0xfff;
		for (int i = 0; i < count; i++)
		{
			int start = portal.gates >> 12;
			const QueryState* state = m_state;
			const MappedTile& mapped = state->mappedTile;
			int gate = DataArray<int>(mapped.tile, mapped.tile->gateIndexOffset)[start + i];
			if (mapped.entry != 0)
				gate = DataArray<int>(mapped.base, mapped.entry->gateRemapOffset)[gate];
			if (!m_state->isGateOpen(gate))
				return false;
		}
		return true;
	}
}
}   // namespace ns_Umbra_QueryContext_isGateOpen_Umbra_Portal

// @f4 0x142904e50
namespace ns_Umbra_QueryContext_mapTile_int {
namespace Umbra
{
class ImpTome;
class ImpTile;

class DataPtr
{
 public:
    template <class T> const T* getPtr(const void* base) const
    {
        return !m_offset ? 0 : (const T*)((const char*)base + m_offset);
    }

    unsigned int m_offset;
};

class ArrayMapper
{
 public:
    template <class T> T get(int index) const
    {
        return *(const T*)((const char*)m_data + (size_t)index * m_elemSize);
    }

 private:
    void* m_allocator;
    void* m_data;
    unsigned char m_pad10[0x18];
    int m_elemSize;
};

class MappedTome
{
 public:
    unsigned char m_pad[0x30];
    bool m_mapped;
};

class QueryState
{
 public:
    const ImpTome* m_tome;
    const MappedTome* m_mappedTome;
    const ArrayMapper* m_tiles;
};

class QueryContext
{
 private:
    const ImpTile* mapTile(int index);

    QueryState* m_state;
};

// src: PDB 1.10.155 0x142904e50 (Umbra::QueryContext::mapTile(int))
const ImpTile* QueryContext::mapTile(int index)
{
    QueryState* state = m_state;
    return (state->m_mappedTome && state->m_mappedTome->m_mapped) ? state->m_tiles->get<const ImpTile*>(index) : state->m_tiles->get<DataPtr>(index).getPtr<ImpTile>(state->m_tome);
}
}
}   // namespace ns_Umbra_QueryContext_mapTile_int

// @f4 0x142904ea0
namespace ns_Umbra_QueryContext_mapTile_Umbra_MappedTile_int {
namespace Umbra
{
    // Private stand-ins until the shared headers have the Umbra types; layouts as in the matched
    // QueryState::mapTome (0x142905060). Names: src: reasoned.
    struct ImpTome
    {
        uint8_t unknown000[0xb4];
        unsigned int unknown0b4;
        unsigned int unknown0b8;
    };

    struct ImpTomeCollection
    {
        uint8_t unknown000[0x30];
        bool absoluteTiles;
        uint8_t unknown031[0xf];
        uint64_t base;
        unsigned int tileTomeOffset;
        unsigned int unknown04c;
    };

    struct TileTable
    {
        void* unknown000;
        char* data;
        uint8_t unknown010[0x18];
        int stride;
    };

    struct TileTomeEntry
    {
        int tomeIndex;
        int unknown004;
        uint64_t unknown008;
        int tileIndex;
    };

    class MappedTome
    {
    public:
        int index;
        int unknown004;
        void* entry;
        uint64_t entryValue;
        ImpTome* tome;
        int start;
        int nextStart;
        int length;
        int unknown02c;

        // src: reasoned
        MappedTome() : index(-1), entry(0), entryValue(0), tome(0) {}
        explicit MappedTome(ImpTome* t) : index(0), entry(0), entryValue((uint64_t)t), tome(t), start(0), nextStart(0), length(0) {}
    };

    class MappedTile
    {
    public:
        MappedTome mappedTome;
        const void* tile;
        const TileTomeEntry* tileTome;
        int tileIndex;
        int unknown044;

        // src: reasoned
        MappedTile() : tile(0), tileTome(0) {}
        MappedTile(const MappedTome& m, const void* t, const TileTomeEntry* tt, int i) : mappedTome(m), tile(t), tileTome(tt), tileIndex(tt ? tt->tileIndex : i) {}
    };

    struct QueryState
    {
        ImpTome* tome;
        ImpTomeCollection* collection;
        TileTable* tiles;
        uint8_t unknown018[0x98];
        MappedTome mappedTome;
    };

    // src: PDB 1.10.155 (Umbra::QueryState::mapTome, matched)
    void Umbra_QueryState_mapTome(QueryState* state, MappedTome& mappedTome, int index);

    // src: reasoned (32-bit offset entry of the tile table)
    struct TileOffset
    {
        unsigned int offset;
    };

    // src: reasoned
    inline const void* getTile(QueryState* state, int index)
    {
        const ImpTomeCollection* collection = state->collection;
        if (collection != 0 && collection->absoluteTiles)
            return *(void**)(state->tiles->data + (__int64)state->tiles->stride * index);
        TileOffset entry = *(const TileOffset*)(state->tiles->data + (__int64)state->tiles->stride * index);
        const void* tile;
        if (entry.offset == 0)
            tile = 0;
        else
            tile = (char*)state->tome + entry.offset;
        return tile;
    }

    // src: reasoned
    inline const TileTomeEntry* getTileTome(QueryState* state, int index)
    {
        ImpTomeCollection* &collection = state->collection;
        if (collection == 0)
            return 0;
        if (collection->tileTomeOffset == 0)
            return 0;
        return (const TileTomeEntry*)(collection->base + (collection->tileTomeOffset + index * 32));
    }

    class QueryContext
    {
    public:
        void mapTile(MappedTile& mappedTile, int index);

    private:
        QueryState* m_state;
    };

    // src: PDB 1.10.155 (class and method names)
    void QueryContext::mapTile(MappedTile& mappedTile, int index)
    {
        QueryState* state = m_state;
        const void* tile = getTile(state, index);
        if (tile != 0)
        {
            const TileTomeEntry* tileTome = getTileTome(state, index);
            MappedTome mappedTome;
            {
                MappedTome mapped;
                if (tileTome != 0)
                {
                    Umbra_QueryState_mapTome(state, mapped, tileTome->tomeIndex);
                    // Q14: word-wise copy of the mapped tome, shaped to the game's copy order
                    ((__int64*)&mappedTome)[5] = ((const __int64*)&mapped)[5];
                    ((__int64*)&mappedTome)[4] = ((const __int64*)&mapped)[4];
                    ((__int64*)&mappedTome)[3] = ((const __int64*)&mapped)[3];
                    ((__int64*)&mappedTome)[2] = ((const __int64*)&mapped)[2];
                    ((__int64*)&mappedTome)[1] = ((const __int64*)&mapped)[1];
                    ((__int64*)&mappedTome)[0] = ((const __int64*)&mapped)[0];
                    goto mapped_done;
                }
            }
            mappedTome = MappedTome(state->tome);
            state->mappedTome = mappedTome;
        mapped_done:
            mappedTile = MappedTile(mappedTome, tile, tileTome, index);
        }
        else
            mappedTile = MappedTile();
    }
}
}   // namespace ns_Umbra_QueryContext_mapTile_Umbra_MappedTile_int

// @f4 0x1429154e0
namespace ns_Umbra_QueryContext_getPortalExpand {
struct Object {
    char pad00[0x30];
    float value;  // 30
};
Object* Umbra_QueryContext_mapTile_int();

// The float at +0x30 of the object Umbra_QueryContext_mapTile_int returns.
float Umbra_QueryContext_getPortalExpand()
{
    return Umbra_QueryContext_mapTile_int()->value;
}
}   // namespace ns_Umbra_QueryContext_getPortalExpand
