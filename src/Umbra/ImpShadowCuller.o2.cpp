// Functions of Umbra/ImpShadowCuller in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <math.h>
#include <string.h>
#include <atomic>
#include <algorithm>
#include <emmintrin.h>
#include <stdint.h>

// @f4 0x1428a79b0
namespace ns_Umbra_ImpShadowCuller_ctor {
extern "C" void Umbra_ReceiverMaskCuller_ctor(void* self);
extern "C" void Umbra_Matrix4x4_ident(float* m);
extern "C" void vector_constructor_iterator(void* dst, uint32_t a, uint32_t b, const void* src);
extern "C" uint8_t Umbra_Vector4_ctor[];

struct Cls {
    uint8_t unk00[0x8110];
    uint8_t unk8110[0x590];
};

extern "C" void* Umbra_ImpShadowCuller_ctor(Cls* self)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self);
    Umbra_ReceiverMaskCuller_ctor(self);
    uint8_t* rbx = base + 0x8110;
    Umbra_Matrix4x4_ident(reinterpret_cast<float*>(rbx));
    Umbra_Matrix4x4_ident(reinterpret_cast<float*>(rbx + 0x40));
    int edx = 0x15;
    uint8_t* rax = rbx + 0x88;
    do {
        --edx;
        *reinterpret_cast<uint64_t*>(rax - 8) = 0;
        *reinterpret_cast<uint64_t*>(rax) = 0;
        rax += 0x10;
    } while (edx >= 0);
    *reinterpret_cast<uint64_t*>(rbx + 0x4a0) = 0;
    *reinterpret_cast<uint32_t*>(rbx + 0x4a8) = 0;
    *reinterpret_cast<uint64_t*>(rbx + 0x570) = 0;
    *reinterpret_cast<uint64_t*>(rbx + 0x578) = 0;
    *reinterpret_cast<uint64_t*>(base + 0x86a0) = 0;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    *reinterpret_cast<uint64_t*>(base + 0x86a8) = 0;
    *reinterpret_cast<uint64_t*>(base + 0x86b0) = 0;
    int esi = 7;
    rbx = base + 0x8b78;
    *reinterpret_cast<uint16_t*>(base + 0x86b8) = 0;
    *reinterpret_cast<uint8_t*>(base + 0x86ba) = 0;
    *reinterpret_cast<uint32_t*>(base + 0x86c0) = 0;
    do {
        Umbra_Matrix4x4_ident(reinterpret_cast<float*>(rbx - 0x4a8));
        Umbra_Matrix4x4_ident(reinterpret_cast<float*>(rbx - 0x468));
        vector_constructor_iterator(rbx - 0x428, 0x10, 0x16, Umbra_Vector4_ctor);
        --esi;
        *reinterpret_cast<uint64_t*>(rbx - 8) = 0;
        *reinterpret_cast<uint32_t*>(rbx) = 0;
        *reinterpret_cast<uint64_t*>(rbx + 0xc8) = 0;
        *reinterpret_cast<uint64_t*>(rbx + 0xd0) = 0;
        rbx += 0x590;
    } while (esi >= 0);
    return self;
}
}   // namespace ns_Umbra_ImpShadowCuller_ctor

// @f4 0x1428ad7a0
namespace ns_Umbra_ImpShadowCuller_getBuffer {
struct Object;

struct Memberf0_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0xf0];
	Memberf0_Object kf0;
};

void Umbra_ImpReceiverMaskBuffer_init(unsigned __int64, void*, Object*);

unsigned int Umbra_ImpShadowCuller_getBuffer(Object* apThis, unsigned __int64 auiArg1)
{
	Umbra_ImpReceiverMaskBuffer_init(auiArg1, &apThis->kf0, apThis);
	return 0;
}
}   // namespace ns_Umbra_ImpShadowCuller_getBuffer

// @f4 0x1428aef60
namespace ns_Umbra_ImpShadowCuller_getVisibleStaticObjs {
struct Object {
    char pad00[0x86ba];
    bool enabled;  // 86BA
    char pad86bb[0xb350 - 0x86bb];
    char member[1];  // B350
};

// The member at +0xb350 when the flag at +0x86ba is set, otherwise null.
void* Umbra_ImpShadowCuller_getVisibleStaticObjs(Object* object)
{
    if (object->enabled) {
        return object->member;
    }
    return 0;
}
}   // namespace ns_Umbra_ImpShadowCuller_getVisibleStaticObjs

