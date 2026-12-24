// Functions of Havok/physics/internal/dynamics/solver/contact/mx/hknpMxContactSolver in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x1417a9120
namespace ns_hkMath_quadReciprocal_hknpMxContactSolver {
// One Newton-Raphson step refining an approximate reciprocal of four floats.
__m128 hkMath_quadReciprocal_hknpMxContactSolver(const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}
}   // namespace ns_hkMath_quadReciprocal_hknpMxContactSolver

// @f4 0x1417a9140
namespace ns_hkMath_quadReciprocalSquareRoot_hknpMxContactSolver {
struct Vector4
{
    __m128 value;
};

// Reciprocal square root of four values with one Newton-Raphson refinement step.
__m128 hkMath_quadReciprocalSquareRoot_hknpMxContactSolver(const Vector4* vector)
{
    const __m128 estimate = _mm_rsqrt_ps(vector->value);
    const __m128 squared = _mm_mul_ps(_mm_mul_ps(vector->value, estimate), estimate);
    const __m128 residual = _mm_sub_ps(_mm_set1_ps(3.0f), squared);
    return _mm_mul_ps(residual, _mm_mul_ps(_mm_set1_ps(0.5f), estimate));
}
}   // namespace ns_hkMath_quadReciprocalSquareRoot_hknpMxContactSolver

// @f4 0x1417a9170
namespace ns_hkMath_prefetch128_hknpMxContactSolver {
// src: PC_PDB_2019 0x1417a9170
// src: Havok Content Tools 2012.1.0

namespace hkMath
{
    // Non-temporal prefetch hint for the cache line holding the given address.
    void prefetch128(const void* p)
    {
        _mm_prefetch((const char*)p, _MM_HINT_NTA);
    }
}
}   // namespace ns_hkMath_prefetch128_hknpMxContactSolver

// @f4 0x1417a9180
namespace ns_hkMath_quadFabs_hknpMxContactSolver {
// src: PC_PDB_2019 0x1417a9180

__m128 hkMath_quadFabs_hknpMxContactSolver(void* self)
{
    __m128i v = _mm_load_si128((const __m128i*)self);
    v = _mm_srli_epi32(_mm_slli_epi32(v, 1), 1);
    return _mm_castsi128_ps(v);
}
}   // namespace ns_hkMath_quadFabs_hknpMxContactSolver

// @f4 0x1417a91a0
namespace ns_hkHalf8Util_unpackSecond {
// src: Havok (a 16-bit float)
class hkHalf16 {
public:
    uint16_t m_value;
};

// src: Havok (four floats in one SSE register)
class hkVector4f {
public:
    __m128 m_quad;
};

// src: PC_PDB_2019 (hkHalf8Util: packs eight halves into 16 bytes and back)
class hkHalf8Util {
public:
    static void unpackSecond(const hkHalf16* packedHalf8, hkVector4f& v1);
};

// The upper four halves as floats: each half moved into the top 16 bits of a float.
// src: PC_PDB_2019 0x1417a91a0
void hkHalf8Util::unpackSecond(const hkHalf16* packedHalf8, hkVector4f& v1) {
    __m128i r = _mm_unpackhi_epi16(_mm_setzero_si128(), *(const __m128i*)packedHalf8);
    v1.m_quad = _mm_castsi128_ps(r);
}
}   // namespace ns_hkHalf8Util_unpackSecond

// @f4 0x1417a91c0
namespace ns_hkHalf8Util_unpackInterleaved_hknpMxContactSolver {
class hkVector4f { public: __m128 m_quad; };
class hkIntVector { public: __m128i m_quad; };

// addr: 0x141997c40
// src: reasoned from instruction sequence matching
void hkHalf8Util_unpackInterleaved_hknpMxContactSolver(const hkIntVector& v, hkVector4f& hi, hkVector4f& lo) {
    __m128i t1 = _mm_srli_epi32(v.m_quad, 16);
    __m128i t0 = _mm_slli_epi32(v.m_quad, 16);
    t1 = _mm_slli_epi32(t1, 16);
    lo.m_quad = _mm_castsi128_ps(t0);
    hi.m_quad = _mm_castsi128_ps(t1);
}
}   // namespace ns_hkHalf8Util_unpackInterleaved_hknpMxContactSolver

