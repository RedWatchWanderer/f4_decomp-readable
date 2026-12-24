// Functions of bsgraphics/win32/directxtex/DirectXTexConvert in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include "MemoryManager.h"
#include <windows.h>
#include <memory>
#include <dxgiformat.h>

// @f4 0x141d46000
namespace ns_DirectX_PackedVector_XMLoadUByte2 {
struct Color
{
    uint8_t red;
    uint8_t green;
};

__m128 DirectX_PackedVector_XMLoadUByte2(const Color* color)
{
    __m128 result;
    result.m128_f32[0] = (float)color->red;
    result.m128_f32[1] = (float)color->green;
    result.m128_f32[2] = 0.0f;
    result.m128_f32[3] = 0.0f;
    return result;
}
}   // namespace ns_DirectX_PackedVector_XMLoadUByte2

// @f4 0x141d46070
namespace ns_DirectX_PackedVector_XMLoadUByteN2 {
// The floating point view of a four-byte colour.  src: reasoned name
union ColorVector
{
    struct
    {
        float x;  // 0x00
        float y;  // 0x04
        float z;  // 0x08
        float w;  // 0x0c
    } f;
    __m128 v;
};

// Converts a colour byte to the 0..1 range.  src: reasoned name
extern "C" float real_3b808081;

// Converts the first two colour bytes to floats and clears the other two
// components.  src: reasoned name
__m128 DirectX_PackedVector_XMLoadUByteN2(const uint8_t* bytes)
{
    ColorVector result;
    result.f.z = 0.0f;
    result.f.w = 0.0f;
    result.f.x = bytes[0] * real_3b808081;
    result.f.y = bytes[1] * real_3b808081;
    return result.v;
}
}   // namespace ns_DirectX_PackedVector_XMLoadUByteN2

