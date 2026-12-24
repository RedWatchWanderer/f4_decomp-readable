// Functions of Havok/physics/internal/dynamics/solver/contact/stream/hknpStreamContactSolver in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1416b2d90
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpStreamContactJacobianUtil_scaleAngularPart {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hknpStreamContactJacobianUtil::scaleAngularPart (0x1416b2d90, 206 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ?scaleAngularPart@hknpStreamContactJacobianUtil@@SAXPEAUhknpStreamContactJacobian@@UhknpBodyId@@MM@Z
// signature:  public: static void __cdecl hknpStreamContactJacobianUtil::scaleAngularPart(struct hknpStreamContactJacobian *,struct hknpBodyId,float,float)
// params:     hknpStreamContactJacobian * jh, hknpBodyId bodyId, float effMassFactor, float frictionFactor
// locals:     ff, emfVector, bodyIndex, emf, ffVector, jf  (names only: the PDB facts carry no local types)
// inlined:    load, operator==, mul, getJacFriction
//   inlined callee candidates (same object file, by name): hkEnum<enum hknpManifoldBase::ManifoldType,unsigned char>::operator==
// lines:      20 statement groups from the dev PDB line table (1.10.155 rva 0x16b2d80, identical)
//   +0x00..+0x03 hknpstreamcontactjacobianutil.h:461  1 ins  INLINED from hknpstreamcontactjacobianutil.h
//   +0x04..+0x08 hknpstreamcontactjacobianutil.h:465  2 ins  INLINED from hknpstreamcontactjacobianutil.h
//   +0x09..+0x2e hknpstreamcontactjacobianutil.h:471  8 ins  INLINED from hknpstreamcontactjacobianutil.h
//   +0x2f..+0x32 hknpstreamcontactjacobianutil.h:468  1 ins  INLINED from hknpstreamcontactjacobianutil.h
//   +0x33..+0x36 hknpstreamcontactjacobianutil.h:471  2 ins  INLINED from hknpstreamcontactjacobianutil.h
//   +0x37..+0x4f hknpstreamcontactjacobianutil.h:465  6 ins  INLINED from hknpstreamcontactjacobianutil.h
//   +0x50..+0x52 hknpstreamcontactjacobianutil.h:473  1 ins  INLINED from hknpstreamcontactjacobianutil.h
//   +0x53..+0x56 hknpstreamcontactjacobianutil.h:471  1 ins  INLINED from hknpstreamcontactjacobianutil.h
//   +0x57..+0x5d hknpstreamcontactjacobianutil.h:473  2 ins  INLINED from hknpstreamcontactjacobianutil.h
//   +0x5e..+0x62 hknpstreamcontactjacobianutil.h:471  2 ins  INLINED from hknpstreamcontactjacobianutil.h
//   +0x63..+0x80 hknpstreamcontactjacobianutil.h:479  5 ins  INLINED from hknpstreamcontactjacobianutil.h
//   +0x81..+0x84 hknpstreamcontactjacobianutil.h:477  1 ins  INLINED from hknpstreamcontactjacobianutil.h
//   +0x85..+0x86 hknpstreamcontactjacobianutil.h:479  1 ins  INLINED from hknpstreamcontactjacobianutil.h
//   +0x87..+0x8f hknpstreamcontactjacobianutil.h:481  3 ins  INLINED from hknpstreamcontactjacobianutil.h
//   +0x90..+0x93 hknpstreamcontactjacobianutil.h:482  1 ins  INLINED from hknpstreamcontactjacobianutil.h
//   +0x94..+0x96 hknpstreamcontactjacobianutil.h:481  1 ins  INLINED from hknpstreamcontactjacobianutil.h
//   +0x97..+0xa4 hknpstreamcontactjacobianutil.h:482  4 ins  INLINED from hknpstreamcontactjacobianutil.h
//   +0xa5..+0xb6 hknpstreamcontactjacobianutil.h:483  5 ins  INLINED from hknpstreamcontactjacobianutil.h
//   +0xb7..+0xc8 hknpstreamcontactjacobianutil.h:484  5 ins  INLINED from hknpstreamcontactjacobianutil.h
//   +0xc9..+0xcd hknpstreamcontactjacobianutil.h:486  2 ins  INLINED from hknpstreamcontactjacobianutil.h
//   statement order: 461 465 471 468 471 465 473 471 473 471 479 477 479 481 482 481 482 483 484 486
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: hkContainerHeapAllocator_s_alloc). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hknpStreamContactSolver.obj  (module hknpStreamContactSolver.obj, compiler 17.0.61219.0, build_diff identical, tier high)
// source:     Havok/Physics/Internal/Dynamics/Solver/Contact/Stream/hknpStreamContactSolver.cpp
// flags:      -Zi -W4 -WX -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Internal/hknpInternal.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_PHYSICS_BUILD HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_OLD_VECTOR4_INTERFACE HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION _UNICODE UNICODE
// class hdr:  havok/source/physics/internal/dynamics/solver/contact/stream/hknpstreamcontactsolvertypes.h:204
// types:      14 defined here, 2 forward-declared, 3 enums; UNRESOLVED: hknpCollisionCache::<unnamed-type-m_scratch> (anonymous or compiler-generated type); hknpManifoldCollisionCache::<unnamed-type-m_scratch2> (anonymous or compiler-generated type)
// enums:      hknpBodyQuality::FlagsEnum, hknpCollisionCacheType::Enum, hknpManifoldSolverInfo::FlagsEnum (no class record: taken as enums, 4 bytes; enumerators not in the facts)
// Every field below is at its PDB offset; the checks at the end generate no code.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

namespace hkBlockStreamBase {
    struct Block;
}
struct hkPackedUnitVector8;
namespace hkcdGsk {
    struct Cache;
}
struct hknpBodyId;
struct hknpBodyIdBaseDiscriminant;
class hknpBodyQuality;
struct hknpCollisionCache;
struct hknpCollisionCacheType;
struct hknpCollisionFlags;
struct hknpGskCollisionCache;
struct hknpManifoldCollisionCache;
struct hknpManifoldSolverInfo;
struct hknpMaterialId;
struct hknpMaterialIdBaseDiscriminant;
struct hknpStreamContactJacobian;
struct hknpStreamContactJacobianUtil;
// havok/source/physics/internal/dynamics/solver/contact/stream/hknpstreamcontactsolvertypes.h:204  (size 0x1)
struct hknpStreamContactJacobianUtil
{
    static void scaleAngularPart(hknpStreamContactJacobian * jh, hknpBodyId bodyId, float effMassFactor, float frictionFactor);   // the target
};
// havok/source/physics/physics/dynamics/body/hknpbodyid.h:18  (size 0x4)
struct hknpBodyId : public hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>
{
    hknpBodyId() {}
    explicit hknpBodyId(int value) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(value) {}
    hknpBodyId(const hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(handle) {}
};
// havok/source/physics/internal/dynamics/solver/contact/stream/hknpstreamcontactsolvertypes.h:25  (size 0x40)
struct hknpStreamContactJacobian
{
    unsigned char m_type;   // 0x0
    unsigned char m_flags;   // 0x1
    unsigned char m_numPoints;   // 0x2
    unsigned char m_frictionType;   // 0x3
    unsigned char m_modTypes;   // 0x4
    unsigned char m_manifoldType;   // 0x5
    unsigned char m_clipImpulseFraction;   // 0x6
    unsigned char m_padding0;   // 0x7
    hknpBodyId m_bodyA;   // 0x8
    hknpBodyId m_bodyB;   // 0xc
    unsigned int m_solverVelIdA;   // 0x10
    unsigned int m_solverVelIdB;   // 0x14
    float m_clipMaxImpulse;   // 0x18
    unsigned int m_padding1;   // 0x1c
    hkVector4f m_normal;   // 0x20
    hkPackedUnitVector<3> m_contactPlaneNormal;   // 0x30
    unsigned short m_padding2;   // 0x36
    hknpManifoldCollisionCache* m_manifoldCache;   // 0x38
};
// havok/source/physics/physics/dynamics/body/hknpbodyid.h:17  (size 0x1)
struct hknpBodyIdBaseDiscriminant
{
};
// havok/source/physics/physics/collide/hknpcollisionflags.h:20  (size 0x4)
struct hknpCollisionFlags : public hkFlags<void,int>
{
};
// havok/source/common/base/math/vector/hkpackedvector3.h:317  (size 0x4)
struct hkPackedUnitVector8
{
    unsigned int m_packed;   // 0x0
};
namespace hkcdGsk {
    // havok/source/geometry/internal/algorithms/gsk/hkcdgskdata.h:21  (size 0x5)
    struct Cache
    {
        unsigned char m_vertexIds[4];   // 0x0
        unsigned char m_dimAb;   // 0x4
    };
}
// havok/source/physics/physics/dynamics/body/hknpbodyquality.h:19  (size 0x10)
class hknpBodyQuality
{
public:
    enum FlagsEnum {};   // enumerators are not in the PDB facts
    int m_priority;   // 0x0
    hkFlags<hknpBodyQuality::FlagsEnum,unsigned int> m_supportedFlags;   // 0x4
    hkFlags<hknpBodyQuality::FlagsEnum,unsigned int> m_requestedFlags;   // 0x8
    float m_contactCachingRelativeMovementThreshold;   // 0xc
};
// havok/source/physics/physics/hknptypes.h:355  (size 0x1)
struct hknpCollisionCacheType
{
    enum Enum {};   // enumerators are not in the PDB facts
};
// havok/source/physics/physics/collide/narrowphase/detector/hknpcollisioncache.h:51  (size 0x10)
struct hknpCollisionCache
{
    hknpBodyId m_bodyA;   // 0x0
    hknpBodyId m_bodyB;   // 0x4
    hkEnum<hknpCollisionCacheType::Enum,unsigned char> m_type;   // 0x8
    unsigned char m_sizeDiv16;   // 0x9
    __declspec(align(2)) unsigned char m_scratch[0x2];   // 0xa: unnamed type in the PDB (no record); its bytes up to the next field
    unsigned short m_linearTim;   // 0xc
    hkFlags<hknpBodyQuality::FlagsEnum,unsigned short> m_qualityFlagsOrTriggerFlags;   // 0xe
};
// havok/source/physics/physics/dynamics/material/hknpmaterialid.h:18  (size 0x2)
struct hknpMaterialId : public hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>
{
    hknpMaterialId() {}
    explicit hknpMaterialId(int value) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(value) {}
    hknpMaterialId(const hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>& handle) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(handle) {}
};
// havok/source/physics/physics/collide/narrowphase/detector/convexconvex/hknpconvexconvexcollisioncache.h:27  (size 0x20)
struct hknpGskCollisionCache : public hknpCollisionCache
{
    hkcdGsk::Cache m_gskCache;   // 0x10
    unsigned char m_propertyKeysUsed;   // 0x15
    hknpMaterialId m_shapeBmaterialId;   // 0x16
    unsigned int m_propertyOffsets;   // 0x18
    hkPackedUnitVector8 m_separatingNormal;   // 0x1c
};
// havok/source/physics/physics/collide/narrowphase/detector/convexconvex/hknpconvexconvexcollisioncache.h:145  (size 0x4)
struct hknpManifoldSolverInfo
{
    enum FlagsEnum {};   // enumerators are not in the PDB facts
    hkHalf m_frictionRhsMultiplier;   // 0x0
    unsigned char m_manifoldIndex;   // 0x2
    hkFlags<hknpManifoldSolverInfo::FlagsEnum,unsigned char> m_flags;   // 0x3
};
// havok/source/physics/physics/collide/narrowphase/detector/convexconvex/hknpconvexconvexcollisioncache.h:182  (size 0x50)
struct hknpManifoldCollisionCache : public hknpGskCollisionCache
{
    hknpManifoldSolverInfo m_manifoldSolverInfo;   // 0x20
    hknpCollisionFlags m_collisionFlags;   // 0x24
    hkBlockStreamBase::Block* m_contactJacobianBlock;   // 0x28
    unsigned short m_contactJacobianOffset;   // 0x30
    hkHalf m_friction;   // 0x32
    hkHalf m_staticFrictionExtra;   // 0x34
    hkHalf m_restitution;   // 0x36
    hkHalf m_maxImpulse;   // 0x38
    unsigned char m_fractionOfClippedImpulseToApply;   // 0x3a
    unsigned char m_numContactPoints;   // 0x3b
    __declspec(align(4)) unsigned char m_scratch2[0x4];   // 0x3c: unnamed type in the PDB (no record); its bytes up to the next field
    hkVector4f m_integratedFrictionRhs;   // 0x40
};

// Layout checks (PDB size and field offsets): a wrong layout fails to compile; no code is generated.
typedef hknpStreamContactJacobianUtil hkl_t0;
typedef char hkl_size0[sizeof(hkl_t0) == 1 ? 1 : -1];
typedef hknpStreamContactJacobian hkl_t1;
typedef char hkl_size1[sizeof(hkl_t1) == 64 ? 1 : -1];
typedef char hkl_off1_m_type[offsetof(hkl_t1, m_type) == 0 ? 1 : -1];
typedef char hkl_off1_m_flags[offsetof(hkl_t1, m_flags) == 1 ? 1 : -1];
typedef char hkl_off1_m_numPoints[offsetof(hkl_t1, m_numPoints) == 2 ? 1 : -1];
typedef char hkl_off1_m_frictionType[offsetof(hkl_t1, m_frictionType) == 3 ? 1 : -1];
typedef char hkl_off1_m_modTypes[offsetof(hkl_t1, m_modTypes) == 4 ? 1 : -1];
typedef char hkl_off1_m_manifoldType[offsetof(hkl_t1, m_manifoldType) == 5 ? 1 : -1];
typedef char hkl_off1_m_clipImpulseFraction[offsetof(hkl_t1, m_clipImpulseFraction) == 6 ? 1 : -1];
typedef char hkl_off1_m_padding0[offsetof(hkl_t1, m_padding0) == 7 ? 1 : -1];
typedef char hkl_off1_m_bodyA[offsetof(hkl_t1, m_bodyA) == 8 ? 1 : -1];
typedef char hkl_off1_m_bodyB[offsetof(hkl_t1, m_bodyB) == 12 ? 1 : -1];
typedef char hkl_off1_m_solverVelIdA[offsetof(hkl_t1, m_solverVelIdA) == 16 ? 1 : -1];
typedef char hkl_off1_m_solverVelIdB[offsetof(hkl_t1, m_solverVelIdB) == 20 ? 1 : -1];
typedef char hkl_off1_m_clipMaxImpulse[offsetof(hkl_t1, m_clipMaxImpulse) == 24 ? 1 : -1];
typedef char hkl_off1_m_padding1[offsetof(hkl_t1, m_padding1) == 28 ? 1 : -1];
typedef char hkl_off1_m_normal[offsetof(hkl_t1, m_normal) == 32 ? 1 : -1];
typedef char hkl_off1_m_contactPlaneNormal[offsetof(hkl_t1, m_contactPlaneNormal) == 48 ? 1 : -1];
typedef char hkl_off1_m_padding2[offsetof(hkl_t1, m_padding2) == 54 ? 1 : -1];
typedef char hkl_off1_m_manifoldCache[offsetof(hkl_t1, m_manifoldCache) == 56 ? 1 : -1];
typedef hknpBodyId hkl_t2;
typedef char hkl_size2[sizeof(hkl_t2) == 4 ? 1 : -1];
typedef hknpBodyIdBaseDiscriminant hkl_t3;
typedef char hkl_size3[sizeof(hkl_t3) == 1 ? 1 : -1];
typedef hknpManifoldCollisionCache hkl_t4;
typedef char hkl_size4[sizeof(hkl_t4) == 80 ? 1 : -1];
typedef char hkl_off4_m_manifoldSolverInfo[offsetof(hkl_t4, m_manifoldSolverInfo) == 32 ? 1 : -1];
typedef char hkl_off4_m_collisionFlags[offsetof(hkl_t4, m_collisionFlags) == 36 ? 1 : -1];
typedef char hkl_off4_m_contactJacobianBlock[offsetof(hkl_t4, m_contactJacobianBlock) == 40 ? 1 : -1];
typedef char hkl_off4_m_contactJacobianOffset[offsetof(hkl_t4, m_contactJacobianOffset) == 48 ? 1 : -1];
typedef char hkl_off4_m_friction[offsetof(hkl_t4, m_friction) == 50 ? 1 : -1];
typedef char hkl_off4_m_staticFrictionExtra[offsetof(hkl_t4, m_staticFrictionExtra) == 52 ? 1 : -1];
typedef char hkl_off4_m_restitution[offsetof(hkl_t4, m_restitution) == 54 ? 1 : -1];
typedef char hkl_off4_m_maxImpulse[offsetof(hkl_t4, m_maxImpulse) == 56 ? 1 : -1];
typedef char hkl_off4_m_fractionOfClippedImpulseToApply[offsetof(hkl_t4, m_fractionOfClippedImpulseToApply) == 58 ? 1 : -1];
typedef char hkl_off4_m_numContactPoints[offsetof(hkl_t4, m_numContactPoints) == 59 ? 1 : -1];
typedef char hkl_off4_m_scratch2[offsetof(hkl_t4, m_scratch2) == 60 ? 1 : -1];
typedef char hkl_off4_m_integratedFrictionRhs[offsetof(hkl_t4, m_integratedFrictionRhs) == 64 ? 1 : -1];
typedef hknpGskCollisionCache hkl_t5;
typedef char hkl_size5[sizeof(hkl_t5) == 32 ? 1 : -1];
typedef char hkl_off5_m_gskCache[offsetof(hkl_t5, m_gskCache) == 16 ? 1 : -1];
typedef char hkl_off5_m_propertyKeysUsed[offsetof(hkl_t5, m_propertyKeysUsed) == 21 ? 1 : -1];
typedef char hkl_off5_m_shapeBmaterialId[offsetof(hkl_t5, m_shapeBmaterialId) == 22 ? 1 : -1];
typedef char hkl_off5_m_propertyOffsets[offsetof(hkl_t5, m_propertyOffsets) == 24 ? 1 : -1];
typedef char hkl_off5_m_separatingNormal[offsetof(hkl_t5, m_separatingNormal) == 28 ? 1 : -1];
typedef hknpCollisionCache hkl_t6;
typedef char hkl_size6[sizeof(hkl_t6) == 16 ? 1 : -1];
typedef char hkl_off6_m_bodyA[offsetof(hkl_t6, m_bodyA) == 0 ? 1 : -1];
typedef char hkl_off6_m_bodyB[offsetof(hkl_t6, m_bodyB) == 4 ? 1 : -1];
typedef char hkl_off6_m_type[offsetof(hkl_t6, m_type) == 8 ? 1 : -1];
typedef char hkl_off6_m_sizeDiv16[offsetof(hkl_t6, m_sizeDiv16) == 9 ? 1 : -1];
typedef char hkl_off6_m_scratch[offsetof(hkl_t6, m_scratch) == 10 ? 1 : -1];
typedef char hkl_off6_m_linearTim[offsetof(hkl_t6, m_linearTim) == 12 ? 1 : -1];
typedef char hkl_off6_m_qualityFlagsOrTriggerFlags[offsetof(hkl_t6, m_qualityFlagsOrTriggerFlags) == 14 ? 1 : -1];
typedef hknpCollisionCacheType hkl_t7;
typedef char hkl_size7[sizeof(hkl_t7) == 1 ? 1 : -1];
typedef hknpBodyQuality hkl_t8;
typedef char hkl_size8[sizeof(hkl_t8) == 16 ? 1 : -1];
typedef char hkl_off8_m_priority[offsetof(hkl_t8, m_priority) == 0 ? 1 : -1];
typedef char hkl_off8_m_supportedFlags[offsetof(hkl_t8, m_supportedFlags) == 4 ? 1 : -1];
typedef char hkl_off8_m_requestedFlags[offsetof(hkl_t8, m_requestedFlags) == 8 ? 1 : -1];
typedef char hkl_off8_m_contactCachingRelativeMovementThreshold[offsetof(hkl_t8, m_contactCachingRelativeMovementThreshold) == 12 ? 1 : -1];
typedef hkcdGsk::Cache hkl_t9;
typedef char hkl_size9[sizeof(hkl_t9) == 5 ? 1 : -1];
typedef char hkl_off9_m_vertexIds[offsetof(hkl_t9, m_vertexIds) == 0 ? 1 : -1];
typedef char hkl_off9_m_dimAb[offsetof(hkl_t9, m_dimAb) == 4 ? 1 : -1];
typedef hknpMaterialId hkl_t10;
typedef char hkl_size10[sizeof(hkl_t10) == 2 ? 1 : -1];
typedef hkPackedUnitVector8 hkl_t11;
typedef char hkl_size11[sizeof(hkl_t11) == 4 ? 1 : -1];
typedef char hkl_off11_m_packed[offsetof(hkl_t11, m_packed) == 0 ? 1 : -1];
typedef hknpManifoldSolverInfo hkl_t12;
typedef char hkl_size12[sizeof(hkl_t12) == 4 ? 1 : -1];
typedef char hkl_off12_m_frictionRhsMultiplier[offsetof(hkl_t12, m_frictionRhsMultiplier) == 0 ? 1 : -1];
typedef char hkl_off12_m_manifoldIndex[offsetof(hkl_t12, m_manifoldIndex) == 2 ? 1 : -1];
typedef char hkl_off12_m_flags[offsetof(hkl_t12, m_flags) == 3 ? 1 : -1];
typedef hknpCollisionFlags hkl_t13;
typedef char hkl_size13[sizeof(hkl_t13) == 4 ? 1 : -1];

struct hkl_JacPoint { hkVector4f m_ang[2]; };

// src: reconstructed from the PDB line map (hknpstreamcontactjacobianutil.h / hknpstreamcontactsolver.cpp); no SDK body for hknp in the 2014 tree
void hknpStreamContactJacobianUtil::scaleAngularPart(hknpStreamContactJacobian* jh, hknpBodyId bodyId, float effMassFactor, float frictionFactor)
{
    const int bodyIndex = (bodyId == jh->m_bodyA) ? 0 : 1;
    const int numPoints = jh->m_numPoints;

    __declspec(align(16)) float emfVector[4] = { effMassFactor, effMassFactor, effMassFactor, 1.0f };
    hkVector4f emf; emf.load<4>(emfVector);
    hkl_JacPoint* pt = (hkl_JacPoint*)(jh + 1);
    for (int i = 0; i < numPoints; i++, pt++)
    {
        pt->m_ang[bodyIndex].mul(emf);
    }

    __declspec(align(16)) float ffVector[4] = { frictionFactor, frictionFactor, frictionFactor, 1.0f };
    hkVector4f ff; ff.load<4>(ffVector);
    if (jh->m_frictionType >= 3)
    {
        hkVector4f* jf = (hkVector4f*)((char*)jh + ((numPoints + 2) << 5));
        jf[(__int64)bodyIndex + 1].mul(ff);
        jf[(__int64)bodyIndex + 4].mul(ff);
        jf[(__int64)bodyIndex + 6].mul(ff);
    }
}
}   // namespace ns_hknpStreamContactJacobianUtil_scaleAngularPart
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416b2e70
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hknpStreamContactJacobianUtil_setSurfaceVelocity {
// permuter: matched under flags: /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR
// src: rebuilt from the listing, PDB layouts and PDB line map; inlined hkVector4f/hkSimdFloat32/hkVector4UtilImpl members are the SDK's (prelude); no stream bodies in 2014 SDK
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
namespace hkBlockStreamBase {
	struct Block;
}
struct hkPackedUnitVector8;
namespace hkcdGsk {
	struct Cache;
}
struct hknpBodyId;
struct hknpBodyIdBaseDiscriminant;
class hknpBodyQuality;
struct hknpCollisionCache;
struct hknpCollisionCacheType;
struct hknpCollisionFlags;
struct hknpGskCollisionCache;
struct hknpManifoldCollisionCache;
struct hknpManifoldSolverInfo;
struct hknpMaterialId;
struct hknpMaterialIdBaseDiscriminant;
struct hknpSolverInfo;
struct hknpStreamContactJacobian;
struct hknpSolverInfo
{
	float m_tau;
	float m_frictionTau;
	hkSimdFloat32 m_damping;
	hkSimdFloat32 m_deltaTime;
	hkSimdFloat32 m_invDeltaTime;
	hkSimdFloat32 m_subStepDeltaTime;
	hkSimdFloat32 m_subStepInvDeltaTime;
	hkSimdFloat32 m_distanceToLinearTim;
	hkSimdFloat32 m_linearTimToDistance;
	hkSimdFloat32 m_collisionTolerance;
	hkSimdFloat32 m_unitScale;
	hkSimdFloat32 m_collisionAccuracy;
	float m_maxApproachSpeedForHighQualitySolver;
	int m_numSteps;
	float m_invNumSteps;
	int m_numMicroSteps;
	float m_invNumMicroSteps;
	float m_nominalGravityLength;
	float m_expectedDeltaTime;
	unsigned int m_stepSolveCount;
	hkVector4f m_globalAccelerationPerSubStep;
	hkVector4f m_globalAccelerationPerStep;
	hkVector4f m_integrateVelocityFactor;
	hkVector4f m_invIntegrateVelocityFactor;
	hkSimdFloat32 m_rhsFactor;
	hkSimdFloat32 m_frictionRhsFactor;
	float m_dampDivTau;
	float m_tauDivDamp;
	float m_dampDivFrictionTau;
	float m_frictionTauDivDamp;
};
struct hknpCollisionFlags : public hkFlags<void,int>
{
};
struct hkPackedUnitVector8
{
	unsigned int m_packed;
};
namespace hkcdGsk {
	struct Cache
	{
		unsigned char m_vertexIds[4];
		unsigned char m_dimAb;
	};
}
struct hknpBodyId : public hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>
{
	hknpBodyId() {}
	explicit hknpBodyId(int value) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(value) {}
	hknpBodyId(const hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(handle) {}
};
class hknpBodyQuality
{
public:
	enum FlagsEnum {};
	int m_priority;
	hkFlags<hknpBodyQuality::FlagsEnum,unsigned int> m_supportedFlags;
	hkFlags<hknpBodyQuality::FlagsEnum,unsigned int> m_requestedFlags;
	float m_contactCachingRelativeMovementThreshold;
};
struct hknpCollisionCacheType
{
	enum Enum {};
};
struct hknpCollisionCache
{
	hknpBodyId m_bodyA;
	hknpBodyId m_bodyB;
	hkEnum<hknpCollisionCacheType::Enum,unsigned char> m_type;
	unsigned char m_sizeDiv16;
	__declspec(align(2)) unsigned char m_scratch[0x2];
	unsigned short m_linearTim;
	hkFlags<hknpBodyQuality::FlagsEnum,unsigned short> m_qualityFlagsOrTriggerFlags;
};
struct hknpMaterialId : public hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>
{
	hknpMaterialId() {}
	explicit hknpMaterialId(int value) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(value) {}
	hknpMaterialId(const hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>& handle) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(handle) {}
};
struct hknpGskCollisionCache : public hknpCollisionCache
{
	hkcdGsk::Cache m_gskCache;
	unsigned char m_propertyKeysUsed;
	hknpMaterialId m_shapeBmaterialId;
	unsigned int m_propertyOffsets;
	hkPackedUnitVector8 m_separatingNormal;
};
struct hknpManifoldSolverInfo
{
	enum FlagsEnum {};
	hkHalf m_frictionRhsMultiplier;
	unsigned char m_manifoldIndex;
	hkFlags<hknpManifoldSolverInfo::FlagsEnum,unsigned char> m_flags;
};
struct hknpManifoldCollisionCache : public hknpGskCollisionCache
{
	hknpManifoldSolverInfo m_manifoldSolverInfo;
	hknpCollisionFlags m_collisionFlags;
	hkBlockStreamBase::Block* m_contactJacobianBlock;
	unsigned short m_contactJacobianOffset;
	hkHalf m_friction;
	hkHalf m_staticFrictionExtra;
	hkHalf m_restitution;
	hkHalf m_maxImpulse;
	unsigned char m_fractionOfClippedImpulseToApply;
	unsigned char m_numContactPoints;
	__declspec(align(4)) unsigned char m_scratch2[0x4];
	hkVector4f m_integratedFrictionRhs;
};
struct hknpBodyIdBaseDiscriminant
{
};
struct hknpMaterialIdBaseDiscriminant
{
};
struct hknpStreamContactJacobian
{
	unsigned char m_type;
	unsigned char m_flags;
	unsigned char m_numPoints;
	unsigned char m_frictionType;
	unsigned char m_modTypes;
	unsigned char m_manifoldType;
	unsigned char m_clipImpulseFraction;
	unsigned char m_padding0;
	hknpBodyId m_bodyA;
	hknpBodyId m_bodyB;
	unsigned int m_solverVelIdA;
	unsigned int m_solverVelIdB;
	float m_clipMaxImpulse;
	unsigned int m_padding1;
	hkVector4f m_normal;
	hkPackedUnitVector<3> m_contactPlaneNormal;
	unsigned short m_padding2;
	hknpManifoldCollisionCache* m_manifoldCache;
};
struct hknpStreamContactSolverTypes
{
	struct JacModHdr
	{
		unsigned int m_bodyFlags;
		unsigned char m_modTypes;
		unsigned char m_pad1[11];
	};
	struct JacModSurfaceVel
	{
		hkVector4f m_deltaRhs;
	};
};
struct hknpStreamContactJacobianUtil
{
	static hknpStreamContactSolverTypes::JacModHdr* getJacModHdr(const hknpStreamContactJacobian* jh);
	static hknpStreamContactSolverTypes::JacModSurfaceVel* getJacModSurfaceVel(const hknpStreamContactSolverTypes::JacModHdr* hdr);
	static void setSurfaceVelocity(const hknpSolverInfo& solverInfo, hknpStreamContactJacobian* jh, const hkVector4f& linVel4, const hkVector4f& angVel4);
};
void hknpStreamContactJacobianUtil::setSurfaceVelocity(const hknpSolverInfo& solverInfo, hknpStreamContactJacobian* jh, const hkVector4f& linVel4, const hkVector4f& angVel4)
{
	const hkVector4f normalInWorld = jh->m_normal;
	const hkSimdFloat32 angVel = normalInWorld.dot<3>(angVel4);

	hknpManifoldCollisionCache* cache = jh->m_manifoldCache;
	if (cache)
	{
		hkVector4f vel;
		vel.setXYZ_W(linVel4, angVel);
		hkSimdFloat32 dRhs1;
		dRhs1.setFromHalf(cache->m_manifoldSolverInfo.m_frictionRhsMultiplier);
		hkVector4f rhs4 = cache->m_integratedFrictionRhs;
		rhs4.addMul(dRhs1 * solverInfo.m_deltaTime, vel);
		rhs4.store<4>((hkFloat32*)&cache->m_integratedFrictionRhs);
	}

	if (jh->m_frictionType >= 3)
	{
		hkVector4f friction0Lin0, friction1Lin0;
		hkVector4UtilImpl<hkFloat32>::calculatePerpendicularNormalizedVectors<false>(normalInWorld, friction0Lin0, friction1Lin0);
		const hkSimdFloat32 linVel0 = friction0Lin0.dot<3>(linVel4);
		const hkSimdFloat32 linVel1 = friction1Lin0.dot<3>(linVel4);

		hknpStreamContactSolverTypes::JacModSurfaceVel* surfaceVel = getJacModSurfaceVel(getJacModHdr(jh));
		{
			const hkSimdFloat32 rhsFactor = -hkSimdFloat32::getConstant<HK_QUADREAL_1>();
			if (jh->m_flags & 8)
			{
				surfaceVel->m_deltaRhs.set(rhsFactor * linVel0, rhsFactor * linVel1, rhsFactor * angVel, surfaceVel->m_deltaRhs.getComponent<3>());
				jh->m_flags &= ~8;
			}
			else
			{
				hkVector4f dRhs = surfaceVel->m_deltaRhs;
				hkSimdFloat32 dRhs0 = dRhs.getComponent<0>();
				hkSimdFloat32 frictionRhsMultiplier = dRhs.getComponent<1>();
				hkSimdFloat32 dRhs2 = dRhs.getComponent<2>();
				dRhs0.addMul(rhsFactor, linVel0);
				frictionRhsMultiplier.addMul(rhsFactor, linVel1);
				dRhs2.addMul(rhsFactor, angVel);
				dRhs.setComponent<0>(dRhs0);
				dRhs.setComponent<1>(frictionRhsMultiplier);
				dRhs.setComponent<2>(dRhs2);
				dRhs.store<4>((hkFloat32*)&surfaceVel->m_deltaRhs);
			}
		}

		if (cache)
		{
			hkVector4f* jf = (hkVector4f*)((char*)jh + ((jh->m_numPoints + 2) << 5));
			hkSimdFloat32 dRhs0 = jf[0].getComponent<3>();
			hkSimdFloat32 frictionRhsMultiplier;
			frictionRhsMultiplier = jf[3].getComponent<3>();
			hkSimdFloat32 dRhs1;
			hkSimdFloat32 dRhs2;
			dRhs2 = jf[7].getComponent<3>();
			dRhs1.setFromHalf(cache->m_manifoldSolverInfo.m_frictionRhsMultiplier);
			const hkSimdFloat32 rhsFactor = solverInfo.m_frictionRhsFactor * solverInfo.m_deltaTime * dRhs1;
			dRhs0.addMul(rhsFactor, linVel0);
			frictionRhsMultiplier.addMul(rhsFactor, linVel1);
			dRhs2.addMul(rhsFactor, angVel);
			jf[0].setComponent<3>(dRhs0);
			jf[3].setComponent<3>(frictionRhsMultiplier);
			jf[7].setComponent<3>(dRhs2);
		}
	}
}
}   // namespace ns_hknpStreamContactJacobianUtil_setSurfaceVelocity
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1416b6920
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpStreamContactSolver_copyJacobianIntoStream {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hknpManifoldCollisionCache;
class hkBlockStreamAllocator;
class hkThreadLocalBlockStreamAllocator;
extern const unsigned StreamContactSolver_sizeoOfJacFriction_frictionDataSize[];

namespace hkBlockStreamBase {
class Stream;
struct Block {
    unsigned m_numElementsAndBytesUsed;
    int m_blockIndexInStream;
    Block* m_next;
    hkBlockStreamAllocator* m_allocator;
    Stream* m_blockStream;
    hkUint8 m_data[4064];
};
class Reader {
protected:
    const Block* m_currentBlock;
    const char* m_currentByteLocation;
    int m_numElementsToReadInOtherBlocks;
    int m_numElementsToReadInThisBlock;
    const void* advanceToNewBlock();

public:
    void advance(int sizeOf) {
        if (--m_numElementsToReadInThisBlock > 0)
            m_currentByteLocation += sizeOf;
        else
            advanceToNewBlock();
    }
};
class Writer {
protected:
    Stream* m_blockStream;
    Block* m_currentBlock;
    int m_currentByteLocation;
    int m_currentBlockNumElems;
    hkThreadLocalBlockStreamAllocator* m_tlAllocator;
    hkBool m_finalized;
    int m_accessSize;
    void* allocateAndAccessNewBlock();

public:
    void* reserve(int sizeOf) {
        if (m_currentByteLocation + sizeOf <= int(sizeof(m_currentBlock->m_data)))
            return m_currentBlock->m_data + m_currentByteLocation;
        return allocateAndAccessNewBlock();
    }
    Block* getCurrentBlock() const { return m_currentBlock; }
    void advance(int sizeOf) {
        m_currentByteLocation += sizeOf;
        ++m_currentBlockNumElems;
    }
};
} // namespace hkBlockStreamBase

class hknpCsUint8Reader : public hkBlockStreamBase::Reader {};
class hknpCsContactJacWriter : public hkBlockStreamBase::Writer {
public:
    struct SolveStateInfo {
        int totalBytes, maxNumPoints;
        void add(int numPoints) {
            totalBytes += 4 * (numPoints + 1);
            maxNumPoints = hkMath::max2(maxNumPoints, numPoints);
        }
    };
    SolveStateInfo m_solveStateInfo;
};

namespace hknpStreamContactSolverTypes {
struct JacModHdr {
    unsigned m_bodyFlags;
    hkUint8 m_modTypes;
    hkUint8 m_pad1[11];
    int surfaceVelocityOffset() const { return m_modTypes ? 16 : 0; }
    int inertiaFactorOffset() const {
        return surfaceVelocityOffset() + int((hkUlong(m_modTypes) << 3) & 16);
    }
    int manifoldDataOffset() const { return inertiaFactorOffset() + int((hkUlong(m_modTypes) << 4) & 16); }
    const hkQuadReal* getJacModSurfaceVel() const {
        return hkAddByteOffset(reinterpret_cast<const hkQuadReal*>(this), surfaceVelocityOffset());
    }
    hkQuadReal* getJacModSurfaceVel() {
        return hkAddByteOffset(reinterpret_cast<hkQuadReal*>(this), surfaceVelocityOffset());
    }
    const hkQuadReal* getJacModInertiaFactor() const {
        return hkAddByteOffset(reinterpret_cast<const hkQuadReal*>(this), inertiaFactorOffset());
    }
    hkQuadReal* getJacModInertiaFactor() {
        return hkAddByteOffset(reinterpret_cast<hkQuadReal*>(this), inertiaFactorOffset());
    }
    const hkQuadReal* getJacModMfoldData() const {
        return hkAddByteOffset(reinterpret_cast<const hkQuadReal*>(this), manifoldDataOffset());
    }
    hkQuadReal* getJacModMfoldData() {
        return hkAddByteOffset(reinterpret_cast<hkQuadReal*>(this), manifoldDataOffset());
    }
};
} // namespace hknpStreamContactSolverTypes

struct hknpStreamContactJacobian {
    hkUint8 m_type, m_flags, m_numPoints, m_frictionType, m_modTypes;
    hkUint8 m_manifoldType, m_clipImpulseFraction, m_padding0;
    unsigned m_bodyA, m_bodyB, m_solverVelIdA, m_solverVelIdB;
    float m_clipMaxImpulse;
    unsigned m_padding1;
    hkVector4f m_normal;
    hkPackedUnitVector<3> m_contactPlaneNormal;
    hkUint16 m_padding2;
    hknpManifoldCollisionCache* m_manifoldCache;
    typedef hknpStreamContactSolverTypes::JacModHdr JacModHdr;
    static int modifierSize(hkUint8 modTypes) {
        return modTypes ? int(sizeof(JacModHdr) + ((modTypes & 1) ? sizeof(hkVector4f) : 0) +
                              ((modTypes & 2) ? sizeof(hkVector4f) : 0) +
                              ((modTypes & 28) ? sizeof(hkVector4f) : 0))
                        : 0;
    }
    static int baseSize(int numPoints) { return (numPoints + 2) * 32; }
    static int sizeOf(int numPoints, hkUint8 frictionType, hkUint8 modTypes) {
        hkLong frictionSize = StreamContactSolver_sizeoOfJacFriction_frictionDataSize[frictionType];
        int modSize = modifierSize(modTypes);
        int contactSize = baseSize(numPoints);
        return int(contactSize + frictionSize + modSize);
    }
    const hkQuadReal* getJacAng() const { return reinterpret_cast<const hkQuadReal*>(this + 1); }
    hkQuadReal* getJacAng() { return reinterpret_cast<hkQuadReal*>(this + 1); }
    const hkQuadReal* getJacFriction() const {
        return reinterpret_cast<const hkQuadReal*>(hkAddByteOffset(this, baseSize(m_numPoints)));
    }
    hkQuadReal* getJacFriction() {
        return reinterpret_cast<hkQuadReal*>(hkAddByteOffset(this, baseSize(m_numPoints)));
    }
    const JacModHdr* getJacModHdr() const {
        return hkAddByteOffset(reinterpret_cast<const JacModHdr*>(this),
                               baseSize(m_numPoints) + int(StreamContactSolver_sizeoOfJacFriction_frictionDataSize[m_frictionType]));
    }
    JacModHdr* getJacModHdr() {
        return hkAddByteOffset<JacModHdr>(reinterpret_cast<JacModHdr*>(this),
                                          baseSize(m_numPoints) + int(StreamContactSolver_sizeoOfJacFriction_frictionDataSize[m_frictionType]));
    }
};

class hknpStreamContactSolver {
public:
    static hknpStreamContactJacobian* copyJacobianIntoStream(const void*, hknpManifoldCollisionCache*, int,
                                                             hkUint8, hkUint8,
                                                             hknpCsUint8Reader* __restrict,
                                                             hknpCsContactJacWriter* __restrict,
                                                             hkBlockStreamBase::Block**);
};

// src: PC_PDB_2019 0x1416b6920
hknpStreamContactJacobian* hknpStreamContactSolver::copyJacobianIntoStream(
    const void* jacobian, hknpManifoldCollisionCache* collisionCacheInMainMemory, int numPoints,
    hkUint8 frictionType, hkUint8 modTypes, hknpCsUint8Reader* __restrict jacReader,
    hknpCsContactJacWriter* __restrict jacWriter, hkBlockStreamBase::Block** startOfBlockOut) {
    const hknpStreamContactJacobian* oldJh = static_cast<const hknpStreamContactJacobian*>(jacobian);
    const int sizeBytesNew = hknpStreamContactJacobian::sizeOf(numPoints, frictionType, modTypes);
    const int sizeBytesOld =
        hknpStreamContactJacobian::sizeOf(oldJh->m_numPoints, oldJh->m_frictionType, oldJh->m_modTypes);
    // The writer reserves a separate record for the new Jacobian.
    hknpStreamContactJacobian* __restrict newJh =
        static_cast<hknpStreamContactJacobian*>(jacWriter->reserve(sizeBytesNew));
    jacWriter->m_solveStateInfo.add(numPoints);

    if (oldJh->m_numPoints == numPoints && oldJh->m_frictionType == frictionType &&
        oldJh->m_modTypes == modTypes) {
        hkString::memCpy16NonEmpty(newJh, oldJh, sizeBytesNew >> 4);
    } else {
        hkString::memCpy16NonEmpty(newJh, oldJh, 4);
        newJh->m_numPoints = static_cast<hkUint8>(numPoints);
        newJh->m_frictionType = frictionType;
        newJh->m_modTypes = modTypes;
        hkString::memCpy16NonEmpty(newJh->getJacAng(), oldJh->getJacAng(),
                                   int(hkUlong(oldJh->m_numPoints) * 32 / sizeof(hkVector4f)));
        if (oldJh->m_frictionType && frictionType) {
            hkString::memCpy16NonEmpty(newJh->getJacFriction(), oldJh->getJacFriction(), 9);
        }

        const hkUint8 oldModTypes = oldJh->m_modTypes;
        if (oldModTypes && modTypes) {
            typedef hknpStreamContactJacobian::JacModHdr Header;
            hkString::memCpy16NonEmpty(newJh->getJacModHdr(), oldJh->getJacModHdr(), 1);

            // Each header describes the offsets of its own modifier blocks.
            const Header* oldJmh = oldJh->getJacModHdr();
            Header* newJmh = newJh->getJacModHdr();
            newJmh->m_modTypes = modTypes;
            const hkUint8 common = oldModTypes & modTypes;
            if (common & 2)
                hkString::memCpy16NonEmpty(newJmh->getJacModSurfaceVel(), oldJmh->getJacModSurfaceVel(), 1);
            if (common & 1)
                hkString::memCpy16NonEmpty(newJmh->getJacModInertiaFactor(),
                                           oldJmh->getJacModInertiaFactor(), 1);
            if (common & 28)
                hkString::memCpy16NonEmpty(newJmh->getJacModMfoldData(), oldJmh->getJacModMfoldData(), 1);
        }
    }

    newJh->m_manifoldCache = collisionCacheInMainMemory;
    if (startOfBlockOut)
        *startOfBlockOut = jacWriter->getCurrentBlock();
    jacWriter->advance(sizeBytesNew);
    if (jacReader)
        jacReader->advance(sizeBytesOld);
    return newJh;
}
}   // namespace ns_hknpStreamContactSolver_copyJacobianIntoStream
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416c60f0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_StreamContactSolver_buildPairLinearJac_fromAxes_hknpStreamContactSolver {
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace StreamContactSolver
{
    struct JacAngular
    {
        hkVector4f m_angular[2];

        inline void setEffMass(hkSimdFloat32Parameter effMass)
        {
            m_angular[0].setW(effMass);
        }
    };

    template <int N, typename T>
    __forceinline void buildPairEffMass(
        hkVector4fParameter invInertiaA,
        hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        T* __restrict ja0,
        T* __restrict ja1)
    {
        hkVector4f angA0; angA0.setMul(ja0->m_angular[0], ja0->m_angular[0]); angA0.zeroComponent<3>();
        hkVector4f effm0; effm0.setMul(angA0, invInertiaA);
        hkVector4f angA1; angA1.setMul(ja1->m_angular[0], ja1->m_angular[0]); angA1.zeroComponent<3>();
        hkVector4f effm1;
        hkVector4f sm;
        if (N == 0)
        {
            hkVector4f angB0; angB0.setMul(ja0->m_angular[1], ja0->m_angular[1]); angB0.zeroComponent<3>();
            hkVector4f angB1; angB1.setMul(ja1->m_angular[1], ja1->m_angular[1]); angB1.zeroComponent<3>();
            angB0.mul(invInertiaB);
            effm0.add(angB0);
            effm1.setMul(angA1, invInertiaA);
            angB1.mul(invInertiaB);
            effm1.add(angB1);
            sm.setAdd(invInertiaA, invInertiaB);
        }
        else
        {
            effm1.setMul(angA1, invInertiaA);
            sm = invInertiaA;
        }
        effm0.setW(sm);
        effm1.setW(sm);

        hkSimdFloat32 invEffm0;
        invEffm0.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, effm0.horizontalAdd<4>());
        hkSimdFloat32 invEffm1;
        invEffm1.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, effm1.horizontalAdd<4>());

        ja0->setEffMass(invEffm0);
        ja1->setEffMass(invEffm1);
    }

    template <int N, typename T>
    void buildPairLinearJac_fromAxes(
        const hkRotationf& orientA, hkVector4fParameter invInertiaA,
        const hkRotationf& orientB, hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        hkVector4fParameter angAxisA0, hkVector4fParameter angAxisB0,
        hkVector4fParameter angAxisA1, hkVector4fParameter angAxisB1,
        T* __restrict ja0, T* __restrict ja1)
    {
        ja0->m_angular[0]._setRotatedInverseDir(orientA, angAxisA0);
        ja1->m_angular[0]._setRotatedInverseDir(orientA, angAxisA1);
        if (N == 0)
        {
            ja0->m_angular[1]._setRotatedInverseDir(orientB, angAxisB0);
            ja1->m_angular[1]._setRotatedInverseDir(orientB, angAxisB1);
        }
        else
        {
            ja0->m_angular[1].setZero();
            ja1->m_angular[1].setZero();
        }
        buildPairEffMass<N>(invInertiaA, invInertiaB, effmFactor, ja0, ja1);
    }

    // src: PC_PDB_2019 0x1416c60f0
    template void buildPairLinearJac_fromAxes<1, JacAngular>(
        const hkRotationf& orientA, hkVector4fParameter invInertiaA,
        const hkRotationf& orientB, hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        hkVector4fParameter angAxisA0, hkVector4fParameter angAxisB0,
        hkVector4fParameter angAxisA1, hkVector4fParameter angAxisB1,
        JacAngular* __restrict ja0, JacAngular* __restrict ja1);
}
}   // namespace ns_StreamContactSolver_buildPairLinearJac_fromAxes_hknpStreamContactSolver
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416c62c0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_StreamContactSolver_buildPairLinearJac_fromAxes_1_hkp1Lin2AngJacobian {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkp1Lin2AngJacobian
{
public:
    hkVector4f m_linear0;
    hkVector4f m_angular[2];

    inline void setEffMass(hkSimdFloat32Parameter effMass)
    {
        m_angular[0].setW(effMass);
    }
};

namespace StreamContactSolver
{
    template <int N, typename T>
    __forceinline void buildPairEffMass(
        hkVector4fParameter invInertiaA,
        hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        T* __restrict ja0,
        T* __restrict ja1)
    {
        hkVector4f angA0; angA0.setMul(ja0->m_angular[0], ja0->m_angular[0]); angA0.zeroComponent<3>();
        hkVector4f effm0; effm0.setMul(angA0, invInertiaA);
        hkVector4f angA1; angA1.setMul(ja1->m_angular[0], ja1->m_angular[0]); angA1.zeroComponent<3>();
        hkVector4f effm1;
        hkVector4f sm;
        if (N == 0)
        {
            hkVector4f angB0; angB0.setMul(ja0->m_angular[1], ja0->m_angular[1]); angB0.zeroComponent<3>();
            hkVector4f angB1; angB1.setMul(ja1->m_angular[1], ja1->m_angular[1]); angB1.zeroComponent<3>();
            angB0.mul(invInertiaB);
            effm0.add(angB0);
            effm1.setMul(angA1, invInertiaA);
            angB1.mul(invInertiaB);
            effm1.add(angB1);
            sm.setAdd(invInertiaA, invInertiaB);
        }
        else
        {
            effm1.setMul(angA1, invInertiaA);
            sm = invInertiaA;
        }
        effm0.setW(sm);
        effm1.setW(sm);

        hkSimdFloat32 invEffm0;
        invEffm0.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, effm0.horizontalAdd<4>());
        hkSimdFloat32 invEffm1;
        invEffm1.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, effm1.horizontalAdd<4>());

        ja0->setEffMass(invEffm0);
        ja1->setEffMass(invEffm1);
    }

    template <int N, typename T>
    void buildPairLinearJac_fromAxes(
        const hkRotationf& orientA, hkVector4fParameter invInertiaA,
        const hkRotationf& orientB, hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        hkVector4fParameter angAxisA0, hkVector4fParameter angAxisB0,
        hkVector4fParameter angAxisA1, hkVector4fParameter angAxisB1,
        T* __restrict ja0, T* __restrict ja1)
    {
        ja0->m_angular[0]._setRotatedInverseDir(orientA, angAxisA0);
        ja1->m_angular[0]._setRotatedInverseDir(orientA, angAxisA1);
        if (N == 0)
        {
            ja0->m_angular[1]._setRotatedInverseDir(orientB, angAxisB0);
            ja1->m_angular[1]._setRotatedInverseDir(orientB, angAxisB1);
        }
        else
        {
            ja0->m_angular[1].setZero();
            ja1->m_angular[1].setZero();
        }
        buildPairEffMass<N>(invInertiaA, invInertiaB, effmFactor, ja0, ja1);
    }

    // src: PC_PDB_2019 0x1416c62c0
    template void buildPairLinearJac_fromAxes<1, hkp1Lin2AngJacobian>(
        const hkRotationf& orientA, hkVector4fParameter invInertiaA,
        const hkRotationf& orientB, hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        hkVector4fParameter angAxisA0, hkVector4fParameter angAxisB0,
        hkVector4fParameter angAxisA1, hkVector4fParameter angAxisB1,
        hkp1Lin2AngJacobian* __restrict ja0, hkp1Lin2AngJacobian* __restrict ja1);
}
}   // namespace ns_StreamContactSolver_buildPairLinearJac_fromAxes_1_hkp1Lin2AngJacobian
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416c6490
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_StreamContactSolver_buildPairLinearJac_fromAxes_hknpStreamContactSolver_2 {
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace StreamContactSolver
{
    struct JacAngular
    {
        hkVector4f m_angular[2];

        inline void setEffMass(hkSimdFloat32Parameter effMass)
        {
            m_angular[0].setW(effMass);
        }
    };

    template <int N, typename T>
    __forceinline void buildPairEffMass(
        hkVector4fParameter invInertiaA,
        hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        T* __restrict ja0,
        T* __restrict ja1)
    {
        hkVector4f angA0; angA0.setMul(ja0->m_angular[0], ja0->m_angular[0]); angA0.zeroComponent<3>();
        hkVector4f effm0; effm0.setMul(angA0, invInertiaA);
        hkVector4f angA1; angA1.setMul(ja1->m_angular[0], ja1->m_angular[0]); angA1.zeroComponent<3>();
        hkVector4f effm1;
        hkVector4f sm;
        if (N == 0)
        {
            hkVector4f angB0; angB0.setMul(ja0->m_angular[1], ja0->m_angular[1]); angB0.zeroComponent<3>();
            hkVector4f angB1; angB1.setMul(ja1->m_angular[1], ja1->m_angular[1]); angB1.zeroComponent<3>();
            angB0.mul(invInertiaB);
            effm0.add(angB0);
            effm1.setMul(angA1, invInertiaA);
            angB1.mul(invInertiaB);
            effm1.add(angB1);
            sm.setAdd(invInertiaA, invInertiaB);
        }
        else
        {
            effm1.setMul(angA1, invInertiaA);
            sm = invInertiaA;
        }
        effm0.setW(sm);
        effm1.setW(sm);

        hkSimdFloat32 invEffm0;
        invEffm0.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, effm0.horizontalAdd<4>());
        hkSimdFloat32 invEffm1;
        invEffm1.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, effm1.horizontalAdd<4>());

        ja0->setEffMass(invEffm0);
        ja1->setEffMass(invEffm1);
    }

    template <int N, typename T>
    void buildPairLinearJac_fromAxes(
        const hkRotationf& orientA, hkVector4fParameter invInertiaA,
        const hkRotationf& orientB, hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        hkVector4fParameter angAxisA0, hkVector4fParameter angAxisB0,
        hkVector4fParameter angAxisA1, hkVector4fParameter angAxisB1,
        T* __restrict ja0, T* __restrict ja1)
    {
        ja0->m_angular[0]._setRotatedInverseDir(orientA, angAxisA0);
        ja1->m_angular[0]._setRotatedInverseDir(orientA, angAxisA1);
        if (N == 0)
        {
            ja0->m_angular[1]._setRotatedInverseDir(orientB, angAxisB0);
            ja1->m_angular[1]._setRotatedInverseDir(orientB, angAxisB1);
        }
        else
        {
            ja0->m_angular[1].setZero();
            ja1->m_angular[1].setZero();
        }
        buildPairEffMass<N>(invInertiaA, invInertiaB, effmFactor, ja0, ja1);
    }

    // src: PC_PDB_2019 0x1416c6490
    template void buildPairLinearJac_fromAxes<0, JacAngular>(
        const hkRotationf& orientA, hkVector4fParameter invInertiaA,
        const hkRotationf& orientB, hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        hkVector4fParameter angAxisA0, hkVector4fParameter angAxisB0,
        hkVector4fParameter angAxisA1, hkVector4fParameter angAxisB1,
        JacAngular* __restrict ja0, JacAngular* __restrict ja1);
}
}   // namespace ns_StreamContactSolver_buildPairLinearJac_fromAxes_hknpStreamContactSolver_2
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416c6750
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_StreamContactSolver_buildPairLinearJac_fromAxes_0_hkp1Lin2AngJacobian {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkp1Lin2AngJacobian
{
public:
    hkVector4f m_linear0;
    hkVector4f m_angular[2];

    inline void setEffMass(hkSimdFloat32Parameter effMass)
    {
        m_angular[0].setW(effMass);
    }
};

namespace StreamContactSolver
{
    template <int N, typename T>
    __forceinline void buildPairEffMass(
        hkVector4fParameter invInertiaA,
        hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        T* __restrict ja0,
        T* __restrict ja1)
    {
        hkVector4f angA0; angA0.setMul(ja0->m_angular[0], ja0->m_angular[0]); angA0.zeroComponent<3>();
        hkVector4f effm0; effm0.setMul(angA0, invInertiaA);
        hkVector4f angA1; angA1.setMul(ja1->m_angular[0], ja1->m_angular[0]); angA1.zeroComponent<3>();
        hkVector4f effm1;
        hkVector4f sm;
        if (N == 0)
        {
            hkVector4f angB0; angB0.setMul(ja0->m_angular[1], ja0->m_angular[1]); angB0.zeroComponent<3>();
            hkVector4f angB1; angB1.setMul(ja1->m_angular[1], ja1->m_angular[1]); angB1.zeroComponent<3>();
            angB0.mul(invInertiaB);
            effm0.add(angB0);
            effm1.setMul(angA1, invInertiaA);
            angB1.mul(invInertiaB);
            effm1.add(angB1);
            sm.setAdd(invInertiaA, invInertiaB);
        }
        else
        {
            effm1.setMul(angA1, invInertiaA);
            sm = invInertiaA;
        }
        effm0.setW(sm);
        effm1.setW(sm);

        hkSimdFloat32 invEffm0;
        invEffm0.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, effm0.horizontalAdd<4>());
        hkSimdFloat32 invEffm1;
        invEffm1.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, effm1.horizontalAdd<4>());

        ja0->setEffMass(invEffm0);
        ja1->setEffMass(invEffm1);
    }

    template <int N, typename T>
    void buildPairLinearJac_fromAxes(
        const hkRotationf& orientA, hkVector4fParameter invInertiaA,
        const hkRotationf& orientB, hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        hkVector4fParameter angAxisA0, hkVector4fParameter angAxisB0,
        hkVector4fParameter angAxisA1, hkVector4fParameter angAxisB1,
        T* __restrict ja0, T* __restrict ja1)
    {
        ja0->m_angular[0]._setRotatedInverseDir(orientA, angAxisA0);
        ja1->m_angular[0]._setRotatedInverseDir(orientA, angAxisA1);
        if (N == 0)
        {
            ja0->m_angular[1]._setRotatedInverseDir(orientB, angAxisB0);
            ja1->m_angular[1]._setRotatedInverseDir(orientB, angAxisB1);
        }
        else
        {
            ja0->m_angular[1].setZero();
            ja1->m_angular[1].setZero();
        }
        buildPairEffMass<N>(invInertiaA, invInertiaB, effmFactor, ja0, ja1);
    }

    // src: PC_PDB_2019 0x1416c6750
    template void buildPairLinearJac_fromAxes<0, hkp1Lin2AngJacobian>(
        const hkRotationf& orientA, hkVector4fParameter invInertiaA,
        const hkRotationf& orientB, hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        hkVector4fParameter angAxisA0, hkVector4fParameter angAxisB0,
        hkVector4fParameter angAxisA1, hkVector4fParameter angAxisB1,
        hkp1Lin2AngJacobian* __restrict ja0, hkp1Lin2AngJacobian* __restrict ja1);
}
}   // namespace ns_StreamContactSolver_buildPairLinearJac_fromAxes_0_hkp1Lin2AngJacobian
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416c6a10
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_StreamContactSolver_buildPairLinearJac_sameDir_hknpStreamContactSolver {
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace StreamContactSolver
{
    struct JacAngular
    {
        hkVector4f m_angular[2];

        inline void setEffMass(hkSimdFloat32Parameter effMass)
        {
            m_angular[0].setW(effMass);
        }
    };

    template <int N, typename T>
    __forceinline void buildPairEffMass(
        hkVector4fParameter invInertiaA,
        hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        T* __restrict ja0,
        T* __restrict ja1)
    {
        hkVector4f angA0; angA0.setMul(ja0->m_angular[0], ja0->m_angular[0]); angA0.zeroComponent<3>();
        hkVector4f effm0; effm0.setMul(angA0, invInertiaA);
        hkVector4f angA1; angA1.setMul(ja1->m_angular[0], ja1->m_angular[0]); angA1.zeroComponent<3>();
        hkVector4f effm1;
        hkVector4f sm;
        if (N == 0)
        {
            hkVector4f angB0; angB0.setMul(ja0->m_angular[1], ja0->m_angular[1]); angB0.zeroComponent<3>();
            hkVector4f angB1; angB1.setMul(ja1->m_angular[1], ja1->m_angular[1]); angB1.zeroComponent<3>();
            angB0.mul(invInertiaB);
            effm0.add(angB0);
            effm1.setMul(angA1, invInertiaA);
            angB1.mul(invInertiaB);
            effm1.add(angB1);
            sm.setAdd(invInertiaA, invInertiaB);
        }
        else
        {
            effm1.setMul(angA1, invInertiaA);
            sm = invInertiaA;
        }
        effm0.setW(sm);
        effm1.setW(sm);

        hkSimdFloat32 invEffm0;
        invEffm0.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, effm0.horizontalAdd<4>());
        hkSimdFloat32 invEffm1;
        invEffm1.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, effm1.horizontalAdd<4>());

        ja0->setEffMass(invEffm0);
        ja1->setEffMass(invEffm1);
    }

    template <int N, typename T>
     void buildPairLinearJac_fromAxes(
        const hkRotationf& orientA, hkVector4fParameter invInertiaA,
        const hkRotationf& orientB, hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        hkVector4fParameter angAxisA0, hkVector4fParameter angAxisB0,
        hkVector4fParameter angAxisA1, hkVector4fParameter angAxisB1,
        T* __restrict ja0, T* __restrict ja1)
    {
        ja0->m_angular[0]._setRotatedInverseDir(orientA, angAxisA0);
        ja1->m_angular[0]._setRotatedInverseDir(orientA, angAxisA1);
        if (N == 0)
        {
            ja0->m_angular[1]._setRotatedInverseDir(orientB, angAxisB0);
            ja1->m_angular[1]._setRotatedInverseDir(orientB, angAxisB1);
        }
        else
        {
            ja0->m_angular[1].setZero();
            ja1->m_angular[1].setZero();
        }
        buildPairEffMass<N>(invInertiaA, invInertiaB, effmFactor, ja0, ja1);
    }

    template <int N, typename T>
    void buildPairLinearJac_sameDir(
        hkVector4fParameter comA, const hkRotationf& orientA, hkVector4fParameter invInertiaA,
        hkVector4fParameter comB, const hkRotationf& orientB, hkVector4fParameter invInertiaB,
        hkVector4fParameter position0, hkVector4fParameter position1, hkVector4fParameter direction,
        hkSimdFloat32Parameter effmFactor, T* __restrict ja0, T* __restrict ja1)
    {
        hkVector4f armA0; armA0.setSub(position0, comA);
        hkVector4f armA1; armA1.setSub(position1, comA);
        hkVector4f armB0; armB0.setSub(position0, comB);
        hkVector4f armB1; armB1.setSub(position1, comB);
        hkVector4f angAxisA0; angAxisA0.setCross(armA0, direction);
        hkVector4f angAxisA1; angAxisA1.setCross(armA1, direction);
        hkVector4f angAxisB0; angAxisB0.setCross(direction, armB0);
        hkVector4f angAxisB1; angAxisB1.setCross(direction, armB1);
        buildPairLinearJac_fromAxes<N>(orientA, invInertiaA, orientB, invInertiaB, effmFactor,
            angAxisA0, angAxisB0, angAxisA1, angAxisB1, ja0, ja1);
    }

    // src: PC_PDB_2019 0x1416c6a10
    template void buildPairLinearJac_sameDir<1, JacAngular>(
        hkVector4fParameter comA, const hkRotationf& orientA, hkVector4fParameter invInertiaA,
        hkVector4fParameter comB, const hkRotationf& orientB, hkVector4fParameter invInertiaB,
        hkVector4fParameter position0, hkVector4fParameter position1, hkVector4fParameter direction,
        hkSimdFloat32Parameter effmFactor, JacAngular* __restrict ja0, JacAngular* __restrict ja1);
}
}   // namespace ns_StreamContactSolver_buildPairLinearJac_sameDir_hknpStreamContactSolver
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416c6c20
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_StreamContactSolver_buildPairLinearJac_sameDir_hknpStreamContactSolver_2 {
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace StreamContactSolver
{
    struct JacAngular
    {
        hkVector4f m_angular[2];

        inline void setEffMass(hkSimdFloat32Parameter effMass)
        {
            m_angular[0].setW(effMass);
        }
    };

    template <int N, typename T>
    __forceinline void buildPairEffMass(
        hkVector4fParameter invInertiaA,
        hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        T* __restrict ja0,
        T* __restrict ja1)
    {
        hkVector4f angA0; angA0.setMul(ja0->m_angular[0], ja0->m_angular[0]); angA0.zeroComponent<3>();
        hkVector4f effm0; effm0.setMul(angA0, invInertiaA);
        hkVector4f angA1; angA1.setMul(ja1->m_angular[0], ja1->m_angular[0]); angA1.zeroComponent<3>();
        hkVector4f effm1;
        hkVector4f sm;
        if (N == 0)
        {
            hkVector4f angB0; angB0.setMul(ja0->m_angular[1], ja0->m_angular[1]); angB0.zeroComponent<3>();
            hkVector4f angB1; angB1.setMul(ja1->m_angular[1], ja1->m_angular[1]); angB1.zeroComponent<3>();
            angB0.mul(invInertiaB);
            effm0.add(angB0);
            effm1.setMul(angA1, invInertiaA);
            angB1.mul(invInertiaB);
            effm1.add(angB1);
            sm.setAdd(invInertiaA, invInertiaB);
        }
        else
        {
            effm1.setMul(angA1, invInertiaA);
            sm = invInertiaA;
        }
        effm0.setW(sm);
        effm1.setW(sm);

        hkSimdFloat32 invEffm0;
        invEffm0.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, effm0.horizontalAdd<4>());
        hkSimdFloat32 invEffm1;
        invEffm1.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, effm1.horizontalAdd<4>());

        ja0->setEffMass(invEffm0);
        ja1->setEffMass(invEffm1);
    }

    template <int N, typename T>
    __forceinline void buildPairLinearJac_fromAxes(
        const hkRotationf& orientA, hkVector4fParameter invInertiaA,
        const hkRotationf& orientB, hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        hkVector4fParameter angAxisA0, hkVector4fParameter angAxisB0,
        hkVector4fParameter angAxisA1, hkVector4fParameter angAxisB1,
        T* __restrict ja0, T* __restrict ja1)
    {
        ja0->m_angular[0]._setRotatedInverseDir(orientA, angAxisA0);
        ja1->m_angular[0]._setRotatedInverseDir(orientA, angAxisA1);
        if (N == 0)
        {
            ja0->m_angular[1]._setRotatedInverseDir(orientB, angAxisB0);
            ja1->m_angular[1]._setRotatedInverseDir(orientB, angAxisB1);
        }
        else
        {
            ja0->m_angular[1].setZero();
            ja1->m_angular[1].setZero();
        }
        buildPairEffMass<N>(invInertiaA, invInertiaB, effmFactor, ja0, ja1);
    }

    template <int N, typename T>
    void buildPairLinearJac_sameDir(
        hkVector4fParameter comA, const hkRotationf& orientA, hkVector4fParameter invInertiaA,
        hkVector4fParameter comB, const hkRotationf& orientB, hkVector4fParameter invInertiaB,
        hkVector4fParameter position0, hkVector4fParameter position1, hkVector4fParameter direction,
        hkSimdFloat32Parameter effmFactor, T* __restrict ja0, T* __restrict ja1)
    {
        hkVector4f armA0; armA0.setSub(position0, comA);
        hkVector4f armA1; armA1.setSub(position1, comA);
        hkVector4f armB0; armB0.setSub(position0, comB);
        hkVector4f armB1; armB1.setSub(position1, comB);
        hkVector4f angAxisA0; angAxisA0.setCross(armA0, direction);
        hkVector4f angAxisA1; angAxisA1.setCross(armA1, direction);
        hkVector4f angAxisB0; angAxisB0.setCross(direction, armB0);
        hkVector4f angAxisB1; angAxisB1.setCross(direction, armB1);
        buildPairLinearJac_fromAxes<N>(orientA, invInertiaA, orientB, invInertiaB, effmFactor,
            angAxisA0, angAxisB0, angAxisA1, angAxisB1, ja0, ja1);
    }

    // src: PC_PDB_2019 0x1416c6c20
    template void buildPairLinearJac_sameDir<0, JacAngular>(
        hkVector4fParameter comA, const hkRotationf& orientA, hkVector4fParameter invInertiaA,
        hkVector4fParameter comB, const hkRotationf& orientB, hkVector4fParameter invInertiaB,
        hkVector4fParameter position0, hkVector4fParameter position1, hkVector4fParameter direction,
        hkSimdFloat32Parameter effmFactor, JacAngular* __restrict ja0, JacAngular* __restrict ja1);
}
}   // namespace ns_StreamContactSolver_buildPairLinearJac_sameDir_hknpStreamContactSolver_2
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416c6f80
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_StreamContactSolver_buildPairLinearJac_samePos_1_1_hkp1Lin2AngJacobian {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkp1Lin2AngJacobian
{
public:
    hkVector4f m_linear0;
    hkVector4f m_angular[2];

    inline void setEffMass(hkSimdFloat32Parameter effMass)
    {
        m_angular[0].setW(effMass);
    }
};

namespace StreamContactSolver
{
    struct JacAngular
    {
        hkVector4f m_angular[2];

        inline void setEffMass(hkSimdFloat32Parameter effMass)
        {
            m_angular[0].setW(effMass);
        }
    };

    template <int N, typename T>
    __forceinline void buildPairEffMass(
        hkVector4fParameter invInertiaA,
        hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        T* __restrict ja0,
        T* __restrict ja1)
    {
        hkVector4f angA0; angA0.setMul(ja0->m_angular[0], ja0->m_angular[0]); angA0.zeroComponent<3>();
        hkVector4f effm0; effm0.setMul(angA0, invInertiaA);
        hkVector4f angA1; angA1.setMul(ja1->m_angular[0], ja1->m_angular[0]); angA1.zeroComponent<3>();
        hkVector4f effm1;
        hkVector4f sm;
        if (N == 0)
        {
            hkVector4f angB0; angB0.setMul(ja0->m_angular[1], ja0->m_angular[1]); angB0.zeroComponent<3>();
            hkVector4f angB1; angB1.setMul(ja1->m_angular[1], ja1->m_angular[1]); angB1.zeroComponent<3>();
            angB0.mul(invInertiaB);
            effm0.add(angB0);
            effm1.setMul(angA1, invInertiaA);
            angB1.mul(invInertiaB);
            effm1.add(angB1);
            sm.setAdd(invInertiaA, invInertiaB);
        }
        else
        {
            effm1.setMul(angA1, invInertiaA);
            sm = invInertiaA;
        }
        effm0.setW(sm);
        effm1.setW(sm);

        hkSimdFloat32 invEffm0;
        invEffm0.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, effm0.horizontalAdd<4>());
        hkSimdFloat32 invEffm1;
        invEffm1.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, effm1.horizontalAdd<4>());

        ja0->setEffMass(invEffm0);
        ja1->setEffMass(invEffm1);
    }

    template <int N, typename T>
    __forceinline void buildPairLinearJac_fromAxes(
        const hkRotationf& orientA, hkVector4fParameter invInertiaA,
        const hkRotationf& orientB, hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        hkVector4fParameter angAxisA0, hkVector4fParameter angAxisB0,
        hkVector4fParameter angAxisA1, hkVector4fParameter angAxisB1,
        T* __restrict ja0, T* __restrict ja1)
    {
        ja0->m_angular[0]._setRotatedInverseDir(orientA, angAxisA0);
        ja1->m_angular[0]._setRotatedInverseDir(orientA, angAxisA1);
        if (N == 0)
        {
            ja0->m_angular[1]._setRotatedInverseDir(orientB, angAxisB0);
            ja1->m_angular[1]._setRotatedInverseDir(orientB, angAxisB1);
        }
        else
        {
            ja0->m_angular[1].setZero();
            ja1->m_angular[1].setZero();
        }
        buildPairEffMass<N>(invInertiaA, invInertiaB, effmFactor, ja0, ja1);
    }

    template <int N, int P, typename T>
    void buildPairLinearJac_samePos(
        hkVector4fParameter comA, const hkRotationf& orientA, hkVector4fParameter invInertiaA,
        hkVector4fParameter comB, const hkRotationf& orientB, hkVector4fParameter invInertiaB,
        hkVector4fParameter projDirA, hkSimdFloat32Parameter projDistA,
        hkVector4fParameter position, hkVector4fParameter direction0, hkVector4fParameter direction1,
        hkSimdFloat32Parameter effmFactor, T* __restrict ja0, T* __restrict ja1)
    {
        hkVector4f armA; armA.setSub(position, comA);
        if (P)
        {
            armA.addMul(projDirA, projDistA);
        }
        hkVector4f armB; armB.setSub(position, comB);
        hkVector4f angAxisA0; angAxisA0.setCross(armA, direction0);
        hkVector4f angAxisA1; angAxisA1.setCross(armA, direction1);
        hkVector4f angAxisB0; angAxisB0.setCross(direction0, armB);
        hkVector4f angAxisB1; angAxisB1.setCross(direction1, armB);
        buildPairLinearJac_fromAxes<N>(orientA, invInertiaA, orientB, invInertiaB, effmFactor,
            angAxisA0, angAxisB0, angAxisA1, angAxisB1, ja0, ja1);
    }

    // src: PC_PDB_2019 0x1416c6f80
    template void buildPairLinearJac_samePos<1, 1, hkp1Lin2AngJacobian>(
        hkVector4fParameter comA, const hkRotationf& orientA, hkVector4fParameter invInertiaA,
        hkVector4fParameter comB, const hkRotationf& orientB, hkVector4fParameter invInertiaB,
        hkVector4fParameter projDirA, hkSimdFloat32Parameter projDistA,
        hkVector4fParameter position, hkVector4fParameter direction0, hkVector4fParameter direction1,
        hkSimdFloat32Parameter effmFactor, hkp1Lin2AngJacobian* __restrict ja0, hkp1Lin2AngJacobian* __restrict ja1);
}
}   // namespace ns_StreamContactSolver_buildPairLinearJac_samePos_1_1_hkp1Lin2AngJacobian
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416c71b0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_StreamContactSolver_buildPairLinearJac_samePos_0_1_hkp1Lin2AngJacobian {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkp1Lin2AngJacobian
{
public:
    hkVector4f m_linear0;
    hkVector4f m_angular[2];

    inline void setEffMass(hkSimdFloat32Parameter effMass)
    {
        m_angular[0].setW(effMass);
    }
};

namespace StreamContactSolver
{
    struct JacAngular
    {
        hkVector4f m_angular[2];

        inline void setEffMass(hkSimdFloat32Parameter effMass)
        {
            m_angular[0].setW(effMass);
        }
    };

    template <int N, typename T>
    __forceinline void buildPairEffMass(
        hkVector4fParameter invInertiaA,
        hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        T* __restrict ja0,
        T* __restrict ja1)
    {
        hkVector4f angA0; angA0.setMul(ja0->m_angular[0], ja0->m_angular[0]); angA0.zeroComponent<3>();
        hkVector4f effm0; effm0.setMul(angA0, invInertiaA);
        hkVector4f angA1; angA1.setMul(ja1->m_angular[0], ja1->m_angular[0]); angA1.zeroComponent<3>();
        hkVector4f effm1;
        hkVector4f sm;
        if (N == 0)
        {
            hkVector4f angB0; angB0.setMul(ja0->m_angular[1], ja0->m_angular[1]); angB0.zeroComponent<3>();
            hkVector4f angB1; angB1.setMul(ja1->m_angular[1], ja1->m_angular[1]); angB1.zeroComponent<3>();
            angB0.mul(invInertiaB);
            effm0.add(angB0);
            effm1.setMul(angA1, invInertiaA);
            angB1.mul(invInertiaB);
            effm1.add(angB1);
            sm.setAdd(invInertiaA, invInertiaB);
        }
        else
        {
            effm1.setMul(angA1, invInertiaA);
            sm = invInertiaA;
        }
        effm0.setW(sm);
        effm1.setW(sm);

        hkSimdFloat32 invEffm0;
        invEffm0.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, effm0.horizontalAdd<4>());
        hkSimdFloat32 invEffm1;
        invEffm1.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, effm1.horizontalAdd<4>());

        ja0->setEffMass(invEffm0);
        ja1->setEffMass(invEffm1);
    }

    template <int N, typename T>
    __forceinline void buildPairLinearJac_fromAxes(
        const hkRotationf& orientA, hkVector4fParameter invInertiaA,
        const hkRotationf& orientB, hkVector4fParameter invInertiaB,
        hkSimdFloat32Parameter effmFactor,
        hkVector4fParameter angAxisA0, hkVector4fParameter angAxisB0,
        hkVector4fParameter angAxisA1, hkVector4fParameter angAxisB1,
        T* __restrict ja0, T* __restrict ja1)
    {
        ja0->m_angular[0]._setRotatedInverseDir(orientA, angAxisA0);
        ja1->m_angular[0]._setRotatedInverseDir(orientA, angAxisA1);
        if (N == 0)
        {
            ja0->m_angular[1]._setRotatedInverseDir(orientB, angAxisB0);
            ja1->m_angular[1]._setRotatedInverseDir(orientB, angAxisB1);
        }
        else
        {
            ja0->m_angular[1].setZero();
            ja1->m_angular[1].setZero();
        }
        buildPairEffMass<N>(invInertiaA, invInertiaB, effmFactor, ja0, ja1);
    }

    template <int N, int P, typename T>
    void buildPairLinearJac_samePos(
        hkVector4fParameter comA, const hkRotationf& orientA, hkVector4fParameter invInertiaA,
        hkVector4fParameter comB, const hkRotationf& orientB, hkVector4fParameter invInertiaB,
        hkVector4fParameter projDirA, hkSimdFloat32Parameter projDistA,
        hkVector4fParameter position, hkVector4fParameter direction0, hkVector4fParameter direction1,
        hkSimdFloat32Parameter effmFactor, T* __restrict ja0, T* __restrict ja1)
    {
        hkVector4f armA; armA.setSub(position, comA);
        if (P)
        {
            armA.addMul(projDirA, projDistA);
        }
        hkVector4f armB; armB.setSub(position, comB);
        hkVector4f angAxisA0; angAxisA0.setCross(armA, direction0);
        hkVector4f angAxisA1; angAxisA1.setCross(armA, direction1);
        hkVector4f angAxisB0; angAxisB0.setCross(direction0, armB);
        hkVector4f angAxisB1; angAxisB1.setCross(direction1, armB);
        buildPairLinearJac_fromAxes<N>(orientA, invInertiaA, orientB, invInertiaB, effmFactor,
            angAxisA0, angAxisB0, angAxisA1, angAxisB1, ja0, ja1);
    }

    // src: PC_PDB_2019 0x1416c71b0
    template void buildPairLinearJac_samePos<0, 1, hkp1Lin2AngJacobian>(
        hkVector4fParameter comA, const hkRotationf& orientA, hkVector4fParameter invInertiaA,
        hkVector4fParameter comB, const hkRotationf& orientB, hkVector4fParameter invInertiaB,
        hkVector4fParameter projDirA, hkSimdFloat32Parameter projDistA,
        hkVector4fParameter position, hkVector4fParameter direction0, hkVector4fParameter direction1,
        hkSimdFloat32Parameter effmFactor, hkp1Lin2AngJacobian* __restrict ja0, hkp1Lin2AngJacobian* __restrict ja1);
}
}   // namespace ns_StreamContactSolver_buildPairLinearJac_samePos_0_1_hkp1Lin2AngJacobian
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416c8020
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_StreamContactSolver_calcFrictionRhs_1 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hknpSolverInfo
{
    hkReal m_tau;                                   // 0x00
    hkReal m_frictionTau;                           // 0x04
    hkUint8 pad08[0x08];
    hkSimdFloat32 m_damping;                        // 0x10
    hkSimdFloat32 m_deltaTime;                      // 0x20
    hkSimdFloat32 m_invDeltaTime;                   // 0x30
    hkSimdFloat32 m_subStepDeltaTime;               // 0x40
    hkSimdFloat32 m_subStepInvDeltaTime;            // 0x50
    hkSimdFloat32 m_distanceToLinearTim;            // 0x60
    hkSimdFloat32 m_linearTimToDistance;            // 0x70
    hkSimdFloat32 m_collisionTolerance;             // 0x80
    hkSimdFloat32 m_unitScale;                      // 0x90
    hkSimdFloat32 m_collisionAccuracy;              // 0xa0
    hkReal m_maxApproachSpeedForHighQualitySolver;  // 0xb0
    int m_numSteps;                                 // 0xb4
    hkReal m_invNumSteps;                           // 0xb8
    int m_numMicroSteps;                            // 0xbc
    hkReal m_invNumMicroSteps;                      // 0xc0
    hkReal m_nominalGravityLength;                  // 0xc4
    hkReal m_expectedDeltaTime;                     // 0xc8
    hkUint32 m_stepSolveCount;                      // 0xcc
    hkVector4f m_globalAccelerationPerSubStep;      // 0xd0
    hkVector4f m_globalAccelerationPerStep;         // 0xe0
    hkVector4f m_integrateVelocityFactor;           // 0xf0
    hkVector4f m_invIntegrateVelocityFactor;        // 0x100
    hkSimdFloat32 m_rhsFactor;                      // 0x110
    hkSimdFloat32 m_frictionRhsFactor;              // 0x120
    hkReal m_dampDivTau;                            // 0x130
    hkReal m_tauDivDamp;                            // 0x134
    hkReal m_dampDivFrictionTau;                    // 0x138
    hkReal m_frictionTauDivDamp;                    // 0x13c
};

