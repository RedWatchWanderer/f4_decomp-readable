// Functions of gamebryo/corelibs/nimain/NiQuaternion in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <math.h>
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include <stddef.h>

// @f4 0x141ba8a70  gamebryo/corelibs/nimain/NiQuaternion.cpp:27
struct Type { float m_fW,m_fX,m_fY,m_fZ; Type(float a,float b,float c,float d); }; Type::Type(float a,float b,float c,float d):m_fW(a),m_fX(b),m_fY(c),m_fZ(d){}

// @f4 0x141ba8aa0  gamebryo/corelibs/nimain/NiQuaternion.cpp:31
namespace ns_NiQuaternion_ctor_NiPoint3 {
class NiQuaternion
{
public:
    NiQuaternion(float fAngle, const NiPoint3& axis);

    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

// src: PC_PDB_2019 0x141ba8aa0
NiQuaternion::NiQuaternion(float fAngle, const NiPoint3& axis)
{
    float halfAngle = fAngle * 0.5f;
    float s = sinf(halfAngle);
    m_fW = cosf(halfAngle);
    m_fX = s * axis.x;
    m_fY = s * axis.y;
    m_fZ = s * axis.z;
}
}   // namespace ns_NiQuaternion_ctor_NiPoint3

// @f4 0x141ba8b20  gamebryo/corelibs/nimain/NiQuaternion.cpp:36
struct Vector4
{
    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;

    Vector4 NiQuaternion_operator_add(const Vector4& right) const;
};

Vector4 Vector4::NiQuaternion_operator_add(const Vector4& right) const
{
    Vector4 sum = {
        right.m_fW + m_fW,
        right.m_fX + m_fX,
        right.m_fY + m_fY,
        right.m_fZ + m_fZ
    };
    return sum;
}

// @f4 0x141ba8b70  gamebryo/corelibs/nimain/NiQuaternion.cpp:42
struct NiQuaternion { float m_fW, m_fX, m_fY, m_fZ; NiQuaternion(float a, float b, float c, float d) : m_fW(a), m_fX(b), m_fY(c), m_fZ(d) {} NiQuaternion operator-(const NiQuaternion& o) const; };
NiQuaternion NiQuaternion::operator-(const NiQuaternion& q) const { return NiQuaternion(m_fW - q.m_fW, m_fX - q.m_fX, m_fY - q.m_fY, m_fZ - q.m_fZ); }

// @f4 0x141ba8bc0  gamebryo/corelibs/nimain/NiQuaternion.cpp:48
namespace ns_NiQuaternion_operator_sub_2 {
class NiQuaternion
{
public:
    NiQuaternion() {}
    NiQuaternion(float w, float x, float y, float z) : m_fW(w), m_fX(x), m_fY(y), m_fZ(z) {}

    NiQuaternion NiQuaternion_operator_sub() const;

    float m_fW;  // 00
    float m_fX;  // 04
    float m_fY;  // 08
    float m_fZ;  // 0C
};

// Returns the quaternion with every component negated.
NiQuaternion NiQuaternion::NiQuaternion_operator_sub() const
{
    return NiQuaternion(-m_fW, -m_fX, -m_fY, -m_fZ);
}
}   // namespace ns_NiQuaternion_operator_sub_2

// @f4 0x141ba8dd0  gamebryo/corelibs/nimain/NiQuaternion.cpp:98
namespace ns_NiQuaternion_FromAngleAxis {
struct NiQuaternion {
    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

struct NiPoint3 {
    float x;
    float y;
    float z;
};

void NiQuaternion_FromAngleAxis(NiQuaternion* out, float angle, const NiPoint3* axis)
{
    float fHalfAngle = angle * 0.5f;
    float sinHalf = sinf(fHalfAngle);
    float cosHalf = cosf(fHalfAngle);
    out->m_fW = cosHalf;
    out->m_fX = sinHalf * axis->x;
    out->m_fY = sinHalf * axis->y;
    out->m_fZ = sinHalf * axis->z;
}
}   // namespace ns_NiQuaternion_FromAngleAxis

// @f4 0x141ba8e50  gamebryo/corelibs/nimain/NiQuaternion.cpp:54
namespace ns_NiQuaternion_UnitInverse {
struct NiQuaternion { float m_fW,m_fX,m_fY,m_fZ; };
// Preserves the scalar component and negates the vector part.
NiQuaternion NiQuaternion_UnitInverse(const NiQuaternion& p) {
 NiQuaternion result; result.m_fW=p.m_fW; result.m_fX=-p.m_fX; result.m_fY=-p.m_fY; result.m_fZ=-p.m_fZ; return result;
}
}   // namespace ns_NiQuaternion_UnitInverse

// @f4 0x141ba9200  gamebryo/corelibs/nimain/NiQuaternion.cpp:88
void NiQuaternion_Slerp(void*, float, void*, void*);

void NiQuaternion_Squad(void* apArg1, float t, void* p, void* a, void* b, void* q)
{
    unsigned char q1[16];
    unsigned char q2[16];
    NiQuaternion_Slerp(q1, t, p, q);
    NiQuaternion_Slerp(q2, t, a, b);
    NiQuaternion_Slerp(apArg1, (1.0f - t) * (t * 2.0f), q1, q2);
}

// @f4 0x141ba9370  gamebryo/corelibs/nimain/NiQuaternion.cpp:239
namespace ns_NiQuaternion_FromEulerAnglesXYZ {
struct NiQuaternion{float m_fW,m_fX,m_fY,m_fZ;void NiQuaternion_FromEulerAnglesXYZ(float,float,float);};void NiQuaternion::NiQuaternion_FromEulerAnglesXYZ(float afXAngle,float afYAngle,float afZAngle){afXAngle=afXAngle*-0.5f;float cx=cosf(afXAngle);afYAngle=afYAngle*0.5f;float cy=cosf(afYAngle);afZAngle=afZAngle*-0.5f;float cz=cosf(afZAngle);float sx=sinf(afXAngle);float sy=sinf(afYAngle);float sz=sinf(afZAngle);float cycz=cy*cz;float sysz=sy*sz;m_fW=cx*cycz+sx*sysz;m_fX=sx*cycz-cx*sysz;m_fY=cx*sy*cz+sx*cy*sz;m_fZ=cx*cy*sz-sx*sy*cz;}
}   // namespace ns_NiQuaternion_FromEulerAnglesXYZ

// @f4 0x141ba9660  gamebryo/corelibs/nimain/NiQuaternion.cpp:174
namespace ns_NiQuaternion_Snap {
extern const float real_322bcc77;
extern const float xmm_7fffffff7fffffff7fffffff7fffffff;

struct NiQuaternion
{
    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;

