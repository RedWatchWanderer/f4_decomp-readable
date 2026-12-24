// Functions of gamebryo/corelibs/nimain/NiQuaternion in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <xmmintrin.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include <stddef.h>

// @f4 0x141ba9200
namespace ns_NiQuaternion_Squad {
void NiQuaternion_Slerp(void*, float, void*, void*);

void NiQuaternion_Squad(void* apArg1, float apArg2, void* apArg3, void* apArg4, void* apArg5, void* apArg6)
{
    unsigned char tmp[16];
    unsigned char tmp2[16];
    NiQuaternion_Slerp(tmp, apArg2, apArg3, apArg6);
    NiQuaternion_Slerp(tmp2, apArg2, apArg4, apArg5);
    NiQuaternion_Slerp(apArg1, (1.0f - apArg2) * (apArg2 * 2.0f), tmp, tmp2);
}
}   // namespace ns_NiQuaternion_Squad

// @f4 0x141ba9370
namespace ns_NiQuaternion_FromEulerAnglesXYZ {
struct Quaternion{float x,y,z,w;void NiQuaternion_FromEulerAnglesXYZ(float,float,float);};void Quaternion::NiQuaternion_FromEulerAnglesXYZ(float a,float b,float c){a=a*-0.5f;float cx=cosf(a);b=b*0.5f;float cy=cosf(b);c=c*-0.5f;float cz=cosf(c);float sx=sinf(a);float sy=sinf(b);float sz=sinf(c);float cycz=cy*cz;float sysz=sy*sz;x=cx*cycz+sx*sysz;y=sx*cycz-cx*sysz;z=cx*sy*cz+sx*cy*sz;w=cx*cy*sz-sx*sy*cz;}
}   // namespace ns_NiQuaternion_FromEulerAnglesXYZ

// @f4 0x141ba9660
namespace ns_NiQuaternion_Snap {
extern const float real_322bcc77;
extern const float xmm_7fffffff7fffffff7fffffff7fffffff;

struct Quaternion
{
    float real;
    float i;
    float j;
    float k;

    void NiQuaternion_Snap();
};

inline void ClearSmallComponent(float& component, __m128 mask, __m128 threshold, __m128 zero)
{
    const __m128 value = _mm_load_ss(&component);
    if (!_mm_comigt_ss(_mm_and_ps(value, mask), threshold) && _mm_ucomineq_ss(value, zero))
        component = 0.0f;
}

void Quaternion::NiQuaternion_Snap()
{
    const __m128 mask = _mm_load_ss(&xmm_7fffffff7fffffff7fffffff7fffffff);
    const __m128 threshold = _mm_load_ss(&real_322bcc77);
    const __m128 zero = _mm_setzero_ps();
    ClearSmallComponent(i, mask, threshold, zero);
    ClearSmallComponent(j, mask, threshold, zero);
    ClearSmallComponent(k, mask, threshold, zero);
    ClearSmallComponent(real, mask, threshold, zero);
}
}   // namespace ns_NiQuaternion_Snap

// @f4 0x141ba96e0
namespace ns_NiQuaternion_LoadBinary {
class Stream_141ba96e0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual uint64_t Read(void* destination, uint32_t size);

    uint64_t position;
};

struct Loader_141ba96e0 {
    uint8_t unk00[0x398];
    Stream_141ba96e0* stream;
};

struct Values_141ba96e0 {
    uint32_t first;
    uint32_t second;
    uint32_t third;
    uint32_t fourth;
};

void NiQuaternion_LoadBinary(Values_141ba96e0* values, Loader_141ba96e0* loader)
{
    Stream_141ba96e0* stream = loader->stream;
    stream->position += stream->Read(&values->first, 4);
    stream = loader->stream;
    stream->position += stream->Read(&values->second, 4);
    stream = loader->stream;
    stream->position += stream->Read(&values->third, 4);
    stream = loader->stream;
    stream->position += stream->Read(&values->fourth, 4);
}
}   // namespace ns_NiQuaternion_LoadBinary

// @f4 0x141ba9790
namespace ns_NiQuaternion_SaveBinary {
// NiQuaternion // src: PDB 1.10.155
struct NiQuaternion
{
    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

// NiBinaryStream // src: PDB 1.10.155
struct NiBinaryStream
{
    void *vtbl;
    uint64_t m_uiAbsoluteCurrentPos; // offset 0x8
};

// NiStream // src: PDB 1.10.155
struct NiStream
{
    char pad[0x3a0];
    NiBinaryStream *m_pkOstr; // offset 0x3a0
};

// NiQuaternion::Snap // src: PDB 1.10.155
void __fastcall NiQuaternion_Snap(NiQuaternion *quaternion);

// NiQuaternion::SaveBinary // src: PDB 1.10.155
void __fastcall NiQuaternion_SaveBinary(NiQuaternion *quaternion, NiStream *stream)
{
    NiQuaternion_Snap(quaternion);
    NiBinaryStream *m_pkOstr = stream->m_pkOstr;
    m_pkOstr->m_uiAbsoluteCurrentPos += ((uint64_t (*)(NiBinaryStream *, const void *, uint32_t))((void **)m_pkOstr->vtbl)[0x30 / 8])(m_pkOstr, quaternion, 4u);
    m_pkOstr = stream->m_pkOstr;
    m_pkOstr->m_uiAbsoluteCurrentPos += ((uint64_t (*)(NiBinaryStream *, const void *, uint32_t))((void **)m_pkOstr->vtbl)[0x30 / 8])(m_pkOstr, &quaternion->m_fX, 4u);
    m_pkOstr = stream->m_pkOstr;
    m_pkOstr->m_uiAbsoluteCurrentPos += ((uint64_t (*)(NiBinaryStream *, const void *, uint32_t))((void **)m_pkOstr->vtbl)[0x30 / 8])(m_pkOstr, &quaternion->m_fY, 4u);
    m_pkOstr = stream->m_pkOstr;
    m_pkOstr->m_uiAbsoluteCurrentPos += ((uint64_t (*)(NiBinaryStream *, const void *, uint32_t))((void **)m_pkOstr->vtbl)[0x30 / 8])(m_pkOstr, &quaternion->m_fZ, 4u);
}
}   // namespace ns_NiQuaternion_SaveBinary
