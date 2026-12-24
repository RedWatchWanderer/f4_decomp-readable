// Functions of gamebryo/corelibs/niparticle/NiPSysVolumeEmitter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x141c7f600
namespace ns_NiPSysVolumeEmitter_CopyMembers {
void NiPSysEmitter_CopyMembers();

void NiPSysVolumeEmitter_CopyMembers(void)
{
    NiPSysEmitter_CopyMembers();
    return;
}
}   // namespace ns_NiPSysVolumeEmitter_CopyMembers

// @f4 0x141c7f610
namespace ns_NiPSysVolumeEmitter_LoadBinary {
// NiPSysVolumeEmitter::LoadBinary (vtable slot 27): loads the base emitter data, then reads
// the link id of the emitter object.

struct NiPSysVolumeEmitter;
struct NiStream;

void NiPSysEmitter_LoadBinary(NiPSysVolumeEmitter* self, NiStream* stream);
void NiStream_ReadLinkID(NiStream* stream);

void NiPSysVolumeEmitter_LoadBinary(NiPSysVolumeEmitter* self, NiStream* stream)
{
	NiPSysEmitter_LoadBinary(self, stream);
	NiStream_ReadLinkID(stream);
}
}   // namespace ns_NiPSysVolumeEmitter_LoadBinary

// @f4 0x141c7f640
namespace ns_NiPSysVolumeEmitter_LinkObject {
struct Object;

struct Object
{
	char pad00[0x70];
	unsigned __int64 u70;
};

unsigned __int64 NiPSysEmitter_LinkObject();
unsigned __int64 NiStream_GetObjectFromLinkID(unsigned __int64);

void NiPSysVolumeEmitter_LinkObject(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 r0 = NiPSysEmitter_LinkObject();
	unsigned __int64 v0 = r0;
	unsigned __int64 r1 = NiStream_GetObjectFromLinkID(auiArg1);
	unsigned __int64 v1 = r1;
	apThis->u70 = v1;
}
}   // namespace ns_NiPSysVolumeEmitter_LinkObject

// @f4 0x141c7f680
namespace ns_NiPSysVolumeEmitter_RegisterStreamables {
void NiPSysEmitter_RegisterStreamables();

void NiPSysVolumeEmitter_RegisterStreamables(void)
{
    NiPSysEmitter_RegisterStreamables();
    return;
}
}   // namespace ns_NiPSysVolumeEmitter_RegisterStreamables

// @f4 0x141c7f690
namespace ns_NiPSysVolumeEmitter_SaveBinary {
class Arg1;
struct Object;

class Arg1
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11(unsigned __int64);
};

struct Object
{
	char pad00[0x70];
	unsigned __int64 u70;
};

void NiPSysEmitter_SaveBinary();

void NiPSysVolumeEmitter_SaveBinary(Object* apThis, Arg1* apArg1)
{
	NiPSysEmitter_SaveBinary();
	apArg1->V11(apThis->u70);
}
}   // namespace ns_NiPSysVolumeEmitter_SaveBinary

// @f4 0x141c7f6d0
namespace ns_NiPSysVolumeEmitter_IsEqual {
// NiPSysVolumeEmitter::IsEqual (vtable slot 31): equal when the base emitter
// data matches and both either have or lack an emitter object.

struct NiPSysVolumeEmitter
{
	char pad00[0x70];
	void* emitterObj;  // +0x70
};

bool NiPSysEmitter_IsEqual(NiPSysVolumeEmitter* self, NiPSysVolumeEmitter* other);

bool NiPSysVolumeEmitter_IsEqual(NiPSysVolumeEmitter* self, NiPSysVolumeEmitter* other)
{
	if (!NiPSysEmitter_IsEqual(self, other))
		return false;
	if (self->emitterObj && !other->emitterObj || !self->emitterObj && other->emitterObj)
		return false;
	return true;
}
}   // namespace ns_NiPSysVolumeEmitter_IsEqual

// @f4 0x141c7f730
namespace ns_NiPSysVolumeEmitter_ProcessClone {
// ProcessClone (vtable slot 32): the clone takes the
// cloned field object when one was made, else keeps the original one.


void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* out, uint64_t value, uint32_t seed);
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
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, (uint64_t)k, 0);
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

struct Owner {
    char pad00[0x70];
    NiObject* fieldObj; // +0x70
};

