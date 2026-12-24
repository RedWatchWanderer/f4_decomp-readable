// Functions of gamebryo/corelibs/nicollision/NiCapsuleBV in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <new>
#include <string.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <stddef.h>

// @f4 0x141beca40
namespace ns_NiCapsuleBV_CreateFromStream {
struct NiPoint3 {
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    float x;
    float y;
    float z;
};

// A heap-allocated 64-byte object built from two scalars and two points, then initialised with its owner.
class PointPairObject
{
public:
    virtual void Init(void* owner);
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_Allocate(void* pool, size_t size, uint32_t alignment, bool aligned);
PointPairObject* NiCapsuleBV_ctor_float_float_NiPoint3_NiPoint3(void* memory, float scaleA, float scaleB, const NiPoint3& offset, const NiPoint3& direction);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern NiPoint3 NiPoint3_UNIT_X;
extern NiPoint3 NiPoint3_ZERO_2;

// src: reasoned name (allocates and constructs the object with unit scales, then initialises it with the owner)
PointPairObject* NiCapsuleBV_CreateFromStream(void* owner)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x40, 0, false);
    PointPairObject* object;
    if (memory) {
        NiPoint3 direction = NiPoint3_UNIT_X;
        NiPoint3 offset = NiPoint3_ZERO_2;
        object = NiCapsuleBV_ctor_float_float_NiPoint3_NiPoint3(memory, 1.0f, 1.0f, offset, direction);
    } else {
        object = nullptr;
    }
    object->Init(owner);
    return object;
}
}   // namespace ns_NiCapsuleBV_CreateFromStream

// @f4 0x141becb20
namespace ns_NiCapsuleBV_LoadBinary {
uint64_t NiBoundingVolume_LoadBinary();
uint64_t NiPoint3_LoadBinary_NiStream(uint64_t, uint64_t);
class DispatchInterface_49 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface_67 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
uint64_t NiCapsuleBV_CalculateCapsule(uint64_t);

uint64_t NiCapsuleBV_LoadBinary(uint64_t arg1, uint64_t arg2)
{
    NiBoundingVolume_LoadBinary();
    NiPoint3_LoadBinary_NiStream(arg1 + 0x8, arg2);
    NiPoint3_LoadBinary_NiStream(arg1 + 0x14, arg2);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult4 = reinterpret_cast<DispatchInterface_49*>(value4)->Invoke(arg1 + 0x20, 4);
    *reinterpret_cast<uint64_t*>(value4 + 0x8) = (*reinterpret_cast<const uint64_t*>(value4 + 0x8) + callResult4);
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult5 = reinterpret_cast<DispatchInterface_67*>(value8)->Invoke(arg1 + 0x3c, 4);
    *reinterpret_cast<uint64_t*>(value8 + 0x8) = (*reinterpret_cast<const uint64_t*>(value8 + 0x8) + callResult5);
    return NiCapsuleBV_CalculateCapsule(arg1);
}
}   // namespace ns_NiCapsuleBV_LoadBinary

