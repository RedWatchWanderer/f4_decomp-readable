// Functions of Havok/physics/physics/dynamics/body/hknpBody in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hkAabb16.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x1414dab00
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpBody_initialize {
// src: PC_PDB_2019 0x1414dab00
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

class hkLocalFrame;
class hkRefCountedProperties;
class hknpShape;
struct hknpBodyCinfo;
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyQualityIdBaseDiscriminant;
struct hknpMaterialIdBaseDiscriminant;
struct hknpMotionIdBaseDiscriminant;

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

struct hknpCollisionFlags : public hkFlags<void,int>
{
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
    enum SpuFlagsEnum { FORCE_NARROW_PHASE_PPU = 1 };
    void initialize(hknpBodyId id, hknpBodyCinfo const & cInfo);

    hkTransformf m_transform;   // 0x0
    hknpCollisionFlags m_flags;   // 0x40
    unsigned int m_collisionFilterInfo;   // 0x44
    const hknpShape* m_shape;   // 0x48
    hkAabb16 m_aabb;   // 0x50
    hknpBodyId m_id;   // 0x60
    hknpBodyId m_nextAttachedBodyId;   // 0x64
    hknpMotionId m_motionId;   // 0x68
    unsigned int m_broadPhaseId;   // 0x6c
    hknpMaterialId m_materialId;   // 0x70
    hknpBodyQualityId m_qualityId;   // 0x72
    unsigned char m_timAngle;   // 0x73
    unsigned short m_maxTimDistance;   // 0x74
    unsigned short m_maxContactDistance;   // 0x76
    unsigned int m_indexIntoActiveListOrDeactivatedIslandId;   // 0x78
    hkHalf m_radiusOfComCenteredBoundingSphere;   // 0x7c
    hkFlags<hknpBody::SpuFlagsEnum,unsigned char> m_spuFlags;   // 0x7e
    unsigned char m_shapeSizeDiv16;   // 0x7f
    hkPackedUnitVector<4> m_motionToBodyRotation;   // 0x80
    unsigned __int64 m_userData;   // 0x88
};

struct hknpCollisionDispatchType
{
    enum Enum {};
};

struct hknpShapeType
{
    enum Enum {};
};

class hknpShape : public hkReferencedObject
{
public:
    enum FlagsEnum {};
    // Virtual methods through calcSize.
    virtual ~hknpShape();   // slot 0 (+0x0)
    virtual hknpShapeType::Enum getType() const;   // slot 4 (+0x20)
    virtual int calcSize() const;   // slot 5 (+0x28)
    hkFlags<hknpShape::FlagsEnum,unsigned short> m_flags;   // 0x10
    unsigned char m_numShapeKeyBits;   // 0x12
    hkEnum<hknpCollisionDispatchType::Enum,unsigned char> m_dispatchType;   // 0x13
    float m_convexRadius;   // 0x14
    unsigned __int64 m_userData;   // 0x18
    hkRefCountedProperties* m_properties;   // 0x20
    unsigned char pad_0028[0x8];
};

struct hknpBodyCinfo
{
    const hknpShape* m_shape;   // 0x0
    hknpBodyId m_reservedBodyId;   // 0x8
    hknpMotionId m_motionId;   // 0xc
    hknpBodyQualityId m_qualityId;   // 0x10
    hknpMaterialId m_materialId;   // 0x12
    unsigned int m_collisionFilterInfo;   // 0x14
    hknpCollisionFlags m_flags;   // 0x18
    float m_collisionLookAheadDistance;   // 0x1c
    hkStringPtr m_name;   // 0x20
    unsigned __int64 m_userData;   // 0x28
    hkVector4f m_position;   // 0x30
    hkQuaternionf m_orientation;   // 0x40
    hkFlags<hknpBody::SpuFlagsEnum,unsigned char> m_spuFlags;   // 0x50
    hkRefPtr<hkLocalFrame> m_localFrame;   // 0x58
};

static_assert(sizeof(hknpShape) == 0x30, "hknpShape layout");
static_assert(sizeof(hknpBody) == 0x90, "hknpBody layout");
static_assert(sizeof(hknpBodyCinfo) == 0x60, "hknpBodyCinfo layout");

// src: PC_PDB_2019 hknpBody::s_isShapeReferenceCountingEnabled
extern "C" bool hknpBody_s_isShapeReferenceCountingEnabled;

void hknpBody::initialize(hknpBodyId id, const hknpBodyCinfo& cInfo)
{
    // src: Havok 2014.1.0 hkString.inl, hkAabb16.inl (setEmpty)
    hkString::memClear16(this, sizeof(*this) / 16);
    m_aabb.m_min[0] = m_aabb.m_min[1] = m_aabb.m_min[2] = 0xffff;
    m_aabb.m_max[0] = m_aabb.m_max[1] = m_aabb.m_max[2] = 0;
    m_aabb.m_key = m_aabb.m_key1 = 0;
    m_motionId = hknpMotionId::invalid();
    m_nextAttachedBodyId = hknpBodyId::invalid();
    m_broadPhaseId = 0xffffffff;
    m_indexIntoActiveListOrDeactivatedIslandId = 0x7fffffff;
    m_radiusOfComCenteredBoundingSphere.setOne();
    m_id = id;

    // src: Havok 2014.1.0 hkTransformf.inl, hkMatrix3f.inl, hkSseVector4.inl
    hkTransformf transform;
    transform.set(cInfo.m_orientation, cInfo.m_position);

    // Q14: Stage the four columns together to preserve the body-specific W components.
    hkVector4f x, y, z;
    transform.getRotation().getCols(x, y, z);
    hkVector4f position = transform.getTranslation();
    x.setW(m_transform.getColumn(0));
    y.setW(m_transform.getColumn(1));
    z.setW(m_transform.getColumn(2));
    position.setW(m_transform.getTranslation());
    m_transform.getRotation().setCols(x, y, z);
    m_transform.setTranslation(position);
    m_transform.getTranslation()(3) = cInfo.m_collisionLookAheadDistance;

    m_spuFlags = cInfo.m_spuFlags;
    const hknpShape* oldShape = m_shape;
    const hknpShape* shape = cInfo.m_shape;
    m_shape = shape;
    if (shape)
    {
        if (hknpBody_s_isShapeReferenceCountingEnabled)
            shape->addReference();
        const int size = shape->calcSize();
        m_shapeSizeDiv16 = static_cast<unsigned char>(size >> 4);
        if (size > 0x800 || shape->m_flags.anyIsSet(0x400))
            m_spuFlags.orWith(FORCE_NARROW_PHASE_PPU);
    }
    else
    {
        m_shapeSizeDiv16 = 0;
    }
    if (oldShape && hknpBody_s_isShapeReferenceCountingEnabled)
        oldShape->removeReference();

    m_materialId = cInfo.m_materialId;
    m_qualityId = cInfo.m_qualityId;
    m_collisionFilterInfo = cInfo.m_collisionFilterInfo;
    m_flags.setAll(cInfo.m_flags.get() & ~0xf);
    m_flags.orWith(0x400);
    m_userData = cInfo.m_userData;
}
}   // namespace ns_hknpBody_initialize
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1414dad20
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpBody_setBodyToMotionTranslation {
// permuter: matched under flags: /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hknpBody::setBodyToMotionTranslation (0x1414dad20, 31 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ?setBodyToMotionTranslation@hknpBody@@QEAAXAEBVhkVector4f@@@Z
// signature:  public: void __cdecl hknpBody::setBodyToMotionTranslation(class hkVector4f const &)
// params:     hkVector4f const & offset
// locals:     (none)  (names only: the PDB facts carry no local types)
// inlined:    (none recorded)
// lines:      9 statement groups from the dev PDB line table (1.10.155 rva 0x14dad10, identical)
//   +0x00..+0x00 hknpbody.cpp:46  0 ins
//   +0x00..+0x02 hknpbody.cpp:48  1 ins
//   +0x03..+0x05 hknpbody.cpp:49  1 ins
//   +0x06..+0x0a hknpbody.cpp:48  1 ins
//   +0x0b..+0x0e hknpbody.cpp:49  1 ins
//   +0x0f..+0x13 hknpbody.cpp:50  1 ins
//   +0x14..+0x18 hknpbody.cpp:49  1 ins
//   +0x19..+0x1d hknpbody.cpp:50  1 ins
//   +0x1e..+0x1e hknpbody.cpp:51  1 ins
//   statement order: 46 48 49 48 49 50 49 50 51
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: hkContainerHeapAllocator_s_alloc). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hknpBody.obj  (module hknpBody.obj, compiler 17.0.61030.0, build_diff identical, tier high)
// source:     Havok/Physics/Physics/Dynamics/Body/hknpBody.cpp
// flags:      -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_PHYSICS_BUILD HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION HK_DISABLE_OLD_VECTOR4_INTERFACE _UNICODE UNICODE
// class hdr:  havok/source/physics/physics/dynamics/body/hknpbody.h:33
// types:      14 defined here, 1 forward-declared, 3 enums
// enums:      hknpBody::SpuFlagsEnum, hknpCollisionDispatchType::Enum, hknpShape::FlagsEnum (no class record: taken as enums, 4 bytes; enumerators not in the facts)
// Every field below is at its PDB offset; the checks at the end generate no code.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

