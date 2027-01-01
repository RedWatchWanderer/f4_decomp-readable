// Functions of bsmain/BSOcclusionPlane in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include "NiMatrix3.h"
#include "NiObject.h"
#include "NiPoint2.h"
#include "NiRefObject.h"
#include <stdint.h>
#include <string.h>
#include "BSTArray.h"
#include <new>
#include "NiPoint3.h"
#include "Setting.h"
#include "shared/Point3.h"
#include "types/NiPlane.h"
#include "types/NiFrustumPlanes.h"
#include "types/BSOcclusionShape.h"
#include "types/BSOcclusionPlane.h"
#include "types/NiRTTI.h"

// @f4 0x141cc9a10  bsmain/BSOcclusionPlane.cpp:89
namespace ns_BSOcclusionPlane_CreateClone {
// BSOcclusionPlane_CreateClone: BSOcclusionPlane, virtual function slot 26 (RTTI).
// Clone an occlusion plane: allocate and construct a new one, copy the
// source data into it, then carry over the pointer field and set the flag.

extern char MemoryManager_Instance_cbuffer[];
extern BSSpinLock MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, BSSpinLock* lock);
void* MemoryManager_Allocate(void* manager, uint32_t size, uint32_t align, bool aligned);
void* BSOcclusionPlane_ctor(void* object);
void BSOcclusionShape_CopyMembers(void* self, void* object, void* arg);

struct BSOcclusionPlane {
    char pad[0x54];
    bool bDirtyVertices;
    char pad2[0xb];
    void* link;
};

void* BSOcclusionPlane_CreateClone(BSOcclusionPlane* self, void* arCloneData)
{
    if (MemoryManager_Instance_uiinitFence.owningThread != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* storage = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x130, 0x10, true);
    BSOcclusionPlane* pobj;
    if (storage)
        pobj = static_cast<BSOcclusionPlane*>(BSOcclusionPlane_ctor(storage));
    else
        pobj = 0;

    BSOcclusionShape_CopyMembers(self, pobj, arCloneData);
    void* link = self->link;
    pobj->link = link;
    pobj->bDirtyVertices = true;
    return pobj;
}
}   // namespace ns_BSOcclusionPlane_CreateClone

// @f4 0x141cc9ab0  bsmain/BSOcclusionPlane.cpp:101
namespace ns_BSOcclusionPlane_CopyMembers {
struct BSOcclusionPlane;
struct Arg1;

struct BSOcclusionPlane
{
	char pad00[0x60];
	unsigned __int64 kHalfExtents;
    void CopyMembers(Arg1* apArg1);
};

struct Arg1
{
	char pad00[0x54];
	unsigned char bDirtyVertices;
	char pad55[0xb];
	unsigned __int64 kHalfExtents;
};

void BSOcclusionShape_CopyMembers();

void BSOcclusionPlane::CopyMembers(Arg1* pDest)
{
	BSOcclusionShape_CopyMembers();
	unsigned __int64 u602 = kHalfExtents;
	pDest->bDirtyVertices = 1;
	pDest->kHalfExtents = u602;
}
}   // namespace ns_BSOcclusionPlane_CopyMembers

// @f4 0x141cc9d20  bsmain/BSOcclusionPlane.cpp:112
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS





static inline __m128 packed(NiPoint3 p) {
    // The cached corners use only the three spatial components.
    __m128 value;
    value.m128_f32[0] = p.x;
    value.m128_f32[1] = p.y;
    value.m128_f32[2] = p.z;
    return value;
}

static inline NiPoint3A subtractOffset(const NiPoint3A &center, NiPoint3 offset) {
    return NiPoint3A(_mm_sub_ps(center, packed(offset)));
}

static inline NiPoint3A addOffset(const NiPoint3A &center, NiPoint3 offset) {
    return NiPoint3A(_mm_add_ps(center, packed(offset)));
}

