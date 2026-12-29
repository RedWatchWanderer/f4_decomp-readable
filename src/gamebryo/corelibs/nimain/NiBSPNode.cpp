// Functions of gamebryo/corelibs/nimain/NiBSPNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include "Setting.h"
#include <xmmintrin.h>

// @f4 0x141bd05b0
namespace ns_NiBSPNode_CreateClone {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern const void* NiBSPNode_vftable[];

void MemoryManager_UpdateInitState(void* manager, unsigned* state);
void* MemoryManager_Allocate(void* manager, uint64_t size, unsigned alignment, bool inPlace);
void NiNode_ctor(void* node, int value);
void NiPlane_ctor(void* plane);
void NiTArray_SetSize_NiAVObject_NiTNewInterface(void* array, unsigned size);
void NiNode_CopyMembers(void* source, void* node, void* cloning);

struct NiPlane_141bd05b0 {
    float x;
    float y;
    float z;
    float w;

    NiPlane_141bd05b0& operator=(const NiPlane_141bd05b0& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        w = other.w;
        return *this;
    }
};

struct NiBSPNode_141bd05b0 {
    const void* vtbl;                     // +0x000
    unsigned char niNodeFields[0x118];    // +0x008
    unsigned char children[0x16];         // +0x120
    uint16_t growBy;                      // +0x136
    unsigned char reserved[8];            // +0x138
    NiPlane_141bd05b0 modelPlane;         // +0x140
    NiPlane_141bd05b0 worldPlane;         // +0x150
};

struct SavedContext {
    uint32_t value;

    void restore() const { etMemContextS = value; }
};

// NiBSPNode::CreateClone  // src: PC_PDB_2019 0x141bd05b0
NiBSPNode_141bd05b0* NiBSPNode_CreateClone(NiBSPNode_141bd05b0* source, void* cloning)
{
    const bool initNeeded = MemoryManager_Instance_uiinitFence != 2;
    const SavedContext saved = { etMemContextS };
    etMemContextS = 59;

    if (initNeeded)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* allocated = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x160, 0x10, true);
    NiBSPNode_141bd05b0* clone = (NiBSPNode_141bd05b0*)allocated;
    if (allocated) {
        NiNode_ctor(clone, 0);
        clone->vtbl = NiBSPNode_vftable;
        NiPlane_ctor(&clone->modelPlane);
        NiPlane_ctor(&clone->worldPlane);
        NiTArray_SetSize_NiAVObject_NiTNewInterface(&clone->children, 2);
        clone->growBy = 0;
    } else {
        clone = 0;
    }

    NiNode_CopyMembers(source, clone, cloning);
    clone->modelPlane = source->modelPlane;

    saved.restore();
    return clone;
}
}   // namespace ns_NiBSPNode_CreateClone

// @f4 0x141bd06f0
namespace ns_NiBSPNode_CopyMembers {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x140];
	unsigned int u140;
	unsigned int u144;
	unsigned int u148;
	unsigned int u14c;
};

struct Arg1
{
	char pad00[0x140];
	unsigned int u140;
	unsigned int u144;
	unsigned int u148;
	unsigned int u14c;
};

void NiNode_CopyMembers();

void NiBSPNode_CopyMembers(Object* apThis, Arg1* apArg1)
{
	NiNode_CopyMembers();
	apArg1->u140 = apThis->u140;
	apArg1->u144 = apThis->u144;
	apArg1->u148 = apThis->u148;
	unsigned int u14c2 = apThis->u14c;
	apArg1->u14c = u14c2;
}
}   // namespace ns_NiBSPNode_CopyMembers

// @f4 0x141bd0750
namespace ns_NiBSPNode_LoadBinary {
struct Arg;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x140.  src: reasoned name
struct Owner {
    char unknown000[0x140];
    Member member;