// @f4 0x1417a91f0
namespace ns_hkHalf8Util_unpackFirstInterleaved_hknpMxContactSolver {
void hkHalf8Util_unpackFirstInterleaved_hknpMxContactSolver(const __m128i* src, __m128i* dst)
{
    __m128i value = _mm_load_si128(src);
    value = _mm_srli_epi32(value, 16);
    value = _mm_slli_epi32(value, 16);
    _mm_store_ps((float*)dst, _mm_castsi128_ps(value));
}
}   // namespace ns_hkHalf8Util_unpackFirstInterleaved_hknpMxContactSolver

// @f4 0x1417a9210
namespace ns_hkHalf8Util_unpackSecondInterleaved_hknpMxContactSolver {
// src: PC_PDB_2019 0x1417a9210
// hkHalf8Util::unpackSecondInterleaved
// Moves the odd half-float lanes of an interleaved half vector into the low halves
// of the destination words.

namespace hkHalf8Util
{
    void unpackSecondInterleaved(__m128i const& packedHalf8, __m128& v1)
    {
        v1 = _mm_castsi128_ps(_mm_slli_epi32(packedHalf8, 16));
    }
}
}   // namespace ns_hkHalf8Util_unpackSecondInterleaved_hknpMxContactSolver

// @f4 0x1417a9230
namespace ns_hkMxVectorUtil_hkMxVectorfUtil_Implementation_rotateInverseDirectionH_hknpMxContactSolver {
// hkMxVectorUtil::hkMxVectorfUtil_Implementation::rotateInverseDirectionH
// Rotates the three directions of vIn by the inverse of the rotation part
// of the 4x3 matrix, storing the three results in vOut.
// src: PC_PDB_2019 0x1417a9230
void hkMxVectorUtil_hkMxVectorfUtil_Implementation_rotateInverseDirectionH_hknpMxContactSolver(const hkMxVectorf<4>& mat, const hkMxVectorf<3>& vIn, hkMxVectorf<3>& vOut)
{
    hkVector4f m0, m1, m2;

    mat.getVector<0>(m0);
    mat.getVector<1>(m1);
    mat.getVector<2>(m2);
    {
        const hkQuadFloat32 tempLow = _mm_unpacklo_ps(m0.m_quad, m1.m_quad);
        const hkQuadFloat32 tempHigh = _mm_shuffle_ps(_mm_unpackhi_ps(m0.m_quad, m1.m_quad), m2.m_quad, 0xE4);
        m0.m_quad = _mm_movelh_ps(tempLow, m2.m_quad);
        m1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(m0.m_quad, tempLow), m2.m_quad, 0xD4);
        m2.m_quad = tempHigh;
    }

    hkVector4f in0, in1, in2;
    {
        vIn.getVector<0>(in0);
        vIn.getVector<1>(in1);
        vIn.getVector<2>(in2);
    }

    hkVector4f xb, yb, zb;
    hkVector4f out;
    {
        xb.setBroadcast<0>(in0);
        yb.setBroadcast<1>(in0);
        zb.setBroadcast<2>(in0);

        out.setMul(xb, m0);
        out.addMul(yb, m1);
        out.addMul(zb, m2);
        vOut.setVector<0>(out);
    }
    {
        xb.setBroadcast<0>(in1);
        yb.setBroadcast<1>(in1);
        zb.setBroadcast<2>(in1);

        out.setMul(xb, m0);
        out.addMul(yb, m1);
        out.addMul(zb, m2);
        vOut.setVector<1>(out);
    }
    {
        xb.setBroadcast<0>(in2);
        yb.setBroadcast<1>(in2);
        zb.setBroadcast<2>(in2);

        out.setMul(xb, m0);
        out.addMul(yb, m1);
        out.addMul(zb, m2);
        vOut.setVector<2>(out);
    }
}
}   // namespace ns_hkMxVectorUtil_hkMxVectorfUtil_Implementation_rotateInverseDirectionH_hknpMxContactSolver

// @f4 0x1417b7600
namespace ns_hkBlockStream_Writer_write16_hknpMxContactJacobianBase_1 {
typedef __m128 hkQuadReal;

template <int N>
struct hknpMxContactJacobianBase
{
	unsigned char m_data[336];
};

struct hkBlockStreamBlock
{
	unsigned char m_header[0x20];
	unsigned char m_data[0xfe0];

