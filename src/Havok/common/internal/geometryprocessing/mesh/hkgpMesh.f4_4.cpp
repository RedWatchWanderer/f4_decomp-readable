// Functions of Havok/common/internal/geometryprocessing/mesh/hkgpMesh in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x141959630
namespace ns_hkcdTreeQueries_closest_hkgpMesh {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" const __m128 g_vectorfConstants_18_m128_f32_0;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int elemSize);
};

class hkLifoAllocator : public hkMemoryAllocator {
public:
    void* m_impl;
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;

protected:
    void* allocateFromNewSlab(int numBytes);
    void slowBlockFree(void* p, int numBytesAligned);

public:
    __forceinline void* fastBlockAlloc(int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        void* cur = m_cur;
        void* next = static_cast<char*>(cur) + numBytes;
        if (numBytes <= m_slabSize && next <= m_end) {
            m_cur = next;
            return cur;
        }
        return allocateFromNewSlab(numBytes);
    }

    __forceinline void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize &&
            static_cast<char*>(p) + numBytes == static_cast<char*>(m_cur) &&
            m_firstNonLifoEnd != p) {
            m_cur = p;
        } else {
            slowBlockFree(p, numBytes);
        }
    }
};

struct hkContainerHeapAllocator {
    struct Allocator : public hkMemoryAllocator {};
    __forceinline hkMemoryAllocator& get() const;
};

extern "C" hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

__forceinline hkMemoryAllocator& hkContainerHeapAllocator::get() const
{
    return hkContainerHeapAllocator_s_alloc;
}

template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline hkArrayBase()
        : m_data(nullptr), m_size(0), m_capacityAndFlags(static_cast<int>(0x80000000u))
    {
    }
};

template <typename T, typename Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T> {
public:
    __forceinline hkArray() : hkArrayBase<T>() {}
    __forceinline ~hkArray()
    {
        int capFlags = this->m_capacityAndFlags;
        this->m_size = 0;
        if (capFlags >= 0) {
            Allocator().get().bufFree(this->m_data, (capFlags & 0x3fffffff) * static_cast<int>(sizeof(T)));
        }
    }
};

template <typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator> {
public:
    T* m_localMemory;
    int m_initialCapacity;

    __forceinline explicit hkLocalArray(int capacity)
        : hkArray<T, hkContainerHeapAllocator>(), m_initialCapacity(capacity)
    {
        hkLifoAllocator* alloc = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int bytes = (capacity * static_cast<int>(sizeof(T)) + 127) & ~127;
        T* mem = static_cast<T*>(alloc->fastBlockAlloc(bytes));
        this->m_data = mem;
        m_localMemory = mem;
        this->m_capacityAndFlags = capacity | static_cast<int>(0x80000000u);
    }

    __forceinline ~hkLocalArray()
    {
        T* localMem = m_localMemory;
        if (localMem == this->m_data) {
            this->m_size = 0;
        }
        int bytes = (m_initialCapacity * static_cast<int>(sizeof(T)) + 127) & ~127;
        hkLifoAllocator* alloc = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        alloc->fastBlockFree(localMem, bytes);
    }
};

class hkVector4f {
public:
    __m128 m_quad;

    __forceinline void operator=(const hkVector4f& o) { m_quad = o.m_quad; }
};

class hkSimdFloat32 {
public:
    __m128 m_real;

    __forceinline void operator=(const hkSimdFloat32& o) { m_real = o.m_real; }
};

class hkAabb {
public:
    hkVector4f m_min;
    hkVector4f m_max;

    __forceinline void operator=(const hkAabb& other)
    {
        m_min.m_quad = other.m_min.m_quad;
        m_max.m_quad = other.m_max.m_quad;
    }
    __forceinline void getCenter(hkVector4f& c) const
    {
        c.m_quad = _mm_mul_ps(_mm_add_ps(m_min.m_quad, m_max.m_quad), g_vectorfConstants_18_m128_f32_0);
    }
    __forceinline void getHalfExtents(hkVector4f& he) const
    {
        he.m_quad = _mm_mul_ps(_mm_sub_ps(m_max.m_quad, m_min.m_quad), g_vectorfConstants_18_m128_f32_0);
    }
};

