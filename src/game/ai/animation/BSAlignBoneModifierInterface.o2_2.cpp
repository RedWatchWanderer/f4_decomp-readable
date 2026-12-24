// Functions of game/ai/animation/BSAlignBoneModifierInterface in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <windows.h>

// @f4 0x140834030
namespace ns_lambda_f6f0d151_operator_call {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_f6f0d151_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, slot);
    return 1;
}
}   // namespace ns_lambda_f6f0d151_operator_call

// @f4 0x140834070
namespace ns_lambda_55d5d404_operator_call {
class VisitedItem;

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item its holder points at to the handler and
// asks for the next.
uint32_t lambda_55d5d404_operator_call(VisitedItem* const* const& holder)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*holder);
    return 1;
}
}   // namespace ns_lambda_55d5d404_operator_call

// @f4 0x1408340b0
namespace ns_lambda_fddc439a_operator_call {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_fddc439a_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, slot);
    return 1;
}
}   // namespace ns_lambda_fddc439a_operator_call

// @f4 0x140834210
namespace ns_BSAlignBoneModifierInterface_scalar_deleting_dtor {
extern void* BSTSingletonSDMBase_pinstanceS_108;
extern const void* const BSAlignBoneModifierInterface_vftable[];
void BSIAlignBoneModifierSingleton_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSAlignBoneModifierInterface; REASONED; destroys the object and conditionally releases its storage.
void* DeleteBSAlignBoneModifierInterface(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = BSAlignBoneModifierInterface_vftable;
    BSTSingletonSDMBase_pinstanceS_108 = nullptr;
    BSIAlignBoneModifierSingleton_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSAlignBoneModifierInterface_scalar_deleting_dtor

// @f4 0x140834350
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_NI2HKNS {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

class NiMatrix3
{
public:
    float m_pEntry[3][4];
};

class NiQuaternion
{
public:
    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;

    void FromRotation(const NiMatrix3& arRotation);  // FromRotation
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;     // 0x00
    float m_Translate[3];   // 0x30
    float m_fScale;         // 0x3c
};

// Translation, rotation and scale as laid out by hkQsTransformf.
struct QsTransformLayout
{
public:
    hkVector4f m_translation;
    hkQuaternionf m_rotation;
    hkVector4f m_scale;
};

extern const __m128 DirectX_g_XMMask3;  // xyz lane mask

// NI2HKNS: converts a Gamebryo transform to a Havok translation/rotation/scale transform.
QsTransformLayout& NI2HKNS_hkQsTransformf_NiTransform(QsTransformLayout& arhkTran, NiTransform const& arNiTran)
{
    NiQuaternion rotation;
    rotation.FromRotation(arNiTran.m_Rotate);

    arhkTran.m_rotation.m_vec(0) = rotation.m_fX;
    arhkTran.m_rotation.m_vec(1) = rotation.m_fY;
    arhkTran.m_rotation.m_vec(2) = rotation.m_fZ;
    arhkTran.m_rotation.m_vec(3) = rotation.m_fW;
    arhkTran.m_rotation.normalize();

    __m128 translateAndScale = *reinterpret_cast<const __m128*>(arNiTran.m_Translate);
    arhkTran.m_translation.m_quad = _mm_and_ps(DirectX_g_XMMask3, translateAndScale);
    arhkTran.m_scale.m_quad = _mm_shuffle_ps(translateAndScale, translateAndScale, 0xff);
    return arhkTran;
}
}   // namespace ns_NI2HKNS
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x140834670
namespace ns_hkQuaternionf_setMul {
// addr: 0x140834670
// src: PC_PDB_2019 0x140834670
// src: reasoned, Havok quaternion product of the first and second operand


struct hkQuaternionf
{
    __m128 m_vec;    // 0x00
};

void hkQuaternionf_setMul(hkQuaternionf* self, const hkQuaternionf* q0, const hkQuaternionf* q1)
{
    const __m128 a = q0->m_vec;
    const __m128 b = q1->m_vec;
    const __m128 aw = _mm_shuffle_ps(a, a, 0xff);
    const __m128 bw = _mm_shuffle_ps(b, b, 0xff);
    const __m128 c0 = _mm_mul_ps(a, _mm_shuffle_ps(b, b, 0xc9));
    const __m128 c1 = _mm_mul_ps(_mm_shuffle_ps(a, a, 0xc9), b);
    __m128 v = _mm_shuffle_ps(_mm_sub_ps(c0, c1), _mm_sub_ps(c0, c1), 0xc9);
    v = _mm_add_ps(v, _mm_mul_ps(aw, b));
    v = _mm_add_ps(v, _mm_mul_ps(bw, a));
    const __m128 x2 = _mm_mul_ps(b, a);
    const __m128 d = _mm_add_ps(_mm_add_ps(_mm_shuffle_ps(x2, x2, 0x55), _mm_shuffle_ps(x2, x2, 0)), _mm_shuffle_ps(x2, x2, 0xaa));
    const __m128 w = _mm_sub_ps(_mm_mul_ps(bw, aw), d);
    self->m_vec = _mm_shuffle_ps(v, _mm_unpackhi_ps(v, w), 0xc4);
}
}   // namespace ns_hkQuaternionf_setMul
