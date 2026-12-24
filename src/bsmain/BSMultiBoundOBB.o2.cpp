// Functions of bsmain/BSMultiBoundOBB in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstring>
#include "NiTransform.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x141cad5c0
namespace ns_BSMultiBoundOBB_WithinFrustum {
class NiPoint3 {
public:
    float x, y, z;

    float Dot(const NiPoint3& point) const {
        return x * point.x + y * point.y + z * point.z;
    }
};

class NiPlane {
public:
    enum Side { OnPlane, Positive, Negative };

    Side WhichSide(const NiPoint3& point) const {
        const float distance = normal.Dot(point) - constant;
        if (!(distance >= 0.0f))
            return Negative;
        if (distance > 0.0f)
            return Positive;
        return OnPlane;
    }

private:
    NiPoint3 normal;
    float constant;
};

class NiFrustumPlanes {
public:
    NiPlane planes[6];
    unsigned int activePlanes;
};

struct BoxCorner {
    NiPoint3 point;
};

struct BSMultiBoundAABB {
    virtual ~BSMultiBoundAABB();
    unsigned char shapeBase[0x18];
    NiPoint3 center;
    unsigned int centerPadding;
    NiPoint3 halfExtents;
};

struct BSMultiBoundOBB : BSMultiBoundAABB {
    virtual bool WithinFrustum(const NiFrustumPlanes& frustum) const;
};

void GetOrientedBoxCorners(const BSMultiBoundOBB& bound, BoxCorner* corners);

// src: PC_PDB_2019 0x141cad5c0
bool BSMultiBoundOBB::WithinFrustum(const NiFrustumPlanes& frustum) const {
    BoxCorner corners[8];
    GetOrientedBoxCorners(*this, corners);

    bool visible = true;
    unsigned int planeBit = 1;
    int cornerStep = 1;
    int firstCorner = 0;
    uint32_t depthBits;
    std::memcpy(&depthBits, &halfExtents.z, sizeof(depthBits));
    if (depthBits == 0) {
        cornerStep = 2;
        firstCorner = 1;
    }
    const int64_t start = firstCorner;
    const int64_t step = cornerStep;
    for (int plane = 0; plane < 6 && visible; ++plane, planeBit <<= 1) {
        if (frustum.activePlanes & planeBit) {
            bool allOutside = true;
            for (int64_t corner = start; corner < 8 && allOutside; corner += step)
                allOutside = frustum.planes[plane].WhichSide(corners[corner].point) == NiPlane::Negative;
            visible = !allOutside;
        }
    }
    return visible;
}
}   // namespace ns_BSMultiBoundOBB_WithinFrustum

// @f4 0x141cad790
namespace ns_BSMultiBoundOBB_IntersectPlane {
class NiPoint3
{
public:
    float x, y, z;

    NiPoint3() {}
    float operator*(const NiPoint3& pt) const { return x * pt.x + y * pt.y + z * pt.z; }
};

enum PlaneSide
{
    NO_SIDE,
    POSITIVE_SIDE,
    NEGATIVE_SIDE
};

class NiPlane
{
public:
    NiPoint3 m_kNormal;
    float m_fConstant;

    PlaneSide WhichSide(const NiPoint3& kPoint) const
    {
        float fDistance = m_kNormal * kPoint - m_fConstant;
        if (!(fDistance >= 0.0f))
            return NEGATIVE_SIDE;
        return fDistance > 0.0f ? POSITIVE_SIDE : NO_SIDE;
    }
};

class BSMultiBoundOBB
{
public:
    virtual bool IntersectPlane(const NiPlane& aPlane) const;
    void GetVertices(NiPoint3* apVertices) const;
};

// src: PC_PDB_2019 0x141cad790
bool BSMultiBoundOBB::IntersectPlane(const NiPlane& aPlane) const
{
    NiPoint3 kboxpoints[8];
    GetVertices(kboxpoints);
    PlaneSide eFirstSide = aPlane.WhichSide(kboxpoints[0]);
    for (int i = 1; i < 8; ++i)
    {
        PlaneSide eSide = aPlane.WhichSide(kboxpoints[i]);
        if (eSide != eFirstSide)
            return true;
    }
    return false;
}
}   // namespace ns_BSMultiBoundOBB_IntersectPlane

