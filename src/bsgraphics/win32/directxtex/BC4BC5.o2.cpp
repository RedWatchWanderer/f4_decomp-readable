// Functions of bsgraphics/win32/directxtex/BC4BC5 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <string.h>
#include <float.h>

// @f4 0x141d59430
namespace ns_DirectX_D3DXDecodeBC4U {
// src: DirectXTex (BC4BC5.cpp), the public BC4 block decoder D3DXDecodeBC4U: for each of the 16 texels it
// reads the 3-bit palette index and expands the red value into (r, 0, 0, 1).

namespace DirectX
{
    typedef __m128 XMVECTOR;

    inline XMVECTOR XMVectorSet(float x, float y, float z, float w)
    {
        return _mm_set_ps(w, z, y, x);
    }

    struct BC4_UNORM
    {
        size_t GetIndex(size_t uOffset) const
        {
            return (size_t)((data >> (3 * uOffset + 16)) & 0x07);
        }

        union
        {
            struct
            {
                uint8_t red_0;
                uint8_t red_1;
                uint8_t indices[6];
            };
            uint64_t data;
        };
    };

    void D3DXDecodeBC4U(XMVECTOR* pColor, const uint8_t* pBC);
}

using namespace DirectX;

static const size_t NUM_PIXELS_PER_BLOCK = 16;

float DirectX_BC4_UNORM_DecodeFromIndex(const BC4_UNORM* block, size_t uOffset);   // BC4_UNORM::R (palette value for an index)

void DirectX::D3DXDecodeBC4U(XMVECTOR* pColor, const uint8_t* pBC)
{
    const BC4_UNORM* pBlock4 = reinterpret_cast<const BC4_UNORM*>(pBC);

    for (size_t i = 0; i < NUM_PIXELS_PER_BLOCK; ++i)
    {
        pColor[i] = XMVectorSet(DirectX_BC4_UNORM_DecodeFromIndex(pBlock4, pBlock4->GetIndex(i)), 0, 0, 1.0f);
    }
}
}   // namespace ns_DirectX_D3DXDecodeBC4U

// @f4 0x141d594a0
namespace ns_DirectX_D3DXDecodeBC4S {
// src: DirectXTex (BC4BC5.cpp), the public signed BC4 block decoder D3DXDecodeBC4S: for each of the 16 texels it
// reads the 3-bit palette index and expands the signed red value into (r, 0, 0, 1).

namespace DirectX
{
    typedef __m128 XMVECTOR;

    inline XMVECTOR XMVectorSet(float x, float y, float z, float w)
    {
        return _mm_set_ps(w, z, y, x);
    }

    struct BC4_SNORM
    {
        size_t GetIndex(size_t uOffset) const
        {
            return (size_t)((data >> (3 * uOffset + 16)) & 0x07);
        }

        union
        {
            struct
            {
                int8_t red_0;
                int8_t red_1;
                uint8_t indices[6];
            };
            uint64_t data;
        };
    };

    void D3DXDecodeBC4S(XMVECTOR* pColor, const uint8_t* pBC);
}

using namespace DirectX;

static const size_t NUM_PIXELS_PER_BLOCK = 16;

float DirectX_BC4_SNORM_DecodeFromIndex(const BC4_SNORM* block, size_t uOffset);   // BC4_SNORM::R (palette value for an index)

void DirectX::D3DXDecodeBC4S(XMVECTOR* pColor, const uint8_t* pBC)
{
    const BC4_SNORM* pBlock4 = reinterpret_cast<const BC4_SNORM*>(pBC);

    for (size_t i = 0; i < NUM_PIXELS_PER_BLOCK; ++i)
    {
        pColor[i] = XMVectorSet(DirectX_BC4_SNORM_DecodeFromIndex(pBlock4, pBlock4->GetIndex(i)), 0, 0, 1.0f);
    }
}
}   // namespace ns_DirectX_D3DXDecodeBC4S