// @f4 0x141becbb0
namespace ns_NiCapsuleBV_SaveBinary {
// The binary stream a save writes through.  src: reasoned name
struct SaveStream;

struct SaveStreamVtbl {
    void* pUnk00[6];  // 0x00
    size_t (*Write)(SaveStream* apStream, const void* apData, uint32_t aSize);  // 0x30
};

struct SaveStream {
    SaveStreamVtbl* vtbl;  // 0x00
    size_t position;       // 0x08
};

// The writer handed to a save.  src: reasoned name
struct SaveWriter {
    unsigned char unknown00[0x3a0];
    SaveStream* stream;  // +0x3a0
};

// A capsule bounding volume and its base class.  src: RTTI (NiCapsuleBV)
struct NiCapsuleBV {
    unsigned char unknown00[0x08];
    float vector1[3];    // +0x08
    float vector2[3];    // +0x14
    uint32_t value20;    // +0x20
    unsigned char pad24[0x18];
    uint32_t value3c;    // +0x3c
};

extern "C" void NiBoundingVolume_SaveBinary(NiCapsuleBV* apSelf, SaveWriter* apWriter);
extern "C" void NiPoint3_SaveBinary_NiStream(float* apVector, SaveWriter* apWriter);

inline void SaveWriter_Write(SaveWriter* apWriter, const void* apData, uint32_t aSize)
{
    SaveStream* stream = apWriter->stream;
    stream->position += stream->vtbl->Write(stream, apData, aSize);
}

// Saves the capsule: the base record, the two capsule vectors and two scalars.
// src: reasoned name
void NiCapsuleBV_Save(NiCapsuleBV* self, SaveWriter* apWriter)
{
    NiBoundingVolume_SaveBinary(self, apWriter);
    NiPoint3_SaveBinary_NiStream(self->vector1, apWriter);
    NiPoint3_SaveBinary_NiStream(self->vector2, apWriter);
    SaveWriter_Write(apWriter, &self->value20, 4);
    SaveWriter_Write(apWriter, &self->value3c, 4);
}
}   // namespace ns_NiCapsuleBV_SaveBinary

// @f4 0x141bece80
namespace ns_NiCapsuleBV_Copy {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x8];
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	char pad24[0x18];
	unsigned int u3c;
};

struct Object
{
	char pad00[0x8];
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	char pad24[0x18];
	unsigned int u3c;
};

void NiCapsuleBV_CalculateCapsule();

void NiCapsuleBV_Copy(Object* apThis, Arg1* apArg1)
{
	apThis->u8 = apArg1->u8;
	apThis->uc = apArg1->uc;
	apThis->u10 = apArg1->u10;
	apThis->u14 = apArg1->u14;
	apThis->u18 = apArg1->u18;
	apThis->u1c = apArg1->u1c;
	apThis->u20 = apArg1->u20;
	apThis->u3c = apArg1->u3c;
	NiCapsuleBV_CalculateCapsule();
}
}   // namespace ns_NiCapsuleBV_Copy

// @f4 0x141becec0
namespace ns_NiCapsuleBV_Clone {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiCapsuleBV_ctor_NiCapsuleBV(void*, void*);

void NiCapsuleBV_Clone(void* object)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 64, 0, 0);
    if (result != 0) {
        NiCapsuleBV_ctor_NiCapsuleBV(result, object);
    }
}
}   // namespace ns_NiCapsuleBV_Clone

// @f4 0x141becf20
namespace ns_NiCapsuleBV_operator_eq {
// Two bounding volumes are the same when the other is also a capsule volume and its capsule equals this one's.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).

// Private stand-ins until include/ has the types; the volume types and fields as the NIF format names them
// (NifTools nif.xml: BoundVolumeType, BoundingVolume), virtual slots no allowed source names by their offset.
class CapsuleBV
{
public:
    bool NiCapsule_operator_eq(const CapsuleBV& other) const;   // compares the two capsulees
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

// src: RTTI (NiCapsuleBV)
class NiCapsuleBV : public NiBoundingVolume
{
public:
    bool NiCapsuleBV_operator_eq(const NiBoundingVolume& volume) const;