struct hkAabb16;
class hkRefCountedProperties;
class hknpBody;
struct hknpBodyId;
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyQualityId;
struct hknpBodyQualityIdBaseDiscriminant;
struct hknpCollisionDispatchType;
struct hknpCollisionFlags;
struct hknpMaterialId;
struct hknpMaterialIdBaseDiscriminant;
struct hknpMotionId;
struct hknpMotionIdBaseDiscriminant;
class hknpShape;
// havok/source/common/base/types/geometry/aabb16/hkaabb16.h:19  (size 0x10)
struct hkAabb16
{
    unsigned short m_min[3];   // 0x0
    unsigned short m_key;   // 0x6
    unsigned short m_max[3];   // 0x8
    unsigned short m_key1;   // 0xe
};
// havok/source/physics/physics/dynamics/body/hknpbodyid.h:18  (size 0x4)
struct hknpBodyId : public hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>
{
    hknpBodyId() {}
    explicit hknpBodyId(int value) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(value) {}
    hknpBodyId(const hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(handle) {}
};
// havok/source/physics/physics/dynamics/body/hknpbodyqualityid.h:18  (size 0x1)
struct hknpBodyQualityId : public hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>
{
    hknpBodyQualityId() {}
    explicit hknpBodyQualityId(int value) : hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>(value) {}
    hknpBodyQualityId(const hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>& handle) : hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>(handle) {}
};
// havok/source/physics/physics/collide/hknpcollisionflags.h:20  (size 0x4)
struct hknpCollisionFlags : public hkFlags<void,int>
{
};
// havok/source/physics/physics/dynamics/material/hknpmaterialid.h:18  (size 0x2)
struct hknpMaterialId : public hkHandle<uint16_t,65535,hknpMaterialIdBaseDiscriminant>
{
    hknpMaterialId() {}
    explicit hknpMaterialId(int value) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(value) {}
    hknpMaterialId(const hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>& handle) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(handle) {}
};
// havok/source/physics/physics/dynamics/motion/hknpmotionid.h:18  (size 0x4)
struct hknpMotionId : public hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>
{
    hknpMotionId() {}
    explicit hknpMotionId(int value) : hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(value) {}
    hknpMotionId(const hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(handle) {}
};
// havok/source/physics/physics/dynamics/body/hknpbody.h:33  (size 0x90)
class hknpBody
{
public:
    enum SpuFlagsEnum {};   // enumerators are not in the PDB facts
   // the target
    hkTransformf m_transform;   // 0x0
    hknpCollisionFlags m_flags;   // 0x40
    unsigned int m_collisionFilterInfo;   // 0x44
    const hknpShape* m_shape;   // 0x48
    hkAabb16 m_aabb;   // 0x50
    hknpBodyId m_id;   // 0x60
    hknpBodyId m_nextAttachedBodyId;   // 0x64
    hknpMotionId m_motionId;   // 0x68
    unsigned int m_broadPhaseId;   // 0x6c
    hknpMaterialId m_materialId;   // 0x70
    hknpBodyQualityId m_qualityId;   // 0x72
    unsigned char m_timAngle;   // 0x73
    unsigned short m_maxTimDistance;   // 0x74
    unsigned short m_maxContactDistance;   // 0x76
    unsigned int m_indexIntoActiveListOrDeactivatedIslandId;   // 0x78
    hkHalf m_radiusOfComCenteredBoundingSphere;   // 0x7c
    hkFlags<hknpBody::SpuFlagsEnum,unsigned char> m_spuFlags;   // 0x7e
    unsigned char m_shapeSizeDiv16;   // 0x7f
    hkPackedUnitVector<4> m_motionToBodyRotation;   // 0x80
    unsigned __int64 m_userData;   // 0x88
};
// havok/source/physics/physics/collide/shape/hknpshapetype.h:62  (size 0x1)
struct hknpCollisionDispatchType
{
    enum Enum {};   // enumerators are not in the PDB facts
};
// havok/source/physics/physics/collide/shape/hknpshape.h:45  (size 0x30)
class hknpShape : public hkReferencedObject
{
public:
    enum FlagsEnum {};   // enumerators are not in the PDB facts
    hkFlags<hknpShape::FlagsEnum,uint16_t> m_flags;   // 0x10
    unsigned char m_numShapeKeyBits;   // 0x12
    hkEnum<hknpCollisionDispatchType::Enum,unsigned char> m_dispatchType;   // 0x13
    float m_convexRadius;   // 0x14
    unsigned __int64 m_userData;   // 0x18
    hkRefCountedProperties* m_properties;   // 0x20
    unsigned char pad_0028[0x8];
};
// havok/source/common/base/types/properties/hkrefcountedproperties.h:19  (size 0x10)
class hkRefCountedProperties
{
public:
    struct Entry;
    hkArray<hkRefCountedProperties::Entry,hkContainerHeapAllocator> m_entries;   // 0x0
};
// havok/source/physics/physics/dynamics/body/hknpbodyid.h:17  (size 0x1)
struct hknpBodyIdBaseDiscriminant
{
};
// havok/source/physics/physics/dynamics/motion/hknpmotionid.h:17  (size 0x1)
struct hknpMotionIdBaseDiscriminant
{
};
// havok/source/physics/physics/dynamics/material/hknpmaterialid.h:17  (size 0x1)
struct hknpMaterialIdBaseDiscriminant
{
};
// havok/source/physics/physics/dynamics/body/hknpbodyqualityid.h:17  (size 0x1)
struct hknpBodyQualityIdBaseDiscriminant
{
};

void setBodyToMotionTranslation(hknpBody* __restrict self, hkVector4f const & offset)
{
    hkRotationf& r = self->m_transform.getRotation();
    hkVector4f o = offset;
    o.getComponent<0>().store<1>(r.getColumn<0>().getComponentAddress<3>());
    o.getComponent<1>().store<1>(r.getColumn<1>().getComponentAddress<3>());
    o.getComponent<2>().store<1>(r.getColumn<2>().getComponentAddress<3>());
}
}   // namespace ns_hknpBody_setBodyToMotionTranslation
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1414dafa0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hknpBody_updateComCenteredBoundingRadius {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?updateComCenteredBoundingRadius@hknpBody@@QEAAXAEBVhknpMotion@@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Dynamics/Body/hknpBody.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
template<class T0> class hkBlockStream;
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
class hkRefCountedProperties;
namespace hkcdGsk {
	struct Cache;
}
class hkcdVertex;
struct hknpAabbQuery;
class hknpBody;
struct hknpBodyId;
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyQualityId;
struct hknpBodyQualityIdBaseDiscriminant;
struct hknpCdBody;
struct hknpCollisionDispatchType;
struct hknpCollisionFlags;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryContext;
struct hknpMaterialId;
struct hknpMaterialIdBaseDiscriminant;
class hknpMotion;
struct hknpMotionId;
struct hknpMotionIdBaseDiscriminant;
struct hknpMotionPropertiesId;
struct hknpMotionPropertiesIdBaseDiscriminant;
struct hknpPointQuery;
struct hknpQueryFilterData;
struct hknpRayCastQuery;
class hknpShape;
struct hknpShapeCollector;
struct hknpShapeKeyMask;
struct hknpShapeQueryInfo;
class hknpShapeSignals;
struct hknpShapeType;
struct hknpSolverIdDiscriminant;
struct hknpSolverInfo;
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
struct hknpCollisionFlags : public hkFlags<void,int>
{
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
	void updateComCenteredBoundingRadius(hknpMotion const & motion);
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
namespace hkBlockStreamBase {
	class Stream
	{
	public:
		hkBlockStreamAllocator* m_allocator;
		int m_numTotalElements;
		hkBlockStreamBase::Stream* m_blockStreamPpu;
		hkBool m_partiallyFreed;
		hkBool m_zeroNewBlocks;
		hkBool m_isLocked;
		hkBool m_spuWronglySentConsumedBlockStreamBack;
		hkInplaceArrayAligned16<hkBlockStreamBase::Block *,24,hkContainerHeapAllocator> m_blocks;
	};
}
template<class T0> class hkBlockStream : public hkBlockStreamBase::Stream
{
public:
	class Writer;
};
struct hknpCollisionDispatchType
{
	enum Enum {};
};
struct hknpShapeType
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
	virtual ~hknpShape();
	virtual hknpShapeType::Enum getType() const;
	virtual int calcSize() const;
	virtual void calcAabb(hkTransformf const & transform, hkAabb & aabbOut) const;
	virtual hknpShapeSignals * getMutationSignals();
	virtual int getNumberOfSupportVertices() const;
	virtual hkcdVertex const * getSupportVertices(hkcdVertex * vertexBuffer, int bufferSize) const;
	virtual void getSupportingVertex(hkVector4f const & direction, hkcdVertex * vertexBufferOut) const;
	virtual void convertVertexIdsToVertices(unsigned char const * ids, int numIds, hkcdVertex * verticesOut) const;
	virtual int getNumberOfFaces() const;
	virtual void getFaceInfo(int faceId, hkVector4f & planeOut, int & minAngleOut) const;
	virtual int getFaceVertices(int faceId, hkVector4f & planeOut, hkcdVertex * const vertexBufferOut) const;
	virtual int getSupportingFace(hkVector4f const & direction, hkVector4f const & surfacePoint, hkcdGsk::Cache const * gskCache, bool useB, unsigned int prevFaceId, hkVector4f & planeOut, int & minAngleOut) const;
	virtual float calcMinAngleBetweenFaces() const;
	virtual void getSignedDistances(hknpShape::SdfQuery const & query, hknpShape::SdfContactPoint * contactsOut) const;
	virtual int getSignedDistanceContacts(hknpCdBody const & queryBody, float maxDistance, int vertexIdOffset, hkBlockStream<hknpShape::SdfContactPoint>::Writer & contactPointsOut) const;
	virtual hknpShapeKeyMask * createShapeKeyMask() const;
	virtual int getShapeKeys(unsigned int * shapeKeysOut, int capacity, unsigned int previousKey, hknpShape::GetShapeKeysConfig const & config) const;
	virtual int getLeafShapes(unsigned int const * keys, int numKeys, hknpShapeCollector * collector) const;
	virtual void castRayImpl(hknpCollisionQueryContext * queryContext, hknpRayCastQuery const & query, hknpQueryFilterData const & targetShapeFilterData, hknpShapeQueryInfo const & targetShapeInfo, hknpCollisionQueryCollector * collector) const;
	virtual void queryPointImpl(hknpCollisionQueryContext * queryContext, hknpPointQuery const & query, hknpQueryFilterData const & targetShapeFilterData, hknpShapeQueryInfo const & targetShapeInfo, hknpCollisionQueryCollector * collector) const;
	virtual void queryAabbImpl(hknpCollisionQueryContext * queryContext, hknpAabbQuery const & query, hknpShapeQueryInfo const & queryShapeInfo, hknpQueryFilterData const & targetShapeFilterData, hknpShapeQueryInfo const & targetShapeInfo, hknpCollisionQueryCollector * collector, hkAabb * nmpInOut) const;
	virtual void queryAabbImpl(hknpCollisionQueryContext * queryContext, hknpAabbQuery const & query, hknpShapeQueryInfo const & queryShapeInfo, hknpQueryFilterData const & targetShapeFilterData, hknpShapeQueryInfo const & targetShapeInfo, hkArray<unsigned int,hkContainerHeapAllocator> * hits, hkAabb * nmpInOut) const;
	virtual int selectLevelOfDetail(hknpSolverInfo const & si, hknpCdBody const & partner, int previousLevelOfDetail) const;
	virtual void buildMassProperties(hknpShape::MassConfig const & massConfig, hkDiagonalizedMassProperties & massPropertiesOut) const;
	virtual hkResult buildSurfaceGeometry(hknpShape::BuildSurfaceGeometryConfig const & config, hkGeometry * geometryOut) const;
	virtual void checkConsistency() const;
	hkFlags<hknpShape::FlagsEnum,unsigned short> m_flags;
	unsigned char m_numShapeKeyBits;
	hkEnum<hknpCollisionDispatchType::Enum,unsigned char> m_dispatchType;
	float m_convexRadius;
	unsigned __int64 m_userData;
	hkRefCountedProperties* m_properties;
	unsigned char pad_0028[0x8];
};
struct hknpBodyIdBaseDiscriminant
{
};
struct hknpMotionIdBaseDiscriminant
{
};
struct hknpMaterialIdBaseDiscriminant
{
};
struct hknpBodyQualityIdBaseDiscriminant
{
};
struct hknpMotionPropertiesId : public hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>
{
	hknpMotionPropertiesId() {}
	explicit hknpMotionPropertiesId(int value) : hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>(value) {}
	hknpMotionPropertiesId(const hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>& handle) : hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>(handle) {}
};
class hknpMotion
{
public:
	hkVector4f m_centerOfMassAndMassFactor;
	hkQuaternionf m_orientation;
	hkHalf m_inverseInertia[4];
	hknpBodyId m_firstAttachedBodyId;
	hkHandle<unsigned int,2147483647,hknpSolverIdDiscriminant> m_solverId;
	hkHalf m_linearVelocityCage[3];
	hkHalf m_integrationFactor;
	hknpMotionPropertiesId m_motionPropertiesId;
	hkHalf m_maxLinearAccelerationDistancePerStep;
	hkHalf m_maxRotationToPreventTunneling;
	unsigned char m_cellIndex;
	unsigned char m_spaceSplitterWeight;
	hkVector4f m_linearVelocity;
	hkVector4f m_angularVelocity;
	hkVector4f m_previousStepLinearVelocity;
	hkVector4f m_previousStepAngularVelocity;
};
struct hknpMotionPropertiesIdBaseDiscriminant
{
};
extern const hkTransformf g_vectorfConstants_29_m128_f32_0;
void hknpBody::updateComCenteredBoundingRadius(hknpMotion const & motion)
{
	hkAabb aabb;
	m_shape->calcAabb(g_vectorfConstants_29_m128_f32_0, aabb);
	hkVector4f com;
	com._setTransformedInversePos(m_transform, motion.m_centerOfMassAndMassFactor);
	hkVector4f d0;
	d0.setSub(aabb.m_max, com);
	hkVector4f d1;
	d1.setSub(aabb.m_min, com);
	d1.setAbs(d1);
	d0.setAbs(d0);
	d1.setMax(d1, d0);
	hkSimdFloat32 l = d1.length<3>();
	l.store<1>(&m_radiusOfComCenteredBoundingSphere);
}
}   // namespace ns_hknpBody_updateComCenteredBoundingRadius
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1414db330
namespace ns_hkRefPtr_hkLocalFrame_operator_assign_hknpBody {
struct Object;

struct Object
{
    void* m0; // +0x0
};

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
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

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void hkRefPtr_hkLocalFrame_operator_assign_hknpBody(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        HkAddReference(apArg2);
    }
    if (apArg1->m0 != 0)
    {
        HkRemoveReference(apArg1->m0);
    }
    apArg1->m0 = apArg2;
}
}   // namespace ns_hkRefPtr_hkLocalFrame_operator_assign_hknpBody

