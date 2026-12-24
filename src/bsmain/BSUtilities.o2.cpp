// Functions of bsmain/BSUtilities in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <math.h>
#include "NiTransform.h"
#include <DirectXMath.h>
#include "NiMatrix3.h"

// @f4 0x141c94030
namespace ns_BSUtilities_SetSequenceFileName {
const char* BSFixedString_QString(void* name);

class BSFixedString_dtor_
{
public:
    ~BSFixedString_dtor_() throw();

    const char* data;
};

BSFixedString_dtor_* BSFixedString_ctor_char(BSFixedString_dtor_* self, const char* string) throw();

class StoredName_BSFixedString_operator_assign_BSFixedString
{
public:
    StoredName_BSFixedString_operator_assign_BSFixedString& operator=(const BSFixedString_dtor_& other) throw();

    const char* data;
};

struct Block_NiFilename_ctor
{
    Block_NiFilename_ctor(const char* name);

    char pad000[0x203];
    char text[0x100];
    char pad303[0x410 - 0x303];
};

class Object
{
public:
    void BSUtilities_SetSequenceFileName(const char* name);

    char pad08[0x10];
    StoredName_BSFixedString_operator_assign_BSFixedString field;     // 0x10
};

void Object::BSUtilities_SetSequenceFileName(const char* name)
{
    const char* prefix = BSFixedString_QString(&field);
    Block_NiFilename_ctor block(name);
    char buffer[0x100];
    if (prefix)
        strcpy_s(buffer, sizeof(buffer), prefix);
    else
        buffer[0] = 0;
    strcat_s(buffer, sizeof(buffer), "_:");
    strcat_s(buffer, sizeof(buffer), block.text);
    BSFixedString_dtor_ temporary;
    field = *BSFixedString_ctor_char(&temporary, buffer);
}
}   // namespace ns_BSUtilities_SetSequenceFileName

// @f4 0x141c94100
namespace ns_BSUtilities_GetSequenceFileName {
class BSFixedString
{
public:
    const char* QString() const;
    void* pData;
};

class NiControllerSequence
{
public:
    char pad00[0x10];
    BSFixedString m_kName;      // 0x10
};

class BSUtilities
{
public:
    static const char* GetSequenceFileName(NiControllerSequence* apSequence);
};

// src: PC_PDB_2019 0x141c94100
const char* BSUtilities::GetSequenceFileName(NiControllerSequence* apSequence)
{
    const char* pName = apSequence->m_kName.QString();
    const char* pResult = 0;
    if (pName)
    {
        pResult = strstr(pName, "_:");
        if (pResult)
            pResult += 2;
    }
    return pResult;
}
}   // namespace ns_BSUtilities_GetSequenceFileName

// @f4 0x141c944d0
namespace ns_BSUtilities_HasMorpherController {
// Always false (a trivial override).
bool BSUtilities_HasMorpherController()
{
    return false;
}
}   // namespace ns_BSUtilities_HasMorpherController

// @f4 0x141c944e0
namespace ns_BSUtilities_HasParticleSystem {
void BSVisit_TraverseScenegraphAVObjects_lambda_af9e15b2(void* apThis, bool** appResult);

bool BSUtilities_HasParticleSystem(void* apThis)
{
	bool bResult = false;
	bool* pResult = &bResult;
	BSVisit_TraverseScenegraphAVObjects_lambda_af9e15b2(apThis, &pResult);
	return bResult;
}
}   // namespace ns_BSUtilities_HasParticleSystem

// @f4 0x141c94510
namespace ns_BSUtilities_ConvertFloatToHalf {
void DirectX_PackedVector_XMConvertFloatToHalf();

void BSUtilities_ConvertFloatToHalf(void)
{
    DirectX_PackedVector_XMConvertFloatToHalf();
    return;
}
}   // namespace ns_BSUtilities_ConvertFloatToHalf

// @f4 0x141c94520
namespace ns_BSUtilities_ConvertHalfToFloat {
void DirectX_PackedVector_XMConvertHalfToFloat();

void BSUtilities_ConvertHalfToFloat(void)
{
    DirectX_PackedVector_XMConvertHalfToFloat();
    return;
}
}   // namespace ns_BSUtilities_ConvertHalfToFloat

