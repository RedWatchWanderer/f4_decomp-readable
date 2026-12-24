// Functions of Scaleform/render/Render_CxForm in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x1421ad990
namespace ns_Scaleform_Render_Cxform_ctor {
// src: PC_PDB_2019 0x1421ad990 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

struct float_16B_32B
{
    float_16B_32B() : unk00((uint32_t)0x3f800000), unk04((uint32_t)0x3f800000), unk08((uint32_t)0x3f800000), unk0C((uint32_t)0x3f800000), unk10(0), unk14(0), unk18(0), unk1C(0) {}

    uint32_t unk00;   // 00
    uint32_t unk04;   // 04
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
    uint32_t unk10;   // 10
    uint32_t unk14;   // 14
    uint32_t unk18;   // 18
    uint32_t unk1C;   // 1C
};

namespace Scaleform {
namespace Render {
class Cxform
{
public:
    Cxform();

    float_16B_32B M;   // 00 float[16B][32B]
};
}
}


Scaleform::Render::Cxform::Cxform()
    : M()
{
}
}   // namespace ns_Scaleform_Render_Cxform_ctor

// @f4 0x1421ad9c0
namespace ns_Scaleform_Render_Cxform_operator_eq {
uint8_t Scaleform_Render_Cxform_operator_eq(float *argument1,float *argument2)
{
  if (((((*argument1 == *argument2) && (argument1[1] == argument2[1])) && (argument1[2] == argument2[2])) &&
      ((argument1[3] == argument2[3] && (argument1[4] == argument2[4])))) &&
     ((argument1[5] == argument2[5] && ((argument1[6] == argument2[6] && (argument1[7] == argument2[7])))))) {
    return 1;
  }
  return 0;
}
}   // namespace ns_Scaleform_Render_Cxform_operator_eq

// @f4 0x1421ada30
namespace ns_Scaleform_Render_Cxform_operator_ne {
namespace Scaleform
{
namespace Render
{

// Color transform: row 0 multiplies (r, g, b, a), row 1 is added afterwards.
class Cxform
{
public:
    bool operator==(const Cxform& c) const
    {
        return c.M[0][0] == M[0][0] && c.M[0][1] == M[0][1] && c.M[0][2] == M[0][2] && c.M[0][3] == M[0][3] &&
               c.M[1][0] == M[1][0] && c.M[1][1] == M[1][1] && c.M[1][2] == M[1][2] && c.M[1][3] == M[1][3];
    }

    bool operator!=(const Cxform& c) const;

    float M[2][4];
};

// True when any element differs.
// src: PC_PDB_2019 0x1421ada30
bool Cxform::operator!=(const Cxform& c) const
{
    return !(*this == c);
}

}
}
}   // namespace ns_Scaleform_Render_Cxform_operator_ne

// @f4 0x1421adab0
namespace ns_Scaleform_Render_Cxform_Append {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
namespace Render {
class Cxform
{
public:
    float M[2][4];
};
}
}

void Scaleform_Render_Cxform_Append(Scaleform::Render::Cxform* const object, const Scaleform::Render::Cxform& source)
{
    __m128 row0 = _mm_load_ps(object->M[0]);
    __m128 row1 = _mm_load_ps(object->M[1]);
    __m128 cScale = _mm_load_ps(source.M[0]);
    __m128 cAdd = _mm_load_ps(source.M[1]);

    row1 = _mm_mul_ps(row1, cScale);
    row0 = _mm_mul_ps(row0, cScale);
    _mm_store_ps(object->M[0], row0);
    cAdd = _mm_add_ps(cAdd, row1);
    _mm_store_ps(object->M[1], cAdd);
}
}   // namespace ns_Scaleform_Render_Cxform_Append

// @f4 0x1421adad0
namespace ns_Scaleform_Render_Cxform_Append_NonOpt {
namespace Scaleform
{
namespace Render
{

class Cxform
{
public:
    void Append_NonOpt(const Cxform& c);

