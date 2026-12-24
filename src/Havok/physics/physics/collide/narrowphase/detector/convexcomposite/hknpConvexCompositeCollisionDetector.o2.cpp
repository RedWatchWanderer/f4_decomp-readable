// Functions of Havok/physics/physics/collide/narrowphase/detector/convexcomposite/hknpConvexCompositeCollisionDetector in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141784880
namespace ns_hknpConvexCompositeCollisionDetector_reuseConvexWithComposite {
struct hknpBody {
  char m_beforeTim[115];
  hkUint8 m_timAngle;
  hkUint16 m_maxTimDistance;
};
class hknpMotion;
class hknpMaterial {
public:
  char properties[80];
};
struct hknpCdBodyBase {
  const hknpBody *m_body;
  const class hknpBodyQuality *m_quality;
  const hknpMotion *m_motion;
  const class hknpShape *m_rootShape;
  const hknpMaterial *m_material;
  unsigned m_shapeKey;
};
struct hknpCdBody : hknpCdBodyBase {};
struct hknpCsContactJacInjector;
class hknpCsUint8Reader;
struct hknpSolverInfo;
class hknpCsJacRange;
class hknpCsUint8Writer;
class hknpCsContactJacWriter;
class hknpSolverVelocity;
struct hknpSolverStepInfo;
struct hknpSolverStep;
struct hknpIdxRange;
class hknpSimulationThreadContext;
class hknpContactSolver : public hkReferencedObject {
public:
  virtual hknpCsJacRange *allocateTemps(hknpCsJacRange *, hknpCsUint8Writer **);
  virtual const hknpCsJacRange *
  solveJacobians(const hknpSimulationThreadContext &,
                 const hknpSolverStepInfo &, const hknpSolverStep &,
                 const hknpCsJacRange *, hknpSolverVelocity *__restrict,
                 hknpSolverVelocity *__restrict, const hknpIdxRange &,
                 const hknpIdxRange &);
  virtual int getContactSolverType();
  virtual void createInjectors(int, hknpCsContactJacInjector **);
  virtual void destroyInjectors(hknpCsContactJacInjector **, int);
  virtual void bindInjectors(hknpCsContactJacInjector **,
                             hknpCsContactJacWriter **, int);
  virtual void flushInjectors(hknpCsContactJacInjector **, int);
  virtual void initInjector(hknpCsContactJacInjector *, const hknpMotion *,
                            const hknpBody *, const hknpMotion *,
                            const hknpBody *);
};
struct hknpModifierManager {
  char m_modifiers[1384];
  hknpContactSolver *m_constraintSolvers[8];
};
class hknpSimulationThreadContext {
public:
  char worldAndQualities[24];
  const hknpMaterial *m_materials;
  char motionProperties[16];
  hknpModifierManager *m_modifierManager;
};
class hknpInternalCollideSharedData {
public:
  char spaceSplitter[24];
  const hknpSolverInfo *m_solverInfo;
};
struct hknpManifoldCollisionCache {
  union {
    unsigned m_bodyA;
    unsigned m_shapeKey;
  };
  unsigned m_bodyB;
  hkUint8 m_type, m_sizeDiv16, m_scratch[2];
  hkUint16 m_linearTim, m_qualityFlagsOrTriggerFlags;
  char m_gskCache[5];
  hkUint8 m_propertyKeysUsed;
  hkUint16 m_shapeBmaterialId;
  char m_solverProperties[16];
  // The stored block and its byte displacement form the Jacobian address.
  const char *m_contactJacobianBlock;
  hkUint16 m_contactJacobianOffset;
  char m_contactData[14];
  hkVector4f m_integratedFrictionRhs;
};
struct hknpConvexConvexManifoldCollisionCache : hknpManifoldCollisionCache {
  hkPackedUnitVector<3> m_normal;
  hkUint16 m_faceIndices;
  hkUint8 m_bestQuad[4];
  hkUint8 m_angularTim;
  hkUint8 m_angularTimPadding;
  hkUint8 m_startPointIndex;
  hkUint16 m_contactCacheLinearTim;
};
extern void *hkBlockStreamBase_Writer_allocateAndAccessNewBlock(void *);
extern const void *hkBlockStreamBase_Consumer_freeAndAdvanceToNewBlock(void *);
extern void hkBlockStreamBase_RandomAccessConsumer_consumeCurrentBlock(void *);
extern hkResult hknpStreamContactSolver_reuseJacobian(const hknpSimulationThreadContext *,
                              const hknpSolverInfo &, const void *,
                              hknpManifoldCollisionCache *,
                              const hknpCdBodyBase &, const hknpCdBodyBase &,
                              hknpCsUint8Reader *, hknpCsContactJacInjector *);
class hknpCollisionCacheWriter {
public:
  void *m_stream;
  char *m_currentBlock;
  int m_currentByteOffset, m_currentBlockNumElems;
  hknpManifoldCollisionCache *reserve() {
    return static_cast<hknpManifoldCollisionCache *>(
        m_currentByteOffset + 384 <= 4064
            ? static_cast<void *>(m_currentBlock + 32 + m_currentByteOffset)
            : hkBlockStreamBase_Writer_allocateAndAccessNewBlock(this));
  }
};
class hknpCollisionCacheConsumer {
public:
  void *m_block;
  const char *m_current;
  int m_numElementsInOtherBlocks, m_numElementsToReadInThisBlock;
  const hknpManifoldCollisionCache *advance(int size) {
    const char *next = m_current + size;
    int left = m_numElementsToReadInThisBlock - 1;
    m_numElementsToReadInThisBlock = left;
    if (left > 0)
      m_current = next;
    else
      next = static_cast<const char *>(hkBlockStreamBase_Consumer_freeAndAdvanceToNewBlock(this));
    return reinterpret_cast<const hknpManifoldCollisionCache *>(next);
  }
};
struct hknpJacobianConsumer {
  void *m_blockStream;
  int m_debugOffset;
  void *m_allocator;
  const char *m_currentBlock;
  int m_numElementsToFreeInCurrentBlock;
  void consume(const char *block, int offset) {
    if (block == m_currentBlock)
      ++m_numElementsToFreeInCurrentBlock;
    else {
      if (m_currentBlock)
        hkBlockStreamBase_RandomAccessConsumer_consumeCurrentBlock(this);
      m_currentBlock = block;
      m_numElementsToFreeInCurrentBlock = 1;
    }
    m_debugOffset = offset;
  }
};
struct hknpReuseContactCacheTimers {
  struct TimerCommand {
    const char *name;
    unsigned m_time0, m_time1;
  };
  struct MultiTimer {
    TimerCommand m_timerCommand;
    unsigned m_callCount;
  } m_reuseContactCache;
  hkPadSpu<unsigned> m_compositeNumCachesReused;
};
struct MultiTimerScope {
  hknpReuseContactCacheTimers::MultiTimer &cmd;
  // The monitoring mode stays fixed for the duration of the cache pass.
  hknpReuseContactCacheTimers::TimerCommand m_start;
  __forceinline MultiTimerScope(hknpReuseContactCacheTimers::MultiTimer &c)
      : cmd(c) {
    if (!cmd.m_timerCommand.m_time1)
      m_start.m_time0 = (unsigned)__rdtsc();
  }
  __forceinline void end() {
    if (!cmd.m_timerCommand.m_time1) {
      unsigned end = (unsigned)__rdtsc(), start = m_start.m_time0;
      if (start > end) {
        cmd.m_timerCommand.m_time0 += end - start - 1;
        ++cmd.m_callCount;
      } else {
        cmd.m_timerCommand.m_time0 += end - start;
        ++cmd.m_callCount;
      }
    }
  }
};
class hknpConvexCompositeCollisionDetector {
public:
  static void reuseConvexWithComposite(const hknpSimulationThreadContext &,
                                       const hknpInternalCollideSharedData &,
                                       const hknpCdBody &,
                                       hknpCdBody *__restrict, int,
                                       hknpCollisionCacheConsumer *__restrict,
                                       hknpCollisionCacheWriter *__restrict,
                                       hknpJacobianConsumer *__restrict,
                                       hknpCsContactJacInjector *__restrict,
                                       hknpReuseContactCacheTimers *__restrict);
};

// src: PC_PDB_2019 0x141784880
void hknpConvexCompositeCollisionDetector::reuseConvexWithComposite(
    const hknpSimulationThreadContext &tl,
    const hknpInternalCollideSharedData &sharedData, const hknpCdBody &cdBodyA,
    hknpCdBody *__restrict cdBodyB, int numKeys,
    hknpCollisionCacheConsumer *__restrict srcChildCacheConsumer,
    hknpCollisionCacheWriter *__restrict childCacheWriter,
    hknpJacobianConsumer *__restrict jacobianConsumer,
    hknpCsContactJacInjector *__restrict jacInjector,
    hknpReuseContactCacheTimers *__restrict collideTimers) {
  MultiTimerScope _multiTimerHelper772(collideTimers->m_reuseContactCache);
  collideTimers->m_compositeNumCachesReused += numKeys;
  const hknpManifoldCollisionCache *src =
      reinterpret_cast<const hknpManifoldCollisionCache *>(
          srcChildCacheConsumer->m_current);
  // The writer reserves a separate output range for the cache copy.
  hknpManifoldCollisionCache *__restrict dst = childCacheWriter->reserve();
  int linearTim =
      cdBodyA.m_body->m_maxTimDistance + cdBodyB->m_body->m_maxTimDistance;
  int angularTim = cdBodyA.m_body->m_timAngle + cdBodyB->m_body->m_timAngle;
  while (--numKeys >= 0) {
    int quads = src->m_sizeDiv16;
    hkString::memCpy16NonEmpty(dst, src, quads);
    src = srcChildCacheConsumer->advance(quads * 16);
    hkMath::prefetch128(hkAddByteOffsetConst(src, 256));
    if (dst->m_sizeDiv16 > 2 && dst->m_contactJacobianBlock) {
      const char *block = dst->m_contactJacobianBlock;
      const hkUlong offset = dst->m_contactJacobianOffset;
      hknpConvexConvexManifoldCollisionCache *cache =
          static_cast<hknpConvexConvexManifoldCollisionCache *>(dst);
      const int delta = int(cache->m_angularTim) - angularTim;
      const hkUint8 remaining = delta < 0 ? 0 : static_cast<hkUint8>(delta);
      cache->m_angularTim = remaining;
      cdBodyB->m_shapeKey = dst->m_shapeKey;
      cdBodyB->m_material = &tl.m_materials[dst->m_shapeBmaterialId];
      hknpContactSolver *solver = tl.m_modifierManager->m_constraintSolvers[0];
      solver->initInjector(jacInjector, cdBodyA.m_motion, cdBodyA.m_body,
                           cdBodyB->m_motion, cdBodyB->m_body);
      hknpStreamContactSolver_reuseJacobian(&tl, *sharedData.m_solverInfo, block + offset, dst, cdBodyA,
                    *cdBodyB, 0, jacInjector);
      jacobianConsumer->consume(block, static_cast<int>(offset));
    }
    dst->m_linearTim = static_cast<hkUint16>(
        hkMath::max2(0, int(dst->m_linearTim) - linearTim));
    ++childCacheWriter->m_currentBlockNumElems;
    childCacheWriter->m_currentByteOffset += dst->m_sizeDiv16 * 16;
    dst = childCacheWriter->reserve();
  }
  _multiTimerHelper772.end();
}
}   // namespace ns_hknpConvexCompositeCollisionDetector_reuseConvexWithComposite