// @f4 0x141d595c0
namespace ns_DirectX_D3DXDecodeBC5S {
struct Vec4
{
    __m128 v;
};

struct Packed
{
    uint64_t a;   // 0x00
    uint64_t b;   // 0x08
};

float DirectX_BC4_SNORM_DecodeFromIndex(Packed* self, uint32_t bits) throw();

void DirectX_D3DXDecodeBC5S(Vec4* out, Packed* p)
{
    for (uint64_t shift = 16; shift < 64; shift += 3)
    {
        out->v = _mm_set_ps(1.0f, 0.0f, (DirectX_BC4_SNORM_DecodeFromIndex((Packed*)&p->b, (uint32_t)(p->b >> shift) & 7)), (DirectX_BC4_SNORM_DecodeFromIndex(p, (uint32_t)(p->a >> shift) & 7)));
        ++out;
    }
}
}   // namespace ns_DirectX_D3DXDecodeBC5S

// @f4 0x141d59670
namespace ns_DirectX_D3DXEncodeBC4U {
// src: DirectXTex (BC4BC5.cpp), the public BC4 block encoder D3DXEncodeBC4U: takes the red channel of 16
// texels, finds the BC4 end points, then picks the closest palette index per texel.

namespace DirectX
{
    typedef __m128 XMVECTOR;

    __declspec(align(16)) struct XMFLOAT4A
    {
        float x;
        float y;
        float z;
        float w;
    };

    inline void XMStoreFloat4A(XMFLOAT4A* destination, XMVECTOR v)
    {
        _mm_store_ps(&destination->x, v);
    }

    struct BC4_UNORM
    {
        uint8_t red_0;
        uint8_t red_1;
        uint8_t indices[6];
    };

    void D3DXEncodeBC4U(uint8_t* pBC, const XMVECTOR* pColor, uint32_t flags);
}

using namespace DirectX;

static const size_t NUM_PIXELS_PER_BLOCK = 16;

void DirectX_FindEndPointsBC4U(const float theTexelsU[], uint8_t& endpointU_0, uint8_t& endpointU_1);   // FindEndPointsBC4U
void DirectX_FindClosestUNORM(BC4_UNORM* pBC, const float theTexelsU[]);                              // FindClosestUNORM

void DirectX::D3DXEncodeBC4U(uint8_t* pBC, const XMVECTOR* pColor, uint32_t flags)
{
    memset(pBC, 0, sizeof(BC4_UNORM));
    BC4_UNORM* pBC4 = reinterpret_cast<BC4_UNORM*>(pBC);
    float theTexelsU[NUM_PIXELS_PER_BLOCK];

    for (size_t i = 0; i < NUM_PIXELS_PER_BLOCK; ++i)
    {
        XMFLOAT4A clr;
        XMStoreFloat4A(&clr, pColor[i]);
        theTexelsU[i] = clr.x;
    }

    DirectX_FindEndPointsBC4U(theTexelsU, pBC4->red_0, pBC4->red_1);
    DirectX_FindClosestUNORM(pBC4, theTexelsU);
}
}   // namespace ns_DirectX_D3DXEncodeBC4U

// @f4 0x141d596c0
namespace ns_DirectX_D3DXEncodeBC4S {
// src: DirectXTex (BC4BC5.cpp), the public signed BC4 block encoder D3DXEncodeBC4S: takes the red channel
// of 16 texels, finds the BC4 end points, then picks the closest palette index per texel.

namespace DirectX
{
    typedef __m128 XMVECTOR;

    __declspec(align(16)) struct XMFLOAT4A
    {
        float x;
        float y;
        float z;
        float w;
    };

    inline void XMStoreFloat4A(XMFLOAT4A* destination, XMVECTOR v)
    {
        _mm_store_ps(&destination->x, v);
    }

    struct BC4_UNORM
    {
        uint8_t red_0;
        uint8_t red_1;
        uint8_t indices[6];
    };