    float M[2][4];
};

// src: PC_PDB_2019 0x1421adad0
void Cxform::Append_NonOpt(const Cxform& c)
{
    M[1][0] = c.M[0][0] * M[1][0] + c.M[1][0];

    float t1 = M[1][1];
    M[1][1] = t1 * c.M[0][1] + c.M[1][1];
    float t2 = M[1][2];
    M[1][2] = t2 * c.M[0][2] + c.M[1][2];
    float t3 = M[1][3];
    M[1][3] = t3 * c.M[0][3] + c.M[1][3];

    M[0][0] = c.M[0][0] * M[0][0];
    float t4 = M[0][2];
    M[0][1] = c.M[0][1] * M[0][1];
    float t5 = M[0][3];
    M[0][2] = t4 * c.M[0][2];
    M[0][3] = t5 * c.M[0][3];
}

}
}
}   // namespace ns_Scaleform_Render_Cxform_Append_NonOpt

// @f4 0x1421adb60
namespace ns_Scaleform_Render_Cxform_GetAsFloat2x4 {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    int m1c; // +0x1c
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
    int32_t m8; // +0x8
    unsigned int mc; // +0xc
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    int m1c; // +0x1c
};


int Scaleform_Render_Cxform_GetAsFloat2x4(Object* __restrict apArg1, Object2* __restrict apArg2)
{
    apArg2->m0 = apArg1->m0;
    apArg2->m4 = apArg1->m4;
    apArg2->m8 = apArg1->m8;
    apArg2->mc = apArg1->mc;
    apArg2->m10 = apArg1->m10;
    apArg2->m14 = apArg1->m14;
    apArg2->m18 = apArg1->m18;
    apArg2->m1c = apArg1->m1c;
    return (apArg1->m1c);
}
}   // namespace ns_Scaleform_Render_Cxform_GetAsFloat2x4

// @f4 0x1421adb90
namespace ns_Scaleform_Render_Cxform_GetAsFloat2x4Aligned {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
namespace Render {

class Cxform
{
public:
    float M[2][4];
    void GetAsFloat2x4Aligned(float (*rows)[4]) const;
};

}
}

void Scaleform::Render::Cxform::GetAsFloat2x4Aligned(float (*rows)[4]) const
{
    __m128 row0 = _mm_load_ps(M[0]);
    __m128 row1 = _mm_load_ps(M[1]);
    _mm_store_ps(rows[0], row0);
    _mm_store_ps(rows[1], row1);
}
}   // namespace ns_Scaleform_Render_Cxform_GetAsFloat2x4Aligned

// @f4 0x1421adba0
namespace ns_Scaleform_Render_Cxform_GetAsFloat2x4Aligned_NonOpt {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    int m1c; // +0x1c
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
    int32_t m8; // +0x8
    unsigned int mc; // +0xc
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    int m1c; // +0x1c
};


int Scaleform_Render_Cxform_GetAsFloat2x4Aligned_NonOpt(Object* __restrict apArg1, Object2* __restrict apArg2)
{
    apArg2->m0 = apArg1->m0;
    apArg2->m4 = apArg1->m4;
    apArg2->m8 = apArg1->m8;
    apArg2->mc = apArg1->mc;
    apArg2->m10 = apArg1->m10;
    apArg2->m14 = apArg1->m14;
    apArg2->m18 = apArg1->m18;
    apArg2->m1c = apArg1->m1c;
    return (apArg1->m1c);
}
}   // namespace ns_Scaleform_Render_Cxform_GetAsFloat2x4Aligned_NonOpt

// @f4 0x1421adbd0
namespace ns_Scaleform_Render_Cxform_IsIdentity {
extern float real_3f800000;

uint8_t Scaleform_Render_Cxform_IsIdentity(float *argument1)
{
  if (((((*argument1 == real_3f800000) && (argument1[1] == real_3f800000)) &&
       (argument1[2] == real_3f800000)) && ((argument1[3] == real_3f800000 && (argument1[4] == 0.0)))) &&
     ((argument1[5] == 0.0 && ((argument1[6] == 0.0 && (argument1[7] == 0.0)))))) {
    return 1;
  }
  return 0;
}
}   // namespace ns_Scaleform_Render_Cxform_IsIdentity

// @f4 0x1421adc40
namespace ns_Scaleform_Render_Cxform_Normalize {
extern __m128 tffinv;

void Scaleform_Render_Cxform_Normalize(uint8_t* object)
{
    __m128* field = (__m128*)(object + 0x10);
    *field = _mm_mul_ps(*field, tffinv);
}
}   // namespace ns_Scaleform_Render_Cxform_Normalize