// @f4 0x141d463e0
namespace ns_DirectX_PackedVector_XMStoreFloat3PK {
namespace DirectX
{
typedef __m128 XMVECTOR;
typedef const XMVECTOR& FXMVECTOR;

__declspec(align(16)) struct XMFLOAT3A
{
    float x;
    float y;
    float z;
};

inline void XMStoreFloat3A(XMFLOAT3A* pDestination, FXMVECTOR V)
{
    XMVECTOR T = _mm_shuffle_ps(V, V, _MM_SHUFFLE(2, 2, 2, 2));
    _mm_storel_epi64(reinterpret_cast<__m128i*>(pDestination), _mm_castps_si128(V));
    _mm_store_ss(&pDestination->z, T);
}

template <class T>
inline T XMMax(T a, T b)
{
    return (a > b) ? a : b;
}

namespace PackedVector
{
struct XMFLOAT3PK
{
    union
    {
        struct
        {
            uint32_t xm : 6;
            uint32_t xe : 5;
            uint32_t ym : 6;
            uint32_t ye : 5;
            uint32_t zm : 5;
            uint32_t ze : 5;
        };
        uint32_t v;
    };
};

void XMStoreFloat3PK(XMFLOAT3PK* pDestination, FXMVECTOR V);

// src: PC_PDB_2019 0x141d463e0
void XMStoreFloat3PK(XMFLOAT3PK* pDestination, FXMVECTOR V)
{
    __declspec(align(16)) uint32_t IValue[4];
    XMStoreFloat3A(reinterpret_cast<XMFLOAT3A*>(&IValue), V);

    uint32_t Result[3];

    // X & Y Channels (5-bit exponent, 6-bit mantissa)
    for (uint32_t j = 0; j < 2; ++j)
    {
        uint32_t Sign = IValue[j] & 0x80000000;
        uint32_t I = IValue[j] & 0x7FFFFFFF;

        if ((I & 0x7F800000) == 0x7F800000)
        {
            // INF or NAN
            Result[j] = 0x7c0;
            if ((I & 0x7FFFFF) != 0)
            {
                Result[j] = 0x7c0 | (((I >> 17) | (I > 11) | (I >> 6) | (I)) & 0x3f);
            }
            else if (Sign)
            {
                // -INF is clamped to 0 since 3PK is positive only
                Result[j] = 0;
            }
        }
        else if (Sign)
        {
            // 3PK is positive only, so clamp to zero
            Result[j] = 0;
        }
        else if (I > 0x477E0000U)
        {
            // The number is too large to be represented as a float11, set to max
            Result[j] = 0x7BF;
        }
        else
        {
            if (I < 0x38800000U)
            {
                // Too small for a normalized float11: convert it to a denormalized value
                uint32_t Shift = 113U - (I >> 23U);
                I = (0x800000U | (I & 0x7FFFFFU)) >> Shift;
            }
            else
            {
                // Rebias the exponent to represent the value as a normalized float11
                I += 0xC8000000U;
            }

            Result[j] = ((I + 0xFFFFU + ((I >> 17U) & 1U)) >> 17U) & 0x7ff;
        }
    }

    // Z Channel (5-bit exponent, 5-bit mantissa)
    uint32_t Sign = IValue[2] & 0x80000000;
    uint32_t I = IValue[2] & 0x7FFFFFFF;

    if ((I & 0x7F800000) == 0x7F800000)
    {
        // INF or NAN
        Result[2] = 0x3e0;
        if (I & 0x7FFFFF)
        {
            Result[2] = 0x3e0 | (((I >> 18) | (I > 13) | (I >> 3) | (I)) & 0x1f);
        }
        else if (Sign)
        {
            // -INF is clamped to 0 since 3PK is positive only
            Result[2] = 0;
        }
    }
    else if (Sign)
    {
        // 3PK is positive only, so clamp to zero
        Result[2] = 0;
    }
    else if (I > 0x477C0000U)
    {
        // The number is too large to be represented as a float10, set to max
        Result[2] = 0x3df;
    }
    else
    {
        if (I < 0x38800000U)
        {
            // Too small for a normalized float10: convert it to a denormalized value
            uint32_t Shift = 113U - (I >> 23U);
            I = (0x800000U | (I & 0x7FFFFFU)) >> Shift;
        }
        else
        {
            // Rebias the exponent to represent the value as a normalized float10
            I += 0xC8000000U;
        }

        Result[2] = ((I + 0x1FFFFU + ((I >> 18U) & 1U)) >> 18U) & 0x3ff;
    }

    // Pack Result into memory
    pDestination->v = (Result[0] & 0x7ff) | ((Result[1] & 0x7ff) << 11) | ((Result[2] & 0x3ff) << 22);
}
}
}
}   // namespace ns_DirectX_PackedVector_XMStoreFloat3PK

