// Functions of bsmain/BSOcclusionPlane in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include <stdint.h>
#include <string.h>
#include "NiRefObject.h"
#include "BSTArray.h"
#include <new>
#include "NiPoint3.h"

// @f4 0x141cc9a10
namespace ns_BSOcclusionPlane_CreateClone {
// BSOcclusionPlane_CreateClone: BSOcclusionPlane, virtual function slot 26 (RTTI).
// Clone an occlusion plane: allocate and construct a new one, copy the
// source data into it, then carry over the pointer field and set the flag.

extern char MemoryManager_Instance_cbuffer[];
extern BSSpinLock MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, BSSpinLock* lock);
void* MemoryManager_Allocate(void* manager, uint32_t size, uint32_t align, bool aligned);
void* BSOcclusionPlane_ctor_void(void* object);
void BSOcclusionShape_CopyMembers(void* self, void* object, void* arg);

struct BSOcclusionPlane {
    char pad[0x54];
    bool enabled;
    char pad2[0xb];
    void* link;
};

void* BSOcclusionPlane_CreateClone(BSOcclusionPlane* self, void* arg)
{
    if (MemoryManager_Instance_uiinitFence.owningThread != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* storage = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x130, 0x10, true);
    BSOcclusionPlane* result;
    if (storage)
        result = static_cast<BSOcclusionPlane*>(BSOcclusionPlane_ctor_void(storage));
    else
        result = 0;

    BSOcclusionShape_CopyMembers(self, result, arg);
    void* link = self->link;
    result->link = link;
    result->enabled = true;
    return result;
}
}   // namespace ns_BSOcclusionPlane_CreateClone

// @f4 0x141cc9ab0
namespace ns_BSOcclusionPlane_CopyMembers {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x60];
	unsigned __int64 u60;
};

struct Arg1
{
	char pad00[0x54];
	unsigned char u54;
	char pad55[0xb];
	unsigned __int64 u60;
};

void BSOcclusionShape_CopyMembers();

void BSOcclusionPlane_CopyMembers(Object* apThis, Arg1* apArg1)
{
	BSOcclusionShape_CopyMembers();
	unsigned __int64 v0 = apThis->u60;
	apArg1->u54 = 1;
	apArg1->u60 = v0;
}
}   // namespace ns_BSOcclusionPlane_CopyMembers

// @f4 0x141cc9fa0
namespace ns_BSOcclusionPlane_GetVertices {
extern "C" void BSOcclusionPlane_UpdateVertices(void* self);
extern "C" void* imp_memcpy_s;

extern "C" int BSOcclusionPlane_GetVertices(void* self, void* dest)
{
    BSOcclusionPlane_UpdateVertices(self);
    return reinterpret_cast<int(__cdecl*)(void*, size_t, const void*, size_t)>(imp_memcpy_s)(dest, 0x30, reinterpret_cast<uint8_t*>(self) + 0xD8, 0x30);
}
}   // namespace ns_BSOcclusionPlane_GetVertices

// @f4 0x141cc9fe0
namespace ns_BSOcclusionPlane_GetAdjustedVertices {
struct Point3
{
	float x;
	float y;
	float z;

	Point3 operator-(const Point3& other) const
	{
		Point3 result;
		result.x = x - other.x;
		result.y = y - other.y;
		result.z = z - other.z;
		return result;
	}
};

struct CornerShape
{
	char pad00[0xd8];
	Point3 corners[4];	// d8

	void BSOcclusionPlane_UpdateVertices(Point3* out, const Point3& origin);
	void BSOcclusionPlane_GetAdjustedVertices(Point3* out, const Point3& origin);
};

// Refreshes the shape, then writes its four corners relative to origin.
void CornerShape::BSOcclusionPlane_GetAdjustedVertices(Point3* out, const Point3& origin)
{
	BSOcclusionPlane_UpdateVertices(out, origin);
	out[0] = corners[0] - origin;
	out[1] = corners[1] - origin;
	out[2] = corners[2] - origin;
	out[3] = corners[3] - origin;
}
}   // namespace ns_BSOcclusionPlane_GetAdjustedVertices

// @f4 0x141cca0f0
namespace ns_BSOcclusionPlane_UpdateFrustumPlanes {
struct NiPoint3 {
    float x, y, z;
    float Dot(const NiPoint3& p) const {
        return x * p.x + y * p.y + z * p.z;
    }
};

struct NiPlane {
    NiPoint3 normal;
    float constant;

