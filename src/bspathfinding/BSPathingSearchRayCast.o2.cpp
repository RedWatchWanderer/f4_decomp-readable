// Functions of bspathfinding/BSPathingSearchRayCast in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x142556040
namespace ns_BSPathingSearchRayCast_CleanUpRayCasts {
extern "C" void bhkPickData_dtor(void* ptr);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Cls {
    uint8_t unk00[0xa0];
    void* unk_a0;
};

extern "C" void BSPathingSearchRayCast_CleanUpRayCasts(Cls* self)
{
    void* ptr = self->unk_a0;
    if (ptr == nullptr) {
        return;
    }
    bhkPickData_dtor(ptr);
    void* p = self->unk_a0;
    if (p != nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, true);
    }
    self->unk_a0 = nullptr;
}
}   // namespace ns_BSPathingSearchRayCast_CleanUpRayCasts

// @f4 0x1425566a0
namespace ns_BSPathingSearchRayCast_RayCast {
class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3(float px, float py, float pz) : x(px), y(py), z(pz) {}

    NiPoint3 operator+(const NiPoint3& rhs) const
    {
        return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
    }

    NiPoint3 operator-(const NiPoint3& rhs) const
    {
        return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
    }

    NiPoint3 operator*(float scale) const
    {
        return NiPoint3(x * scale, y * scale, z * scale);
    }
};

extern const hkQuadFloat32 hkMath_hkSse_floatTwo; // Packed 2.0f for reciprocal refinement.
extern const hkSimdFloat32 g_vectorfConstants_3_m128_f32_0; // Unit maximum fraction.
extern const NiPoint3 NiPoint3_UNIT_Z; // Up axis.
extern float fBS2HkScaleSC_BSPathingSearchRayCast;         // Game units to Havok units.

struct hkcdRay {
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;

    void setEndPoints(const hkVector4f& start, const hkVector4f& end,
                      const hkSimdFloat32& maxFraction)
    {
        hkVector4f displacement;
        displacement.setSub(end, start);
        setDirection(displacement, maxFraction);
        m_origin = start;
    }

private:
    void setDirection(const hkVector4f& displacement, const hkSimdFloat32& maxFraction)
    {
        hkVector4f direction;
        direction.setXYZ_W(displacement, maxFraction);
        hkVector4f zero;
        zero.setZero();
        direction.zeroIfTrue(zero.equal(direction));
        hkVector4f inverse;
        SetSaturatedReciprocal(inverse.m_quad, direction);
        m_direction = direction;
        inverse.setInt24W(zero.lessEqual(direction).getMask<hkVector4ComparisonMask::MASK_XYZ>());
        m_invDirection = inverse;
    }

    static hkQuadFloat32 RefineReciprocal(const hkQuadFloat32& direction)
    {
        const hkQuadFloat32 estimate = _mm_rcp_ps(direction);
        const hkQuadFloat32 product = _mm_mul_ps(direction, estimate);
        const hkQuadFloat32 two = hkMath_hkSse_floatTwo;
        const hkQuadFloat32 correction = _mm_sub_ps(two, product);
        return _mm_mul_ps(estimate, correction);
    }

    template <hkMathAccuracyMode Accuracy>
    static void SetReciprocal(hkQuadFloat32& result, hkVector4fParameter direction)
    {
        switch (Accuracy) {
        case HK_ACC_23_BIT:
            result = RefineReciprocal(direction.m_quad);
            break;
        case HK_ACC_12_BIT:
            result = _mm_rcp_ps(direction.m_quad);
            break;
        default:
            result = _mm_div_ps(_mm_set1_ps(1.0f), direction.m_quad);
            break;
        }
    }

    static void SetSaturatedReciprocal(hkQuadFloat32& result, hkVector4fParameter direction)
    {
        const hkQuadFloat32 equalsZero = _mm_cmpeq_ps(direction.m_quad, _mm_setzero_ps());
        hkQuadFloat32 reciprocal;
        SetReciprocal<HK_ACC_23_BIT>(reciprocal, direction);
        hkQuadFloat32 saturated = _mm_set_ps1(3.40282e+38f);
        const __m128i signs = _mm_slli_epi32(_mm_srli_epi32(_mm_castps_si128(direction.m_quad), 31), 31);
        saturated = _mm_xor_ps(saturated, _mm_castsi128_ps(signs));
        result = _mm_or_ps(_mm_and_ps(equalsZero, saturated), _mm_andnot_ps(equalsZero, reciprocal));
    }
};

class bhkPickData {
public:
    void Reset();
    float GetHitFraction() const;