	void* begin() { return m_data; }
};

class hkBlockStreamBase
{
public:
	enum
	{
		BLOCK_DATA_SIZE = 0xfe0
	};

	class Writer
	{
	protected:
		void* allocateAndAccessNewBlock();

	public:
		void* m_blockStream;
		hkBlockStreamBlock* m_currentBlock;
		int m_currentByteLocation;
		int m_currentBlockNumElems;
		unsigned char pad18[0x28 - 0x18];

		__forceinline void* reserve(int numBytes)
		{
			const int byteLocation = m_currentByteLocation;
			if (byteLocation + numBytes <= BLOCK_DATA_SIZE)
			{
				return static_cast<unsigned char*>(m_currentBlock->begin()) + byteLocation;
			}
			return allocateAndAccessNewBlock();
		}

		__forceinline void advance(int numBytes)
		{
			m_currentByteLocation += numBytes;
			m_currentBlockNumElems++;
		}
	};
};

namespace hkString
{
	__forceinline void memCpy16NonEmpty(void* dst, const void* src, int numQuads)
	{
		const hkQuadReal* s = static_cast<const hkQuadReal*>(src);
		hkQuadReal* d = static_cast<hkQuadReal*>(dst);
		do
		{
			*d++ = *s++;
		} while (--numQuads > 0);
	}
}

template <class T>
class hkBlockStream : public hkBlockStreamBase
{
public:
	class Writer : public hkBlockStreamBase::Writer
	{
	public:
		template <class S>
		S* write16(const S* __restrict data, int numBytes);
	};
};

// src: PC_PDB_2019 0x1417b7600
template <class T>
template <class S>
S* hkBlockStream<T>::Writer::write16(const S* __restrict data, int numBytes)
{
	S* dst = static_cast<S*>(reserve(numBytes));
	hkString::memCpy16NonEmpty(dst, data, numBytes >> 4);
	advance(numBytes);
	return dst;
}

template hknpMxContactJacobianBase<1>* hkBlockStream<unsigned char>::Writer::write16<hknpMxContactJacobianBase<1> >(const hknpMxContactJacobianBase<1>* __restrict data, int numBytes);
}   // namespace ns_hkBlockStream_Writer_write16_hknpMxContactJacobianBase_1

// @f4 0x1417b7790
namespace ns_hknpMxJacobianSorter_getJacobianLocation_hknpMxContactSolver {
struct ArenaBlock {
    uint64_t unk00;
    char* data;
    int32_t offset;
    int32_t count;
};

struct ArenaOwner {
    uint8_t unk000[0x810];
    ArenaBlock* block;
};

void* hkBlockStreamBase_Writer_allocateAndAccessNewBlock(ArenaBlock* block);

int hknpMxJacobianSorter_getJacobianLocation_hknpMxContactSolver(ArenaOwner* owner, int unused, void** out1, void** out2)
{
    ArenaBlock* block = owner->block;
    int32_t offset = block->offset;
    void* result;
    if (offset + 0x150 <= 0xfe0)
        result = block->data + 0x20 + offset;
    else
        result = hkBlockStreamBase_Writer_allocateAndAccessNewBlock(block);

    *out1 = result;
    *out2 = result;

    ArenaBlock* block2 = owner->block;
    block2->offset += 0x150;
    ++block2->count;
    return 0;
}
}   // namespace ns_hknpMxJacobianSorter_getJacobianLocation_hknpMxContactSolver