namespace StreamContactSolver
{
    template <int N>
    void calcFrictionRhs(const hknpSolverInfo& solverInfo,
        const hkVector4f& comA, const hkRotationf& orientA, const hkVector4f& prevLinVelA, const hkVector4f& prevAngVelA,
        const hkVector4f& comB, const hkRotationf& orientB, const hkVector4f& prevLinVelB, const hkVector4f& prevAngVelB,
        const hkVector4f& frictPoint, const hkVector4f& frictNormal, const hkVector4f& frictTan1, const hkVector4f& frictTan2,
        const hkSimdFloat32& frictRhsMultiplier, hkVector4f& ioRhsVec, hkVector4f& rhs)
    {
        hkVector4f armA; armA.setSub(frictPoint, comA);
        hkVector4f angVelA; angVelA._setRotatedDir(orientA, prevAngVelA);
        hkVector4f va; va.setCross(angVelA, armA);
        va.add(prevLinVelA);
        hkVector4f diffVel = va;
        if (N == 0)
        {
            hkVector4f armB; armB.setSub(frictPoint, comB);
            hkVector4f angVelB; angVelB._setRotatedDir(orientB, prevAngVelB);
            hkVector4f vb; vb.setCross(angVelB, armB);
            vb.add(prevLinVelB);
            diffVel.sub(vb);
            angVelA.sub(angVelB);
        }
        const hkSimdFloat32 oldAngRhs = ioRhsVec.getW();
        ioRhsVec.addMul(diffVel, solverInfo.m_deltaTime);
        ioRhsVec.mul(frictRhsMultiplier);
        hkVector4f planeRhsVec; planeRhsVec.setSubMul(ioRhsVec, frictNormal, ioRhsVec.dot<3>(frictNormal));
        const hkSimdFloat32 angRhs = (oldAngRhs + frictNormal.dot<3>(angVelA) * solverInfo.m_deltaTime) * frictRhsMultiplier;
        rhs.set(frictTan1.dot<3>(planeRhsVec), frictTan2.dot<3>(planeRhsVec), angRhs, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
        rhs.mul(solverInfo.m_frictionRhsFactor);
        ioRhsVec.setXYZ_W(planeRhsVec, angRhs);
    }

    // src: PC_PDB_2019 0x1416c8020
    template void calcFrictionRhs<1>(const hknpSolverInfo& solverInfo,
        const hkVector4f& comA, const hkRotationf& orientA, const hkVector4f& prevLinVelA, const hkVector4f& prevAngVelA,
        const hkVector4f& comB, const hkRotationf& orientB, const hkVector4f& prevLinVelB, const hkVector4f& prevAngVelB,
        const hkVector4f& frictPoint, const hkVector4f& frictNormal, const hkVector4f& frictTan1, const hkVector4f& frictTan2,
        const hkSimdFloat32& frictRhsMultiplier, hkVector4f& ioRhsVec, hkVector4f& rhs);
}
}   // namespace ns_StreamContactSolver_calcFrictionRhs_1
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416c9ab0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
namespace ns_StreamContactSolver_solve3dFrictionOrig_1 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define g_vectorfConstants g_vectorfConstants_2
struct hknpManifoldCollisionCache;

