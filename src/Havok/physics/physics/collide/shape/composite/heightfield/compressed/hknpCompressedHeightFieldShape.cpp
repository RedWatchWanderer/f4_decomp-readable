// Functions of Havok/physics/physics/collide/shape/composite/heightfield/compressed/hknpCompressedHeightFieldShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstddef>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "havok_base.h"
#include "hknpCollisionTypes.h"

// @f4 0x1414fea90  Havok/physics/physics/collide/shape/composite/heightfield/compressed/hknpCompressedHeightFieldShape.cpp:109
namespace ns_hknpCompressedHeightFieldShape_ctor_hkFinishLoadedObjectFlag {

class hknpShape
{
public:
    hknpShape(hkFinishLoadedObjectFlag flag) throw();
    virtual ~hknpShape();
    uint16_t m_memSizeAndFlags;     // 0x08
    int16_t m_referenceCount;       // 0x0a
    char pad0c[4];
    uint16_t m_flags;               // 0x10
    char pad12[0x40 - 0x12];
};

class hknpCompositeShape : public hknpShape
{
public:
    hknpCompositeShape(hkFinishLoadedObjectFlag flag) throw()
        : hknpShape(flag)
    {
        if (flag.m_finishing)
            m_flags |= 4;
    }
    virtual ~hknpCompositeShape();
};

class hknpHeightFieldShape : public hknpCompositeShape
{
public:
    hknpHeightFieldShape(hkFinishLoadedObjectFlag flag) throw()
        : hknpCompositeShape(flag)
    {
    }
    virtual ~hknpHeightFieldShape();
    char padh[0xf0 - 0x40];
};

class hknpCompressedHeightFieldShape : public hknpHeightFieldShape
{
public:
    hknpCompressedHeightFieldShape(hkFinishLoadedObjectFlag f) throw();
    virtual ~hknpCompressedHeightFieldShape();
    char padc[0x120 - 0xf0];
};

// src: PC_PDB_2019 0x1414fea90
hknpCompressedHeightFieldShape::hknpCompressedHeightFieldShape(hkFinishLoadedObjectFlag f) throw()
    : hknpHeightFieldShape(f)
{
}
}   // namespace ns_hknpCompressedHeightFieldShape_ctor_hkFinishLoadedObjectFlag

// @f4 0x1414fead0  Havok/physics/physics/collide/shape/composite/heightfield/compressed/hknpCompressedHeightFieldShape.cpp:116
namespace ns_hknpCompressedHeightFieldShape_calcSize {
struct hknpCompressedHeightFieldShape
{
    int hknpCompressedHeightFieldShape_calcSize();
};

int hknpCompressedHeightFieldShape::hknpCompressedHeightFieldShape_calcSize()
{
    return 0x120;
}
}   // namespace ns_hknpCompressedHeightFieldShape_calcSize

// @f4 0x1414feae0  Havok/physics/physics/collide/shape/composite/heightfield/compressed/hknpCompressedHeightFieldShape.inl:21
namespace ns_hknpCompressedHeightFieldShape_getHeightAt {
// Minimal view of the compressed height-field shape: only the fields read here.
typedef struct {
    char pad0[0xa0];
    int m_numColumns;                 // 0xa0
    int m_numRows;                    // 0xa4
    char pad1[0xf0 - 0xa8];
    const uint16_t* m_heights;        // 0xf0
    char pad2[0x114 - 0xf8];
    float m_offset;                   // 0x114
    float m_scale;                    // 0x118
} HeightFieldShapeView;

// src: PC_PDB_2019 0x1414feae0
float hknpCompressedHeightFieldShape_getHeightAt(
    const HeightFieldShapeView* self, int x, int z)
{
    int numColumns = self->m_numColumns;

    if (x < 0) x = 0;
    else if (x > numColumns) x = numColumns;

    int numRows = self->m_numRows;
    if (z < 0) z = 0;
    else if (z > numRows) z = numRows;

    int64_t index = ((int64_t)numColumns + 1) * (int64_t)z + (int64_t)x;
    uint16_t h = self->m_heights[index];
    return (float)h * self->m_scale + self->m_offset;
}
}   // namespace ns_hknpCompressedHeightFieldShape_getHeightAt

// @f4 0x1414feb50  Havok/physics/physics/collide/shape/composite/heightfield/compressed/hknpCompressedHeightFieldShape.inl:35
namespace ns_hknpCompressedHeightFieldShape_getShapeTagAt {
// src: PC_PDB_2019 0x1414feb50

namespace hkMath
{
    // Keeps value inside [min, max].
    template <typename T>
    inline T clamp(T value, T min, T max)
    {
        return (value < min) ? min : ((value > max) ? max : value);
    }
}

// The compressed height field, as much of it as the tag lookup reads.
struct hknpCompressedHeightFieldShape
{
    char            m_pad00[0xa0];  // +0x00
    int             m_intSizeX;   // +0xa0
    int             m_intSizeZ;      // +0xa4
    char            m_padA8[0x58];  // +0xa8
    unsigned short* m_shapeTags;    // +0x100
    unsigned int    m_shapeTags_m_size; // +0x108
};

// Shape tag of the cell at the given column and row, clamped to the grid.
unsigned short hknpCompressedHeightFieldShape_getShapeTagAt(
    const hknpCompressedHeightFieldShape* self, int x, int z)
{
    if (self->m_shapeTags_m_size == 0)
        return 0xffff;

    const int ix = hkMath::clamp(x, 0, self->m_intSizeX);
    const int iy = hkMath::clamp(z, 0, self->m_intSizeZ);

    return self->m_shapeTags[ix + (self->m_intSizeX + 1) * iy];
}
}   // namespace ns_hknpCompressedHeightFieldShape_getShapeTagAt