// @f4 0x1414db3c0
namespace ns_hkQTransformf_setInverse_hknpBody {
// src: PC_PDB_2019 0x1414db3c0

extern const __m128 g_vectorfConstants_18_m128_f32_0;

class hkSimdFloat32
{
public:
    __m128 m_quad;
    __forceinline hkSimdFloat32() {}
    __forceinline hkSimdFloat32(__m128 q) : m_quad(q) {}
    __forceinline hkSimdFloat32 operator*(const hkSimdFloat32& o) const {
        return _mm_mul_ps(m_quad, o.m_quad);
    }
    __forceinline hkSimdFloat32 operator-(const hkSimdFloat32& o) const {
        return _mm_sub_ps(m_quad, o.m_quad);
    }
};

class hkQuaternionf;

class hkVector4f
{
public:
    __m128 m_quad;

    __forceinline hkVector4f() {}
    __forceinline hkVector4f(__m128 q) : m_quad(q) {}

    __forceinline void setMul(const hkVector4f& a, const hkSimdFloat32& r) {
        m_quad = _mm_mul_ps(a.m_quad, r.m_quad);
    }
    __forceinline void addMul(const hkVector4f& a, const hkSimdFloat32& r) {
        m_quad = _mm_add_ps(m_quad, _mm_mul_ps(r.m_quad, a.m_quad));
    }
    __forceinline void addMul(const hkSimdFloat32& r, const hkVector4f& a) {
        m_quad = _mm_add_ps(m_quad, _mm_mul_ps(a.m_quad, r.m_quad));
    }
    __forceinline hkSimdFloat32 dot3(const hkVector4f& b) const
    {
        __m128 p = _mm_mul_ps(m_quad, b.m_quad);
        __m128 y = _mm_shuffle_ps(p, p, 0x55);
        __m128 x = _mm_shuffle_ps(p, p, 0x00);
        __m128 z = _mm_shuffle_ps(p, p, 0xaa);
        __m128 xy = _mm_add_ps(y, x);
        return _mm_add_ps(xy, z);
    }
    __forceinline void setCross(const hkVector4f& a, const hkVector4f& b)
    {
        __m128 a_shuf = _mm_shuffle_ps(a.m_quad, a.m_quad, 0xc9);
        __m128 b_shuf = _mm_shuffle_ps(b.m_quad, b.m_quad, 0xc9);
        __m128 p1 = _mm_mul_ps(b_shuf, a.m_quad);
        __m128 p2 = _mm_mul_ps(a_shuf, b.m_quad);
        __m128 diff = _mm_sub_ps(p1, p2);
        m_quad = _mm_shuffle_ps(diff, diff, 0xc9);
    }
    __forceinline void setAdd(const hkVector4f& a, const hkVector4f& b) {
        m_quad = _mm_add_ps(a.m_quad, b.m_quad);
    }
    __forceinline void _setRotatedDir(const hkQuaternionf& quat, const hkVector4f& direction);
};

class hkQuaternionf
{
public:
    hkVector4f m_vec;