struct hknpStreamContactJacobian {
  hkUint8 m_type, m_flags, m_numPoints, m_frictionType, m_modTypes, m_manifoldType, m_clipImpulseFraction,
      m_padding0;
  hkUint32 m_bodyA, m_bodyB, m_solverVelIdA, m_solverVelIdB;
  float m_clipMaxImpulse;
  hkUint32 m_padding1;
  hkVector4f m_normal;
  hkPackedUnitVector<3> m_contactPlaneNormal;
  hkUint16 m_padding2;
  hknpManifoldCollisionCache *m_manifoldCache;
};
struct hknpSolverStep {
  hkPadSpu<int> m_currentStep;
  hkSimdFloat32 m_intregratePositionFactor;
  hkPadSpu<int> m_flags;
};
class hkp1Lin2AngJacobian {
public:
  hkVector4f m_linear0, m_angular[2];
};
class hkp2AngJacobian {
public:
  hkVector4f m_angular[2];
};
extern const int StreamContactSolver_sizeoOfJacFriction_frictionDataSize[];
struct hknpSolverVelocity;
namespace StreamContactSolver {
struct Jac3dFriction {
  hkp1Lin2AngJacobian m_jacDir0, m_jacDir1;
  hkp2AngJacobian m_jacAng;
  float m_invJac01, m_maxImpulse, m_contactRadius, m_iterativeFriction;
};
struct ModifierHeader {
  unsigned m_enabledModifiers;
  unsigned char m_hasExtraHeader;
  unsigned char m_reserved[11];
};
struct SolveStateHdr {
  float frictionFraction, firstNormalImpulse;
};
struct PairVelocities {
  hkVector4f m_angVelA, m_angVelB, m_linVelA, m_linVelB;
};
struct VelocityAccumulator : PairVelocities {
  hkVector4f m_invMassA, m_invMassB;
  hknpSolverVelocity *m_velA, *m_velB;
  hkSimdFloat32 m_iterSumImpulses;
};
static __forceinline void linearVelocity(hkSimdFloat32 &out, hkVector4fParameter linear,
                                         hkVector4fParameter angular, hkVector4fParameter linearA,
                                         hkVector4fParameter angularA) {
  hkVector4f velocity;
  velocity.setMul(angular, angularA);
  velocity.addMul(linear, linearA);
  out = velocity.horizontalAdd<3>();
}
static __forceinline void spinVelocity(hkSimdFloat32 &out, hkVector4fParameter angular,
                                       hkVector4fParameter angularA) {
  hkVector4f velocity;
  velocity.setMul(angular, angularA);
  out = velocity.horizontalAdd<3>();
}
static __forceinline void calc3dFrictionVelDiffs(const hknpSolverStep &step,
                                                 const hknpStreamContactJacobian *jh, const Jac3dFriction *jf,
                                                 const VelocityAccumulator &accum, hkSimdFloat32 &dv0,
                                                 hkSimdFloat32 &dv1, hkSimdFloat32 &dva) {
  const hkVector4f linearA(accum.m_linVelA.m_quad);
  const bool hasSurface = (jh->m_modTypes & 2) != 0;
  if (hasSurface) {
    const int offset = (jh->m_numPoints + 2) * 32 + StreamContactSolver_sizeoOfJacFriction_frictionDataSize[jh->m_frictionType];
    const ModifierHeader *header =
        reinterpret_cast<const ModifierHeader *>(reinterpret_cast<const char *>(jh) + offset);
    const hkVector4f &surface = *reinterpret_cast<const hkVector4f *>(reinterpret_cast<const char *>(header) +
                                                                      (header->m_hasExtraHeader ? 16 : 0));
    const hkVector4f &angularA = accum.m_angVelA;
    dv0 = jf->m_jacDir0.m_linear0.getComponent<3>();
    dv1 = jf->m_jacDir1.m_linear0.getComponent<3>();
    dva = jf->m_jacAng.m_angular[1].getComponent<3>();
    dv0.addMul(surface.getComponent<0>(), step.m_intregratePositionFactor);
    dv1.addMul(surface.getComponent<1>(), step.m_intregratePositionFactor);
    dva.addMul(surface.getComponent<2>(), step.m_intregratePositionFactor);
    hkSimdFloat32 velocity0;
    linearVelocity(velocity0, jf->m_jacDir0.m_linear0, jf->m_jacDir0.m_angular[0], linearA, angularA);
    dv0.sub(velocity0);
    hkSimdFloat32 velocity1;
    linearVelocity(velocity1, jf->m_jacDir1.m_linear0, jf->m_jacDir1.m_angular[0], linearA, angularA);
    dv1.sub(velocity1);
    hkSimdFloat32 velocity2;
    spinVelocity(velocity2, jf->m_jacAng.m_angular[0], angularA);
    dva.sub(velocity2);
  } else {
    const hkVector4f &angularA = accum.m_angVelA;
    dv0 = jf->m_jacDir0.m_linear0.getComponent<3>();
    dv1 = jf->m_jacDir1.m_linear0.getComponent<3>();
    dva = jf->m_jacAng.m_angular[1].getComponent<3>();
    hkSimdFloat32 velocity0;
    linearVelocity(velocity0, jf->m_jacDir0.m_linear0, jf->m_jacDir0.m_angular[0], linearA, angularA);
    dv0.sub(velocity0);
    hkSimdFloat32 velocity1;
    linearVelocity(velocity1, jf->m_jacDir1.m_linear0, jf->m_jacDir1.m_angular[0], linearA, angularA);
    dv1.sub(velocity1);
    hkSimdFloat32 velocity2;
    spinVelocity(velocity2, jf->m_jacAng.m_angular[0], angularA);
    dva.sub(velocity2);
  }
}
template <int STATIC_B>
void solve3dFrictionOrig(const hknpSolverStep &, const hknpStreamContactJacobian *, const Jac3dFriction *,
                         const hkSimdFloat32 &, VelocityAccumulator &, SolveStateHdr *);
// src: PC_PDB_2019 0x1416c9ab0
template <>
void solve3dFrictionOrig<1>(const hknpSolverStep &step, const hknpStreamContactJacobian *jh,
                            const Jac3dFriction *jf, const hkSimdFloat32 &maxImpulse,
                            VelocityAccumulator &accum, SolveStateHdr *state) {
  hkSimdFloat32 dv0, dv1, dva;
  calc3dFrictionVelDiffs(step, jh, jf, accum, dv0, dv1, dva);
  const hkSimdFloat32 invJac01 = hkSimdFloat32::fromFloat(jf->m_invJac01);
  hkSimdFloat32 imp1 = jf->m_jacDir1.m_angular[1].getComponent<3>() * dv1;
  hkSimdFloat32 imp0 = jf->m_jacDir0.m_angular[1].getComponent<3>() * dv0;
  imp0.add(invJac01 * dv1);
  imp1.add(invJac01 * dv0);
  hkSimdFloat32 angularImp = jf->m_jacAng.m_angular[0].getComponent<3>() * dva;
  const hkSimdFloat32 impSquared = imp0 * imp0 + imp1 * imp1 + angularImp * angularImp;
  const hkSimdFloat32 maxSquared = maxImpulse * maxImpulse;
  if (impSquared.isGreater(maxSquared)) {
    if (maxSquared.isEqualZero()) {
      state->frictionFraction = 0;
      return;
    }

    hkSimdFloat32 frictionRadius;
    frictionRadius.load<1>(&jf->m_contactRadius);
    hkSimdFloat32 angVel = frictionRadius * dva;
    hkSimdFloat32 linVelSqr = (dv1 * dv1 + dv0 * dv0) * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
    hkSimdFloat32 relLinFrictionImportance;
    relLinFrictionImportance.setDiv<HK_ACC_12_BIT, HK_DIV_SET_HIGH>(linVelSqr, angVel * angVel);
    relLinFrictionImportance.setMin(relLinFrictionImportance, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    relLinFrictionImportance.setMax(relLinFrictionImportance,
                                    hkSimdFloat32::getConstant<HK_QUADREAL_INV_15>());
    const hkSimdFloat32 sumSqrLinFrictionImpulses = imp0 * imp0 + imp1 * imp1;
    hkSimdFloat32 linFrictionMultiplier =
        sumSqrLinFrictionImpulses.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_IGNORE>();
    hkSimdFloat32 relAngFrictionImportance;
    relAngFrictionImportance.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_1>() - relLinFrictionImportance,
                                    hkSimdFloat32::getConstant<HK_QUADREAL_INV_15>());
    const hkSimdFloat32 maxAngFriction = relAngFrictionImportance * maxImpulse;
    linFrictionMultiplier.mul(maxImpulse * relLinFrictionImportance);
    hkSimdFloat32 angFrictionImpulse;
    angFrictionImpulse.setAbs(angularImp);
    hkSimdFloat32 angFrictionMultiplier;
    angFrictionMultiplier.setDiv<HK_ACC_12_BIT, HK_DIV_SET_HIGH>(maxAngFriction, angFrictionImpulse);
    linFrictionMultiplier.setMin(hkSimdFloat32::getConstant<HK_QUADREAL_1>(), linFrictionMultiplier);
    angFrictionMultiplier.setMin(hkSimdFloat32::getConstant<HK_QUADREAL_1>(), angFrictionMultiplier);
    imp0.mul(linFrictionMultiplier);
    imp1.mul(linFrictionMultiplier);
    angularImp.mul(angFrictionMultiplier);
    if (step.m_flags.val() & 2) {
      hkSimdFloat32 minMultiplier, maxMultiplier, multiplier;
      minMultiplier.setMin(linFrictionMultiplier, angFrictionMultiplier);
      maxMultiplier.setMax(linFrictionMultiplier, angFrictionMultiplier);
      multiplier.setMin(minMultiplier * hkSimdFloat32::getConstant<HK_QUADREAL_15>(), maxMultiplier);
      multiplier.store<1>(&state->frictionFraction);
    }
  } else {
    state->frictionFraction = 1;
  }

  hkSimdFloat32 contactRadius;
  contactRadius.load<1>(&jf->m_contactRadius);
  angularImp.m_real = _mm_mul_ps(angularImp.m_real, contactRadius.m_real);

  {
    const hkVector4f mass(_mm_load_ps(accum.m_invMassA.m_quad.m128_f32));
    hkVector4f spin;
    spin.setMul(mass, jf->m_jacDir0.m_angular[0]);
    hkVector4f linear;
    linear.setMul(jf->m_jacDir0.m_linear0, mass.getComponent<3>());
    accum.m_linVelA.addMul(linear, imp0);
    accum.m_angVelA.m_quad = _mm_add_ps(accum.m_angVelA.m_quad, _mm_mul_ps(imp0.m_real, spin.m_quad));
  }

  {
    const hkVector4f &mass = accum.m_invMassA;
    hkVector4f spin;
    spin.setMul(mass, jf->m_jacDir1.m_angular[0]);
    hkVector4f linear;
    linear.setMul(jf->m_jacDir1.m_linear0, mass.getComponent<3>());
    accum.m_linVelA.addMul(linear, imp1);
    accum.m_angVelA.m_quad = _mm_add_ps(accum.m_angVelA.m_quad, _mm_mul_ps(imp1.m_real, spin.m_quad));
  }

  const __m128 angular = _mm_mul_ps(jf->m_jacAng.m_angular[0].m_quad, accum.m_invMassA.m_quad);
  accum.m_angVelA.m_quad = _mm_add_ps(accum.m_angVelA.m_quad, _mm_mul_ps(angularImp.m_real, angular));
}
} // namespace StreamContactSolver
}   // namespace ns_StreamContactSolver_solve3dFrictionOrig_1
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1416cc780
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_StreamContactSolver_solveContactNormals_1_1_0_1_1_1 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpCsUint8Reader;
class hknpManifoldCollisionCache;
struct hknpSolverVelocity;