    NiPlane& operator=(const NiPlane& other) {
        normal.x = other.normal.x;
        normal.y = other.normal.y;
        normal.z = other.normal.z;
        constant = other.constant;
        return *this;
    }
};
NiPlane NiPlane_ctor_NiPoint3_NiPoint3_NiPoint3(const NiPoint3&, const NiPoint3&, const NiPoint3&);

struct NiFrustumPlanes {
    enum Plane { Near, Far, Left, Right, Top, Bottom };
    NiPlane planes[6];
    uint32_t activePlanes, basePlaneStates;
    uint8_t padding[8];
    void DisablePlane(Plane index) { activePlanes &= ~(1u << index); }
};
struct BSOcclusionPlane {
    uint8_t shapeState[0x60];
    float halfExtents[2];
    NiFrustumPlanes frustum;
    NiPoint3 cachedVertices[4];
    bool disabledPlanes[4];

    void UpdateFrustum(const NiPoint3& eye);
};
void BSOcclusionPlane_UpdateVertices(BSOcclusionPlane*);

// src: BSOcclusionPlane RTTI, CommonLibF4 frustum layout and the eye-facing plane construction.
void BSOcclusionPlane::UpdateFrustum(const NiPoint3& eye)
{
    BSOcclusionPlane_UpdateVertices(this);
    NiPoint3 corner[4];
    memcpy_s(corner, sizeof(corner), cachedVertices, sizeof(cachedVertices));
    frustum.activePlanes = 0x3f;
    NiPlane face = NiPlane_ctor_NiPoint3_NiPoint3_NiPoint3(corner[0], corner[1], corner[2]);
    if (face.normal.Dot(eye) - face.constant > 0.0f) {
        frustum.planes[NiFrustumPlanes::Near] = NiPlane_ctor_NiPoint3_NiPoint3_NiPoint3(corner[1], corner[0], corner[2]);
        frustum.DisablePlane(NiFrustumPlanes::Far);
        frustum.planes[NiFrustumPlanes::Left] = NiPlane_ctor_NiPoint3_NiPoint3_NiPoint3(corner[1], corner[0], eye);
        frustum.planes[NiFrustumPlanes::Right] = NiPlane_ctor_NiPoint3_NiPoint3_NiPoint3(corner[3], corner[2], eye);
        frustum.planes[NiFrustumPlanes::Top] = NiPlane_ctor_NiPoint3_NiPoint3_NiPoint3(corner[0], corner[3], eye);
        frustum.planes[NiFrustumPlanes::Bottom] = NiPlane_ctor_NiPoint3_NiPoint3_NiPoint3(corner[2], corner[1], eye);
    } else {
        frustum.planes[NiFrustumPlanes::Near] = NiPlane_ctor_NiPoint3_NiPoint3_NiPoint3(corner[0], corner[1], corner[2]);
        frustum.DisablePlane(NiFrustumPlanes::Far);
        frustum.planes[NiFrustumPlanes::Left] = NiPlane_ctor_NiPoint3_NiPoint3_NiPoint3(corner[0], corner[1], eye);
        frustum.planes[NiFrustumPlanes::Right] = NiPlane_ctor_NiPoint3_NiPoint3_NiPoint3(corner[2], corner[3], eye);
        frustum.planes[NiFrustumPlanes::Top] = NiPlane_ctor_NiPoint3_NiPoint3_NiPoint3(corner[3], corner[0], eye);
        frustum.planes[NiFrustumPlanes::Bottom] = NiPlane_ctor_NiPoint3_NiPoint3_NiPoint3(corner[1], corner[2], eye);
    }

    if (disabledPlanes[0] == true) frustum.DisablePlane(NiFrustumPlanes::Left);
    if (disabledPlanes[1] == true) frustum.DisablePlane(NiFrustumPlanes::Right);
    if (disabledPlanes[2] == true) frustum.DisablePlane(NiFrustumPlanes::Top);
    if (disabledPlanes[3] == true) frustum.DisablePlane(NiFrustumPlanes::Bottom);
}
}   // namespace ns_BSOcclusionPlane_UpdateFrustumPlanes

