// Functions of gamebryo/corelibs/niparticle/NiPSysDragModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <stdint.h>
#include "NiObject.h"
#include <stddef.h>
#include "BSTArray.h"

// @f4 0x141c6ef50
namespace ns_NiPSysDragModifier_CreateClone {
// NiPSysDragModifier::CreateClone (vtable slot 26): makes a new modifier on
// the game heap (memory context 0x3E), copies the base modifier members, then
// copies the drag direction, percentage, range and range falloff.

extern __declspec(thread) uint32_t etMemContextS_2;

struct Point3_NiPSysDragModifier_CreateClone
{
	float x;
	float y;
	float z;
};

struct NiObject;
struct NiCloningProcess;

struct NiPSysDragModifier
{
	void* vtbl;
	char pad08[0x30];
	Point3_NiPSysDragModifier_CreateClone dragAxis;  // +0x38
	float percentage;               // +0x44
	float range;                    // +0x48
	float rangeFalloff;             // +0x4C
};

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);
NiPSysDragModifier* NiPSysDragModifier_ctor_void(void* memory);
void NiPSysModifier_CopyMembers(void* self, void* clone, void* cloning);

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

struct ContextSave_NiPSysDragModifier_CreateClone
{
	explicit ContextSave_NiPSysDragModifier_CreateClone(uint32_t a_context) : old(etMemContextS_2) { etMemContextS_2 = a_context; }
	void Restore() { etMemContextS_2 = old; }
	uint32_t old;
};

NiObject* NiPSysDragModifier_CreateClone(NiPSysDragModifier* self, NiCloningProcess* cloning)
{
	ContextSave_NiPSysDragModifier_CreateClone save(0x3E);
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(NiPSysDragModifier), 0, false);
	NiPSysDragModifier* clone;
	if (memory)
		clone = NiPSysDragModifier_ctor_void(memory);
	else
		clone = 0;
	NiPSysModifier_CopyMembers(self, clone, cloning);
	clone->dragAxis = self->dragAxis;
	clone->percentage = self->percentage;
	clone->range = self->range;
	clone->rangeFalloff = self->rangeFalloff;
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace ns_NiPSysDragModifier_CreateClone

// @f4 0x141c6f040
namespace ns_NiPSysDragModifier_CopyMembers {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x38];
	unsigned int u38;
	unsigned int u3c;
	unsigned int u40;
	unsigned int u44;
	unsigned int u48;
	unsigned int u4c;
};

struct Arg1
{
	char pad00[0x38];
	unsigned int u38;
	unsigned int u3c;
	unsigned int u40;
	unsigned int u44;
	unsigned int u48;
	unsigned int u4c;
};

void NiPSysModifier_CopyMembers();

void NiPSysDragModifier_CopyMembers(Object* apThis, Arg1* apArg1)
{
	NiPSysModifier_CopyMembers();
	apArg1->u38 = apThis->u38;
	apArg1->u3c = apThis->u3c;
	apArg1->u40 = apThis->u40;
	apArg1->u44 = apThis->u44;
	apArg1->u48 = apThis->u48;
	unsigned int v0 = apThis->u4c;
	apArg1->u4c = v0;
}
}   // namespace ns_NiPSysDragModifier_CopyMembers

// @f4 0x141c6f090
namespace ns_NiPSysDragModifier_LoadBinary {
// NiPSysDragModifier::LoadBinary (vtable slot 27): loads the base modifier
// data, the drag object link, the drag axis, percentage, range and falloff.

struct NiBinaryStream
{
	virtual void v00();
	virtual void v01();
	virtual void v02();
	virtual void v03();
	virtual void v04();
	virtual size_t DoRead(void* buffer, size_t bytes);
	size_t absolutePos;
};

struct NiStream
{
	char pad000[0x200];
	uint32_t fileVersion;  // +0x200
	char pad204[0x398 - 0x204];
	NiBinaryStream* istr;  // +0x398
};

inline void StreamRead(NiStream* stream, void* value, size_t bytes)
{
	NiBinaryStream* s = stream->istr;
	s->absolutePos += s->DoRead(value, bytes);
}

void NiStream_ReadLinkID(NiStream* stream);
void NiPoint3_LoadBinary_NiStream(NiPoint3* point, NiStream* stream);
struct NiPSysDragModifier
{
	char pad00[0x38];
	NiPoint3 dragAxis;  // +0x38
	float percentage;   // +0x44
	float range;        // +0x48
	float rangeFalloff; // +0x4C
};

void NiPSysModifier_LoadBinary(NiPSysDragModifier* self, NiStream* stream);

void NiPSysDragModifier_LoadBinary(NiPSysDragModifier* self, NiStream* stream)
{
	NiPSysModifier_LoadBinary(self, stream);
	NiStream_ReadLinkID(stream);
	NiPoint3_LoadBinary_NiStream(&self->dragAxis, stream);
	StreamRead(stream, &self->percentage, 4);
	StreamRead(stream, &self->range, 4);
	StreamRead(stream, &self->rangeFalloff, 4);
}
}   // namespace ns_NiPSysDragModifier_LoadBinary

