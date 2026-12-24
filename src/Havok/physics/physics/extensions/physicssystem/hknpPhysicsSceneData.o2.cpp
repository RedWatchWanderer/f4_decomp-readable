// Functions of Havok/physics/physics/extensions/physicssystem/hknpPhysicsSceneData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141f93850
namespace ns_hknpPhysicsSceneData_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hknpPhysicsSceneData_vftable[];

Object* hknpPhysicsSceneData_ctor(Object* apArg1)
{
    apArg1->m0 = hknpPhysicsSceneData_vftable;
    return apArg1;
}
}   // namespace ns_hknpPhysicsSceneData_ctor

// @f4 0x141f93af0
namespace ns_hknpPhysicsSceneData_getSystemByName {
struct Item {
    uint8_t unk00[0x70];
    uint64_t flags;
};

struct Container {
    uint8_t unk00[0x10];
    Item** items;
    int32_t count;
};

int hkString_strCmp(uint64_t key, void* context);

Item* hknpPhysicsSceneData_getSystemByName(Container* container, void* context)
{
    for (int index = 0; index < container->count; ++index)
    {
        Item* item = container->items[index];
        uint64_t flags = item->flags & ~1ull;
        int result;
        if (flags != 0)
        {
            if (context == 0)
                continue;
            result = hkString_strCmp(flags, context);
        }
        else
        {
            result = context ? -1 : 0;
        }
        if (result == 0)
            return container->items[index];
    }
    return 0;
}
}   // namespace ns_hknpPhysicsSceneData_getSystemByName

// @f4 0x141f93c30
namespace ns_hknpPhysicsSceneData_getBodyCinfo {
struct Entry
{
    uint8_t unk00[0x40];
    void* data;
};

struct Container
{
    uint8_t unk00[0x40];
    Entry* entries;
};

Container* hknpPhysicsSceneData_getBodySystem(void* self, int* index);

void* hknpPhysicsSceneData_getBodyCinfo(void* self, int index)
{
    Container* container = hknpPhysicsSceneData_getBodySystem(self, &index);
    if (container != 0)
    {
        long long idx = index;
        return (char*)container->entries + (idx * 3) * 32;
    }
    return 0;
}
}   // namespace ns_hknpPhysicsSceneData_getBodyCinfo

// @f4 0x141f93c70
namespace ns_hknpPhysicsSceneData_accessBodyCinfo {
// src: PC_PDB_2019 0x141f93c70

struct hknpBodyCinfo;

struct hknpBodyId
{
    unsigned int m_value;
};

class hknpPhysicsSceneData
{
public:
    const hknpBodyCinfo* getBodyCinfo(hknpBodyId bodyId) const;

    // Mutable access for the scene builder; the shape data itself is read-only
    // through the const accessor.
    hknpBodyCinfo* accessBodyCinfo(hknpBodyId bodyId);
};

hknpBodyCinfo* hknpPhysicsSceneData::accessBodyCinfo(hknpBodyId bodyId)
{
    return const_cast<hknpBodyCinfo*>(getBodyCinfo(bodyId));
}
}   // namespace ns_hknpPhysicsSceneData_accessBodyCinfo

