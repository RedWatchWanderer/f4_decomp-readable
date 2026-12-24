// Functions of Havok/physics/physics/dynamics/body/hknpBody in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>

// @f4 0x1414db1e0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpBodyCinfo_ctor_void {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ??0hknpBodyCinfo@@QEAA@XZ
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Dynamics/Body/hknpBody.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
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
class hkLocalFrame;
class hkRefCountedProperties;
namespace hkcdGsk {
	struct Cache;
}
class hkcdVertex;
struct hknpAabbQuery;
class hknpBody;
struct hknpBodyCinfo;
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
struct hknpMotionId;
struct hknpMotionIdBaseDiscriminant;
struct hknpPointQuery;
struct hknpQueryFilterData;
struct hknpRayCastQuery;
class hknpShape;
struct hknpShapeCollector;
struct hknpShapeKeyMask;
struct hknpShapeQueryInfo;
class hknpShapeSignals;
struct hknpShapeType;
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
	hknpBodyCinfo();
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
struct hknpBodyIdBaseDiscriminant
{
};
struct hknpMotionIdBaseDiscriminant
{
};
struct hknpBodyQualityIdBaseDiscriminant
{
};
struct hknpMaterialIdBaseDiscriminant
{
};
class hkLocalFrame : public hkReferencedObject
{
public:
};
hknpBodyCinfo::hknpBodyCinfo()
{
	m_shape = 0;
	m_reservedBodyId = hknpBodyId::invalid();
	m_motionId = hknpMotionId::invalid();
	m_qualityId = hknpBodyQualityId::invalid();
	m_materialId = hknpMaterialId(0);
	m_collisionFilterInfo = 0;
	m_flags.clear();
	m_spuFlags.clear();
	m_collisionLookAheadDistance = 0.0f;
	m_userData = 0;
	m_position.setZero();
	m_orientation.setIdentity();
	m_localFrame = 0;
}
}   // namespace ns_hknpBodyCinfo_ctor_void
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