// @f4 0x141c94530
namespace ns_BSUtilities_RotateVector_NiPoint3_float_u_int {
// One entry of the component table.  src: reasoned name
struct ComponentPair
{
    int32_t m_iFirst;   // 0x00
    int32_t m_iSecond;  // 0x04
};

extern "C" ComponentPair uiaxisTable[];

// src: reasoned name — rotates the two components named by the table entry.
void BSUtilities_RotateVector_NiPoint3_float_u_int(float* values, float angle, uint32_t index)
{
    float sine = sinf(angle);
    float cosine = cosf(angle);

    float original[3];
    original[0] = values[0];
    original[1] = values[1];
    original[2] = values[2];

    int32_t first = uiaxisTable[index].m_iFirst;
    int32_t second = uiaxisTable[index].m_iSecond;

    values[first] = original[first] * cosine - original[second] * sine;
    values[second] = original[second] * cosine + original[first] * sine;
}
}   // namespace ns_BSUtilities_RotateVector_NiPoint3_float_u_int

// @f4 0x141c945f0
namespace ns_BSUtilities_RotateVector_NiPoint3_float_NiPoint3_u_int {
extern "C" float sinf(float value);
extern "C" float cosf(float value);

struct Vector {
    float x;
    float y;
    float z;
};

extern int32_t uiaxisTable[][2];

void BSUtilities_RotateVector_NiPoint3_float_NiPoint3_u_int(const Vector* src, float angle, Vector* dst, unsigned int axis)
{
    dst->x = src->x;
    dst->y = src->y;
    float z = src->z;
    dst->z = z;

    float sinAngle = sinf(angle);
    float cosAngle = cosf(angle);

    int i = uiaxisTable[axis][0];
    int j = uiaxisTable[axis][1];

    float values[3] = { dst->x, dst->y, z };
    float* out = &dst->x;

    float first = values[i];
    float second = values[j];
    float firstSin = first * sinAngle;
    float secondSin = second * sinAngle;
    float firstCos = first * cosAngle;
    float secondCos = second * cosAngle;

    out[i] = firstCos - secondSin;
    out[j] = secondCos + firstSin;
}
}   // namespace ns_BSUtilities_RotateVector_NiPoint3_float_NiPoint3_u_int

