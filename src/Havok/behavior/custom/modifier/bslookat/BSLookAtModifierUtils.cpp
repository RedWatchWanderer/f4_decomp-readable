// Functions of Havok/behavior/custom/modifier/bslookat/BSLookAtModifierUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>

// @f4 0x14200b020
namespace ns_BSLookAtModifierUtils_DrawDebugTargetLocation {
extern void* hkSingleton_hkDebugDisplay_s_instance;
extern int hkDebugDisplayProcess_m_tag;
extern const float real_41200000;

void hkDebugDisplay_displayStar(void* manager, void* arg, float radius, int color, int flags, int extra);

void BSLookAtModifierUtils_DrawDebugTargetLocation(void* arg)
{
    hkDebugDisplay_displayStar(hkSingleton_hkDebugDisplay_s_instance, arg, real_41200000, 0xff4982b8, 0, hkDebugDisplayProcess_m_tag);
}
}   // namespace ns_BSLookAtModifierUtils_DrawDebugTargetLocation

// @f4 0x14200b060
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace ns_BSLookAtModifierUtils_DrawDebugBoneAxis {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2


class hkDebugDisplay : public hkReferencedObject
{
public:
    void displayLine(const hkVector4f& start, const hkVector4f& end, unsigned int color, int id, int tag);
    void displayArrow(const hkVector4f& from, const hkVector4f& dir, unsigned int color, int id, int tag);
};
extern hkDebugDisplay* hkSingleton_hkDebugDisplay_s_instance;   // hkSingleton<hkDebugDisplay>::s_instance
extern int hkDebugDisplayProcess_m_tag;               // debug display tag

class BSLookAtModifierUtils {
protected:
    static void DrawDebugBoneAxis(const hkQsTransformf &arCharacterWorldFromModelC, const hkQsTransformf &arBoneTransMSC, const hkVector4f &arBoneAxisLSC, int aiColor);
};

// src: PC_PDB_2019 0x14200b060
void BSLookAtModifierUtils::DrawDebugBoneAxis(const hkQsTransformf &arCharacterWorldFromModelC, const hkQsTransformf &arBoneTransMSC, const hkVector4f &arBoneAxisLSC, int aiColor) {
    hkVector4f bonePos;
    bonePos._setRotatedDir(arCharacterWorldFromModelC.m_rotation, arBoneTransMSC.m_translation);
    bonePos.add(arCharacterWorldFromModelC.m_translation);
    hkVector4f axis;
    axis.setRotatedDir(arBoneTransMSC.m_rotation, arBoneAxisLSC);
    axis.setRotatedDir(arCharacterWorldFromModelC.m_rotation, axis);
    hkVector4f end;
    end.setAddMul(bonePos, axis, hkSimdFloat32(100.0f));
    hkSingleton_hkDebugDisplay_s_instance->displayLine(bonePos, end, aiColor, 0, hkDebugDisplayProcess_m_tag);
    axis.mul(hkSimdFloat32(10.0f));
    hkSingleton_hkDebugDisplay_s_instance->displayArrow(end, axis, aiColor, 0, hkDebugDisplayProcess_m_tag);
}
}   // namespace ns_BSLookAtModifierUtils_DrawDebugBoneAxis
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x14200b1a0
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_BSLookAtModifierUtils_DrawDebugBoneLimitCone {
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

class hkDebugDisplay {
public:
    void displayLine(const hkVector4f&, const hkVector4f&, unsigned, int, int);
};
extern hkDebugDisplay* hkSingleton_hkDebugDisplay_s_instance;
extern int hkDebugDisplayProcess_m_tag;
class BSLookAtModifierUtils {
protected:
    static void DrawDebugBoneLimitCone(const hkQsTransformf&, const hkQsTransformf&,
                                       const hkVector4f&, const hkVector4f&, float);
};

// src: PC_PDB_2019 0x14200b1a0
void BSLookAtModifierUtils::DrawDebugBoneLimitCone(const hkQsTransformf& arCharacterWorldFromModelC,
    const hkQsTransformf& arBoneTransMSC, const hkVector4f& arBoneAxisMSC,
    const hkVector4f& arLimitVectorC, float aLimitAngle)
{
    hkVector4f bonePosWS, boneAxisWS;
    bonePosWS._setRotatedDir(arCharacterWorldFromModelC.m_rotation, arBoneTransMSC.m_translation);
    bonePosWS.add(arCharacterWorldFromModelC.m_translation);
    boneAxisWS.setRotatedDir(arCharacterWorldFromModelC.m_rotation, arBoneAxisMSC);
    hkQuaternionf q;
    hkVector4f limitAxis1MS, limitAxisEndPos1WS;
    q.setAxisAngle(arLimitVectorC, aLimitAngle);
    limitAxis1MS.setRotatedDir(q, boneAxisWS);
    limitAxis1MS.setRotatedDir(arCharacterWorldFromModelC.m_rotation, limitAxis1MS);
    hkSimdFloat32 length; length.m_real = _mm_set1_ps(50.0f);
    limitAxisEndPos1WS.setAddMul(bonePosWS, limitAxis1MS, length);
    hkVector4f limitAxis2MS, limitAxisEndPos2WS;
    q.setAxisAngle(arLimitVectorC, -aLimitAngle);
    limitAxis2MS.setRotatedDir(q, boneAxisWS);
    limitAxis2MS.setRotatedDir(arCharacterWorldFromModelC.m_rotation, limitAxis2MS);
    limitAxisEndPos2WS.setAddMul(bonePosWS, limitAxis2MS, length);
    hkVector4f cross;
    cross = arLimitVectorC;
    cross.setCross(boneAxisWS, cross);
    cross.normalize<3>();
    hkVector4f limitAxis3MS, limitAxisEndPos3WS;
    q.setAxisAngle(cross, aLimitAngle);
    limitAxis3MS.setRotatedDir(q, boneAxisWS);
    limitAxis3MS.setRotatedDir(arCharacterWorldFromModelC.m_rotation, limitAxis3MS);
    limitAxisEndPos3WS.setAddMul(bonePosWS, limitAxis3MS, length);
    hkVector4f limitAxis4MS, limitAxisEndPos4WS;
    q.setAxisAngle(cross, -aLimitAngle);
    limitAxis4MS.setRotatedDir(q, boneAxisWS);
    limitAxis4MS.setRotatedDir(arCharacterWorldFromModelC.m_rotation, limitAxis4MS);
    limitAxisEndPos4WS.setAddMul(bonePosWS, limitAxis4MS, length);
    hkSingleton_hkDebugDisplay_s_instance->displayLine(bonePosWS, limitAxisEndPos1WS, 0xff7f7f7f, 0, hkDebugDisplayProcess_m_tag);
    hkSingleton_hkDebugDisplay_s_instance->displayLine(bonePosWS, limitAxisEndPos2WS, 0xff7f7f7f, 0, hkDebugDisplayProcess_m_tag);
    hkSingleton_hkDebugDisplay_s_instance->displayLine(bonePosWS, limitAxisEndPos3WS, 0xff7f7f7f, 0, hkDebugDisplayProcess_m_tag);
    hkSingleton_hkDebugDisplay_s_instance->displayLine(bonePosWS, limitAxisEndPos4WS, 0xff7f7f7f, 0, hkDebugDisplayProcess_m_tag);
    hkSingleton_hkDebugDisplay_s_instance->displayLine(limitAxisEndPos1WS, limitAxisEndPos3WS, 0xff7f7f7f, 0, hkDebugDisplayProcess_m_tag);
    hkSingleton_hkDebugDisplay_s_instance->displayLine(limitAxisEndPos3WS, limitAxisEndPos2WS, 0xff7f7f7f, 0, hkDebugDisplayProcess_m_tag);
    hkSingleton_hkDebugDisplay_s_instance->displayLine(limitAxisEndPos2WS, limitAxisEndPos4WS, 0xff7f7f7f, 0, hkDebugDisplayProcess_m_tag);
    hkSingleton_hkDebugDisplay_s_instance->displayLine(limitAxisEndPos4WS, limitAxisEndPos1WS, 0xff7f7f7f, 0, hkDebugDisplayProcess_m_tag);
}
}   // namespace ns_BSLookAtModifierUtils_DrawDebugBoneLimitCone
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x14200b750
namespace ns_GetVerticalPlaneAngleToTarget {
extern const __m128 hkMath_hkSse_signMask; // sign mask, 0x80000000 in every lane
extern const __m128 hkMath_hkSse_piOver2; // half pi in every lane
extern const __m128 hkMath_hkSse_floatOne; // 1.0f in every lane
extern const __m128 hkMath_hkSse_floatHalf; // 0.5f in every lane
extern const __m128 linearLimit_BSLookAtModifierUtils; // linear-range limit, 1e-4f
extern const __m128 coeff4_BSLookAtModifierUtils; // arc-sine polynomial coefficient 4
extern const __m128 coeff3_BSLookAtModifierUtils; // arc-sine polynomial coefficient 3
extern const __m128 coeff2_BSLookAtModifierUtils; // arc-sine polynomial coefficient 2
extern const __m128 coeff1_BSLookAtModifierUtils; // arc-sine polynomial coefficient 1
extern const __m128 coeff0_BSLookAtModifierUtils; // arc-sine polynomial coefficient 0
extern const float real_3fc90fdb;  // half pi, scalar

namespace {

// Arc sine of a packed vector, Havok's half-angle form: below 1e-4 the
// argument passes through, below 0.5 a polynomial in x^2 refines x, and
// above 0.5 asin(x) is pi/2 - 2*asin(sqrt((1-x)/2)). The sign of the
// argument is kept aside and restored at the end.
__forceinline __m128 QuadAsin(const __m128& xx)
{
	__m128 a = _mm_andnot_ps(hkMath_hkSse_signMask, xx);
	a = _mm_min_ps(hkMath_hkSse_floatOne, a);
	__m128 sign = _mm_and_ps(hkMath_hkSse_signMask, xx);

	__m128 lessLimit = _mm_cmplt_ps(a, linearLimit_BSLookAtModifierUtils);

	__m128 zGT = _mm_mul_ps(hkMath_hkSse_floatHalf, _mm_sub_ps(hkMath_hkSse_floatOne, a));
	__m128 xGT = _mm_sqrt_ps(zGT);

	__m128 xLE = a;
	__m128 zLE = _mm_mul_ps(xLE, xLE);

	__m128 rangeMask = _mm_cmpgt_ps(a, hkMath_hkSse_floatHalf);

	__m128 x = _mm_or_ps(_mm_andnot_ps(rangeMask, xLE), _mm_and_ps(rangeMask, xGT));
	__m128 z = _mm_or_ps(_mm_andnot_ps(rangeMask, zLE), _mm_and_ps(rangeMask, zGT));

	__m128 zz = _mm_mul_ps(coeff4_BSLookAtModifierUtils, z);
	zz = _mm_add_ps(coeff3_BSLookAtModifierUtils, zz);
	zz = _mm_mul_ps(zz, z);
	zz = _mm_add_ps(coeff2_BSLookAtModifierUtils, zz);
	zz = _mm_mul_ps(zz, z);
	zz = _mm_add_ps(coeff1_BSLookAtModifierUtils, zz);
	zz = _mm_mul_ps(zz, z);
	zz = _mm_add_ps(coeff0_BSLookAtModifierUtils, zz);
	zz = _mm_mul_ps(zz, z);
	zz = _mm_mul_ps(zz, x);
	zz = _mm_add_ps(zz, x);

	__m128 zzGT = _mm_add_ps(zz, zz);
	zzGT = _mm_sub_ps(hkMath_hkSse_piOver2, zzGT);

	zz = _mm_or_ps(_mm_andnot_ps(rangeMask, zz), _mm_and_ps(rangeMask, zzGT));

	zz = _mm_or_ps(_mm_andnot_ps(lessLimit, zz), _mm_and_ps(lessLimit, a));

	zz = _mm_xor_ps(zz, sign);

	return zz;
}

// Arc cosine of a scalar: pi/2 - asin(r).
__forceinline float AcosScalar(float r)
{
	__m128 rr = _mm_load_ss(&r);
	__m128 s = QuadAsin(rr);
	__m128 acosx = _mm_sub_ps(hkMath_hkSse_piOver2, s);
	return _mm_cvtss_f32(acosx);
}

// Signed vertical angle (radians) between the bone up vector and the vector
// to the target: half pi minus the arc cosine of their dot product.
// src: PC_PDB_2019 0x14200b750
float GetVerticalPlaneAngleToTarget(const hkVector4f& arBoneUpMSC, const hkVector4f& arVecToTargetMSC)
{
	hkSimdFloat32 fDot = arBoneUpMSC.dot3(arVecToTargetMSC);
	return real_3fc90fdb - AcosScalar(fDot);
}

} // namespace
}   // namespace ns_GetVerticalPlaneAngleToTarget