    void NiBSPNode_LoadBinary(Arg* arg);
};

void NiNode_LoadBinary(Owner* owner, Arg* arg);
void NiPlane_LoadBinary(Member* member, Arg* arg);

// Lets the object and then its member handle the argument.
void Owner::NiBSPNode_LoadBinary(Arg* arg)
{
    NiNode_LoadBinary(this, arg);
    NiPlane_LoadBinary(&member, arg);
}
}   // namespace ns_NiBSPNode_LoadBinary

// @f4 0x141bd0790
namespace ns_NiBSPNode_LinkObject {
void NiNode_LinkObject();

void NiBSPNode_LinkObject(void)
{
    NiNode_LinkObject();
    return;
}
}   // namespace ns_NiBSPNode_LinkObject

// @f4 0x141bd07a0
namespace ns_NiBSPNode_RegisterStreamables {
void NiNode_RegisterStreamables();

void NiBSPNode_RegisterStreamables(void)
{
    NiNode_RegisterStreamables();
    return;
}
}   // namespace ns_NiBSPNode_RegisterStreamables

// @f4 0x141bd07b0
namespace ns_NiBSPNode_SaveBinary {
struct Arg;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x140.  src: reasoned name
struct Owner {
    char unknown000[0x140];
    Member member;

    void NiBSPNode_SaveBinary(Arg* arg);
};

void NiNode_SaveBinary(Owner* owner, Arg* arg);
void NiPlane_SaveBinary(Member* member, Arg* arg);

// Lets the object and then its member handle the argument.
void Owner::NiBSPNode_SaveBinary(Arg* arg)
{
    NiNode_SaveBinary(this, arg);
    NiPlane_SaveBinary(&member, arg);
}
}   // namespace ns_NiBSPNode_SaveBinary

// @f4 0x141bd0a80
namespace ns_NiBSPNode_UpdateWorldData {
void NiAVObject_UpdateWorldData(void*);
void NiBSPNode_UpdateWorldPlane(void*);

void NiBSPNode_UpdateWorldData(void* apArg1)
{
    NiAVObject_UpdateWorldData(apArg1);
    NiBSPNode_UpdateWorldPlane(apArg1);
}
}   // namespace ns_NiBSPNode_UpdateWorldData

// @f4 0x141bd0ab0
namespace ns_NiBSPNode_UpdateWorldPlane {
// Reference: FNV nibspnode.cpp; target uses scalar float precision.
struct Vector {float x,y,z;Vector(){}Vector& operator=(const Vector& v){x=v.x;y=v.y;z=v.z;return *this;}Vector(float a,float b,float c):x(a),y(b),z(c){}float Dot(const Vector& b)const{return x*b.x+y*b.y+z*b.z;}};
struct PlaneValue {Vector normal;float constant;PlaneValue(){}PlaneValue(const Vector& n,float c):normal(n),constant(c){}};
struct Matrix {Vector a;float padA;Vector b;float padB;Vector c;float padC;Vector operator*(const Vector& v)const{return Vector(a.x*v.x+b.x*v.y+c.x*v.z,a.y*v.x+b.y*v.y+c.y*v.z,a.z*v.x+b.z*v.y+c.z*v.z);}};
struct Plane {
unsigned int field0;
unsigned int field4;
unsigned int field8;
unsigned int fieldc;
unsigned int field10;
unsigned int field14;
unsigned int field18;
unsigned int field1c;
unsigned int field20;
unsigned int field24;
unsigned int field28;
unsigned int field2c;
unsigned int field30;
unsigned int field34;
unsigned int field38;
unsigned int field3c;
unsigned int field40;
unsigned int field44;
unsigned int field48;
unsigned int field4c;
unsigned int field50;
unsigned int field54;
unsigned int field58;
unsigned int field5c;
unsigned int field60;
unsigned int field64;
unsigned int field68;
unsigned int field6c;
Matrix rotation;Vector translation;float scale;
unsigned int fieldb0;
unsigned int fieldb4;
unsigned int fieldb8;
unsigned int fieldbc;
unsigned int fieldc0;
unsigned int fieldc4;
unsigned int fieldc8;
unsigned int fieldcc;
unsigned int fieldd0;
unsigned int fieldd4;
unsigned int fieldd8;
unsigned int fielddc;
unsigned int fielde0;
unsigned int fielde4;
unsigned int fielde8;
unsigned int fieldec;
unsigned int fieldf0;
unsigned int fieldf4;
unsigned int fieldf8;
unsigned int fieldfc;
unsigned int field100;
unsigned int field104;
unsigned int field108;
unsigned int field10c;
unsigned int field110;
unsigned int field114;
unsigned int field118;
unsigned int field11c;
unsigned int field120;
unsigned int field124;
unsigned int field128;
unsigned int field12c;
unsigned int field130;
unsigned int field134;
unsigned int field138;
unsigned int field13c;
PlaneValue model,world;
 void NiBSPNode_UpdateWorldPlane();
};
void Plane::NiBSPNode_UpdateWorldPlane(){Vector normal=rotation*model.normal;float constant=translation.Dot(normal);world=PlaneValue(normal,constant+scale*model.constant);}
}   // namespace ns_NiBSPNode_UpdateWorldPlane