// @f4 0x141cca3b0
namespace ns_BSOcclusionPlane_GetFrustumPlanes_NiPoint3_NiFrustumPlanes {
uint64_t BSOcclusionPlane_UpdateFrustumPlanes();

uint32_t BSOcclusionPlane_GetFrustumPlanes_NiPoint3_NiFrustumPlanes(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    BSOcclusionPlane_UpdateFrustumPlanes();
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x68);
    *reinterpret_cast<uint32_t*>(arg3) = value2;
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg1 + 0x6c);
    *reinterpret_cast<uint32_t*>(arg3 + 0x4) = value4;
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(arg1 + 0x70);
    *reinterpret_cast<uint32_t*>(arg3 + 0x8) = value6;
    const uint32_t value8 = *reinterpret_cast<const uint32_t*>(arg1 + 0x74);
    *reinterpret_cast<uint32_t*>(arg3 + 0xc) = value8;
    const uint32_t value10 = *reinterpret_cast<const uint32_t*>(arg1 + 0x78);
    *reinterpret_cast<uint32_t*>(arg3 + 0x10) = value10;
    const uint32_t value12 = *reinterpret_cast<const uint32_t*>(arg1 + 0x7c);
    *reinterpret_cast<uint32_t*>(arg3 + 0x14) = value12;
    const uint32_t value14 = *reinterpret_cast<const uint32_t*>(arg1 + 0x80);
    *reinterpret_cast<uint32_t*>(arg3 + 0x18) = value14;
    const uint32_t value16 = *reinterpret_cast<const uint32_t*>(arg1 + 0x84);
    *reinterpret_cast<uint32_t*>(arg3 + 0x1c) = value16;
    const uint32_t value18 = *reinterpret_cast<const uint32_t*>(arg1 + 0x88);
    *reinterpret_cast<uint32_t*>(arg3 + 0x20) = value18;
    const uint32_t value20 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8c);
    *reinterpret_cast<uint32_t*>(arg3 + 0x24) = value20;
    const uint32_t value22 = *reinterpret_cast<const uint32_t*>(arg1 + 0x90);
    *reinterpret_cast<uint32_t*>(arg3 + 0x28) = value22;
    const uint32_t value24 = *reinterpret_cast<const uint32_t*>(arg1 + 0x94);
    *reinterpret_cast<uint32_t*>(arg3 + 0x2c) = value24;
    const uint32_t value26 = *reinterpret_cast<const uint32_t*>(arg1 + 0x98);
    *reinterpret_cast<uint32_t*>(arg3 + 0x30) = value26;
    const uint32_t value28 = *reinterpret_cast<const uint32_t*>(arg1 + 0x9c);
    *reinterpret_cast<uint32_t*>(arg3 + 0x34) = value28;
    const uint32_t value30 = *reinterpret_cast<const uint32_t*>(arg1 + 0xa0);
    *reinterpret_cast<uint32_t*>(arg3 + 0x38) = value30;
    const uint32_t value32 = *reinterpret_cast<const uint32_t*>(arg1 + 0xa4);
    *reinterpret_cast<uint32_t*>(arg3 + 0x3c) = value32;
    const uint32_t value34 = *reinterpret_cast<const uint32_t*>(arg1 + 0xa8);
    *reinterpret_cast<uint32_t*>(arg3 + 0x40) = value34;
    const uint32_t value36 = *reinterpret_cast<const uint32_t*>(arg1 + 0xac);
    *reinterpret_cast<uint32_t*>(arg3 + 0x44) = value36;
    const uint32_t value38 = *reinterpret_cast<const uint32_t*>(arg1 + 0xb0);
    *reinterpret_cast<uint32_t*>(arg3 + 0x48) = value38;
    const uint32_t value40 = *reinterpret_cast<const uint32_t*>(arg1 + 0xb4);
    *reinterpret_cast<uint32_t*>(arg3 + 0x4c) = value40;
    const uint32_t value42 = *reinterpret_cast<const uint32_t*>(arg1 + 0xb8);
    *reinterpret_cast<uint32_t*>(arg3 + 0x50) = value42;
    const uint32_t value44 = *reinterpret_cast<const uint32_t*>(arg1 + 0xbc);
    *reinterpret_cast<uint32_t*>(arg3 + 0x54) = value44;
    const uint32_t value46 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc0);
    *reinterpret_cast<uint32_t*>(arg3 + 0x58) = value46;
    const uint32_t value48 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc4);
    *reinterpret_cast<uint32_t*>(arg3 + 0x5c) = value48;
    const uint32_t value50 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc8);
    *reinterpret_cast<uint32_t*>(arg3 + 0x60) = value50;
    const uint32_t value52 = *reinterpret_cast<const uint32_t*>(arg1 + 0xcc);
    *reinterpret_cast<uint32_t*>(arg3 + 0x64) = value52;
    const uint32_t value54 = *reinterpret_cast<const uint32_t*>(arg1 + 0xd0);
    *reinterpret_cast<uint32_t*>(arg3 + 0x68) = value54;
    const uint32_t value56 = *reinterpret_cast<const uint32_t*>(arg1 + 0xd4);
    *reinterpret_cast<uint32_t*>(arg3 + 0x6c) = value56;
    return value56;
}
}   // namespace ns_BSOcclusionPlane_GetFrustumPlanes_NiPoint3_NiFrustumPlanes