// @f4 0x141787060
namespace ns_hknpGskCollisionCache_setQuality {
// src: PDB 1.10.155
struct hknpCollisionFlags : hkFlags<void, int>
{
};

// src: PDB 1.10.155
struct hknpBodyQuality
{
	enum FlagsEnum
	{
		DROP_MANIFOLD_CACHE = 0x1,
		FORCE_GSK_EXECUTION = 0x2,
		FORCE_GSK_SINGLE_POINT_MANIFOLD = 0x4,
		ALLOW_INTERIOR_TRIANGLE_COLLISIONS = 0x8,
		ENABLE_SILHOUETTE_MANIFOLDS = 0x10,
		USE_HIGHER_QUALITY_CONTACT_SOLVING = 0x40,
		ENABLE_NEIGHBOR_WELDING = 0x80,
		ENABLE_MOTION_WELDING = 0x100,
		ENABLE_TRIANGLE_WELDING = 0x200,
		ANY_WELDING = 0x380,
		ENABLE_CONTACT_CACHING = 0x400,
		REQUEST_LINEAR_ONLY_COLLISION_LOOK_AHEAD = 0x800,
		FORCE_LINEAR_ONLY_COLLISION_LOOK_AHEAD = 0x1000,
		ENABLE_FRICTION_ESTIMATION = 0x2000,
		CUSTOM_NO_SHAPE_KEY_IN_CACHE = 0x4000,
		FIRST_NON_CACHABLE_FLAG = 0x10000,
		CLIP_ANGULAR_VELOCITY = 0x10000,
		USE_DISCRETE_AABB_EXPANSION = 0x20000,
		MERGE_FRICTION_JACOBIANS = 0x40000
	};

