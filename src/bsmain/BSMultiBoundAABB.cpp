// Functions of bsmain/BSMultiBoundAABB in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include <DirectXMath.h>

// @f4 0x141cab970
namespace ns_BSMultiBoundAABB_CreateClone {
extern MemoryManager MemoryManager_Instance_cbuffer;extern int MemoryManager_Instance_uiinitFence;void MemoryManager_UpdateInitState(MemoryManager*,int*);
struct Clone;struct Transform {unsigned x,y,z,w;};
struct Object {
virtual void slot0();
virtual void slot1();
virtual void slot2();
virtual void slot3();
virtual void slot4();
virtual void slot5();
virtual void slot6();
virtual void slot7();
virtual void slot8();
virtual void slot9();
virtual void slot10();
virtual void slot11();
virtual void slot12();
virtual void slot13();
virtual void slot14();
virtual void slot15();
virtual void slot16();
virtual void slot17();
virtual void slot18();
virtual void slot19();
virtual void slot20();
virtual void slot21();
virtual void slot22();
virtual void slot23();
virtual void slot24();
virtual void slot25();
virtual void slot26();
virtual void slot27();
virtual void slot28();
virtual void slot29();
virtual void slot30();
virtual void slot31();
virtual void slot32();
virtual void slot33();
virtual void slot34();
virtual void slot35();
virtual void slot36();
virtual void slot37();
virtual void slot38();
virtual void slot39();
virtual void slot40();
virtual void slot41();
virtual void slot42();
virtual void slot43();
virtual void slot44();
virtual void slot45();
virtual void slot46();
virtual void slot47();
virtual void SetTransform(const Transform*);void* field8;void* field10;void* field18;Transform transform;unsigned field30,field34,field38;Object* BSMultiBoundAABB_ctor_void();void BSMultiBoundShape_CopyMembers(Object*,Clone*);Object* BSMultiBoundAABB_CreateClone(Clone*);};
Object* Object::BSMultiBoundAABB_CreateClone(Clone* clone){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer,&MemoryManager_Instance_uiinitFence);Object* result=(Object*)MemoryManager_Instance_cbuffer.Allocate(0x40,16,true);if(result)result=result->BSMultiBoundAABB_ctor_void();else result=0;BSMultiBoundShape_CopyMembers(result,clone);result->SetTransform(&transform);result->field30=field30;result->field34=field34;result->field38=field38;return result;}
}   // namespace ns_BSMultiBoundAABB_CreateClone

// @f4 0x141caba20
namespace ns_BSMultiBoundAABB_CopyMembers {
extern "C" void BSMultiBoundShape_CopyMembers(void* self);

struct VTable {
    uint64_t unk_field_1[48];
    void (*func180)(void* self, void* arg);
};

struct Obj {
    uint64_t unk_field_2[6];
    uint32_t unk30;
    uint32_t unk34;
    uint32_t unk38;
};

extern "C" void BSMultiBoundAABB_CopyMembers(Obj* self, void* other)
{
    BSMultiBoundShape_CopyMembers(self);
    VTable* vt = *reinterpret_cast<VTable**>(other);
    vt->func180(other, reinterpret_cast<uint8_t*>(self) + 0x20);
    Obj* o = reinterpret_cast<Obj*>(other);
    o->unk30 = self->unk30;
    o->unk34 = self->unk34;
    o->unk38 = self->unk38;
}
}   // namespace ns_BSMultiBoundAABB_CopyMembers

// @f4 0x141caba70
namespace ns_BSMultiBoundAABB_LoadBinary {
// Reads an axis-aligned multi-bound: its base shape data, then its position and its extent.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiStream;

// Layout after CommonLibF4 NiPoint3.h.
class NiPoint3
{
public:
    void LoadBinary(NiStream& stream);   // reads the point

    float x;
    float y;
    float z;
};

// src: RTTI (BSMultiBoundShape)
class BSMultiBoundShape
{
public:
    void LoadBinary(NiStream& stream);   // BSMultiBoundShape::LoadBinary, the base class's own

    unsigned char unknown000[0x20];
};

// src: RTTI (BSMultiBoundAABB); its fields as the NIF format names them (NifTools nif.xml).
class BSMultiBoundAABB : public BSMultiBoundShape
{
public:
    void LoadBinary(NiStream& stream);