// @f4 0x1414febb0  Havok/common/base/memory/allocator/hkMemoryAllocator.h:187
// src: PDB 1.10.155 (names and layouts of this function and its classes)


unsigned short* hkMemoryAllocator_bufAlloc_unsigned_short(hkMemoryAllocator* object, int& reqNumInOut)
{
    int n = reqNumInOut + reqNumInOut;
    void* result = object->bufAlloc(n);
    reqNumInOut = n / 2;
    return (unsigned short*)result;
}

// @f4 0x1414fec60  Havok/physics/physics/collide/shape/composite/hknpCompositeShape.inl:15
namespace ns_hknpCompositeShape_ctor_hkFinishLoadedObjectFlag {
// src: PC_PDB_2019 0x1414fec60

// Passed by value to the constructors of Havok objects that are being read
// from a file, so a constructor can tell loading from ordinary construction.
class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};


class hknpShape : public hkReferencedObject
{
public:
    hknpShape(hkFinishLoadedObjectFlag flag);

    unsigned short m_flags;           // 0x10
};

class hknpCompositeShape : public hknpShape
{
public:
    hknpCompositeShape(hkFinishLoadedObjectFlag flag);

    unsigned char m_padding[0x30];    // up to m_edgeWeldingMap at 0x30
};

hknpCompositeShape::hknpCompositeShape(hkFinishLoadedObjectFlag flag)
    : hknpShape(flag)
{
    // A loaded composite shape keeps its composite marker.
    if (flag.m_finishing)
        m_flags |= ::hknpShape::IS_COMPOSITE_SHAPE;
}
}   // namespace ns_hknpCompositeShape_ctor_hkFinishLoadedObjectFlag

// @f4 0x1414fec90  Havok/physics/physics/collide/shape/composite/heightfield/hknpHeightFieldShape.h:83
namespace ns_hknpHeightFieldShape_ctor_hkFinishLoadedObjectFlag {
// src: PC_PDB_2019 0x1414fec90

class hkFinishLoadedObjectFlag { public: uint32_t m_finishing; };
class hknpShape {
public:
    virtual void shapeVtableAnchor();
    void* vtable;
    uint16_t flags;
    hknpShape(hkFinishLoadedObjectFlag flag);
};

class hknpCompositeShape : public hknpShape {
public:
    virtual void compositeVtableAnchor();
    inline hknpCompositeShape(hkFinishLoadedObjectFlag flag);
};

class hknpHeightFieldShape : public hknpCompositeShape {
public:
    virtual void heightFieldVtableAnchor();
    hknpHeightFieldShape(hkFinishLoadedObjectFlag flag);
};

inline hknpCompositeShape::hknpCompositeShape(hkFinishLoadedObjectFlag flag)
    : hknpShape(flag) {
    if (flag.m_finishing) flags |= 4;
}

hknpHeightFieldShape::hknpHeightFieldShape(hkFinishLoadedObjectFlag f)
    : hknpCompositeShape(f) {
}
}   // namespace ns_hknpHeightFieldShape_ctor_hkFinishLoadedObjectFlag

// @f4 0x1414fece0
namespace ns_hknpCompressedHeightFieldShape_dtor {
struct hkMemoryAllocator {
    virtual void vf0() {}
    virtual void blockAlloc() {}
    virtual void blockFree() {}
    virtual void bufAlloc() {}
    virtual void bufFree(void* ptr, int size) {}
};

extern void* hkContainerHeapAllocator_s_alloc;
void hknpSparseCompactMap_unsigned_short_dtor(void*);
void hknpMinMaxQuadTree_dtor(void*);
void hknpShape_dtor(void*);

struct hkArray_unsigned_short {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    ~hkArray_unsigned_short() throw() {
        m_size = 0;
        if (m_capacityAndFlags >= 0) {
            ((hkMemoryAllocator*)&hkContainerHeapAllocator_s_alloc)->bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * 2);
        }
        m_data = 0;
        m_capacityAndFlags = (int32_t)0x80000000;
    }
};

struct hknpCompressedHeightFieldShape {
    uint8_t pad0[0x30];
    unsigned char m_edgeWeldingMap;
    uint8_t pad31[0x7f];
    unsigned char m_minMaxTree;
    uint8_t padb1[0x3f];
    hkArray_unsigned_short m_storage;
    hkArray_unsigned_short m_shapeTags;
};

