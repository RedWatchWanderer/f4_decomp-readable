// Functions of Umbra/PortalCuller in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <new>
#include <math.h>
#include <string.h>

// @f4 0x142910bf0
namespace ns_Umbra_PortalCuller_ctor {
// The unnamed element constructor at 0x1428fe4b0 and destructor at 0x1428fea10 are
// represented by placeholder namespaces so compiler-generated array cleanup binds to them.

namespace Umbra
{
    template <class T>
    inline const T& umbraMin(const T& a, const T& b)
    {
        return (a <= b) ? a : b;
    }

    template <class T>
    inline const T& umbraMax(const T& a, const T& b)
    {
        return (a >= b) ? a : b;
    }
}

// src: PDB 1.10.155 (function, class and callee names); member layouts are stand-ins built from the uses here.

namespace Umbra
{
    class StackAlloc
    {
    public:
        void* allocate(size_t size, const char* name);
        void deallocate(void* ptr);

        uint64_t unknown00, unknown08, unknown10, unknown18, unknown20, unknown28, unknown30, unknown38, unknown40;
    };

    class KDTree
    {
    public:
        static int getLUTSize(int count);
    };

    struct MapperIdPool
    {
        int32_t unknown00;
        int32_t nextId;

        int allocateId() { return nextId++; }
    };

    struct ImpTome
    {
        uint64_t unknown00;
        uint32_t unknown08;
        float lodBaseDistance;
        uint32_t unknown10, unknown14, unknown18, unknown1c, unknown20, unknown24, unknown28;
        uint32_t numCells;
        uint32_t unknown30, unknown34, unknown38, unknown3c, unknown40;
        uint32_t tileTreeOffset;
        uint32_t extraOffset;
    };

    struct QueryState
    {
        const ImpTome* tome;
    };

    struct QueryContext
    {
        QueryState* state;
        StackAlloc allocator;
        MapperIdPool mapperIds;

        const ImpTome* getTome() const { return state->tome; }
    };

    struct Vector3
    {
        Vector3() {}
        Vector3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}

        bool operator==(const Vector3& o) const { return x == o.x && y == o.y && z == o.z; }
        bool operator!=(const Vector3& o) const { return !(*this == o); }

        float x;
        float y;
        float z;
    };

    inline Vector3 cross(const Vector3& a, const Vector3& b)
    {
        return Vector3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
    }

    struct Vector4
    {
        Vector4() {}
        Vector4(float ax, float ay, float az, float aw) : x(ax), y(ay), z(az), w(aw) {}

        float x;
        float y;
        float z;
        float w;
    };

    struct __declspec(align(16)) SimdVector4
    {
        SimdVector4() {}
        SimdVector4(const Vector3& v, float aw) { x = v.x; y = v.y; z = v.z; w = aw; }
        __m128 vec() const { return _mm_load_ps(&x); }
        float x;
        float y;
        float z;
        float w;
    };

    class Transformer
    {
    public:
        uint64_t unknown000, unknown008, unknown010, unknown018, unknown020, unknown028, unknown030, unknown038;
        float worldToClip[4][4];
        float direction[3];
        uint32_t unknown08c;
        uint64_t unknown090, unknown098;
        uint64_t unknown0a0, unknown0a8, unknown0b0, unknown0b8, unknown0c0, unknown0c8, unknown0d0, unknown0d8;
        uint64_t unknown0e0, unknown0e8, unknown0f0, unknown0f8, unknown100, unknown108, unknown110, unknown118;
        uint64_t unknown120, unknown128, unknown130, unknown138, unknown140, unknown148, unknown150, unknown158;
        uint64_t unknown160, unknown168, unknown170, unknown178, unknown180, unknown188, unknown190, unknown198;
        uint64_t unknown1a0, unknown1a8, unknown1b0, unknown1b8, unknown1c0, unknown1c8, unknown1d0, unknown1d8;
        uint64_t unknown1e0, unknown1e8, unknown1f0, unknown1f8, unknown200, unknown208, unknown210, unknown218;
        uint64_t unknown220, unknown228, unknown230, unknown238, unknown240, unknown248, unknown250, unknown258;
        uint64_t unknown260, unknown268, unknown270, unknown278, unknown280, unknown288, unknown290, unknown298;
        uint64_t unknown2a0, unknown2a8, unknown2b0, unknown2b8, unknown2c0, unknown2c8, unknown2d0, unknown2d8;
        uint64_t unknown2e0, unknown2e8, unknown2f0, unknown2f8, unknown300, unknown308, unknown310, unknown318;
        uint64_t unknown320, unknown328, unknown330, unknown338, unknown340, unknown348, unknown350, unknown358;
        uint64_t unknown360, unknown368, unknown370, unknown378, unknown380, unknown388, unknown390, unknown398;
        uint64_t unknown3a0, unknown3a8, unknown3b0, unknown3b8, unknown3c0, unknown3c8, unknown3d0, unknown3d8;
        uint64_t unknown3e0, unknown3e8, unknown3f0, unknown3f8, unknown400, unknown408, unknown410, unknown418;
        uint64_t unknown420, unknown428, unknown430, unknown438, unknown440, unknown448, unknown450, unknown458;
        uint64_t unknown460, unknown468, unknown470, unknown478, unknown480, unknown488, unknown490, unknown498;
        Vector3 cameraPos;
        uint32_t unknown4ac, unknown4b0;
        bool rightHanded;
        uint8_t unknown4b5, unknown4b6, unknown4b7;
        uint64_t unknown4b8;
        uint64_t unknown4c0, unknown4c8, unknown4d0, unknown4d8, unknown4e0, unknown4e8, unknown4f0, unknown4f8;
        uint64_t unknown500, unknown508, unknown510, unknown518, unknown520, unknown528, unknown530, unknown538;
        uint64_t unknown540, unknown548, unknown550, unknown558, unknown560, unknown568;
        int32_t scissorMinX;
        int32_t scissorMinY;
        int32_t scissorMaxX;
        int32_t scissorMaxY;
    };