// @f4 0x141f93c90
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpPhysicsSceneData_tryRemoveShape {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?tryRemoveShape@hknpPhysicsSceneData@@QEAAXPEBVhknpShape@@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Extensions/PhysicsSystem/hknpPhysicsSceneData.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
template<class T0> class hkBlockStream;
template<class T0, class T1, int V2, class T3> struct hkFreeListArray;
template<class T0> struct hkFreeListArrayElement;
template<class T0, class T1, int V2> class hkPtrAndInt;
template<class T0> struct hkSignal1;
struct hkAabb16;
class hkBlockStreamAllocator;
namespace hkBlockStreamBase {
	struct Block;
}
namespace hkBlockStreamBase {
	class Stream;
}
struct hkDiagonalizedMassProperties;
struct hkGeometry;
class hkLocalFrame;
class hkRefCountedProperties;
struct hkSignal;
struct hkSlot;
namespace hkcdGsk {
	struct Cache;
}
class hkcdVertex;
struct hknpAabbQuery;
class hknpBody;
struct hknpBodyCinfo;
struct hknpBodyId;
struct hknpBodyIdBaseDiscriminant;
class hknpBodyQuality;
struct hknpBodyQualityId;
struct hknpBodyQualityIdBaseDiscriminant;
class hknpBodyQualityLibrary;
class hknpBroadPhaseConfig;
struct hknpCdBody;
struct hknpCollisionDispatchType;
class hknpCollisionFilter;
struct hknpCollisionFlags;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryContext;
class hknpConstraint;
class hknpConstraintCinfo;
struct hknpConstraintIdDiscriminant;
struct hknpContactSolverType;
struct hknpImmediateConstraintIdDiscriminant;
class hknpMaterial;
struct hknpMaterialId;
struct hknpMaterialIdBaseDiscriminant;
class hknpMaterialLibrary;
class hknpMotion;
struct hknpMotionCinfo;
struct hknpMotionId;
struct hknpMotionIdBaseDiscriminant;
class hknpMotionProperties;
struct hknpMotionPropertiesId;
struct hknpMotionPropertiesIdBaseDiscriminant;
class hknpMotionPropertiesLibrary;
class hknpPhysicsSceneData;
class hknpPhysicsSystemData;
struct hknpPointQuery;
struct hknpQueryFilterData;
struct hknpRayCastQuery;
class hknpRefWorldCinfo;
class hknpShape;
struct hknpShapeCollector;
struct hknpShapeKeyMask;
struct hknpShapeQueryInfo;
class hknpShapeSignals;
class hknpShapeTagCodec;
struct hknpShapeType;
struct hknpSolverIdDiscriminant;
struct hknpSolverInfo;
class hknpSurfaceVelocity;
struct hknpWorldCinfo;
struct hkpConstraintAtom;
class hkpConstraintData;
struct hkpConstraintRuntime;
class hknpPhysicsSceneData : public hkReferencedObject
{
public:
	void tryRemoveShape(hknpShape const * shape);
	hkArray<hkRefPtr<hknpPhysicsSystemData>,hkContainerHeapAllocator> m_systemDatas;
	hknpRefWorldCinfo* m_worldCinfo;
};
class hknpPhysicsSystemData : public hkReferencedObject
{
public:
	hkArray<hknpMaterial,hkContainerHeapAllocator> m_materials;
	hkArray<hknpMotionProperties,hkContainerHeapAllocator> m_motionProperties;
	hkArray<hknpMotionCinfo,hkContainerHeapAllocator> m_motionCinfos;
	hkArray<hknpBodyCinfo,hkContainerHeapAllocator> m_bodyCinfos;
	hkArray<hknpConstraintCinfo,hkContainerHeapAllocator> m_constraintCinfos;
	hkArray<hkRefPtr<hkReferencedObject const >,hkContainerHeapAllocator> m_referencedObjects;
	hkStringPtr m_name;
};
struct hknpCollisionFlags : public hkFlags<void,int>
{
};
struct hkAabb16
{
	unsigned short m_min[3];
	unsigned short m_key;
	unsigned short m_max[3];
	unsigned short m_key1;
};
struct hknpBodyId : public hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>
{
	hknpBodyId() {}
	explicit hknpBodyId(int value) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(value) {}
	hknpBodyId(const hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(handle) {}
};
struct hknpBodyQualityId : public hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>
{
	hknpBodyQualityId() {}
	explicit hknpBodyQualityId(int value) : hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>(value) {}
	hknpBodyQualityId(const hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>& handle) : hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>(handle) {}
};
struct hknpMaterialId : public hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>
{
	hknpMaterialId() {}
	explicit hknpMaterialId(int value) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(value) {}
	hknpMaterialId(const hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>& handle) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(handle) {}
};
struct hknpMotionId : public hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>
{
	hknpMotionId() {}
	explicit hknpMotionId(int value) : hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(value) {}
	hknpMotionId(const hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(handle) {}
};
class hknpBody
{
public:
	enum SpuFlagsEnum {};
	hkTransformf m_transform;
	hknpCollisionFlags m_flags;
	unsigned int m_collisionFilterInfo;
	const hknpShape* m_shape;
	hkAabb16 m_aabb;
	hknpBodyId m_id;
	hknpBodyId m_nextAttachedBodyId;
	hknpMotionId m_motionId;
	unsigned int m_broadPhaseId;
	hknpMaterialId m_materialId;
	hknpBodyQualityId m_qualityId;
	unsigned char m_timAngle;
	unsigned short m_maxTimDistance;
	unsigned short m_maxContactDistance;
	unsigned int m_indexIntoActiveListOrDeactivatedIslandId;
	hkHalf m_radiusOfComCenteredBoundingSphere;
	hkFlags<hknpBody::SpuFlagsEnum,unsigned char> m_spuFlags;
	unsigned char m_shapeSizeDiv16;
	hkPackedUnitVector<4> m_motionToBodyRotation;
	unsigned __int64 m_userData;
};
struct hknpBodyCinfo
{
	const hknpShape* m_shape;
	hknpBodyId m_reservedBodyId;
	hknpMotionId m_motionId;
	hknpBodyQualityId m_qualityId;
	hknpMaterialId m_materialId;
	unsigned int m_collisionFilterInfo;
	hknpCollisionFlags m_flags;
	float m_collisionLookAheadDistance;
	hkStringPtr m_name;
	unsigned __int64 m_userData;
	hkVector4f m_position;
	hkQuaternionf m_orientation;
	hkFlags<hknpBody::SpuFlagsEnum,unsigned char> m_spuFlags;
	hkRefPtr<hkLocalFrame> m_localFrame;
};
struct hknpCollisionDispatchType
{
	enum Enum {};
};
class hknpShape : public hkReferencedObject
{
public:
	struct BuildSurfaceGeometryConfig;
	struct GetShapeKeysConfig;
	struct MassConfig;
	struct SdfContactPoint;
	struct SdfQuery;
	enum FlagsEnum {};
	hkFlags<hknpShape::FlagsEnum,unsigned short> m_flags;
	unsigned char m_numShapeKeyBits;
	hkEnum<hknpCollisionDispatchType::Enum,unsigned char> m_dispatchType;
	float m_convexRadius;
	unsigned __int64 m_userData;
	hkRefCountedProperties* m_properties;
	unsigned char pad_0028[0x8];
};
void hknpPhysicsSceneData::tryRemoveShape(hknpShape const * shape) throw()
{
    for (int i = m_systemDatas.getSize() - 1; i >= 0; i--)
    {
        const hknpPhysicsSystemData* sd = m_systemDatas[i];
        const hkArray<hknpBodyCinfo,hkContainerHeapAllocator>& bodyCinfos = sd->m_bodyCinfos;
        for (int j = bodyCinfos.getSize() - 1; j >= 0; j--)
        {
            if (bodyCinfos[j].m_shape == shape)
            {
                return;
            }
        }
    }
    for (int i = m_systemDatas.getSize() - 1; i >= 0; i--)
    {
        hknpPhysicsSystemData* sd = m_systemDatas[i];
        int idx = sd->m_referencedObjects.indexOf(hkRefPtr<hkReferencedObject const>(shape));
        if (idx >= 0)
        {
            sd->m_referencedObjects.removeAt(idx);
        }
    }
}
}   // namespace ns_hknpPhysicsSceneData_tryRemoveShape
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f93e60
namespace ns_hknpPhysicsSceneData_getBodySystem {
struct Segment {
    uint8_t unk00[0x48];
    int32_t length;
};

struct SegmentList {
    uint8_t unk00[0x10];
    Segment** segments;
    int32_t count;
};

Segment* hknpPhysicsSceneData_getBodySystem(SegmentList* list, int32_t* offset)
{
    int64_t count = list->count;
    int32_t target = *offset;
    int32_t base = 0;
    int64_t i = 0;
    if (count > 0) {
        Segment** entry = list->segments;
        do {
            Segment* segment = *entry;
            int32_t relative = target - base;
            int32_t length = segment->length;
            if (relative >= 0 && relative < length) {
                *offset = relative;
                return segment;
            }
            ++i;
            base += length;
            entry = entry + 1;
        } while (i < count);
    }
    return 0;
}
}   // namespace ns_hknpPhysicsSceneData_getBodySystem

// @f4 0x141f93f10
namespace ns_hkArrayUtil_destruct_hkRefPtr_hknpPhysicsSystemData {
// hkArrayUtil_destruct_hkRefPtr_hknpPhysicsSystemData: destroys a run of reference-counted object pointers from the last to the first, releasing each
// reference (the out-of-line copy of the SDK's hkArrayUtil::destruct for hkRefPtr elements).
// Written after the Havok 2014.1.0 SDK headers (hkArrayUtil, hkRefPtr, hkReferencedObject, hkBaseObject), whose
// HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkBaseObject.h
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;

class hkReferencedObject : public hkBaseObject
{
public:
    virtual const hkClass* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }

    void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            long* addr = reinterpret_cast<long*>(const_cast<uint32_t*>(&m_memSizeAndRefCount));
            uint32_t oldVal, newVal;
            do
            {
                oldVal = *addr;
                newVal = (oldVal & 0xFFFF0000) | (((oldVal & 0xFFFF) - 1) & 0xFFFF);
            } while (_InterlockedCompareExchange(addr, newVal, oldVal) != (long)oldVal);

            if ((newVal & 0xFFFF) == 0)
                deleteThisReferencedObject();
        }
    }

    uint32_t m_memSizeAndRefCount;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkRefPtr.h and .inl
template <class TYPE>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    TYPE* m_pntr;
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the class-type overload)
struct hkArrayUtil
{
    template <class T>
    static void hkArrayUtil_destruct_hkRefPtr_hknpPhysicsSystemData(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            static_cast<T*>(t)[i].~T();
    }
};

template void hkArrayUtil::hkArrayUtil_destruct_hkRefPtr_hknpPhysicsSystemData<hkRefPtr<hkReferencedObject> >(hkRefPtr<hkReferencedObject>* t, int n);
}   // namespace ns_hkArrayUtil_destruct_hkRefPtr_hknpPhysicsSystemData

// @f4 0x141f93ff0
namespace ns_hknpRefWorldCinfo_ctor_void {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

extern unsigned char hknpRefWorldCinfo_vftable[];
void hknpWorldCinfo_ctor_void(void*);

void* hknpRefWorldCinfo_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = hknpRefWorldCinfo_vftable;
    hknpWorldCinfo_ctor_void(&apArg1->m10);
    return apArg1;
}
}   // namespace ns_hknpRefWorldCinfo_ctor_void
