// Functions of bsmain/BSUtilities in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <xmmintrin.h>
#include "NiExtraData.h"
#include "NiRefObject.h"
#include <math.h>
#include "NiTransform.h"
#include <DirectXMath.h>
#include "NiMatrix3.h"
#include <stdint.h>
#include "Setting.h"
#include <type_traits>

// @f4 0x141c938f0
namespace ns_BSUtilities_SetAlwaysDraw {
struct NiAVObject
{
    virtual void f0() = 0;
    virtual void f1() = 0;
    virtual void f2() = 0;
    virtual void f3() = 0;
    virtual NiAVObject* GetChildren() = 0;

    char pad8[0xb4];
    float fltBC;
    char padC0[0x48];
    volatile unsigned __int64 flags;
    char pad110[0x18];
    void** children;
    char pad130[2];
    unsigned short count;
};

// src: PC_PDB_2019 0x141c938f0
extern "C" void BSUtilities_SetAlwaysDraw(NiAVObject* obj)
{
    if (!obj)
        return;
    obj->flags |= 0x800;
    obj->fltBC = 1.0f;
    obj->flags |= 0x2000;
    NiAVObject* owner = obj->GetChildren();
    if (!owner)
        return;
    for (unsigned int i = 0; i < owner->count; ++i)
        BSUtilities_SetAlwaysDraw((NiAVObject*)owner->children[i]);
}
}   // namespace ns_BSUtilities_SetAlwaysDraw

// @f4 0x141c93980
namespace ns_BSUtilities_GetObjectByName {
// src: PC_PDB_2019 0x141c93980

class BSFixedString {
public:
    unsigned int QLength() const;
};

extern "C" const BSFixedString BSBoneMap_TagS;
extern "C" const void* BSFlattenedBoneTree_ms_RTTI;

class NiAVObject;

class BSBoneMap : public NiExtraData {
public:
    bool GetBone(const BSFixedString& name, NiAVObject*& out) const;
};

class NiRTTI;
class NiNode;
class BSFlattenedBoneTree;

class NiAVObject {
public:
    virtual void v00() {}
    virtual void v08() {}
    virtual const NiRTTI* GetRTTI() const;
    virtual void v18() {}
    virtual void v20() {}
    virtual void v28() {}
    virtual NiNode* IsNode();
    virtual void v38() {}
    virtual void v40() {}
    virtual void v48() {}
    virtual void v50() {}
    virtual void v58() {}
    virtual void v60() {}
    virtual void v68() {}
    virtual void v70() {}
    virtual void v78() {}
    virtual void v80() {}
    virtual void v88() {}
    virtual void v90() {}
    virtual void v98() {}
    virtual void va0() {}
    virtual void va8() {}
    virtual void vb0() {}
    virtual void vb8() {}
    virtual void vc0() {}
    virtual void vc8() {}
    virtual void vd0() {}
    virtual void vd8() {}
    virtual void ve0() {}
    virtual void ve8() {}
    virtual void vf0() {}
    virtual void vf8() {}
    virtual void v100() {}
    virtual void v108() {}
    virtual void v110() {}
    virtual void v118() {}
    virtual void v120() {}
    virtual void v128() {}
    virtual void v130() {}
    virtual void v138() {}
    virtual void v140() {}
    virtual void v148() {}
    virtual void v150() {}
    virtual void v158() {}
    virtual void v160() {}
    virtual void v168() {}
    virtual NiAVObject* GetObjectByName(const BSFixedString& name);
};

class NiObjectNET : public NiAVObject {
public:
    NiExtraData* GetExtraData(const BSFixedString& name) const;
};

class NiNode : public NiAVObject {
public:
    char f08[0x120];
    NiAVObject** m_pChildren; // 0x128
    unsigned short m_usSize;  // 0x130
    unsigned short m_usCount; // 0x132
};

class BSFlattenedBoneTree : public NiNode {
public:
    NiNode* GetOrCreateBoneNode(const BSFixedString& name, bool& created);
};

class BSUtilities {
public:
    static NiAVObject* GetObjectByName(NiAVObject* root, const BSFixedString& name, bool b1, bool b2);
};

NiAVObject* BSUtilities::GetObjectByName(NiAVObject* root, const BSFixedString& name, bool b1, bool b2) {
    NiAVObject* out = 0;
    if (root) {
        if (name.QLength() != 0) {
            BSBoneMap* bm = (BSBoneMap*)((NiObjectNET*)root)->GetExtraData(BSBoneMap_TagS);
            if (!bm || !bm->GetBone(name, out)) {
                if (root->GetRTTI() == (const NiRTTI*)&BSFlattenedBoneTree_ms_RTTI) {
                    bool created = b2;
                    out = (NiAVObject*)((BSFlattenedBoneTree*)root)->GetOrCreateBoneNode(name, created);
                } else if (!b2 && root->IsNode() && ((NiNode*)root)->m_usCount > 0) {
                    NiAVObject* c0 = ((NiNode*)root)->m_pChildren[0];
                    if (c0 && c0->GetRTTI() == (const NiRTTI*)&BSFlattenedBoneTree_ms_RTTI) {
                        bool created = false;
                        out = (NiAVObject*)((BSFlattenedBoneTree*)c0)->GetOrCreateBoneNode(name, created);
                    }
                }
                if (!out && b1) {
                    return root->GetObjectByName(name);
                }
            }
        }
        return out;
    }
    return 0;
}
}   // namespace ns_BSUtilities_GetObjectByName