static inline NiPoint3 rotateOffset(const NiMatrix3 &matrix, const NiPoint3 &point) {
    NiPoint3 result;
    const float xFromWidth = matrix.m_pEntry[0].v.x * point.x;
    result.x = xFromWidth + matrix.m_pEntry[1].v.x * point.y + matrix.m_pEntry[2].v.x * point.z;
    const float yFromWidth = matrix.m_pEntry[0].v.y * point.x;
    result.y = yFromWidth + matrix.m_pEntry[1].v.y * point.y + matrix.m_pEntry[2].v.y * point.z;
    const float zFromWidth = matrix.m_pEntry[0].v.z * point.x;
    result.z = zFromWidth + matrix.m_pEntry[1].v.z * point.y + matrix.m_pEntry[2].v.z * point.z;
    return result;
}

// src: PC_PDB_2019 0x141cc9d20
void BSOcclusionPlane::UpdateVertices() {
    if (bDirtyVertices) {
        NiPoint3 localWidth(kHalfExtents.x, 0.0f, 0.0f);
        NiPoint3 localHeight(0.0f, 0.0f, kHalfExtents.y);
        NiPoint3 width = rotateOffset(kRotation, localWidth);
        NiPoint3 height = rotateOffset(kRotation, localHeight);
        NiPoint3 kXpZ = width + height;
        NiPoint3 kXmZ = width - height;
        kCachedVertices[3] = subtractOffset(kCenter, kXmZ);
        kCachedVertices[2] = subtractOffset(kCenter, kXpZ);
        kCachedVertices[1] = addOffset(kCenter, kXmZ);
        kCachedVertices[0] = addOffset(kCenter, kXpZ);
        bDirtyVertices = false;
    }
}
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x141cc9fa0  bsmain/BSOcclusionPlane.cpp:151
namespace ns_BSOcclusionPlane_GetVertices {
class BSOcclusionPlane;
class NiPoint3;
extern "C" void BSOcclusionPlane_UpdateVertices(void* self);
extern "C" void* imp_memcpy_s;

extern "C" int BSOcclusionPlane_GetVertices(BSOcclusionPlane* self, NiPoint3* apPoints)
{
    BSOcclusionPlane_UpdateVertices(self);
    return reinterpret_cast<int(__cdecl*)(void*, size_t, const void*, size_t)>(imp_memcpy_s)(apPoints, 0x30, reinterpret_cast<uint8_t*>(self) + 0xD8, 0x30);
}
}   // namespace ns_BSOcclusionPlane_GetVertices

// @f4 0x141cc9fe0  bsmain/BSOcclusionPlane.cpp:165
namespace ns_BSOcclusionPlane_GetAdjustedVertices {

struct BSOcclusionPlane
{
	char pad00[0xd8];
	NiPoint3 kCachedVertices[4];	// d8

	void BSOcclusionPlane_UpdateVertices(NiPoint3* out, const NiPoint3& origin);
	void BSOcclusionPlane_GetAdjustedVertices(NiPoint3* out, const NiPoint3& origin);
};

// Refreshes the shape, then writes its four corners relative to origin.
void BSOcclusionPlane::BSOcclusionPlane_GetAdjustedVertices(NiPoint3* apPoints, const NiPoint3& aAdjust)
{
	BSOcclusionPlane_UpdateVertices(apPoints, aAdjust);
	apPoints[0] = kCachedVertices[0] - aAdjust;
	apPoints[1] = kCachedVertices[1] - aAdjust;
	apPoints[2] = kCachedVertices[2] - aAdjust;
	apPoints[3] = kCachedVertices[3] - aAdjust;
}
}   // namespace ns_BSOcclusionPlane_GetAdjustedVertices

// @f4 0x141cca0f0  bsmain/BSOcclusionPlane.cpp:180
namespace ns_BSOcclusionPlane_UpdateFrustumPlanes {

struct NiPlane {
    NiPoint3 m_kNormal;
    float m_fConstant;