    void SetStartEnd(const NiPoint3& start, const NiPoint3& end)
    {
        hkVector4f havokEnd;
        ToHavokPoint(end, havokEnd);
        hkVector4f havokStart;
        ToHavokPoint(start, havokStart);
        SetStartEnd(havokStart, havokEnd);
    }

    void SetStartEnd(const hkVector4f& start, const hkVector4f& end)
    {
        m_ray.setEndPoints(start, end, g_vectorfConstants_3_m128_f32_0);
    }

private:
    static void ToHavokPoint(const NiPoint3& point, hkVector4f& result)
    {
        result(0) = point.x * fBS2HkScaleSC_BSPathingSearchRayCast;
        result(1) = point.y * fBS2HkScaleSC_BSPathingSearchRayCast;
        result(2) = point.z * fBS2HkScaleSC_BSPathingSearchRayCast;
        result(3) = 0.0f;
    }

    unsigned char queryFilter[0x20];
    hkcdRay m_ray;
};

class bhkWorld {
public:
    bool PickObject(bhkPickData& pickData);
};

class BSPathingSearchRayCast {
public:
    bool RayCast(const NiPoint3& start, const NiPoint3& end, NiPoint3& hitPoint,
                 float heightOffset);

private:
    unsigned char searchState[0x98];
    bhkWorld* world;
    bhkPickData* pickData;
    int64_t startTime;
    int64_t timeout;
    float maxDropDistance;
};

// src: PC_PDB_2019 0x1425566a0
bool BSPathingSearchRayCast::RayCast(const NiPoint3& start, const NiPoint3& end,
                                   NiPoint3& hitPoint, float heightOffset)
{
    const NiPoint3 offset = NiPoint3_UNIT_Z * heightOffset;
    const NiPoint3 raisedStart = offset + start;
    const NiPoint3 raisedEnd = offset + end;

    pickData->Reset();
    bool found = false;
    pickData->SetStartEnd(raisedStart, raisedEnd);
    if (!world->PickObject(*pickData)) {
        const NiPoint3 lowerEnd = raisedEnd - NiPoint3_UNIT_Z * (heightOffset + maxDropDistance);
        pickData->Reset();
        pickData->SetStartEnd(raisedEnd, lowerEnd);
        if (world->PickObject(*pickData)) {
            hitPoint = raisedEnd + (lowerEnd - raisedEnd) * pickData->GetHitFraction();
            found = true;
        }
    }
    pickData->Reset();
    return found;
}
}   // namespace ns_BSPathingSearchRayCast_RayCast

// @f4 0x142556a60
namespace ns_BSPathingSearchRayCast_UnderWaterRayCast {
extern "C" void bhkPickData_Reset(void* self);
extern "C" void bhkPickData_SetStartEnd(void* self, void* a, void* b);
extern "C" bool bhkWorld_PickObject(void* self, void* a);

struct Cls {
    uint8_t unk00[0x98];
    void* unk98;
    void* unka0;
};

extern "C" bool BSPathingSearchRayCast_UnderWaterRayCast(Cls* self, void* a, void* b)
{
    bhkPickData_Reset(self->unka0);
    bhkPickData_SetStartEnd(self->unka0, a, b);
    bool result = !bhkWorld_PickObject(self->unk98, self->unka0);
    bhkPickData_Reset(self->unka0);
    return result;
}
}   // namespace ns_BSPathingSearchRayCast_UnderWaterRayCast

// @f4 0x142556ca0
namespace ns_BSPathingSearchRayCast_RemoveDebugGeometry {
extern "C" void* BSPathingSearchRayCast_spRootDrawNode;

struct Cls {
    void* vtable;
    volatile long refCount;
    uint8_t unk0c[0x1c];
    void* ptr28;
};

extern "C" void BSPathingSearchRayCast_RemoveDebugGeometry()
{
    Cls* obj = static_cast<Cls*>(BSPathingSearchRayCast_spRootDrawNode);
    if (obj != nullptr) {
        void* p = obj->ptr28;
        if (p != nullptr) {
            void** vt = *reinterpret_cast<void***>(p);
            typedef void (*Fn)(void*, void*);
            Fn fn = reinterpret_cast<Fn>(vt[0x1e8 / 8]);
            fn(p, obj);
            obj = static_cast<Cls*>(BSPathingSearchRayCast_spRootDrawNode);
        }
        if (obj != nullptr) {
            BSPathingSearchRayCast_spRootDrawNode = nullptr;
            if (_InterlockedDecrement(&obj->refCount) == 0) {
                void** vt = *reinterpret_cast<void***>(obj);
                typedef void (*Dtor)(void*);
                Dtor dtor = reinterpret_cast<Dtor>(vt[1]);
                dtor(obj);
            }
        }
    }
}
}   // namespace ns_BSPathingSearchRayCast_RemoveDebugGeometry