// @f4 0x141c93ad0
namespace ns_BSUtilities_ProcessSelectiveUpdate {
struct NiAVObject;
struct NiNode;

// Gamebryo scene-graph object pointer. // src: PDB 1.10.155
struct NiPointerAVObject
{
	NiAVObject* m_pObject;
};

// NiTArray<NiPointer<NiAVObject>, NiTNewInterface<NiPointer<NiAVObject> > >. // src: PDB 1.10.155
struct NiTArrayNiAVObject
{
	void* __vftable;
	NiPointerAVObject* m_pBase;
	unsigned short m_usMaxSize;
	unsigned short m_usSize;
	unsigned short m_usESize;
	unsigned short m_usGrowBy;
};

// unsigned __int64 flag word of a scene-graph object. // src: PDB 1.10.155
struct NiTFlags_u64
{
	volatile unsigned __int64 Flags;
};

// Scene-graph object with world transform and flags. // src: PDB 1.10.155
struct NiAVObject
{
	virtual ~NiAVObject() = 0;
	virtual void Unk_01() = 0;
	virtual void Unk_02() = 0;
	virtual void Unk_03() = 0;
	virtual NiNode* GetAsNode() = 0; // src: CommonLibF4

	char pad08[0x100];
	NiTFlags_u64 m_uFlags;  // 0x108
	char pad110[0x10];
};

// Interior node holding a child list. // src: PDB 1.10.155
struct NiNode : NiAVObject
{
	NiTArrayNiAVObject m_kChildren;  // 0x120
	unsigned int DirtyState;
	float fMeshLODFadeAmount;
};

// Recurses the selective-update flags over an object and its descendants. // src: PDB 1.10.155
struct BSUtilities
{
	static void ProcessSelectiveUpdate(NiAVObject* apObject);
};

void BSUtilities::ProcessSelectiveUpdate(NiAVObject* apObject)
{
	if ( apObject != nullptr ) {
		apObject->m_uFlags.Flags = (apObject->m_uFlags.Flags & ~0x10ui64) | 6;

		NiNode* pkNode = apObject->GetAsNode();
		if ( pkNode != nullptr ) {
			for ( unsigned int uiChild = 0; uiChild < pkNode->m_kChildren.m_usSize; ++uiChild ) {
				ProcessSelectiveUpdate(pkNode->m_kChildren.m_pBase[uiChild].m_pObject);
			}
		}
	}
}
}   // namespace ns_BSUtilities_ProcessSelectiveUpdate

// @f4 0x141c93da0
namespace ns_BSUtilities_GetRotationZToVectorTranspose {
extern __m128 DirectX_g_XMInfinity;
extern __m128 DirectX_g_XMMask3;

struct PackedFloat4 {
    __m128 value;
    PackedFloat4(__m128 v) { _mm_store_ps(value.m128_f32, v); }
    operator __m128() const { return value; }
};

template <int order> static __m128 permute(PackedFloat4 v) { return _mm_shuffle_ps(v, v, order); }

struct BasisDirection {
    union {
        __m128 v;
        float xyz[4];
    };