// @f4 0x14200b890
namespace ns_GetBoneParent {
int64_t GetBoneParent_BSLookAtModifier_BSLookAtModifierBoneData(int64_t argument1,short *argument2)
{
  int value1;
  int value2;
  int64_t value3;

  value1 = -1;
  value2 = 0;
  if (0 < *(int *)(argument1 + 0x278)) {
    value3 = 0;
    do {
      if (value1 != -1) break;
      if (*(short *)(value3 + *(int64_t *)(argument1 + 0x270)) == *argument2) {
        value1 = value2;
      }
      value2 = value2 + 1;
      value3 = value3 + 0x210;
    } while (value2 < *(int *)(argument1 + 0x278));
    if (value1 == 0) {
      return argument1 + 0x60;
    }
  }
  return (int64_t)(value1 + -1) * 0x210 + *(int64_t *)(argument1 + 0x270);
}
}   // namespace ns_GetBoneParent

// @f4 0x14200be10
namespace ns_GetBoneLimits {
// src: PC_PDB_2019 0x14200be10

class hkaPose;

struct __declspec(align(16)) hkVector4f
{
	float m_quad[4];
};

struct BSLookAtModifierBoneData
{
	short m_index;                       // 00
	hkVector4f m_fwdAxisLS;               // 10
	hkVector4f m_upAxisLS;                // 20
	bool m_specifyAxesByColor;           // 30
	signed char m_forwardAxisColor;      // 31
	signed char m_upAxisColor;           // 32
	float m_limitAngleDegrees;           // 34
	float m_limitAngleDegreesLeft;       // 38
	float m_limitAngleDegreesRight;      // 3C
	float m_limitAngleDegreesUp;         // 40
	float m_limitAngleDegreesDown;       // 44
};

class BSLookAtModifier
{
public:
	unsigned char pad000[0x290];
	bool m_useIndividualLimitAngles;     // 290
};

struct LimitAngles
{
	float Total;
	float FwdNeg;
	float FwdPos;
	float VertNeg;
	float VertPos;
};

void GetBoneLimitsFwd_BSLookAtModifierUtils(const BSLookAtModifier& arModifier, const hkaPose& arPose, int aiBoneCount, const BSLookAtModifierBoneData& arBone, float& arPositive, float& arNegative);
void GetBoneLimitsVert_BSLookAtModifierUtils(const BSLookAtModifier& arModifier, const hkaPose& arPose, int aiBoneCount, const BSLookAtModifierBoneData& arBone, float& arPositive, float& arNegative);

void GetBoneLimits_BSLookAtModifierUtils(const BSLookAtModifier& arModifierC, const hkaPose& arPoseC, int aiBoneCountC, const BSLookAtModifierBoneData& arBoneC, LimitAngles& arBoneLimits)
{
	if (arModifierC.m_useIndividualLimitAngles)
	{
		GetBoneLimitsFwd_BSLookAtModifierUtils(arModifierC, arPoseC, aiBoneCountC, arBoneC, arBoneLimits.FwdPos, arBoneLimits.FwdNeg);
		GetBoneLimitsVert_BSLookAtModifierUtils(arModifierC, arPoseC, aiBoneCountC, arBoneC, arBoneLimits.VertPos, arBoneLimits.VertNeg);
	}
	else
	{
		arBoneLimits.Total = arBoneC.m_limitAngleDegrees * 0.017453292f;
	}
}
}   // namespace ns_GetBoneLimits

