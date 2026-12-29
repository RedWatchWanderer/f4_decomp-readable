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

extern __declspec(thread) uint32_t etMemContextS;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);
void NiPSysFieldModifier_ctor(void* self);
void NiPSysFieldModifier_CopyMembers(void* self, void* clone, void* cloning);

struct Point3_NiPSysVortexFieldModifier_CreateClone
{
	float x;
	float y;
	float z;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern const Point3_NiPSysVortexFieldModifier_CreateClone NiPoint3_ZERO;  // default direction
extern void* NiPSysVortexFieldModifier_vftable;  // NiPSysVortexFieldModifier vtable

struct NiObject;
struct NiCloningProcess;

struct ContextSave_NiPSysVortexFieldModifier_CreateClone
{
	explicit ContextSave_NiPSysVortexFieldModifier_CreateClone(uint32_t a_context) : old(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = old; }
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
		NiPSysFieldModifier_ctor(memory);
		clone = (NiPSysVortexFieldModifier*)memory;
		clone->vtbl = &NiPSysVortexFieldModifier_vftable;
		clone->direction.x = NiPoint3_ZERO.x;
		clone->direction.y = NiPoint3_ZERO.y;
		clone->direction.z = NiPoint3_ZERO.z;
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
void NiPoint3_LoadBinary(NiPoint3* point, NiStream* stream);

void NiPSysVortexFieldModifier_LoadBinary(NiPSysVortexFieldModifier* self, NiStream* stream)
{
	NiPSysFieldModifier_LoadBinary(self, stream);
	NiPoint3_LoadBinary(&self->direction, stream);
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
void NiPoint3_SaveBinary(Member* member, Arg* arg);

// Lets the object and then its member handle the argument.
void Owner::NiPSysVortexFieldModifier_SaveBinary(Arg* arg)
{
    NiPSysFieldModifier_SaveBinary(this, arg);
    NiPoint3_SaveBinary(&member, arg);
}
}   // namespace ns_NiPSysVortexFieldModifier_SaveBinary

// @f4 0x141c7be10
namespace ns_NiPSysVortexFieldModifier_ctor_char {
struct Vec3 { float x, y, z; };
void* NiPSysFieldModifier_ctor_char(void* self, void* a, void* b, void* c, float d, bool e, float f);
struct NiPSysVortexFieldModifier {
    virtual ~NiPSysVortexFieldModifier() {}
    char pad[0x48];
    Vec3 direction;
    NiPSysVortexFieldModifier* NiPSysVortexFieldModifier_ctor_char(void* a, void* b, void* c, float d, bool e, float f, const Vec3& dir);
};
NiPSysVortexFieldModifier* NiPSysVortexFieldModifier::NiPSysVortexFieldModifier_ctor_char(void* a, void* b, void* c, float d, bool e, float f, const Vec3& dir) {
    NiPSysFieldModifier_ctor_char(this, a, b, c, d, e, f);
    this->NiPSysVortexFieldModifier::~NiPSysVortexFieldModifier();
    direction = dir;
    return this;
}
}   // namespace ns_NiPSysVortexFieldModifier_ctor_char

// @f4 0x141c7c3b0
namespace ns_NiPSysVortexFieldModifier_ProcessClone {
// NiPSysVortexFieldModifier::ProcessClone (vtable slot 32): the clone takes the
// cloned field object when one was made, else keeps the original one.

struct NiObject;

void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
void NiPSysModifier_ProcessClone(NiObject* self, void* cloning);

struct CloneMap {
    struct Entry {
        NiObject* key;
        NiObject* value;
        Entry* next;
    };

    bool Lookup(NiObject* k, NiObject*& v) const
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, (uint64_t)k, 0);
        Entry* result = 0;
        if (entries) {
            Entry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == k) {
                        result = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        Entry* e = result;
        bool ok = e != 0;
        if (ok)
            v = e->value;
        return ok;
    }

    uint32_t pad00;
    uint32_t capacity;  // +0x04
    uint64_t pad08;
    Entry* sentinel;    // +0x10
    uint64_t pad18;
    Entry* entries;     // +0x20
};

struct NiCloningProcess {
    void* pad00;
    CloneMap cloneMap;  // +0x08
};

struct NiPSysVortexFieldModifier {
    char pad00[0x30];
    NiObject* fieldObj; // +0x30
};

void NiPSysVortexFieldModifier_ProcessClone(NiPSysVortexFieldModifier* self, NiCloningProcess* cloning)
{
    NiPSysModifier_ProcessClone((NiObject*)self, cloning);
    NiObject* clone = 0;
    cloning->cloneMap.Lookup((NiObject*)self, clone);
    NiPSysVortexFieldModifier* dest = (NiPSysVortexFieldModifier*)clone;
    if (self->fieldObj) {
        NiObject* fieldClone;
        bool cloned = cloning->cloneMap.Lookup(self->fieldObj, fieldClone);
        dest->fieldObj = cloned ? fieldClone : self->fieldObj;
    }
}
}   // namespace ns_NiPSysVortexFieldModifier_ProcessClone

// @f4 0x141c7c4c0
namespace ns_NiPSysVortexFieldModifier_ctor {
uint64_t NiPSysFieldModifier_ctor();

extern unsigned char NiPSysVortexFieldModifier_vftable[];
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

uint64_t NiPSysVortexFieldModifier_ctor(uint64_t self)
{
    NiPSysFieldModifier_ctor();
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(NiPSysVortexFieldModifier_vftable);
    const float value3 = NiPoint3_ZERO;
    *reinterpret_cast<float*>(self + 0x50) = value3;
    const float value5 = NiPoint3_ZERO_y;
    *reinterpret_cast<float*>(self + 0x54) = value5;
    const float value7 = NiPoint3_ZERO_z;
    *reinterpret_cast<float*>(self + 0x58) = value7;
    return self;
}
}   // namespace ns_NiPSysVortexFieldModifier_ctor

// @f4 0x141c7cef0
namespace ns_CreateNS_NiPSysVortexFieldModifier_Create {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiPSysVortexFieldModifier_CreateObject();

void CreateNS_NiPSysVortexFieldModifier_Create(void)
{
    NiPSysVortexFieldModifier_CreateObject();
    return;
}
}   // namespace ns_CreateNS_NiPSysVortexFieldModifier_Create

// @f4 0x141c7cf10
namespace ns_NiPSysVortexFieldModifier_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPSysModifier_dtor(void*, int);

void* NiPSysVortexFieldModifier_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NiPSysModifier_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_NiPSysVortexFieldModifier_scalar_deleting_dtor

// @f4 0x141c7cf70
namespace ns_NiPSysVortexFieldModifier_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiPSysVortexFieldModifier_ms_RTTI;

class NiPSysVortexFieldModifier {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysVortexFieldModifier::GetRTTI() const
{
    return &NiPSysVortexFieldModifier_ms_RTTI;
}
}   // namespace ns_NiPSysVortexFieldModifier_GetRTTI

// @f4 0x142af3e80
namespace ns_init_NiPSysVortexFieldModifier_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysVortexFieldModifier_ms_RTTI;
extern TypeInfo NiPSysFieldModifier_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysVortexFieldModifier type by name.  src: STRING "NiPSysVortexFieldModifier"
void init_NiPSysVortexFieldModifier_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysVortexFieldModifier_ms_RTTI, "NiPSysVortexFieldModifier", &NiPSysFieldModifier_ms_RTTI);
}
}   // namespace ns_init_NiPSysVortexFieldModifier_ms_RTTI