    class ImpObjectDistanceParams
    {
    public:
        Vector3 reference;
        float scale;
        bool hasReference;
        float bias;
    };

    struct TileTreeData;

    struct TilePtr
    {
        TilePtr() : ptr(0) {}
        TilePtr(const ImpTome* base, uint32_t offset);
        void set(const ImpTome* base, uint32_t offset);

        const TileTreeData* ptr;
        uint64_t extra;
    };

    inline const TileTreeData* offsetPtr(const ImpTome* base, uint32_t offset)
    {
        if (!offset)
            return 0;
        return (const TileTreeData*)((const uint8_t*)base + offset);
    }

    inline TilePtr::TilePtr(const ImpTome* base, uint32_t offset) : ptr(offsetPtr(base, offset)), extra(0) {}
    inline void TilePtr::set(const ImpTome* base, uint32_t offset) { extra = 0; ptr = offsetPtr(base, offset); }

    struct BlockRect
    {
        BlockRect() : minX(0), minY(0), maxX(0), maxY(0) {}
        BlockRect(int x0, int y0, int x1, int y1) : packed((uint32_t)x0)
        {
            minX = (uint8_t)x0;
            minY = (uint8_t)y0;
            maxX = (uint8_t)x1;
            maxY = (uint8_t)y1;
        }

        union
        {
            uint32_t packed;
            struct
            {
                uint8_t minX;
                uint8_t minY;
                uint8_t maxX;
                uint8_t maxY;
            };
        };
    };

    class BlockBuffer
    {
    public:
        BlockBuffer() : buffer(0) {}
        BlockBuffer(int x0, int y0, int x1, int y1, void* b) : rect(x0, y0, x1, y1), buffer(b) {}

        void Umbra_RasterOps_fillOnes();

        BlockRect rect;
        void* buffer;
    };

    namespace _Umbra_DepthBuffer_CachedBlockRow_ctor
    {
        struct CellSlotBase
        {
            CellSlotBase();
            void* first;
            void* second;
            int32_t third;
        };
    }

    namespace _Umbra_DepthBuffer_CachedBlockRow_dtor
    {
        struct CellSlot : public _Umbra_DepthBuffer_CachedBlockRow_ctor::CellSlotBase
        {
            using _Umbra_DepthBuffer_CachedBlockRow_ctor::CellSlotBase::CellSlotBase;
            ~CellSlot();
        };
    }

    using _Umbra_DepthBuffer_CachedBlockRow_dtor::CellSlot;

    class CellBufferPool
    {
    public:
        CellBufferPool(QueryContext* q, size_t initialSize = 0) : query(q), used(0), growth(1.0f)
        {
            slots[0].first = 0;
            if (initialSize > 0)
                reserve(initialSize);
        }
        ~CellBufferPool();
        void reserve(size_t size);

        QueryContext* query;
        uint64_t used;
        float growth;
        CellSlot slots[2];
    };

    struct TileNodeEntry
    {
        uint32_t lo0, hi0;
        int32_t f08;
        int32_t f0c;
        uint32_t lo1, hi1;
        int32_t f18;
        uint32_t pad1c, pad20, pad24;
    };

    struct TileTreeAllocDesc
    {
        const ImpTome* tome;
        uint32_t offset;
        int32_t elemSize;
        int32_t count;
        int32_t reserved;
    };

    class TileTraverseTree
    {
    public:
        TileTraverseTree(QueryContext* q, int mode);
        ~TileTraverseTree();

        QueryContext* query;
        void* unknown008;
        int32_t unknown010;
        uint32_t pad014;
        void* visitedMask;
        int32_t unknown020;
        uint32_t pad024;
        void* unknown028;
        void* unknown030;
        const ImpTome* tomePtr;
        uint64_t unknown040;
        int32_t unknown048;
        uint32_t pad04c;
        uint16_t* nodeStack;
        int32_t maxNodes;
        uint32_t pad05c;
        int32_t unknown060;
        uint32_t pad064;
        void* unknown068;
        uint64_t unknown070;
        void* unknown078;
        uint64_t unknown080;
        int32_t unknown088;
        uint32_t pad08c;
        uint32_t pad090;
        TileNodeEntry entries[40];
        uint32_t tail[43];
    };

    struct PortalState
    {
        uint64_t unknown00;
        BlockBuffer buffer;
    };

    struct PortalStateArrayHeader
    {
        int32_t count;
        uint32_t pad04;
        uint64_t pad08;
    };

    struct MapperId
    {
        MapperId(MapperIdPool* p) : pool(p), id(p->allocateId()) {}
        ~MapperId();

        MapperIdPool* pool;
        int32_t id;
        int32_t unknown0c;
    };

    class ArrayMapper
    {
    public:
        ArrayMapper(QueryContext* q, int elemSize) : allocator(&q->allocator), mapperId(&q->mapperIds)
        {
            init(elemSize, 512);
        }
        ~ArrayMapper();

        void init(int elemSize, int pageSize);

        StackAlloc* allocator;
        uint64_t unknown08, unknown10;
        MapperId mapperId;
        int32_t elemSize;
        int32_t unknown2c;
        uint64_t unknown30;
    };

    class PortalCuller
    {
    public:
        PortalCuller(QueryContext* query, Transformer* transformer, float accurateDistance, const ImpObjectDistanceParams* distanceParams, int numPortalStates, int mode);

