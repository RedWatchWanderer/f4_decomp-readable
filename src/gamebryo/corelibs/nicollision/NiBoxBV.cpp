// Functions of gamebryo/corelibs/nicollision/NiBoxBV in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <new>
#include <string.h>

// @f4 0x141be24a0
namespace ns_NiBoxBV_CreateFromStream {
extern const NiPoint3 NiPoint3_ZERO_2;
extern const NiPoint3 NiPoint3_UNIT_X;
extern const NiPoint3 NiPoint3_UNIT_Y;
extern const NiPoint3 NiPoint3_UNIT_Z;
extern const NiPoint3 NiPoint3_UNIT_ALL;

class NiStream;

static inline void CopyPoint3(NiPoint3& dst, const NiPoint3& src) {
    dst.x = src.x;
    dst.y = src.y;
    dst.z = src.z;
}

union NiBoxExtents {
    float data[3];
    struct {
        uint64_t low;
        uint32_t high;
    } bits;
};

class NiBox {
public:
    NiBox() {
        CopyPoint3(m_kCenter, NiPoint3_ZERO_2);
        memset(m_akAxis, 0, sizeof(m_akAxis));
        m_afExtent.bits.low = 0;
        m_afExtent.bits.high = 0;
    }

    NiPoint3 m_kCenter;
    NiPoint3 m_akAxis[3];
    NiBoxExtents m_afExtent;
};

class NiBoundingVolume {
public:
    static void* operator new(size_t auiSize) {
        return MemoryManager::Instance().Allocate(auiSize, 0, false);
    }

    virtual void LoadBinary(NiStream& kStream);
};

class NiBoxBV : public NiBoundingVolume {
public:
    NiBoxBV(const NiPoint3& kExtents = NiPoint3_UNIT_ALL,
            const NiPoint3& kCenter = NiPoint3_ZERO_2,
            const NiPoint3& kXAxis = NiPoint3_UNIT_X,
            const NiPoint3& kYAxis = NiPoint3_UNIT_Y,
            const NiPoint3& kZAxis = NiPoint3_UNIT_Z) {
        CopyPoint3(m_kBox.m_kCenter, kCenter);
        m_kBox.m_afExtent.data[0] = kExtents.x;
        m_kBox.m_afExtent.data[1] = kExtents.y;
        m_kBox.m_afExtent.data[2] = kExtents.z;
        CopyPoint3(m_kBox.m_akAxis[0], kXAxis);
        CopyPoint3(m_kBox.m_akAxis[1], kYAxis);
        CopyPoint3(m_kBox.m_akAxis[2], kZAxis);
    }

    virtual void LoadBinary(NiStream& kStream);
    static NiBoundingVolume* CreateFromStream(NiStream& kStream);

    NiBox m_kBox;
};

// src: PC_PDB_2019 0x141be24a0
NiBoundingVolume* NiBoxBV::CreateFromStream(NiStream& kStream) {
    NiBoxBV* pkBox = new NiBoxBV;
    pkBox->LoadBinary(kStream);
    return pkBox;
}
}   // namespace ns_NiBoxBV_CreateFromStream

// @f4 0x141be2620
namespace ns_NiBoxBV_LoadBinary {
extern "C" {
    void NiBoundingVolume_LoadBinary(void* param);
    void NiBox_LoadBinary(void* param1, void* param2);
}

void NiBoxBV_LoadBinary(void* param, void* param2) {
    NiBoundingVolume_LoadBinary(param);
    NiBox_LoadBinary((uint8_t*)param + 8, param2);
}
}   // namespace ns_NiBoxBV_LoadBinary

// @f4 0x141be2660
namespace ns_NiBoxBV_SaveBinary {
extern "C" {
    void NiBoundingVolume_SaveBinary(void* param);
    void NiBox_SaveBinary(void* param1, void* param2);
}

void NiBoxBV_SaveBinary(void* param, void* param2) {
    NiBoundingVolume_SaveBinary(param);
    NiBox_SaveBinary((uint8_t*)param + 8, param2);
}
}   // namespace ns_NiBoxBV_SaveBinary