    __m128 get() const { return _mm_load_ps(xyz); }
    void put(__m128 value) { v = value; }
    BasisDirection &normalize() {
        __m128 direction = get();
        PackedFloat4 squares = _mm_mul_ps(direction, direction);
        PackedFloat4 yz = permute<0x99>(squares);
        PackedFloat4 sum = _mm_add_ss(squares, yz);
        sum = _mm_add_ss(sum, permute<0x55>(yz));
        __m128 length = _mm_sqrt_ps(permute<0>(sum));
        __m128 unit = _mm_div_ps(direction, length);
        __m128 nonzero = _mm_cmpneq_ps(length, _mm_setzero_ps());
        __m128 finite = _mm_cmpneq_ps(length, DirectX_g_XMInfinity);
        unit = _mm_and_ps(unit, nonzero);
        v = _mm_and_ps(unit, finite);
        return *this;
    }
    BasisDirection crossFrom(const BasisDirection &other) const {
        __m128 byzx = permute<0xc9>(other.v);
        __m128 azxy = permute<0xd2>(v);
        __m128 ayzx = permute<0xd2>(azxy);
        __m128 bzxy = permute<0xc9>(byzx);
        __m128 positive = _mm_mul_ps(azxy, byzx);
        __m128 negative = _mm_mul_ps(ayzx, bzxy);
        BasisDirection result;
        result.v = _mm_and_ps(_mm_sub_ps(positive, negative), DirectX_g_XMMask3);
        return result;
    }
};

void BSUtilities_GetRotationZToVectorTranspose(const BasisDirection &input, BasisDirection *axes) {
    BasisDirection seed[2];
    BasisDirection &normal = seed[0];
    BasisDirection &tangent = seed[1];
    BasisDirection unit = input;
    unit.normalize();
    __m128 reversed = _mm_sub_ps(_mm_setzero_ps(), unit.get());
    _mm_store_ps(normal.xyz, unit.v);
    tangent.put(_mm_max_ps(_mm_move_ss(reversed, reversed), unit.get()));
    if (!(tangent.xyz[0] > tangent.xyz[1]) && !(tangent.xyz[0] > tangent.xyz[2])) {
        tangent.xyz[0] = 0.0f;
        tangent.xyz[1] = -normal.xyz[2];
        tangent.xyz[2] = normal.xyz[1];
    } else if (!(tangent.xyz[1] > tangent.xyz[0]) && !(tangent.xyz[1] > tangent.xyz[2])) {
        tangent.xyz[0] = -normal.xyz[2];
        tangent.xyz[1] = 0.0f;
        tangent.xyz[2] = normal.xyz[0];
    } else {
        tangent.xyz[0] = -normal.xyz[1];
        tangent.xyz[1] = normal.xyz[0];
        tangent.xyz[2] = 0.0f;
    }
    // Complete the orthonormal frame from the least-aligned coordinate axis.
    tangent.normalize();
    BasisDirection side = unit.crossFrom(tangent);
    side.normalize();
    BasisDirection up = unit.crossFrom(side);
    up.normalize();
    axes[0].v = _mm_and_ps(up.get(), DirectX_g_XMMask3);
    axes[1].v = _mm_and_ps(side.get(), DirectX_g_XMMask3);
    axes[2].v = _mm_and_ps(unit.get(), DirectX_g_XMMask3);
}
}   // namespace ns_BSUtilities_GetRotationZToVectorTranspose

// @f4 0x141c93fd0
namespace ns_BSUtilities_GetTextureName {
// Runtime type description of a NetImmerse object.  // src: CommonLibF4
struct NiRTTI
{
	const char* name;   // 00
	NiRTTI*     baseRTTI; // 08
};

// Fallout 4 fixed string: a pointer to an interned pool entry.  // src: PDB 1.10.155
class BSFixedString
{
public:
	void* m_pData;               // 00
};

class NiTexture : public NiRefObject
{
public:
	virtual const NiRTTI* GetRTTI() const;  // 02

	BSFixedString name;          // 10
};

extern "C" unsigned char NiTexture_ms_RTTI[];     // NiTexture::ms_RTTI
extern "C" void* BSFixedString_QString(const BSFixedString* apName);

// Returns the name of a texture object, or null when it is not one.
void* BSUtilities_GetTextureName(NiTexture* apTexture)
{
	NiTexture* texture = nullptr;
	if (apTexture != nullptr) {
		const NiRTTI* rtti = apTexture->GetRTTI();
		char isTexture;
		if (rtti != nullptr) {
			do {
				if (rtti == reinterpret_cast<const NiRTTI*>(NiTexture_ms_RTTI)) {
					isTexture = 1;
					goto haveResult;
				}
				rtti = rtti->baseRTTI;
			} while (rtti != nullptr);
		}
		isTexture = 0;
	haveResult:
		texture = isTexture ? apTexture : nullptr;
	}

	if (texture == nullptr)
		return nullptr;
	return BSFixedString_QString(&texture->name);
}
}   // namespace ns_BSUtilities_GetTextureName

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