    struct BC4_SNORM
    {
        int8_t red_0;
        int8_t red_1;
        uint8_t indices[6];
    };

    void D3DXEncodeBC4S(uint8_t* pBC, const XMVECTOR* pColor, uint32_t flags);
}

using namespace DirectX;

static const size_t NUM_PIXELS_PER_BLOCK = 16;

void DirectX_FindEndPointsBC4S(const float theTexelsU[], int8_t& endpointU_0, int8_t& endpointU_1);   // FindEndPointsBC4S
void DirectX_FindClosestSNORM(BC4_SNORM* pBC, const float theTexelsU[]);                            // FindClosestSNORM

void DirectX::D3DXEncodeBC4S(uint8_t* pBC, const XMVECTOR* pColor, uint32_t flags)
{
    memset(pBC, 0, sizeof(BC4_UNORM));
    BC4_SNORM* pBC4 = reinterpret_cast<BC4_SNORM*>(pBC);
    float theTexelsU[NUM_PIXELS_PER_BLOCK];

    for (size_t i = 0; i < NUM_PIXELS_PER_BLOCK; ++i)
    {
        XMFLOAT4A clr;
        XMStoreFloat4A(&clr, pColor[i]);
        theTexelsU[i] = clr.x;
    }

    DirectX_FindEndPointsBC4S(theTexelsU, pBC4->red_0, pBC4->red_1);
    DirectX_FindClosestSNORM(pBC4, theTexelsU);
}
}   // namespace ns_DirectX_D3DXEncodeBC4S

// @f4 0x141d59710
namespace ns_DirectX_D3DXEncodeBC5U {
// src: DirectXTex (BC4BC5.cpp), the public BC5 block encoder D3DXEncodeBC5U: splits 16 texels into their
// red and green channels, finds BC4 end points per channel, then picks the closest palette index per texel.

namespace DirectX
{
    typedef __m128 XMVECTOR;

    __declspec(align(16)) struct XMFLOAT4A
    {
        float x;
        float y;
        float z;
        float w;
    };

    inline void XMStoreFloat4A(XMFLOAT4A* destination, XMVECTOR v)
    {
        _mm_store_ps(&destination->x, v);
    }

    struct BC4_UNORM
    {
        uint8_t red_0;
        uint8_t red_1;
        uint8_t indices[6];
    };

    void D3DXEncodeBC5U(uint8_t* pBC, const XMVECTOR* pColor, uint32_t flags);
}

using namespace DirectX;

static const size_t NUM_PIXELS_PER_BLOCK = 16;

void DirectX_FindEndPointsBC4U(const float theTexelsU[], uint8_t& endpointU_0, uint8_t& endpointU_1);   // FindEndPointsBC4U
void DirectX_FindClosestUNORM(BC4_UNORM* pBC, const float theTexelsU[]);                              // FindClosestUNORM

void DirectX::D3DXEncodeBC5U(uint8_t* pBC, const XMVECTOR* pColor, uint32_t flags)
{
    memset(pBC, 0, sizeof(BC4_UNORM) * 2);
    BC4_UNORM* pBCR = reinterpret_cast<BC4_UNORM*>(pBC);
    BC4_UNORM* pBCG = reinterpret_cast<BC4_UNORM*>(pBC + sizeof(BC4_UNORM));
    float theTexelsU[NUM_PIXELS_PER_BLOCK];
    float theTexelsV[NUM_PIXELS_PER_BLOCK];

    for (size_t i = 0; i < NUM_PIXELS_PER_BLOCK; ++i)
    {
        XMFLOAT4A clr;
        XMStoreFloat4A(&clr, pColor[i]);
        theTexelsU[i] = clr.x;
        theTexelsV[i] = clr.y;
    }

    DirectX_FindEndPointsBC4U(theTexelsU, pBCR->red_0, pBCR->red_1);
    DirectX_FindEndPointsBC4U(theTexelsV, pBCG->red_0, pBCG->red_1);

    DirectX_FindClosestUNORM(pBCR, theTexelsU);
    DirectX_FindClosestUNORM(pBCG, theTexelsV);
}
}   // namespace ns_DirectX_D3DXEncodeBC5U