// @f4 0x141be26a0
namespace ns_NiBoxBV_ctor_NiPoint3_NiPoint3_NiPoint3_NiPoint3_NiPoint3 {
// src: PC_PDB_2019 0x141be26a0 (declaration types; members are read and written at byte offsets)

extern float NiPoint3_ZERO_2;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern uint8_t NiBoxBV_vftable[];

uint64_t NiBoxBV_ctor_NiPoint3_NiPoint3_NiPoint3_NiPoint3_NiPoint3(uint8_t* a0, uint8_t* a1, uint8_t* a2, uint8_t* a3, uint64_t a4, uint64_t a5)
{
    *(uint64_t*)(a0) = (uint64_t)NiBoxBV_vftable;
    *(float*)(a0 + 0x8) = NiPoint3_ZERO_2;
    *(float*)(a0 + 0xc) = NiPoint3_ZERO_y;
    ((float*)(a0 + 0x10))[0] = NiPoint3_ZERO_z;
    *(uint64_t*)(a0 + 0x14) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x1c) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x24) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x2c) = (uint64_t)0;
    *(uint32_t*)(a0 + 0x34) = 0;
    ((uint64_t*)(a0 + 0x38))[0] = (uint64_t)0;
    *(uint32_t*)(a0 + 0x40) = 0;
    *(uint32_t*)(a0 + 0x8) = *(uint32_t*)(a2);
    *(uint32_t*)(a0 + 0xc) = *(uint32_t*)(a2 + 0x4);
    *(uint32_t*)(a0 + 0x10) = *(uint32_t*)(a2 + 0x8);
    *(uint32_t*)(a0 + 0x38) = *(uint32_t*)(a1);
    *(uint32_t*)(a0 + 0x3c) = *(uint32_t*)(a1 + 0x4);
    *(uint32_t*)(a0 + 0x40) = *(uint32_t*)(a1 + 0x8);
    *(uint32_t*)(a0 + 0x14) = *(uint32_t*)(a3);
    *(uint32_t*)(a0 + 0x18) = *(uint32_t*)(a3 + 0x4);
    *(uint32_t*)(a0 + 0x1c) = *(uint32_t*)(a3 + 0x8);
    *(uint32_t*)(a0 + 0x20) = *(uint32_t*)((uint8_t*)(uint8_t*)a4);
    *(uint32_t*)(a0 + 0x24) = *(uint32_t*)((uint8_t*)(uint8_t*)a4 + 0x4);
    *(uint32_t*)(a0 + 0x28) = *(uint32_t*)((uint8_t*)(uint8_t*)a4 + 0x8);
    *(uint32_t*)(a0 + 0x2c) = *(uint32_t*)((uint8_t*)(uint8_t*)a5);
    *(uint32_t*)(a0 + 0x30) = *(uint32_t*)((uint8_t*)(uint8_t*)a5 + 0x4);
    *(uint32_t*)(a0 + 0x34) = *(uint32_t*)((uint8_t*)(uint8_t*)a5 + 0x8);
    return (uint64_t)a0;
}
}   // namespace ns_NiBoxBV_ctor_NiPoint3_NiPoint3_NiPoint3_NiPoint3_NiPoint3

