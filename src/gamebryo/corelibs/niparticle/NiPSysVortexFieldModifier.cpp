// Functions of gamebryo/corelibs/niparticle/NiPSysVortexFieldModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <float.h>
#include <xmmintrin.h>
#include "NiPoint3.h"

// @f4 0x141c7baf0
namespace ns_NiPSysVortexFieldModifier_CreateClone {
// NiPSysVortexFieldModifier::CreateClone (vtable slot 26): makes a new
// modifier on the game heap (memory context 0x3E), copies the base members,
// then copies the direction.

extern __declspec(thread) uint32_t etMemContextS_2;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);
void NiPSysFieldModifier_ctor_void(void* self);
void NiPSysFieldModifier_CopyMembers(void* self, void* clone, void* cloning);

struct Point3_NiPSysVortexFieldModifier_CreateClone
{
	float x;
	float y;
	float z;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern const Point3_NiPSysVortexFieldModifier_CreateClone NiPoint3_ZERO_2;  // default direction
extern void* NiPSysVortexFieldModifier_vftable;  // NiPSysVortexFieldModifier vtable

struct NiObject;
struct NiCloningProcess;

struct ContextSave_NiPSysVortexFieldModifier_CreateClone
{
	explicit ContextSave_NiPSysVortexFieldModifier_CreateClone(uint32_t a_context) : old(etMemContextS_2) { etMemContextS_2 = a_context; }
	void Restore() { etMemContextS_2 = old; }
	uint32_t old;
};

struct NiPSysVortexFieldModifier
{
	void* vtbl;
	char pad08[0x48];
	Point3_NiPSysVortexFieldModifier_CreateClone direction;   // +0x50
	uint32_t pad5C;
};

NiObject* NiPSysVortexFieldModifier_CreateClone(NiPSysVortexFieldModifier* self, NiCloningProcess* cloning)
{
	ContextSave_NiPSysVortexFieldModifier_CreateClone save(0x3E);
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(NiPSysVortexFieldModifier), 0, false);
	NiPSysVortexFieldModifier* clone;
	if (memory) {
		NiPSysFieldModifier_ctor_void(memory);
		clone = (NiPSysVortexFieldModifier*)memory;
		clone->vtbl = &NiPSysVortexFieldModifier_vftable;
		clone->direction.x = NiPoint3_ZERO_2.x;
		clone->direction.y = NiPoint3_ZERO_2.y;
		clone->direction.z = NiPoint3_ZERO_2.z;
	} else
		clone = 0;
	NiPSysFieldModifier_CopyMembers(self, clone, cloning);
	clone->direction = self->direction;
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace ns_NiPSysVortexFieldModifier_CreateClone

// @f4 0x141c7bc00
namespace ns_NiPSysVortexFieldModifier_CopyMembers {
extern "C" void NiPSysFieldModifier_CopyMembers(void* self, void* other);

extern "C" void NiPSysVortexFieldModifier_CopyMembers(void* self, void* other)
{
    uint8_t* dst = reinterpret_cast<uint8_t*>(other);
    uint8_t* src = reinterpret_cast<uint8_t*>(self);
    NiPSysFieldModifier_CopyMembers(self, other);
    *reinterpret_cast<uint32_t*>(dst + 0x50) = *reinterpret_cast<uint32_t*>(src + 0x50);
    *reinterpret_cast<uint32_t*>(dst + 0x54) = *reinterpret_cast<uint32_t*>(src + 0x54);
    *reinterpret_cast<uint32_t*>(dst + 0x58) = *reinterpret_cast<uint32_t*>(src + 0x58);
}
}   // namespace ns_NiPSysVortexFieldModifier_CopyMembers

// @f4 0x141c7bc40
namespace ns_NiPSysVortexFieldModifier_LoadBinary {
// NiPSysVortexFieldModifier::LoadBinary (vtable slot 27): loads the base
// field-modifier data, then the vortex direction.

struct NiStream;

struct NiPSysVortexFieldModifier
{
	char pad00[0x50];
	NiPoint3 direction;  // +0x50
};

void NiPSysFieldModifier_LoadBinary(NiPSysVortexFieldModifier* self, NiStream* stream);
void NiPoint3_LoadBinary_NiStream(NiPoint3* point, NiStream* stream);

void NiPSysVortexFieldModifier_LoadBinary(NiPSysVortexFieldModifier* self, NiStream* stream)
{
	NiPSysFieldModifier_LoadBinary(self, stream);
	NiPoint3_LoadBinary_NiStream(&self->direction, stream);
}
}   // namespace ns_NiPSysVortexFieldModifier_LoadBinary

// @f4 0x141c7bc80
namespace ns_NiPSysVortexFieldModifier_LinkObject {
void NiPSysFieldModifier_LinkObject();

void NiPSysVortexFieldModifier_LinkObject(void)
{
    NiPSysFieldModifier_LinkObject();
    return;
}
}   // namespace ns_NiPSysVortexFieldModifier_LinkObject

// @f4 0x141c7bc90
namespace ns_NiPSysVortexFieldModifier_RegisterStreamables {
void NiPSysFieldModifier_RegisterStreamables();

void NiPSysVortexFieldModifier_RegisterStreamables(void)
{
    NiPSysFieldModifier_RegisterStreamables();
    return;
}
}   // namespace ns_NiPSysVortexFieldModifier_RegisterStreamables

// @f4 0x141c7bca0
namespace ns_NiPSysVortexFieldModifier_SaveBinary {
struct Arg;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x50.  src: reasoned name
struct Owner {
    char unknown000[0x50];
    Member member;

    void NiPSysVortexFieldModifier_SaveBinary(Arg* arg);
};

void NiPSysFieldModifier_SaveBinary(Owner* owner, Arg* arg);
void NiPoint3_SaveBinary_NiStream(Member* member, Arg* arg);

// Lets the object and then its member handle the argument.
void Owner::NiPSysVortexFieldModifier_SaveBinary(Arg* arg)
{
    NiPSysFieldModifier_SaveBinary(this, arg);
    NiPoint3_SaveBinary_NiStream(&member, arg);
}
}   // namespace ns_NiPSysVortexFieldModifier_SaveBinary

// @f4 0x141c7be10
namespace ns_NiPSysVortexFieldModifier_ctor_char_NiAVObject_float_float_bool_float_NiPoint3 {
struct Vec3 { float x, y, z; };
void* NiPSysFieldModifier_ctor_char_NiAVObject_float_float_bool_float(void* self, void* a, void* b, void* c, float d, bool e, float f);
struct NiPSysVortexFieldModifier {
    virtual ~NiPSysVortexFieldModifier() {}
    char pad[0x48];
    Vec3 direction;
    NiPSysVortexFieldModifier* NiPSysVortexFieldModifier_ctor_char_NiAVObject_float_float_bool_float_NiPoint3(void* a, void* b, void* c, float d, bool e, float f, const Vec3& dir);
};
NiPSysVortexFieldModifier* NiPSysVortexFieldModifier::NiPSysVortexFieldModifier_ctor_char_NiAVObject_float_float_bool_float_NiPoint3(void* a, void* b, void* c, float d, bool e, float f, const Vec3& dir) {
    NiPSysFieldModifier_ctor_char_NiAVObject_float_float_bool_float(this, a, b, c, d, e, f);
    this->NiPSysVortexFieldModifier::~NiPSysVortexFieldModifier();
    direction = dir;
    return this;
}
}   // namespace ns_NiPSysVortexFieldModifier_ctor_char_NiAVObject_float_float_bool_float_NiPoint3