// @f4 0x141c94e00
namespace ns_BSUtilities_GetInverseWorldMatrix_NiTransform_bool_DirectX_XMMATRIX {
using namespace DirectX;

struct BSGraphicsRendererShadowState
{
    unsigned char unk000[0x6b0];
    NiPoint3A m_PosAdjust;
};

struct BSGraphicsContext
{
    unsigned char unk0000[0x1b70];
    BSGraphicsRendererShadowState m_ShadowState;
};

extern __declspec(thread) BSGraphicsContext* BSGraphics_pCurContext;
extern BSGraphicsContext* BSGraphics_pDefaultContext;
extern const XMVECTORF32 DirectX_g_XMIdentityR0;
extern const XMVECTORF32 DirectX_g_XMIdentityR1;
extern const XMVECTORF32 DirectX_g_XMIdentityR2;

static inline BSGraphicsRendererShadowState& GetShadowState()
{
    BSGraphicsContext* pCtx = BSGraphics_pCurContext;
    return pCtx ? pCtx->m_ShadowState : BSGraphics_pDefaultContext->m_ShadowState;
}

static inline void InvertTransform(const NiTransform& aSrc, NiTransform& aDest)
{
    // Q14: expanded 3x3 transpose and W-lane insert match the inlined NiTransform::Invert layout.
    XMVECTOR vRow0 = _mm_load_ps(aSrc.m_Rotate.m_pEntry[0].m_pt);
    XMVECTOR vRow1 = _mm_load_ps(aSrc.m_Rotate.m_pEntry[1].m_pt);
    XMVECTOR vRow2 = _mm_load_ps(aSrc.m_Rotate.m_pEntry[2].m_pt);
    XMVECTOR vTemp1 = _mm_shuffle_ps(vRow0, vRow1, _MM_SHUFFLE(1, 0, 1, 0));
    XMVECTOR vTemp3 = _mm_shuffle_ps(vRow0, vRow1, _MM_SHUFFLE(3, 2, 3, 2));
    XMVECTOR vTemp2 = _mm_shuffle_ps(vRow2, g_XMIdentityR3, _MM_SHUFFLE(1, 0, 1, 0));
    XMVECTOR vTemp4 = _mm_shuffle_ps(vRow2, g_XMIdentityR3, _MM_SHUFFLE(3, 2, 3, 2));
    XMVECTOR vCol0 = _mm_shuffle_ps(vTemp1, vTemp2, _MM_SHUFFLE(2, 0, 2, 0));
    XMVECTOR vCol1 = _mm_shuffle_ps(vTemp1, vTemp2, _MM_SHUFFLE(3, 1, 3, 1));
    XMVECTOR vCol2 = _mm_shuffle_ps(vTemp3, vTemp4, _MM_SHUFFLE(2, 0, 2, 0));

    _mm_store_ps(aDest.m_Rotate.m_pEntry[0].m_pt, vCol0);
    _mm_store_ps(aDest.m_Rotate.m_pEntry[1].m_pt, vCol1);
    _mm_store_ps(aDest.m_Rotate.m_pEntry[2].m_pt, vCol2);

    XMVECTOR vTranslateScale = _mm_load_ps(&aSrc.m_Translate.x);
    XMVECTOR vInvScale = XMVectorReciprocal(XMVectorSplatW(vTranslateScale));
    XMVECTOR vNegTranslate = XMVectorNegate(vTranslateScale);
    XMVECTOR vRotatedTranslate =
        XMVectorSplatX(vNegTranslate) * vCol0 +
        XMVectorSplatY(vNegTranslate) * vCol1 +
        XMVectorSplatZ(vNegTranslate) * vCol2;
    XMVECTOR vInvTranslate = XMVectorMultiply(vRotatedTranslate, vInvScale);
    XMVECTOR vSwapped = _mm_shuffle_ps(vInvTranslate, vInvTranslate, _MM_SHUFFLE(0, 2, 1, 3));
    vSwapped = _mm_move_ss(vSwapped, vInvScale);
    _mm_store_ps(&aDest.m_Translate.x, _mm_shuffle_ps(vSwapped, vSwapped, _MM_SHUFFLE(0, 2, 1, 3)));
}

class BSUtilities
{
public:
    static void GetInverseWorldMatrix(const NiTransform& aWorld, bool abSkinned, DirectX::XMMATRIX& aOut);
};

// src: PC_PDB_2019 0x141c94e00
void BSUtilities::GetInverseWorldMatrix(const NiTransform& aWorld, bool abSkinned, DirectX::XMMATRIX& aOut)
{
    if (!abSkinned)
    {
        NiTransform kinvWorld;
        kinvWorld.m_fScale = 1.0f;
        InvertTransform(aWorld, kinvWorld);

        // Q14: holding g_XMIdentityR3 in a local and pre-assigning aOut.r[3] before XMVectorOrInt
        // preserves the g_XMMask3 register load and xmm5..xmm8 coloring without extra stores.
        XMVECTOR vIdentityR3 = g_XMIdentityR3;
        XMVECTOR vInvTransScale = _mm_load_ps(&kinvWorld.m_Translate.x);
        XMVECTOR vMaskedTrans = XMVectorAndInt(g_XMMask3, vInvTransScale);
        XMVECTOR vOutScale = XMVectorSplatW(vInvTransScale);
        XMVECTOR vOutRow0 = XMVectorMultiply(_mm_load_ps(kinvWorld.m_Rotate.m_pEntry[0].m_pt), vOutScale);
        XMVECTOR vOutRow1 = XMVectorMultiply(_mm_load_ps(kinvWorld.m_Rotate.m_pEntry[1].m_pt), vOutScale);
        XMVECTOR vOutRow2 = XMVectorMultiply(_mm_load_ps(kinvWorld.m_Rotate.m_pEntry[2].m_pt), vOutScale);
        aOut.r[3] = vInvTransScale;
        XMVECTOR vOutRow3 = XMVectorOrInt(vMaskedTrans, vIdentityR3);
        aOut.r[0] = vOutRow0;
        aOut.r[1] = vOutRow1;
        aOut.r[2] = vOutRow2;
        aOut.r[3] = vOutRow3;
    }
    else
    {
        XMVECTOR vscratchdet;
        const NiPoint3A& pos = GetShadowState().m_PosAdjust;
        XMMATRIX mWorld(
            DirectX_g_XMIdentityR0,
            DirectX_g_XMIdentityR1,
            DirectX_g_XMIdentityR2,
            XMVectorOrInt(XMVectorAndInt(_mm_load_ps(&pos.x), g_XMMask3), g_XMIdentityR3));
        aOut = XMMatrixInverse(&vscratchdet, mWorld);
    }
}
}   // namespace ns_BSUtilities_GetInverseWorldMatrix_NiTransform_bool_DirectX_XMMATRIX