// @f4 0x141cada30
namespace ns_BSMultiBoundOBB_MoveToWorld {
class BSMultiBoundOBB;

struct VTable
{
    void* unk00[0x30];
    void (*transform)(BSMultiBoundOBB* object, NiPoint3A* point);
};

class BSMultiBoundOBB
{
public:
    virtual bool MoveToWorld(const NiTransform& akWorld);

    uint8_t unk08[0x18];
    NiPoint3A Center;
    NiPoint3A HalfExtents;
    NiMatrix3 Axis;
};

struct Splat3
{
    __m128 x;
    __m128 y;
    __m128 z;
};

struct Tail
{
    float y;
    float z;
    float w;
    const Tail& operator=(const NiPoint4& t) { y = t.v.y; z = t.v.z; w = t.v.w; return *this; }
};

// src: PC_PDB_2019 0x141cada30
bool BSMultiBoundOBB::MoveToWorld(const NiTransform& arg)
{
    __m128 v = _mm_load_ps(&Center.x);
    __m128 t = _mm_load_ps(&arg.m_Translate.x);

    __m128 vy = _mm_shuffle_ps(v, v, 0x55);
    __m128 vx = _mm_shuffle_ps(v, v, 0x00);
    __m128 vz = _mm_shuffle_ps(v, v, 0xaa);

    vy = _mm_mul_ps(vy, _mm_load_ps(&arg.m_Rotate.m_pEntry[1].v.x));
    vx = _mm_mul_ps(vx, _mm_load_ps(&arg.m_Rotate.m_pEntry[0].v.x));
    vz = _mm_mul_ps(vz, _mm_load_ps(&arg.m_Rotate.m_pEntry[2].v.x));

    vy = _mm_add_ps(vy, vx);
    vy = _mm_add_ps(vy, vz);
    __m128 scaleValue = _mm_shuffle_ps(t, t, 0xff);
    vy = _mm_mul_ps(vy, scaleValue);
    vy = _mm_add_ps(vy, t);

    __m128 result = vy;
    VTable* vtable = *reinterpret_cast<VTable**>(this);
    vtable->transform(this, reinterpret_cast<NiPoint3A*>(&result));

    __m128 scale = _mm_set_ps1(arg.m_fScale);
    __m128 scaled = _mm_load_ps(&HalfExtents.x);
    scaled = _mm_mul_ps(scaled, scale);
    _mm_store_ss(&HalfExtents.x, scaled);
    __m128 scaledY = _mm_shuffle_ps(scaled, scaled, 0x55);
    __m128 scaledZ = _mm_shuffle_ps(scaled, scaled, 0xaa);
    _mm_store_ss(&HalfExtents.y, scaledY);
    _mm_store_ss(&HalfExtents.z, scaledZ);

    __m128 c0 = _mm_load_ps(&Axis.m_pEntry[0].v.x);
    __m128 c1 = _mm_load_ps(&Axis.m_pEntry[1].v.x);
    __m128 a0 = _mm_load_ps(&arg.m_Rotate.m_pEntry[0].v.x);
    __m128 a1 = _mm_load_ps(&arg.m_Rotate.m_pEntry[1].v.x);
    __m128 a2 = _mm_load_ps(&arg.m_Rotate.m_pEntry[2].v.x);

    Splat3 sp0 = { _mm_shuffle_ps(c0, c0, 0x00), _mm_shuffle_ps(c0, c0, 0x55), _mm_shuffle_ps(c0, c0, 0xaa) };
    __m128 c0x = sp0.x;
    __m128 c0y = sp0.y;
    __m128 c0z = sp0.z;
    __m128 c1y = _mm_shuffle_ps(c1, c1, 0x55);
    __m128 c1x = _mm_shuffle_ps(c1, c1, 0x00);
    c0x = _mm_mul_ps(c0x, a0);
    c1y = _mm_mul_ps(c1y, a1);
    c0z = _mm_mul_ps(c0z, a2);
    c0y = _mm_mul_ps(c0y, a1);
    __m128 new0 = _mm_add_ps(c0y, c0x);
    __m128 c1z = _mm_shuffle_ps(c1, c1, 0xaa);
    new0 = _mm_add_ps(new0, c0z);
    __m128 c2 = _mm_load_ps(&Axis.m_pEntry[2].v.x);
    _mm_store_ss(&Axis.m_pEntry[0].v.x, new0);
    c1x = _mm_mul_ps(c1x, a0);
    c1z = _mm_mul_ps(c1z, a2);
    __m128 new1 = _mm_add_ps(c1y, c1x);
    __m128 c2x = _mm_shuffle_ps(c2, c2, 0x00);
    new1 = _mm_add_ps(new1, c1z);
    __m128 c2y = _mm_shuffle_ps(c2, c2, 0x55);
    c2x = _mm_mul_ps(c2x, a0);
    __m128 c2z = _mm_shuffle_ps(c2, c2, 0xaa);
    _mm_store_ss(&Axis.m_pEntry[1].v.x, new1);
    c2z = _mm_mul_ps(c2z, a2);
    c2y = _mm_mul_ps(c2y, a1);
    __m128 new2 = _mm_add_ps(c2y, c2x);
    __m128 new0Y = _mm_shuffle_ps(new0, new0, 0x55);
    new2 = _mm_add_ps(new2, c2z);
    __m128 new0Z = _mm_shuffle_ps(new0, new0, 0xaa);
    __m128 new0W = _mm_shuffle_ps(new0, new0, 0xff);
    NiPoint4 tmp0;
    _mm_store_ps(&tmp0.v.x, new0);
    *reinterpret_cast<Tail*>(&Axis.m_pEntry[0].v.y) = tmp0;

    __m128 new1Y = _mm_shuffle_ps(new1, new1, 0x55);
    __m128 new1Z = _mm_shuffle_ps(new1, new1, 0xaa);
    __m128 new1W = _mm_shuffle_ps(new1, new1, 0xff);
    _mm_store_ss(&Axis.m_pEntry[1].v.y, new1Y);
    _mm_store_ss(&Axis.m_pEntry[1].v.z, new1Z);
    _mm_store_ss(&Axis.m_pEntry[1].v.w, new1W);

    __m128 new2Y = _mm_shuffle_ps(new2, new2, 0x55);
    _mm_store_ss(&Axis.m_pEntry[2].v.x, new2);
    __m128 new2Z = _mm_shuffle_ps(new2, new2, 0xaa);
    __m128 new2W = _mm_shuffle_ps(new2, new2, 0xff);
    _mm_store_ss(&Axis.m_pEntry[2].v.y, new2Y);
    _mm_store_ss(&Axis.m_pEntry[2].v.z, new2Z);
    _mm_store_ss(&Axis.m_pEntry[2].v.w, new2W);

    return true;
}
}   // namespace ns_BSMultiBoundOBB_MoveToWorld