void NiPSysVolumeEmitter_ProcessClone(Owner* self, NiCloningProcess* cloning)
{
    NiPSysModifier_ProcessClone((NiObject*)self, cloning);
    NiObject* clone = 0;
    cloning->cloneMap.Lookup((NiObject*)self, clone);
    Owner* dest = (Owner*)clone;
    if (self->fieldObj) {
        NiObject* fieldClone;
        bool cloned = cloning->cloneMap.Lookup(self->fieldObj, fieldClone);
        dest->fieldObj = cloned ? fieldClone : self->fieldObj;
    }
}
}   // namespace ns_NiPSysVolumeEmitter_ProcessClone

// @f4 0x141c7f840
namespace ns_NiPSysVolumeEmitter_ctor_NiPSysVolumeEmitter {
class NiColorA
{
public:
    float r, g, b, a;
};

class NiAVObject;

// src: RTTI
class NiPSysEmitter
{
public:
    virtual void Unk00();
    char pad[0x68];

protected:
    NiPSysEmitter(const char* name, uint32_t id, float f1, float f2, float f3, float f4, float f5, float f6,
                  NiColorA color, float g1, float g2, float g3, float g4);
};

// src: RTTI
class NiPSysVolumeEmitter : public NiPSysEmitter
{
public:
    NiPSysVolumeEmitter(const char* name, NiAVObject* emitterObject, float f1, float f2, float f3,
                        float f4, float f5, float f6, NiColorA color, float g1, float g2, float g3, float g4);
    virtual void Unk08();

    NiAVObject* emitterObject;    // 0x70
};

NiPSysVolumeEmitter::NiPSysVolumeEmitter(const char* name, NiAVObject* object, float f1, float f2,
                                         float f3, float f4, float f5, float f6, NiColorA color, float g1,
                                         float g2, float g3, float g4)
    : NiPSysEmitter(name, 1000, f1, f2, f3, f4, f5, f6, color, g1, g2, g3, g4)
{
    emitterObject = object;
}
}   // namespace ns_NiPSysVolumeEmitter_ctor_NiPSysVolumeEmitter

// @f4 0x141c7f930
namespace ns_NiPSysVolumeEmitter_ctor_void {
struct Object
{
	void** pVtable;
	char pad08[0x68];
	unsigned __int64 uiValue;
};
extern void* NiPSysVolumeEmitter_vftable[];
void NiPSysEmitter_ctor_void(Object* apThis);

Object* NiPSysVolumeEmitter_ctor_void(Object* apThis)
{
	NiPSysEmitter_ctor_void(apThis);
	apThis->pVtable = NiPSysVolumeEmitter_vftable;
	apThis->uiValue = 0;
	return apThis;
}
}   // namespace ns_NiPSysVolumeEmitter_ctor_void

// @f4 0x141c7fc00
namespace ns_NiPSysVolumeEmitter_scalar_deleting_dtor {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

// Particle-system volume emitter (NiPSysVolumeEmitter).
struct ParticleVolumeEmitter
{
    ParticleVolumeEmitter* NiPSysVolumeEmitter_scalar_deleting_dtor(uint32_t flags);
};

void NiPSysModifier_dtor(ParticleVolumeEmitter* controller);

// Deleting destructor: runs the base destructor and frees the object when asked to.
ParticleVolumeEmitter* ParticleVolumeEmitter::NiPSysVolumeEmitter_scalar_deleting_dtor(uint32_t flags)
{
    NiPSysModifier_dtor(this);
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_NiPSysVolumeEmitter_scalar_deleting_dtor

// @f4 0x141c7fc60
namespace ns_NiPSysVolumeEmitter_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiPSysVolumeEmitter_ms_RTTI;

class NiPSysVolumeEmitter {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysVolumeEmitter::GetRTTI() const
{
    return &NiPSysVolumeEmitter_ms_RTTI;
}
}   // namespace ns_NiPSysVolumeEmitter_GetRTTI

// @f4 0x142af4000
namespace ns_init_NiPSysVolumeEmitter_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysVolumeEmitter_ms_RTTI;
extern TypeInfo NiPSysEmitter_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysVolumeEmitter type by name.  src: STRING "NiPSysVolumeEmitter"
void init_NiPSysVolumeEmitter_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysVolumeEmitter_ms_RTTI, "NiPSysVolumeEmitter", &NiPSysEmitter_ms_RTTI);
}
}   // namespace ns_init_NiPSysVolumeEmitter_ms_RTTI