    unsigned char unknown008[0x1C];
    CapsuleBV capsule;
};

bool NiCapsuleBV::NiCapsuleBV_operator_eq(const NiBoundingVolume& volume) const
{
    return volume.unknownVirtual018() == kCapsuleBV && static_cast<const NiCapsuleBV&>(volume).capsule.NiCapsule_operator_eq(capsule);
}
}   // namespace ns_NiCapsuleBV_operator_eq

// @f4 0x141becf70
namespace ns_NiCapsuleBV_operator_ne {
class Object {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual bool Slot09();
};

// src: reasoned; the negation of vtable slot 9. Name unknown.
bool NiCapsuleBV_operator_ne(Object* object)
{
    return !object->Slot09();
}
}   // namespace ns_NiCapsuleBV_operator_ne

// @f4 0x141bed720
namespace ns_NiCapsuleBV_CapsuleCapsuleFindIntersect {
class NiBoundingVolume
{
public:
    char pad[8];
};

class NiCapsuleBV
{
public:
    // src: PC_PDB_2019 0x141bed720
    static bool CapsuleCapsuleFindIntersect(float fTime,
                                           const NiBoundingVolume& kABV0, const NiPoint3& kV0,
                                           const NiBoundingVolume& kABV1, const NiPoint3& kV1,
                                           float& fIntrTime, NiPoint3& kIntrPt, bool bCalcNormals,
                                           NiPoint3& kNormal0, NiPoint3& kNormal1);
};

class NiIntersectorStorage
{
public:
    char data[0x60];
};

extern "C" {
void NiCapsuleCapsuleIntersector_ctor(void* pThis, const NiBoundingVolume& cap0, const NiBoundingVolume& cap1,
                   float fTime, float tolerance0, float tolerance1, int maxIterations);
void NiIntersector_Find(void* pThis, const NiPoint3& v0, const NiPoint3& v1);
float NiIntersector_GetContactTime(void* pThis);
int NiIntersector_GetIntersectionType(void* pThis);
const NiPoint3* NiIntersector_GetContactPoint(void* pThis);
const NiPoint3* NiIntersector_GetContactNormal(void* pThis);
void NiIntersector_dtor(void* pThis);
}

// src: PC_PDB_2019 0x141bed720
bool NiCapsuleBV::CapsuleCapsuleFindIntersect(float fTime,
                                             const NiBoundingVolume& kABV0, const NiPoint3& kV0,
                                             const NiBoundingVolume& kABV1, const NiPoint3& kV1,
                                             float& fIntrTime, NiPoint3& kIntrPt, bool bCalcNormals,
                                             NiPoint3& kNormal0, NiPoint3& kNormal1)
{
    NiIntersectorStorage intersector;
    NiCapsuleCapsuleIntersector_ctor(&intersector, kABV0, kABV1, fTime, 0.001f, 0.0001f, 32);
    NiIntersector_Find(&intersector, kV0, kV1);
    fIntrTime = NiIntersector_GetContactTime(&intersector);
    bool found;
    if (NiIntersector_GetIntersectionType(&intersector) == 3 || NiIntersector_GetIntersectionType(&intersector) == 2)
    {
        const NiPoint3* contactPoint = NiIntersector_GetContactPoint(&intersector);
        kIntrPt = *contactPoint;
        if (bCalcNormals)
        {
            const NiPoint3& normal = *NiIntersector_GetContactNormal(&intersector);
            kNormal0.x = normal.x;
            const float x = kNormal0.x;
            kNormal0.y = normal.y;
            const float z = normal.z;
            const float y = kNormal0.y;
            kNormal0.z = z;
            NiPoint3 negated = { -x, -y, -z };
            kNormal1 = negated;
        }
        found = true;
    }
    else
        found = false;
    NiIntersector_dtor(&intersector);
    return found;
}
}   // namespace ns_NiCapsuleBV_CapsuleCapsuleFindIntersect

// @f4 0x141bedfa0
namespace ns_NiCapsuleBV_ctor_NiCapsuleBV {
extern float NiPoint3_ZERO_2;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

struct Pt_141bedfa0
{
    Pt_141bedfa0() : x(NiPoint3_ZERO_2), y(NiPoint3_ZERO_y), z(NiPoint3_ZERO_z) {}
    float x, y, z;
};

class NiCapsuleBV
{
public:
    NiCapsuleBV(const NiCapsuleBV& other);
    virtual ~NiCapsuleBV();
    void CalculateCapsule();

    uint32_t f08, f0c, f10, f14, f18, f1c, f20;
    Pt_141bedfa0 a;
    Pt_141bedfa0 b;
    uint32_t f3c;
};


NiCapsuleBV::NiCapsuleBV(const NiCapsuleBV& other)
{
    f3c = 0;
    f08 = other.f08;
    f0c = other.f0c;
    f10 = other.f10;
    f14 = other.f14;
    f18 = other.f18;
    f1c = other.f1c;
    f20 = other.f20;
    f3c = other.f3c;
    this->CalculateCapsule();
}
}   // namespace ns_NiCapsuleBV_ctor_NiCapsuleBV

// @f4 0x141bee290
namespace ns_NiCapsuleBV_scalar_deleting_dtor {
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

