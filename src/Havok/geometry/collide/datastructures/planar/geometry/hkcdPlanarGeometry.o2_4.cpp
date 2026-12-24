// Functions of Havok/geometry/collide/datastructures/planar/geometry/hkcdPlanarGeometry in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141f064b0
namespace ns_hkcdPlanarGeometry_ctor_hkcdPlanarGeometry_3 {
struct Object
{
    void* m0;
    unsigned int m8;
    uint8_t padc[0x4];
    void* m10;
    void* m18;
    void* m20;
    void* m28;
};

extern unsigned char hkcdPlanarEntity_vftable[];
extern unsigned char hkcdPlanarGeometry_vftable[];

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8;
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

void* hkcdPlanarGeometry_ctor_hkcdPlanarGeometry_2(Object* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = hkcdPlanarEntity_vftable;
    if (apArg4 != 0)
    {
        HkAddReference(apArg4);
    }
    apArg1->m10 = apArg4;
    apArg1->m0 = hkcdPlanarGeometry_vftable;
    if (apArg2 != 0)
    {
        HkAddReference(apArg2);
    }
    apArg1->m18 = apArg2;
    if (apArg3 != 0)
    {
        HkAddReference(apArg3);
    }
    apArg1->m20 = apArg3;
    (&apArg1->m28)[0] = 0;
    return apArg1;
}
}   // namespace ns_hkcdPlanarGeometry_ctor_hkcdPlanarGeometry_3

// @f4 0x141f06780
namespace ns_hkcdPlanarGeometry_ctor_hkFinishLoadedObjectFlag {
void hkcdPlanarGeometry_recomputeVerticesCache(void* object, int flags);

extern const char hkcdPlanarGeometry_vftable;

struct GeometryObject {
    const void* vtable;
    uint8_t unk08[8];
    uint64_t* slot10;
    uint8_t unk18[0x10];
    uint64_t* slot28;
};

GeometryObject* hkcdPlanarGeometry_ctor_hkFinishLoadedObjectFlag(GeometryObject* object, int flags)
{
    const void** vtableSlot = &object->vtable;
    object->slot10 = 0;
    *vtableSlot = &hkcdPlanarGeometry_vftable;
    object->slot28 = 0;
    if (flags != 0)
        hkcdPlanarGeometry_recomputeVerticesCache(object, 0);
    return object;
}
}   // namespace ns_hkcdPlanarGeometry_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f06980
namespace ns_hkcdPlanarGeometry_getAllPolygons {
// The container heap allocator instance, by its placeholder (havok_base.h).
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

// Collects the ids of all polygons of the geometry.

namespace hkcdPlanarGeometryPrimitives
{
    // src: RTTI (hkcdPlanarGeometryPrimitives::Collection<28>)
    template <int NBITS>
    class Collection : public hkReferencedObject
    {
    public:
        enum
        {
            IS_FREE_FLAG = 0x80000000,   // src: reasoned name
            END_FLAG = 0x40000000,       // src: reasoned name
            PADDING = 4                  // src: reasoned name
        };

        // Returns the address of the allocated element after the given one, or 0 when there is none.
        // src: reasoned name
        hkUint32 getNextElement(hkUint32 elementAddr) const
        {
            const hkUint32 maxAddr = m_storage.getSize() - PADDING;
            do
            {
                const hkUint32* element = &m_storage[elementAddr];
                if (!(element[0] & IS_FREE_FLAG))
                {
                    while (!(m_storage[elementAddr++] & END_FLAG))
                    {
                    }
                }
                else
                {
                    elementAddr += element[2];
                }
            } while (elementAddr < maxAddr && (m_storage[elementAddr] & IS_FREE_FLAG));
            return (elementAddr < maxAddr) ? elementAddr : 0;
        }

        hkArray<hkUint32, hkContainerHeapAllocator> m_storage;  // src: reasoned name
    };
}

// src: RTTI (class name)
class hkcdPlanarGeometryPolygonCollection : public hkcdPlanarGeometryPrimitives::Collection<28>
{
public:
    struct PolygonIdDiscriminant;
    typedef hkHandle<hkUint32, 0, PolygonIdDiscriminant> PolygonId;

    // src: reasoned name
    PolygonId getFirstPolygonId() const
    {
        return PolygonId(getNextElement(0));
    }

    // src: reasoned name
    PolygonId getNextPolygonId(PolygonId polygonId) const
    {
        return PolygonId(getNextElement(polygonId.m_value));
    }
};

class hkcdPlanarGeometryPlanesCollection;

// src: RTTI (class name)
class hkcdPlanarEntity : public hkReferencedObject
{
public:
    void* m_debugger;   // src: reasoned name
};

// src: RTTI (class name)
class hkcdPlanarGeometry : public hkcdPlanarEntity
{
public:
    void getAllPolygons(hkArray<hkcdPlanarGeometryPolygonCollection::PolygonId>& polygonsOut) const;

    hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;     // src: PC_PDB_2019
    hkRefPtr<hkcdPlanarGeometryPolygonCollection> m_polys;     // src: PC_PDB_2019
};

// src: PC_PDB_2019 0x141f06980
void hkcdPlanarGeometry::getAllPolygons(hkArray<hkcdPlanarGeometryPolygonCollection::PolygonId>& polygonsOut) const
{
    for (hkcdPlanarGeometryPolygonCollection::PolygonId polygonId = m_polys->getFirstPolygonId(); polygonId.m_value;
         polygonId = m_polys->getNextPolygonId(polygonId))
    {
        // pushBack through the heap allocator, passed by its placeholder: the instance has no name in the symbol map.
        polygonsOut._pushBack(hkContainerHeapAllocator_s_alloc, polygonId);
    }
}
}   // namespace ns_hkcdPlanarGeometry_getAllPolygons