    NiPlane& operator=(const NiPlane& other) {
        m_kNormal.x = other.m_kNormal.x;
        m_kNormal.y = other.m_kNormal.y;
        m_kNormal.z = other.m_kNormal.z;
        m_fConstant = other.m_fConstant;
        return *this;
    }
};
NiPlane NiPlane_ctor_NiPoint3_2(const NiPoint3&, const NiPoint3&, const NiPoint3&);

struct NiFrustumPlanes {
    enum Plane { Near, Far, Left, Right, Top, Bottom };
    NiPlane m_akCullingPlanes[6];
    uint32_t m_uiActivePlanes, m_uiBasePlaneStates;
    uint8_t padding[8];
    void DisablePlane(Plane index) { m_uiActivePlanes &= ~(1u << index); }
};
struct BSOcclusionPlane {
    uint8_t shapeState[0x60];
    float kHalfExtents[2];
    NiFrustumPlanes kCachedPlanes;
    NiPoint3 kCachedVertices[4];
    bool bDisabledPlanes[4];

    void UpdateFrustum(const NiPoint3& eye);
};
void BSOcclusionPlane_UpdateVertices(BSOcclusionPlane*);

// src: BSOcclusionPlane RTTI, CommonLibF4 frustum layout and the eye-facing plane construction.
void BSOcclusionPlane::UpdateFrustum(const NiPoint3& akViewPoint)
{
    BSOcclusionPlane_UpdateVertices(this);
    NiPoint3 kPoints[4];
    memcpy_s(kPoints, sizeof(kPoints), kCachedVertices, sizeof(kCachedVertices));
    kCachedPlanes.m_uiActivePlanes = 0x3f;
    NiPlane koccplane = NiPlane_ctor_NiPoint3_2(kPoints[0], kPoints[1], kPoints[2]);
    if (koccplane.m_kNormal.Dot(akViewPoint) - koccplane.m_fConstant > 0.0f) {
        kCachedPlanes.m_akCullingPlanes[NiFrustumPlanes::Near] = NiPlane_ctor_NiPoint3_2(kPoints[1], kPoints[0], kPoints[2]);
        kCachedPlanes.DisablePlane(NiFrustumPlanes::Far);
        kCachedPlanes.m_akCullingPlanes[NiFrustumPlanes::Left] = NiPlane_ctor_NiPoint3_2(kPoints[1], kPoints[0], akViewPoint);
        kCachedPlanes.m_akCullingPlanes[NiFrustumPlanes::Right] = NiPlane_ctor_NiPoint3_2(kPoints[3], kPoints[2], akViewPoint);
        kCachedPlanes.m_akCullingPlanes[NiFrustumPlanes::Top] = NiPlane_ctor_NiPoint3_2(kPoints[0], kPoints[3], akViewPoint);
        kCachedPlanes.m_akCullingPlanes[NiFrustumPlanes::Bottom] = NiPlane_ctor_NiPoint3_2(kPoints[2], kPoints[1], akViewPoint);
    } else {
        kCachedPlanes.m_akCullingPlanes[NiFrustumPlanes::Near] = NiPlane_ctor_NiPoint3_2(kPoints[0], kPoints[1], kPoints[2]);
        kCachedPlanes.DisablePlane(NiFrustumPlanes::Far);
        kCachedPlanes.m_akCullingPlanes[NiFrustumPlanes::Left] = NiPlane_ctor_NiPoint3_2(kPoints[0], kPoints[1], akViewPoint);
        kCachedPlanes.m_akCullingPlanes[NiFrustumPlanes::Right] = NiPlane_ctor_NiPoint3_2(kPoints[2], kPoints[3], akViewPoint);
        kCachedPlanes.m_akCullingPlanes[NiFrustumPlanes::Top] = NiPlane_ctor_NiPoint3_2(kPoints[3], kPoints[0], akViewPoint);
        kCachedPlanes.m_akCullingPlanes[NiFrustumPlanes::Bottom] = NiPlane_ctor_NiPoint3_2(kPoints[1], kPoints[2], akViewPoint);
    }

    if (bDisabledPlanes[0] == true) kCachedPlanes.DisablePlane(NiFrustumPlanes::Left);
    if (bDisabledPlanes[1] == true) kCachedPlanes.DisablePlane(NiFrustumPlanes::Right);
    if (bDisabledPlanes[2] == true) kCachedPlanes.DisablePlane(NiFrustumPlanes::Top);
    if (bDisabledPlanes[3] == true) kCachedPlanes.DisablePlane(NiFrustumPlanes::Bottom);
}
}   // namespace ns_BSOcclusionPlane_UpdateFrustumPlanes