class StoredName_BSFixedString_operator_assign
{
public:
    StoredName_BSFixedString_operator_assign& operator=(const BSFixedString_dtor_& other) throw();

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
    StoredName_BSFixedString_operator_assign field;     // 0x10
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
namespace ns_BSUtilities_RotateVector {
// One entry of the component table.  src: reasoned name
struct ComponentPair
{
    int32_t m_iFirst;   // 0x00
    int32_t m_iSecond;  // 0x04
};

extern "C" ComponentPair uiaxisTable[];

// src: reasoned name — rotates the two components named by the table entry.
void BSUtilities_RotateVector(float* values, float angle, uint32_t index)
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
}   // namespace ns_BSUtilities_RotateVector

// @f4 0x141c945f0
namespace ns_BSUtilities_RotateVector_2 {
extern "C" float sinf(float value);
extern "C" float cosf(float value);

struct Vector {
    float x;
    float y;
    float z;
};

extern int32_t uiaxisTable[][2];

void BSUtilities_RotateVector_2(const Vector* src, float angle, Vector* dst, unsigned int axis)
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
}   // namespace ns_BSUtilities_RotateVector_2

// @f4 0x141c94e00
namespace ns_BSUtilities_GetInverseWorldMatrix_DirectX {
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
}   // namespace ns_BSUtilities_GetInverseWorldMatrix_DirectX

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

// @f4 0x141c95150
namespace ns_BSUtilities_ApplyTransformToVerticesAndNormals {
class BSUtilities
{
public:
    static void ApplyTransformToVerticesAndNormals(const NiTransform& aTrans, unsigned int aiVertCount, NiPoint3* apInVerts, NiPoint3* apOutVerts, NiPoint3* apInNorms, NiPoint3* apOutNorms);
};

// src: PC_PDB_2019 0x141c95150
void BSUtilities::ApplyTransformToVerticesAndNormals(const NiTransform& aTrans, unsigned int aiVertCount, NiPoint3* apInVerts, NiPoint3* apOutVerts, NiPoint3* apInNorms, NiPoint3* apOutNorms)
{
    // Q14: The mix of indexed access and local references preserves the store order and addressing.
    const NiMatrix3& kRot = aTrans.m_Rotate;
    for (unsigned int i = 0; i < aiVertCount; i++)
    {
        if (apOutVerts)
        {
            const NiPoint3& point = apInVerts[i];
            NiPoint3& kOut = apOutVerts[i];
            kOut.x = (aTrans.m_Rotate.m_pEntry[0].m_pt[0] * point.x
                + aTrans.m_Rotate.m_pEntry[1].m_pt[0] * point.y
                + aTrans.m_Rotate.m_pEntry[2].m_pt[0] * point.z) * aTrans.m_fScale + aTrans.m_Translate.x;
            kOut.y = (kRot.m_pEntry[0].m_pt[1] * point.x
                + kRot.m_pEntry[1].m_pt[1] * point.y
                + kRot.m_pEntry[2].m_pt[1] * point.z) * aTrans.m_fScale + aTrans.m_Translate.y;
            kOut.z = (aTrans.m_Rotate.m_pEntry[0].m_pt[2] * apInVerts[i].x
                + aTrans.m_Rotate.m_pEntry[1].m_pt[2] * apInVerts[i].y
                + aTrans.m_Rotate.m_pEntry[2].m_pt[2] * apInVerts[i].z) * aTrans.m_fScale + aTrans.m_Translate.z;
        }
        if (apOutNorms)
        {
            const NiPoint3& point = apInNorms[i];
            NiPoint3& kOut = apOutNorms[i];
            kOut.x = kRot.m_pEntry[0].m_pt[0] * point.x
                + kRot.m_pEntry[1].m_pt[0] * point.y
                + kRot.m_pEntry[2].m_pt[0] * point.z;
            kOut.y = kRot.m_pEntry[0].m_pt[1] * point.x
                + kRot.m_pEntry[1].m_pt[1] * point.y
                + kRot.m_pEntry[2].m_pt[1] * point.z;
            apOutNorms[i].z = kRot.m_pEntry[0].m_pt[2] * apInNorms[i].x
                + kRot.m_pEntry[1].m_pt[2] * apInNorms[i].y
                + kRot.m_pEntry[2].m_pt[2] * apInNorms[i].z;
        }
    }
}
}   // namespace ns_BSUtilities_ApplyTransformToVerticesAndNormals

// @f4 0x141c952f0
namespace ns_BSUtilities_SetLocalAppDataPath {
extern "C" __declspec(dllimport) int __cdecl strcpy_s(char* destination, unsigned long long size, const char* source);

extern char BSUtilities_pLocalAppDataPath[];

// src: CRT import (strcpy_s); copies the text into the first global MAX_PATH buffer. Name unknown.
int BSUtilities_SetLocalAppDataPath(const char* text)
{
    return strcpy_s(BSUtilities_pLocalAppDataPath, 0x104, text);
}
}   // namespace ns_BSUtilities_SetLocalAppDataPath

// @f4 0x141c95310
namespace ns_BSUtilities_SetPersonalPath {
extern "C" __declspec(dllimport) int __cdecl strcpy_s(char* destination, unsigned long long size, const char* source);

extern char BSUtilities_pPersonalPath[];

// src: CRT import (strcpy_s); copies the text into the second global MAX_PATH buffer. Name unknown.
int BSUtilities_SetPersonalPath(const char* text)
{
    return strcpy_s(BSUtilities_pPersonalPath, 0x104, text);
}
}   // namespace ns_BSUtilities_SetPersonalPath

// @f4 0x141c95330
namespace ns_BSUtilities_lambda_0df06984_ctor {
void* BSUtilities_lambda_0df06984_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace ns_BSUtilities_lambda_0df06984_ctor

// @f4 0x141c95340
namespace ns_BSUtilities_lambda_0df06984_operator_call {
class DispatchInterface_24 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke() = 0;
};

extern unsigned char BSFlattenedBoneTree_ms_RTTI[];

uint32_t BSUtilities_lambda_0df06984_operator_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1);
    if (value2 != 0) {
        return 0;
    }
    if (arg2 == 0) {
        return 0;
    }
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_24*>(arg2)->Invoke();
    if (callResult1 != reinterpret_cast<uintptr_t>(BSFlattenedBoneTree_ms_RTTI)) {
        return 0;
    }
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1);
    *reinterpret_cast<uint64_t*>(value5) = arg2;
    return 0;
}
}   // namespace ns_BSUtilities_lambda_0df06984_operator_call