	int m_priority;
	hkFlags<FlagsEnum, unsigned int> m_supportedFlags;
	hkFlags<FlagsEnum, unsigned int> m_requestedFlags;
	float m_contactCachingRelativeMovementThreshold;
};

// src: PDB 1.10.155
struct hknpCollisionCache
{
	unsigned int m_bodyA;
	unsigned int m_bodyB;
	unsigned char m_type;
	unsigned char m_sizeDiv16;
	unsigned short m_scratch;
	unsigned short m_linearTim;
	hkFlags<hknpBodyQuality::FlagsEnum, unsigned short> m_qualityFlagsOrTriggerFlags;
};

struct hknpSolverInfo;
struct hknpBody;
struct hknpMaterial;
struct hknpShape;

// src: PDB 1.10.155
struct hknpGskCollisionCache : hknpCollisionCache
{
	unsigned char m_gskCache[5];
	unsigned char m_propertyKeysUsed;
	unsigned short m_shapeBmaterialId;
	unsigned int m_propertyOffsets;
	unsigned int m_separatingNormal;

	void setQuality(hknpSolverInfo const& solverInfo, hknpBody const& bodyA, hknpBodyQuality const* qualityA, hknpMaterial const& materialA, hknpShape const& shapeA, hknpBody const& bodyB, hknpBodyQuality const* qualityB, hknpMaterial const& materialB, hknpShape const& shapeB);
};

// src: PDB 1.10.155
struct hknpSolverInfo
{
	unsigned char m_padding[96];
	hkSimdFloat32 m_distanceToLinearTim;
	unsigned char m_padding2[208];
};

// src: PDB 1.10.155
struct hknpBody
{
	hkTransformf m_transform;
	hknpCollisionFlags m_flags;
	unsigned int m_collisionFilterInfo;
	unsigned char m_padding2[44];
	unsigned short m_maxTimDistance;
	unsigned short m_maxContactDistance;
	unsigned int m_indexIntoActiveListOrDeactivatedIslandId;
	unsigned char m_padding3[20];
};

// src: PDB 1.10.155
struct hknpMaterial
{
	hkStringPtr m_name;
	unsigned int m_isExclusive;
	hknpCollisionFlags m_flags;
	unsigned char m_padding2[40];
	hkHalf m_disablingCollisionsBetweenCvxCvxDynamicObjectsDistance;
	unsigned char m_padding3[22];
};

// src: PDB 1.10.155
struct hknpShape : hkReferencedObject
{
	enum FlagsEnum
	{
		IS_CONVEX_SHAPE = 0x1,
		IS_CONVEX_POLYTOPE_SHAPE = 0x2,
		IS_COMPOSITE_SHAPE = 0x4,
		IS_HEIGHT_FIELD_SHAPE = 0x8,
		USE_SINGLE_POINT_MANIFOLD = 0x10,
		IS_INTERIOR_TRIANGLE = 0x20,
		SUPPORTS_COLLISIONS_WITH_INTERIOR_TRIANGLES = 0x40,
		USE_NORMAL_TO_FIND_SUPPORT_PLANE = 0x80,
		USE_SMALL_FACE_INDICES = 0x100,
		NO_GET_SHAPE_KEYS_ON_SPU = 0x200,
		SHAPE_NOT_SUPPORTED_ON_SPU = 0x400,
		IS_TRIANGLE_OR_QUAD_SHAPE = 0x800,
		IS_QUAD_SHAPE = 0x1000
	};