// @f4 0x141cca4c0
namespace ns_BSOcclusionPlane_GetFrustumPlanes_NiPoint3 {
struct Object;

struct Member68_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x68];
	Member68_Object k68;
};

void BSOcclusionPlane_UpdateFrustumPlanes();

void* BSOcclusionPlane_GetFrustumPlanes_NiPoint3(Object* apThis)
{
	BSOcclusionPlane_UpdateFrustumPlanes();
	return &apThis->k68;
}
}   // namespace ns_BSOcclusionPlane_GetFrustumPlanes_NiPoint3

// @f4 0x141cca600
namespace ns_BSOcclusionPlane_WithinAdjustedFrustum {
extern char BSOcclusionShape_kAdjustedViewPlanes[];
extern void BSOcclusionPlane_GetAdjustedVertices(void* object, char* key, void* source);
extern void BSOcclusionShape_TestQuadVisible(void* table, char* key, void* entry);

// src: reasoned name (builds a key from the source, then registers the object's entry at +0x108 under it)
void BSOcclusionPlane_WithinAdjustedFrustum(char* object, void* source)
{
    char key[0x30];
    BSOcclusionPlane_GetAdjustedVertices(object, key, source);
    BSOcclusionShape_TestQuadVisible(BSOcclusionShape_kAdjustedViewPlanes, key, object + 0x108);
}
}   // namespace ns_BSOcclusionPlane_WithinAdjustedFrustum

// @f4 0x141cca640
namespace ns_BSOcclusionPlane_WithinFrustumFullTest {
struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3 &v) : x(v.x), y(v.y), z(v.z) {}
};
struct NiPlane {
    NiPoint3 normal;
    float constant;
    float distance(const NiPoint3 &point) const {
        return normal.x * point.x + normal.y * point.y + normal.z * point.z - constant;
    }
};
struct NiFrustumPlanes {
    NiPlane planes[6];
    unsigned active;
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
};
extern void BSOcclusionPlane_UpdateVertices(BSOcclusionPlane *plane);

// src: The BSOcclusionPlane corner cache supplies the four vertices.
bool BSOcclusionPlane_WithinFrustumFullTest(BSOcclusionPlane *plane, const NiFrustumPlanes &frustum) {
    BSOcclusionPlane_UpdateVertices(plane);
    NiPoint3 corners[4];
    memcpy_s(corners, sizeof(corners), plane->corners, sizeof(corners));
    const unsigned &active = frustum.active;
    unsigned outside[4];
    outside[0] = outside[1] = outside[2] = outside[3] = 0;
    bool visible = true;
    for (int i = 0; i < 6; ++i) {
        if (active & (1u << i)) {
            bool allOutside = true;
            for (int j = 0; j < 4; ++j) {
                float side = frustum.planes[i].distance(corners[j]);
                if (side >= 0.0f)
                    allOutside = false;
                else
                    outside[j] |= 1u << i;
            }
            if (allOutside)
                visible = false;
        }
    }
    plane->clippedEdges[0] = (outside[0] & outside[1]) != 0;
    plane->clippedEdges[1] = (outside[2] & outside[3]) != 0;
    plane->clippedEdges[2] = (outside[0] & outside[3]) != 0;
    plane->clippedEdges[3] = (outside[1] & outside[2]) != 0;
    return visible;
}
}   // namespace ns_BSOcclusionPlane_WithinFrustumFullTest

