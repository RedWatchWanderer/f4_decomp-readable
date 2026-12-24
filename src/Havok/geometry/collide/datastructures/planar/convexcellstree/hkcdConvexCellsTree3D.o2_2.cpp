// Functions of Havok/geometry/collide/datastructures/planar/convexcellstree/hkcdConvexCellsTree3D in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <emmintrin.h>
#include <new>
#include <algorithm>

// @f4 0x141fd6980
namespace ns_hkcdConvexCellsTree3D_createBoundaryCell {
static const unsigned payloadMask = 0x1fffffff;
static const unsigned endPayload = 0x20000000;

static inline void setPayload(unsigned &word, unsigned value) {
    word = (word & ~payloadMask) | (value & payloadMask);
}
struct BoundaryCell {
    unsigned m_userData, m_flags, m_polygons[6];
};
struct BoundaryPolygon {
    unsigned m_materialId, m_posCellId, m_negCellId, m_supportId;
    enum { POLY_SURFACE_INVALID = 4 };
    void setBoundaryConnectivity(unsigned positive) {
        m_posCellId &= ~payloadMask;
        m_negCellId &= ~payloadMask;
        m_materialId &= ~payloadMask;
        m_posCellId |= (positive & payloadMask);
        m_materialId |= (POLY_SURFACE_INVALID & payloadMask);
    }
    struct Boundary {
        unsigned plane, vertex;
    } m_bounds[4];
};
struct PrimitiveCollection : hkReferencedObject {
    hkArray<unsigned> m_storage;
};
extern unsigned hkcdPlanarGeometryPrimitives_Collection_28_blockAlloc(PrimitiveCollection *self, unsigned &allocSizeOut);
struct hkcdConvexCellsCollection : PrimitiveCollection {
    struct CellIdDiscriminant;
    typedef hkHandle<unsigned, 0, CellIdDiscriminant> CellId;

    CellId allocBoundaryCell() {
        unsigned words = 8;
        CellId id(hkcdPlanarGeometryPrimitives_Collection_28_blockAlloc(this, words));
        BoundaryCell *cell = reinterpret_cast<BoundaryCell *>(&m_storage[id.value()]);
        cell->m_flags = 0;
        cell->m_polygons[5] |= endPayload;
        return id;
    }
};
struct hkcdPlanarGeometryPolygonCollection : PrimitiveCollection {
    struct PolygonIdDiscriminant;
    typedef hkHandle<unsigned, 0, PolygonIdDiscriminant> PolygonId;
    BoundaryPolygon &accessPolygon(const PolygonId &id) {
        return *reinterpret_cast<BoundaryPolygon *>(&m_storage[id.value()]);
    }
    PolygonId allocQuad(int plane) {
        unsigned words = 12;
        PolygonId id(hkcdPlanarGeometryPrimitives_Collection_28_blockAlloc(this, words));
        BoundaryPolygon *poly = reinterpret_cast<BoundaryPolygon *>(&m_storage[id.value()]);
        setPayload(poly->m_supportId, plane);
        setPayload(poly->m_materialId, 0);
        poly->m_bounds[3].vertex |= endPayload;
        return id;
    }
};
typedef hkcdPlanarGeometryPolygonCollection::PolygonId PolygonId;
typedef hkcdConvexCellsCollection::CellId CellId;
class hkcdPlanarEntity : public hkReferencedObject {
    void *m_debugger;
};
class hkcdPlanarGeometry : public hkcdPlanarEntity {
    void *m_planes;

  public:
    hkcdPlanarGeometryPolygonCollection *m_polys;
    void computePolygonApproxVertices(const PolygonId &);
    BoundaryPolygon *accessPolygon(const PolygonId &id) { return &m_polys->accessPolygon(id); }
    PolygonId addBoundaryQuad(int face) {
        PolygonId id = m_polys->allocQuad(face);
        BoundaryPolygon *poly = accessPolygon(id);
        for (int i = 0; i < 4; ++i)
            setPayload(poly->m_bounds[i].vertex, payloadMask);
        return id;
    }
};
class hkcdConvexCellsTree3D : public hkcdPlanarEntity {
    hkcdConvexCellsCollection *m_cells;
    hkcdPlanarGeometry *m_mesh;
    PolygonId m_boundingPolys[6];
    bool m_buildCellConnectivity;