	hkFlags<FlagsEnum, unsigned short> m_flags;
	unsigned char m_numShapeKeyBits;
	unsigned char m_dispatchType;
	float m_convexRadius;
	unsigned char m_padding[24];
};

extern __m128 const xmm_477fff00477fff00477fff00477fff00;

// src: PC_PDB_2019 0x141787060
void hknpGskCollisionCache::setQuality(hknpSolverInfo const& solverInfo, hknpBody const& bodyA, hknpBodyQuality const* qualityA, hknpMaterial const& materialA, hknpShape const& shapeA, hknpBody const& bodyB, hknpBodyQuality const* qualityB, hknpMaterial const& materialB, hknpShape const& shapeB)
{
	hkFlags<hknpBodyQuality::FlagsEnum, unsigned int> v10;
	// Q14: Use requested flags only when qualityA has lower priority.
	if (qualityA->m_priority >= qualityB->m_priority)
	{
		v10.setAll(qualityB->m_supportedFlags.get());
		v10.andWith(qualityA->m_requestedFlags.get());
	}
	else
	{
		v10.setAll(qualityB->m_requestedFlags.get());
		v10.andWith(qualityA->m_supportedFlags.get());
	}

	if ((((materialB.m_flags.get() | materialA.m_flags.get()) & 0x200000) |
		 ((shapeB.m_flags.get() | shapeA.m_flags.get()) & 0x10)) != 0)
		v10.orWith(4);

	m_qualityFlagsOrTriggerFlags.setAll((unsigned short)v10.get());

	if ((bodyB.m_flags.get() & bodyA.m_flags.get() & 0x800) != 0)
	{
		__m128 v11 = _mm_cvtsi32_ss(_mm_setzero_ps(), bodyA.m_maxContactDistance);
		__m128 v12 = _mm_cvtsi32_ss(_mm_setzero_ps(), bodyB.m_maxContactDistance);
		// Q14: Reuse one scalar slot for both half-distance bit patterns.
		unsigned int factorBits = (unsigned int)((int)materialA.m_disablingCollisionsBetweenCvxCvxDynamicObjectsDistance.getStorage() << 16);
		__m128 v13 = _mm_load_ss(reinterpret_cast<float const*>(&factorBits));
		factorBits = (unsigned int)((int)materialB.m_disablingCollisionsBetweenCvxCvxDynamicObjectsDistance.getStorage() << 16);
		__m128 v14 = _mm_load_ss(reinterpret_cast<float const*>(&factorBits));

		m_linearTim = _mm_cvtsi128_si32(_mm_cvttps_epi32(_mm_min_ps(_mm_max_ps(_mm_add_ps(_mm_mul_ps(_mm_max_ps(_mm_shuffle_ps(v13, v13, 0), _mm_shuffle_ps(v14, v14, 0)), solverInfo.m_distanceToLinearTim.m_real), _mm_add_ps(_mm_shuffle_ps(v12, v12, 0), _mm_shuffle_ps(v11, v11, 0))), _mm_setzero_ps()), xmm_477fff00477fff00477fff00477fff00)));
	}
}
}   // namespace ns_hknpGskCollisionCache_setQuality
