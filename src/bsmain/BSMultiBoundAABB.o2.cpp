// Functions of bsmain/BSMultiBoundAABB in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <string.h>
#include "NiPoint3A.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <stddef.h>

// @f4 0x141cac0d0
namespace ns_BSMultiBoundAABB_WithinFrustum {
class __declspec(align(16)) NiPoint3A : public NiPoint3 {};

class NiPlane
{
public:
    NiPoint3 m_kNormal;
    float m_fConstant;
};

class NiFrustumPlanes
{
public:
    NiPlane m_akCullingPlanes[6];
    unsigned int m_uiActivePlanes;
};


class NiObject : public NiRefObject
{
};

class BSMultiBoundShape : public NiObject
{
public:
    uint32_t kCullResult;    // BSMultiBoundShape::BSMBCullResult
};

class BSMultiBoundAABB : public BSMultiBoundShape
{
public:
    virtual bool WithinFrustum(const NiFrustumPlanes& aPlanes) const;
    NiPoint3A Center;
    NiPoint3A HalfExtents;
};

// src: PC_PDB_2019 0x141cac0d0
bool BSMultiBoundAABB::WithinFrustum(const NiFrustumPlanes& aPlanes) const
{
    const float hiX = Center.x + HalfExtents.x;
    const float loX = Center.x - HalfExtents.x;
    const float hiY = Center.y + HalfExtents.y;
    const float loY = Center.y - HalfExtents.y;
    const float hiZ = Center.z + HalfExtents.z;
    const float loZ = Center.z - HalfExtents.z;
    NiPoint3 kboxpoints[8];
    kboxpoints[0].x = hiX;
    kboxpoints[0].y = hiY;
    kboxpoints[0].z = hiZ;
    kboxpoints[1].x = hiX;
    kboxpoints[1].y = hiY;
    kboxpoints[1].z = loZ;
    kboxpoints[2].x = hiX;
    kboxpoints[2].y = loY;
    kboxpoints[2].z = hiZ;
    kboxpoints[3].x = hiX;
    kboxpoints[3].y = loY;
    kboxpoints[3].z = loZ;
    kboxpoints[4].x = loX;
    kboxpoints[4].y = hiY;
    kboxpoints[4].z = hiZ;
    kboxpoints[5].x = loX;
    kboxpoints[5].y = hiY;
    kboxpoints[5].z = loZ;
    kboxpoints[6].x = loX;
    kboxpoints[6].y = loY;
    kboxpoints[6].z = hiZ;
    kboxpoints[7].x = loX;
    kboxpoints[7].y = loY;
    kboxpoints[7].z = loZ;

    bool inside = true;
    int step = 1;
    unsigned int mask = 1;
    int first = 0;
    unsigned int heightBits;
    memcpy(&heightBits, &HalfExtents.z, sizeof(heightBits));
    if (heightBits == 0) {
        step = 2;
        first = 1;
    }

    for (int i = 0; i < 6 && inside; ++i, mask <<= 1) {
        if (aPlanes.m_uiActivePlanes & mask) {
            bool allBehind = true;
            for (int j = first; j < 8 && allBehind; j += step) {
                const NiPoint3& point = kboxpoints[j];
                const NiPlane& plane = aPlanes.m_akCullingPlanes[i];
                const NiPoint3& normal = plane.m_kNormal;
                const float distance = point.x * normal.x + point.y * normal.y + point.z * normal.z - plane.m_fConstant;
                const int side = !(distance >= 0.0f) ? 2 : (distance > 0.0f ? 1 : 0);
                allBehind = side == 2;
            }
            inside = !allBehind;
        }
    }
    return inside;
}
}   // namespace ns_BSMultiBoundAABB_WithinFrustum