  public:
    CellId createBoundaryCell();
};

// src: PC_PDB_2019 0x141fd6980
CellId hkcdConvexCellsTree3D::createBoundaryCell() {
    const CellId cellId = m_cells->allocBoundaryCell();
    BoundaryCell *cell = reinterpret_cast<BoundaryCell *>(&m_cells->m_storage[cellId.value()]);
    hkIntVector polyBounds[6];
    polyBounds[0].set(3, 5, 2, 4);
    polyBounds[1].set(3, 4, 2, 5);
    polyBounds[2].set(5, 1, 4, 0);
    polyBounds[3].set(5, 0, 4, 1);
    polyBounds[4].set(3, 0, 2, 1);
    polyBounds[5].set(3, 1, 2, 0);
    for (int i = 0; i < 6; ++i) {
        const PolygonId polyId = m_mesh->addBoundaryQuad(i);
        m_boundingPolys[i] = polyId;
        setPayload(cell->m_polygons[i], polyId.value());
        BoundaryPolygon *poly = m_mesh->accessPolygon(m_boundingPolys[i]);
        if (m_buildCellConnectivity)
            poly->setBoundaryConnectivity(cellId.value());
        for (int j = 0; j < 4; ++j)
            setPayload(poly->m_bounds[j].plane, polyBounds[i].getU32(j));
        m_mesh->computePolygonApproxVertices(m_boundingPolys[i]);
    }
    return cellId;
}
}   // namespace ns_hkcdConvexCellsTree3D_createBoundaryCell

// @f4 0x141fd6d30
namespace ns_hkcdConvexCellsTree3D_collectSolidCells {
// Havok: collects the ids of all solid leaf cells of a convex cell tree.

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
class hkArrayUtil {
public:
    // src: PC_PDB_2019 0x1414d7200
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int elementSize);
};

// src: Havok (class name)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum {
        CAPACITY_MASK = 0x3FFFFFFF  // src: Havok
    };

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    const T& operator[](int i) const { return m_data[i]; }

    void pushBack(const T& t)
    {
        if (m_size == getCapacity()) {
            hkArrayUtil::_reserveMore(Allocator::get(), this, sizeof(T));
        }
        m_data[m_size] = t;
        m_size++;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: Havok (class name)
template <typename T, T INVALID, typename Discriminant>
struct hkHandle {
    hkHandle() {}
    explicit hkHandle(T value) : m_value(value) {}

    T value() const { return m_value; }
    bool isValid() const { return m_value != INVALID; }

    T m_value;  // src: reasoned name
};

// src: Havok (class name)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();

    uint16_t m_memSizeAndFlags;  // src: Havok
    int16_t m_referenceCount;    // src: Havok
};

// src: Havok (class name)
class hkcdConvexCellsCollection : public hkReferencedObject {
public:
    // src: Havok (class name)
    struct CellIdDiscriminant;
    typedef hkHandle<uint32_t, 0, CellIdDiscriminant> CellId;

    enum {
        FREE_BLOCK_FLAG = 0x80000000,   // src: reasoned name
        LAST_WORD_FLAG = 0x40000000,    // src: reasoned name
        LEAF_FLAG = 2,                  // src: reasoned name
        SOLID_BIT = 2                   // src: reasoned name
    };

    // src: Havok (class name)
    struct Cell {
        uint32_t isLeaf() const { return m_flags & LEAF_FLAG; }  // src: reasoned name
        uint8_t getLabel() const { return uint8_t(m_flags >> SOLID_BIT); }  // src: reasoned name

        uint32_t m_header;  // src: reasoned name
        uint32_t m_flags;   // src: reasoned name
    };

    // src: reasoned name
    const Cell& getCell(CellId cellId) const
    {
        return reinterpret_cast<const Cell&>(m_storage[cellId.value()]);
    }

    // src: reasoned name
    CellId getNextCellId(CellId prevCellId) const
    {
        uint32_t id = prevCellId.value();
        const uint32_t endId = m_storage.getSize() - 4;
        do {
            const uint32_t* block = &m_storage[id];
            if ((block[0] & FREE_BLOCK_FLAG) == 0) {
                while ((m_storage[id++] & LAST_WORD_FLAG) == 0) {
                }
            } else {
                id += block[2];
            }
        } while (id < endId && (m_storage[id] & FREE_BLOCK_FLAG));
        return CellId(id < endId ? id : 0);
    }

    // src: reasoned name
    CellId getFirstCellId() const { return getNextCellId(CellId(0)); }

    hkArray<uint32_t> m_storage;  // src: reasoned name
};

// src: Havok (class name)
class hkcdConvexCellsTree3D : public hkReferencedObject {
public:
    typedef hkcdConvexCellsCollection::CellId CellId;
    typedef hkcdConvexCellsCollection::Cell Cell;

    // src: PC_PDB_2019 0x141fd6d30
    void collectSolidCells(hkArray<CellId, hkContainerHeapAllocator>& cellIdsOut) const;