// @f4 0x1417b7800
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpMxContactSolverSetup_BuildConfig_init_hknpMxContactSolver {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hknpMxContactSolverSetup::BuildConfig::_init (0x1417b7800, 305 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ?_init@BuildConfig@hknpMxContactSolverSetup@@QEAAXPEBVhknpMotion@@0@Z
// signature:  public: void __cdecl hknpMxContactSolverSetup::BuildConfig::_init(class hknpMotion const *,class hknpMotion const *)
// params:     hknpMotion const * motionA, hknpMotion const * motionB
// locals:     g_vectorfConstants  (names only: the PDB facts carry no local types)
// inlined:    _resetAvgPoint, convertQuaternionToRotation
// object:     hknpMxContactSolver.obj  (module hknpMxContactSolver.obj, compiler 17.0.61219.0, build_diff relocations only, tier high)
// source:     Havok/Physics/Internal/Dynamics/Solver/Contact/Mx/hknpMxContactSolver.cpp
// flags:      -Zi -W4 -WX -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Internal/hknpInternal.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_PHYSICS_BUILD HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_OLD_VECTOR4_INTERFACE HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION _UNICODE UNICODE
// class hdr:  Havok/physics/internal/dynamics/solver/contact/mx/hknpmxcontactsolversetup.h:45
// types:      5 defined here, 3 forward-declared, 0 enums
// Every field below is at its PDB offset; the checks at the end generate no code.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

struct hknpBodyId;
struct hknpBodyIdBaseDiscriminant;
class hknpMotion;
struct hknpMotionPropertiesId;
struct hknpMotionPropertiesIdBaseDiscriminant;
class hknpMxContactSolverSetup;
struct hknpSolverIdDiscriminant;
// Havok/physics/internal/dynamics/solver/contact/mx/hknpmxcontactsolversetup.h:20  (size 0x1)
class hknpMxContactSolverSetup
{
public:
    struct BuildConfig;
    // Havok/physics/internal/dynamics/solver/contact/mx/hknpmxcontactsolversetup.h:45  (size 0xa0)
    struct BuildConfig
    {
        void _init(hknpMotion const * motionA, hknpMotion const * motionB);   // the target
        hkRotationf m_wRmotionA;   // 0x0
        hkRotationf m_wRmotionB;   // 0x30
        unsigned int m_mergeFriction;   // 0x60
        int m_numPoints;   // 0x64
        float m_previousImpulses;   // 0x68
        hkVector4f m_contactAvgPosition;   // 0x70
        hkVector4f m_contactAvgNormal;   // 0x80
        hkVector4f m_M2;   // 0x90
    };
};
// havok/source/physics/physics/dynamics/body/hknpbodyid.h:18  (size 0x4)
struct hknpBodyId : public hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>
{
};
// havok/source/physics/physics/dynamics/motion/hknpmotionpropertiesid.h:18  (size 0x2)
struct hknpMotionPropertiesId : public hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>
{
};
// havok/source/physics/physics/dynamics/motion/hknpmotion.h:39  (size 0x80)
class hknpMotion
{
public:
    hkVector4f m_centerOfMassAndMassFactor;   // 0x0
    hkQuaternionf m_orientation;   // 0x10
    hkHalf m_inverseInertia[4];   // 0x20
    hknpBodyId m_firstAttachedBodyId;   // 0x28
    hkHandle<unsigned int,2147483647,hknpSolverIdDiscriminant> m_solverId;   // 0x2c
    hkHalf m_linearVelocityCage[3];   // 0x30
    hkHalf m_integrationFactor;   // 0x36
    hknpMotionPropertiesId m_motionPropertiesId;   // 0x38
    hkHalf m_maxLinearAccelerationDistancePerStep;   // 0x3a
    hkHalf m_maxRotationToPreventTunneling;   // 0x3c
    unsigned char m_cellIndex;   // 0x3e
    unsigned char m_spaceSplitterWeight;   // 0x3f
    hkVector4f m_linearVelocity;   // 0x40
    hkVector4f m_angularVelocity;   // 0x50
    hkVector4f m_previousStepLinearVelocity;   // 0x60
    hkVector4f m_previousStepAngularVelocity;   // 0x70
};


extern __declspec(align(16)) const hkUint32 hkVector4UtilImpl_float_convertQuaternionToRotation_negateMask1[4];
extern __declspec(align(16)) const hkUint32 hkVector4UtilImpl_float_convertQuaternionToRotation_negateMask0[4];

inline void quatToRot(const hkQuaternionf& qi, hkRotationf& rotationOut)
{
    const hkQuadFloat32 xyzw = qi.m_vec.m_quad;
    const hkQuadFloat32 xyzw2 = _mm_add_ps(xyzw, xyzw);
    hkQuadFloat32 tmp2 = _mm_shuffle_ps(xyzw, xyzw, (((1) << 6) | ((0) << 4) | ((0) << 2) | ((1))));
    hkQuadFloat32 tmp3 = _mm_shuffle_ps(xyzw2, xyzw2, (((2) << 6) | ((2) << 4) | ((1) << 2) | ((1))));
    tmp2 = _mm_mul_ps(tmp2, tmp3);
    hkQuadFloat32 tmp4 = _mm_shuffle_ps(xyzw, xyzw, (((3) << 6) | ((3) << 4) | ((3) << 2) | ((2))));
    hkQuadFloat32 tmp5 = _mm_shuffle_ps(xyzw2, xyzw2, (((0) << 6) | ((1) << 4) | ((2) << 2) | ((2))));
    tmp4 = _mm_mul_ps(tmp4, tmp5);
    hkQuadFloat32 tmp1 = _mm_mul_ss(xyzw, xyzw2);
    hkQuadFloat32 tmp6 = g_vectorfConstants[HK_QUADREAL_1000];
    tmp6 = _mm_sub_ss(tmp6, tmp1);
    tmp6 = _mm_sub_ss(tmp6, tmp2);
    tmp2 = _mm_xor_ps(tmp2, *(const hkQuadFloat32*)&hkVector4UtilImpl_float_convertQuaternionToRotation_negateMask0);
    tmp4 = _mm_xor_ps(tmp4, *(const hkQuadFloat32*)&hkVector4UtilImpl_float_convertQuaternionToRotation_negateMask1);
    tmp4 = _mm_add_ss(tmp4, g_vectorfConstants[HK_QUADREAL_1000]);
    tmp3 = _mm_sub_ps(tmp4, tmp2);
    rotationOut.setColumn<0>((const hkVector4f&)tmp3);
    tmp2 = _mm_move_ss(tmp2, tmp1);
    tmp4 = _mm_xor_ps(tmp4, *(const hkQuadFloat32*)&hkVector4UtilImpl_float_convertQuaternionToRotation_negateMask0);
    tmp4 = _mm_sub_ps(tmp4, tmp2);
    tmp4 = _mm_shuffle_ps(tmp4, tmp4, (((2) << 6) | ((3) << 4) | ((0) << 2) | ((1))));
    rotationOut.setColumn<1>((const hkVector4f&)tmp4);
    tmp3 = _mm_movehl_ps(tmp3, tmp4);
    tmp3 = _mm_shuffle_ps(tmp3, tmp6, (((2) << 6) | ((0) << 4) | ((3) << 2) | ((1))));
    rotationOut.setColumn<2>((const hkVector4f&)tmp3);
}

void hknpMxContactSolverSetup::BuildConfig::_init(hknpMotion const * motionA, hknpMotion const * motionB)
{
    m_mergeFriction = 0;
    quatToRot(motionA->m_orientation, m_wRmotionA);
    quatToRot(motionB->m_orientation, m_wRmotionB);
    m_numPoints = 1;
    m_previousImpulses = 0.0f;
    m_contactAvgPosition.setZero();
    m_M2.setZero();
    m_contactAvgNormal.setZero();
}
}   // namespace ns_hknpMxContactSolverSetup_BuildConfig_init_hknpMxContactSolver
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417b7dc0
namespace ns_hknpMxJacobianSorter_flushElementRange {
__declspec(align(16)) struct MxJacobianElement
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
};

struct JacobianSorter
{
    MxJacobianElement elements[128];
    int searchOffset;
    int numOpenElements;
};

// src: PC_PDB_2019 0x1417b7dc0
void hknpMxJacobianSorter_flushElementRange(JacobianSorter* sorter, int startIndex, int numElementsToFlush)
{
    int numElems = sorter->numOpenElements;
    if (numElementsToFlush == 0)
        return;

    int end = startIndex + numElementsToFlush;
    MxJacobianElement* first = &sorter->elements[startIndex];
    MxJacobianElement* cursor = first;
    int k = startIndex;
    for (; k < end; k++)
    {
        cursor->unk00 = 0;
        cursor++;
    }

    MxJacobianElement* dst = first;
    for (; k < numElems; k++)
    {
        *dst++ = *cursor++;
    }

    sorter->numOpenElements = numElems - numElementsToFlush;
}
}   // namespace ns_hknpMxJacobianSorter_flushElementRange