void hknpCompressedHeightFieldShape_dtor(hknpCompressedHeightFieldShape* apArg1)
{
    apArg1->m_shapeTags.~hkArray_unsigned_short();
    apArg1->m_storage.~hkArray_unsigned_short();
    hknpMinMaxQuadTree_dtor(&apArg1->m_minMaxTree);
    hknpSparseCompactMap_unsigned_short_dtor(&apArg1->m_edgeWeldingMap);
    hknpShape_dtor(apArg1);
}
}   // namespace ns_hknpCompressedHeightFieldShape_dtor

// @f4 0x1414feda0  Havok/physics/physics/collide/shape/composite/heightfield/compressed/hknpCompressedHeightFieldShape.h:21
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hknpCompressedHeightFieldShape_operator_delete(GameObject* object, uint64_t nbytes)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->blockFree(object, (unsigned int)nbytes);
}

// @f4 0x1414fedf0  Havok/common/base/container/array/hkarray.inl:583
template hkArray<unsigned short,hkContainerHeapAllocator>& hkArray<unsigned short, hkContainerHeapAllocator>::operator=(const hkArray<unsigned short,hkContainerHeapAllocator>&);

// @f4 0x1414feec0
namespace ns_hknpCompressedHeightFieldShape_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpCompressedHeightFieldShape_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void blockFree(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hknpCompressedHeightFieldShape_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x120 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->blockFree(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpCompressedHeightFieldShape_scalar_deleting_dtor

// @f4 0x1414fef20  Havok/common/base/container/array/hkarray.inl:310
template void hkArrayBase<unsigned short>::_setSize(hkMemoryAllocator&, int);

// @f4 0x1414fefd0  Havok/common/base/container/array/hkarray.inl:119
template hkArrayBase<unsigned short>& hkArrayBase<unsigned short>::copyFromArray(hkMemoryAllocator&, const hkArrayBase<unsigned short>&, hkTrait::TraitBool<1>);

// @f4 0x1414ff0a0  Havok/physics/physics/collide/shape/composite/heightfield/compressed/hknpCompressedHeightFieldShape.inl:48
namespace ns_hknpCompressedHeightFieldShape_getQuadInfoAt {
class hknpCompressedHeightFieldShape {
public:
    void getQuadInfoAt(int x, int z, hkVector4f* heightsOut, hkUint16* infoOut, hkBool32* flipOut) const;

    __forceinline int index(int x, int z) const
    {
        int cx = hkMath::clamp(x, 0, m_intSizeX);
        int cz = hkMath::clamp(z, 0, m_intSizeZ);
        return cz * (m_intSizeX + 1) + cx;
    }

    __forceinline float toFloat(hkUint16 h) const
    {
        return float(h) * m_scale + m_offset;
    }

    char m_pad0[0xa0];
    int m_intSizeX;
    int m_intSizeZ;
    char m_pad1[0x48];
    hkArray<hkUint16> m_storage;
    hkArray<hkUint16> m_shapeTags;
    hkBool m_triangleFlip;
    float m_offset;
    float m_scale;
};

// src: PC_PDB_2019 0x1414ff0a0
void hknpCompressedHeightFieldShape::getQuadInfoAt(int x, int z, hkVector4f* heightOut, hkUint16* shapeTagOut, hkBool32* triangleFlipOut) const
{
    *triangleFlipOut = m_triangleFlip;
    if (m_shapeTags.isEmpty()) {
        *shapeTagOut = 0xffff;
    } else {
        *shapeTagOut = m_shapeTags[index(x, z)];
    }
    const int x1 = x + 1;
    const int z1 = z + 1;
    hkUint16 h11 = m_storage[index(x1, z1)];
    hkUint16 h01 = m_storage[index(x, z + 1)];
    hkUint16 h10 = m_storage[index(x + 1, z)];
    hkUint16 h00 = m_storage[index(x, z)];
    heightOut->set(toFloat(h00), toFloat(h10), toFloat(h01), toFloat(h11));
}
}   // namespace ns_hknpCompressedHeightFieldShape_getQuadInfoAt

// @f4 0x1414ff2d0  Havok/physics/physics/collide/shape/composite/heightfield/compressed/hknpCompressedHeightFieldShape.h:57
namespace ns_hknpCompressedHeightFieldShape_getType {
struct hknpCompressedHeightFieldShape
{
    int hknpCompressedHeightFieldShape_getType();
};

int hknpCompressedHeightFieldShape::hknpCompressedHeightFieldShape_getType()
{
    return hknpShapeType::COMPRESSED_HEIGHT_FIELD;
}
}   // namespace ns_hknpCompressedHeightFieldShape_getType

// @f4 0x1414ff2e0  Havok/common/base/container/array/hkarray.inl:59
// src: reasoned layout: a count at +8
struct Counted {
    void* m_data;  // 00
    int m_size;    // 08
};

// src: reasoned; writes whether the count is zero to *result and returns result. Name unknown.
bool* hkArrayBase_unsigned_short_isEmpty(const Counted* object, bool* result)
{
    *result = object->m_size == 0;
    return result;
}

// @f4 0x1414ff2f0  Havok/common/base/container/array/hkarray.h:348
template void hkArray<unsigned short, hkContainerHeapAllocator>::setSize(int);