// @f4 0x141c953a0
namespace ns_BSUtilities_lambda_af9e15b2_operator_call {
// The object queried for a pointer; the called entry is vtable slot 18.
// src: reasoned name
class QuerySource {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void* Query();
};

// Holds the flag byte the query result is stored into.  src: reasoned name
struct FlagHolder {
    uint8_t* m_flag;  // +0x00
};

// Stores whether the query returned anything and returns the stored flag.
// src: reasoned name
bool StoreQueryResult(FlagHolder* self, QuerySource* source)
{
    *self->m_flag = source->Query() != NULL;
    return *self->m_flag != 0;
}
}   // namespace ns_BSUtilities_lambda_af9e15b2_operator_call

// @f4 0x141c95860
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_af9e15b2 {
struct Object {
    virtual void* v0();
    virtual void* v1();
    virtual void* v2();
    virtual void* v3();
    virtual void* v4();
    virtual void* v5();
    virtual void* v6();
    virtual void* v7();
    virtual void* v8();
    virtual void* v9();
    virtual void* v10();
    virtual void* v11();
    virtual void* v12();
    virtual void* v13();
    virtual void* v14();
    virtual void* v15();
    virtual void* v16();
    virtual void* v17();
    virtual void* v18();
};

int BSVisit_TraverseScenegraphAVObjects_lambda_af9e15b2(Object* self, uint8_t** arg);

int BSVisit_TraverseScenegraphAVObjects_lambda_af9e15b2(Object* self, uint8_t** arg)
{
    uint32_t i = 0;
    int result = 0;
    if (self) {
        **arg = (self->v18() != 0);
        result = (**arg != 0);
        if (result == 2) {
            result = 0;
        } else {
            void* inner = self->v4();
            if (inner) {
                uint32_t count = *(uint16_t*)((uint8_t*)inner + 0x132);
                if (count != 0) {
                    do {
                        if (result == 1) {
                            break;
                        }
                        Object* child = *(Object**)(*(uint8_t**)((uint8_t*)inner + 0x128) + (uint64_t)i * 8);
                        result = BSVisit_TraverseScenegraphAVObjects_lambda_af9e15b2(child, arg);
                        ++i;
                    } while (i < count);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_af9e15b2

// @f4 0x141c95920
namespace ns_BSVisit_TraverseScenegraphNodes_lambda_0df06984 {
struct NiRTTI;
extern const NiRTTI BSFlattenedBoneTree_ms_RTTI;

namespace BSVisit {
enum BSVisitControl {
    kContinue = 0,
    kStop = 1
};
} // namespace BSVisit

class NiNode;

class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void Unused08();
    virtual const NiRTTI* GetRTTI() const;
    virtual void Unused18();
    virtual NiNode* IsNode();
};

class NiNode : public NiAVObject {
public:
    uint8_t pad8[0x120];
    NiAVObject** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
};

struct FindNodeVisitor {
    NiNode** outNode;

    BSVisit::BSVisitControl operator()(NiNode* node) const {
        if (!*outNode && node->GetRTTI() == &BSFlattenedBoneTree_ms_RTTI) {
            *outNode = node;
        }
        return BSVisit::kContinue;
    }
};

// src: PC_PDB_2019 0x141c95920
BSVisit::BSVisitControl BSVisit_TraverseScenegraphNodes_lambda_0df06984(NiAVObject* ap3D, FindNodeVisitor& visitor) {
    BSVisit::BSVisitControl result = BSVisit::kContinue;
    if (ap3D) {
        NiNode* node = ap3D->IsNode();
        if (node) {
            result = visitor(node);
            uint32_t count = node->m_usSize;
            for (uint32_t i = 0; i < count && result != BSVisit::kStop; ++i) {
                NiAVObject* child = node->m_pBase[i];
                if (child) {
                    result = BSVisit_TraverseScenegraphNodes_lambda_0df06984(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNodes_lambda_0df06984

// @f4 0x141c95a10
namespace ns_NiMatrixStoreTranspose {
extern const __m128 DirectX_g_XMIdentityR3;

struct MatrixRows
{
    __m128 x;
    __m128 y;
    __m128 z;
};

void NiMatrixStoreTranspose(const __m128& x, const __m128& y, const __m128& z,
    MatrixRows& rows)
{
    const __m128 colX = _mm_load_ps(x.m128_f32);
    const __m128 colY = _mm_load_ps(y.m128_f32);
    const __m128 colW = _mm_load_ps(DirectX_g_XMIdentityR3.m128_f32);
    const __m128 colZ = _mm_load_ps(z.m128_f32);
    const __m128 xyLow = _mm_shuffle_ps(colX, colY, 0x44);
    const __m128 xyHigh = _mm_shuffle_ps(colX, colY, 0xee);
    const __m128 zwLow = _mm_shuffle_ps(colZ, colW, 0x44);
    const __m128 zwHigh = _mm_shuffle_ps(colZ, colW, 0xee);
    const __m128 rowZ = _mm_shuffle_ps(xyHigh, zwHigh, 0x88);
    const __m128 rowX = _mm_shuffle_ps(xyLow, zwLow, 0x88);
    const __m128 rowY = _mm_shuffle_ps(xyLow, zwLow, 0xdd);
    _mm_store_ps(rows.x.m128_f32, rowX);
    _mm_store_ps(rows.y.m128_f32, rowY);
    _mm_store_ps(rows.z.m128_f32, rowZ);
}
}   // namespace ns_NiMatrixStoreTranspose

// @f4 0x141c95a70
namespace ns_BSGraphics_Renderer_QPosAdjust {
extern __declspec(thread) uint64_t BSGraphics_pCurContext;
extern uint64_t BSGraphics_pDefaultContext;

uint64_t BSGraphics_Renderer_QPosAdjust()
{
    const uint64_t value241 = BSGraphics_pCurContext;
    if (value241 != 0) {
        return (value241 + 0x2220);
    } else {
        const uint64_t value331 = BSGraphics_pDefaultContext;
        return (value331 + 0x2220);
    }
}
}   // namespace ns_BSGraphics_Renderer_QPosAdjust

// @f4 0x141c95aa0
namespace ns_DirectX_XMStoreFloat4x4 {
// src: reasoned; copies a 4x4 float matrix from aligned rows into an unaligned destination. Name unknown.
void DirectX_XMStoreFloat4x4(float* destination, const __m128* source)
{
    _mm_storeu_ps(destination, source[0]);
    _mm_storeu_ps(destination + 4, source[1]);
    _mm_storeu_ps(destination + 8, source[2]);
    _mm_storeu_ps(destination + 12, source[3]);
}
}   // namespace ns_DirectX_XMStoreFloat4x4