// src: PC_PDB_2019 0x1416cc780
struct hknpBodyId
{
    unsigned int value;
};

struct hknpStreamContactJacobian
{
    unsigned char m_type;
    unsigned char m_flags;
    unsigned char m_numPoints;
    unsigned char m_frictionType;
    unsigned char m_modTypes;
    unsigned char m_manifoldType;
    unsigned char m_clipImpulseFraction;
    unsigned char m_padding0;
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    unsigned int m_solverVelIdA;
    unsigned int m_solverVelIdB;
    float m_clipMaxImpulse;
    unsigned int m_padding1;
    hkVector4f m_normal;
    hkPackedUnitVector<3> m_contactPlaneNormal;
    unsigned short m_padding2;
    hknpManifoldCollisionCache* m_manifoldCache;
};

namespace StreamContactSolver
{
    // src: PC_PDB_2019 0x1416cd8f0
    struct JacAngular
    {
        hkVector4f m_angularA;
        hkVector4f m_angularB;
    };

    // src: reasoned: the accumulator's pair of velocities for the two bodies.
    struct PairVelocities
    {
        hkVector4f m_angularVelA;
        hkVector4f m_angularVelB;
        hkVector4f m_linearVelA;
        hkVector4f m_linearVelB;
    };

    // src: PC_PDB_2019 0x1416cc780
    struct VelocityAccumulator : PairVelocities
    {
        hkVector4f m_invMassA;
        hkVector4f m_invMassB;
        hknpSolverVelocity* m_velA;
        hknpSolverVelocity* m_velB;
        hkSimdFloat32 m_iterSumImpulses;
    };

    struct ImpulseClipper
    {
        hkSimdFloat32 maxImpulseThreshold;
        hkSimdFloat32 maxImpulseToAppply;
        float sumUnclipped;
        float sumClipped;
        unsigned int wasClipped;
        bool hasModifier;
        bool enableSticky;
    };

    struct SolveStateHdr
    {
        float frictionFraction;
        float firstNormalImpulse;
    };

    struct ConvergeState
    {
        hkSimdFloat32 maxDv;
    };

    struct Stats;

    template <int, int, int, int, int, int>
    void solveContactNormals(hknpCsUint8Reader&, const hknpStreamContactJacobian*,
                             VelocityAccumulator&, ImpulseClipper&, SolveStateHdr*,
                             ConvergeState&, Stats&);

    // src: PC_PDB_2019 0x1416cc780
    template <>
    void solveContactNormals<1, 1, 0, 1, 1, 1>(
        hknpCsUint8Reader& reader, const hknpStreamContactJacobian* jh,
        VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state,
        ConvergeState& converge, Stats& stats)
    {
        const JacAngular* point =
            reinterpret_cast<const JacAngular*>(jh + 1);
        for (int pointIndex = 0; pointIndex < jh->m_numPoints; ++pointIndex, ++point)
        {
            float& normalImpulse = (&state->firstNormalImpulse)[pointIndex];
            hkVector4f projectedVelocity;
            projectedVelocity.setMul(accum.m_angularVelA, point->m_angularA);
            projectedVelocity.addMul(jh->m_normal, accum.m_linearVelA);
            hkSimdFloat32 dv;
            dv.setSub(point->m_angularB.getComponent<3>(), projectedVelocity.horizontalAdd<3>());
            converge.maxDv.setMax(converge.maxDv, dv);

            hkSimdFloat32 previousImpulse = hkSimdFloat32::fromFloat(normalImpulse);
            hkSimdFloat32 active;
            active.setMax(previousImpulse, dv);
            if (active.isGreaterZero())
            {
                hkSimdFloat32 impulse;
                impulse.setMul(point->m_angularA.getComponent<3>(), dv);
                hkSimdFloat32 minImpulse;
                minImpulse.setZero();
                if (clipper.enableSticky)
                {
                    minImpulse.sub(previousImpulse);
                }
                impulse.setMax(minImpulse, impulse);

                const hkSimdFloat32 unclipped = impulse;
                const hkSimdFloat32 limit = clipper.maxImpulseToAppply;
                clipper.wasClipped |= unclipped.isGreater(clipper.maxImpulseThreshold);
                const hkVector4fComparison exceeds = unclipped.greater(clipper.maxImpulseThreshold);
                hkSimdFloat32 clippedImpulse;
                clippedImpulse.m_real = _mm_or_ps(_mm_and_ps(limit.m_real, exceeds.m_mask),
                                                  _mm_andnot_ps(exceeds.m_mask, unclipped.m_real));
                hkSimdFloat32 clippedSum, unclippedSum;
                unclippedSum = hkSimdFloat32::fromFloat(clipper.sumUnclipped);
                unclippedSum.add(unclipped);
                clippedSum.load<1>(&clipper.sumClipped);
                clippedSum.add(clippedImpulse);
                unclippedSum.store<1>(&clipper.sumUnclipped);
                clippedSum.store<1>(&clipper.sumClipped);
                previousImpulse.add(clippedImpulse);
                previousImpulse.store<1>(&normalImpulse);

                hkVector4f scaledImpulse;
                scaledImpulse.setMul(accum.m_invMassA, clippedImpulse);
                accum.m_linearVelA.addMul(jh->m_normal, scaledImpulse.getComponent<3>());
                accum.m_angularVelA.addMul(scaledImpulse, point->m_angularA);
                accum.m_iterSumImpulses.add(clippedImpulse);
            }
        }
    }
}
}   // namespace ns_StreamContactSolver_solveContactNormals_1_1_0_1_1_1
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416cca40
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_StreamContactSolver_solveContactNormals_1_1_0_1_0_1 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 0x1416cca40
class hknpCsUint8Reader;
class hknpSolverVelocity;
struct hknpManifoldCollisionCache;

// src: reasoned storage for the two body IDs.
struct hknpBodyId
{
    hkUint32 m_value;
};

// src: PC_PDB_2019 0x1416cca40
struct hknpStreamContactJacobian
{
    unsigned char m_type;
    unsigned char m_flags;
    unsigned char m_numPoints;
    unsigned char m_frictionType;
    unsigned char m_modTypes;
    unsigned char m_manifoldType;
    unsigned char m_clipImpulseFraction;
    unsigned char m_padding0;
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    unsigned int m_solverVelIdA;
    unsigned int m_solverVelIdB;
    float m_clipMaxImpulse;
    unsigned int m_padding1;
    hkVector4f m_normal;
    hkPackedUnitVector<3> m_contactPlaneNormal;
    unsigned short m_padding2;
    hknpManifoldCollisionCache* m_manifoldCache;
};

namespace StreamContactSolver
{
    struct JacAngular
    {
        // src: reasoned names from the angular Jacobian and its packed scalars.
        hkVector4f angularA;
        hkVector4f angularB;
    };

    struct PairVelocities
    {
        // src: reasoned names from the two bodies' angular and linear velocities.
        hkVector4f angularA;
        hkVector4f angularB;
        hkVector4f linearA;
        hkVector4f linearB;
    };

    struct VelocityAccumulator : PairVelocities
    {
        hkVector4f m_invMassA;
        hkVector4f m_invMassB;
        hknpSolverVelocity* m_velA;
        hknpSolverVelocity* m_velB;
        hkSimdFloat32 m_iterSumImpulses;
    };

    struct ImpulseClipper
    {
        hkSimdFloat32 maxImpulseThreshold;
        hkSimdFloat32 maxImpulseToAppply;
        float sumUnclipped;
        float sumClipped;
        unsigned int wasClipped;
        bool hasModifier;
        bool enableSticky;
    };

    struct SolveStateHdr
    {
        float frictionFraction;
        float firstNormalImpulse;
    };

    struct ConvergeState
    {
        hkSimdFloat32 maxDv;
    };

    struct Stats;

    template <bool, bool, bool, bool, bool, bool>
    void solveContactNormals(hknpCsUint8Reader& reader, const hknpStreamContactJacobian* jh,
        VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state,
        ConvergeState& converge, Stats& stats);

    // src: PC_PDB_2019 0x1416cca40
    template <>
    void solveContactNormals<true, true, false, true, false, true>(hknpCsUint8Reader&,
        const hknpStreamContactJacobian* jh, VelocityAccumulator& accum, ImpulseClipper& clipper,
        SolveStateHdr* state, ConvergeState& converge, Stats&)
    {
        // The angular Jacobians follow the contact header.
        const JacAngular* points = reinterpret_cast<const JacAngular*>(jh + 1);

        for (int index = 0; index < jh->m_numPoints; ++index)
        {
            const JacAngular& point = points[index];
            hkVector4f projectedVelocity;
            projectedVelocity.setMul(accum.angularA, point.angularA);
            projectedVelocity.addMul(accum.linearA, jh->m_normal);

            // Q14: Keep the zero initialization between the projection and its reduction.
            hkSimdFloat32 zero;
            zero.setZero();
            const hkSimdFloat32 dv = point.angularB.getComponent<3>() - projectedVelocity.horizontalAdd<3>();
            converge.maxDv.setMax(converge.maxDv, dv);

            // The normal impulses are packed starting at the first impulse.
            float& normalImpulse = (&state->firstNormalImpulse)[index];
            hkSimdFloat32 previousImpulse;
            previousImpulse.load<1>(&normalImpulse);
            hkSimdFloat32 activity;
            activity.setMax(previousImpulse, dv);
            if (activity.isGreater(zero))
            {
                hkSimdFloat32 impulse = point.angularA.getComponent<3>() * dv;
                hkSimdFloat32 minImpulse;
                minImpulse = zero;
                if (clipper.enableSticky)
                    minImpulse.sub(previousImpulse);
                impulse.setMax(minImpulse, impulse);
                (previousImpulse + impulse).store<1>(&normalImpulse);

                hkVector4f velocityImpulse = accum.m_invMassA;
                velocityImpulse.mul(impulse);
                const hkSimdFloat32 linearImpulse = velocityImpulse.getComponent<3>();
                accum.linearA.addMul(linearImpulse, jh->m_normal);
                velocityImpulse.mul(point.angularA);
                accum.angularA.add(velocityImpulse);
                accum.m_iterSumImpulses.add(impulse);
            }
        }
    }
}
}   // namespace ns_StreamContactSolver_solveContactNormals_1_1_0_1_0_1
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416ccf60
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_StreamContactSolver_solveContactNormals_1_0_0_1_0_1 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpCsUint8Reader;
struct hknpBodyIdBaseDiscriminant;
struct hknpManifoldCollisionCache;
struct hknpSolverVelocity;

struct hknpBodyId : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
};

struct hknpStreamContactJacobian
{
    unsigned char m_type;
    unsigned char m_flags;
    unsigned char m_numPoints;
    unsigned char m_frictionType;
    unsigned char m_modTypes;
    unsigned char m_manifoldType;
    unsigned char m_clipImpulseFraction;
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    unsigned int m_solverVelIdA;
    unsigned int m_solverVelIdB;
    float m_clipMaxImpulse;
    hkVector4f m_normal;
    hkPackedUnitVector<3> m_contactPlaneNormal;
    hknpManifoldCollisionCache* m_manifoldCache;
};

namespace StreamContactSolver
{
    struct JacAngular
    {
        hkVector4f m_angular[2];
    };

    struct PairVelocities
    {
        hkVector4f uiUnknown00;  // meaning unknown
        hkVector4f uiUnknown10;  // meaning unknown
        hkVector4f uiUnknown20;  // meaning unknown
        hkVector4f uiUnknown30;  // meaning unknown
    };

    struct VelocityAccumulator : public PairVelocities
    {
        hkVector4f m_invMassA;
        hkVector4f m_invMassB;
        hknpSolverVelocity* m_velA;
        hknpSolverVelocity* m_velB;
        hkSimdFloat32 m_iterSumImpulses;
    };

    struct ImpulseClipper
    {
        hkSimdFloat32 maxImpulseThreshold;
        hkSimdFloat32 maxImpulseToAppply;
        float sumUnclipped;
        float sumClipped;
        unsigned int wasClipped;
        bool hasModifier;
        bool enableSticky;
    };

    struct SolveStateHdr
    {
        float frictionFraction;
        float firstNormalImpulse;
    };

    struct ConvergeState
    {
        hkSimdFloat32 maxDv;
    };

    struct Stats;

    template <int, int, int, int, int, int>
    void solveContactNormals(hknpCsUint8Reader& reader, const hknpStreamContactJacobian* jh,
        VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state,
        ConvergeState& converge, Stats& stats);