        QueryContext* m_query;
        Transformer* m_transformer;
        uint64_t m_unknown010;
        TilePtr m_tileTree;
        TilePtr m_extra;
        uint64_t m_unknown038, m_unknown040, m_unknown048, m_unknown050, m_unknown058, m_unknown060, m_unknown068, m_unknown070;
        uint64_t m_unknown078, m_unknown080, m_unknown088, m_unknown090, m_unknown098, m_unknown0a0, m_unknown0a8, m_unknown0b0;
        uint64_t m_unknown0b8, m_unknown0c0, m_unknown0c8, m_unknown0d0, m_unknown0d8, m_unknown0e0, m_unknown0e8, m_unknown0f0;
        uint64_t m_unknown0f8, m_unknown100, m_unknown108, m_unknown110, m_unknown118, m_unknown120, m_unknown128, m_unknown130;
        int32_t m_unknown138;
        uint32_t m_unknown13c;
        void* m_unknown140;
        float m_accurateDistance;
        int32_t m_dirSign[3];
        uint64_t m_unknown158;
        __m128 m_distanceScaleSqr;
        __m128 m_reference;
        BlockBuffer m_blockBuffer;
        CellBufferPool m_cellPoolA;
        CellBufferPool m_cellPoolB;
        TileTraverseTree m_tileTraverse;
        int32_t m_numPortalStates;
        uint32_t m_unknown9a4;
        PortalState* m_portalStates;
        uint64_t m_unknown9b0, m_unknown9b8, m_unknown9c0, m_unknown9c8, m_unknown9d0, m_unknown9d8;
        union
        {
            struct
            {
                uint64_t m_zero9e0, m_zero9e8, m_zero9f0, m_zero9f8, m_zeroa00, m_zeroa08, m_zeroa10, m_zeroa18;
                uint64_t m_zeroa20, m_zeroa28, m_zeroa30, m_zeroa38, m_zeroa40, m_zeroa48, m_zeroa50, m_zeroa58;
                uint64_t m_zeroa60, m_zeroa68, m_zeroa70, m_zeroa78, m_zeroa80, m_zeroa88, m_zeroa90, m_zeroa98;
                uint64_t m_zeroaa0, m_zeroaa8, m_zeroab0, m_zeroab8, m_zeroac0, m_zeroac8, m_zeroad0, m_zeroad8;
                uint64_t m_zeroae0, m_zeroae8, m_zeroaf0, m_zeroaf8, m_zerob00, m_zerob08, m_zerob10, m_zerob18;
                uint64_t m_zerob20, m_zerob28;
            };
            struct
            {
                uint64_t m_unknown9e0, m_unknown9e8;
                Vector4 m_planes[6][3];
                uint64_t m_unknownb10, m_unknownb18, m_unknownb20, m_unknownb28;
            };
        };
        int32_t m_dirAxis;
        uint32_t m_unknownb34;
        int32_t m_unknownb38;
        uint32_t m_unknownb3c;
        uint64_t m_unknownb40, m_unknownb48, m_unknownb50, m_unknownb58, m_unknownb60, m_unknownb68, m_unknownb70;
        uint64_t m_unknownb78, m_unknownb80, m_unknownb88, m_unknownb90, m_unknownb98, m_unknownba0, m_unknownba8, m_unknownbb0;
        uint64_t m_unknownbb8, m_unknownbc0, m_unknownbc8, m_unknownbd0, m_unknownbd8;
        ArrayMapper m_mapperA;
        ArrayMapper m_mapperB;
        uint64_t m_unknownc50;
        uint64_t m_unknownc58, m_unknownc60, m_unknownc68, m_unknownc70;
        int32_t m_unknownc78;
        int32_t m_cellStack[0x402];
        int32_t m_unknown1c84;
        uint32_t m_unknown1c88;
        float m_distanceBias;
    };