// @f4 0x141be2770
namespace ns_NiBoxBV_UpdateWorldData {
struct NiPoint3 {
    float x, y, z;
    NiPoint3(float xValue, float yValue, float zValue) : x(xValue), y(yValue), z(zValue) {}
    NiPoint3(const NiPoint3& rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
    NiPoint3& operator=(const NiPoint3& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }
    NiPoint3 operator+(const NiPoint3& rhs) const {
        return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
    }
    NiPoint3 operator*(float scale) const {
        return NiPoint3(x * scale, y * scale, z * scale);
    }
};

struct __declspec(align(16)) NiMatrix3 {
    struct Row {
        float values[4];
        const float& operator[](int index) const {
            return values[index];
        }
    };
    Row entry[3];
};

inline NiPoint3 operator*(const NiPoint3& point, const NiMatrix3& rotation) {
    return NiPoint3(
        point.x * rotation.entry[0][0] + point.y * rotation.entry[1][0] + point.z * rotation.entry[2][0],
        point.x * rotation.entry[0][1] + point.y * rotation.entry[1][1] + point.z * rotation.entry[2][1],
        point.x * rotation.entry[0][2] + point.y * rotation.entry[1][2] + point.z * rotation.entry[2][2]);
}

struct NiTransform {
    NiMatrix3 rotation;
    NiPoint3 translate;
    float scale;
};

struct NiBox {
    NiPoint3 center;
    NiPoint3 axis[3];
    float extent[3];
};

struct NiBoundingVolume {
    virtual ~NiBoundingVolume();
};

struct NiBoxBV : NiBoundingVolume {
    NiBox box;
};

void NiBoxBV_UpdateWorldData(NiBoxBV& world, const NiBoxBV& model, const NiTransform& transform) {
    NiBox& dest = world.box;
    dest.center = (model.box.center * transform.rotation) * transform.scale + transform.translate;
    dest.axis[0] = model.box.axis[0] * transform.rotation;
    dest.extent[0] = model.box.extent[0] * transform.scale;
    dest.axis[1] = model.box.axis[1] * transform.rotation;
    dest.extent[1] = model.box.extent[1] * transform.scale;
    dest.axis[2] = model.box.axis[2] * transform.rotation;
    dest.extent[2] = model.box.extent[2] * transform.scale;
}
}   // namespace ns_NiBoxBV_UpdateWorldData

// @f4 0x141be29d0
namespace ns_NiBoxBV_Copy {
struct NiBoundingVolume
{
    void *vtable;
};

struct NiBox
{
    NiPoint3 center;
    NiPoint3 axes[3];
    float extents[3];
};

struct __declspec(align(8)) NiBoxBV : NiBoundingVolume
{
    NiBox box;

    // src: PDB 1.10.155
    void Copy(const NiBoundingVolume *other);
};

void NiBoxBV::Copy(const NiBoundingVolume *other)
{
    box = static_cast<const NiBoxBV *>(other)->box;
}
}   // namespace ns_NiBoxBV_Copy

// @f4 0x141be2a40
namespace ns_NiBoxBV_Clone {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiBoxBV_ctor_NiBoxBV(void*, void*);

void NiBoxBV_Clone(void* object)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 72, 0, 0);
    if (result != 0) {
        NiBoxBV_ctor_NiBoxBV(result, object);
    }
}
}   // namespace ns_NiBoxBV_Clone

// @f4 0x141be2aa0
namespace ns_NiBoxBV_operator_eq {
// Two bounding volumes are the same when the other is also a box volume and its box equals this one's.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).

// Private stand-ins until include/ has the types; the volume types and fields as the NIF format names them
// (NifTools nif.xml: BoundVolumeType, BoundingVolume), virtual slots no allowed source names by their offset.
class BoxBV
{
public:
    bool NiBox_operator_eq(const BoxBV& other) const;   // compares the two boxes
};

// src: RTTI (NiBoundingVolume)
class NiBoundingVolume
{
public:
    enum
    {
        kBoxBV = 1,
        kCapsuleBV = 2
    };

    virtual ~NiBoundingVolume();
    virtual void unknownVirtual008();
    virtual void unknownVirtual010();
    virtual int unknownVirtual018() const;   // the volume's type
};

// src: RTTI (NiBoxBV)
class NiBoxBV : public NiBoundingVolume
{
public:
    bool NiBoxBV_operator_eq(const NiBoundingVolume& volume) const;

    BoxBV box;
};

bool NiBoxBV::NiBoxBV_operator_eq(const NiBoundingVolume& volume) const
{
    return volume.unknownVirtual018() == kBoxBV && static_cast<const NiBoxBV&>(volume).box.NiBox_operator_eq(box);
}
}   // namespace ns_NiBoxBV_operator_eq