// @f4 0x141bd0bc0
namespace ns_NiBSPNode_ctor {
extern "C" void* NiBSPNode_vftable;
extern "C" void NiNode_ctor(void* self, uint32_t flags);
extern "C" void NiPlane_ctor(void* self);
extern "C" void NiTArray_SetSize_NiAVObject_NiTNewInterface(void* self, uint32_t value);

struct NiBSPNode_141bd0bc0 {
    void* vtable;
    uint8_t unk08[0x118];
    uint8_t unk120[0x16];
    uint16_t unk136;
    uint8_t unk138[0x08];
    uint8_t unk140[0x10];
    uint8_t unk150[0x08];
};

extern "C" NiBSPNode_141bd0bc0* NiBSPNode_ctor(NiBSPNode_141bd0bc0* self)
{
    NiNode_ctor(self, 0);
    self->vtable = &NiBSPNode_vftable;
    NiPlane_ctor(&self->unk140);
    NiPlane_ctor(&self->unk150);
    NiTArray_SetSize_NiAVObject_NiTNewInterface(&self->unk120, 2);
    self->unk136 = 0;
    return self;
}
}   // namespace ns_NiBSPNode_ctor

// @f4 0x141bd0ca0
namespace ns_NiBSPNode_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void NiNode_dtor(void*, int);

void* NiBSPNode_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NiNode_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 1);
    }
    return apArg1;
}
}   // namespace ns_NiBSPNode_scalar_deleting_dtor

// @f4 0x141bd0d00
namespace ns_NiBSPNode_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiBSPNode_ms_RTTI;

class NiBSPNode {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBSPNode::GetRTTI() const
{
    return &NiBSPNode_ms_RTTI;
}
}   // namespace ns_NiBSPNode_GetRTTI

// @f4 0x141bd0d10
namespace ns_NiPlane_SetNormal {
// src: REASONED copies the observed fields in order.
void CopyDword0To0And4To4And8To8_141bd0d10(uint32_t* dest, const uint32_t* src) {
    dest[0] = src[0];
    dest[1] = src[1];
    dest[2] = src[2];
}
}   // namespace ns_NiPlane_SetNormal

// @f4 0x142aefe70
namespace ns_init_NiBSPNode_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBSPNode_ms_RTTI;
extern TypeInfo NiNode_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBSPNode type by name.  src: STRING "NiBSPNode"
void init_NiBSPNode_ms_RTTI()
{
    NiRTTI_ctor(&NiBSPNode_ms_RTTI, "NiBSPNode", &NiNode_ms_RTTI);
}
}   // namespace ns_init_NiBSPNode_ms_RTTI
