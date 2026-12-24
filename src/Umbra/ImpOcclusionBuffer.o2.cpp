// Functions of Umbra/ImpOcclusionBuffer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <xmmintrin.h>
#include <float.h>
#include <new>
#include <stdint.h>
#include <emmintrin.h>
#include <math.h>
#include <cmath>
#include <cstdint>
#include "NiPoint3.h"
#include <stddef.h>
#include <intrin.h>

// @f4 0x1428a8d70
namespace ns_Umbra_ImpOcclusionBuffer_operator_assign {
struct RenderStateBlock
{
    RenderStateBlock& operator=(const RenderStateBlock& other);

    unsigned char m_data[0x590];
};

namespace Umbra
{
class ImpOcclusionBuffer
{
 public:
    ImpOcclusionBuffer& operator=(const ImpOcclusionBuffer& other);

 private:
    RenderStateBlock m_transformer;
    void* m_buffer;
    bool m_valid;
    int m_depth;
    __m128 m_storage[0x400];
};

// src: PDB 1.10.155 0x1428a8d70 (Umbra::ImpOcclusionBuffer::operator=); the Transformer copy at +0 is the folded
// function the shared map names RenderStateBlock::operator=
ImpOcclusionBuffer& ImpOcclusionBuffer::operator=(const ImpOcclusionBuffer& other)
{
    m_valid = other.m_valid;
    m_transformer = other.m_transformer;
    m_buffer = 0;
    m_depth = other.m_depth;
    if (other.m_buffer)
    {
        m_buffer = m_storage;
        memcpy(m_buffer, other.m_buffer, sizeof(m_storage));
    }
    return *this;
}
}
}   // namespace ns_Umbra_ImpOcclusionBuffer_operator_assign

// @f4 0x1428b89c0
namespace ns_Umbra_ImpOcclusionBuffer_setTransformer {
void Umbra_Transformer_operator_assign();

void Umbra_ImpOcclusionBuffer_setTransformer(void)
{
    Umbra_Transformer_operator_assign();
    return;
}
}   // namespace ns_Umbra_ImpOcclusionBuffer_setTransformer

// @f4 0x1428ffaa0
namespace ns_Umbra_ImpOcclusionBuffer_dumpDebugBuffer {
struct ImageHeader {
    int32_t width;
    int32_t height;
    int32_t size;
    uint32_t format;
};

int32_t Umbra_ImpOcclusionBuffer_dump8bpp(void* context, void* data);
int32_t Umbra_ImpOcclusionBuffer_dumpFloat(void* context, void* data);

// Validates a 64x64 block image and decodes it by format.
int32_t Umbra_ImpOcclusionBuffer_dumpDebugBuffer(void* context, void* data, const ImageHeader* header) {
    if (!data) {
        return 4;
    }
    if (header->width != 64 || header->height != 64) {
        return 1;
    }
    uint32_t format = header->format;
    int32_t bits = static_cast<uint8_t>(format) * 64;
    if (header->size < (bits + 7) / 8) {
        return 2;
    }
    switch (format) {
    case 8:
        return Umbra_ImpOcclusionBuffer_dump8bpp(context, data);
    case 0x120:
        return Umbra_ImpOcclusionBuffer_dumpFloat(context, data);
    default:
        return 3;
    }
}
}   // namespace ns_Umbra_ImpOcclusionBuffer_dumpDebugBuffer