// @f4 0x141be2af0
namespace ns_NiBoxBV_operator_ne {
// Tells whether this box bound differs from another bound: the negation of slot 9's comparison.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// src: RTTI (NiBoundingVolume); virtual slots named by their offsets.
class NiBoundingVolume
{
public:
    virtual ~NiBoundingVolume();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual bool unknown048(const NiBoundingVolume& other) const;
};

// src: RTTI (NiBoxBV)
class NiBoxBV : public NiBoundingVolume
{
public:
    bool NiBoxBV_operator_ne(const NiBoundingVolume& other) const;
};

bool NiBoxBV::NiBoxBV_operator_ne(const NiBoundingVolume& other) const
{
    return !unknown048(other);
}
}   // namespace ns_NiBoxBV_operator_ne

// @f4 0x141bebf90
namespace ns_NiBoxBV_RefinePoint {
class NiPoint3
{
public:
    float x;
    float y;
    float z;

    NiPoint3& operator=(const NiPoint3& rhs)
    {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }

    NiPoint3& operator+=(const NiPoint3& rhs)
    {
        x += rhs.x;
        y += rhs.y;
        z += rhs.z;
        return *this;
    }

    NiPoint3& operator*=(float scale)
    {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }

    NiPoint3 operator+(const NiPoint3& rhs) const
    {
        const NiPoint3 result = {x + rhs.x, y + rhs.y, z + rhs.z};
        return result;
    }

    NiPoint3 operator-(const NiPoint3& rhs) const
    {
        const NiPoint3 result = {x - rhs.x, y - rhs.y, z - rhs.z};
        return result;
    }

    NiPoint3 operator*(float scale) const
    {
        const NiPoint3 result = {x * scale, y * scale, z * scale};
        return result;
    }

    float Dot(const NiPoint3& rhs) const
    {
        return x * rhs.x + y * rhs.y + z * rhs.z;
    }
};

extern const NiPoint3 NiPoint3_ZERO_2;

class NiBox
{
public:
    NiPoint3 center;
    NiPoint3 axes[3];
    float extents[3];
};

class NiSphere
{
public:
    NiPoint3 center;
    float radius;

    void SetCenter(const NiPoint3& point) { center = point; }
    void SetRadius(float size) { radius = size; }
};

class NiBoundingVolume
{
    const void* vtable;
};

class NiSphereBV : public NiBoundingVolume
{
public:
    NiSphereBV(float radius, const NiPoint3& center);