// @f4 0x141c6f130
namespace ns_NiPSysDragModifier_LinkObject {
struct Object;

struct Object
{
	char pad00[0x30];
	unsigned __int64 u30;
};

unsigned __int64 NiPSysModifier_LinkObject();
unsigned __int64 NiStream_GetObjectFromLinkID(unsigned __int64);

void NiPSysDragModifier_LinkObject(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 r0 = NiPSysModifier_LinkObject();
	unsigned __int64 v0 = r0;
	unsigned __int64 r1 = NiStream_GetObjectFromLinkID(auiArg1);
	unsigned __int64 v1 = r1;
	apThis->u30 = v1;
}
}   // namespace ns_NiPSysDragModifier_LinkObject

// @f4 0x141c6f170
namespace ns_NiPSysDragModifier_RegisterStreamables {
void NiPSysModifier_RegisterStreamables();

void NiPSysDragModifier_RegisterStreamables(void)
{
    NiPSysModifier_RegisterStreamables();
    return;
}
}   // namespace ns_NiPSysDragModifier_RegisterStreamables

// @f4 0x141c6f180
namespace ns_NiPSysDragModifier_SaveBinary {
uint64_t NiPSysModifier_SaveBinary();
class DispatchInterface_24 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
uint64_t NiPoint3_SaveBinary_NiStream(uint64_t, uint64_t);
class DispatchInterface_4a {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface_68 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface_86 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t NiPSysDragModifier_SaveBinary(uint64_t arg1, uint64_t arg2)
{
    NiPSysModifier_SaveBinary();
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    reinterpret_cast<DispatchInterface_24*>(arg2)->Invoke(value3);
    NiPoint3_SaveBinary_NiStream(arg1 + 0x38, arg2);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult4 = reinterpret_cast<DispatchInterface_4a*>(value6)->Invoke(arg1 + 0x44, 4);
    *reinterpret_cast<uint64_t*>(value6 + 0x8) = (*reinterpret_cast<const uint64_t*>(value6 + 0x8) + callResult4);
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult5 = reinterpret_cast<DispatchInterface_68*>(value10)->Invoke(arg1 + 0x48, 4);
    *reinterpret_cast<uint64_t*>(value10 + 0x8) = (*reinterpret_cast<const uint64_t*>(value10 + 0x8) + callResult5);
    const uint64_t value14 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult6 = reinterpret_cast<DispatchInterface_86*>(value14)->Invoke(arg1 + 0x4c, 4);
    *reinterpret_cast<uint64_t*>(value14 + 0x8) = (*reinterpret_cast<const uint64_t*>(value14 + 0x8) + callResult6);
    return callResult6;
}
}   // namespace ns_NiPSysDragModifier_SaveBinary

// @f4 0x141c6f380
namespace ns_NiPSysDragModifier_ctor_char_NiAVObject_NiPoint3_float_float_float {
extern char NiPSysDragModifier_vftable[];

struct Vec3 {
    float x;
    float y;
    float z;
};

struct NiPSysDragModifier {
    void* vtbl;
    uint8_t pad8[0x28];
    void* parent;
    float axis[3];
    float percentage;
    float range;
    float rangeFalloff;
};

void* BSFixedString_ctor_char(void* buf, const char* s);
void BSFixedString_dtor(void* buf);
void* NiPSysModifier_ctor_BSFixedString_u_int(void* self, void* name, uint32_t order);

NiPSysDragModifier* NiPSysDragModifier_ctor_char_NiAVObject_NiPoint3_float_float_float(NiPSysDragModifier* self, const char* name, void* p, const Vec3* ax, float a, float b, float c)
{
    void* s;
    NiPSysModifier_ctor_BSFixedString_u_int(self, BSFixedString_ctor_char(&s, name), 0xfa0);
    BSFixedString_dtor(&s);
    self->parent = p;
    ((void**)self)[0] = NiPSysDragModifier_vftable;
    self->axis[0] = ax->x;
    self->axis[1] = ax->y;
    self->axis[2] = ax->z;
    self->percentage = a;
    self->range = b;
    self->rangeFalloff = c;
    return self;
}
}   // namespace ns_NiPSysDragModifier_ctor_char_NiAVObject_NiPoint3_float_float_float

// @f4 0x141c6f8b0
namespace ns_NiPSysDragModifier_ProcessClone {
// NiPSysDragModifier::ProcessClone (vtable slot 32): the clone takes the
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

struct NiPSysDragModifier {
    char pad00[0x30];
    NiObject* fieldObj; // +0x30
};

void NiPSysDragModifier_ProcessClone(NiPSysDragModifier* self, NiCloningProcess* cloning)
{
    NiPSysModifier_ProcessClone((NiObject*)self, cloning);
    NiObject* clone = 0;
    cloning->cloneMap.Lookup((NiObject*)self, clone);
    NiPSysDragModifier* dest = (NiPSysDragModifier*)clone;
    if (self->fieldObj) {
        NiObject* fieldClone;
        bool cloned = cloning->cloneMap.Lookup(self->fieldObj, fieldClone);
        dest->fieldObj = cloned ? fieldClone : self->fieldObj;
    }
}
}   // namespace ns_NiPSysDragModifier_ProcessClone

// @f4 0x141c6f9c0
namespace ns_NiPSysDragModifier_ctor_void {
// src: RTTI
class NiPoint3
{
public:
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    float x;
    float y;
    float z;
};

extern const NiPoint3 NiPoint3_UNIT_X; // the default drag axis

class NiPSysDragModifier;

void NiPSysModifier_ctor_void(NiPSysDragModifier* modifier); // base class constructor

// The intermediate base: its inline constructor clears the pointer at 0x30.
class NiPSysModifierBase
{
public:
    NiPSysModifierBase() : unk30(NULL) {}
    virtual ~NiPSysModifierBase() {}

