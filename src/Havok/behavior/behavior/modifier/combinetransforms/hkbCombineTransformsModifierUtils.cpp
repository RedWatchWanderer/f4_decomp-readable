// Functions of Havok/behavior/behavior/modifier/combinetransforms/hkbCombineTransformsModifierUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x141fca1a0
namespace ns_hkbCombineTransformsModifierUtils_modifyInternal {
class hkBool {
public:
    operator bool() const { return m_bool != 0; }
    char m_bool;
};

class hkVector4f {
public:
    hkVector4f() {}
    hkVector4f(const hkVector4f& v) : m_quad(v.m_quad) {}
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }
    template <int N> void setNeg(const hkVector4f& v);
    __m128 m_quad;
};
template <>
inline void hkVector4f::setNeg<4>(const hkVector4f& v) {
    __m128i mask = _mm_insert_epi16(_mm_setzero_si128(), 0x8000, 0x1);
    mask = _mm_shuffle_epi32(mask, _MM_SHUFFLE(0, 0, 0, 0));
    m_quad = _mm_xor_ps(_mm_castsi128_ps(mask), v.m_quad);
}
template <>
inline void hkVector4f::setNeg<3>(const hkVector4f& v) {
    __m128i mask = _mm_insert_epi16(_mm_setzero_si128(), 0x8000, 0x1);
    mask = _mm_shuffle_epi32(mask, _MM_SHUFFLE(1, 0, 0, 0));
    m_quad = _mm_xor_ps(_mm_castsi128_ps(mask), v.m_quad);
}

class hkQuaternionf {
public:
    hkQuaternionf() {}
    hkQuaternionf(const hkQuaternionf& q) : m_vec(q.m_vec) {}
    void operator=(const hkQuaternionf& q) { m_vec = q.m_vec; }
    void setInverse(const hkQuaternionf& q) { m_vec.setNeg<3>(q.m_vec); }
    hkVector4f m_vec;
};

class hkbCombineTransformsModifier {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    hkVector4f m_translationOut;      // 60
    hkQuaternionf m_rotationOut;      // 70
    hkVector4f m_leftTranslation;     // 80
    hkQuaternionf m_leftRotation;     // 90
    hkVector4f m_rightTranslation;    // a0
    hkQuaternionf m_rightRotation;    // b0
    hkBool m_invertLeftTransform;     // c0
    hkBool m_invertRightTransform;    // c1
    hkBool m_invertResult;            // c2
};

class hkbCombineTransformsModifierUtils {
public:
    static void modifyInternal(hkbCombineTransformsModifier& mod);
private:
    static void multiply(const hkVector4f& t1, const hkQuaternionf& r1, const hkVector4f& t2, const hkQuaternionf& r2, hkVector4f& tOut, hkQuaternionf& rOut);
};

// src: PC_PDB_2019 0x141fca1a0
void hkbCombineTransformsModifierUtils::modifyInternal(hkbCombineTransformsModifier& mod) {
    const int invertResult = mod.m_invertResult ? 1 : 0;
    hkVector4f leftTranslation;
    hkQuaternionf leftRotation;
    if ((mod.m_invertLeftTransform ? 1 : 0) != invertResult) {
        leftTranslation.setNeg<4>(mod.m_leftTranslation);
        leftRotation.setInverse(mod.m_leftRotation);
    } else {
        leftTranslation = mod.m_leftTranslation;
        leftRotation = mod.m_leftRotation;
    }
    hkVector4f rightTranslation;
    hkQuaternionf rightRotation;
    if ((mod.m_invertRightTransform ? 1 : 0) != invertResult) {
        rightTranslation.setNeg<4>(mod.m_rightTranslation);
        rightRotation.setInverse(mod.m_rightRotation);
    } else {
        rightTranslation = mod.m_rightTranslation;
        rightRotation = mod.m_rightRotation;
    }
    if (mod.m_invertResult)
        multiply(rightTranslation, rightRotation, leftTranslation, leftRotation, mod.m_translationOut, mod.m_rotationOut);
    else
        multiply(leftTranslation, leftRotation, rightTranslation, rightRotation, mod.m_translationOut, mod.m_rotationOut);
}
}   // namespace ns_hkbCombineTransformsModifierUtils_modifyInternal

// @f4 0x141fca2b0
namespace ns_hkbCombineTransformsModifierUtils_multiply {
// stand-in: hkbCombineTransformsModifierUtils
class hkbCombineTransformsModifierUtils {
public:
  static void multiply(const hkVector4f &ta, const hkQuaternionf &qa,
                       const hkVector4f &tb, const hkQuaternionf &qb,
                       hkVector4f &tOut, hkQuaternionf &qOut);
};

// src: PC_PDB_2019 0x141fca2b0
void hkbCombineTransformsModifierUtils::multiply(const hkVector4f &ta, const hkQuaternionf &qa,
                       const hkVector4f &tb, const hkQuaternionf &qb,
                       hkVector4f &tOut, hkQuaternionf &qOut)
{
  hkVector4f rotated;
  rotated.setRotatedDir(qa, tb);
  tOut.setAdd(ta, rotated);
  qOut.setMul(qa, qb);
}
}   // namespace ns_hkbCombineTransformsModifierUtils_multiply