// @f4 0x1421adc50
namespace ns_Scaleform_Render_Cxform_Normalize_NonOpt {
extern float real_3b808081;

struct Vector4
{
    float unk00;
    float unk04;
    float unk08;
    float unk0c;
    float x;
    float y;
    float z;
    float w;
};

void Scaleform_Render_Cxform_Normalize_NonOpt(Vector4* vector)
{
    __m128 scale = _mm_load_ss(&real_3b808081);
    __m128 x = _mm_load_ss(&vector->x);
    __m128 z = _mm_load_ss(&vector->z);
    x = _mm_mul_ss(x, scale);
    z = _mm_mul_ss(z, scale);
    _mm_store_ss(&vector->x, x);
    __m128 y = _mm_load_ss(&vector->y);
    _mm_store_ss(&vector->z, z);
    y = _mm_mul_ss(y, scale);
    _mm_store_ss(&vector->y, y);
    __m128 w = _mm_load_ss(&vector->w);
    w = _mm_mul_ss(w, scale);
    _mm_store_ss(&vector->w, w);
}
}   // namespace ns_Scaleform_Render_Cxform_Normalize_NonOpt

// @f4 0x1421adca0
namespace ns_Scaleform_Render_Cxform_Prepend {
namespace SIMD
{
typedef __m128 Vector4f;

static inline Vector4f LoadAligned(const float* p)
{
    return _mm_load_ps(p);
}

static inline void StoreAligned(float* p, Vector4f v)
{
    _mm_store_ps(p, v);
}

static inline Vector4f Multiply(Vector4f r0, Vector4f r1)
{
    return _mm_mul_ps(r0, r1);
}

static inline Vector4f Add(Vector4f r0, Vector4f r1)
{
    return _mm_add_ps(r0, r1);
}

static inline Vector4f MultiplyAdd(Vector4f r0, Vector4f r1, Vector4f r2)
{
    return Add(Multiply(r0, r1), r2);
}
}

struct Cxform
{
    __declspec(align(16)) float M[2][4];
};

void Scaleform_Render_Cxform_Prepend(Cxform* thisForm, const Cxform* other)
{
    using namespace SIMD;
    Vector4f c0 = LoadAligned(other->M[0]);
    Vector4f m0 = LoadAligned(thisForm->M[0]);
    Vector4f c1 = LoadAligned(other->M[1]);
    Vector4f m1 = LoadAligned(thisForm->M[1]);

    Vector4f m0result = Multiply(m0, c0);
    Vector4f m1result = MultiplyAdd(m0, c1, m1);

    StoreAligned(thisForm->M[0], m0result);
    StoreAligned(thisForm->M[1], m1result);
}
}   // namespace ns_Scaleform_Render_Cxform_Prepend

// @f4 0x1421adcc0
namespace ns_Scaleform_Render_Cxform_Prepend_NonOpt {
namespace Scaleform { namespace Render {

class Cxform
{
public:
    void Prepend_NonOpt(const Cxform& c);

    float M[2][4];
};

// src: PC_PDB_2019 0x1421adcc0
void Cxform::Prepend_NonOpt(const Cxform& c)
{
    M[1][0] += M[0][0] * c.M[1][0];
    M[1][1] += M[0][1] * c.M[1][1];
    M[1][2] += M[0][2] * c.M[1][2];
    M[1][3] += M[0][3] * c.M[1][3];

    M[0][0] *= c.M[0][0];
    M[0][1] *= c.M[0][1];
    M[0][2] *= c.M[0][2];
    M[0][3] *= c.M[0][3];
}

}}
}   // namespace ns_Scaleform_Render_Cxform_Prepend_NonOpt

// @f4 0x1421add50
namespace ns_Scaleform_Render_Cxform_SetIdentity {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform
{
namespace Render
{
class Cxform
{
public:
    float M[2][4];
};
}
}

void Scaleform_Render_Cxform_SetIdentity(Scaleform::Render::Cxform* const object)
{
    object->M[0][0] = 1;
    object->M[0][1] = 1;
    object->M[0][2] = 1;
    object->M[0][3] = 1;
    object->M[1][0] = 0;
    object->M[1][1] = 0;
    object->M[1][2] = 0;
    object->M[1][3] = 0;
}
}   // namespace ns_Scaleform_Render_Cxform_SetIdentity

