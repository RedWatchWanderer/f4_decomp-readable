// Functions of gamebryo/corelibs/nimain/NiTransform in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <windows.h>
#include <xmmintrin.h>
#include <stdint.h>
#include "NiPoint3.h"

// @f4 0x141b8fdd0
namespace ns_NiTransform_MakeIdentity {
class NiPoint3
{
public:
    NiPoint3& operator=(const NiPoint3& arPt)
    {
        x = arPt.x;
        y = arPt.y;
        z = arPt.z;
        return *this;
    }

    float x, y, z;
};

extern NiPoint3 NiPoint3_ZERO_2;      // NiPoint3::ZERO

class NiPoint4
{
public:
    __m128 m_pt;
};

class NiMatrix3
{
public:
    NiMatrix3(__m128 aRow0, __m128 aRow1, __m128 aRow2)
    {
        m_pEntry[0].m_pt = aRow0;
        m_pEntry[1].m_pt = aRow1;
        m_pEntry[2].m_pt = aRow2;
    }

    NiPoint4 m_pEntry[3];
};

// the identity rows (1,0,0,0) (0,1,0,0) (0,0,1,0)
extern const __m128 DirectX_g_XMIdentityR0;
extern const __m128 DirectX_g_XMIdentityR1;
extern const __m128 DirectX_g_XMIdentityR2;

class NiTransform
{
public:
    void MakeIdentity();

    NiMatrix3 m_Rotate;         // 0x00
    NiPoint3 m_Translate;       // 0x30
    float m_fScale;             // 0x3c
};

// src: PC_PDB_2019 0x141b8fdd0
void NiTransform::MakeIdentity()
{
    m_Rotate = NiMatrix3(DirectX_g_XMIdentityR0, DirectX_g_XMIdentityR1, DirectX_g_XMIdentityR2);
    m_Translate = NiPoint3_ZERO_2;
    m_fScale = 1.0f;
}
}   // namespace ns_NiTransform_MakeIdentity

// @f4 0x141b8ff80
namespace ns_NiTransform_TransformPoints {
class NiTransform {
public:
    void TransformPoints(unsigned short count, const float* input, float* output) const;

private:
    float m_rotation[3][4];
    NiPoint3 m_translation;
    float m_scale;
};

// src: PC_PDB_2019 0x141b8ff80
void NiTransform::TransformPoints(unsigned short count, const float* input, float* output) const
{
    for (unsigned short i = 0; i < count; ++i, input += 3, output += 3) {
        output[0] = (input[0] * m_rotation[0][0] + input[1] * m_rotation[1][0] +
                     m_rotation[2][0] * input[2]) * m_scale + m_translation.x;
        output[1] = (input[1] * m_rotation[1][1] + m_rotation[0][1] * input[0] +
                     m_rotation[2][1] * input[2]) * m_scale + m_translation.y;
        output[2] = (input[1] * m_rotation[1][2] + input[0] * m_rotation[0][2] +
                     input[2] * m_rotation[2][2]) * m_scale + m_translation.z;
    }
}
}   // namespace ns_NiTransform_TransformPoints