    uint64_t unk10;
    hkcdConvexCellsCollection* m_cells;  // src: reasoned name
};

// src: PC_PDB_2019 0x141fd6d30
void hkcdConvexCellsTree3D::collectSolidCells(hkArray<CellId, hkContainerHeapAllocator>& cellIdsOut) const
{
    for (CellId cellId = m_cells->getFirstCellId(); cellId.isValid(); cellId = m_cells->getNextCellId(cellId)) {
        const Cell& cell = m_cells->getCell(cellId);
        if (cell.isLeaf() && (cell.getLabel() & 1)) {
            cellIdsOut.pushBack(cellId);
        }
    }
}
}   // namespace ns_hkcdConvexCellsTree3D_collectSolidCells

// @f4 0x141fdc4e0
namespace ns_hkcdConvexCellsCollection_allocCell {
template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE m_value;

    inline hkHandle() {}
    explicit inline hkHandle(TYPE val) : m_value(val) {}
};

namespace hkcdPlanarGeometryPrimitives
{
    template <int N>
    class Collection
    {
    public:
        virtual ~Collection();
        unsigned int blockAlloc(unsigned int& allocSize);

        void* m_pad;
        unsigned int* m_data;
    };
}

class hkcdConvexCellsCollection : public hkcdPlanarGeometryPrimitives::Collection<28>
{
public:
    struct CellIdDiscriminant {};
    typedef hkHandle<unsigned int, 0, CellIdDiscriminant> CellId;

    // src: PC_PDB_2019 0x141fdc4e0
    CellId allocCell(int numBoundaryPolys);
};

// src: PC_PDB_2019 0x141fdc4e0
hkcdConvexCellsCollection::CellId hkcdConvexCellsCollection::allocCell(int numBoundaryPolys)
{
    size_t s = (size_t)numBoundaryPolys + 2;
    unsigned int allocSize = (unsigned int)s < 4 ? 4 : (unsigned int)s;
    CellId id(blockAlloc(allocSize));
    unsigned int* cell = &m_data[(int)id.m_value];
    cell[1] = 0;
    cell[numBoundaryPolys + 1] |= 0x20000000;
    return id;
}
}   // namespace ns_hkcdConvexCellsCollection_allocCell

// @f4 0x141fdc980
namespace ns_hkArray_expandBy_hkcdConvexCellsTree3D {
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

    // Appends n uninitialized elements and returns the first (POD). (Havok declares this HK_FORCE_INLINE.)
    __forceinline T* _expandBy(hkMemoryAllocator& alloc, int n)
    {
        int oldsize = m_size;
        _reserve(alloc, oldsize + n);
        m_size += n;
        return m_data + oldsize;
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
    // src: PC_PDB_2019 0x141fdc980
    T* expandBy(int n)
    {
        return this->_expandBy(Allocator::get(this), n);
    }
};

template<typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE m_value;
};

class hkcdPlanarGeometryPolygonCollection
{
public:
    struct PolygonIdDiscriminant;
};

typedef hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> PolygonId;

template PolygonId* hkArray<PolygonId, hkContainerHeapAllocator>::expandBy(int n);
}   // namespace ns_hkArray_expandBy_hkcdConvexCellsTree3D

// @f4 0x141fdc9f0
namespace ns_hkArray_hkIntVector_hkContainerHeapAllocator_expandBy {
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

    // Appends n uninitialized elements and returns the first (POD). (Havok declares this HK_FORCE_INLINE.)
    __forceinline T* _expandBy(hkMemoryAllocator& alloc, int n)
    {
        int oldsize = m_size;
        _reserve(alloc, oldsize + n);
        m_size += n;
        return m_data + oldsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};


class hkIntVector
{
public:
    __m128i m_quad;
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
    // src: PC_PDB_2019 0x141fdc9f0
    T* expandBy(int n)
    {
        return this->_expandBy(Allocator::get(this), n);
    }
};

template hkIntVector* hkArray<hkIntVector, hkContainerHeapAllocator>::expandBy(int n);
}   // namespace ns_hkArray_hkIntVector_hkContainerHeapAllocator_expandBy

// @f4 0x141fdca60
namespace ns_hkArray_expandOne_hkcdConvexCellsTree3D {
typedef unsigned short hkUint16;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    // Default-constructs n elements (the non-POD path).
    template<typename T>
    static void construct(T* t, int n)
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
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Appends one default-constructed element and returns it.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::construct(m_data + m_size, 1);
        return m_data[m_size++];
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
    // src: PC_PDB_2019 0x141fdca60
    T& expandOne()
    {
        return this->_expandOne(Allocator::get(this));
    }

    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArray()
    {
        this->m_data = 0;
        this->m_size = 0;
        this->m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
};

template<typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE m_value;
};