namespace hkcdTreeQueriesStacks {
    template <int N, typename T>
    struct Dynamic {
        hkLocalArray<T> m_stack;
        __forceinline Dynamic() : m_stack(N) {}
        __forceinline ~Dynamic() {}
    };
}

namespace hkcdDynamicTree { struct DynamicStoragePtr {}; template <class S> struct Tree { typedef uint64_t NodeHandle; }; }
struct NearestFeaturePolicy {};

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries {
    template <class QUERY>
    struct ClosestFromPointWrapper {
        QUERY* m_query;
        hkVector4f m_point;
        hkSimdFloat32 m_bestDistanceSquared;
        uint32_t m_hasHit;

        __forceinline ClosestFromPointWrapper(const hkVector4f& point, QUERY& query, const hkSimdFloat32& initDistSq)
            : m_query(&query), m_hasHit(0)
        {
            m_point = point;
            m_bestDistanceSquared = initDistSq;
        }
    };

    template <class TREE, class STACK_INST, class WRAPPER>
    static void unary(const TREE& tree, STACK_INST& stack, WRAPPER& wrapper);

    template <class TREE, class WRAPPER>
    static __forceinline void unary(const TREE& tree, WRAPPER& wrapper)
    {
        STACK<STACK_SIZE, typename TREE::NodeHandle> stack;
        unary(tree, stack, wrapper);
    }

    template <class TREE, class QUERY>
    static hkSimdFloat32 closest(
        const TREE& tree,
        const hkVector4f& point,
        QUERY& query,
        const hkSimdFloat32& initialDistanceSquared);
};

// src: PC_PDB_2019 0x141959630
template <>
template <>
hkSimdFloat32 hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::closest<
    hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>,
    NearestFeaturePolicy >(
    const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>& tree,
    const hkVector4f& point,
    NearestFeaturePolicy& query,
    const hkSimdFloat32& initialDistanceSquared)
{
    ClosestFromPointWrapper<NearestFeaturePolicy > masterQuery(point, query, initialDistanceSquared);
    unary(tree, masterQuery);
    return masterQuery.m_bestDistanceSquared;
}
}   // namespace ns_hkcdTreeQueries_closest_hkgpMesh