    // src: PDB 1.10.155 ??0PortalCuller@Umbra@@QEAA@PEAVQueryContext@1@PEAVTransformer@1@MPEBVImpObjectDistanceParams@1@HH@Z
    PortalCuller::PortalCuller(QueryContext* query, Transformer* transformer, float accurateDistance, const ImpObjectDistanceParams* distanceParams, int numPortalStates, int mode)
        : m_query(query),
          m_transformer(transformer),
          m_unknown140(0),
          m_accurateDistance(accurateDistance),
          m_cellPoolA(query),
          m_cellPoolB(query),
          m_tileTraverse(query, mode),
          m_numPortalStates(numPortalStates),
          m_zero9e0(0),
          m_zero9e8(0),
          m_zero9f0(0),
          m_zero9f8(0),
          m_zeroa00(0),
          m_zeroa08(0),
          m_zeroa10(0),
          m_zeroa18(0),
          m_zeroa20(0),
          m_zeroa28(0),
          m_zeroa30(0),
          m_zeroa38(0),
          m_zeroa40(0),
          m_zeroa48(0),
          m_zeroa50(0),
          m_zeroa58(0),
          m_zeroa60(0),
          m_zeroa68(0),
          m_zeroa70(0),
          m_zeroa78(0),
          m_zeroa80(0),
          m_zeroa88(0),
          m_zeroa90(0),
          m_zeroa98(0),
          m_zeroaa0(0),
          m_zeroaa8(0),
          m_zeroab0(0),
          m_zeroab8(0),
          m_zeroac0(0),
          m_zeroac8(0),
          m_zeroad0(0),
          m_zeroad8(0),
          m_zeroae0(0),
          m_zeroae8(0),
          m_zeroaf0(0),
          m_zeroaf8(0),
          m_zerob00(0),
          m_zerob08(0),
          m_zerob10(0),
          m_zerob18(0),
          m_zerob20(0),
          m_zerob28(0),
          m_unknownb38(-1),
          m_unknownb40(0),
          m_unknownb48(0),
          m_unknownb50(0),
          m_unknownb68(0),
          m_unknownb70(0),
          m_mapperA(query, 36),
          m_mapperB(query, 8),
          m_unknownc58(0),
          m_unknownc60(0),
          m_unknownc68(0),
          m_unknownc70(0),
          m_unknownc78(0),
          m_unknown1c84(0)
    {
        float& accRef = m_accurateDistance;
        size_t stateBytes = m_numPortalStates * sizeof(PortalState) + sizeof(PortalStateArrayHeader);
        PortalStateArrayHeader* stateHdr = (PortalStateArrayHeader*)query->allocator.allocate(stateBytes, 0);
        int numStates = m_numPortalStates;
        stateHdr->count = numStates;
        PortalState* states = (PortalState*)(stateHdr + 1);
        for (int i = 0; i < numStates; i++)
            new (&states[i]) PortalState();
        m_portalStates = states;

        float maxDir = 0.0f;
        for (int axis = 0; axis < 3; axis++)
        {
            float dir = m_transformer->direction[axis];
            m_dirSign[axis] = dir >= 0.0f;
            float d = (float)fabs((double)dir);
            if (d > maxDir)
            {
                m_dirAxis = (axis << 1) | (m_dirSign[axis] & 1);
                maxDir = d;
            }
        }

        m_tileTree.set(query->getTome(), query->getTome()->tileTreeOffset);
        m_extra.set(query->getTome(), query->getTome()->extraOffset);
        m_unknown138 = 0;

        float scale = (!distanceParams || distanceParams->scale <= 0.0f) ? 1.0f : distanceParams->scale;
        m_distanceScaleSqr = _mm_set1_ps(scale * scale);
        const float one = 1.0f;
        float lodDist = query->getTome()->lodBaseDistance;
        accRef = umbraMax(accRef, lodDist / umbraMin(scale, one));
        m_distanceBias = distanceParams ? distanceParams->bias : 0.0f;

        const Transformer* t = m_transformer;
        Vector3 reference;
        if (distanceParams && distanceParams->hasReference)
            reference = distanceParams->reference;
        else
            reference = t->cameraPos;
        if (query->getTome()->extraOffset && reference != m_transformer->cameraPos)
            accRef = -1.0f;
        m_reference = SimdVector4(reference, 1.0f).vec();

        Vector3 a;
        const float* r0 = t->worldToClip[0];
        a.x = r0[0];
        a.y = r0[1];
        a.z = r0[3];
        const float* r1 = t->worldToClip[1];
        Vector3 b;
        b.x = r1[0];
        b.y = r1[1];
        b.z = r1[3];
        const float* r2 = t->worldToClip[2];
        Vector3 c;
        c.x = r2[0];
        c.y = r2[1];
        c.z = r2[3];
        Vector3 n[3];
        n[0] = cross(b, c);
        n[1] = cross(c, a);
        n[2] = cross(a, b);

        for (int k = 0; k < 3; k++)
        {
            int i = (1 << k) & 3;
            int j = (1 << i) & 3;
            const Vector3& ni = n[i];
            const Vector3& nj = n[j];
            int rowA = k * 2;
            int rowB = k * 2 + 1;
            if (!m_transformer->rightHanded)
            {
                rowA = k * 2 + 1;
                rowB = k * 2;
            }
            m_planes[rowA][0] = Vector4(ni.x, -nj.x, -ni.x, nj.x);
            m_planes[rowA][1] = Vector4(ni.y, -nj.y, -ni.y, nj.y);
            float njz = nj.z, niz = ni.z;
            float mniz = -ni.z, mnjz = -nj.z;
            m_planes[rowA][2] = Vector4(niz, mnjz, mniz, njz);
            m_planes[rowB][0] = Vector4(-nj.x, ni.x, nj.x, -ni.x);
            m_planes[rowB][1] = Vector4(-nj.y, ni.y, nj.y, -ni.y);
            m_planes[rowB][2] = Vector4(mnjz, niz, njz, mniz);
        }

        void* blockMem = query->allocator.allocate(512, 0);
        m_blockBuffer = BlockBuffer(m_transformer->scissorMinX >> 3, m_transformer->scissorMinY >> 2, (m_transformer->scissorMaxX + 7) >> 3, (m_transformer->scissorMaxY + 3) >> 2, blockMem);
        if (m_blockBuffer.buffer)
            m_blockBuffer.Umbra_RasterOps_fillOnes();
    }

    extern void* Umbra_mapArray(StackAlloc* alloc, TileTreeAllocDesc* desc, int flags, int extra);

    // @f4-second-body 0x142911560
    TileTraverseTree::TileTraverseTree(QueryContext* q, int mode)
        : query(q),
          unknown008(0),
          unknown010(0),
          unknown020(0),
          unknown028(0),
          tomePtr(0),
          unknown040(0),
          unknown048(0),
          maxNodes(mode),
          unknown060(0),
          unknown068(0),
          unknown078(0),
          unknown080(0),
          unknown088(0)
    {
        for (int i = 0; i < 40; i++)
        {
            entries[i].lo0 = 0;
            entries[i].hi0 = 0;
            entries[i].f08 = 0;
            entries[i].f0c = -1;
            entries[i].lo1 = 0;
            entries[i].hi1 = 0;
            entries[i].f18 = 0;
        }
        const ImpTome* tome = q->getTome();
        int cellGroups = (int)(tome->numCells >> 5);
        int lutWords = KDTree::getLUTSize(cellGroups) >> 2;
        int bitWords = (cellGroups * 2 + 31) >> 5;
        TileTreeAllocDesc desc;
        desc.tome = tome;
        desc.offset = tome->unknown30;
        desc.elemSize = 4;
        desc.count = bitWords + lutWords;
        void* lutBuf = Umbra_mapArray(&q->allocator, &desc, 0, -1);
        const ImpTome* t2 = q->getTome();
        int n2 = (int)(t2->numCells >> 5);
        int b2 = (n2 * 2 + 31) >> 5;
        unknown020 = n2;
        unknown028 = lutBuf;
        unknown030 = (uint32_t*)lutBuf + b2;
        tomePtr = t2;
        unknown040 = (uint64_t)t2->unknown3c;
        unknown048 = n2;
        int maskWords = ((int)(q->getTome()->numCells >> 5) + 31) >> 5;
        PortalStateArrayHeader* maskHdr = (PortalStateArrayHeader*)q->allocator.allocate((size_t)maskWords * 4 + sizeof(PortalStateArrayHeader), 0);
        maskHdr->count = maskWords;
        visitedMask = maskHdr + 1;
        if (visitedMask)
        {
            int clearWords = ((int)(q->getTome()->numCells >> 5) + 31) >> 5;
            memset(visitedMask, 0, (size_t)clearWords * 4);
        }
        nodeStack = (uint16_t*)q->allocator.allocate((size_t)maxNodes * 2, 0);
        nodeStack[0] = 0;
    }
}
}   // namespace ns_Umbra_PortalCuller_ctor