// @f4 0x141cca3b0  bsmain/BSOcclusionPlane.cpp:241
uint64_t BSOcclusionPlane_UpdateFrustumPlanes();

uint32_t BSOcclusionPlane_GetFrustumPlanes_NiFrustumPlanes(BSOcclusionPlane* self, uint64_t akViewPoint, NiFrustumPlanes* akPlanes)
{
    BSOcclusionPlane_UpdateFrustumPlanes();
    const uint32_t value2 = *reinterpret_cast<uint32_t*>(&self->kCachedPlanes.m_akCullingPlanes[0].m_kNormal.x);
    *reinterpret_cast<uint32_t*>(&akPlanes->m_akCullingPlanes[0].m_kNormal.x) = value2;
    const uint32_t value4 = *reinterpret_cast<uint32_t*>(&self->kCachedPlanes.m_akCullingPlanes[0].m_kNormal.y);
    *reinterpret_cast<uint32_t*>(&akPlanes->m_akCullingPlanes[0].m_kNormal.y) = value4;
    const uint32_t value6 = *reinterpret_cast<uint32_t*>(&self->kCachedPlanes.m_akCullingPlanes[0].m_kNormal.z);
    *reinterpret_cast<uint32_t*>(&akPlanes->m_akCullingPlanes[0].m_kNormal.z) = value6;
    const uint32_t value8 = *reinterpret_cast<uint32_t*>(&self->kCachedPlanes.m_akCullingPlanes[0].m_fConstant);
    *reinterpret_cast<uint32_t*>(&akPlanes->m_akCullingPlanes[0].m_fConstant) = value8;
    const uint32_t value10 = *reinterpret_cast<uint32_t*>(&self->kCachedPlanes.m_akCullingPlanes[1].m_kNormal.x);
    *reinterpret_cast<uint32_t*>(&akPlanes->m_akCullingPlanes[1].m_kNormal.x) = value10;
    const uint32_t value12 = *reinterpret_cast<uint32_t*>(&self->kCachedPlanes.m_akCullingPlanes[1].m_kNormal.y);
    *reinterpret_cast<uint32_t*>(&akPlanes->m_akCullingPlanes[1].m_kNormal.y) = value12;
    const uint32_t value14 = *reinterpret_cast<uint32_t*>(&self->kCachedPlanes.m_akCullingPlanes[1].m_kNormal.z);
    *reinterpret_cast<uint32_t*>(&akPlanes->m_akCullingPlanes[1].m_kNormal.z) = value14;
    const uint32_t value16 = *reinterpret_cast<uint32_t*>(&self->kCachedPlanes.m_akCullingPlanes[1].m_fConstant);
    *reinterpret_cast<uint32_t*>(&akPlanes->m_akCullingPlanes[1].m_fConstant) = value16;
    const uint32_t value18 = *reinterpret_cast<uint32_t*>(&self->kCachedPlanes.m_akCullingPlanes[2].m_kNormal.x);
    *reinterpret_cast<uint32_t*>(&akPlanes->m_akCullingPlanes[2].m_kNormal.x) = value18;
    const uint32_t value20 = *reinterpret_cast<uint32_t*>(&self->kCachedPlanes.m_akCullingPlanes[2].m_kNormal.y);
    *reinterpret_cast<uint32_t*>(&akPlanes->m_akCullingPlanes[2].m_kNormal.y) = value20;
    const uint32_t value22 = *reinterpret_cast<uint32_t*>(&self->kCachedPlanes.m_akCullingPlanes[2].m_kNormal.z);
    *reinterpret_cast<uint32_t*>(&akPlanes->m_akCullingPlanes[2].m_kNormal.z) = value22;
    const uint32_t value24 = *reinterpret_cast<uint32_t*>(&self->kCachedPlanes.m_akCullingPlanes[2].m_fConstant);
    *reinterpret_cast<uint32_t*>(&akPlanes->m_akCullingPlanes[2].m_fConstant) = value24;
    const uint32_t value26 = *reinterpret_cast<uint32_t*>(&self->kCachedPlanes.m_akCullingPlanes[3].m_kNormal.x);
    *reinterpret_cast<uint32_t*>(&akPlanes->m_akCullingPlanes[3].m_kNormal.x) = value26;
    const uint32_t value28 = *reinterpret_cast<uint32_t*>(&self->kCachedPlanes.m_akCullingPlanes[3].m_kNormal.y);
    *reinterpret_cast<uint32_t*>(&akPlanes->m_akCullingPlanes[3].m_kNormal.y) = value28;
    const uint32_t value30 = *reinterpret_cast<uint32_t*>(&self->kCachedPlanes.m_akCullingPlanes[3].m_kNormal.z);
    *reinterpret_cast<uint32_t*>(&akPlanes->m_akCullingPlanes[3].m_kNormal.z) = value30;
    const uint32_t value32 = *reinterpret_cast<uint32_t*>(&self->kCachedPlanes.m_akCullingPlanes[3].m_fConstant);
    *reinterpret_cast<uint32_t*>(&akPlanes->m_akCullingPlanes[3].m_fConstant) = value32;
    const uint32_t value34 = *reinterpret_cast<uint32_t*>(&self->kCachedPlanes.m_akCullingPlanes[4].m_kNormal.x);
    *reinterpret_cast<uint32_t*>(&akPlanes->m_akCullingPlanes[4].m_kNormal.x) = value34;
    const uint32_t value36 = *reinterpret_cast<uint32_t*>(&self->kCachedPlanes.m_akCullingPlanes[4].m_kNormal.y);
    *reinterpret_cast<uint32_t*>(&akPlanes->m_akCullingPlanes[4].m_kNormal.y) = value36;
    const uint32_t value38 = *reinterpret_cast<uint32_t*>(&self->kCachedPlanes.m_akCullingPlanes[4].m_kNormal.z);
    *reinterpret_cast<uint32_t*>(&akPlanes->m_akCullingPlanes[4].m_kNormal.z) = value38;
    const uint32_t value40 = *reinterpret_cast<uint32_t*>(&self->kCachedPlanes.m_akCullingPlanes[4].m_fConstant);
    *reinterpret_cast<uint32_t*>(&akPlanes->m_akCullingPlanes[4].m_fConstant) = value40;
    const uint32_t value42 = *reinterpret_cast<uint32_t*>(&self->kCachedPlanes.m_akCullingPlanes[5].m_kNormal.x);
    *reinterpret_cast<uint32_t*>(&akPlanes->m_akCullingPlanes[5].m_kNormal.x) = value42;
    const uint32_t value44 = *reinterpret_cast<uint32_t*>(&self->kCachedPlanes.m_akCullingPlanes[5].m_kNormal.y);
    *reinterpret_cast<uint32_t*>(&akPlanes->m_akCullingPlanes[5].m_kNormal.y) = value44;
    const uint32_t value46 = *reinterpret_cast<uint32_t*>(&self->kCachedPlanes.m_akCullingPlanes[5].m_kNormal.z);
    *reinterpret_cast<uint32_t*>(&akPlanes->m_akCullingPlanes[5].m_kNormal.z) = value46;
    const uint32_t value48 = *reinterpret_cast<uint32_t*>(&self->kCachedPlanes.m_akCullingPlanes[5].m_fConstant);
    *reinterpret_cast<uint32_t*>(&akPlanes->m_akCullingPlanes[5].m_fConstant) = value48;
    const uint32_t value50 = self->kCachedPlanes.m_uiActivePlanes;
    akPlanes->m_uiActivePlanes = value50;
    const uint32_t value52 = self->kCachedPlanes.m_uiBasePlaneStates;
    akPlanes->m_uiBasePlaneStates = value52;
    const uint32_t value54 = self->kCachedPlanes.m_Pad[0];
    akPlanes->m_Pad[0] = value54;
    const uint32_t value56 = self->kCachedPlanes.m_Pad[1];
    akPlanes->m_Pad[1] = value56;
    return value56;
}