// @f4 0x1428ffb10
namespace ns_Umbra_ImpOcclusionBuffer_dumpFloat {
namespace Umbra {
class OcclusionBuffer {
  public:
    enum ErrorCode { Success = 0, DepthUnavailable = 4 };
    enum Format : int;
    struct BufferDesc {
        int width, height, stride;
        Format format;
    };
};
class ImpOcclusionBuffer {
    char frustumState[0x4b0];
    int depthRange;
    char queryState[0xdc];
    const __m128 *depthBuffer;
    OcclusionBuffer::ErrorCode dumpFloat(float *output, const OcclusionBuffer::BufferDesc &layout) const;
};

extern const __m128 xmm_3f8000003f8000003f8000003f800000, xmm_40000000400000004000000040000000, xmm_bf800000bf800000bf800000bf800000;

template <bool Aligned> static __forceinline void storeDepth(float *pixel, __m128 value) {
    if (Aligned)
        _mm_store_ps(pixel, value);
    else
        _mm_storeu_ps(pixel, value);
}
template <bool Aligned>
static __forceinline void copyTiles(const __m128 *&source, float *dest, __m128 scale, __m128 bias) {
    size_t remaining = 4;
    do {
        __m128 depth0 = _mm_add_ps(_mm_mul_ps(*source, scale), bias);
        source += 4;
        __m128 depth1 = _mm_add_ps(_mm_mul_ps(*source, scale), bias);
        source += 4;
        __m128 depth2 = _mm_add_ps(_mm_mul_ps(*source, scale), bias);
        source += 4;
        __m128 depth3 = _mm_add_ps(_mm_mul_ps(*source, scale), bias);
        source += 4;
        float *next = dest + 16;
        storeDepth<Aligned>(next - 16, depth0);
        storeDepth<Aligned>(next - 12, depth1);
        storeDepth<Aligned>(next - 8, depth2);
        storeDepth<Aligned>(next - 4, depth3);
        dest = next;

    } while (--remaining);
}

// src: PC_PDB_2019 0x1428ffb10
OcclusionBuffer::ErrorCode ImpOcclusionBuffer::dumpFloat(float *output,
                                                         const OcclusionBuffer::BufferDesc &layout) const {
    const __m128 *band = depthBuffer;
    if (!band)
        return OcclusionBuffer::DepthUnavailable;
    __m128 scale = xmm_3f8000003f8000003f8000003f800000;
    __m128 bias = _mm_setzero_ps();
    if (depthRange == 1) {
        scale = xmm_40000000400000004000000040000000;
        bias = xmm_bf800000bf800000bf800000bf800000;
    }
    for (int group = 0; group < 16; ++group) {
        const __m128 *row = band;
        for (int y = 0; y < 4; ++y) {
            const __m128 *source = row;
            float *dest = output;
            if ((reinterpret_cast<size_t>(dest) & 15) == 0)
                copyTiles<true>(source, dest, scale, bias);
            else
                copyTiles<false>(source, dest, scale, bias);
            ++row;
            output = reinterpret_cast<float *>(reinterpret_cast<char *>(output) + layout.stride);
        }
        band += 64;
    }
    return OcclusionBuffer::Success;
}
} // namespace Umbra
}   // namespace ns_Umbra_ImpOcclusionBuffer_dumpFloat

// @f4 0x1428fff90
namespace ns_Umbra_ImpOcclusionBuffer_init {
struct Owner {
    void Umbra_Transformer_operator_assign(void* source);
    void Umbra_ImpOcclusionBuffer_init(void* source, void* attachment);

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
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4A0;
    uint64_t unk4A8;
    uint64_t unk4B0;
    uint64_t unk4B8;
    uint64_t unk4C0;
    uint64_t unk4C8;
    uint64_t unk4D0;
    uint64_t unk4D8;
    uint64_t unk4E0;
    uint64_t unk4E8;
    uint64_t unk4F0;
    uint64_t unk4F8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    void* attachment;
    bool attached;
    uint32_t counter;
};

// Sets the flag at 0x598, runs the base set-up on the source, then stores the second argument and clears the
// counter at 0x59C.
void Owner::Umbra_ImpOcclusionBuffer_init(void* source, void* attachment)
{
    attached = true;
    Umbra_Transformer_operator_assign(source);
    this->attachment = attachment;
    counter = 0;
}
}   // namespace ns_Umbra_ImpOcclusionBuffer_init