    // src: PC_PDB_2019 0x1416ccf60
    template <>
    void solveContactNormals<1, 0, 0, 1, 0, 1>(hknpCsUint8Reader&,
        const hknpStreamContactJacobian* jh, VelocityAccumulator& accum,
        ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats&)
    {
        int pi = 0;
        // The angular Jacobians follow the contact header.
        const JacAngular* point = reinterpret_cast<const JacAngular*>(jh + 1);
        if (jh->m_numPoints > 0)
        do
        {
            hkVector4f angularA;
            angularA.setMul(point->m_angular[0], accum.uiUnknown00);
            hkVector4f linear;
            linear.setSub(accum.uiUnknown20, accum.uiUnknown30);
            linear.mul(jh->m_normal);
            hkVector4f angularB;
            angularB.setMul(point->m_angular[1], accum.uiUnknown10);
            hkVector4f projected;
            projected.setAdd(angularA, angularB);
            projected.add(linear);
            const hkSimdFloat32 dv = point->m_angular[1].getComponent<3>() - projected.horizontalAdd<3>();
            converge.maxDv.setMax(converge.maxDv, dv);

            // The normal impulses are contiguous starting at firstNormalImpulse.
            float& normalImpulse = (&state->firstNormalImpulse)[pi];
            hkSimdFloat32 impulse;
            impulse.load<1>(&normalImpulse);
            hkSimdFloat32 activity;
            activity.setMax(impulse, dv);

            hkSimdFloat32 zero;
            zero.setZero();
            if (activity.isGreater(zero))
            {
                hkSimdFloat32 impulseApplied = point->m_angular[0].getComponent<3>() * dv;
                hkSimdFloat32 minimum;  // Q14: assign separately in both branches to keep the minimum in a SIMD register.
                if (clipper.enableSticky)
                    minimum.setSub(zero, impulse);
                else
                    minimum.setZero();
                impulseApplied.setMax(minimum, impulseApplied);
                impulse = impulse + impulseApplied;
                impulse.store<1>(&normalImpulse);

                hkVector4f impB = accum.m_invMassB;
                impB.mul(impulseApplied);
                hkVector4f impA = accum.m_invMassA;
                impA.mul(impulseApplied);
                accum.uiUnknown20.addMul(jh->m_normal, impA.getW());
                accum.uiUnknown30.subMul(jh->m_normal, impB.getW());
                impA.mul(point->m_angular[0]);
                accum.uiUnknown00.add(impA);
                hkVector4f& impBRef = impB;
                impBRef.mul(point->m_angular[1]);
                accum.uiUnknown10.setAdd(accum.uiUnknown10, impBRef);
                accum.m_iterSumImpulses.add(impulseApplied);
            }
            ++pi;
            ++point;
        } while (pi < jh->m_numPoints);
    }
}
}   // namespace ns_StreamContactSolver_solveContactNormals_1_0_0_1_0_1
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416cd1c0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_StreamContactSolver_solveContactNormalsConverge_1_1_0_1_1 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hknpBodyId
{
    hkUint32 m_serialAndIndex;
};

struct hknpManifoldCollisionCache;
struct hknpSolverVelocity;

struct hknpStreamContactJacobian
{
    hkUint8 m_type;
    hkUint8 m_flags;
    hkUint8 m_numPoints;
    hkUint8 m_frictionType;
    hkUint8 m_modTypes;
    hkUint8 m_manifoldType;
    hkUint8 m_clipImpulseFraction;
    hkUint8 m_padding0;
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    hkUint32 m_solverVelIdA;
    hkUint32 m_solverVelIdB;
    hkReal m_clipMaxImpulse;
    hkUint32 m_padding1;
    hkVector4f m_normal;
    hkPackedUnitVector<3> m_contactPlaneNormal;
    hkUint16 m_padding2;
    hknpManifoldCollisionCache* m_manifoldCache;
};

class hknpCsUint8Reader;

namespace StreamContactSolver
{
    struct JacAngular
    {
        hkVector4f m_angular[2];

        hkSimdFloat32 getEffMass() const { return m_angular[0].getW(); }
        hkSimdFloat32 getRhs() const { return m_angular[1].getW(); }
    };

    struct PairVelocities
    {
        hkVector4f m_angVelA;
        hkVector4f m_angVelB;
        hkVector4f m_linVelA;
        hkVector4f m_linVelB;
    };

    struct VelocityAccumulator : public PairVelocities
    {
        hkVector4f m_invMassA;
        hkVector4f m_invMassB;
        hknpSolverVelocity* m_velA;
        hknpSolverVelocity* m_velB;
        hkSimdFloat32 m_iterSumImpulses;
    };

    struct ImpulseClipper
    {
        hkSimdFloat32 maxImpulseThreshold;
        hkSimdFloat32 maxImpulseToAppply;
        float sumUnclipped;
        float sumClipped;
        unsigned int wasClipped;
        bool hasModifier;
        bool enableSticky;

        void clipBelow(const hkSimdFloat32& prevImpulse, hkSimdFloat32& impulse) const
        {
            hkSimdFloat32 minImpulse;
            minImpulse.setZero();
            if (enableSticky)
            {
                minImpulse.sub(prevImpulse);
            }
            impulse.setMax(minImpulse, impulse);
        }

        void clipAbove(hkSimdFloat32& impulse)
        {
            wasClipped |= impulse.isGreater(maxImpulseThreshold);
            hkSimdFloat32 sc;
            sc.load<1>(&sumClipped);
            hkSimdFloat32 suc;
            suc.load<1>(&sumUnclipped);
            suc.add(impulse);
            hkVector4fComparison over = maxImpulseThreshold.less(impulse);
            impulse.setSelect(over, maxImpulseToAppply, impulse);
            sc.add(impulse);
            suc.store<1>(&sumUnclipped);
            sc.store<1>(&sumClipped);
        }

        template <int CLIP_ABOVE>
        void clip(const hkSimdFloat32& prevImpulse, hkSimdFloat32& impulse)
        {
            clipBelow(prevImpulse, impulse);
            if (CLIP_ABOVE)
            {
                clipAbove(impulse);
            }
        }
    };

    struct SolveStateHdr
    {
        float frictionFraction;
        float firstNormalImpulse;

        float* normalImpulse(int pi) { return &firstNormalImpulse + pi; }
    };

    struct ConvergeState
    {
        hkSimdFloat32 maxDv;

        void update(const hkSimdFloat32& dv) { maxDv.setMax(maxDv, dv); }
        void reset(hkSimdFloat32Parameter z) { maxDv = z; }
    };

    struct Stats
    {
        hkUint32 m_pad;
    };

    template <int SINGLE_BODY>
    inline hkSimdFloat32 calcNormalVelDiff(const hkVector4f& normal, const JacAngular* aj, const hkVector4f& linVelA, const hkVector4f& angVelA, const hkVector4f& linVelB, const hkVector4f& angVelB)
    {
        hkVector4f a;
        a.setMul(angVelA, aj->m_angular[0]);
        hkVector4f c;
        if (SINGLE_BODY)
        {
            c.setMul(linVelA, normal);
        }
        else
        {
            hkVector4f b;
            b.setMul(angVelB, aj->m_angular[1]);
            c.setSub(linVelA, linVelB);
            c.mul(normal);
            a.add(b);
        }
        a.add(c);
        return a.horizontalAdd<3>();
    }

    template <int SINGLE_BODY>
    inline hkSimdFloat32 calcNormalVelDiff(const hknpStreamContactJacobian* jh, const JacAngular* aj, VelocityAccumulator& accum)
    {
        return aj->getRhs() - calcNormalVelDiff<SINGLE_BODY>(jh->m_normal, aj, accum.m_linVelA, accum.m_angVelA, accum.m_linVelB, accum.m_angVelB);
    }

    template <int SINGLE_BODY>
    inline void applyImpulseBroadscast(const hkSimdFloat32& impulse, const hkVector4f& linear, const hkVector4f& angJacA, const hkVector4f& angJacB, VelocityAccumulator& accum)
    {
        hkVector4f impA;
        hkVector4f impB;
        impB.setMul(accum.m_invMassB, impulse);
        impA.setMul(accum.m_invMassA, impulse);
        if (SINGLE_BODY)
        {
            accum.m_linVelA.addMul(impA.getComponent<3>(), linear);
            accum.m_angVelA.addMul(impA, angJacA);
        }
        else
        {
            accum.m_linVelA.addMul(impA.getComponent<3>(), linear);
            accum.m_linVelB.subMul(impB.getComponent<3>(), linear);
            impB.mul(angJacB);
            accum.m_angVelA.addMul(impA, angJacA);
            impB.add(accum.m_angVelB);
            accum.m_angVelB = impB;
        }
        accum.m_iterSumImpulses.add(impulse);
    }

    template <int CLIP_ABOVE>
    inline void clipAndStoreImpulse(ImpulseClipper& clipper, hkSimdFloat32& impulse, float* prevImpulseMem)
    {
        hkSimdFloat32 prevImpulse;
        prevImpulse.load<1>(prevImpulseMem);
        clipper.clip<CLIP_ABOVE>(prevImpulse, impulse);
        hkSimdFloat32 impulseApplied;
        impulseApplied.setAdd(prevImpulse, impulse);
        impulseApplied.store<1>(prevImpulseMem);
    }

    template <int BODY_A_ONLY, int NORMAL_MODE, int CLIP_ABOVE, int UPDATE_CONVERGE>
    __forceinline void solveNormal(const hknpStreamContactJacobian* header, const JacAngular* aj, int pi, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats)
    {
        (void)stats;
        hkSimdFloat32 dv = calcNormalVelDiff<BODY_A_ONLY>(header, aj, accum);
        if (UPDATE_CONVERGE)
        {
            converge.update(dv);
        }
        hkSimdFloat32 impulse;
        impulse.load<1>(state->normalImpulse(pi));
        hkSimdFloat32 checkdv;
        checkdv.setMax(impulse, dv);
        if (!checkdv.isLessEqualZero())
        {
            impulse = aj->getEffMass() * dv;
            clipAndStoreImpulse<CLIP_ABOVE>(clipper, impulse, state->normalImpulse(pi));
            applyImpulseBroadscast<BODY_A_ONLY>(impulse, header->m_normal, aj->m_angular[0], aj->m_angular[1], accum);
        }
    }

    template <int A, int B, int C, int D, int E>
    void solveContactNormalsConverge(hknpCsUint8Reader& reader, const hknpStreamContactJacobian* jh, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats);

    // src: PC_PDB_2019 0x1416cd1c0
    template <>
    void solveContactNormalsConverge<1, 1, 0, 1, 1>(hknpCsUint8Reader& reader, const hknpStreamContactJacobian* jh, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats)
    {
        hkSimdFloat32 z;
        z.setZero();
        converge.reset(z);
        int iter = 0;
        do
        {
            const JacAngular* aj = reinterpret_cast<const JacAngular*>(jh + 1);
            for (int pi = 0; pi < jh->m_numPoints; pi++, aj++)
            {
                solveNormal<1, 0, 1, 1>(jh, aj, pi, accum, clipper, state, converge, stats);
            }
        }
        while (++iter < 16 && converge.maxDv >= hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    }
}
}   // namespace ns_StreamContactSolver_solveContactNormalsConverge_1_1_0_1_1
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416cd480
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_StreamContactSolver_solveContactNormalsConverge_1_0_0_1_1 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hknpBodyIdBaseDiscriminant;
struct hknpManifoldCollisionCache;
struct hknpSolverVelocity;

struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
};

struct hknpStreamContactJacobian
{
    unsigned char m_type;
    unsigned char m_flags;
    unsigned char m_numPoints;
    unsigned char m_frictionType;
    unsigned char m_modTypes;
    unsigned char m_manifoldType;
    unsigned char m_clipImpulseFraction;
    unsigned char m_padding0;
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    unsigned int m_solverVelIdA;
    unsigned int m_solverVelIdB;
    float m_clipMaxImpulse;
    unsigned int m_padding1;
    hkVector4f m_normal;
    hkPackedUnitVector<3> m_contactPlaneNormal;
    unsigned short m_padding2;
    hknpManifoldCollisionCache* m_manifoldCache;
};

class hknpCsUint8Reader;

namespace StreamContactSolver
{

    struct JacAngular
    {
        hkVector4f m_angular[2];

        hkSimdFloat32 getEffMass() const { return m_angular[0].getW(); }
        hkSimdFloat32 getRhs() const { return m_angular[1].getW(); }
    };

    struct PairVelocities
    {
        hkVector4f m_angVelA;
        hkVector4f m_angVelB;
        hkVector4f m_linVelA;
        hkVector4f m_linVelB;
    };

    struct VelocityAccumulator : PairVelocities
    {
        hkVector4f m_invMassA;
        hkVector4f m_invMassB;
        hknpSolverVelocity* m_velA;
        hknpSolverVelocity* m_velB;
        hkSimdFloat32 m_iterSumImpulses;
    };

    struct ImpulseClipper
    {
        hkSimdFloat32 maxImpulseThreshold;
        hkSimdFloat32 maxImpulseToAppply;
        float sumUnclipped;
        float sumClipped;
        unsigned int wasClipped;
        bool hasModifier;
        bool enableSticky;

        void clipBelow(const hkSimdFloat32& prevImpulse, hkSimdFloat32& impulse) const
        {
            hkSimdFloat32 minImpulse;
            minImpulse.setZero();
            if (enableSticky)
            {
                minImpulse.sub(prevImpulse);
            }
            impulse.setMax(minImpulse, impulse);
        }

        void clipAbove(hkSimdFloat32& impulse)
        {
            wasClipped |= impulse.isGreater(maxImpulseThreshold);
            hkSimdFloat32 sc;
            sc.load<1>(&sumClipped);
            hkSimdFloat32 suc;
            suc.load<1>(&sumUnclipped);
            suc.add(impulse);
            hkVector4fComparison over = maxImpulseThreshold.less(impulse);
            impulse.setSelect(over, maxImpulseToAppply, impulse);
            sc.add(impulse);
            suc.store<1>(&sumUnclipped);
            sc.store<1>(&sumClipped);
        }

        template <int CLIP_ABOVE>
        void clip(const hkSimdFloat32& prevImpulse, hkSimdFloat32& impulse)
        {
            clipBelow(prevImpulse, impulse);
            if (CLIP_ABOVE)
            {
                clipAbove(impulse);
            }
        }
    };

    struct SolveStateHdr
    {
        float frictionFraction;
        float firstNormalImpulse;

        float* normalImpulse(int pi) { return &firstNormalImpulse + pi; }
    };

    struct ConvergeState
    {
        hkSimdFloat32 maxDv;

        void reset() { maxDv.setZero(); }
        void update(const hkSimdFloat32& dv) { maxDv.setMax(maxDv, dv); }
    };

    struct Stats
    {
        int iter;
        unsigned int id;
        unsigned int solveJacCallCount;
        unsigned int manifoldCount;
        unsigned int contactPointCount;
        unsigned int contactPairPointCount;
        unsigned int solveSingleNoEarlyOutCount;
        unsigned int contiguousManifoldCount;
        unsigned int staticManifoldCount;
        unsigned int staticContactPointCount;
    };

    template <int FIRST_MODE, int BODY_A_ONLY, int NORMAL_MODE, int CLIP_ABOVE, int UPDATE_CONVERGE>
    void solveContactNormalsConverge(hknpCsUint8Reader& reader, const hknpStreamContactJacobian* header, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats);

    // src: PC_PDB_2019 0x1416cd480
    template <>
    void solveContactNormalsConverge<1, 0, 0, 1, 1>(hknpCsUint8Reader& reader, const hknpStreamContactJacobian* header, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats)
    {
        hkSimdFloat32& running = accum.m_iterSumImpulses; // Q14: Bind the running impulse total before the convergence loop.
        converge.reset();
        int z = 0;
        do
        {
            const JacAngular* aj = reinterpret_cast<const JacAngular*>(header + 1);
            for (int pi = 0; pi < header->m_numPoints; ++pi, ++aj)
            {
                hkVector4f angSum;
                angSum.setMul(aj->m_angular[1], accum.m_angVelB);
                angSum.addMul(accum.m_angVelA, aj->m_angular[0]);
                hkVector4f lin;
                lin.setSub(accum.m_linVelA, accum.m_linVelB);
                lin.mul(header->m_normal);
                angSum.add(lin);
                hkSimdFloat32 dv = aj->getRhs() - angSum.horizontalAdd<3>();
                converge.update(dv);
                hkSimdFloat32 impulse;
                impulse.load<1>(state->normalImpulse(pi));
                hkSimdFloat32 checkdv;
                checkdv.setMax(impulse, dv);
                if (!checkdv.isLessEqualZero())
                {
                    hkSimdFloat32 imp = aj->getEffMass() * dv;
                    hkSimdFloat32 minImpulse;
                    minImpulse.setZero();
                    if (clipper.enableSticky)
                    {
                        minImpulse.sub(impulse);
                    }
                    imp.setMax(minImpulse, imp);
                    clipper.wasClipped |= imp.isGreater(clipper.maxImpulseThreshold);
                    hkSimdFloat32 sc;
                    sc.load<1>(&clipper.sumClipped);
                    hkSimdFloat32 suc;
                    suc.load<1>(&clipper.sumUnclipped);
                    suc.add(imp);
                    hkVector4fComparison over = clipper.maxImpulseThreshold.less(imp);
                    imp.setSelect(over, clipper.maxImpulseToAppply, imp);
                    sc.add(imp);
                    suc.store<1>(&clipper.sumUnclipped);
                    sc.store<1>(&clipper.sumClipped);
                    hkSimdFloat32 impulseApplied;
                    impulseApplied.setAdd(impulse, imp);
                    impulseApplied.store<1>(state->normalImpulse(pi));
                    hkVector4f impA;
                    impA.setMul(accum.m_invMassA, imp);
                    hkVector4f impB;
                    impB.setMul(accum.m_invMassB, imp);
                    accum.m_linVelA.addMul(impA.getComponent<3>(), header->m_normal);
                    accum.m_linVelB.subMul(impB.getComponent<3>(), header->m_normal);
                    accum.m_angVelA.addMul(impA, aj->m_angular[0]);
                    accum.m_angVelB.addMul(aj->m_angular[1], impB);
                    running = imp + running;
                }
            }
            ++z;
        } while (z < 16 && converge.maxDv >= hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    }
}
}   // namespace ns_StreamContactSolver_solveContactNormalsConverge_1_0_0_1_1
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416ce330
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_StreamContactSolver_solveNormals_1_1_1_0_1 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 0x1416ce330
class hknpCsUint8Reader;
class hknpSolverVelocity;
struct hknpManifoldCollisionCache;

// src: reasoned storage for the two body IDs.
struct hknpBodyId
{
    hkUint32 m_value;
};

// src: PC_PDB_2019 0x1416ce330
struct hknpStreamContactJacobian
{
    unsigned char m_type;
    unsigned char m_flags;
    unsigned char m_numPoints;
    unsigned char m_frictionType;
    unsigned char m_modTypes;
    unsigned char m_manifoldType;
    unsigned char m_clipImpulseFraction;
    unsigned char m_padding0;
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    unsigned int m_solverVelIdA;
    unsigned int m_solverVelIdB;
    float m_clipMaxImpulse;
    unsigned int m_padding1;
    hkVector4f m_normal;
    hkPackedUnitVector<3> m_contactPlaneNormal;
    unsigned short m_padding2;
    hknpManifoldCollisionCache* m_manifoldCache;
};

namespace StreamContactSolver
{
    struct JacAngular
    {
        // src: reasoned names from the angular Jacobian and its packed scalars.
        hkVector4f angularA;
        hkVector4f angularB;
    };

    struct PairVelocities
    {
        // src: reasoned names from the two bodies' angular and linear velocities.
        hkVector4f angularA;
        hkVector4f angularB;
        hkVector4f linearA;
        hkVector4f linearB;
    };

    struct VelocityAccumulator : PairVelocities
    {
        hkVector4f m_invMassA;
        hkVector4f m_invMassB;
        hknpSolverVelocity* m_velA;
        hknpSolverVelocity* m_velB;
        hkSimdFloat32 m_iterSumImpulses;
    };

    struct ImpulseClipper
    {
        hkSimdFloat32 maxImpulseThreshold;
        hkSimdFloat32 maxImpulseToAppply;
        float sumUnclipped;
        float sumClipped;
        unsigned int wasClipped;
        bool hasModifier;
        bool enableSticky;
    };

    struct SolveStateHdr
    {
        float frictionFraction;
        float firstNormalImpulse;
    };

    struct ConvergeState
    {
        hkSimdFloat32 maxDv;
    };

    struct Stats;

    template <int, int, int, int, int>
    void solveNormals(hknpCsUint8Reader& reader, const hknpStreamContactJacobian* header,
        VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state,
        ConvergeState& converge, Stats& stats);

    // src: PC_PDB_2019 0x1416ce330
    template <>
    void solveNormals<1, 1, 1, 0, 1>(hknpCsUint8Reader&,
        const hknpStreamContactJacobian* header, VelocityAccumulator& accum, ImpulseClipper& clipper,
        SolveStateHdr* state, ConvergeState& converge, Stats&)
    {
        // The angular Jacobians follow the contact header.
        const JacAngular* points = reinterpret_cast<const JacAngular*>(header + 1);

        for (int pi = 0; pi < header->m_numPoints; ++pi)
        {
            const JacAngular& aj = points[pi];
            hkSimdFloat32 zero;
            zero.setZero();
            hkVector4f projectedVelocity;
            projectedVelocity.setMul(accum.angularA, aj.angularA);
            projectedVelocity.addMul(accum.linearA, header->m_normal);

            const hkSimdFloat32 dv = aj.angularB.getComponent<3>() - projectedVelocity.horizontalAdd<3>();
            converge.maxDv.setMax(converge.maxDv, dv);

            // The normal impulses are packed starting at the first impulse.
            float& normalImpulse = (&state->firstNormalImpulse)[pi];
            hkSimdFloat32 previousImpulse;
            previousImpulse.load<1>(&normalImpulse);
            hkSimdFloat32 activity;
            activity.setMax(previousImpulse, dv);
            if (activity.isGreater(zero))
            {
                hkSimdFloat32 requested = aj.angularA.getComponent<3>() * dv;
                hkSimdFloat32 impulse;
                hkSimdFloat32 minImpulse;
                minImpulse = zero;
                if (clipper.enableSticky)
                    minImpulse.sub(previousImpulse);
                impulse.setMax(minImpulse, requested);
                (impulse + previousImpulse).store<1>(&normalImpulse);

                hkVector4f velocityImpulse = accum.m_invMassA;
                velocityImpulse.mul(impulse);
                const hkSimdFloat32 linearImpulse = velocityImpulse.getComponent<3>();
                accum.linearA.addMul(linearImpulse, header->m_normal);
                velocityImpulse.mul(aj.angularA);
                accum.angularA.add(velocityImpulse);
                accum.m_iterSumImpulses.add(impulse);
            }
        }
    }
}
}   // namespace ns_StreamContactSolver_solveNormals_1_1_1_0_1
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416ce520
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_StreamContactSolver_solveNormals_0_1_1_1_1 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PDB 1.10.155 (class and members)
struct hknpBodyIdBaseDiscriminant;
struct hknpManifoldCollisionCache;
struct hknpSolverVelocity;

// src: PDB 1.10.155 (class, base, size <0x4> and members)
struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
};

class hknpCsUint8Reader;

// src: PDB 1.10.155 (class and members)
struct hknpStreamContactJacobian
{
    unsigned char m_type;
    unsigned char m_flags;
    unsigned char m_numPoints;
    unsigned char m_frictionType;
    unsigned char m_modTypes;
    unsigned char m_manifoldType;
    unsigned char m_clipImpulseFraction;
    unsigned char m_padding0;
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    unsigned int m_solverVelIdA;
    unsigned int m_solverVelIdB;
    float m_clipMaxImpulse;
    unsigned int m_padding1;
    hkVector4f m_normal;
    hkPackedUnitVector<3> m_contactPlaneNormal;
    unsigned short m_padding2;
    hknpManifoldCollisionCache* m_manifoldCache;
};

namespace StreamContactSolver
{
    // src: PDB 1.10.155 (class and members)
    struct JacAngular
    {
        hkVector4f m_angular[2];

        hkSimdFloat32 getEffMass() const { return m_angular[0].getW(); }
        hkSimdFloat32 getRhs() const { return m_angular[1].getW(); }
    };

    // src: PDB 1.10.155 (class and members)
    struct PairVelocities
    {
        hkVector4f m_angVelA;
        hkVector4f m_angVelB;
        hkVector4f m_linVelA;
        hkVector4f m_linVelB;
    };

    // src: PDB 1.10.155 (class, base and members)
    struct VelocityAccumulator : PairVelocities
    {
        hkVector4f m_invMassA;
        hkVector4f m_invMassB;
        hknpSolverVelocity* m_velA;
        hknpSolverVelocity* m_velB;
        hkSimdFloat32 m_iterSumImpulses;
    };

    // src: PDB 1.10.155 (class and members)
    struct ImpulseClipper
    {
        hkSimdFloat32 maxImpulseThreshold;
        hkSimdFloat32 maxImpulseToAppply;
        float sumUnclipped;
        float sumClipped;
        unsigned int wasClipped;
        bool hasModifier;
        bool enableSticky;

        void clipBelow(const hkSimdFloat32& prevImpulse, hkSimdFloat32& impulse) const
        {
            hkSimdFloat32 minImpulse;
            minImpulse.setZero();
            if (enableSticky)
            {
                minImpulse.sub(prevImpulse);
            }
            impulse.setMax(minImpulse, impulse);
        }

        void clipAbove(hkSimdFloat32& impulse)
        {
            wasClipped |= impulse.isGreater(maxImpulseThreshold);
            hkSimdFloat32 sc;
            sc.load<1>(&sumClipped);
            hkSimdFloat32 suc;
            suc.load<1>(&sumUnclipped);
            suc.add(impulse);
            hkVector4fComparison over = maxImpulseThreshold.less(impulse);
            impulse.setSelect(over, maxImpulseToAppply, impulse);
            sc.add(impulse);
            suc.store<1>(&sumUnclipped);
            sc.store<1>(&sumClipped);
        }

        template <int CLIP_ABOVE>
        void clip(const hkSimdFloat32& prevImpulse, hkSimdFloat32& impulse)
        {
            clipBelow(prevImpulse, impulse);
            if (CLIP_ABOVE)
            {
                clipAbove(impulse);
            }
        }
    };

    // src: PDB 1.10.155 (class and members)
    struct SolveStateHdr
    {
        float frictionFraction;
        float firstNormalImpulse;

        float* normalImpulse(int pi) { return &firstNormalImpulse + pi; }
    };

    // src: PDB 1.10.155 (class and members)
    struct ConvergeState
    {
        hkSimdFloat32 maxDv;

        void update(const hkSimdFloat32& dv) { maxDv.setMax(maxDv, dv); }
    };

    // src: PDB 1.10.155 (class and members)
    struct Stats
    {
        int iter;
        unsigned int id;
        unsigned int solveJacCallCount;
        unsigned int manifoldCount;
        unsigned int contactPointCount;
        unsigned int contactPairPointCount;
        unsigned int solveSingleNoEarlyOutCount;
        unsigned int contiguousManifoldCount;
        unsigned int staticManifoldCount;
        unsigned int staticContactPointCount;
    };

    // src: PDB 1.10.155
    template <int SINGLE_BODY>
    inline hkSimdFloat32 calcNormalVelDiff(const hkVector4f& normal, const JacAngular* aj, const hkVector4f& linVelA, const hkVector4f& angVelA, const hkVector4f& linVelB, const hkVector4f& angVelB)
    {
        hkVector4f a;
        a.setMul(angVelA, aj->m_angular[0]);
        hkVector4f c;
        if (SINGLE_BODY)
        {
            c.setMul(linVelA, normal);
        }
        else
        {
            hkVector4f b;
            b.setMul(angVelB, aj->m_angular[1]);
            c.setSub(linVelA, linVelB);
            c.mul(normal);
            a.add(b);
        }
        a.add(c);
        return a.horizontalAdd<3>();
    }