// @f4 0x142556d00
namespace ns_BSPathingSearchRayCast_CreateDebugGeometryRoot {
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, uint32_t align, uint8_t flag);
extern "C" void* NiNode_ctor(void* self, uint32_t arg);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);

extern "C" void* BSPathingSearchRayCast_spRootDrawNode;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct RefCounted {
    uint8_t unk00[8];
    volatile long refCount;
};

struct Obj {
    uint8_t unk00[0x28];
    void* unk28;
};

extern "C" void BSPathingSearchRayCast_CreateDebugGeometryRoot()
{
    void* rcx = BSPathingSearchRayCast_spRootDrawNode;
    if (rcx != nullptr) {
        void* r8 = reinterpret_cast<Obj*>(rcx)->unk28;
        if (r8 != nullptr) {
            void** vtbl = *reinterpret_cast<void***>(r8);
            reinterpret_cast<void(*)(void*, void*)>(vtbl[0x3d])(r8, rcx);
            rcx = BSPathingSearchRayCast_spRootDrawNode;
        }
        if (rcx != nullptr) {
            BSPathingSearchRayCast_spRootDrawNode = nullptr;
            RefCounted* rc = reinterpret_cast<RefCounted*>(rcx);
            if (_InterlockedDecrement(&rc->refCount) == 0) {
                void** vtbl = *reinterpret_cast<void***>(rc);
                reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
            }
        }
    }

    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x140ULL, 0x10U, 1);
    void* node = nullptr;
    if (mem != nullptr) {
        node = NiNode_ctor(mem, 0);
    }

    void* old = BSPathingSearchRayCast_spRootDrawNode;
    if (old != node) {
        if (node != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted*>(node)->refCount);
        }
        BSPathingSearchRayCast_spRootDrawNode = node;
        if (old != nullptr) {
            RefCounted* rc = reinterpret_cast<RefCounted*>(old);
            if (_InterlockedDecrement(&rc->refCount) == 0) {
                void** vtbl = *reinterpret_cast<void***>(rc);
                reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
            }
        }
    }
}
}   // namespace ns_BSPathingSearchRayCast_CreateDebugGeometryRoot

// @f4 0x142556de0
namespace ns_BSPathingSearchRayCast_UpdateAndAttachDebugGeometry {
extern "C" void* BSPathingSearchRayCast_spRootDrawNode;
extern "C" void* BSTSingletonSDMBase_pinstanceS_358;
extern "C" void NiAVObject_Update(void* a, void* b);

struct Cls {
    float x;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
};

extern "C" void BSPathingSearchRayCast_UpdateAndAttachDebugGeometry()
{
    Cls local;
    local.x = 0.0f;
    local.unk08 = 0;
    local.unk10 = 0;
    local.unk18 = 0;
    NiAVObject_Update(BSPathingSearchRayCast_spRootDrawNode, &local);
    void* obj = *reinterpret_cast<void**>(static_cast<uint8_t*>(BSTSingletonSDMBase_pinstanceS_358) + 8);
    void** vtbl = *reinterpret_cast<void***>(obj);
    reinterpret_cast<void(*)(void*, void*, uint8_t)>(vtbl[0x1d0 / 8])(obj, BSPathingSearchRayCast_spRootDrawNode, 1);
}
}   // namespace ns_BSPathingSearchRayCast_UpdateAndAttachDebugGeometry

// @f4 0x142556e90
namespace ns_BSPathingSearchRayCast_DrawEdge {
struct PairRecord {
    uint64_t low;
    uint64_t high;
};

struct SourceRecord {
    void* owner;
    uint16_t kind;
    uint16_t field_0a;
    uint32_t field_0c;
    uint32_t flags;
};

int BSNavmesh_GetEdgeVertices_u_short_int_NiPoint3_NiPoint3(void* owner, uint16_t kind, uint32_t flags, PairRecord* first, PairRecord* second);

void BSPathingSearchRayCast_DrawEdge(void* context, SourceRecord* record)
{
    PairRecord first;
    PairRecord second;
    BSNavmesh_GetEdgeVertices_u_short_int_NiPoint3_NiPoint3(record->owner, record->kind, record->flags, &second, &first);
}
}   // namespace ns_BSPathingSearchRayCast_DrawEdge