// @f4 0x141cadbd0
namespace ns_CreateNS_BSMultiBoundOBB_Create {
struct Result1;

struct Result1
{
	void** pVtable;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* BSMultiBoundOBB_vftable[];
void MemoryManager_UpdateInitState(void*, void*);
void BSMultiBoundAABB_ctor_void(Result1*);

Result1* CreateNS_BSMultiBoundOBB_Create()
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	Result1* r1 = static_cast<Result1*>(MemoryManager_Instance_cbuffer.Allocate(0x70, 0x10, true));
	if (r1)
	{
	BSMultiBoundAABB_ctor_void(r1);
	r1->pVtable = BSMultiBoundOBB_vftable;
	return r1;
	}
	return r1;
}
}   // namespace ns_CreateNS_BSMultiBoundOBB_Create

// @f4 0x142af4640
namespace ns_init_BSMultiBoundOBB_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSMultiBoundOBB_ms_RTTI;
extern TypeInfo BSMultiBoundAABB_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSMultiBoundOBB type by name.  src: STRING "BSMultiBoundOBB"
void init_BSMultiBoundOBB_ms_RTTI()
{
    NiRTTI_ctor(&BSMultiBoundOBB_ms_RTTI, "BSMultiBoundOBB", &BSMultiBoundAABB_ms_RTTI);
}
}   // namespace ns_init_BSMultiBoundOBB_ms_RTTI