// @f4 0x141cac2a0
namespace ns_BSMultiBoundAABB_WithinPlanes {
namespace DirectX {
struct __declspec(align(16)) XMFLOAT4A {
  float x, y, z, w;
};
}

class NiObject : public NiRefObject {};

class BSMultiBoundShape : public NiObject {
public:
  enum BSMBCullResult {};
  BSMBCullResult kCullResult;
};

extern const __m128 xmm_000000004f800000000000004f800000;
extern const __m128 xmm_bf8000003f800000bf8000003f800000;
extern const __m128 xmm_bf800000bf8000003f8000003f800000;
extern const __m128 xmm_bf800000bf800000bf800000bf800000;

class __declspec(align(16)) BSMultiBoundAABB : public BSMultiBoundShape {
public:
  __declspec(align(16)) NiPoint3A Center;
  NiPoint3A HalfExtents;
  bool WithinPlanes(const DirectX::XMFLOAT4A *apPlanes) const;
};

static inline __m128 Load3(const NiPoint3 &p) {
  __m128 x = _mm_load_ss(&p.x);
  __m128 y = _mm_load_ss(&p.y);
  __m128 z = _mm_load_ss(&p.z);
  return _mm_movelh_ps(_mm_unpacklo_ps(x, y), z);
}

struct PlaneIterator {
  const DirectX::XMFLOAT4A* planes;
  unsigned index;
  __m128 Get() const { return _mm_load_ps(&planes[index].x); }
  void Advance() { ++index; }
};

// src: PC_PDB_2019 0x141cac2a0
bool BSMultiBoundAABB::WithinPlanes(const DirectX::XMFLOAT4A *apPlanes) const {
  __m128 xCorners[2];
  __m128 selection[2];
  __m128 extentLane[3];
  __m128 centerLane[3];
  __m128 zero = _mm_setzero_ps();
  __m128 extents = Load3(HalfExtents);
  __m128 center = Load3(Center);
  __m128 flat = _mm_cmpeq_ps(extents, zero);

  extentLane[2] = _mm_shuffle_ps(extents, extents, 0xaa);
  extentLane[1] = _mm_shuffle_ps(extents, extents, 0x55);
  extentLane[0] = _mm_shuffle_ps(extents, extents, 0);
  __m128 yDelta = _mm_mul_ps(extentLane[1], xmm_bf800000bf8000003f8000003f800000);
  __m128 zDelta = _mm_mul_ps(extentLane[2], xmm_bf8000003f800000bf8000003f800000);

  centerLane[2] = _mm_shuffle_ps(center, center, 0xaa);
  centerLane[1] = _mm_shuffle_ps(center, center, 0x55);
  centerLane[0] = _mm_shuffle_ps(center, center, 0);
  __m128 yCorners = _mm_add_ps(yDelta, centerLane[1]);
  __m128 zCorners = _mm_add_ps(zDelta, centerLane[2]);
  xCorners[0] = _mm_add_ps(centerLane[0], extentLane[0]);
  xCorners[1] = _mm_sub_ps(centerLane[0], extentLane[0]);

  // Apply the corner mask only when the Z half-extent is zero.
  selection[0] = _mm_and_ps(_mm_shuffle_ps(flat, flat, 0xaa), xmm_000000004f800000000000004f800000);
  selection[1] = _mm_and_ps(selection[0], xmm_bf800000bf800000bf800000bf800000);

  PlaneIterator it = {apPlanes, 0};
  for (; it.index < 6; it.Advance()) {
    __m128 plane = it.Get();
    __m128 pz = _mm_shuffle_ps(plane, plane, 0xaa);
    __m128 pw = _mm_shuffle_ps(plane, plane, 0xff);
    __m128 px = _mm_shuffle_ps(plane, plane, 0);
    __m128 py = _mm_shuffle_ps(plane, plane, 0x55);

    __m128 yz = _mm_add_ps(zero, _mm_mul_ps(zCorners, pz));
    yz = _mm_add_ps(yz, _mm_mul_ps(yCorners, py));
    __m128 hi = _mm_sub_ps(_mm_add_ps(_mm_mul_ps(px, xCorners[0]), yz), pw);
    hi = _mm_or_ps(_mm_andnot_ps(selection[0], hi), selection[1]);
    __m128 lo = _mm_sub_ps(_mm_add_ps(_mm_mul_ps(px, xCorners[1]), yz), pw);
    lo = _mm_or_ps(_mm_andnot_ps(selection[0], lo), selection[1]);
    if (_mm_movemask_ps(_mm_cmplt_ps(hi, zero)) == 0xf &&
        _mm_movemask_ps(_mm_cmplt_ps(lo, zero)) == 0xf)
      return false;
  }
  return true;
}
}   // namespace ns_BSMultiBoundAABB_WithinPlanes