    NiSphere sphere;
};

class NiBoxBV : public NiBoundingVolume
{
public:
    static bool BoxSphereTestIntersect(float maxTime, const NiBoundingVolume& box,
                                       const NiPoint3& boxVelocity, const NiBoundingVolume& sphere,
                                       const NiPoint3& sphereVelocity);

protected:
    static void RefinePoint(float maxTime, const NiBoxBV* firstBox, const NiPoint3* firstVelocity,
                            const NiBoxBV* secondBox, const NiPoint3* secondVelocity,
                            float& contactTime, NiPoint3& contactPoint);

private:
    NiBox box;
};

inline float SnapToFace(float coordinate, float extent)
{
    const float threshold = 0.99f * extent;
    if (coordinate > threshold)
        coordinate = extent;
    else if (!(coordinate >= -threshold))
        coordinate = -extent;
    return coordinate;
}

// src: PC_PDB_2019 0x141bebf90
void NiBoxBV::RefinePoint(float maxTime, const NiBoxBV* firstBox, const NiPoint3* firstVelocity,
                          const NiBoxBV* secondBox, const NiPoint3* secondVelocity,
                          float& contactTime, NiPoint3& contactPoint)
{
    NiSphereBV probe(1.0f, NiPoint3_ZERO_2);
    probe.sphere.SetCenter(contactPoint);
    probe.sphere.SetRadius(0.01f);

    // Both tests use the initial contact point, even if the first box moves it.
    if (!BoxSphereTestIntersect(maxTime, *firstBox, *firstVelocity, probe, NiPoint3_ZERO_2))
    {
        const NiBox& box = firstBox->box;
        const float time = contactTime;
        const NiPoint3 point = contactPoint;
        const NiPoint3 velocity = *firstVelocity;
        const NiPoint3 center = velocity * time + box.center;
        const NiPoint3 offset = point - center;
        NiPoint3 local = {
            box.axes[0].Dot(offset), box.axes[1].Dot(offset), box.axes[2].Dot(offset)
        };

        local.x = SnapToFace(local.x, box.extents[0]);
        local.y = SnapToFace(local.y, box.extents[1]);
        local.z = SnapToFace(local.z, box.extents[2]);

        contactPoint = center;
        NiPoint3 axis = box.axes[0];
        axis *= local.x;
        contactPoint += axis;
        axis = box.axes[1];
        axis *= local.y;
        contactPoint += axis;
        axis = box.axes[2];
        axis *= local.z;
        contactPoint += axis;
    }
    if (!BoxSphereTestIntersect(maxTime, *secondBox, *secondVelocity, probe, NiPoint3_ZERO_2))
    {
        const NiBox& box = secondBox->box;
        const float time = contactTime;
        const NiPoint3 point = contactPoint;
        const NiPoint3 velocity = *secondVelocity;
        const NiPoint3 center = velocity * time + box.center;
        const NiPoint3 offset = point - center;
        NiPoint3 local = {
            box.axes[0].Dot(offset), box.axes[1].Dot(offset), box.axes[2].Dot(offset)
        };

        local.x = SnapToFace(local.x, box.extents[0]);
        local.y = SnapToFace(local.y, box.extents[1]);
        local.z = SnapToFace(local.z, box.extents[2]);

        contactPoint = center;
        NiPoint3 axis = box.axes[0];
        axis *= local.x;
        contactPoint += axis;
        axis = box.axes[1];
        axis *= local.y;
        contactPoint += axis;
        axis = box.axes[2];
        axis *= local.z;
        contactPoint += axis;
    }
}
}   // namespace ns_NiBoxBV_RefinePoint

// @f4 0x141bec4e0
namespace ns_NiBoxBV_ctor_NiBoxBV {
// src: PC_PDB_2019 0x141bec4e0

extern const float NiPoint3_ZERO_2;
extern const float NiPoint3_ZERO_y;
extern const float NiPoint3_ZERO_z;

struct BoxData
{
    NiPoint3 m_kCenter;     // 0x00
    float m_afAxes[8];      // 0x0c
    unsigned int m_uiUnk2c;      // 0x2c
    unsigned char m_abUnk30[8];  // 0x30
    unsigned int m_uiUnk38;      // 0x38
};

class NiBoxBV
{
public:
    NiBoxBV(const NiBoxBV& arOther);

    virtual void Unused();

private:
    BoxData m_kData;
};

NiBoxBV::NiBoxBV(const NiBoxBV& arOther)
{
    m_kData.m_kCenter.x = NiPoint3_ZERO_2;
    m_kData.m_kCenter.y = NiPoint3_ZERO_y;
    m_kData.m_kCenter.z = NiPoint3_ZERO_z;
    for (int i = 0; i < 8; ++i)
        m_kData.m_afAxes[i] = 0.0f;
    m_kData.m_uiUnk2c = 0;
    *(unsigned __int64*)&m_kData.m_abUnk30[0] = 0;
    m_kData.m_uiUnk38 = 0;

    m_kData = arOther.m_kData;
}
}   // namespace ns_NiBoxBV_ctor_NiBoxBV

