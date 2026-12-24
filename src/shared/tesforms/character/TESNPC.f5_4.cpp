// Functions of shared/tesforms/character/TESNPC in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiAVObject.h"
#include "NiExtraData.h"
#include "NiTransform.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <xmmintrin.h>

// @f4 0x1405c09b0
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_TESNPC_MorphFaceBone {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS

static inline void setRow(NiPoint4 &row, float x, float y, float z, float w) {
    row.v.x = x;
    row.v.y = y;
    row.v.z = z;
    row.v.w = w;
}

static inline void copyRow(NiPoint4 &dst, const NiPoint4 &src) {
    setRow(dst, src.v.x, src.v.y, src.v.z, src.v.w);
}

static inline void copyRotation(NiMatrix3 &dst, const NiMatrix3 &src) {
    for (int i = 0; i < 3; ++i)
        copyRow(dst.m_pEntry[i], src.m_pEntry[i]);
}

static inline __m128 loadRow(const NiPoint4 &row) { return _mm_load_ps(row.m_pt); }

// Q14: The first two columns use an aligned X weight. The third uses direct products.
static inline __m128 rotateLast(const __m128 *axes, __m128 row) {
    __m128 x = _mm_mul_ps(_mm_shuffle_ps(row, row, 0), axes[0]);
    __m128 y = _mm_mul_ps(_mm_shuffle_ps(row, row, 0x55), axes[1]);
    __m128 z = _mm_mul_ps(_mm_shuffle_ps(row, row, 0xaa), axes[2]);
    return _mm_add_ps(_mm_add_ps(x, y), z);
}
static inline __m128 rotateColumn(const __m128 *axes, __m128 row) {
    NiPoint4 xWeight;
    _mm_store_ps(xWeight.m_pt, _mm_shuffle_ps(row, row, 0));
    const __m128 &yWeight = _mm_shuffle_ps(row, row, 0x55);
    return _mm_add_ps(_mm_add_ps(_mm_mul_ps(loadRow(xWeight), axes[0]), _mm_mul_ps(yWeight, axes[1])),
                      _mm_mul_ps(_mm_shuffle_ps(row, row, 0xaa), axes[2]));
}
static __forceinline void compose(NiMatrix3 &a, const NiMatrix3 &b) {
    NiMatrix3 result;
    NiPoint4 first = b.m_pEntry[0];
    NiPoint4 second = b.m_pEntry[1];
    __m128 third = loadRow(b.m_pEntry[2]);
    const __m128 axes[] = {loadRow(a.m_pEntry[0]), loadRow(a.m_pEntry[1]), loadRow(a.m_pEntry[2])};
    _mm_store_ps(result.m_pEntry[0].m_pt, rotateColumn(axes, loadRow(first)));
    __m128 rotatedY = rotateColumn(axes, loadRow(second));
    __m128 rotatedZ = rotateLast(axes, third);
    _mm_store_ps(result.m_pEntry[1].m_pt, rotatedY);
    _mm_store_ps(result.m_pEntry[2].m_pt, rotatedZ);
    copyRotation(a, result);
}

static inline NiPoint3 rotatePoint(const NiMatrix3 &rot, const NiPoint3 &p) {
    return NiPoint3(rot.m_pEntry[0].v.x * p.x + rot.m_pEntry[1].v.x * p.y + rot.m_pEntry[2].v.x * p.z,
                    rot.m_pEntry[0].v.y * p.x + rot.m_pEntry[1].v.y * p.y + rot.m_pEntry[2].v.y * p.z,
                    rot.m_pEntry[0].v.z * p.x + rot.m_pEntry[1].v.z * p.y + rot.m_pEntry[2].v.z * p.z);
}

extern const NiPoint3 NiPoint3_UNIT_ALL;
extern const BSFixedString BSTransformExtra_TagS;
namespace BGSCharacterMorph {
struct Transform {
    NiPoint3 kPosition, kRotation, kScale;
    Transform() : kPosition(NiPoint3::ZERO), kRotation(NiPoint3::ZERO), kScale(NiPoint3::ZERO) {}
    bool IsIdentity() const {
        return kPosition == NiPoint3::ZERO && kRotation == NiPoint3::ZERO && kScale == NiPoint3::ZERO;
    }
};
} // namespace BGSCharacterMorph
class BSTransformExtra : public NiExtraData {
  public:
    NiTransform kTransform;
    BSTransformExtra();
    // Allocation tests for a null result before constructing the extra data.
    static void *operator new(size_t size) throw() {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }
};
class NiUpdateData {
  public:
    float fTime;
    void *pCamera;
    unsigned flags, renderObjects, fadeNodeDepth;
    NiUpdateData() : fTime(0.0f), pCamera(0), flags(0), renderObjects(0), fadeNodeDepth(0) {}
};
class TESNPC {
  private:
    void MorphFaceBone(NiAVObject *, bool) const;
};
extern void TESNPC_CalcFacialBoneTransform(const TESNPC *, BGSCharacterMorph::Transform &, const BSFixedString &);
extern NiExtraData *NiObjectNET_GetExtraData(const NiObjectNET *, const BSFixedString &);
extern bool NiObjectNET_AddExtraData_NiExtraData(NiObjectNET *, NiExtraData *);
extern void BSUtilities_NonUniformScaleAVObject(NiMatrix3 &, float, float, float);
extern void NiAVObject_Update(NiAVObject *, NiUpdateData &);

// src: PC_PDB_2019 0x1405c09b0
void TESNPC::MorphFaceBone(NiAVObject *apObj, bool aUpdate3D) const {
    if (!apObj)
        return;
    BGSCharacterMorph::Transform ktransform;
    BSFixedString cname(apObj->m_kName.QString() + 5);
    TESNPC_CalcFacialBoneTransform(this, ktransform, cname);
    bool update = false;
    BSTransformExtra *extra = static_cast<BSTransformExtra *>(NiObjectNET_GetExtraData(apObj, BSTransformExtra_TagS));
    NiTransform &local = apObj->m_kLocal;
    if (extra) {
        copyRotation(local.m_Rotate, extra->kTransform.m_Rotate);
        local.m_Translate = extra->kTransform.m_Translate;
        update = aUpdate3D;
    }
    if (!ktransform.IsIdentity()) {
        if (!extra) {
            extra = new BSTransformExtra;
            copyRotation(extra->kTransform.m_Rotate, local.m_Rotate);
            extra->kTransform.m_Translate = local.m_Translate;
            NiObjectNET_AddExtraData_NiExtraData(apObj, extra);
        }
        ktransform.kPosition = rotatePoint(local.m_Rotate, ktransform.kPosition);
        NiMatrix3 kmorphRot;
        kmorphRot.FromEulerAnglesZXY(ktransform.kRotation.z, ktransform.kRotation.x, ktransform.kRotation.y);
        ktransform.kScale += NiPoint3_UNIT_ALL;
        BSUtilities_NonUniformScaleAVObject(kmorphRot, ktransform.kScale.x, ktransform.kScale.y, ktransform.kScale.z);
        local.m_Translate = local.m_Translate + ktransform.kPosition;
        compose(local.m_Rotate, kmorphRot);
        update = aUpdate3D;
    }
    if (update) {
        NiUpdateData data;
        NiAVObject_Update(apObj, data);
    }
}
}   // namespace ns_TESNPC_MorphFaceBone
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