// @f4 0x1419620a0
namespace ns_hkgpTriangulatorType_dtor {
// Havok geometry processing: triangulator destructor.

// src: Havok (class name)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// src: Havok (class name)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// src: Havok (class name)
class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

// src: Havok (class name)
class hkReferencedObject : public hkBaseObject {
public:
    uint32_t m_memSizeAndRefCount;  // src: Havok
};

// src: Havok (class name)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum {
        CAPACITY_MASK = 0x3FFFFFFF,          // src: Havok
        DONT_DEALLOCATE_FLAG = 0x80000000    // src: Havok
    };

    ~hkArray()
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
            Allocator::get().bufFree(m_data, getCapacity() * int(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkGeometryProcessing
{
    // src: Havok (class name)
    template <class T, int N, class Allocator>
    struct PoolAllocator {
        // src: PC_PDB_2019 (member of hkGeometryProcessing::PoolAllocator)
        ~PoolAllocator();

        uint64_t unk00;
        uint64_t unk08;
    };
}

namespace hkgpAbstractMeshDefinitions
{
    // src: Havok (class name)
    template <class T, class Base, class Allocator>
    struct List {
        // src: Havok (class name)
        struct Item : Base {
            T* m_prev;  // src: reasoned name
            T* m_next;  // src: reasoned name
        };

        ~List() { reset(); }

        // src: PC_PDB_2019 (member of hkgpAbstractMeshDefinitions::List)
        void reset();

        Allocator m_allocator;  // src: reasoned name
        T* m_used;              // src: reasoned name
    };
}

// src: Havok (class name)
template <class Edge, class Vertex, class Triangle, class Allocator>
class hkgpAbstractMesh : public hkReferencedObject {
public:
    virtual ~hkgpAbstractMesh() {}

    typename Vertex::List m_vertices;     // src: Havok
    typename Triangle::List m_triangles;  // src: Havok
};

// src: Havok (class name)
struct hkgpTriangulatorBase {
    // src: Havok (class name)
    struct VertexBase {
        uint64_t unk00;
    };

    // src: Havok (class name)
    struct TriangleBase {
        uint64_t unk00;
    };

    // src: Havok (class name)
    template <class Allocator>
    struct DefaultEdgeData {
        uint32_t unk00;
    };

    // src: Havok (class name)
    template <class EdgeData, class Allocator>
    struct SparseEdgeDataPolicy {
        // src: PC_PDB_2019 (member of hkgpTriangulatorBase::SparseEdgeDataPolicy)
        ~SparseEdgeDataPolicy();

        uint64_t unk00;
    };
};

// src: reasoned name (16-byte entry of the triangulator's work array)
struct hkgpTriangulatorEntry {
    uint64_t unk00;
    uint64_t unk08;
};

// src: Havok (class name)
template <class Allocator, class VertexBase, class TriangleBase, class EdgeData, class EdgeDataPolicy, int A, int B, int C, int D>
class hkgpTriangulatorType : public hkReferencedObject {
public:
    struct Vertex;
    struct Triangle;

    // src: Havok (class name)
    struct Edge {
        Triangle* m_triangle;  // src: reasoned name
        uint32_t m_index;      // src: reasoned name
    };

    typedef hkgpAbstractMeshDefinitions::List<Vertex, VertexBase, hkGeometryProcessing::PoolAllocator<Vertex, 32, Allocator> > VertexItemList;  // src: reasoned name
    typedef typename VertexItemList::Item ItemBase;  // src: reasoned name

    // src: Havok (class name)
    struct Vertex : ItemBase {
        typedef hkgpAbstractMeshDefinitions::List<Vertex, ItemBase, hkGeometryProcessing::PoolAllocator<Vertex, 32, Allocator> > List;  // src: reasoned name
    };

    // src: Havok (class name)
    struct Triangle : TriangleBase {
        typedef hkgpAbstractMeshDefinitions::List<Triangle, ItemBase, hkGeometryProcessing::PoolAllocator<Triangle, 32, Allocator> > List;  // src: reasoned name
    };

    virtual ~hkgpTriangulatorType();

    // src: PC_PDB_2019 (member of hkgpTriangulatorType)
    void reset(bool full);

    hkgpAbstractMesh<Edge, Vertex, Triangle, Allocator> m_mesh;  // src: Havok
    hkArray<hkgpTriangulatorEntry, Allocator> unk50;
    struct
    {
        uint64_t unk060;
        uint64_t unk068;
        uint64_t unk070;
        uint64_t unk078;
        uint64_t unk080;
        uint64_t unk088;
        uint64_t unk090;
        uint64_t unk098;
        uint64_t unk0a0;
        uint64_t unk0a8;
        uint64_t unk0b0;
        uint64_t unk0b8;
        uint64_t unk0c0;
        uint64_t unk0c8;
        uint64_t unk0d0;
        uint64_t unk0d8;
        uint64_t unk0e0;
        uint64_t unk0e8;
        uint64_t unk0f0;
        uint64_t unk0f8;
        uint64_t unk100;
        uint64_t unk108;
        uint64_t unk110;
        uint64_t unk118;
        uint64_t unk120;
        uint64_t unk128;
        uint64_t unk130;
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
        uint64_t unk238;
        uint64_t unk240;
        uint64_t unk248;
        uint64_t unk250;
        uint64_t unk258;
        uint64_t unk260;
        uint64_t unk268;
        uint64_t unk270;
        uint64_t unk278;
        uint64_t unk280;
        uint64_t unk288;
        uint64_t unk290;
        uint64_t unk298;
        uint64_t unk2a0;
        uint64_t unk2a8;
        uint64_t unk2b0;
        uint64_t unk2b8;
        uint64_t unk2c0;
        uint64_t unk2c8;
        uint64_t unk2d0;
        uint64_t unk2d8;
        uint64_t unk2e0;
        uint64_t unk2e8;
        uint64_t unk2f0;
        uint64_t unk2f8;
        uint64_t unk300;
        uint64_t unk308;
        uint64_t unk310;
        uint64_t unk318;
        uint64_t unk320;
        uint64_t unk328;
        uint64_t unk330;
        uint64_t unk338;
        uint64_t unk340;
        uint64_t unk348;
        uint64_t unk350;
        uint64_t unk358;
        uint64_t unk360;
        uint64_t unk368;
        uint64_t unk370;
        uint64_t unk378;
        uint64_t unk380;
        uint64_t unk388;
        uint64_t unk390;
        uint64_t unk398;
        uint64_t unk3a0;
        uint64_t unk3a8;
        uint64_t unk3b0;
        uint64_t unk3b8;
        uint64_t unk3c0;
        uint64_t unk3c8;
        uint64_t unk3d0;
        uint64_t unk3d8;
        uint64_t unk3e0;
        uint64_t unk3e8;
        uint64_t unk3f0;
        uint64_t unk3f8;
        uint64_t unk400;
        uint64_t unk408;
        uint64_t unk410;
        uint64_t unk418;
        uint64_t unk420;
        uint64_t unk428;
        uint64_t unk430;
        uint64_t unk438;
        uint64_t unk440;
        uint64_t unk448;
        uint64_t unk450;
        uint64_t unk458;
    } unk60;
    EdgeDataPolicy m_edgeDataPolicy;  // src: reasoned name
};

typedef hkgpTriangulatorType<hkContainerHeapAllocator, hkgpTriangulatorBase::VertexBase, hkgpTriangulatorBase::TriangleBase,
                             hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,
                             hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkContainerHeapAllocator>,
                             -1, 4, 15, 0>
    hkgpDefaultTriangulator;

// src: PC_PDB_2019 0x1419620a0
template <>
hkgpDefaultTriangulator::~hkgpTriangulatorType()
{
    reset(true);
}
}   // namespace ns_hkgpTriangulatorType_dtor

// @f4 0x141962150
namespace ns_hkgpMeshInternals_ConcaveEdgeJob_dtor {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
class hkVector4f { public: __m128 m_quad; };
class hkgpMesh;
namespace hkgpMeshInternals {
struct Segment {
    hkVector4f m_data[9];
};
struct ConcaveEdgeJob {
    ~ConcaveEdgeJob();
    const hkgpMesh* m_mesh;                                         // 00
    hkArray<Segment, hkContainerHeapAllocator> m_segments;          // 08
    hkArray<hkVector4f, hkContainerHeapAllocator> m_edges;          // 18
};
}

// src: PC_PDB_2019 0x141962150
hkgpMeshInternals::ConcaveEdgeJob::~ConcaveEdgeJob() {
}
}   // namespace ns_hkgpMeshInternals_ConcaveEdgeJob_dtor

// @f4 0x1419621e0
namespace ns_hkgpTriangulatorBase_EdgeDataPolicy_EdgeDataState_dtor {
// src: PC_PDB_2019 0x1419621e0

class hkMemoryAllocator;
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator {};

template <typename T, typename Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if (m_capacityAndFlags >= 0) {
            ((void (*)(hkMemoryAllocator*, void*, int))(*(void***)&hkContainerHeapAllocator_s_alloc)[4])(
                &hkContainerHeapAllocator_s_alloc, m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
};

class hkgpTriangulatorBase {
public:
    template <typename Allocator = hkContainerHeapAllocator>
    struct DefaultEdgeData {
        hkArray<uint64_t, Allocator> m_data;
        char pad[16];
    };

    template <typename TEDGE>
    struct EdgeDataPolicy {
        struct EdgeDataValue {
            uint64_t m_valid;
            TEDGE m_value;
        };

        struct EdgeDataState {
            EdgeDataValue m_values[2];
            ~EdgeDataState();
        };
    };
};

// src: PC_PDB_2019 0x1419621e0
hkgpTriangulatorBase::EdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator> >::EdgeDataState::~EdgeDataState() {
}
}   // namespace ns_hkgpTriangulatorBase_EdgeDataPolicy_EdgeDataState_dtor