// @f4 0x141c94fb0
namespace ns_BSUtilities_GetFlattenedBoneTree {
void BSVisit_TraverseScenegraphNodes_lambda_0df06984(void* object, void*** output);

// src: reasoned; runs BSVisit_TraverseScenegraphNodes_lambda_0df06984 with a pointer to a null result it may fill, and returns the result. Name unknown.
void* BSUtilities_GetFlattenedBoneTree(void* object)
{
    void* result = 0;
    void** output = &result;
    BSVisit_TraverseScenegraphNodes_lambda_0df06984(object, &output);
    return result;
}
}   // namespace ns_BSUtilities_GetFlattenedBoneTree

// @f4 0x141c94ff0
#pragma push_macro("NDEBUG")
namespace ns_BSUtilities_NonUniformScaleAVObject {
#define NDEBUG

// src: PC_PDB_2019 0x141c94ff0
class BSUtilities
{
public:
    static void NonUniformScaleAVObject(NiMatrix3& arRot, float afXMult, float afYMult, float afZMult);
};

extern const __m128 DirectX_g_XMInfinity;

// src: reasoned from the two length checks on each matrix axis
static inline __m128 NormalizeAxis(const __m128& axis, const __m128& zero)
{
    const __m128 length = _mm_sqrt_ps(DirectX::XMVector3Dot(axis, axis));
    const __m128 nonzero = _mm_cmpneq_ps(length, zero);
    const __m128 finite = _mm_cmpneq_ps(length, DirectX_g_XMInfinity);
    const __m128 unit = _mm_div_ps(axis, length);
    return _mm_and_ps(_mm_and_ps(unit, nonzero), finite);
}

// src: PC_PDB_2019 0x141c94ff0
void BSUtilities::NonUniformScaleAVObject(NiMatrix3& arRot, float afXMult, float afYMult, float afZMult)
{
    using namespace DirectX;

    XMMATRIX rotation;
    rotation.r[0] = _mm_load_ps(arRot.m_pEntry[0].m_pt);
    rotation.r[1] = _mm_load_ps(arRot.m_pEntry[1].m_pt);
    rotation.r[3] = XMVectorZero();
    rotation.r[2] = _mm_load_ps(arRot.m_pEntry[2].m_pt);

    rotation.r[0] = NormalizeAxis(rotation.r[0], rotation.r[3]);
    rotation.r[1] = NormalizeAxis(rotation.r[1], rotation.r[3]);
    rotation.r[2] = NormalizeAxis(rotation.r[2], rotation.r[3]);

    rotation.r[0] = XMVectorScale(rotation.r[0], afXMult);
    rotation.r[1] = XMVectorScale(rotation.r[1], afYMult);
    rotation.r[2] = XMVectorScale(rotation.r[2], afZMult);

    _mm_store_ps(arRot.m_pEntry[0].m_pt, XMVectorAndInt(rotation.r[0], g_XMMask3));
    _mm_store_ps(arRot.m_pEntry[1].m_pt, XMVectorAndInt(rotation.r[1], g_XMMask3));
    _mm_store_ps(arRot.m_pEntry[2].m_pt, XMVectorAndInt(rotation.r[2], g_XMMask3));
}
}   // namespace ns_BSUtilities_NonUniformScaleAVObject
#pragma pop_macro("NDEBUG")
