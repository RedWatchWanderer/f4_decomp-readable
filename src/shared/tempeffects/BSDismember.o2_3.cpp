// Functions of shared/tempeffects/BSDismember in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#include "f4_common.h"
#include <xmmintrin.h>
#include "NiTransform.h"
#include "BSFixedString.h"

// @f4 0x1402b3d10
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT4_SPECIAL_MEMBERS")
namespace ns_lambda_566f5ad3_operator_call {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS

extern __declspec(align(16)) const float DirectX_g_XMIdentityR3[4];
extern const __m128 DirectX_g_XMOne;

static inline __m128 Rotate(const NiMatrix3 &rotation, __m128 v) {
  __m128 y = _mm_mul_ps(_mm_load_ps(rotation.m_pEntry[1].m_pt), _mm_shuffle_ps(v, v, 0x55));
  __m128 x = _mm_mul_ps(_mm_load_ps(rotation.m_pEntry[0].m_pt), _mm_shuffle_ps(v, v, 0));
  __m128 z = _mm_mul_ps(_mm_load_ps(rotation.m_pEntry[2].m_pt), _mm_shuffle_ps(v, v, 0xaa));
  return _mm_add_ps(_mm_add_ps(x, y), z);
}

// The last lane of the translation vector holds the uniform scale.
struct TransposePairs {
  __m128 abLow;
  __m128 abHigh;
  __m128 cdLow;
  __m128 cdHigh;
  __m128 translation;
  static TransposePairs Load(const NiTransform &world) {
    TransposePairs pairs;
    const __m128 fourth = _mm_load_ps(DirectX_g_XMIdentityR3);
    __m128 a = _mm_load_ps(world.m_Rotate.m_pEntry[0].m_pt);
    __m128 b = _mm_load_ps(world.m_Rotate.m_pEntry[1].m_pt);
    __m128 c = _mm_load_ps(world.m_Rotate.m_pEntry[2].m_pt);
    pairs.abLow = _mm_shuffle_ps(a, b, 0x44);
    pairs.abHigh = _mm_shuffle_ps(a, b, 0xee);
    pairs.cdLow = _mm_shuffle_ps(c, fourth, 0x44);
    pairs.translation = _mm_load_ps(&world.m_Translate.x);
    pairs.cdHigh = _mm_shuffle_ps(c, fourth, 0xee);
    return pairs;
  }
};

static inline void InvertTransform(NiTransform &dest, const TransposePairs &pairs) {
  NiMatrix3 &rotation = dest.m_Rotate;
  __m128 negative = _mm_sub_ps(_mm_setzero_ps(), pairs.translation);
  _mm_store_ps(rotation.m_pEntry[0].m_pt, _mm_shuffle_ps(pairs.abLow, pairs.cdLow, 0x88));
  _mm_store_ps(rotation.m_pEntry[1].m_pt, _mm_shuffle_ps(pairs.abLow, pairs.cdLow, 0xdd));
  _mm_store_ps(rotation.m_pEntry[2].m_pt, _mm_shuffle_ps(pairs.abHigh, pairs.cdHigh, 0x88));
  __m128 reciprocal =
      _mm_div_ps(DirectX_g_XMOne, _mm_shuffle_ps(pairs.translation, pairs.translation, 0xff));
  __m128 offset = Rotate(rotation, negative);
  offset = _mm_mul_ps(offset, reciprocal);
  // Exchange x and w to insert the inverse scale in the low lane.
  offset = _mm_shuffle_ps(offset, offset, 0x27);
  offset = _mm_move_ss(offset, reciprocal);
  _mm_store_ps(&dest.m_Translate.x, _mm_shuffle_ps(offset, offset, 0x27));
}

struct NamedSceneObject {
  char objectData[0x10];
  BSFixedString name;
};
struct ObjectReference {
  char formData[0x50];
  NamedSceneObject *object;
};
struct TransformEntry {
  char boundData[0x10];
  NiTransform transform;
};
struct TransformTable {
  char header[0x10];
  TransformEntry *entries;
};
namespace BSSkin {
struct Instance {
  char header[0x40];
  TransformTable *table;
  char state[0x18];
  NiTransform basis;
};
} // namespace BSSkin
struct BSGeometry {
  char geometryData[0x140];
  BSSkin::Instance *skinInstance;
};
struct TransformQuery {
  ObjectReference *target;
  NiTransform *result;
  bool *adjusted;
};
extern unsigned BSDismember_FindSkinnedBoneIndex(BSSkin::Instance *, const BSFixedString &);

unsigned lambda_566f5ad3_operator_call(const TransformQuery &query,
                       BSGeometry *const &geometry) {
  BSSkin::Instance *skin = geometry->skinInstance;
  const unsigned index = BSDismember_FindSkinnedBoneIndex(skin, query.target->object->name);
  if (index != ~0u) {
    *query.result = skin->table->entries[index].transform;
    NiTransform basis;
    {
      NiTransform inverse;
      inverse.m_fScale = 1.f;
      basis = skin->basis;
      if (!basis.IsIdentity()) {
        InvertTransform(inverse, TransposePairs::Load(basis));
        *query.result = *query.result * inverse;
        *query.adjusted = true;
        return 0;
      }
    }
  }
  return 1;
}
}   // namespace ns_lambda_566f5ad3_operator_call
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT4_SPECIAL_MEMBERS")