// @f4 0x141bec590
namespace ns_NiSegment_ctor {
struct Object;

struct Object
{
	float f0;
	float f4;
	float f8;
	float fc;
	float f10;
	float f14;
};

extern float NiPoint3_ZERO_2;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

Object* NiSegment_ctor(Object* apThis)
{
	apThis->f0 = NiPoint3_ZERO_2;
	apThis->f4 = NiPoint3_ZERO_y;
	apThis->f8 = NiPoint3_ZERO_z;
	apThis->fc = NiPoint3_ZERO_2;
	float v0 = NiPoint3_ZERO_y;
	apThis->f10 = v0;
	apThis->f14 = NiPoint3_ZERO_z;
	return apThis;
}
}   // namespace ns_NiSegment_ctor

// @f4 0x141bec5f0
namespace ns_NiBoundingVolume_dtor {
// The destructor of NiBoundingVolume: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

// src: RTTI
class NiBoundingVolume {
public:
    virtual ~NiBoundingVolume();
};

NiBoundingVolume::~NiBoundingVolume()
{
}
}   // namespace ns_NiBoundingVolume_dtor

// @f4 0x141bec600
namespace ns_NiBoxBV_dtor {
extern void* NiBoundingVolume_vftable[];

void NiBoxBV_dtor(void** apObject)
{
	*apObject = NiBoundingVolume_vftable;
}
}   // namespace ns_NiBoxBV_dtor

// @f4 0x141bec610
namespace ns_NiBoxCapsuleIntersector_dtor {
void NiIntersector_dtor();

void NiBoxCapsuleIntersector_dtor(void)
{
    NiIntersector_dtor();
    return;
}
}   // namespace ns_NiBoxCapsuleIntersector_dtor

// @f4 0x141bec620
namespace ns_NiBoxSphereIntersector_dtor {
void NiIntersector_dtor();

void NiBoxSphereIntersector_dtor(void)
{
    NiIntersector_dtor();
    return;
}
}   // namespace ns_NiBoxSphereIntersector_dtor

// @f4 0x141bec630
namespace ns_NiSphereBV_dtor {
extern void* NiBoundingVolume_vftable[];

void NiSphereBV_dtor(void** apObject)
{
	*apObject = NiBoundingVolume_vftable;
}
}   // namespace ns_NiSphereBV_dtor

// @f4 0x141bec640
namespace ns_NiBox_operator_assign {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
	unsigned int u2c;
	unsigned int u30;
	unsigned int u34;
	unsigned int u38;
};

struct Object
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
	unsigned int u2c;
	unsigned int u30;
	unsigned int u34;
	unsigned int u38;
};

Object* NiBox_operator_assign(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	apThis->u4 = apArg1->u4;
	apThis->u8 = apArg1->u8;
	apThis->uc = apArg1->uc;
	apThis->u10 = apArg1->u10;
	apThis->u14 = apArg1->u14;
	apThis->u18 = apArg1->u18;
	apThis->u1c = apArg1->u1c;
	apThis->u20 = apArg1->u20;
	apThis->u24 = apArg1->u24;
	apThis->u28 = apArg1->u28;
	apThis->u2c = apArg1->u2c;
	apThis->u30 = apArg1->u30;
	apThis->u34 = apArg1->u34;
	apThis->u38 = apArg1->u38;
	return apThis;
}
}   // namespace ns_NiBox_operator_assign

// @f4 0x141bec6a0
namespace ns_NiBoundingVolume_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (NiBoundingVolume, vtable slot 0 is its scalar deleting destructor)
class NiBoundingVolume
{
public:
	virtual ~NiBoundingVolume() {}

	void* NiBoundingVolume_scalar_deleting_dtor(unsigned int flags);
};