	void* NiCapsuleBV_scalar_deleting_dtor(unsigned int flags);
};

void* NiBoundingVolume::NiCapsuleBV_scalar_deleting_dtor(unsigned int flags)
{
	this->NiBoundingVolume::~NiBoundingVolume();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_NiCapsuleBV_scalar_deleting_dtor

// @f4 0x141bee2e0
namespace ns_NiCapsuleBV_CalculateCapsule {
struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3& operator+=(const NiPoint3& arPt)
    {
        x += arPt.x;
        y += arPt.y;
        z += arPt.z;
        return *this;
    }

    NiPoint3& operator*=(float afScalar)
    {
        x *= afScalar;
        y *= afScalar;
        z *= afScalar;
        return *this;
    }
};

struct NiSegment {
    NiPoint3 m_kOrigin;
    NiPoint3 m_kDirection;
};

struct NiCapsule {
    NiSegment m_kSegment;
    float m_fRadius;
};

class NiBoundingVolume {
public:
    virtual ~NiBoundingVolume();
};

class NiCapsuleBV : public NiBoundingVolume {
public:
    NiPoint3 m_kCenter;
    NiPoint3 m_kAxis;
    float m_fExtent;
    NiCapsule m_kCapsule;

protected:
    void CalculateCapsule();
};

// src: PC_PDB_2019 0x141bee2e0
void NiCapsuleBV::CalculateCapsule()
{
    NiPoint3* pOrigin = &m_kCapsule.m_kSegment.m_kOrigin;
    *pOrigin = m_kAxis;
    *pOrigin *= (m_kCapsule.m_fRadius - m_fExtent);
    *pOrigin += m_kCenter;

    NiPoint3* pDir = &m_kCapsule.m_kSegment.m_kDirection;
    *pDir = m_kAxis;
    *pDir *= (m_fExtent - m_kCapsule.m_fRadius) * 2.0f;
}
}   // namespace ns_NiCapsuleBV_CalculateCapsule

// @f4 0x141bee390
namespace ns_NiCapsuleBV_Create {
class MemoryManager;
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once
extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: Gamebryo (NiPoint3, copied float by float)
struct CapsulePoint3 {
    float x;
    float y;
    float z;

    CapsulePoint3(const CapsulePoint3& other) throw() : x(other.x), y(other.y), z(other.z) {}
};

class NiCapsuleBV;
class NiCapsuleBVView;
extern CapsulePoint3 NiPoint3_ZERO_2;   // NiPoint3::ZERO
extern CapsulePoint3 NiPoint3_UNIT_X;   // the default axis
extern float real_3f800000;           // 1.0
NiCapsuleBV* NiCapsuleBV_ctor_float_float_NiPoint3_NiPoint3(void* memory, float radius, float extent, CapsulePoint3 center, CapsulePoint3 axis);  // the constructor; returns it

// src: RTTI (slot 6 of NiCapsuleBV's vtable) and Gamebryo (Create): a new unit capsule on the engine heap (radius
// and extent 1, centered at the origin on the default axis).
NiCapsuleBV* Create(NiCapsuleBVView* volume)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x40, 0, false);
    if (memory) {
        return NiCapsuleBV_ctor_float_float_NiPoint3_NiPoint3(memory, real_3f800000, real_3f800000, NiPoint3_ZERO_2, NiPoint3_UNIT_X);
    }
    return 0;
}
}   // namespace ns_NiCapsuleBV_Create

// @f4 0x141bee4b0
namespace ns_NiCapsuleBV_Type {
class NiCapsuleBV;

unsigned int NiCapsuleBV_Type(const NiCapsuleBV*)
{
    return 2u;
}
}   // namespace ns_NiCapsuleBV_Type