// @f4 0x142914fa0
namespace ns_Umbra_PortalCuller_getCellFarDeviceZ {
// src: Reasoned partial layouts. The storage groups cover members outside this query.
template <unsigned WordCount>
struct UnmappedMembers
{
    UnmappedMembers<WordCount / 2> first;
    UnmappedMembers<WordCount - WordCount / 2> second;
};

template <>
struct UnmappedMembers<1>
{
    uint64_t storage;
};

// src: Reasoned from the clipping calls and homogeneous projection.
struct PlaneList
{
    int count;
    int indices[23];
};

struct Transformer
{
    __m128 clipX;
    __m128 clipY;
    __m128 clipZ;
    __m128 clipW;
    UnmappedMembers<96> frustumState;
    __m128 depthCornerMask;
};

// src: Reasoned from the six quantized bounds coordinates.
struct QuantizedPortal
{
    UnmappedMembers<3> portalLink;
    uint16_t minY;
    uint16_t minX;
    uint16_t maxX;
    uint16_t minZ;
    uint16_t maxZ;
    uint16_t maxY;
};

// src: Reasoned from nearby portal culling symbols.
struct PortalCuller
{
    UnmappedMembers<1> queryState;
    Transformer* transformer;
    UnmappedMembers<310> traversalState;
    __m128 boundsOffset;
    __m128 boundsScale;
    __m128 boundsExpansion;
    UnmappedMembers<50> cellState;
    PlaneList clipPlanes;
};

void Umbra_Transformer_computeActivePlaneSet_Umbra_ActivePlaneSet_Umbra_ActivePlaneSet_m128_m128(Transformer* transformer, PlaneList& activePlanes,
    const PlaneList& clipPlanes, __m128 minimum, __m128 maximum);
void Umbra_Transformer_frustumShrinkBox(Transformer* transformer, const PlaneList& activePlanes,
    __m128 minimum, __m128 maximum, __m128& clippedMinimum, __m128& clippedMaximum);

// src: Reasoned name for the horizontal reduction used by the projection.
inline __m128 SumComponents(__m128 lanes)
{
    const __m128 x = _mm_shuffle_ps(lanes, lanes, _MM_SHUFFLE(0, 0, 0, 0));
    const __m128 y = _mm_shuffle_ps(lanes, lanes, _MM_SHUFFLE(1, 1, 1, 1));
    const __m128 z = _mm_shuffle_ps(lanes, lanes, _MM_SHUFFLE(2, 2, 2, 2));
    const __m128 w = _mm_shuffle_ps(lanes, lanes, _MM_SHUFFLE(3, 3, 3, 3));
    return _mm_add_ps(_mm_add_ps(_mm_add_ps(y, x), z), w);
}

// src: Reasoned as the nearest depth of a clipped portal.
float Umbra_PortalCuller_getCellFarDeviceZ(PortalCuller* culler, const QuantizedPortal& portal)
{
    const __m128i quantizedMinimum = _mm_set_epi32(0, portal.minZ, portal.minY, portal.minX);
    const __m128i quantizedMaximum = _mm_set_epi32(0, portal.maxZ, portal.maxY, portal.maxX);

    const __m128 minimumOffset = _mm_sub_ps(culler->boundsOffset, culler->boundsExpansion);
    const __m128 maximumOffset = _mm_add_ps(culler->boundsOffset, culler->boundsExpansion);
    __m128 maximum;
    __m128 minimum = _mm_add_ps(_mm_mul_ps(_mm_cvtepi32_ps(quantizedMinimum), culler->boundsScale), minimumOffset);
    maximum = _mm_add_ps(_mm_mul_ps(_mm_cvtepi32_ps(quantizedMaximum), culler->boundsScale), maximumOffset);

    if (culler->clipPlanes.count > 0)
    {
        PlaneList activePlanes;
        Umbra_Transformer_computeActivePlaneSet_Umbra_ActivePlaneSet_Umbra_ActivePlaneSet_m128_m128(culler->transformer, activePlanes, culler->clipPlanes, minimum, maximum);
        if (activePlanes.count > 0)
        {
            Umbra_Transformer_frustumShrinkBox(culler->transformer, activePlanes, minimum, maximum, minimum, maximum);
        }
    }

    const Transformer* transformer = culler->transformer;
    const __m128 mask = transformer->depthCornerMask;
    const __m128 corner = _mm_or_ps(_mm_and_ps(mask, maximum), _mm_andnot_ps(mask, minimum));

    __declspec(align(16)) float depth[4];
    depth[0] = 0.0f;
    depth[1] = 0.0f;
    _mm_store_ps(depth, _mm_unpacklo_ps(SumComponents(_mm_mul_ps(transformer->clipZ, corner)),
        SumComponents(_mm_mul_ps(transformer->clipW, corner))));

    return depth[0] <= 0.0f ? 0.0f : depth[0] / depth[1];
}
}   // namespace ns_Umbra_PortalCuller_getCellFarDeviceZ

// @f4 0x142918880
namespace ns_Umbra_PortalCuller_visualizePortal {
namespace Umbra // src: PDB 1.10.155
{

    class Vector3
    {
    public:
        Vector3() : x(0.0f), y(0.0f), z(0.0f) {}
        Vector3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}

        Vector3& operator=(const Vector3& other)
        {
            x = other.x;
            y = other.y;
            z = other.z;
            return *this;
        }

        float x;
        float y;
        float z;
    };

    class Vector4
    {
    public:
        union
        {
            __m128 mValues;
            float components[4];
        };