// @f4 0x141cac500
namespace ns_BSMultiBoundAABB_GetNiBound {
struct Object
{
    uint8_t unknown000[0x20];
    uint32_t unknown020;
    uint32_t unknown024;
    uint32_t unknown028;
    uint8_t unknown02c[4];
    __m128 vector030;
};

struct Result
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint32_t unknown008;
    float unknown00c;
};

extern __m128 DirectX_g_XMInfinity;

void BSMultiBoundAABB_GetNiBound(Object* object, Result* result)
{
    __m128 sum = object->vector030;
    sum = _mm_mul_ps(sum, sum);
    __m128 scratch = _mm_shuffle_ps(sum, sum, 0x66);
    sum = _mm_add_ss(sum, scratch);
    scratch = _mm_shuffle_ps(scratch, scratch, 0x55);
    sum = _mm_add_ss(sum, scratch);
    sum = _mm_shuffle_ps(sum, sum, 0);
    scratch = _mm_sqrt_ps(sum);
    __m128 mask = _mm_load_ps((const float*)&DirectX_g_XMInfinity);
    result->unknown000 = object->unknown020;
    result->unknown004 = object->unknown024;
    result->unknown008 = object->unknown028;
    _mm_store_ss(&result->unknown00c, _mm_and_ps(_mm_cmpneq_ps(mask, scratch), scratch));
}
}   // namespace ns_BSMultiBoundAABB_GetNiBound

// @f4 0x141cac900
namespace ns_CreateNS_BSMultiBoundAABB_Create {
extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void*, void*);
void BSMultiBoundAABB_ctor_void(unsigned __int64);

void CreateNS_BSMultiBoundAABB_Create()
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	unsigned __int64 r1 = (unsigned __int64)MemoryManager_Instance_cbuffer.Allocate(0x40, 0x10, true);
	if (r1)
	{
	BSMultiBoundAABB_ctor_void(r1);
	return;
	}
}
}   // namespace ns_CreateNS_BSMultiBoundAABB_Create

// @f4 0x141cac980
namespace ns_DirectX_XMVectorSwizzle {
__m128 DirectX_XMVectorSwizzle(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    __m128 vectorValue1;
    const uint32_t value61 = *reinterpret_cast<const uint32_t*>(arg1 + (static_cast<uint64_t>(static_cast<uint32_t>(arg2)) * 4));
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(&vectorValue1)) = value61;
    const uint32_t value151 = *reinterpret_cast<const uint32_t*>(arg1 + (static_cast<uint64_t>(static_cast<uint32_t>(arg3)) * 4));
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(&vectorValue1) + 4) = value151;
    const uint32_t value251 = *reinterpret_cast<const uint32_t*>(arg1 + (static_cast<uint64_t>(static_cast<uint32_t>(arg4)) * 4));
    const uint32_t value321 = *reinterpret_cast<const uint32_t*>(arg1 + (static_cast<uint64_t>(static_cast<uint32_t>(arg5)) * 4));
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(&vectorValue1) + 8) = value251;
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(&vectorValue1) + 12) = value321;
    const __m128 value431 = _mm_load_ps(reinterpret_cast<const float*>(reinterpret_cast<uintptr_t>(&vectorValue1)));
    return value431;
}
}   // namespace ns_DirectX_XMVectorSwizzle