// @f4 0x141cca4c0  bsmain/BSOcclusionPlane.cpp:252
namespace ns_BSOcclusionPlane_GetFrustumPlanes {
struct BSOcclusionPlane;


struct BSOcclusionPlane
{
	char pad00[0x68];
	NiFrustumPlanes kCachedPlanes;
    void* GetFrustumPlanes();
};

void BSOcclusionPlane_UpdateFrustumPlanes();

void* BSOcclusionPlane::GetFrustumPlanes()
{
	BSOcclusionPlane_UpdateFrustumPlanes();
	return &kCachedPlanes;
}
}   // namespace ns_BSOcclusionPlane_GetFrustumPlanes

// @f4 0x141cca600  bsmain/BSOcclusionPlane.cpp:303
namespace ns_BSOcclusionPlane_WithinAdjustedFrustum {
extern char BSOcclusionShape_kAdjustedViewPlanes[];
extern void BSOcclusionPlane_GetAdjustedVertices(void* object, char* key, void* source);
extern void BSOcclusionShape_TestQuadVisible(void* table, char* key, void* entry);

// src: reasoned name (builds a key from the source, then registers the object's entry at +0x108 under it)
void BSOcclusionPlane_WithinAdjustedFrustum(char* object, void* aViewPos)
{
    char kpoints[0x30];
    BSOcclusionPlane_GetAdjustedVertices(object, kpoints, aViewPos);
    BSOcclusionShape_TestQuadVisible(BSOcclusionShape_kAdjustedViewPlanes, kpoints, object + 0x108);
}
}   // namespace ns_BSOcclusionPlane_WithinAdjustedFrustum