    NiPoint3 position;
    unsigned char unknown02C[0x4];
    NiPoint3 extent;
};

void BSMultiBoundAABB::LoadBinary(NiStream& stream)
{
    BSMultiBoundShape::LoadBinary(stream);
    position.LoadBinary(stream);
    extent.LoadBinary(stream);
}
}   // namespace ns_BSMultiBoundAABB_LoadBinary

// @f4 0x141cabab0
namespace ns_BSMultiBoundAABB_LinkObject {
void BSMultiBoundShape_LinkObject();

void BSMultiBoundAABB_LinkObject(void)
{
    BSMultiBoundShape_LinkObject();
    return;
}
}   // namespace ns_BSMultiBoundAABB_LinkObject

// @f4 0x141cabac0
namespace ns_BSMultiBoundAABB_RegisterStreamables {
unsigned char BSMultiBoundShape_RegisterStreamables();

bool BSMultiBoundAABB_RegisterStreamables()
{
    unsigned char result = BSMultiBoundShape_RegisterStreamables();
    return result != 0;
}
}   // namespace ns_BSMultiBoundAABB_RegisterStreamables

// @f4 0x141cabae0
namespace ns_BSMultiBoundAABB_SaveBinary {
struct Object;

struct Member20_Object
{
	char data[0x10];
};

struct Member30_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x20];
	Member20_Object k20;
	Member30_Object k30;
};

void BSMultiBoundShape_SaveBinary();
void NiPoint3_SaveBinary_NiStream(void*, unsigned __int64);

void BSMultiBoundAABB_SaveBinary(Object* apThis, unsigned __int64 auiArg1)
{
	BSMultiBoundShape_SaveBinary();
	NiPoint3_SaveBinary_NiStream(&apThis->k20, auiArg1);
	NiPoint3_SaveBinary_NiStream(&apThis->k30, auiArg1);
}
}   // namespace ns_BSMultiBoundAABB_SaveBinary

// @f4 0x141cabbb0
namespace ns_BSMultiBoundAABB_CreateObject {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);

struct Object
{
    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(size, 0x10, true);
    }
    char data[0x40];
};

Object* BSMultiBoundAABB_ctor_void(void* memory);

Object* BSMultiBoundAABB_CreateObject()
{
    void* memory = new Object;
    if (memory)
        return BSMultiBoundAABB_ctor_void(memory);
    return 0;
}
}   // namespace ns_BSMultiBoundAABB_CreateObject

// @f4 0x141cabc10
namespace ns_BSMultiBoundAABB_ctor_void {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x18];
	float f20;
	float f24;
	float f28;
	char pad2c[0x4];
	float f30;
	float f34;
	float f38;
};

extern float NiPoint3_ZERO_2;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern void* BSMultiBoundAABB_vftable[];
void BSMultiBoundShape_ctor();

Object* BSMultiBoundAABB_ctor_void(Object* apThis)
{
	BSMultiBoundShape_ctor();
	apThis->pVtable = BSMultiBoundAABB_vftable;
	apThis->f20 = NiPoint3_ZERO_2;
	apThis->f24 = NiPoint3_ZERO_y;
	apThis->f28 = NiPoint3_ZERO_z;
	apThis->f30 = NiPoint3_ZERO_2;
	float v0 = NiPoint3_ZERO_y;
	apThis->f34 = v0;
	apThis->f38 = NiPoint3_ZERO_z;
	return apThis;
}
}   // namespace ns_BSMultiBoundAABB_ctor_void

// @f4 0x141cabc90
namespace ns_BSMultiBoundAABB_QType {
class BSMultiBoundAABB;

unsigned int BSMultiBoundAABB_QType(const BSMultiBoundAABB*)
{
    return 0x1u;
}
}   // namespace ns_BSMultiBoundAABB_QType

// @f4 0x141cabca0
namespace ns_BSMultiBoundAABB_SetCenter {
// src: REASONED copies the observed fields in order.
void CopyDword0To20And4To24And8To28(uint32_t* dest, const uint32_t* src) {
    dest[8] = src[0];
    dest[9] = src[1];
    dest[10] = src[2];
}
}   // namespace ns_BSMultiBoundAABB_SetCenter

// @f4 0x141cabcc0
namespace ns_BSMultiBoundAABB_GetVertices {
// src: PC_PDB_2019 (BSMultiBoundShape; only its size matters here)
class BSMultiBoundShape
{
public:
    virtual ~BSMultiBoundShape();

    unsigned char pad_0008[0x20 - 0x8];
};

// src: PC_PDB_2019 (BSMultiBoundAABB: an axis-aligned box given by its centre and half extents, 0x40 bytes)
class BSMultiBoundAABB : public BSMultiBoundShape
{
public:
    void GetVertices(NiPoint3* apPoints) const;