class hkcdConvexCellsCollection
{
public:
    struct CellIdDiscriminant;
};

typedef hkArray<hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>, hkContainerHeapAllocator> CellIdArray;
template CellIdArray& hkArray<CellIdArray, hkContainerHeapAllocator>::expandOne();
}   // namespace ns_hkArray_expandOne_hkcdConvexCellsTree3D

// @f4 0x141fdcac0
namespace ns_hkcdConvexCellsCollection_freeCell {
namespace hkcdPlanarGeometryPrimitives {
template <int NumBits>
class Collection : public hkReferencedObject {
public:
    void blockFree(unsigned index, unsigned count);

protected:
    enum { EndOfBlock = 0x20000000 };
    hkArray<unsigned, hkContainerHeapAllocator> m_storage;
};
}

class hkcdConvexCellsCollection : public hkcdPlanarGeometryPrimitives::Collection<28> {
public:
    struct CellIdDiscriminant;
    typedef hkHandle<unsigned, 0, CellIdDiscriminant> CellId;
    void freeCell(CellId cell);
};

// src: PC_PDB_2019 0x141fdcac0
void hkcdConvexCellsCollection::freeCell(CellId cell)
{
    const unsigned first = cell.value();
    unsigned end = first;
    const unsigned* words = m_storage.begin() + first;
    unsigned flags;
    do {
        flags = *words++ & EndOfBlock;
        ++end;
    } while (!flags);
    blockFree(first, end - first);
}
}   // namespace ns_hkcdConvexCellsCollection_freeCell

// @f4 0x141fdce20
namespace ns_hkArray_pushBack_hkcdConvexCellsTree3D {
// src: PC_PDB_2019 0x141fdce20
class hkMemoryAllocator;
struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

class hkcdConvexCellsCollection { public: struct CellIdDiscriminant; };

template<class Value, Value Invalid, class Domain>
struct hkHandle
{
    Value m_value;
};
struct hkContainerHeapAllocator;
struct hkContainerTempAllocator;

template<class T>
class hkArrayBase
{
protected:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

public:
    void _pushBack(hkMemoryAllocator& allocator, const T& item);
};

template<class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& item);
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

template<>
void hkArray<hkHandle<unsigned int, 0u, hkcdConvexCellsCollection::CellIdDiscriminant>, hkContainerHeapAllocator>::pushBack(const hkHandle<unsigned int, 0u, hkcdConvexCellsCollection::CellIdDiscriminant>& item)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hkHandle<unsigned int, 0u, hkcdConvexCellsCollection::CellIdDiscriminant>));
    }
    std::copy_n(&item, 1, m_data + m_size);
    ++m_size;
}
}   // namespace ns_hkArray_pushBack_hkcdConvexCellsTree3D

// @f4 0x141fdce70
namespace ns_hkArray_pushBack_hkHandle_u_int_4294967295_hkcdPlanarSolid_NodeIdDiscriminant {
// src: PC_PDB_2019 0x141fdce70
class hkMemoryAllocator;
struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

class hkcdPlanarSolid { public: struct NodeIdDiscriminant; };

template<class Value, Value Invalid, class Domain>
struct hkHandle
{
    Value m_value;
};
struct hkContainerHeapAllocator;
struct hkContainerTempAllocator;

template<class T>
class hkArrayBase
{
protected:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

public:
    void _pushBack(hkMemoryAllocator& allocator, const T& item);
};

template<class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& item);
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

template<>
void hkArray<hkHandle<unsigned int, 4294967295u, hkcdPlanarSolid::NodeIdDiscriminant>, hkContainerHeapAllocator>::pushBack(const hkHandle<unsigned int, 4294967295u, hkcdPlanarSolid::NodeIdDiscriminant>& item)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hkHandle<unsigned int, 4294967295u, hkcdPlanarSolid::NodeIdDiscriminant>));
    }
    std::copy_n(&item, 1, m_data + m_size);
    ++m_size;
}
}   // namespace ns_hkArray_pushBack_hkHandle_u_int_4294967295_hkcdPlanarSolid_NodeIdDiscriminant

// @f4 0x141fdcf00
namespace ns_hkArray_reserve_hkcdConvexCellsTree3D {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_141fdcf00 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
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
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x141fdcf00
template <>
hkResult hkArray<Elem, Alloc_141fdcf00>::reserve(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(Alloc_141fdcf00::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArray_reserve_hkcdConvexCellsTree3D