    __forceinline const hkVector4f& getImag() const { return m_vec; }
    __forceinline hkSimdFloat32 getRealPart() const {
        return _mm_shuffle_ps(m_vec.m_quad, m_vec.m_quad, 0xff);
    }
    __forceinline void setInverse(const hkQuaternionf& q, __m128i sign) {
        m_vec.m_quad = _mm_xor_ps(_mm_castsi128_ps(_mm_shuffle_epi32(sign, 0x40)), q.m_vec.m_quad);
    }
};

__forceinline void hkVector4f::_setRotatedDir(const hkQuaternionf& quat, const hkVector4f& direction)
{
    const hkVector4f& u = quat.getImag();
    const hkSimdFloat32 s = quat.getRealPart();

    hkVector4f result;
    result.setMul(direction, s * s - g_vectorfConstants_18_m128_f32_0);
    result.addMul(u, u.dot3(direction));

    hkVector4f cross;
    cross.setCross(u, direction);
    result.addMul(cross, s);

    setAdd(result, result);
}

class hkQTransformf
{
public:
    hkQuaternionf m_rotation;    // 0x00 (16 bytes)
    hkVector4f m_translation;    // 0x10 (16 bytes)
    void _setInverse(const hkQTransformf& qt);
};

void hkQTransformf::_setInverse(const hkQTransformf& qt)
{
    __m128i sign = _mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1);