// @f4 0x141cca640  bsmain/BSOcclusionPlane.cpp:321
namespace ns_BSOcclusionPlane_WithinFrustumFullTest {
struct NiPlane {
    NiPoint3 m_kNormal;
    float m_fConstant;
    float distance(const NiPoint3 &point) const {
        return m_kNormal.x * point.x + m_kNormal.y * point.y + m_kNormal.z * point.z - m_fConstant;
    }
};
struct NiFrustumPlanes {
    NiPlane m_akCullingPlanes[6];
    unsigned m_uiActivePlanes;
};
struct BSOcclusionPlane {
    void *vtable;
    unsigned referenceCount, flags;
    __m128 center;
    float rotation[3][4];
    unsigned identifier;
    bool cornersDirty;
    void *parent;
    float halfWidth, halfHeight;
    NiFrustumPlanes frustum;
    unsigned planeMask;
    void *portal;
    NiPoint3 corners[4];
    bool clippedEdges[4];
    bool WithinFrustumFullTest(const NiFrustumPlanes &frustum);
};
extern void BSOcclusionPlane_UpdateVertices(BSOcclusionPlane *plane);

// src: The BSOcclusionPlane corner cache supplies the four vertices.
bool BSOcclusionPlane::WithinFrustumFullTest(const NiFrustumPlanes &aPlanes) {
    BSOcclusionPlane_UpdateVertices(this);
    NiPoint3 kpoints[4];
    memcpy_s(kpoints, sizeof(kpoints), this->corners, sizeof(kpoints));
    const unsigned &active = aPlanes.m_uiActivePlanes;
    unsigned outside[4];
    outside[0] = outside[1] = outside[2] = outside[3] = 0;
    bool bvis = true;
    for (int i = 0; i < 6; ++i) {
        if (active & (1u << i)) {
            bool ballneg = true;
            for (int j = 0; j < 4; ++j) {
                float side = aPlanes.m_akCullingPlanes[i].distance(kpoints[j]);
                if (side >= 0.0f)
                    ballneg = false;
                else
                    outside[j] |= 1u << i;
            }
            if (ballneg)
                bvis = false;
        }
    }
    clippedEdges[0] = (outside[0] & outside[1]) != 0;
    clippedEdges[1] = (outside[2] & outside[3]) != 0;
    clippedEdges[2] = (outside[0] & outside[3]) != 0;
    clippedEdges[3] = (outside[1] & outside[2]) != 0;
    return bvis;
}
}   // namespace ns_BSOcclusionPlane_WithinFrustumFullTest