// @f4 0x14200bec0
namespace ns_GetTotalBoneLimits {
// src: PC_PDB_2019 0x14200bec0

struct hkaPose;
class hkbVariableBindingSet;
class hkbNodeInfo;

namespace BSLookAtModifierUtils {
struct LimitAngles {
	float Total;
	float FwdNeg;
	float FwdPos;
	float VertNeg;
	float VertPos;
};
}

// hkbBindable, hkbNode and hkbModifier are not published by the kit; these carry their real members
// (hkStringPtr is a single tagged pointer, held here as one).
struct hkbBindableStandIn : public hkReferencedObject {
	hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
	hkArray<hkbBindableStandIn*, hkContainerHeapAllocator> m_cachedBindables;
	hkBool m_areBindablesCached;
	hkBool m_hasEnableChanged;
};

struct hkbNodeStandIn : public hkbBindableStandIn {
	unsigned __int64 m_userData;
	const char* m_name;
	unsigned short m_id;
	hkEnum<int, signed char> m_cloneState;
	hkEnum<int, unsigned char> m_type;
	hkbNodeInfo* m_nodeInfo;
};

struct hkbModifierStandIn : public hkbNodeStandIn {
	hkBool m_enable;
};

struct BSLookAtModifierBoneData {
	short m_index;
	hkVector4f m_fwdAxisLS;
	hkVector4f m_upAxisLS;
	hkBool m_specifyAxesByColor;
	hkEnum<int, signed char> m_forwardAxisColor;
	hkEnum<int, signed char> m_upAxisColor;
	float m_limitAngleDegrees;
	float m_limitAngleDegreesLeft;
	float m_limitAngleDegreesRight;
	float m_limitAngleDegreesUp;
	float m_limitAngleDegreesDown;
	float m_onGain;
	float m_offGain;
	float m_onLeadIn;
	float m_offLeadIn;
	hkBool m_rotateAboutAxes;
	hkBool m_enabled;
	hkBool m_drawDebugInfo;
	hkVector4f m_axisFwdLS;
	hkVector4f m_axisUpLS;
	hkVector4f m_axisSideLS;
	hkVector4f m_currentFwdAxisLS;
	hkQuaternionf m_currentRotMS;
	float m_currentGain;
	hkQsTransformf m_defaultRefTransformMS;
	hkQsTransformf m_defaultRefTransformLS;
	float m_defaultOffsetFwd;
	float m_defaultOffsetVert;
	hkQsTransformf m_customRefTransformMS;
	hkQsTransformf m_customRefTransformLS;
	float m_customOffsetFwd;
	float m_customOffsetVert;
	hkQsTransformf m_currentRefTransformMS;
	hkQsTransformf m_currentRefTransformLS;
	float m_currentOffsetFwd;
	float m_currentOffsetVert;
};

struct BSLookAtModifier : public hkbModifierStandIn {
	hkBool m_additive;
	hkBool m_clampAdditive;
	hkEnum<int, signed char> m_target;
	hkBool m_HeadTrackingOn1;
	hkBool m_HeadTrackingOn2;
	hkEnum<int, signed char> m_characterType;
	BSLookAtModifierBoneData m_rootBone;
	hkArray<BSLookAtModifierBoneData, hkContainerHeapAllocator> m_bones;
	hkArray<BSLookAtModifierBoneData, hkContainerHeapAllocator> m_eyeBones;
	hkBool m_useIndividualLimitAngles;
};

void GetBoneLimits_BSLookAtModifierUtils(const BSLookAtModifier& arModifierC, const hkaPose& arPoseC, int aiBoneCountC,
                   const BSLookAtModifierBoneData& arBoneData, BSLookAtModifierUtils::LimitAngles& arBoneLimits);

void GetTotalBoneLimits_BSLookAtModifierUtils(const BSLookAtModifier& arModifierC, const hkaPose& arPoseC, int aiBoneCountC,
                   BSLookAtModifierUtils::LimitAngles& arBoneLimits, int aiBoneStartIndex)
{
	arBoneLimits.Total = 0.0f;
	arBoneLimits.FwdNeg = 0.0f;
	arBoneLimits.FwdPos = 0.0f;
	arBoneLimits.VertNeg = 0.0f;
	arBoneLimits.VertPos = 0.0f;
	for (int i = aiBoneStartIndex; i < arModifierC.m_bones.getSize(); ++i) {
		const BSLookAtModifierBoneData& bone = arModifierC.m_bones[i];
		if (bone.m_enabled) {
			BSLookAtModifierUtils::LimitAngles boneLimits = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };
			GetBoneLimits_BSLookAtModifierUtils(arModifierC, arPoseC, aiBoneCountC, bone, boneLimits);
			if (arModifierC.m_useIndividualLimitAngles) {
				arBoneLimits.FwdPos += boneLimits.FwdPos;
				arBoneLimits.FwdNeg += boneLimits.FwdNeg;
				arBoneLimits.VertPos += boneLimits.VertPos;
				arBoneLimits.VertNeg += boneLimits.VertNeg;
			} else {
				arBoneLimits.Total += boneLimits.Total;
			}
		}
	}
}
}   // namespace ns_GetTotalBoneLimits