    // src: PDB 1.10.155
    template <int SINGLE_BODY>
    inline hkSimdFloat32 calcNormalVelDiff(const hknpStreamContactJacobian* jh, const JacAngular* aj, VelocityAccumulator& accum)
    {
        return aj->getRhs() - calcNormalVelDiff<SINGLE_BODY>(jh->m_normal, aj, accum.m_linVelA, accum.m_angVelA, accum.m_linVelB, accum.m_angVelB);
    }

    // src: PDB 1.10.155
    template <int SINGLE_BODY>
    inline void applyImpulseBroadscast(const hkSimdFloat32& impulse, const hkVector4f& linear, const hkVector4f& angJacA, const hkVector4f& angJacB, VelocityAccumulator& accum)
    {
        hkVector4f impA;
        impA.setMul(accum.m_invMassA, impulse);
        if (SINGLE_BODY)
        {
            accum.m_linVelA.addMul(impA.getComponent<3>(), linear);
            accum.m_angVelA.addMul(impA, angJacA);
        }
        else
        {
            hkVector4f impB;
            impB.setMul(accum.m_invMassB, impulse);
            accum.m_linVelA.addMul(impA.getComponent<3>(), linear);
            accum.m_linVelB.subMul(impB.getComponent<3>(), linear);
            accum.m_angVelA.addMul(impA, angJacA);
            accum.m_angVelB.addMul(angJacB, impB);
        }
        accum.m_iterSumImpulses.add(impulse);
    }

    // src: PDB 1.10.155
    template <int CLIP_ABOVE>
    inline void clipAndStoreImpulse(ImpulseClipper& clipper, hkSimdFloat32& impulse, float* prevImpulseMem)
    {
        hkSimdFloat32 prevImpulse;
        prevImpulse.load<1>(prevImpulseMem);
        clipper.clip<CLIP_ABOVE>(prevImpulse, impulse);
        hkSimdFloat32 impulseApplied;
        impulseApplied.setAdd(prevImpulse, impulse);
        impulseApplied.store<1>(prevImpulseMem);
    }

    // src: PDB 1.10.155
    template <int SINGLE_BODY>
    inline hkSimdFloat32 calcPairDependency(const hkVector4f& angJac0A, const hkVector4f& angJac0B, const hkVector4f& angJac1A, const hkVector4f& angJac1B, const hkVector4f& invMassA, const hkVector4f& invMassB)
    {
        hkVector4f va;
        va.setMul(angJac0A, angJac1A);
        va.setW(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
        hkSimdFloat32 result = va.dot<4>(invMassA);
        if (!SINGLE_BODY)
        {
            hkVector4f vb;
            vb.setMul(angJac0B, angJac1B);
            vb.setW(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
            result.add(vb.dot<4>(invMassB));
        }
        return result;
    }

    // src: PDB 1.10.155
    template <int BODY_A_ONLY, int NORMAL_MODE, int CLIP_ABOVE, int UPDATE_CONVERGE>
    inline void solveNormal(const hknpStreamContactJacobian* header, const JacAngular* aj, int pi, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats)
    {
        hkSimdFloat32 dv = calcNormalVelDiff<BODY_A_ONLY>(header, aj, accum);
        if (UPDATE_CONVERGE)
        {
            converge.update(dv);
        }
        hkSimdFloat32 impulse;
        impulse.load<1>(state->normalImpulse(pi));
        hkSimdFloat32 checkdv;
        checkdv.setMax(impulse, dv);
        if (!checkdv.isLessEqualZero())
        {
            hkSimdFloat32 imp = aj->getEffMass() * dv;
            clipAndStoreImpulse<CLIP_ABOVE>(clipper, imp, state->normalImpulse(pi));
            applyImpulseBroadscast<BODY_A_ONLY>(imp, header->m_normal, aj->m_angular[0], aj->m_angular[1], accum);
        }
    }

    template <int FIRST_MODE, int BODY_A_ONLY, int NORMAL_MODE, int CLIP_ABOVE, int UPDATE_CONVERGE>
    void solveNormals(hknpCsUint8Reader& reader, const hknpStreamContactJacobian* header, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats);

    // src: PC_PDB_2019 0x1416ce520
    template <>
    void solveNormals<0, 1, 1, 1, 1>(hknpCsUint8Reader& reader, const hknpStreamContactJacobian* header, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats)
    {
        // the contact points' angular jacobians follow the 0x40-byte header in the stream (the PDB has no accessor for them)
        const JacAngular* aj = reinterpret_cast<const JacAngular*>(header + 1);
        for (int pi = 0; pi < header->m_numPoints; pi++, aj++)
        {
            solveNormal<0, 1, 1, 1>(header, aj, pi, accum, clipper, state, converge, stats);
        }
    }
}
}   // namespace ns_StreamContactSolver_solveNormals_0_1_1_1_1
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416ce880
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_StreamContactSolver_solveNormals_0_1_1_0_1 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hknpCsUint8Reader
{
    uint64_t m0;
    uint64_t m8;
    uint64_t m10;
};

struct hknpStreamContactJacobian
{
    uint8_t m_type;
    uint8_t m_flags;
    uint8_t m_numPoints;
    uint8_t m_frictionType;
    uint8_t m_modTypes;
    uint8_t m_manifoldType;
    uint8_t m_clipImpulseFraction;
    uint8_t m_padding0;
    uint32_t m_bodyA;
    uint32_t m_bodyB;
    uint32_t m_solverVelIdA;
    uint32_t m_solverVelIdB;
    float m_clipMaxImpulse;
    uint32_t m_padding1;
    hkVector4f m_normal;
};

struct NormalJacobian
{
    hkVector4f m_a;
    hkVector4f m_b;
};

struct VelocityAccumulator
{
    hkVector4f m_angVelA;
    hkVector4f m_angVelB;
    hkVector4f m_linVelA;
    hkVector4f m_linVelB;
    hkVector4f m_invMassA;
    hkVector4f m_invMassB;
    void* m_velA;
    void* m_velB;
    hkSimdFloat32 m_iterSumImpulses;
};

struct ImpulseClipper
{
    hkSimdFloat32 maxImpulseThreshold;
    hkSimdFloat32 maxImpulseToAppply;
    float sumUnclipped;
    float sumClipped;
    uint32_t wasClipped;
    bool hasModifier;
    bool enableSticky;
};

struct SolveStateHdr
{
    float frictionFraction;
    float firstNormalImpulse;
};

struct ConvergeState
{
    hkSimdFloat32 maxDv;
};

struct Stats
{
    int iter;
};

void StreamContactSolver_solveNormals_0_1_1_0_1(hknpCsUint8Reader& reader, const hknpStreamContactJacobian* header, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats)
{
    const NormalJacobian* aj = (const NormalJacobian*)((const uint8_t*)header + 0x40);
    for (int i = 0; i < (int)header->m_numPoints; ++i, ++aj)
    {
        hkVector4f linVel;
        linVel.setSub(accum.m_linVelA, accum.m_linVelB);
        hkVector4f dotLin;
        dotLin.setMul(linVel, header->m_normal);
        hkVector4f dotAngA;
        dotAngA.setMul(accum.m_angVelA, aj->m_a);
        hkVector4f dotAngB;
        dotAngB.setMul(accum.m_angVelB, aj->m_b);
        hkVector4f sum;
        sum.setAdd(dotAngA, dotAngB);
        sum.add(dotLin);
        hkSimdFloat32 dv;
        dv.setSub(aj->m_b.getComponent<3>(), sum.horizontalAdd<3>());
        converge.maxDv.setMax(converge.maxDv, dv);

        float* pi = &state->firstNormalImpulse;
        hkSimdFloat32 oldImpulse = hkSimdFloat32::fromFloat(pi[i]);
        hkSimdFloat32 maxDvOld;
        maxDvOld.setMax(oldImpulse, dv);
        if (maxDvOld.isGreaterZero())
        {
            hkSimdFloat32 deltaImpulse;
            deltaImpulse.setMul(aj->m_a.getComponent<3>(), dv);
            hkSimdFloat32 minDelta;
            minDelta.setZero();
            if (clipper.enableSticky)
            {
                minDelta = -oldImpulse;
            }
            deltaImpulse.setMax(minDelta, deltaImpulse);
            hkSimdFloat32 newImpulse;
            newImpulse.setAdd(deltaImpulse, oldImpulse);
            newImpulse.store<1>(&pi[i]);

            hkVector4f impA;
            impA.setMul(accum.m_invMassA, deltaImpulse);
            hkVector4f impB;
            impB.setMul(accum.m_invMassB, deltaImpulse);

            hkVector4f linImpA;
            linImpA.setMul(impA.getComponent<3>(), header->m_normal);
            accum.m_linVelA.add(linImpA);

            hkVector4f linImpB;
            linImpB.setMul(impB.getComponent<3>(), header->m_normal);
            accum.m_linVelB.sub(linImpB);

            hkVector4f angImpA;
            angImpA.setMul(impA, aj->m_a);
            accum.m_angVelA.add(angImpA);

            hkVector4f angImpB;
            angImpB.setMul(aj->m_b, impB);
            accum.m_angVelB.add(angImpB);

            accum.m_iterSumImpulses.add(deltaImpulse);
        }
    }
}
}   // namespace ns_StreamContactSolver_solveNormals_0_1_1_0_1
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416ceb00
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_StreamContactSolver_solvePairNormal_1_1_1_1 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// Havok 2014.1 contact solver types, as far as this function needs them.
// src: PC_PDB_2019 (type names, member names and template parameters), reasoned layouts (offsets from the game's code)

struct hknpBodyIdBaseDiscriminant;
struct hknpManifoldCollisionCache;
struct hknpSolverVelocity;

struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
};

struct hknpStreamContactJacobian
{
    unsigned char m_type;
    unsigned char m_flags;
    unsigned char m_numPoints;
    unsigned char m_frictionType;
    unsigned char m_modTypes;
    unsigned char m_manifoldType;
    unsigned char m_clipImpulseFraction;
    unsigned char m_padding0;
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    unsigned int m_solverVelIdA;
    unsigned int m_solverVelIdB;
    float m_clipMaxImpulse;
    unsigned int m_padding1;
    hkVector4f m_normal;                          // 20
    hkPackedUnitVector<3> m_contactPlaneNormal;
    unsigned short m_padding2;
    hknpManifoldCollisionCache* m_manifoldCache;
};

namespace StreamContactSolver
{
    // the angular Jacobians of one contact point; w of the first holds the effective mass, w of the second the rhs
    struct JacAngular
    {
        hkVector4f m_angular[2];

        hkSimdFloat32 getEffMass() const { return m_angular[0].getW(); }
        hkSimdFloat32 getRhs() const { return m_angular[1].getW(); }
    };

    struct PairVelocities
    {
        hkVector4f m_angVelA;   // 00
        hkVector4f m_angVelB;   // 10
        hkVector4f m_linVelA;   // 20
        hkVector4f m_linVelB;   // 30
    };

    struct VelocityAccumulator : PairVelocities
    {
        hkVector4f m_invMassA;                 // 40
        hkVector4f m_invMassB;                 // 50
        hknpSolverVelocity* m_velA;            // 60
        hknpSolverVelocity* m_velB;            // 68
        hkSimdFloat32 m_iterSumImpulses;       // 70
    };

    struct ImpulseClipper
    {
        hkSimdFloat32 maxImpulseThreshold;     // 00
        hkSimdFloat32 maxImpulseToAppply;      // 10
        float sumUnclipped;                    // 20
        float sumClipped;                      // 24
        unsigned int wasClipped;               // 28
        bool hasModifier;                      // 2c
        bool enableSticky;                     // 2d

        void clipBelow(const hkSimdFloat32& prevImpulse, hkSimdFloat32& impulse) const
        {
            hkSimdFloat32 minImpulse;
            minImpulse.setZero();
            if (enableSticky)
            {
                minImpulse.sub(prevImpulse);
            }
            impulse.setMax(minImpulse, impulse);
        }

        void clipAbove(hkSimdFloat32& impulse)
        {
            wasClipped |= impulse.isGreater(maxImpulseThreshold);
            hkSimdFloat32 sc;
            sc.load<1>(&sumClipped);
            hkSimdFloat32 suc;
            suc.load<1>(&sumUnclipped);
            suc.add(impulse);
            hkVector4fComparison over = maxImpulseThreshold.less(impulse);
            impulse.setSelect(over, maxImpulseToAppply, impulse);
            sc.add(impulse);
            suc.store<1>(&sumUnclipped);
            sc.store<1>(&sumClipped);
        }

        template <int CLIP_ABOVE>
        void clip(const hkSimdFloat32& prevImpulse, hkSimdFloat32& impulse)
        {
            clipBelow(prevImpulse, impulse);
            if (CLIP_ABOVE)
            {
                clipAbove(impulse);
            }
        }
    };

    struct SolveStateHdr
    {
        float frictionFraction;
        float firstNormalImpulse;

        float* normalImpulse(int pi) { return &firstNormalImpulse + pi; }
    };

    struct ConvergeState
    {
        hkSimdFloat32 maxDv;

        void update(const hkSimdFloat32& dv) { maxDv.setMax(maxDv, dv); }
    };

    struct Stats
    {
        int iter;
        unsigned int id;
    };

    template <int SINGLE_BODY>
    inline hkSimdFloat32 calcNormalVelDiff(const hkVector4f& normal, const JacAngular* aj, const hkVector4f& linVelA, const hkVector4f& angVelA, const hkVector4f& linVelB, const hkVector4f& angVelB)
    {
        hkVector4f a;
        hkVector4f c;
        if (SINGLE_BODY)
        {
            a.setMul(angVelA, aj->m_angular[0]);
            c.setMul(linVelA, normal);
            a.add(c);
            return a.horizontalAdd<3>();
        }
        c = aj->m_angular[1];
        c.mul(angVelB);
        c.addMul(angVelA, aj->m_angular[0]);
        hkVector4f d;
        d.setSub(linVelA, linVelB);
        d.mul(normal);
        c.add(d);
        return c.horizontalAdd<3>();
    }

    template <int SINGLE_BODY>
    inline hkSimdFloat32 calcNormalVelDiff(const hknpStreamContactJacobian* jh, const JacAngular* aj, VelocityAccumulator& accum)
    {
        // Q14: the velocity difference is taken into a local before the rhs is read (read inside the expression, the rhs
        // load moves after the dot product and the impulse takes another register)
        const hkSimdFloat32 velDiff = calcNormalVelDiff<SINGLE_BODY>(jh->m_normal, aj, accum.m_linVelA, accum.m_angVelA, accum.m_linVelB, accum.m_angVelB);
        return aj->getRhs() - velDiff;
    }

    template <int SINGLE_BODY>
    inline void applyImpulseBroadscast(const hkSimdFloat32& impulse, const hkVector4f& linear, const hkVector4f& angJacA, const hkVector4f& angJacB, VelocityAccumulator& accum)
    {
        hkVector4f impA;
        impA.setMul(accum.m_invMassA, impulse);
        if (SINGLE_BODY)
        {
            accum.m_linVelA.addMul(impA.getComponent<3>(), linear);
            accum.m_angVelA.addMul(impA, angJacA);
        }
        else
        {
            hkVector4f impB;
            impB.setMul(accum.m_invMassB, impulse);
            accum.m_linVelA.addMul(impA.getComponent<3>(), linear);
            accum.m_linVelB.subMul(impB.getComponent<3>(), linear);
            accum.m_angVelA.addMul(impA, angJacA);
            accum.m_angVelB.addMul(angJacB, impB);
        }
        accum.m_iterSumImpulses.add(impulse);
    }

    template <int CLIP_ABOVE>
    inline void clipAndStoreImpulse(ImpulseClipper& clipper, hkSimdFloat32& impulse, float* prevImpulseMem)
    {
        hkSimdFloat32 prevImpulse;
        prevImpulse.load<1>(prevImpulseMem);
        clipper.clip<CLIP_ABOVE>(prevImpulse, impulse);
        hkSimdFloat32 impulseApplied;
        impulseApplied.setAdd(prevImpulse, impulse);
        impulseApplied.store<1>(prevImpulseMem);
    }


    template <int BODY_A_ONLY, int NORMAL_MODE, int CLIP_ABOVE, int UPDATE_CONVERGE>
    void solvePairNormal(const hknpStreamContactJacobian* header, const JacAngular* aj0, int pi, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats)
    {
        hkSimdFloat32 dv0 = calcNormalVelDiff<BODY_A_ONLY>(header, aj0, accum);
        if (UPDATE_CONVERGE)
        {
            converge.update(dv0);
        }
        hkSimdFloat32 dv1 = calcNormalVelDiff<BODY_A_ONLY>(header, aj0 + 1, accum);
        if (UPDATE_CONVERGE)
        {
            converge.update(dv1);
        }

        hkSimdFloat32 impulse0 = aj0->getEffMass() * dv0;
        clipAndStoreImpulse<CLIP_ABOVE>(clipper, impulse0, state->normalImpulse(pi));
        applyImpulseBroadscast<BODY_A_ONLY>(impulse0, header->m_normal, aj0->m_angular[0], aj0->m_angular[1], accum);

        hkVector4f dependency;
        dependency.setMul(aj0->m_angular[0], (aj0 + 1)->m_angular[0]);
        dependency.setXYZ_W(dependency, hkVector4f::getConstant<HK_QUADREAL_1>());
        dv1 = dv1 - dependency.dot<4>(accum.m_invMassA) * impulse0;

        hkSimdFloat32 impulse1;
        impulse1.load<1>(state->normalImpulse(pi + 1));
        hkSimdFloat32 checkdv1;
        checkdv1.setMax(impulse1, dv1);
        if (!checkdv1.isLessEqualZero())
        {
            hkSimdFloat32 imp = (aj0 + 1)->getEffMass() * dv1;
            clipAndStoreImpulse<CLIP_ABOVE>(clipper, imp, state->normalImpulse(pi + 1));
            applyImpulseBroadscast<BODY_A_ONLY>(imp, header->m_normal, (aj0 + 1)->m_angular[0], (aj0 + 1)->m_angular[1], accum);
        }
    }

    // src: PC_PDB_2019 0x1416ceb00
    template void solvePairNormal<1, 1, 1, 1>(const hknpStreamContactJacobian* header, const JacAngular* aj0, int pi, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats);
}
}   // namespace ns_StreamContactSolver_solvePairNormal_1_1_1_1
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416cf910
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_StreamContactSolver_solvePairNormal_0_1_0_1 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// Havok 2014.1 contact solver types, as far as this function needs them.
// src: PC_PDB_2019 (type names, member names and template parameters), reasoned layouts (offsets from the game's code)

struct hknpBodyIdBaseDiscriminant;
struct hknpManifoldCollisionCache;
class hknpCsUint8Reader;
struct hknpSolverVelocity;

struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
};

struct hknpStreamContactJacobian
{
    unsigned char m_type;
    unsigned char m_flags;
    unsigned char m_numPoints;
    unsigned char m_frictionType;
    unsigned char m_modTypes;
    unsigned char m_manifoldType;
    unsigned char m_clipImpulseFraction;
    unsigned char m_padding0;
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    unsigned int m_solverVelIdA;
    unsigned int m_solverVelIdB;
    float m_clipMaxImpulse;
    unsigned int m_padding1;
    hkVector4f m_normal;                          // 20
    hkPackedUnitVector<3> m_contactPlaneNormal;
    unsigned short m_padding2;
    hknpManifoldCollisionCache* m_manifoldCache;
};

namespace StreamContactSolver
{
    // the angular Jacobians of one contact point; w of the first holds the effective mass, w of the second the rhs
    struct JacAngular
    {
        hkVector4f m_angular[2];

        hkSimdFloat32 getEffMass() const { return m_angular[0].getW(); }
        hkSimdFloat32 getRhs() const { return m_angular[1].getW(); }
    };

    struct PairVelocities
    {
        hkVector4f m_angVelA;   // 00
        hkVector4f m_angVelB;   // 10
        hkVector4f m_linVelA;   // 20
        hkVector4f m_linVelB;   // 30
    };

    struct VelocityAccumulator : PairVelocities
    {
        hkVector4f m_invMassA;                 // 40
        hkVector4f m_invMassB;                 // 50
        hknpSolverVelocity* m_velA;            // 60
        hknpSolverVelocity* m_velB;            // 68
        hkSimdFloat32 m_iterSumImpulses;       // 70
    };

    struct ImpulseClipper
    {
        hkSimdFloat32 maxImpulseThreshold;     // 00
        hkSimdFloat32 maxImpulseToAppply;      // 10
        float sumUnclipped;                    // 20
        float sumClipped;                      // 24
        unsigned int wasClipped;               // 28
        bool hasModifier;                      // 2c
        bool enableSticky;                     // 2d

        void clipBelow(const hkSimdFloat32& prevImpulse, hkSimdFloat32& impulse) const
        {
            // Q14: the zero is set in each branch; one setZero before the if makes the zero that a caller's loop hoists
            // take xmm7 instead of the game's xmm5 (solvePairNormals); the bytes of the other instances do not change
            hkSimdFloat32 minImpulse;
            if (enableSticky)
            {
                minImpulse.setZero();
                minImpulse.sub(prevImpulse);
            }
            else
            {
                minImpulse.setZero();
            }
            impulse.setMax(minImpulse, impulse);
        }

        void clipAbove(hkSimdFloat32& impulse)
        {
            wasClipped |= impulse.isGreater(maxImpulseThreshold);
            hkSimdFloat32 sc;
            sc.load<1>(&sumClipped);
            hkSimdFloat32 suc;
            suc.load<1>(&sumUnclipped);
            suc.add(impulse);
            hkVector4fComparison over = maxImpulseThreshold.less(impulse);
            impulse.setSelect(over, maxImpulseToAppply, impulse);
            sc.add(impulse);
            suc.store<1>(&sumUnclipped);
            sc.store<1>(&sumClipped);
        }

        template <int CLIP_ABOVE>
        void clip(const hkSimdFloat32& prevImpulse, hkSimdFloat32& impulse)
        {
            clipBelow(prevImpulse, impulse);
            if (CLIP_ABOVE)
            {
                clipAbove(impulse);
            }
        }
    };

    struct SolveStateHdr
    {
        float frictionFraction;
        float firstNormalImpulse;

        float* normalImpulse(int pi) { return &firstNormalImpulse + pi; }
    };

    struct ConvergeState
    {
        hkSimdFloat32 maxDv;

        void update(const hkSimdFloat32& dv) { maxDv.setMax(maxDv, dv); }
    };

    struct Stats
    {
        int iter;
        unsigned int id;
    };

    template <int SINGLE_BODY>
    inline hkSimdFloat32 calcNormalVelDiff(const hkVector4f& normal, const JacAngular* aj, const hkVector4f& linVelA, const hkVector4f& angVelA, const hkVector4f& linVelB, const hkVector4f& angVelB)
    {
        hkVector4f a;
        hkVector4f c;
        if (SINGLE_BODY)
        {
            a.setMul(angVelA, aj->m_angular[0]);
            c.setMul(linVelA, normal);
            a.add(c);
            return a.horizontalAdd<3>();
        }
        c = aj->m_angular[1];
        c.mul(angVelB);
        c.addMul(angVelA, aj->m_angular[0]);
        hkVector4f d;
        d.setSub(linVelA, linVelB);
        d.mul(normal);
        c.add(d);
        return c.horizontalAdd<3>();
    }

    template <int SINGLE_BODY>
    inline hkSimdFloat32 calcNormalVelDiff(const hknpStreamContactJacobian* jh, const JacAngular* aj, VelocityAccumulator& accum)
    {
        // Q14: the velocity difference is taken into a local before the rhs is read (read inside the expression, the rhs
        // load moves after the dot product and the impulse takes another register)
        const hkSimdFloat32 velDiff = calcNormalVelDiff<SINGLE_BODY>(jh->m_normal, aj, accum.m_linVelA, accum.m_angVelA, accum.m_linVelB, accum.m_angVelB);
        return aj->getRhs() - velDiff;
    }

    template <int SINGLE_BODY>
    inline void applyImpulseBroadscast(const hkSimdFloat32& impulse, const hkVector4f& linear, const hkVector4f& angJacA, const hkVector4f& angJacB, VelocityAccumulator& accum)
    {
        hkVector4f impA;
        impA.setMul(accum.m_invMassA, impulse);
        hkVector4f impB;
        if (!SINGLE_BODY)
        {
            impB.setMul(accum.m_invMassB, impulse);
        }
        accum.m_linVelA.addMul(impA.getComponent<3>(), linear);
        if (!SINGLE_BODY)
        {
            accum.m_linVelB.subMul(impB.getComponent<3>(), linear);
        }
        accum.m_angVelA.addMul(impA, angJacA);
        if (!SINGLE_BODY)
        {
            accum.m_angVelB.addMul(angJacB, impB);
        }
        accum.m_iterSumImpulses.add(impulse);
    }

    template <int CLIP_ABOVE>
    inline void clipAndStoreImpulse(ImpulseClipper& clipper, hkSimdFloat32& impulse, float* prevImpulseMem)
    {
        hkSimdFloat32 prevImpulse;
        prevImpulse.load<1>(prevImpulseMem);
        clipper.clip<CLIP_ABOVE>(prevImpulse, impulse);
        hkSimdFloat32 impulseApplied;
        impulseApplied.setAdd(prevImpulse, impulse);
        impulseApplied.store<1>(prevImpulseMem);
    }

    // The coupling of the pair's two points through body A's inverse mass and inertia (w = 1 adds the linear part).
    // Q14: written as one specialization per body count; the one-body instances need the bare return, and a shared body
    // with a test of BODY_A_ONLY changes the registers of the standalone instances
    template <int BODY_A_ONLY>
    inline hkSimdFloat32 calcPairDependency(const JacAngular* aj0, const JacAngular* aj1, const VelocityAccumulator& accum);

    template <>
    inline hkSimdFloat32 calcPairDependency<1>(const JacAngular* aj0, const JacAngular* aj1, const VelocityAccumulator& accum)
    {
        hkVector4f dependency;
        dependency.setMul(aj0->m_angular[0], aj1->m_angular[0]);
        dependency.setXYZ_W(dependency, hkVector4f::getConstant<HK_QUADREAL_1>());
        return dependency.dot<4>(accum.m_invMassA);
    }

    template <>
    inline hkSimdFloat32 calcPairDependency<0>(const JacAngular* aj0, const JacAngular* aj1, const VelocityAccumulator& accum)
    {
        hkVector4f dependency;
        dependency.setMul(aj0->m_angular[0], aj1->m_angular[0]);
        dependency.setXYZ_W(dependency, hkVector4f::getConstant<HK_QUADREAL_1>());
        // Q14: as the game computes it for two bodies: the W lane is set again and the same body-A product is dotted
        // with body A's inverse mass twice (no body-B angular or inverse-mass read appears in the code)
        dependency.setXYZ_W(dependency, hkVector4f::getConstant<HK_QUADREAL_1>());
        return dependency.dot<4>(accum.m_invMassA) + dependency.dot<4>(accum.m_invMassA);
    }