// @f4 0x141cca8a0  bsmain/BSOcclusionPlane.cpp:437
namespace ns_BSOcclusionPlane_CompletelyWithinFrustum {
// Plane: unit normal and distance from the origin (NiPlane).
struct NiPlane
{
    Point3 m_kNormal;
    float m_fConstant;  // 0x0c

    float DistanceTo(const Point3& point) const { return m_kNormal.x * point.x + m_kNormal.y * point.y + m_kNormal.z * point.z - m_fConstant; }
    bool IsOnInnerSide(const Point3& point) const { return DistanceTo(point) >= 0.0f; }
};

// Culling frustum: six planes and the mask of the ones in use.
struct NiFrustumPlanes
{
    NiPlane m_akCullingPlanes[6];
    uint32_t m_uiActivePlanes;  // 0x60
};

// Bounded object whose four corner points are kept up to date on demand.
struct BSOcclusionPlane
{
    uint8_t headerData[0xd8];
    Point3 kCachedVertices[4];  // 0xd8

    bool BSOcclusionPlane_CompletelyWithinFrustum(const NiFrustumPlanes& frustum);
};

void BSOcclusionPlane_UpdateVertices(BSOcclusionPlane* bounds);

// True when all four corners lie on the inner side of every active plane.
bool BSOcclusionPlane::BSOcclusionPlane_CompletelyWithinFrustum(const NiFrustumPlanes& aPlanes)
{
    BSOcclusionPlane_UpdateVertices(this);
    Point3 kpoints[4];
    memcpy_s(kpoints, sizeof(kpoints), kCachedVertices, sizeof(kpoints));
    for (int i = 0; i < 6; ++i)
    {
        if (aPlanes.m_uiActivePlanes & (1 << i))
        {
            const NiPlane& plane = aPlanes.m_akCullingPlanes[i];
            for (int j = 0; j < 4; ++j)
            {
                if (!plane.IsOnInnerSide(kpoints[j]))
                    return false;
            }
        }
    }
    return true;
}
}   // namespace ns_BSOcclusionPlane_CompletelyWithinFrustum

// @f4 0x141ccaf40  bsmain/BSOcclusionPlane.cpp:654
struct BSOcclusionPlane_GetJoinedPlaneType_Struct
{
    uint8_t unk000[0x110];
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
};

extern "C" uint32_t BSOcclusionPlane_GetJoinedPlaneType(BSOcclusionPlane_GetJoinedPlaneType_Struct* self)
{
    if (self->unk110 != 0 || self->unk120 != 0) {
        return BSOcclusionPlane::BSOP_LINKTYPE_CHILD;
    }
    if (self->unk118 != 0 || self->unk128 != 0) {
        return BSOcclusionPlane::BSOP_LINKTYPE_PARENT;
    }
    return BSOcclusionPlane::BSOP_LINKTYPE_NONE;
}