// @f4 0x141d597b0
namespace ns_DirectX_D3DXEncodeBC5S {
// src: DirectXTex (BC4BC5.cpp), the public signed BC5 block encoder D3DXEncodeBC5S: splits 16 texels into their
// red and green channels, finds BC4 end points per channel, then picks the closest palette index per texel.

namespace DirectX
{
    typedef __m128 XMVECTOR;

    __declspec(align(16)) struct XMFLOAT4A
    {
        float x;
        float y;
        float z;
        float w;
    };

    inline void XMStoreFloat4A(XMFLOAT4A* destination, XMVECTOR v)
    {
        _mm_store_ps(&destination->x, v);
    }

    struct BC4_UNORM
    {
        uint8_t red_0;
        uint8_t red_1;
        uint8_t indices[6];
    };

    struct BC4_SNORM
    {
        int8_t red_0;
        int8_t red_1;
        uint8_t indices[6];
    };

    void D3DXEncodeBC5S(uint8_t* pBC, const XMVECTOR* pColor, uint32_t flags);
}

using namespace DirectX;

static const size_t NUM_PIXELS_PER_BLOCK = 16;

void DirectX_FindEndPointsBC4S(const float theTexelsU[], int8_t& endpointU_0, int8_t& endpointU_1);   // FindEndPointsBC4S
void DirectX_FindClosestSNORM(BC4_SNORM* pBC, const float theTexelsU[]);                            // FindClosestSNORM

void DirectX::D3DXEncodeBC5S(uint8_t* pBC, const XMVECTOR* pColor, uint32_t flags)
{
    memset(pBC, 0, sizeof(BC4_UNORM) * 2);
    BC4_SNORM* pBCR = reinterpret_cast<BC4_SNORM*>(pBC);
    BC4_SNORM* pBCG = reinterpret_cast<BC4_SNORM*>(pBC + sizeof(BC4_UNORM));
    float theTexelsU[NUM_PIXELS_PER_BLOCK];
    float theTexelsV[NUM_PIXELS_PER_BLOCK];

    for (size_t i = 0; i < NUM_PIXELS_PER_BLOCK; ++i)
    {
        XMFLOAT4A clr;
        XMStoreFloat4A(&clr, pColor[i]);
        theTexelsU[i] = clr.x;
        theTexelsV[i] = clr.y;
    }

    DirectX_FindEndPointsBC4S(theTexelsU, pBCR->red_0, pBCR->red_1);
    DirectX_FindEndPointsBC4S(theTexelsV, pBCG->red_0, pBCG->red_1);

    DirectX_FindClosestSNORM(pBCR, theTexelsU);
    DirectX_FindClosestSNORM(pBCG, theTexelsV);
}
}   // namespace ns_DirectX_D3DXEncodeBC5S

// @f4 0x141d59850
namespace ns_DirectX_FloatToSNorm {
extern const float real_3f800000;  // upper bound
extern const float real_bf800000;  // lower bound
extern const float real_42fe0000;  // scale
extern const float real_3f000000;  // rounding for positive values
extern const float real_bf000000;  // rounding for negative values

// Packs a normalised float into a signed byte: NaN becomes 0, the value is clamped, scaled and rounded.
void DirectX_FloatToSNorm(float value, int8_t* packed)
{
    if (_isnan(value))
        value = 0.0f;
    else if (value > real_3f800000)
        value = real_3f800000;
    else if (!(value >= real_bf800000))
        value = real_bf800000;
    value *= real_42fe0000;
    if (value >= 0.0f)
        value += real_3f000000;
    else
        value += real_bf000000;
    *packed = static_cast<int8_t>(value);
}
}   // namespace ns_DirectX_FloatToSNorm