        Vector4() {}
        Vector4(float ax, float ay, float az) { components[0] = ax; components[1] = ay; components[2] = az; }
    };

    class QueryContext
    {
    public:
        void addQueryDebugAABB(const Vector3& mn, const Vector3& mx, const Vector4& color, bool solid); // addQueryDebugAABB in PDB 1.10.155; no address binding for that name yet
    };

#pragma pack(push, 4)
    union PortalBounds
    {
        struct
        {
            uint64_t minimumXY;
            uint64_t minimumZMaximumX;
            uint64_t maximumYZ;
        } pairs;
        struct { float minX, minY, minZ, maxX, maxY, maxZ; } coordinates;
    };

#pragma pack(pop)

    inline Vector3 ToVector3(__m128 lanes)
    {
        struct Coordinates
        {
            union
            {
                struct { float x, y, z, w; };
                float values[4];
            };

            Coordinates() : x(0.0f), y(0.0f), z(0.0f) {}
        };

        Coordinates point;
        _mm_storeu_ps(point.values, lanes);
        return Vector3(point.x, point.y, point.z);
    }

    struct GridData
    {
        uint64_t reserved000;
        uint64_t reserved008;
        uint64_t reserved010;
        uint64_t reserved018;
        uint64_t reserved020;
        uint64_t reserved028;
        uint64_t reserved030;
        uint64_t reserved038;
        uint64_t reserved040;
        uint64_t reserved048;
        uint64_t reserved050;
        uint64_t reserved058;
        uint64_t reserved060;
        uint64_t reserved068;
        uint32_t portalBoundsOffset;
    };

    class Portal
    {
    public:
        uint32_t link;
        uint32_t depth;
        uint32_t firstSpan;
        uint32_t secondSpan;
    };

    inline PortalBounds ReadPortalBounds(const GridData* grid, int boundsIndex)
    {
        const Vector3* points = reinterpret_cast<const Vector3*>(reinterpret_cast<const uint8_t*>(grid) + grid->portalBoundsOffset);
        const PortalBounds* packed = reinterpret_cast<const PortalBounds*>(&points[boundsIndex]);
        PortalBounds bounds;
        bounds.pairs.minimumXY = packed->pairs.minimumXY;
        bounds.pairs.minimumZMaximumX = packed->pairs.minimumZMaximumX;
        bounds.pairs.maximumYZ = packed->pairs.maximumYZ;
        return bounds;
    }