    NiPoint3A Center;        // +0x20
    NiPoint3A HalfExtents;   // +0x30
};

// BSMultiBoundAABB::GetVertices: writes the box's eight corners.
// src: PC_PDB_2019 0x141cabcc0
void BSMultiBoundAABB::GetVertices(NiPoint3* apPoints) const
{
    float fMaxX = Center.x + HalfExtents.x;
    float fMinX = Center.x - HalfExtents.x;
    float fMaxY = Center.y + HalfExtents.y;
    float fMinY = Center.y - HalfExtents.y;
    float fMaxZ = Center.z + HalfExtents.z;
    float fMinZ = Center.z - HalfExtents.z;

    apPoints[0].x = fMaxX;
    apPoints[0].y = fMaxY;
    apPoints[0].z = fMaxZ;
    apPoints[1].x = fMaxX;
    apPoints[1].y = fMaxY;
    apPoints[1].z = fMinZ;
    apPoints[2].x = fMaxX;
    apPoints[2].y = fMinY;
    apPoints[2].z = fMaxZ;
    apPoints[3].x = fMaxX;
    apPoints[3].y = fMinY;
    apPoints[3].z = fMinZ;
    apPoints[4].x = fMinX;
    apPoints[4].y = fMaxY;
    apPoints[4].z = fMaxZ;
    apPoints[5].x = fMinX;
    apPoints[5].y = fMaxY;
    apPoints[5].z = fMinZ;
    apPoints[6].x = fMinX;
    apPoints[6].y = fMinY;
    apPoints[6].z = fMaxZ;
    apPoints[7].x = fMinX;
    apPoints[7].y = fMinY;
    apPoints[7].z = fMinZ;
}
}   // namespace ns_BSMultiBoundAABB_GetVertices

// @f4 0x141cabd90
namespace ns_BSMultiBoundAABB_CheckBound_NiBound {
// src: PC_PDB_2019 0x141cabd90

using namespace DirectX;

class __declspec(align(16)) NiPoint3A : public NiPoint3 {};
class NiBound
{
public:
    NiPoint3 m_kCenter;
    union { float m_fRadius; int m_iRadiusAsInt; };
};

class BSMultiBoundShape
{
public:
    enum BSMBIntersectResult { None, Partial, ContainsTarget };
    virtual BSMBIntersectResult CheckBound(const NiBound&) const;
private:
    unsigned char state[0x10];
};

class BSMultiBoundAABB : public BSMultiBoundShape
{
public:
    virtual BSMBIntersectResult CheckBound(const NiBound& aTargetBound) const;
    NiPoint3A Center;
    NiPoint3A HalfExtents;
};
static_assert(sizeof(BSMultiBoundAABB) == 0x40, "BSMultiBoundAABB layout");

inline XMVECTOR RepeatXInW(FXMVECTOR v)
{
    XMVECTORI32 lanes = {v.m128_i32[0], v.m128_i32[1], v.m128_i32[2], v.m128_i32[0]};
    return lanes.v;
}

BSMultiBoundShape::BSMBIntersectResult BSMultiBoundAABB::CheckBound(const NiBound& aTargetBound) const
{
    XMVECTOR extents = _mm_loadu_ps(reinterpret_cast<const float*>(&HalfExtents));
    XMVECTOR bound = _mm_loadu_ps(reinterpret_cast<const float*>(&aTargetBound));
    XMVECTOR radius = XMVectorSplatW(bound);
    XMVECTOR center = _mm_loadu_ps(reinterpret_cast<const float*>(&Center));
    XMVECTOR offset = XMVectorAbs(XMVectorSubtract(bound, center));

    XMVECTOR inner = XMVectorSubtract(offset, XMVectorSubtract(extents, radius));
    XMVECTOR outer = XMVectorSubtract(offset, XMVectorAdd(extents, radius));
    inner = RepeatXInW(inner);
    outer = RepeatXInW(outer);
    uint32_t innerFlags = XMVector4GreaterR(inner, XMVectorZero());
    uint32_t outerFlags = XMVector4GreaterR(outer, XMVectorZero());
    if ((innerFlags & XM_CRMASK_CR6FALSE) != 0)
        return ContainsTarget;
    return (outerFlags & XM_CRMASK_CR6FALSE) != 0 ? Partial : None;
}
}   // namespace ns_BSMultiBoundAABB_CheckBound_NiBound