// @f4 0x141ccaf80  bsmain/BSOcclusionPlane.cpp:75
class BSPortal;

bool BSOcclusionPlane_GetIsPlane(const BSPortal*)
{
    return true;
}

// @f4 0x141ccaf90  bsmain/BSOcclusionPlane.cpp:78
namespace ns_BSOcclusionPlane_GetIsBox {
class BSPortal;

bool BSOcclusionPlane_GetIsBox(const BSPortal*)
{
    return false;
}
}   // namespace ns_BSOcclusionPlane_GetIsBox

// @f4 0x141ccafa0
extern "C" void* NiRefObject_vftable;
extern "C" volatile long NiRefObject_ms_uiObjects;
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);

extern "C" void* BSOcclusionPlane_scalar_deleting_dtor(void* self, uint8_t flags)
{
    *(void**)self = &NiRefObject_vftable;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, true);
    }
    return self;
}

// @f4 0x141ccb000  bsmain/BSOcclusionPlane.h:50
extern const NiRTTI BSOcclusionPlane_ms_RTTI;


// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSOcclusionPlane::GetRTTI() const
{
    return &BSOcclusionPlane_ms_RTTI;
}

// @f4 0x141ccb010  gamebryo/corelibs/nimain/NiMatrix3.inl:181


// NiMatrix3::GetRow  // src: PDB 1.10.155
void NiMatrix3_GetRow_BSOcclusionPlane(NiMatrix3* pThis, unsigned int uiRow, float* pRow)
{
    *pRow = *(&pThis->m_pEntry[0].v.x + uiRow);
    pRow[1] = *(&pThis->m_pEntry[1].v.x + uiRow);
    pRow[2] = *(&pThis->m_pEntry[2].v.x + uiRow);
}

// @f4 0x141ccb030  bsmain/BSOcclusionPlane.h:75
// lea rax, [rcx + 0x60]. // src: reasoned name

void* BSOcclusionPlane_QHalfExtents(void* self)
{
    return (char*)self + 0x60;
}

// @f4 0x142af4ae0  bsmain/BSOcclusionPlane.cpp:27
namespace ns_init_BSOcclusionPlane_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSOcclusionPlane_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSOcclusionPlane type by name.  src: STRING "BSOcclusionPlane"
void init_BSOcclusionPlane_ms_RTTI()
{
    NiRTTI_ctor(&BSOcclusionPlane_ms_RTTI, "BSOcclusionPlane", &NiObject_ms_RTTI);
}
}   // namespace ns_init_BSOcclusionPlane_ms_RTTI

// @f4 0x142af4b00  bsmain/BSOcclusionPlane.cpp:32


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bFadePortals;   // INISetting "bFadePortals:LOD"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bFadePortals();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bFadePortals:LOD": registers it with the INISettingCollection.
// src: STRING "bFadePortals:LOD" (the key of the setting at bFadePortals)
void InitINISetting_bFadePortals_LOD()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bFadePortals);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bFadePortals);
}

// @f4 0x142bfe620
namespace ns_atexit_bFadePortals {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* bFadePortals;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bFadePortals:LOD" (the key of the setting at bFadePortals)
void DestroyINISetting_bFadePortals_LOD()
{
	bFadePortals = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bFadePortals));
	Setting_dtor(&bFadePortals);
}
}   // namespace ns_atexit_bFadePortals

// @f4 0x142bfe660


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fPortalFadeMultiplier;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fPortalFadeMultiplier:LOD" (the key of the setting at fPortalFadeMultiplier)
void DestroyINISetting_fPortalFadeMultiplier_LOD()
{
	fPortalFadeMultiplier = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fPortalFadeMultiplier));
	Setting_dtor(&fPortalFadeMultiplier);
}