// @f4 0x141d465b0
namespace ns_DirectX_PackedVector_XMStoreFloat3SE {
namespace DirectX
{
typedef __m128 XMVECTOR;
typedef const XMVECTOR& FXMVECTOR;

__declspec(align(16)) struct XMFLOAT3A
{
    float x;
    float y;
    float z;
};

inline void XMStoreFloat3A(XMFLOAT3A* pDestination, FXMVECTOR V)
{
    XMVECTOR T = _mm_shuffle_ps(V, V, _MM_SHUFFLE(2, 2, 2, 2));
    _mm_storel_epi64(reinterpret_cast<__m128i*>(pDestination), _mm_castps_si128(V));
    _mm_store_ss(&pDestination->z, T);
}

template <class T>
inline T XMMax(T a, T b)
{
    return (a > b) ? a : b;
}

namespace PackedVector
{
struct XMFLOAT3SE
{
    union
    {
        struct
        {
            uint32_t xm : 9;
            uint32_t ym : 9;
            uint32_t zm : 9;
            uint32_t e : 5;
        };
        uint32_t v;
    };
};

void XMStoreFloat3SE(XMFLOAT3SE* pDestination, FXMVECTOR V);

// src: PC_PDB_2019 0x141d465b0
void XMStoreFloat3SE(XMFLOAT3SE* pDestination, FXMVECTOR V)
{
    __declspec(align(16)) uint32_t IValue[4];
    XMStoreFloat3A(reinterpret_cast<XMFLOAT3A*>(&IValue), V);

    uint32_t Frac[3];
    uint32_t Exp[3];

    for (uint32_t j = 0; j < 3; ++j)
    {
        uint32_t Sign = IValue[j] & 0x80000000;
        uint32_t I = IValue[j] & 0x7FFFFFFF;

        if ((I & 0x7F800000) == 0x7F800000)
        {
            Exp[j] = 0x1f;
            if ((I & 0x7FFFFF) != 0)
            {
                Frac[j] = ((I >> 14) | (I > 5) | (I)) & 0x1ff;
            }
            else if (Sign)
            {
                Exp[j] = Frac[j] = 0;
            }
        }
        else if (Sign)
        {
            Exp[j] = Frac[j] = 0;
        }
        else if (I > 0x477FC000U)
        {
            Exp[j] = 0x1e;
            Frac[j] = 0x1ff;
        }
        else
        {
            if (I < 0x38800000U)
            {
                uint32_t Shift = 113U - (I >> 23U);
                I = (0x800000U | (I & 0x7FFFFFU)) >> Shift;
            }
            else
            {
                I += 0xC8000000U;
            }

            uint32_t T = ((I + 0x1FFFU + ((I >> 14U) & 1U)) >> 14U) & 0x3fff;

            Exp[j] = (T & 0x3E00) >> 9;
            Frac[j] = T & 0x1ff;
        }
    }

    uint32_t T = XMMax(Exp[0], XMMax(Exp[1], Exp[2]));

    Frac[0] = Frac[0] >> (T - Exp[0]);
    Frac[1] = Frac[1] >> (T - Exp[1]);
    Frac[2] = Frac[2] >> (T - Exp[2]);

    pDestination->xm = Frac[0];
    pDestination->ym = Frac[1];
    pDestination->zm = Frac[2];
    pDestination->e = T;
}
}
}
}   // namespace ns_DirectX_PackedVector_XMStoreFloat3SE

// @f4 0x141d46740
namespace ns_DirectX_PackedVector_XMStoreHalf4 {
// src: PC_PDB_2019 0x141d46740
// src: DirectXMath mar2013 DirectXPackedVector.inl

namespace DirectX
{

typedef __m128 XMVECTOR;
typedef const XMVECTOR& FXMVECTOR;

__declspec(align(16)) struct XMFLOAT4A
{
    float x;
    float y;
    float z;
    float w;
};

namespace PackedVector
{

struct XMHALF4
{
    uint16_t x;
    uint16_t y;
    uint16_t z;
    uint16_t w;
};

uint16_t XMConvertFloatToHalf(float Value);

void XMStoreHalf4(XMHALF4* pDestination, FXMVECTOR V)
{
    XMFLOAT4A t;
    _mm_store_ps(&t.x, V);

    pDestination->x = XMConvertFloatToHalf(t.x);
    pDestination->y = XMConvertFloatToHalf(t.y);
    pDestination->z = XMConvertFloatToHalf(t.z);
    pDestination->w = XMConvertFloatToHalf(t.w);
}

}

}
}   // namespace ns_DirectX_PackedVector_XMStoreHalf4

// @f4 0x141d46d30
namespace ns_std_unique_ptr_m128_aligned_deleter_Delete {
extern "C" void MemoryManager_UpdateInitState(void* self, void* arg);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

extern "C" void std_unique_ptr_m128_aligned_deleter_Delete(void** self)
{
    void* ptr = *self;
    if (ptr != nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, true);
    }
}
}   // namespace ns_std_unique_ptr_m128_aligned_deleter_Delete