    template <int BODY_A_ONLY, int NORMAL_MODE, int CLIP_ABOVE, int UPDATE_CONVERGE>
    void solvePairNormal(const hknpStreamContactJacobian* header, const JacAngular* aj0, int pi, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats)
    {
        hkSimdFloat32 dv0 = calcNormalVelDiff<BODY_A_ONLY>(header, aj0, accum);
        if (UPDATE_CONVERGE)
        {
            converge.update(dv0);
        }
        hkSimdFloat32 dv1 = calcNormalVelDiff<BODY_A_ONLY>(header, aj0 + 1, accum);
        if (UPDATE_CONVERGE)
        {
            converge.update(dv1);
        }

        hkSimdFloat32 impulse0 = aj0->getEffMass() * dv0;
        clipAndStoreImpulse<CLIP_ABOVE>(clipper, impulse0, state->normalImpulse(pi));
        applyImpulseBroadscast<BODY_A_ONLY>(impulse0, header->m_normal, aj0->m_angular[0], aj0->m_angular[1], accum);

        dv1.subMul(calcPairDependency<BODY_A_ONLY>(aj0, aj0 + 1, accum), impulse0);

        hkSimdFloat32 impulse1;
        impulse1.load<1>(state->normalImpulse(pi + 1));
        hkSimdFloat32 checkdv1;
        checkdv1.setMax(impulse1, dv1);
        if (!checkdv1.isLessEqualZero())
        {
            hkSimdFloat32 imp = (aj0 + 1)->getEffMass() * dv1;
            clipAndStoreImpulse<CLIP_ABOVE>(clipper, imp, state->normalImpulse(pi + 1));
            applyImpulseBroadscast<BODY_A_ONLY>(imp, header->m_normal, (aj0 + 1)->m_angular[0], (aj0 + 1)->m_angular[1], accum);
        }
    }


    template <int BODY_A_ONLY, int NORMAL_MODE, int CLIP_ABOVE, int UPDATE_CONVERGE>
    void solvePairNormals(hknpCsUint8Reader& reader, const hknpStreamContactJacobian* header, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats)
    {
        const JacAngular* aj0 = reinterpret_cast<const JacAngular*>(header + 1);
        for (int pi = 0; pi < header->m_numPoints; pi += 2, aj0 += 2)
        {
            solvePairNormal<BODY_A_ONLY, NORMAL_MODE, CLIP_ABOVE, UPDATE_CONVERGE>(header, aj0, pi, accum, clipper, state, converge, stats);
        }
    }

    // src: PC_PDB_2019 0x1416cf910
    template void solvePairNormal<0, 1, 0, 1>(const hknpStreamContactJacobian* header, const JacAngular* aj0, int pi, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats);
}
}   // namespace ns_StreamContactSolver_solvePairNormal_0_1_0_1
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416cfde0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_StreamContactSolver_solvePairNormals_1_1_1_1 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// Havok 2014.1 contact solver types, as far as this function needs them.
// src: PC_PDB_2019 (type names, member names and template parameters), reasoned layouts (offsets from the game's code)

struct hknpBodyIdBaseDiscriminant;
struct hknpManifoldCollisionCache;
class hknpCsUint8Reader;
struct hknpSolverVelocity;

struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
};

struct hknpStreamContactJacobian
{
    unsigned char m_type;
    unsigned char m_flags;
    unsigned char m_numPoints;
    unsigned char m_frictionType;
    unsigned char m_modTypes;
    unsigned char m_manifoldType;
    unsigned char m_clipImpulseFraction;
    unsigned char m_padding0;
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    unsigned int m_solverVelIdA;
    unsigned int m_solverVelIdB;
    float m_clipMaxImpulse;
    unsigned int m_padding1;
    hkVector4f m_normal;                          // 20
    hkPackedUnitVector<3> m_contactPlaneNormal;
    unsigned short m_padding2;
    hknpManifoldCollisionCache* m_manifoldCache;
};

namespace StreamContactSolver
{
    // the angular Jacobians of one contact point; w of the first holds the effective mass, w of the second the rhs
    struct JacAngular
    {
        hkVector4f m_angular[2];

        hkSimdFloat32 getEffMass() const { return m_angular[0].getW(); }
        hkSimdFloat32 getRhs() const { return m_angular[1].getW(); }
    };

    struct PairVelocities
    {
        hkVector4f m_angVelA;   // 00
        hkVector4f m_angVelB;   // 10
        hkVector4f m_linVelA;   // 20
        hkVector4f m_linVelB;   // 30
    };

    struct VelocityAccumulator : PairVelocities
    {
        hkVector4f m_invMassA;                 // 40
        hkVector4f m_invMassB;                 // 50
        hknpSolverVelocity* m_velA;            // 60
        hknpSolverVelocity* m_velB;            // 68
        hkSimdFloat32 m_iterSumImpulses;       // 70
    };

    struct ImpulseClipper
    {
        hkSimdFloat32 maxImpulseThreshold;     // 00
        hkSimdFloat32 maxImpulseToAppply;      // 10
        float sumUnclipped;                    // 20
        float sumClipped;                      // 24
        unsigned int wasClipped;               // 28
        bool hasModifier;                      // 2c
        bool enableSticky;                     // 2d

        void clipBelow(const hkSimdFloat32& prevImpulse, hkSimdFloat32& impulse) const
        {
            // Q14: the zero is set in each branch; one setZero before the if makes the zero that a caller's loop hoists
            // take xmm7 instead of the game's xmm5 (solvePairNormals); the bytes of the other instances do not change
            hkSimdFloat32 minImpulse;
            if (enableSticky)
            {
                minImpulse.setZero();
                minImpulse.sub(prevImpulse);
            }
            else
            {
                minImpulse.setZero();
            }
            impulse.setMax(minImpulse, impulse);
        }

        void clipAbove(hkSimdFloat32& impulse)
        {
            wasClipped |= impulse.isGreater(maxImpulseThreshold);
            hkSimdFloat32 sc;
            sc.load<1>(&sumClipped);
            hkSimdFloat32 suc;
            suc.load<1>(&sumUnclipped);
            suc.add(impulse);
            hkVector4fComparison over = maxImpulseThreshold.less(impulse);
            impulse.setSelect(over, maxImpulseToAppply, impulse);
            sc.add(impulse);
            suc.store<1>(&sumUnclipped);
            sc.store<1>(&sumClipped);
        }

        template <int CLIP_ABOVE>
        void clip(const hkSimdFloat32& prevImpulse, hkSimdFloat32& impulse)
        {
            clipBelow(prevImpulse, impulse);
            if (CLIP_ABOVE)
            {
                clipAbove(impulse);
            }
        }
    };

    struct SolveStateHdr
    {
        float frictionFraction;
        float firstNormalImpulse;

        float* normalImpulse(int pi) { return &firstNormalImpulse + pi; }
    };

    struct ConvergeState
    {
        hkSimdFloat32 maxDv;

        void update(const hkSimdFloat32& dv) { maxDv.setMax(maxDv, dv); }
    };

    struct Stats
    {
        int iter;
        unsigned int id;
    };

    template <int SINGLE_BODY>
    inline hkSimdFloat32 calcNormalVelDiff(const hkVector4f& normal, const JacAngular* aj, const hkVector4f& linVelA, const hkVector4f& angVelA, const hkVector4f& linVelB, const hkVector4f& angVelB)
    {
        hkVector4f a;
        hkVector4f c;
        if (SINGLE_BODY)
        {
            a.setMul(angVelA, aj->m_angular[0]);
            c.setMul(linVelA, normal);
            a.add(c);
            return a.horizontalAdd<3>();
        }
        c = aj->m_angular[1];
        c.mul(angVelB);
        c.addMul(angVelA, aj->m_angular[0]);
        hkVector4f d;
        d.setSub(linVelA, linVelB);
        d.mul(normal);
        c.add(d);
        return c.horizontalAdd<3>();
    }

    template <int SINGLE_BODY>
    inline hkSimdFloat32 calcNormalVelDiff(const hknpStreamContactJacobian* jh, const JacAngular* aj, VelocityAccumulator& accum)
    {
        // Q14: the velocity difference is taken into a local before the rhs is read (read inside the expression, the rhs
        // load moves after the dot product and the impulse takes another register)
        const hkSimdFloat32 velDiff = calcNormalVelDiff<SINGLE_BODY>(jh->m_normal, aj, accum.m_linVelA, accum.m_angVelA, accum.m_linVelB, accum.m_angVelB);
        return aj->getRhs() - velDiff;
    }

    template <int SINGLE_BODY>
    inline void applyImpulseBroadscast(const hkSimdFloat32& impulse, const hkVector4f& linear, const hkVector4f& angJacA, const hkVector4f& angJacB, VelocityAccumulator& accum)
    {
        hkVector4f impA;
        impA.setMul(accum.m_invMassA, impulse);
        if (SINGLE_BODY)
        {
            accum.m_linVelA.addMul(impA.getComponent<3>(), linear);
            accum.m_angVelA.addMul(impA, angJacA);
        }
        else
        {
            hkVector4f impB;
            impB.setMul(accum.m_invMassB, impulse);
            accum.m_linVelA.addMul(impA.getComponent<3>(), linear);
            accum.m_linVelB.subMul(impB.getComponent<3>(), linear);
            accum.m_angVelA.addMul(impA, angJacA);
            accum.m_angVelB.addMul(angJacB, impB);
        }
        accum.m_iterSumImpulses.add(impulse);
    }

    template <int CLIP_ABOVE>
    inline void clipAndStoreImpulse(ImpulseClipper& clipper, hkSimdFloat32& impulse, float* prevImpulseMem)
    {
        hkSimdFloat32 prevImpulse;
        prevImpulse.load<1>(prevImpulseMem);
        clipper.clip<CLIP_ABOVE>(prevImpulse, impulse);
        hkSimdFloat32 impulseApplied;
        impulseApplied.setAdd(prevImpulse, impulse);
        impulseApplied.store<1>(prevImpulseMem);
    }


    template <int BODY_A_ONLY, int NORMAL_MODE, int CLIP_ABOVE, int UPDATE_CONVERGE>
    void solvePairNormal(const hknpStreamContactJacobian* header, const JacAngular* aj0, int pi, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats)
    {
        hkSimdFloat32 dv0 = calcNormalVelDiff<BODY_A_ONLY>(header, aj0, accum);
        if (UPDATE_CONVERGE)
        {
            converge.update(dv0);
        }
        hkSimdFloat32 dv1 = calcNormalVelDiff<BODY_A_ONLY>(header, aj0 + 1, accum);
        if (UPDATE_CONVERGE)
        {
            converge.update(dv1);
        }

        hkSimdFloat32 impulse0 = aj0->getEffMass() * dv0;
        clipAndStoreImpulse<CLIP_ABOVE>(clipper, impulse0, state->normalImpulse(pi));
        applyImpulseBroadscast<BODY_A_ONLY>(impulse0, header->m_normal, aj0->m_angular[0], aj0->m_angular[1], accum);

        hkVector4f dependency;
        dependency.setMul(aj0->m_angular[0], (aj0 + 1)->m_angular[0]);
        dependency.setXYZ_W(dependency, hkVector4f::getConstant<HK_QUADREAL_1>());
        dv1 = dv1 - dependency.dot<4>(accum.m_invMassA) * impulse0;

        hkSimdFloat32 impulse1;
        impulse1.load<1>(state->normalImpulse(pi + 1));
        hkSimdFloat32 checkdv1;
        checkdv1.setMax(impulse1, dv1);
        if (!checkdv1.isLessEqualZero())
        {
            hkSimdFloat32 imp = (aj0 + 1)->getEffMass() * dv1;
            clipAndStoreImpulse<CLIP_ABOVE>(clipper, imp, state->normalImpulse(pi + 1));
            applyImpulseBroadscast<BODY_A_ONLY>(imp, header->m_normal, (aj0 + 1)->m_angular[0], (aj0 + 1)->m_angular[1], accum);
        }
    }


    template <int BODY_A_ONLY, int NORMAL_MODE, int CLIP_ABOVE, int UPDATE_CONVERGE>
    void solvePairNormals(hknpCsUint8Reader& reader, const hknpStreamContactJacobian* header, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats)
    {
        const JacAngular* aj0 = reinterpret_cast<const JacAngular*>(header + 1);
        for (int pi = 0; pi < header->m_numPoints; pi += 2, aj0 += 2)
        {
            solvePairNormal<BODY_A_ONLY, NORMAL_MODE, CLIP_ABOVE, UPDATE_CONVERGE>(header, aj0, pi, accum, clipper, state, converge, stats);
        }
    }

    // src: PC_PDB_2019 0x1416cfde0
    template void solvePairNormals<1, 1, 1, 1>(hknpCsUint8Reader& reader, const hknpStreamContactJacobian* header, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats);
}
}   // namespace ns_StreamContactSolver_solvePairNormals_1_1_1_1
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416d0320
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_StreamContactSolver_solvePairNormals_1_1_0_1 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PDB 1.10.155 (class and members)
struct hknpBodyIdBaseDiscriminant;
struct hknpManifoldCollisionCache;
struct hknpSolverVelocity;

// src: PDB 1.10.155 (class, base, size <0x4> and members)
struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
};

// src: PDB 1.10.155 (class and members)
struct hknpStreamContactJacobian
{
    unsigned char m_type;
    unsigned char m_flags;
    unsigned char m_numPoints;
    unsigned char m_frictionType;
    unsigned char m_modTypes;
    unsigned char m_manifoldType;
    unsigned char m_clipImpulseFraction;
    unsigned char m_padding0;
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    unsigned int m_solverVelIdA;
    unsigned int m_solverVelIdB;
    float m_clipMaxImpulse;
    unsigned int m_padding1;
    hkVector4f m_normal;
    hkPackedUnitVector<3> m_contactPlaneNormal;
    unsigned short m_padding2;
    hknpManifoldCollisionCache* m_manifoldCache;
};

class hknpCsUint8Reader;

namespace StreamContactSolver
{
    // src: PDB 1.10.155 (class and members)
    struct JacAngular
    {
        hkVector4f m_angular[2];

        hkSimdFloat32 getEffMass() const { return m_angular[0].getW(); }
        hkSimdFloat32 getRhs() const { return m_angular[1].getW(); }
    };

    // src: PDB 1.10.155 (class and members)
    struct PairVelocities
    {
        hkVector4f m_angVelA;
        hkVector4f m_angVelB;
        hkVector4f m_linVelA;
        hkVector4f m_linVelB;
    };

    // src: PDB 1.10.155 (class, base and members)
    struct VelocityAccumulator : PairVelocities
    {
        hkVector4f m_invMassA;
        hkVector4f m_invMassB;
        hknpSolverVelocity* m_velA;
        hknpSolverVelocity* m_velB;
        hkSimdFloat32 m_iterSumImpulses;
    };

    // src: PDB 1.10.155 (class and members)
    struct ImpulseClipper
    {
        hkSimdFloat32 maxImpulseThreshold;
        hkSimdFloat32 maxImpulseToAppply;
        float sumUnclipped;
        float sumClipped;
        unsigned int wasClipped;
        bool hasModifier;
        bool enableSticky;

        void clipBelow(const hkSimdFloat32& prevImpulse, hkSimdFloat32& impulse, const hkSimdFloat32& zero) const
        {
            hkSimdFloat32 minImpulse;
            minImpulse = zero;
            if (enableSticky)
            {
                minImpulse.sub(prevImpulse);
            }
            impulse.setMax(minImpulse, impulse);
        }

        void clipAbove(hkSimdFloat32& impulse)
        {
            wasClipped |= impulse.isGreater(maxImpulseThreshold);
            hkSimdFloat32 sc;
            sc.load<1>(&sumClipped);
            hkSimdFloat32 suc;
            suc.load<1>(&sumUnclipped);
            suc.add(impulse);
            hkVector4fComparison over = maxImpulseThreshold.less(impulse);
            impulse.setSelect(over, maxImpulseToAppply, impulse);
            sc.add(impulse);
            suc.store<1>(&sumUnclipped);
            sc.store<1>(&sumClipped);
        }

        template <int CLIP_ABOVE>
        void clip(const hkSimdFloat32& prevImpulse, hkSimdFloat32& impulse, const hkSimdFloat32& zero)
        {
            clipBelow(prevImpulse, impulse, zero);
            if (CLIP_ABOVE)
            {
                clipAbove(impulse);
            }
        }
    };

    // src: PDB 1.10.155 (class and members)
    struct SolveStateHdr
    {
        float frictionFraction;
        float firstNormalImpulse;

        float* normalImpulse(int pi) { return &firstNormalImpulse + pi; }
    };

    // src: PDB 1.10.155 (class and members)
    struct ConvergeState
    {
        hkSimdFloat32 maxDv;

        void update(const hkSimdFloat32& dv) { maxDv.setMax(maxDv, dv); }
    };

    // src: PDB 1.10.155 (class and members)
    struct Stats
    {
        int iter;
        unsigned int id;
        unsigned int solveJacCallCount;
        unsigned int manifoldCount;
        unsigned int contactPointCount;
        unsigned int contactPairPointCount;
        unsigned int solveSingleNoEarlyOutCount;
        unsigned int contiguousManifoldCount;
        unsigned int staticManifoldCount;
        unsigned int staticContactPointCount;
    };

    // src: PDB 1.10.155
    template <int SINGLE_BODY>
    inline hkSimdFloat32 calcNormalVelDiff(const hkVector4f& normal, const JacAngular* aj, const hkVector4f& linVelA, const hkVector4f& angVelA, const hkVector4f& linVelB, const hkVector4f& angVelB)
    {
        hkVector4f a;
        a.setMul(angVelA, aj->m_angular[0]);
        hkVector4f c;
        if (SINGLE_BODY)
        {
            c.setMul(linVelA, normal);
        }
        else
        {
            hkVector4f b;
            b.setMul(angVelB, aj->m_angular[1]);
            c.setSub(linVelA, linVelB);
            c.mul(normal);
            a.add(b);
        }
        a.add(c);
        return a.horizontalAdd<3>();
    }

    // src: PDB 1.10.155
    template <int SINGLE_BODY>
    inline hkSimdFloat32 calcNormalVelDiff(const hknpStreamContactJacobian* jh, const JacAngular* aj, VelocityAccumulator& accum)
    {
        return aj->getRhs() - calcNormalVelDiff<SINGLE_BODY>(jh->m_normal, aj, accum.m_linVelA, accum.m_angVelA, accum.m_linVelB, accum.m_angVelB);
    }

    // src: PDB 1.10.155
    template <int SINGLE_BODY>
    inline void applyImpulseBroadscast(const hkSimdFloat32& impulse, const hkVector4f& linear, const hkVector4f& angJacA, const hkVector4f& angJacB, VelocityAccumulator& accum)
    {
        hkVector4f impA;
        impA.setMul(accum.m_invMassA, impulse);
        if (SINGLE_BODY)
        {
            accum.m_linVelA.addMul(impA.getComponent<3>(), linear);
            accum.m_angVelA.addMul(impA, angJacA);
        }
        else
        {
            hkVector4f impB;
            impB.setMul(accum.m_invMassB, impulse);
            accum.m_linVelA.addMul(impA.getComponent<3>(), linear);
            accum.m_linVelB.subMul(impB.getComponent<3>(), linear);
            accum.m_angVelA.addMul(impA, angJacA);
            accum.m_angVelB.addMul(angJacB, impB);
        }
        accum.m_iterSumImpulses.add(impulse);
    }

    // src: PDB 1.10.155
    template <int CLIP_ABOVE>
    inline void clipAndStoreImpulse(ImpulseClipper& clipper, hkSimdFloat32& impulse, float* prevImpulseMem, const hkSimdFloat32& zero)
    {
        hkSimdFloat32 prevImpulse;
        prevImpulse.load<1>(prevImpulseMem);
        clipper.clip<CLIP_ABOVE>(prevImpulse, impulse, zero);
        hkSimdFloat32 impulseApplied;
        impulseApplied.setAdd(prevImpulse, impulse);
        impulseApplied.store<1>(prevImpulseMem);
    }

    // src: PDB 1.10.155
    template <int SINGLE_BODY>
    inline hkSimdFloat32 calcPairDependency(const hkVector4f& angJac0A, const hkVector4f& angJac0B, const hkVector4f& angJac1A, const hkVector4f& angJac1B, const hkVector4f& invMassA, const hkVector4f& invMassB)
    {
        hkVector4f va;
        va.setMul(angJac0A, angJac1A);
        va.setW(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
        hkSimdFloat32 result = va.dot<4>(invMassA);
        if (!SINGLE_BODY)
        {
            hkVector4f vb;
            vb.setMul(angJac0B, angJac1B);
            vb.setW(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
            result.add(vb.dot<4>(invMassB));
        }
        return result;
    }

    // src: PDB 1.10.155
    template <int BODY_A_ONLY, int APPLY_A_ONLY, int CLIP_ABOVE, int UPDATE_CONVERGE>
    inline void solvePairNormal(const hknpStreamContactJacobian* header, const JacAngular* aj0, int pi, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats)
    {
        hkSimdFloat32 dv0 = calcNormalVelDiff<BODY_A_ONLY>(header, aj0, accum);
        if (UPDATE_CONVERGE)
        {
            converge.update(dv0);
        }
        hkSimdFloat32 zero;
        zero.setZero();
        hkSimdFloat32 dv1 = calcNormalVelDiff<BODY_A_ONLY>(header, aj0 + 1, accum);
        if (UPDATE_CONVERGE)
        {
            converge.update(dv1);
        }

        hkSimdFloat32 impulse0 = aj0[0].getEffMass() * dv0;
        clipAndStoreImpulse<CLIP_ABOVE>(clipper, impulse0, state->normalImpulse(pi), zero);
        applyImpulseBroadscast<BODY_A_ONLY>(impulse0, header->m_normal, aj0[0].m_angular[0], aj0[0].m_angular[1], accum);

        hkSimdFloat32 dep = calcPairDependency<BODY_A_ONLY>(aj0[0].m_angular[0], aj0[0].m_angular[1], aj0[1].m_angular[0], aj0[1].m_angular[1], accum.m_invMassA, accum.m_invMassB);
        dv1.subMul(dep, impulse0);

        hkSimdFloat32 impulse1;
        impulse1.load<1>(state->normalImpulse(pi + 1));
        hkSimdFloat32 checkdv1;
        checkdv1.setMax(impulse1, dv1);
        if (!checkdv1.isLessEqualZero())
        {
            hkSimdFloat32 impulse = aj0[1].getEffMass() * dv1;
            clipAndStoreImpulse<CLIP_ABOVE>(clipper, impulse, state->normalImpulse(pi + 1), zero);
            applyImpulseBroadscast<BODY_A_ONLY>(impulse, header->m_normal, aj0[1].m_angular[0], aj0[1].m_angular[1], accum);
        }
    }

    template <int BODY_A_ONLY, int APPLY_A_ONLY, int CLIP_ABOVE, int UPDATE_CONVERGE>
    void solvePairNormals(hknpCsUint8Reader& reader, const hknpStreamContactJacobian* header, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats);

    // src: PC_PDB_2019 0x1416d0320
    template <>
    void solvePairNormals<1, 1, 0, 1>(hknpCsUint8Reader& reader, const hknpStreamContactJacobian* header, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats)
    {
        const JacAngular* aj0 = reinterpret_cast<const JacAngular*>(header + 1);
        for (int pi = 0; pi < header->m_numPoints; pi += 2, aj0 += 2)
        {
            solvePairNormal<1, 1, 0, 1>(header, aj0, pi, accum, clipper, state, converge, stats);
        }
    }
}
}   // namespace ns_StreamContactSolver_solvePairNormals_1_1_0_1
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416d06e0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_StreamContactSolver_solvePairNormals_0_1_1_1 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// Havok 2014.1 contact solver types, as far as this function needs them.
// src: PC_PDB_2019 (type names, member names and template parameters), reasoned layouts (offsets from the game's code)

struct hknpBodyIdBaseDiscriminant;
struct hknpManifoldCollisionCache;
class hknpCsUint8Reader;
struct hknpSolverVelocity;

struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
};

struct hknpStreamContactJacobian
{
    unsigned char m_type;
    unsigned char m_flags;
    unsigned char m_numPoints;
    unsigned char m_frictionType;
    unsigned char m_modTypes;
    unsigned char m_manifoldType;
    unsigned char m_clipImpulseFraction;
    unsigned char m_padding0;
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    unsigned int m_solverVelIdA;
    unsigned int m_solverVelIdB;
    float m_clipMaxImpulse;
    unsigned int m_padding1;
    hkVector4f m_normal;                          // 20
    hkPackedUnitVector<3> m_contactPlaneNormal;
    unsigned short m_padding2;
    hknpManifoldCollisionCache* m_manifoldCache;
};

namespace StreamContactSolver
{
    // the angular Jacobians of one contact point; w of the first holds the effective mass, w of the second the rhs
    struct JacAngular
    {
        hkVector4f m_angular[2];

        hkSimdFloat32 getEffMass() const { return m_angular[0].getW(); }
        hkSimdFloat32 getRhs() const { return m_angular[1].getW(); }
    };

    struct PairVelocities
    {
        hkVector4f m_angVelA;   // 00
        hkVector4f m_angVelB;   // 10
        hkVector4f m_linVelA;   // 20
        hkVector4f m_linVelB;   // 30
    };

    struct VelocityAccumulator : PairVelocities
    {
        hkVector4f m_invMassA;                 // 40
        hkVector4f m_invMassB;                 // 50
        hknpSolverVelocity* m_velA;            // 60
        hknpSolverVelocity* m_velB;            // 68
        hkSimdFloat32 m_iterSumImpulses;       // 70
    };

    struct ImpulseClipper
    {
        hkSimdFloat32 maxImpulseThreshold;     // 00
        hkSimdFloat32 maxImpulseToAppply;      // 10
        float sumUnclipped;                    // 20
        float sumClipped;                      // 24
        unsigned int wasClipped;               // 28
        bool hasModifier;                      // 2c
        bool enableSticky;                     // 2d

        void clipBelow(const hkSimdFloat32& prevImpulse, hkSimdFloat32& impulse) const
        {
            // Q14: the zero is set in each branch; one setZero before the if makes the zero that a caller's loop hoists
            // take xmm7 instead of the game's xmm5 (solvePairNormals); the bytes of the other instances do not change
            hkSimdFloat32 minImpulse;
            if (enableSticky)
            {
                minImpulse.setZero();
                minImpulse.sub(prevImpulse);
            }
            else
            {
                minImpulse.setZero();
            }
            impulse.setMax(minImpulse, impulse);
        }

        void clipAbove(hkSimdFloat32& impulse)
        {
            wasClipped |= impulse.isGreater(maxImpulseThreshold);
            hkSimdFloat32 sc;
            sc.load<1>(&sumClipped);
            hkSimdFloat32 suc;
            suc.load<1>(&sumUnclipped);
            suc.add(impulse);
            hkVector4fComparison over = maxImpulseThreshold.less(impulse);
            impulse.setSelect(over, maxImpulseToAppply, impulse);
            sc.add(impulse);
            suc.store<1>(&sumUnclipped);
            sc.store<1>(&sumClipped);
        }

        template <int CLIP_ABOVE>
        void clip(const hkSimdFloat32& prevImpulse, hkSimdFloat32& impulse)
        {
            clipBelow(prevImpulse, impulse);
            if (CLIP_ABOVE)
            {
                clipAbove(impulse);
            }
        }
    };