    m_rotation.setInverse(qt.m_rotation, sign);

    hkVector4f t;
    t._setRotatedDir(m_rotation, qt.m_translation);
    m_translation.m_quad = _mm_xor_ps(t.m_quad, _mm_castsi128_ps(_mm_shuffle_epi32(sign, 0)));
}
}   // namespace ns_hkQTransformf_setInverse_hknpBody

// @f4 0x1414db550
namespace ns_hkQTransformf_set {
// hkTransformf: 3x4 rotation matrix (48 B) followed by a 16-byte translation vector.
struct hkTransformf {
    float rotation[12];   // +0x00 .. +0x2f
    __m128 translation;   // +0x30
};

// hkQTransformf: quaternion at +0, translation at +0x10.
struct hkQTransformf {
    __m128 m_rotation;    // +0x00
    __m128 m_translation; // +0x10
};

extern void hkQuaternionf_set(hkQTransformf* self, const hkTransformf* otherTransform);

// src: PC_PDB_2019 0x1414db550
void hkQTransformf_set(hkQTransformf* self, const hkTransformf* otherTransform)
{
    hkQuaternionf_set(self, otherTransform);
    self->m_translation = otherTransform->translation;
}
}   // namespace ns_hkQTransformf_set

// @f4 0x1414db580
namespace ns_hkTransformf_set {
struct Vec4 {
    float x;
    float y;
    float z;
    float w;
};

struct Object {
    uint8_t unk00[0x30];
    Vec4 unk30;
};

void hkRotationf_set(Object* self);

void hkTransformf_set(Object* self, void* unused, const Vec4* value)
{
    hkRotationf_set(self);
    __m128 v = *(__m128*)value;
    *(__m128*)&self->unk30 = v;
}
}   // namespace ns_hkTransformf_set