// @f4 0x1428aef80
namespace ns_Umbra_ImpShadowCuller_getVisibleStaticObjs_2 {
struct Object {
    char pad00[0x86ba];
    bool enabled;  // 86BA
    char pad86bb[0xb350 - 0x86bb];
    char member[1];  // B350
};

// The member at +0xb350 when the flag at +0x86ba is set, otherwise null.
void* Umbra_ImpShadowCuller_getVisibleStaticObjs_2(Object* object)
{
    if (object->enabled) {
        return object->member;
    }
    return 0;
}
}   // namespace ns_Umbra_ImpShadowCuller_getVisibleStaticObjs_2

// @f4 0x1428b1eb0
namespace ns_Umbra_ImpShadowCuller_isAABBActiveMask {
struct VisibilityBuffer {
  __m128 view[4];
  __m128 columns[4];
  __m128 viewParameters[4];
  __m128 screenScale, screenLimit, depthScale;
  unsigned short depths[128][128];
  unsigned char visibilityState[0x5c8];
  bool enabled;
};

static inline __m128 selectLanes(__m128 mask, __m128 yes, __m128 no) {
  return _mm_or_ps(_mm_and_ps(mask, yes), _mm_andnot_ps(mask, no));
}

bool Umbra_ImpShadowCuller_isAABBActiveMask(const VisibilityBuffer &buffer, const __m128 &low,
                   const __m128 &high) {
  if (buffer.enabled) {
    const __m128 columnX = buffer.columns[0];
    const __m128 columnY = buffer.columns[1];
    const __m128 columnZ = buffer.columns[2];
    const __m128 columnW = buffer.columns[3];
    const __m128 lxLane = _mm_shuffle_ps(low, low, 0);
    const __m128 lyLane = _mm_shuffle_ps(low, low, 0x55);
    const __m128 lzLane = _mm_shuffle_ps(low, low, 0xaa);
    const __m128 hxLane = _mm_shuffle_ps(high, high, 0);
    const __m128 hyLane = _mm_shuffle_ps(high, high, 0x55);
    const __m128 hzLane = _mm_shuffle_ps(high, high, 0xaa);
    __m128 lx = _mm_mul_ps(lxLane, columnX);
    __m128 ly = _mm_mul_ps(lyLane, columnY);
    __m128 lz = _mm_mul_ps(lzLane, columnZ);
    __m128 hx = _mm_mul_ps(hxLane, columnX);
    __m128 hy = _mm_mul_ps(hyLane, columnY);
    __m128 hz = _mm_mul_ps(hzLane, columnZ);
    __m128 mx = _mm_cmplt_ps(hx, lx), my = _mm_cmplt_ps(hy, ly),
           mz = _mm_cmplt_ps(hz, lz);
    __m128 minimum =
        _mm_add_ps(_mm_add_ps(_mm_add_ps(columnW, selectLanes(mx, hx, lx)),
                              selectLanes(my, hy, ly)),
                   selectLanes(mz, hz, lz));
    __m128 maximum =
        _mm_add_ps(_mm_add_ps(_mm_add_ps(columnW, selectLanes(mx, lx, hx)),
                              selectLanes(my, ly, hy)),
                   selectLanes(mz, lz, hz));

    __m128i bounds, depth;
    _mm_store_si128(&bounds, _mm_setzero_si128());
    depth.m128i_i32[0] = 0;

    // Round the upper bounds outward for the half-open scan.
    __m128 rect = _mm_movelh_ps(minimum, maximum);
    rect = _mm_add_ps(
        _mm_mul_ps(rect, buffer.screenScale),
        _mm_add_ps(buffer.screenScale, _mm_set_ps(1.f, 1.f, 0.f, 0.f)));
    rect = _mm_min_ps(buffer.screenLimit, _mm_max_ps(_mm_setzero_ps(), rect));
    __m128 z =
        _mm_mul_ps(_mm_shuffle_ps(minimum, minimum, 0xaa), buffer.depthScale);
    z = _mm_min_ps(buffer.depthScale, _mm_max_ps(_mm_setzero_ps(), z));
    _mm_store_si128(&bounds, _mm_cvttps_epi32(rect));
    _mm_store_si128(&depth, _mm_cvttps_epi32(z));

    for (int y = bounds.m128i_i32[1]; y < bounds.m128i_i32[3]; ++y)
      for (int x = bounds.m128i_i32[0]; x < bounds.m128i_i32[2]; ++x)
        if (depth.m128i_i32[0] < buffer.depths[y][x])
          // The depth test and the disabled buffer share the visible exit.
          goto visible;
    return false;
  }
visible:
  return true;
}
}   // namespace ns_Umbra_ImpShadowCuller_isAABBActiveMask