// @f4 0x141cca8a0
namespace ns_BSOcclusionPlane_CompletelyWithinFrustum {
// Point or direction in 3D (NiPoint3).
struct Point3
{
    float x;
    float y;
    float z;
};

// Plane: unit normal and distance from the origin (NiPlane).
struct Plane
{
    Point3 normal;
    float constant;  // 0x0c

    float DistanceTo(const Point3& point) const { return normal.x * point.x + normal.y * point.y + normal.z * point.z - constant; }
    bool IsOnInnerSide(const Point3& point) const { return DistanceTo(point) >= 0.0f; }
};

// Culling frustum: six planes and the mask of the ones in use.
struct CullingFrustum
{
    Plane planes[6];
    uint32_t activePlanes;  // 0x60
};

// Bounded object whose four corner points are kept up to date on demand.
struct CornerBounds
{
    uint8_t headerData[0xd8];
    Point3 corners[4];  // 0xd8

    bool BSOcclusionPlane_CompletelyWithinFrustum(const CullingFrustum* frustum);
};

void BSOcclusionPlane_UpdateVertices(CornerBounds* bounds);

// True when all four corners lie on the inner side of every active plane.
bool CornerBounds::BSOcclusionPlane_CompletelyWithinFrustum(const CullingFrustum* frustum)
{
    BSOcclusionPlane_UpdateVertices(this);
    Point3 points[4];
    memcpy_s(points, sizeof(points), corners, sizeof(points));
    for (int i = 0; i < 6; ++i)
    {
        if (frustum->activePlanes & (1 << i))
        {
            const Plane& plane = frustum->planes[i];
            for (int j = 0; j < 4; ++j)
            {
                if (!plane.IsOnInnerSide(points[j]))
                    return false;
            }
        }
    }
    return true;
}
}   // namespace ns_BSOcclusionPlane_CompletelyWithinFrustum

// @f4 0x141ccaf40
namespace ns_BSOcclusionPlane_GetJoinedPlaneType {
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
        return 2;
    }
    if (self->unk118 != 0 || self->unk128 != 0) {
        return 1;
    }
    return 0;
}
}   // namespace ns_BSOcclusionPlane_GetJoinedPlaneType

// @f4 0x141ccaf80
namespace ns_BSOcclusionPlane_GetIsPlane {
class BSPortal;

bool BSOcclusionPlane_GetIsPlane(const BSPortal*)
{
    return true;
}
}   // namespace ns_BSOcclusionPlane_GetIsPlane

// @f4 0x141ccaf90
namespace ns_BSOcclusionPlane_GetIsBox {
class BSPortal;

bool BSOcclusionPlane_GetIsBox(const BSPortal*)
{
    return false;
}
}   // namespace ns_BSOcclusionPlane_GetIsBox

// @f4 0x141ccafa0
namespace ns_BSOcclusionPlane_scalar_deleting_dtor {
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
}   // namespace ns_BSOcclusionPlane_scalar_deleting_dtor

// @f4 0x141ccb000
namespace ns_BSOcclusionPlane_GetRTTI {
struct NiRTTI;
extern const NiRTTI BSOcclusionPlane_ms_RTTI;

class BSOcclusionPlane {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSOcclusionPlane::GetRTTI() const
{
    return &BSOcclusionPlane_ms_RTTI;
}
}   // namespace ns_BSOcclusionPlane_GetRTTI

// @f4 0x141ccb010
namespace ns_NiMatrix3_GetRow_u_int_float {
struct NiPoint4
{
    struct
    {
        float x, y, z, w;
    } v;
};

struct NiMatrix3
{
    NiPoint4 m_pEntry[3];
};

// NiMatrix3::GetRow  // src: PDB 1.10.155
void NiMatrix3_GetRow_u_int_float(NiMatrix3* pThis, unsigned int uiRow, float* pRow)
{
    *pRow = *(&pThis->m_pEntry[0].v.x + uiRow);
    pRow[1] = *(&pThis->m_pEntry[1].v.x + uiRow);
    pRow[2] = *(&pThis->m_pEntry[2].v.x + uiRow);
}
}   // namespace ns_NiMatrix3_GetRow_u_int_float

// @f4 0x141ccb030
namespace ns_BSOcclusionPlane_QHalfExtents {
// lea rax, [rcx + 0x60]. // src: reasoned name

void* BSOcclusionPlane_QHalfExtents(void* self)
{
    return (char*)self + 0x60;
}
}   // namespace ns_BSOcclusionPlane_QHalfExtents