// @f4 0x1417b7e50
namespace ns_hknpModifierManager_getCombinedBodyFlagsSafe {
// src: PC_PDB_2019 0x1417b7e50

typedef struct { int m_value; } hknpCollisionFlags;

typedef struct { char pad[0x40]; int m_collisionFlags; } hknpBody;
typedef struct { char pad[0xc]; int m_flags; } hknpMaterial;

typedef struct {
    hknpBody const* m_body;
    void const* m_quality;
    void const* m_motion;
    void const* m_rootShape;
    hknpMaterial const* m_material;
    unsigned int m_shapeKey;
} hknpCdBodyBase;

class hknpModifierManager {
    char m_pad[0x5f0];
public:
    int m_globalBodyFlags;
    hknpCollisionFlags getCombinedBodyFlagsSafe(hknpCdBodyBase const& a, hknpCdBodyBase const& b) const;
};

static inline hknpCollisionFlags _getCombinedBodyFlags(hknpCdBodyBase const& a, hknpCdBodyBase const& b) {
    unsigned int f = (a.m_body ? a.m_body->m_collisionFlags : 0u)
                   | (b.m_body ? b.m_body->m_collisionFlags : 0u);
    hknpCollisionFlags r; r.m_value = (int)f; return r;
}
hknpCollisionFlags hknpModifierManager::getCombinedBodyFlagsSafe(hknpCdBodyBase const& a, hknpCdBodyBase const& b) const
{
    hknpCollisionFlags bf = _getCombinedBodyFlags(a, b);
    unsigned int matA = a.m_material ? a.m_material->m_flags : 0u;
    unsigned int matB = b.m_material ? b.m_material->m_flags : 0u;
    unsigned int combined = (unsigned int)m_globalBodyFlags | matA | matB | (unsigned int)bf.m_value;
    hknpCollisionFlags r; r.m_value = (int)combined; return r;
}
}   // namespace ns_hknpModifierManager_getCombinedBodyFlagsSafe