void* NiBoundingVolume::NiBoundingVolume_scalar_deleting_dtor(unsigned int flags)
{
	this->NiBoundingVolume::~NiBoundingVolume();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_NiBoundingVolume_scalar_deleting_dtor

// @f4 0x141bec6f0
namespace ns_NiBoxBV_scalar_deleting_dtor {
extern const unsigned char NiBoundingVolume_vftable[];  // NiBoundingVolume vftable
extern unsigned char MemoryManager_Instance_cbuffer[];        // MemoryManager cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;           // MemoryManager initFence

extern void MemoryManager_UpdateInitState(void *cbuffer, void *initFence);      // MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void MemoryManager_Deallocate(void *cbuffer, void *ptr, bool zero); // MemoryManager::Deallocate  // src: PDB 1.10.155

// NiBoxBV::`scalar deleting destructor'  // src: PDB 1.10.155
void *NiBoxBV_ScalarDeletingDestructor(void *thisPtr, int shouldDeallocate)
{
    *reinterpret_cast<const void **>(thisPtr) = NiBoundingVolume_vftable;

    if (shouldDeallocate & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, thisPtr, false);
    }
    return thisPtr;
}
}   // namespace ns_NiBoxBV_scalar_deleting_dtor

// @f4 0x141bec740
namespace ns_NiBoxBV_Create {
class MemoryManager {
public:
    static MemoryManager& GetSingleton();
    void* Allocate(size_t size, uint32_t alignment, bool aligned);

protected:
    static void UpdateInitState(char* storage, uint32_t* state);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

class NiPoint3 {
public:
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}

    NiPoint3& operator=(const NiPoint3& point)
    {
        x = point.x;
        y = point.y;
        z = point.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

extern const NiPoint3 NiPoint3_ZERO_2;
extern const NiPoint3 NiPoint3_UNIT_X;
extern const NiPoint3 NiPoint3_UNIT_Y;
extern const NiPoint3 NiPoint3_UNIT_Z;
extern const NiPoint3 NiPoint3_UNIT_ALL;

class NiBox {
public:
    NiBox() : center(NiPoint3_ZERO_2), axes()
    {
        const uint64_t zero = 0;
        memcpy(extents.components, &zero, sizeof(zero));
        extents.components[2] = 0.0f;
    }

    NiPoint3 center;
    struct { float vectors[3][3]; } axes;
    struct { float components[3]; } extents;
};

class NiBoundingVolume {
public:
    virtual ~NiBoundingVolume();
    virtual NiBoundingVolume* Create() const = 0;
};

class NiBoxBV : public NiBoundingVolume {
public:
    __forceinline NiBoxBV() throw()
    {
        box.center = NiPoint3_ZERO_2;
        box.extents.components[0] = NiPoint3_UNIT_ALL.x;
        box.extents.components[1] = NiPoint3_UNIT_ALL.y;
        box.extents.components[2] = NiPoint3_UNIT_ALL.z;
        CopyAxis(box.axes.vectors[0], NiPoint3_UNIT_X);
        CopyAxis(box.axes.vectors[1], NiPoint3_UNIT_Y);
        CopyAxis(box.axes.vectors[2], NiPoint3_UNIT_Z);
    }

    virtual ~NiBoxBV();
    virtual NiBoundingVolume* Create() const;

private:
    static void CopyAxis(float (&axis)[3], const NiPoint3& source)
    {
        axis[0] = source.x;
        axis[1] = source.y;
        axis[2] = source.z;
    }

    NiBox box;
};

// src: PC_PDB_2019 0x141bec740
NiBoundingVolume* NiBoxBV::Create() const
{
    void* storage = MemoryManager::GetSingleton().Allocate(sizeof(NiBoxBV), 0, false);
    return storage ? new (storage) NiBoxBV : 0;
}
}   // namespace ns_NiBoxBV_Create

// @f4 0x141beca10
namespace ns_NiBoundingVolume_Type {
int NiBoundingVolume_Type()
{
    return -1;
}
}   // namespace ns_NiBoundingVolume_Type

// @f4 0x141beca20
namespace ns_NiBoxBV_Type {
class NiBoxBV;

unsigned int NiBoxBV_Type(const NiBoxBV*)
{
    return 1u;
}
}   // namespace ns_NiBoxBV_Type

// @f4 0x141beca30
namespace ns_NiBoundingVolume_WhichObjectIntersect {
class NiBoundingVolume;

int NiBoundingVolume_WhichObjectIntersect(const NiBoundingVolume*)
{
    return 0;
}
}   // namespace ns_NiBoundingVolume_WhichObjectIntersect