// @f4 0x1421add80
namespace ns_Scaleform_Render_Cxform_SetToAppend {
struct Matrix4
{
    __m128 row0;
    __m128 row1;
};

void Scaleform_Render_Cxform_SetToAppend(Matrix4* result, const Matrix4* a, const Matrix4* b)
{
    __m128 xmm2 = a->row1;
    __m128 xmm0 = a->row0;
    __m128 xmm3 = b->row1;
    xmm2 = _mm_mul_ps(xmm2, b->row0);
    xmm0 = _mm_mul_ps(xmm0, b->row0);
    result->row0 = xmm0;
    xmm3 = _mm_add_ps(xmm3, xmm2);
    result->row1 = xmm3;
}
}   // namespace ns_Scaleform_Render_Cxform_SetToAppend

// @f4 0x1421adda0
namespace ns_Scaleform_Render_Cxform_SetToAppend_NonOpt {
void Scaleform_Render_Cxform_SetToAppend_NonOpt(float *argument1,float *argument2,float *argument3)
{
  argument1[4] = argument2[4] * *argument3 + argument3[4];
  argument1[5] = argument2[5] * argument3[1] + argument3[5];
  argument1[6] = argument2[6] * argument3[2] + argument3[6];
  argument1[7] = argument2[7] * argument3[3] + argument3[7];
  *argument1 = *argument2 * *argument3;
  argument1[1] = argument2[1] * argument3[1];
  argument1[2] = argument2[2] * argument3[2];
  argument1[3] = argument2[3] * argument3[3];
  return;
}
}   // namespace ns_Scaleform_Render_Cxform_SetToAppend_NonOpt

// @f4 0x1421ade40
namespace ns_Scaleform_Render_Cxform_Transform {
namespace Scaleform
{

typedef unsigned char UByte;
typedef unsigned int  UInt32;

namespace Alg
{
    template<typename T>
    inline T Min(T a, T b)
    {
        return (a < b) ? a : b;
    }

    template<typename T>
    inline T Max(T a, T b)
    {
        return (a > b) ? a : b;
    }

    template<typename T>
    inline T Clamp(T v, T minVal, T maxVal)
    {
        return Max(minVal, Min(v, maxVal));
    }
}

namespace Render
{

// 32-bit color, stored as blue, green, red, alpha bytes.
class Color
{
public:
    Color(const Color& c) { Raw = c.Raw; }

    Color(UByte r, UByte g, UByte b, UByte a)
    {
        Channels.Red = r;
        Channels.Green = g;
        Channels.Blue = b;
        Channels.Alpha = a;
    }

    UByte GetRed() const { return Channels.Red; }
    UByte GetGreen() const { return Channels.Green; }
    UByte GetBlue() const { return Channels.Blue; }
    UByte GetAlpha() const { return Channels.Alpha; }

    struct ChannelBytes
    {
        UByte Blue;
        UByte Green;
        UByte Red;
        UByte Alpha;
    };

    union
    {
        UInt32       Raw;
        ChannelBytes Channels;
    };
};

// Color transform: row 0 multiplies (r, g, b, a), row 1 is added afterwards (in 0..1 units).
class Cxform
{
public:
    Color Transform(const Color in) const;

    float M[2][4];
};

// Applies this transform to a color, clamping each channel to 0..255.
// src: PC_PDB_2019 0x1421ade40
Color Cxform::Transform(const Color in) const
{
    return Color((UByte)Alg::Clamp(in.GetRed() * M[0][0] + M[1][0] * 255.0f, 0.0f, 255.0f),
                 (UByte)Alg::Clamp(in.GetGreen() * M[0][1] + M[1][1] * 255.0f, 0.0f, 255.0f),
                 (UByte)Alg::Clamp(in.GetBlue() * M[0][2] + M[1][2] * 255.0f, 0.0f, 255.0f),
                 (UByte)Alg::Clamp(in.GetAlpha() * M[0][3] + M[1][3] * 255.0f, 0.0f, 255.0f));
}

}
}
}   // namespace ns_Scaleform_Render_Cxform_Transform