    class PortalCuller
    {
    public:
        QueryContext* pQueryContext;
        uint64_t reserved008;
        uint64_t reserved010;
        uint64_t reserved018;
        uint64_t reserved020;
        uint64_t reserved028;
        uint64_t reserved030;
        uint64_t reserved038;
        uint64_t reserved040;
        uint64_t reserved048;
        uint64_t reserved050;
        uint64_t reserved058;
        uint64_t reserved060;
        uint64_t reserved068;
        uint64_t reserved070;
        uint64_t reserved078;
        uint64_t reserved080;
        uint64_t reserved088;
        uint64_t reserved090;
        uint64_t reserved098;
        uint64_t reserved0A0;
        uint64_t reserved0A8;
        uint64_t reserved0B0;
        uint64_t reserved0B8;
        uint64_t reserved0C0;
        uint64_t reserved0C8;
        uint64_t reserved0D0;
        uint64_t reserved0D8;
        uint64_t reserved0E0;
        uint64_t reserved0E8;
        uint64_t reserved0F0;
        uint64_t reserved0F8;
        uint64_t reserved100;
        uint64_t reserved108;
        uint64_t reserved110;
        uint64_t reserved118;
        uint64_t reserved120;
        uint64_t reserved128;
        uint64_t reserved130;
        uint64_t reserved138;
        uint64_t reserved140;
        uint64_t reserved148;
        uint64_t reserved150;
        uint64_t reserved158;
        uint64_t reserved160;
        uint64_t reserved168;
        uint64_t reserved170;
        uint64_t reserved178;
        uint64_t reserved180;
        uint64_t reserved188;
        uint64_t reserved190;
        uint64_t reserved198;
        uint64_t reserved1A0;
        uint64_t reserved1A8;
        uint64_t reserved1B0;
        uint64_t reserved1B8;
        uint64_t reserved1C0;
        uint64_t reserved1C8;
        uint64_t reserved1D0;
        uint64_t reserved1D8;
        uint64_t reserved1E0;
        uint64_t reserved1E8;
        uint64_t reserved1F0;
        uint64_t reserved1F8;
        uint64_t reserved200;
        uint64_t reserved208;
        uint64_t reserved210;
        uint64_t reserved218;
        uint64_t reserved220;
        uint64_t reserved228;
        uint64_t reserved230;
        uint64_t reserved238;
        uint64_t reserved240;
        uint64_t reserved248;
        uint64_t reserved250;
        uint64_t reserved258;
        uint64_t reserved260;
        uint64_t reserved268;
        uint64_t reserved270;
        uint64_t reserved278;
        uint64_t reserved280;
        uint64_t reserved288;
        uint64_t reserved290;
        uint64_t reserved298;
        uint64_t reserved2A0;
        uint64_t reserved2A8;
        uint64_t reserved2B0;
        uint64_t reserved2B8;
        uint64_t reserved2C0;
        uint64_t reserved2C8;
        uint64_t reserved2D0;
        uint64_t reserved2D8;
        uint64_t reserved2E0;
        uint64_t reserved2E8;
        uint64_t reserved2F0;
        uint64_t reserved2F8;
        uint64_t reserved300;
        uint64_t reserved308;
        uint64_t reserved310;
        uint64_t reserved318;
        uint64_t reserved320;
        uint64_t reserved328;
        uint64_t reserved330;
        uint64_t reserved338;
        uint64_t reserved340;
        uint64_t reserved348;
        uint64_t reserved350;
        uint64_t reserved358;
        uint64_t reserved360;
        uint64_t reserved368;
        uint64_t reserved370;
        uint64_t reserved378;
        uint64_t reserved380;
        uint64_t reserved388;
        uint64_t reserved390;
        uint64_t reserved398;
        uint64_t reserved3A0;
        uint64_t reserved3A8;
        uint64_t reserved3B0;
        uint64_t reserved3B8;
        uint64_t reserved3C0;
        uint64_t reserved3C8;
        uint64_t reserved3D0;
        uint64_t reserved3D8;
        uint64_t reserved3E0;
        uint64_t reserved3E8;
        uint64_t reserved3F0;
        uint64_t reserved3F8;
        uint64_t reserved400;
        uint64_t reserved408;
        uint64_t reserved410;
        uint64_t reserved418;
        uint64_t reserved420;
        uint64_t reserved428;
        uint64_t reserved430;
        uint64_t reserved438;
        uint64_t reserved440;
        uint64_t reserved448;
        uint64_t reserved450;
        uint64_t reserved458;
        uint64_t reserved460;
        uint64_t reserved468;
        uint64_t reserved470;
        uint64_t reserved478;
        uint64_t reserved480;
        uint64_t reserved488;
        uint64_t reserved490;
        uint64_t reserved498;
        uint64_t reserved4A0;
        uint64_t reserved4A8;
        uint64_t reserved4B0;
        uint64_t reserved4B8;
        uint64_t reserved4C0;
        uint64_t reserved4C8;
        uint64_t reserved4D0;
        uint64_t reserved4D8;
        uint64_t reserved4E0;
        uint64_t reserved4E8;
        uint64_t reserved4F0;
        uint64_t reserved4F8;
        uint64_t reserved500;
        uint64_t reserved508;
        uint64_t reserved510;
        uint64_t reserved518;
        uint64_t reserved520;
        uint64_t reserved528;
        uint64_t reserved530;
        uint64_t reserved538;
        uint64_t reserved540;
        uint64_t reserved548;
        uint64_t reserved550;
        uint64_t reserved558;
        uint64_t reserved560;
        uint64_t reserved568;
        uint64_t reserved570;
        uint64_t reserved578;
        uint64_t reserved580;
        uint64_t reserved588;
        uint64_t reserved590;
        uint64_t reserved598;
        uint64_t reserved5A0;
        uint64_t reserved5A8;
        uint64_t reserved5B0;
        uint64_t reserved5B8;
        uint64_t reserved5C0;
        uint64_t reserved5C8;
        uint64_t reserved5D0;
        uint64_t reserved5D8;
        uint64_t reserved5E0;
        uint64_t reserved5E8;
        uint64_t reserved5F0;
        uint64_t reserved5F8;
        uint64_t reserved600;
        uint64_t reserved608;
        uint64_t reserved610;
        uint64_t reserved618;
        uint64_t reserved620;
        uint64_t reserved628;
        uint64_t reserved630;
        uint64_t reserved638;
        uint64_t reserved640;
        uint64_t reserved648;
        uint64_t reserved650;
        uint64_t reserved658;
        uint64_t reserved660;
        uint64_t reserved668;
        uint64_t reserved670;
        uint64_t reserved678;
        uint64_t reserved680;
        uint64_t reserved688;
        uint64_t reserved690;
        uint64_t reserved698;
        uint64_t reserved6A0;
        uint64_t reserved6A8;
        uint64_t reserved6B0;
        uint64_t reserved6B8;
        uint64_t reserved6C0;
        uint64_t reserved6C8;
        uint64_t reserved6D0;
        uint64_t reserved6D8;
        uint64_t reserved6E0;
        uint64_t reserved6E8;
        uint64_t reserved6F0;
        uint64_t reserved6F8;
        uint64_t reserved700;
        uint64_t reserved708;
        uint64_t reserved710;
        uint64_t reserved718;
        uint64_t reserved720;
        uint64_t reserved728;
        uint64_t reserved730;
        uint64_t reserved738;
        uint64_t reserved740;
        uint64_t reserved748;
        uint64_t reserved750;
        uint64_t reserved758;
        uint64_t reserved760;
        uint64_t reserved768;
        uint64_t reserved770;
        uint64_t reserved778;
        uint64_t reserved780;
        uint64_t reserved788;
        uint64_t reserved790;
        uint64_t reserved798;
        uint64_t reserved7A0;
        uint64_t reserved7A8;
        uint64_t reserved7B0;
        uint64_t reserved7B8;
        uint64_t reserved7C0;
        uint64_t reserved7C8;
        uint64_t reserved7D0;
        uint64_t reserved7D8;
        uint64_t reserved7E0;
        uint64_t reserved7E8;
        uint64_t reserved7F0;
        uint64_t reserved7F8;
        uint64_t reserved800;
        uint64_t reserved808;
        uint64_t reserved810;
        uint64_t reserved818;
        uint64_t reserved820;
        uint64_t reserved828;
        uint64_t reserved830;
        uint64_t reserved838;
        uint64_t reserved840;
        uint64_t reserved848;
        uint64_t reserved850;
        uint64_t reserved858;
        uint64_t reserved860;
        uint64_t reserved868;
        uint64_t reserved870;
        uint64_t reserved878;
        uint64_t reserved880;
        uint64_t reserved888;
        uint64_t reserved890;
        uint64_t reserved898;
        uint64_t reserved8A0;
        uint64_t reserved8A8;
        uint64_t reserved8B0;
        uint64_t reserved8B8;
        uint64_t reserved8C0;
        uint64_t reserved8C8;
        uint64_t reserved8D0;
        uint64_t reserved8D8;
        uint64_t reserved8E0;
        uint64_t reserved8E8;
        uint64_t reserved8F0;
        uint64_t reserved8F8;
        uint64_t reserved900;
        uint64_t reserved908;
        uint64_t reserved910;
        uint64_t reserved918;
        uint64_t reserved920;
        uint64_t reserved928;
        uint64_t reserved930;
        uint64_t reserved938;
        uint64_t reserved940;
        uint64_t reserved948;
        uint64_t reserved950;
        uint64_t reserved958;
        uint64_t reserved960;
        uint64_t reserved968;
        uint64_t reserved970;
        uint64_t reserved978;
        uint64_t reserved980;
        uint64_t reserved988;
        uint64_t reserved990;
        uint64_t reserved998;
        uint64_t reserved9A0;
        uint64_t reserved9A8;
        uint64_t reserved9B0;
        uint64_t reserved9B8;
        __m128 quantizationOrigin;
        __m128 quantizationScale;
        __m128 boundsExpansion;
        uint64_t reserved9F0;
        uint64_t reserved9F8;
        uint64_t reservedA00;
        uint64_t reservedA08;
        uint64_t reservedA10;
        uint64_t reservedA18;
        uint64_t reservedA20;
        uint64_t reservedA28;
        uint64_t reservedA30;
        uint64_t reservedA38;
        uint64_t reservedA40;
        uint64_t reservedA48;
        uint64_t reservedA50;
        uint64_t reservedA58;
        uint64_t reservedA60;
        uint64_t reservedA68;
        uint64_t reservedA70;
        uint64_t reservedA78;
        uint64_t reservedA80;
        uint64_t reservedA88;
        uint64_t reservedA90;
        uint64_t reservedA98;
        uint64_t reservedAA0;
        uint64_t reservedAA8;
        uint64_t reservedAB0;
        uint64_t reservedAB8;
        uint64_t reservedAC0;
        uint64_t reservedAC8;
        uint64_t reservedAD0;
        uint64_t reservedAD8;
        uint64_t reservedAE0;
        uint64_t reservedAE8;
        uint64_t reservedAF0;
        uint64_t reservedAF8;
        uint64_t reservedB00;
        uint64_t reservedB08;
        uint64_t reservedB10;
        uint64_t reservedB18;
        uint64_t reservedB20;
        uint64_t reservedB28;
        uint64_t reservedB30;
        uint64_t reservedB38;
        uint64_t reservedB40;
        GridData* pGridData;