    uint8_t unk08[0x28];
    void*   unk30; // 0x30
};

// src: RTTI
class NiPSysDragModifier : public NiPSysModifierBase
{
public:
    NiPSysDragModifier() : dragAxis(NiPoint3_UNIT_X), percentage(0.05f), range(3.402823466e+38f), rangeFalloff(3.402823466e+38f) {}
    virtual ~NiPSysDragModifier() {}

    NiPSysDragModifier* NiPSysDragModifier_ctor_void();

    NiPoint3 dragAxis;     // 0x38
    float    percentage;   // 0x44
    float    range;        // 0x48
    float    rangeFalloff; // 0x4C
};

// Constructor: the base, then the default drag settings.
NiPSysDragModifier* NiPSysDragModifier::NiPSysDragModifier_ctor_void()
{
    NiPSysModifier_ctor_void(this);
    this->NiPSysDragModifier::NiPSysDragModifier();
    return this;
}
}   // namespace ns_NiPSysDragModifier_ctor_void

// @f4 0x141c6fa30
namespace ns_CreateNS_NiPSysDragModifier_Create {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiPSysDragModifier_CreateObject();

void CreateNS_NiPSysDragModifier_Create(void)
{
    NiPSysDragModifier_CreateObject();
    return;
}
}   // namespace ns_CreateNS_NiPSysDragModifier_Create

// @f4 0x141c6fa50
namespace ns_NiPSysDragModifier_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPSysModifier_dtor(void*, int);

void* NiPSysDragModifier_scalar_deleting_dtor(void* apArg1, int apArg2)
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
}   // namespace ns_NiPSysDragModifier_scalar_deleting_dtor

// @f4 0x141c6fab0
namespace ns_NiPSysDragModifier_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiPSysDragModifier_ms_RTTI;

class NiPSysDragModifier {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysDragModifier::GetRTTI() const
{
    return &NiPSysDragModifier_ms_RTTI;
}
}   // namespace ns_NiPSysDragModifier_GetRTTI

// @f4 0x142af3220
namespace ns_init_NiPSysDragModifier_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysDragModifier_ms_RTTI;
extern TypeInfo NiPSysModifier_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysDragModifier type by name.  src: STRING "NiPSysDragModifier"
void init_NiPSysDragModifier_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysDragModifier_ms_RTTI, "NiPSysDragModifier", &NiPSysModifier_ms_RTTI);
}
}   // namespace ns_init_NiPSysDragModifier_ms_RTTI