// @f4 0x14200bff0
namespace ns_GetTargetAngles {
struct Object
{
    uint8_t pad0[0x290];
    unsigned char m290; // +0x290
};

struct Object2
{
    __m128 m0; // +0x0
};

struct TargetAngles
{
    float m0; // +0x0
    float m4; // +0x4
};

extern __m128 hkMath_hkSse_signMask;
extern __m128 hkMath_hkSse_piOver2;
extern __m128 hkMath_hkSse_floatOne;
extern __m128 hkMath_hkSse_floatHalf;
extern __m128 linearLimit_BSLookAtModifierUtils;
extern __m128 coeff4_BSLookAtModifierUtils;
extern __m128 coeff3_BSLookAtModifierUtils;
extern __m128 coeff2_BSLookAtModifierUtils;
extern __m128 coeff1_BSLookAtModifierUtils;
extern __m128 coeff0_BSLookAtModifierUtils;

void BSLookAtModifierBoneData_GetFwdAxisMS(void*, void*, void*);
void BSLookAtModifierBoneData_GetUpAxisMS(void*, void*, void*);
void BSLookAtModifierBoneData_GetSideAxisMS(void*, void*, void*);
float GetFwdPlaneAngleToTarget_hkVector4f_hkVector4f_hkVector4f_hkVector4f(void*, void*, void*, void*);
float GetVerticalPlaneAngleToTarget_hkVector4f_hkVector4f(void*, void*);

static __forceinline float acosApprox(float r)
{
    __m128 rr = _mm_load_ss(&r);
    __m128 a = _mm_andnot_ps(hkMath_hkSse_signMask, rr);
    a = _mm_min_ps(hkMath_hkSse_floatOne, a);
    __m128 sign = _mm_and_ps(hkMath_hkSse_signMask, rr);
    __m128 lessLimit = _mm_cmplt_ps(a, linearLimit_BSLookAtModifierUtils);
    __m128 zGT = _mm_mul_ps(hkMath_hkSse_floatHalf, _mm_sub_ps(hkMath_hkSse_floatOne, a));
    __m128 xGT = _mm_sqrt_ps(zGT);
    __m128 xLE = a;
    __m128 zLE = _mm_mul_ps(xLE, xLE);
    __m128 rangeMask = _mm_cmpgt_ps(a, hkMath_hkSse_floatHalf);
    __m128 xv = _mm_or_ps(_mm_andnot_ps(rangeMask, xLE), _mm_and_ps(rangeMask, xGT));
    __m128 zv = _mm_or_ps(_mm_andnot_ps(rangeMask, zLE), _mm_and_ps(rangeMask, zGT));
    __m128 zz = _mm_mul_ps(coeff4_BSLookAtModifierUtils, zv);
    zz = _mm_add_ps(coeff3_BSLookAtModifierUtils, zz);
    zz = _mm_mul_ps(zz, zv);
    zz = _mm_add_ps(coeff2_BSLookAtModifierUtils, zz);
    zz = _mm_mul_ps(zz, zv);
    zz = _mm_add_ps(coeff1_BSLookAtModifierUtils, zz);
    zz = _mm_mul_ps(zz, zv);
    zz = _mm_add_ps(coeff0_BSLookAtModifierUtils, zz);
    zz = _mm_mul_ps(zz, zv);
    zz = _mm_mul_ps(zz, xv);
    zz = _mm_add_ps(zz, xv);
    __m128 zzGT = _mm_add_ps(zz, zz);
    zzGT = _mm_sub_ps(hkMath_hkSse_piOver2, zzGT);
    zz = _mm_or_ps(_mm_andnot_ps(rangeMask, zz), _mm_and_ps(rangeMask, zzGT));
    zz = _mm_or_ps(_mm_andnot_ps(lessLimit, zz), _mm_and_ps(lessLimit, a));
    zz = _mm_xor_ps(zz, sign);
    return _mm_cvtss_f32(_mm_sub_ps(hkMath_hkSse_piOver2, zz));
}

void GetTargetAngles_BSLookAtModifierUtils(Object* apArg1, void* apArg2, void* apArg3, Object2* apArg4, TargetAngles* apArg5)
{
    __m128 sourceBoneFwdMS;
    __m128 sourceBoneUpMS;
    __m128 sourceBoneSideMS;

    BSLookAtModifierBoneData_GetFwdAxisMS(apArg2, apArg3, &sourceBoneFwdMS);
    if (apArg1->m290 != 0)
    {
        BSLookAtModifierBoneData_GetUpAxisMS(apArg2, apArg3, &sourceBoneUpMS);
        BSLookAtModifierBoneData_GetSideAxisMS(apArg2, apArg3, &sourceBoneSideMS);
        float first = GetFwdPlaneAngleToTarget_hkVector4f_hkVector4f_hkVector4f_hkVector4f(&sourceBoneFwdMS, &sourceBoneUpMS, &sourceBoneSideMS, apArg4);
        apArg5->m0 = first;
        apArg5->m4 = GetVerticalPlaneAngleToTarget_hkVector4f_hkVector4f(&sourceBoneUpMS, apArg4);
    }
    else
    {
        __m128 vec = _mm_load_ps((const float*)apArg4);
        __m128 prod = _mm_mul_ps(vec, sourceBoneFwdMS);
        __m128 x = _mm_shuffle_ps(prod, prod, 0x00);
        __m128 y = _mm_shuffle_ps(prod, prod, 0x55);
        __m128 z = _mm_shuffle_ps(prod, prod, 0xaa);
        __m128 sum = _mm_add_ps(_mm_add_ps(y, x), z);
        apArg5->m0 = acosApprox(_mm_cvtss_f32(sum));
    }
}
}   // namespace ns_GetTargetAngles