    struct SolveStateHdr
    {
        float frictionFraction;
        float firstNormalImpulse;

        float* normalImpulse(int pi) { return &firstNormalImpulse + pi; }
    };

    struct ConvergeState
    {
        hkSimdFloat32 maxDv;

        void update(const hkSimdFloat32& dv) { maxDv.setMax(maxDv, dv); }
    };

    struct Stats
    {
        int iter;
        unsigned int id;
    };

    template <int SINGLE_BODY>
    inline hkSimdFloat32 calcNormalVelDiff(const hkVector4f& normal, const JacAngular* aj, const hkVector4f& linVelA, const hkVector4f& angVelA, const hkVector4f& linVelB, const hkVector4f& angVelB)
    {
        hkVector4f a;
        hkVector4f c;
        if (SINGLE_BODY)
        {
            a.setMul(angVelA, aj->m_angular[0]);
            c.setMul(linVelA, normal);
            a.add(c);
            return a.horizontalAdd<3>();
        }
        c = aj->m_angular[1];
        c.mul(angVelB);
        c.addMul(angVelA, aj->m_angular[0]);
        hkVector4f d;
        d.setSub(linVelA, linVelB);
        d.mul(normal);
        c.add(d);
        return c.horizontalAdd<3>();
    }

    template <int SINGLE_BODY>
    inline hkSimdFloat32 calcNormalVelDiff(const hknpStreamContactJacobian* jh, const JacAngular* aj, VelocityAccumulator& accum)
    {
        // Q14: the velocity difference is taken into a local before the rhs is read (read inside the expression, the rhs
        // load moves after the dot product and the impulse takes another register)
        const hkSimdFloat32 velDiff = calcNormalVelDiff<SINGLE_BODY>(jh->m_normal, aj, accum.m_linVelA, accum.m_angVelA, accum.m_linVelB, accum.m_angVelB);
        return aj->getRhs() - velDiff;
    }

    template <int SINGLE_BODY>
    inline void applyImpulseBroadscast(const hkSimdFloat32& impulse, const hkVector4f& linear, const hkVector4f& angJacA, const hkVector4f& angJacB, VelocityAccumulator& accum)
    {
        hkVector4f impA;
        impA.setMul(accum.m_invMassA, impulse);
        hkVector4f impB;
        if (!SINGLE_BODY)
        {
            impB.setMul(accum.m_invMassB, impulse);
        }
        accum.m_linVelA.addMul(impA.getComponent<3>(), linear);
        if (!SINGLE_BODY)
        {
            accum.m_linVelB.subMul(impB.getComponent<3>(), linear);
        }
        accum.m_angVelA.addMul(impA, angJacA);
        if (!SINGLE_BODY)
        {
            accum.m_angVelB.addMul(angJacB, impB);
        }
        accum.m_iterSumImpulses.add(impulse);
    }

    template <int CLIP_ABOVE>
    inline void clipAndStoreImpulse(ImpulseClipper& clipper, hkSimdFloat32& impulse, float* prevImpulseMem)
    {
        hkSimdFloat32 prevImpulse;
        prevImpulse.load<1>(prevImpulseMem);
        clipper.clip<CLIP_ABOVE>(prevImpulse, impulse);
        hkSimdFloat32 impulseApplied;
        impulseApplied.setAdd(prevImpulse, impulse);
        impulseApplied.store<1>(prevImpulseMem);
    }

    // The coupling of the pair's two points through body A's inverse mass and inertia (w = 1 adds the linear part).
    // Q14: written as one specialization per body count; the one-body instances need the bare return, and a shared body
    // with a test of BODY_A_ONLY changes the registers of the standalone instances
    template <int BODY_A_ONLY>
    inline hkSimdFloat32 calcPairDependency(const JacAngular* aj0, const JacAngular* aj1, const VelocityAccumulator& accum);

    template <>
    inline hkSimdFloat32 calcPairDependency<1>(const JacAngular* aj0, const JacAngular* aj1, const VelocityAccumulator& accum)
    {
        hkVector4f dependency;
        dependency.setMul(aj0->m_angular[0], aj1->m_angular[0]);
        dependency.setXYZ_W(dependency, hkVector4f::getConstant<HK_QUADREAL_1>());
        return dependency.dot<4>(accum.m_invMassA);
    }

    template <>
    inline hkSimdFloat32 calcPairDependency<0>(const JacAngular* aj0, const JacAngular* aj1, const VelocityAccumulator& accum)
    {
        hkVector4f dependency;
        dependency.setMul(aj0->m_angular[0], aj1->m_angular[0]);
        dependency.setXYZ_W(dependency, hkVector4f::getConstant<HK_QUADREAL_1>());
        // Q14: as the game computes it for two bodies: the W lane is set again and the same body-A product is dotted
        // with body A's inverse mass twice (no body-B angular or inverse-mass read appears in the code)
        dependency.setXYZ_W(dependency, hkVector4f::getConstant<HK_QUADREAL_1>());
        return dependency.dot<4>(accum.m_invMassA) + dependency.dot<4>(accum.m_invMassA);
    }


    template <int BODY_A_ONLY, int NORMAL_MODE, int CLIP_ABOVE, int UPDATE_CONVERGE>
    void solvePairNormal(const hknpStreamContactJacobian* header, const JacAngular* aj0, int pi, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats)
    {
        hkSimdFloat32 dv0 = calcNormalVelDiff<BODY_A_ONLY>(header, aj0, accum);
        if (UPDATE_CONVERGE)
        {
            converge.update(dv0);
        }
        hkSimdFloat32 dv1 = calcNormalVelDiff<BODY_A_ONLY>(header, aj0 + 1, accum);
        if (UPDATE_CONVERGE)
        {
            converge.update(dv1);
        }

        hkSimdFloat32 impulse0 = aj0->getEffMass() * dv0;
        clipAndStoreImpulse<CLIP_ABOVE>(clipper, impulse0, state->normalImpulse(pi));
        applyImpulseBroadscast<BODY_A_ONLY>(impulse0, header->m_normal, aj0->m_angular[0], aj0->m_angular[1], accum);

        dv1.subMul(calcPairDependency<BODY_A_ONLY>(aj0, aj0 + 1, accum), impulse0);

        hkSimdFloat32 impulse1;
        impulse1.load<1>(state->normalImpulse(pi + 1));
        hkSimdFloat32 checkdv1;
        checkdv1.setMax(impulse1, dv1);
        if (!checkdv1.isLessEqualZero())
        {
            hkSimdFloat32 imp = (aj0 + 1)->getEffMass() * dv1;
            clipAndStoreImpulse<CLIP_ABOVE>(clipper, imp, state->normalImpulse(pi + 1));
            applyImpulseBroadscast<BODY_A_ONLY>(imp, header->m_normal, (aj0 + 1)->m_angular[0], (aj0 + 1)->m_angular[1], accum);
        }
    }


    template <int BODY_A_ONLY, int NORMAL_MODE, int CLIP_ABOVE, int UPDATE_CONVERGE>
    void solvePairNormals(hknpCsUint8Reader& reader, const hknpStreamContactJacobian* header, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats)
    {
        const JacAngular* aj0 = reinterpret_cast<const JacAngular*>(header + 1);
        for (int pi = 0; pi < header->m_numPoints; pi += 2, aj0 += 2)
        {
            solvePairNormal<BODY_A_ONLY, NORMAL_MODE, CLIP_ABOVE, UPDATE_CONVERGE>(header, aj0, pi, accum, clipper, state, converge, stats);
        }
    }

    // src: PC_PDB_2019 0x1416d06e0
    template void solvePairNormals<0, 1, 1, 1>(hknpCsUint8Reader& reader, const hknpStreamContactJacobian* header, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats);
}
}   // namespace ns_StreamContactSolver_solvePairNormals_0_1_1_1
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416d0d70
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_StreamContactSolver_solvePairNormals_0_1_0_1 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// Havok 2014.1 contact solver types, as far as this function needs them.
// src: PC_PDB_2019 (type names, member names and template parameters), reasoned layouts (offsets from the game's code)

struct hknpBodyIdBaseDiscriminant;
struct hknpManifoldCollisionCache;
class hknpCsUint8Reader;
struct hknpSolverVelocity;

struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
};

struct hknpStreamContactJacobian
{
    unsigned char m_type;
    unsigned char m_flags;
    unsigned char m_numPoints;
    unsigned char m_frictionType;
    unsigned char m_modTypes;
    unsigned char m_manifoldType;
    unsigned char m_clipImpulseFraction;
    unsigned char m_padding0;
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    unsigned int m_solverVelIdA;
    unsigned int m_solverVelIdB;
    float m_clipMaxImpulse;
    unsigned int m_padding1;
    hkVector4f m_normal;                          // 20
    hkPackedUnitVector<3> m_contactPlaneNormal;
    unsigned short m_padding2;
    hknpManifoldCollisionCache* m_manifoldCache;
};

namespace StreamContactSolver
{
    // the angular Jacobians of one contact point; w of the first holds the effective mass, w of the second the rhs
    struct JacAngular
    {
        hkVector4f m_angular[2];

        hkSimdFloat32 getEffMass() const { return m_angular[0].getW(); }
        hkSimdFloat32 getRhs() const { return m_angular[1].getW(); }
    };

    struct PairVelocities
    {
        hkVector4f m_angVelA;   // 00
        hkVector4f m_angVelB;   // 10
        hkVector4f m_linVelA;   // 20
        hkVector4f m_linVelB;   // 30
    };

    struct VelocityAccumulator : PairVelocities
    {
        hkVector4f m_invMassA;                 // 40
        hkVector4f m_invMassB;                 // 50
        hknpSolverVelocity* m_velA;            // 60
        hknpSolverVelocity* m_velB;            // 68
        hkSimdFloat32 m_iterSumImpulses;       // 70
    };

    struct ImpulseClipper
    {
        hkSimdFloat32 maxImpulseThreshold;     // 00
        hkSimdFloat32 maxImpulseToAppply;      // 10
        float sumUnclipped;                    // 20
        float sumClipped;                      // 24
        unsigned int wasClipped;               // 28
        bool hasModifier;                      // 2c
        bool enableSticky;                     // 2d

        void clipBelow(const hkSimdFloat32& prevImpulse, hkSimdFloat32& impulse) const
        {
            // Q14: the zero is set in each branch; one setZero before the if makes the zero that a caller's loop hoists
            // take xmm7 instead of the game's xmm5 (solvePairNormals); the bytes of the other instances do not change
            hkSimdFloat32 minImpulse;
            if (enableSticky)
            {
                minImpulse.setZero();
                minImpulse.sub(prevImpulse);
            }
            else
            {
                minImpulse.setZero();
            }
            impulse.setMax(minImpulse, impulse);
        }

        void clipAbove(hkSimdFloat32& impulse)
        {
            wasClipped |= impulse.isGreater(maxImpulseThreshold);
            hkSimdFloat32 sc;
            sc.load<1>(&sumClipped);
            hkSimdFloat32 suc;
            suc.load<1>(&sumUnclipped);
            suc.add(impulse);
            hkVector4fComparison over = maxImpulseThreshold.less(impulse);
            impulse.setSelect(over, maxImpulseToAppply, impulse);
            sc.add(impulse);
            suc.store<1>(&sumUnclipped);
            sc.store<1>(&sumClipped);
        }

        template <int CLIP_ABOVE>
        void clip(const hkSimdFloat32& prevImpulse, hkSimdFloat32& impulse)
        {
            clipBelow(prevImpulse, impulse);
            if (CLIP_ABOVE)
            {
                clipAbove(impulse);
            }
        }
    };

    struct SolveStateHdr
    {
        float frictionFraction;
        float firstNormalImpulse;

        float* normalImpulse(int pi) { return &firstNormalImpulse + pi; }
    };

    struct ConvergeState
    {
        hkSimdFloat32 maxDv;

        void update(const hkSimdFloat32& dv) { maxDv.setMax(maxDv, dv); }
    };

    struct Stats
    {
        int iter;
        unsigned int id;
    };

    template <int SINGLE_BODY>
    inline hkSimdFloat32 calcNormalVelDiff(const hkVector4f& normal, const JacAngular* aj, const hkVector4f& linVelA, const hkVector4f& angVelA, const hkVector4f& linVelB, const hkVector4f& angVelB)
    {
        hkVector4f a;
        hkVector4f c;
        if (SINGLE_BODY)
        {
            a.setMul(angVelA, aj->m_angular[0]);
            c.setMul(linVelA, normal);
            a.add(c);
            return a.horizontalAdd<3>();
        }
        c = aj->m_angular[1];
        c.mul(angVelB);
        c.addMul(angVelA, aj->m_angular[0]);
        hkVector4f d;
        d.setSub(linVelA, linVelB);
        d.mul(normal);
        c.add(d);
        return c.horizontalAdd<3>();
    }

    template <int SINGLE_BODY>
    inline hkSimdFloat32 calcNormalVelDiff(const hknpStreamContactJacobian* jh, const JacAngular* aj, VelocityAccumulator& accum)
    {
        // Q14: the velocity difference is taken into a local before the rhs is read (read inside the expression, the rhs
        // load moves after the dot product and the impulse takes another register)
        const hkSimdFloat32 velDiff = calcNormalVelDiff<SINGLE_BODY>(jh->m_normal, aj, accum.m_linVelA, accum.m_angVelA, accum.m_linVelB, accum.m_angVelB);
        return aj->getRhs() - velDiff;
    }

    template <int SINGLE_BODY>
    inline void applyImpulseBroadscast(const hkSimdFloat32& impulse, const hkVector4f& linear, const hkVector4f& angJacA, const hkVector4f& angJacB, VelocityAccumulator& accum)
    {
        hkVector4f impA;
        impA.setMul(accum.m_invMassA, impulse);
        hkVector4f impB;
        if (!SINGLE_BODY)
        {
            impB.setMul(accum.m_invMassB, impulse);
        }
        accum.m_linVelA.addMul(impA.getComponent<3>(), linear);
        if (!SINGLE_BODY)
        {
            accum.m_linVelB.subMul(impB.getComponent<3>(), linear);
        }
        accum.m_angVelA.addMul(impA, angJacA);
        if (!SINGLE_BODY)
        {
            accum.m_angVelB.addMul(angJacB, impB);
        }
        accum.m_iterSumImpulses.add(impulse);
    }

    template <int CLIP_ABOVE>
    inline void clipAndStoreImpulse(ImpulseClipper& clipper, hkSimdFloat32& impulse, float* prevImpulseMem)
    {
        hkSimdFloat32 prevImpulse;
        prevImpulse.load<1>(prevImpulseMem);
        clipper.clip<CLIP_ABOVE>(prevImpulse, impulse);
        hkSimdFloat32 impulseApplied;
        impulseApplied.setAdd(prevImpulse, impulse);
        impulseApplied.store<1>(prevImpulseMem);
    }

    // The coupling of the pair's two points through body A's inverse mass and inertia (w = 1 adds the linear part).
    // Q14: written as one specialization per body count; the one-body instances need the bare return, and a shared body
    // with a test of BODY_A_ONLY changes the registers of the standalone instances
    template <int BODY_A_ONLY>
    inline hkSimdFloat32 calcPairDependency(const JacAngular* aj0, const JacAngular* aj1, const VelocityAccumulator& accum);

    template <>
    inline hkSimdFloat32 calcPairDependency<1>(const JacAngular* aj0, const JacAngular* aj1, const VelocityAccumulator& accum)
    {
        hkVector4f dependency;
        dependency.setMul(aj0->m_angular[0], aj1->m_angular[0]);
        dependency.setXYZ_W(dependency, hkVector4f::getConstant<HK_QUADREAL_1>());
        return dependency.dot<4>(accum.m_invMassA);
    }

    template <>
    inline hkSimdFloat32 calcPairDependency<0>(const JacAngular* aj0, const JacAngular* aj1, const VelocityAccumulator& accum)
    {
        hkVector4f dependency;
        dependency.setMul(aj0->m_angular[0], aj1->m_angular[0]);
        dependency.setXYZ_W(dependency, hkVector4f::getConstant<HK_QUADREAL_1>());
        // Q14: as the game computes it for two bodies: the W lane is set again and the same body-A product is dotted
        // with body A's inverse mass twice (no body-B angular or inverse-mass read appears in the code)
        dependency.setXYZ_W(dependency, hkVector4f::getConstant<HK_QUADREAL_1>());
        return dependency.dot<4>(accum.m_invMassA) + dependency.dot<4>(accum.m_invMassA);
    }


    template <int BODY_A_ONLY, int NORMAL_MODE, int CLIP_ABOVE, int UPDATE_CONVERGE>
    void solvePairNormal(const hknpStreamContactJacobian* header, const JacAngular* aj0, int pi, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats)
    {
        hkSimdFloat32 dv0 = calcNormalVelDiff<BODY_A_ONLY>(header, aj0, accum);
        if (UPDATE_CONVERGE)
        {
            converge.update(dv0);
        }
        hkSimdFloat32 dv1 = calcNormalVelDiff<BODY_A_ONLY>(header, aj0 + 1, accum);
        if (UPDATE_CONVERGE)
        {
            converge.update(dv1);
        }

        hkSimdFloat32 impulse0 = aj0->getEffMass() * dv0;
        clipAndStoreImpulse<CLIP_ABOVE>(clipper, impulse0, state->normalImpulse(pi));
        applyImpulseBroadscast<BODY_A_ONLY>(impulse0, header->m_normal, aj0->m_angular[0], aj0->m_angular[1], accum);

        dv1.subMul(calcPairDependency<BODY_A_ONLY>(aj0, aj0 + 1, accum), impulse0);

        hkSimdFloat32 impulse1;
        impulse1.load<1>(state->normalImpulse(pi + 1));
        hkSimdFloat32 checkdv1;
        checkdv1.setMax(impulse1, dv1);
        if (!checkdv1.isLessEqualZero())
        {
            hkSimdFloat32 imp = (aj0 + 1)->getEffMass() * dv1;
            clipAndStoreImpulse<CLIP_ABOVE>(clipper, imp, state->normalImpulse(pi + 1));
            applyImpulseBroadscast<BODY_A_ONLY>(imp, header->m_normal, (aj0 + 1)->m_angular[0], (aj0 + 1)->m_angular[1], accum);
        }
    }


    template <int BODY_A_ONLY, int NORMAL_MODE, int CLIP_ABOVE, int UPDATE_CONVERGE>
    void solvePairNormals(hknpCsUint8Reader& reader, const hknpStreamContactJacobian* header, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats)
    {
        const JacAngular* aj0 = reinterpret_cast<const JacAngular*>(header + 1);
        for (int pi = 0; pi < header->m_numPoints; pi += 2, aj0 += 2)
        {
            solvePairNormal<BODY_A_ONLY, NORMAL_MODE, CLIP_ABOVE, UPDATE_CONVERGE>(header, aj0, pi, accum, clipper, state, converge, stats);
        }
    }

    // src: PC_PDB_2019 0x1416d0d70
    template void solvePairNormals<0, 1, 0, 1>(hknpCsUint8Reader& reader, const hknpStreamContactJacobian* header, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats);
}
}   // namespace ns_StreamContactSolver_solvePairNormals_0_1_0_1
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416d55f0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpStreamContactSolverTypes_BuildConfig_initConfig {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpModifierManager;

// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T0, I0, ...) are ours; bytes the PDB
// gives no member name for are gaps named by their offset)
struct hknpBodyId
{
    unsigned int m_value;
};

// src: PDB 1.10.155 (members at their offsets, the size, 0x80, gaps named by their offset)
struct hkcdManifold4
{
    int m_numPoints;
    float m_minimumDistance;
    unsigned char unknown008[0x8];
    hkVector4f m_normal;
    hkVector4f m_weldNormal;
    float m_distances[4];
    hkVector4f m_positions[4];
};

// src: PDB 1.10.155 (base, the size, 0x80)
struct hknpManifoldBase : public hkcdManifold4
{
    enum ManifoldType
    {
        TYPE_NORMAL = 0,
        TYPE_TRIGGER = 1,
        TYPE_TOI = 2,
        TYPE_DISABLED = 3
    };
};

template <int I0> struct hknpPaddedManifold;

// src: PDB 1.10.155 (the instance hknpPaddedManifold<0>, base, the members used, at their offsets, the size, 0x100, gaps named by their offset)
template <>
struct hknpPaddedManifold<0> : public hknpManifoldBase
{
    unsigned char unknown080[0x10];
    hkEnum<enum hknpManifoldBase::ManifoldType, unsigned char> m_manifoldType;
    unsigned char unknown091[0x2f];
    hkVector4f m_comAOffset;
    hkVector4f m_comBOffset;
    unsigned char unknown0e0[0x20];
};

// src: PDB 1.10.155 (base, the size, 0x100)
struct hknpManifold : public hknpPaddedManifold<0>
{
};

namespace hknpBodyQuality
{
    enum FlagsEnum;
}
namespace hknpCollisionCacheType
{
    enum Enum;
}

// src: PDB 1.10.155 (members at their offsets, the size, 0x10)
struct hknpCollisionCache
{
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    hkEnum<enum hknpCollisionCacheType::Enum, unsigned char> m_type;
    unsigned char m_sizeDiv16;
    unsigned char unknown00a[0x2];
    unsigned short m_linearTim;
    hkFlags<enum hknpBodyQuality::FlagsEnum, unsigned short> m_qualityFlagsOrTriggerFlags;
};

// src: PDB 1.10.155 (base, the constructor, the size, 0x20, gaps named by their offset)
struct hknpGskCollisionCache : public hknpCollisionCache
{
    hknpGskCollisionCache();

    unsigned char unknown010[0x10];
};

// src: PDB 1.10.155 (members at their offsets, the size, 0x4)
struct hknpManifoldSolverInfo
{
    enum FlagsEnum;

    hkHalf m_frictionRhsMultiplier;
    unsigned char m_manifoldIndex;
    hkFlags<enum hknpManifoldSolverInfo::FlagsEnum, unsigned char> m_flags;
};

// src: PDB 1.10.155 (base, the constructors, the size, 0x4)
struct hknpCollisionFlags : public hkFlags<void, int>
{
    hknpCollisionFlags(const int& other);
    hknpCollisionFlags();
};

namespace hkBlockStreamBase
{
    struct Block;
}

// src: PDB 1.10.155 (base, the constructor, the members used, at their offsets, the size, 0x50, gaps named by their offset)
struct hknpManifoldCollisionCache : public hknpGskCollisionCache
{
    hknpManifoldCollisionCache();

    hknpManifoldSolverInfo m_manifoldSolverInfo;
    hknpCollisionFlags m_collisionFlags;
    unsigned char unknown028[0xa];
    hkHalf m_friction;
    hkHalf m_staticFrictionExtra;
    unsigned char unknown036[0x2];
    hkHalf m_maxImpulse;
    unsigned char m_fractionOfClippedImpulseToApply;
    unsigned char unknown03b[0x15];
};

// src: PDB 1.10.155 (the constructor, the members used, at their offsets, the size, 0x3e0, gaps named by their offset)
class hknpSimulationThreadContext
{
public:
    hknpSimulationThreadContext();

    unsigned char unknown000[0x30];
    hkPadSpu<hknpModifierManager*> m_modifierManager;
    unsigned char unknown038[0x3a8];
};

namespace hknpStreamContactSolverTypes
{
    // src: PDB 1.10.155 (the constructor, the members used, at their offsets, the size, 0xd0, gaps named by their offset)
    struct BuildConfig
    {
        BuildConfig();

        hkVector4f m_comA;
        hkVector4f m_comB;
        hkRotationf m_orientA;
        hkRotationf m_orientB;
        hkSimdFloat32 m_linearRecoveryVel;
        hkSimdFloat32 m_exponentialRecoveryVel;
        hkHalf m_maxImpulse;
        unsigned char m_clipImpulseFraction;
        hkHalf m_friction;
        hkHalf m_staticFrictionExtra;
        hkHalf m_frictionRhsMultiplier;
        hknpCollisionFlags m_bodyFlags;
        unsigned short m_qualityFlags;
        const hknpModifierManager* m_modManager;
        const hknpSimulationThreadContext* m_tc;
        unsigned char unknown0c8[0x8];

        void initConfig(const hknpManifold& manifold, float linRecVel, float expRecVel, const hknpSimulationThreadContext& tc, const hknpManifoldCollisionCache& cache);
    };
}

// src: PC_PDB_2019 0x1416d55f0
void hknpStreamContactSolverTypes::BuildConfig::initConfig(const hknpManifold& manifold, float linRecVel, float expRecVel, const hknpSimulationThreadContext& tc, const hknpManifoldCollisionCache& cache)
{
    const hknpModifierManager* modManager = tc.m_modifierManager; // Q14: the modifier manager read from the thread context, kept for the bytes (the PDB lists no such local; read at its use instead, the target DIFFERS)
    const unsigned short qualityFlags = cache.m_qualityFlagsOrTriggerFlags.get(); // Q14: the quality flags read from the cache, kept for the bytes (the PDB lists no such local; read at each use instead, the target DIFFERS)
    const hknpCollisionFlags bodyFlags = cache.m_collisionFlags; // Q14: the collision flags read from the cache, kept for the bytes (the PDB lists no such local; read at each use instead, the target DIFFERS)

    switch (manifold.m_manifoldType)
    {
    case hknpManifoldBase::TYPE_NORMAL:
        m_maxImpulse = cache.m_maxImpulse;
        m_clipImpulseFraction = cache.m_fractionOfClippedImpulseToApply;
        m_friction = cache.m_friction;
        m_staticFrictionExtra = cache.m_staticFrictionExtra;
        m_frictionRhsMultiplier = cache.m_manifoldSolverInfo.m_frictionRhsMultiplier;
        m_bodyFlags = bodyFlags;
        m_qualityFlags = qualityFlags;
        break;
    case hknpManifoldBase::TYPE_TRIGGER:
        m_maxImpulse.setZero();
        m_clipImpulseFraction = 0xff;
        m_friction.setZero();
        m_staticFrictionExtra.setZero();
        m_frictionRhsMultiplier.setZero();
        m_bodyFlags = bodyFlags;
        m_qualityFlags = qualityFlags;
        break;
    case hknpManifoldBase::TYPE_TOI:
        m_maxImpulse.setZero();
        m_clipImpulseFraction = 0xff;
        m_friction = cache.m_friction;
        m_staticFrictionExtra = cache.m_staticFrictionExtra;
        m_frictionRhsMultiplier = cache.m_manifoldSolverInfo.m_frictionRhsMultiplier;
        m_bodyFlags = bodyFlags;
        m_qualityFlags = qualityFlags;
        break;
    case hknpManifoldBase::TYPE_DISABLED:
        m_maxImpulse.setZero();
        m_clipImpulseFraction = 0xff;
        m_friction.setZero();
        m_staticFrictionExtra.setZero();
        m_frictionRhsMultiplier.setZero();
        m_bodyFlags.clear();
        m_qualityFlags = 0;
        break;
    }

    m_comA.add(manifold.m_comAOffset);
    m_comB.add(manifold.m_comBOffset);
    m_linearRecoveryVel.load<1>(&linRecVel);
    m_exponentialRecoveryVel.load<1>(&expRecVel);
    m_modManager = modManager;
    m_tc = &tc;
}
}   // namespace ns_hknpStreamContactSolverTypes_BuildConfig_initConfig
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