    void NiQuaternion_Snap();
};

inline void ClearSmallComponent(float& component, __m128 mask, __m128 threshold, __m128 zero)
{
    const __m128 value = _mm_load_ss(&component);
    if (!_mm_comigt_ss(_mm_and_ps(value, mask), threshold) && _mm_ucomineq_ss(value, zero))
        component = 0.0f;
}

void NiQuaternion::NiQuaternion_Snap()
{
    const __m128 mask = _mm_load_ss(&xmm_7fffffff7fffffff7fffffff7fffffff);
    const __m128 threshold = _mm_load_ss(&real_322bcc77);
    const __m128 zero = _mm_setzero_ps();
    ClearSmallComponent(m_fX, mask, threshold, zero);
    ClearSmallComponent(m_fY, mask, threshold, zero);
    ClearSmallComponent(m_fZ, mask, threshold, zero);
    ClearSmallComponent(m_fW, mask, threshold, zero);
}
}   // namespace ns_NiQuaternion_Snap

// @f4 0x141ba96e0  gamebryo/corelibs/nimain/NiQuaternion.cpp:202
class Stream_141ba96e0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual uint64_t Read(void* destination, uint32_t size);

    uint64_t m_uiAbsoluteCurrentPos;
};

struct Loader_141ba96e0 {
    uint8_t unk00[0x398];
    Stream_141ba96e0* m_pkIstr;
};

struct Values_141ba96e0 {
    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

void NiQuaternion_LoadBinary(Values_141ba96e0* values, Loader_141ba96e0* loader)
{
    Stream_141ba96e0* stream = loader->m_pkIstr;
    stream->m_uiAbsoluteCurrentPos += stream->Read(&values->m_fW, 4);
    stream = loader->m_pkIstr;
    stream->m_uiAbsoluteCurrentPos += stream->Read(&values->m_fX, 4);
    stream = loader->m_pkIstr;
    stream->m_uiAbsoluteCurrentPos += stream->Read(&values->m_fY, 4);
    stream = loader->m_pkIstr;
    stream->m_uiAbsoluteCurrentPos += stream->Read(&values->m_fZ, 4);
}

// @f4 0x141ba9790  gamebryo/corelibs/nimain/NiQuaternion.cpp:210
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
void __fastcall NiQuaternion_SaveBinary(NiQuaternion *quaternion, NiStream& stream)
{
    NiQuaternion_Snap(quaternion);
    NiBinaryStream *m_pkOstr = stream.m_pkOstr;
    m_pkOstr->m_uiAbsoluteCurrentPos += ((uint64_t (*)(NiBinaryStream *, const void *, uint32_t))((void **)m_pkOstr->vtbl)[0x30 / 8])(m_pkOstr, quaternion, 4u);
    m_pkOstr = stream.m_pkOstr;
    m_pkOstr->m_uiAbsoluteCurrentPos += ((uint64_t (*)(NiBinaryStream *, const void *, uint32_t))((void **)m_pkOstr->vtbl)[0x30 / 8])(m_pkOstr, &quaternion->m_fX, 4u);
    m_pkOstr = stream.m_pkOstr;
    m_pkOstr->m_uiAbsoluteCurrentPos += ((uint64_t (*)(NiBinaryStream *, const void *, uint32_t))((void **)m_pkOstr->vtbl)[0x30 / 8])(m_pkOstr, &quaternion->m_fY, 4u);
    m_pkOstr = stream.m_pkOstr;
    m_pkOstr->m_uiAbsoluteCurrentPos += ((uint64_t (*)(NiBinaryStream *, const void *, uint32_t))((void **)m_pkOstr->vtbl)[0x30 / 8])(m_pkOstr, &quaternion->m_fZ, 4u);
}
}   // namespace ns_NiQuaternion_SaveBinary