    private:
        void visualizePortal(const Portal& portal, bool highlight, bool isOccluded) const;
    };
}

extern float real_3f4ccccd;
extern float real_3f000000;
extern float real_3f800000;


// src: PDB 1.10.155
void Umbra::PortalCuller::visualizePortal(const Portal& arPortal, bool highlight, bool isOccluded) const
{
    Umbra::Vector4 color;
    if (isOccluded)
    {
        color.components[0] = real_3f4ccccd;
        color.components[1] = 0.0f;
        color.components[2] = 0.0f;
    }
    else if (highlight)
    {
        color.components[0] = 0.6f;
        color.components[1] = real_3f4ccccd;
        color.components[2] = 0.6f;
    }
    else
    {
        color.components[0] = 0.6f;
        color.components[1] = 0.6f;
        color.components[2] = real_3f4ccccd;
    }
    color.components[3] = real_3f000000;

    Umbra::Vector4 drawColor = color;
    Umbra::Vector3 minimum;
    Umbra::Vector3 maximum;

    uint32_t flags = arPortal.link;
    bool hasExplicitBounds = (flags >> 27) & 1;
    if (hasExplicitBounds)
    {
        Umbra::Vector3 margin(boundsExpansion.m128_f32[0], boundsExpansion.m128_f32[1], boundsExpansion.m128_f32[2]);
        const Umbra::GridData* grid = pGridData;
        int boundsIndex = arPortal.secondSpan >> 12;
        drawColor.components[0] = real_3f800000;
        Umbra::PortalBounds bounds = Umbra::ReadPortalBounds(grid, boundsIndex);
        minimum = Umbra::Vector3(bounds.coordinates.minX - margin.x, bounds.coordinates.minY - margin.y, bounds.coordinates.minZ - margin.z);
        maximum = Umbra::Vector3(bounds.coordinates.maxX + margin.x, bounds.coordinates.maxY + margin.y, bounds.coordinates.maxZ + margin.z);
    }
    else
    {
        __m128 margin = boundsExpansion;
        int axisBits = (flags >> 29) & 6;
        int axis = axisBits >> 1;
        int axis1 = (1 << axis) & 3;
        int axis2 = (1 << axis1) & 3;
        union IndexLanes { __m128i v; int i[4]; };
        IndexLanes minimumIndices;
        IndexLanes maximumIndices;
        minimumIndices.i[axis1] = arPortal.firstSpan >> 16;
        minimumIndices.i[axis2] = arPortal.secondSpan >> 16;
        minimumIndices.i[axis] = arPortal.depth & 0xffff;
        minimumIndices.i[3] = 0;
        maximumIndices.i[axis1] = arPortal.firstSpan & 0xffff;
        maximumIndices.i[axis2] = arPortal.secondSpan & 0xffff;
        maximumIndices.i[axis] = arPortal.depth & 0xffff;
        maximumIndices.i[3] = 0;

        __m128 origin = quantizationOrigin;
        __m128 cellSize = quantizationScale;
        __m128 offsetMinimum = _mm_sub_ps(origin, margin);
        __m128 offsetMaximum = _mm_add_ps(origin, margin);
        __m128 minimumPosition = _mm_cvtepi32_ps(minimumIndices.v);
        __m128 maximumPosition = _mm_cvtepi32_ps(maximumIndices.v);
        minimumPosition = _mm_add_ps(_mm_mul_ps(minimumPosition, cellSize), offsetMinimum);
        maximumPosition = _mm_add_ps(_mm_mul_ps(maximumPosition, cellSize), offsetMaximum);

        minimum = Umbra::ToVector3(minimumPosition);
        maximum = Umbra::ToVector3(maximumPosition);
    }

    pQueryContext->addQueryDebugAABB(minimum, maximum, drawColor, false);
}
}   // namespace ns_Umbra_PortalCuller_visualizePortal