// @f4 0x1417b7f20
namespace ns_hknpMxJacobianSorter_MxJacobianElement_initAndReserveEntry {
template <int N>
struct hknpMxContactJacobianBase;

struct hknpCsContactJacWriter
{
    uintptr_t m_stream;
    uint8_t* m_currentBlock;
    int32_t m_blockOffset;
    int32_t m_blockCount;
};

extern "C" void* hkBlockStreamBase_Writer_allocateAndAccessNewBlock(hknpCsContactJacWriter* writer);

struct hknpMxJacobianSorter
{
    struct MxJacobianElement
    {
        int32_t m_numJacUsed;
        uint32_t m_usedBodiesHashCode;
        hknpMxContactJacobianBase<1>* m_jacs;

        int initAndReserveEntry(uint32_t bodyIdsHashCode, int time, hknpCsContactJacWriter* __restrict jacWriter, hknpMxContactJacobianBase<1>** jacOut, hknpMxContactJacobianBase<1>** __restrict jacOnPpuOut);
    };
};

int hknpMxJacobianSorter::MxJacobianElement::initAndReserveEntry(uint32_t bodyIdsHashCode, int time, hknpCsContactJacWriter* __restrict jacWriter, hknpMxContactJacobianBase<1>** jacOut, hknpMxContactJacobianBase<1>** __restrict jacOnPpuOut)
{
    m_usedBodiesHashCode = bodyIdsHashCode;
    m_numJacUsed = 1;

    int32_t offset = jacWriter->m_blockOffset;
    hknpMxContactJacobianBase<1>* jacobians;

    if (offset + 0x150 <= 0xfe0)
    {
        jacobians = (hknpMxContactJacobianBase<1>*)((uint8_t*)jacWriter->m_currentBlock + 0x20 + offset);
    }
    else
    {
        jacobians = (hknpMxContactJacobianBase<1>*)hkBlockStreamBase_Writer_allocateAndAccessNewBlock(jacWriter);
    }

    jacWriter->m_blockOffset += 0x150;
    jacWriter->m_blockCount++;

    *jacOut = jacobians;
    *jacOnPpuOut = jacobians;
    m_jacs = jacobians;

    return 0;
}
}   // namespace ns_hknpMxJacobianSorter_MxJacobianElement_initAndReserveEntry
