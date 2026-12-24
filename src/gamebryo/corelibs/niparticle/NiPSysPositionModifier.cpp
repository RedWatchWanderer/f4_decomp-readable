// Functions of gamebryo/corelibs/niparticle/NiPSysPositionModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <float.h>

// @f4 0x141c76d00
namespace ns_NiPSysPositionModifier_CreateClone {
// NiPSysPositionModifier::CreateClone (vtable slot 26): makes a new object on the game
// heap (memory context 0x3E) and copies the base members into it.

extern __declspec(thread) uint32_t etMemContextS_2;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);
void NiPSysModifier_ctor_void(void* self);
void NiPSysModifier_CopyMembers(void* self, void* clone, void* cloning);

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern void* NiPSysPositionModifier_vftable;  // NiPSysPositionModifier vtable

struct NiObject;
struct NiCloningProcess;

struct ContextSave_NiPSysPositionModifier_CreateClone
{
	explicit ContextSave_NiPSysPositionModifier_CreateClone(uint32_t a_context) : old(etMemContextS_2) { etMemContextS_2 = a_context; }
	void Restore() { etMemContextS_2 = old; }
	uint32_t old;
};

struct NiPSysPositionModifier
{
	void* vtbl;
	char pad08[0x30 - 8];
};

NiObject* NiPSysPositionModifier_CreateClone(NiPSysPositionModifier* self, NiCloningProcess* cloning)
{
	ContextSave_NiPSysPositionModifier_CreateClone save(0x3E);
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(NiPSysPositionModifier), 0, false);
	NiPSysPositionModifier* clone;
	if (memory) {
		NiPSysModifier_ctor_void(memory);
		clone = (NiPSysPositionModifier*)memory;
		clone->vtbl = &NiPSysPositionModifier_vftable;
	} else
		clone = 0;
	NiPSysModifier_CopyMembers(self, clone, cloning);
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace ns_NiPSysPositionModifier_CreateClone

// @f4 0x141c76de0
namespace ns_NiPSysPositionModifier_LoadBinary {
void NiPSysModifier_LoadBinary();

void NiPSysPositionModifier_LoadBinary(void)
{
    NiPSysModifier_LoadBinary();
    return;
}
}   // namespace ns_NiPSysPositionModifier_LoadBinary

// @f4 0x141c76df0
namespace ns_NiPSysPositionModifier_LinkObject {
void NiPSysModifier_LinkObject();

void NiPSysPositionModifier_LinkObject(void)
{
    NiPSysModifier_LinkObject();
    return;
}
}   // namespace ns_NiPSysPositionModifier_LinkObject

// @f4 0x141c76e00
namespace ns_NiPSysPositionModifier_RegisterStreamables {
void NiPSysModifier_RegisterStreamables();

void NiPSysPositionModifier_RegisterStreamables(void)
{
    NiPSysModifier_RegisterStreamables();
    return;
}
}   // namespace ns_NiPSysPositionModifier_RegisterStreamables

// @f4 0x141c76e10
namespace ns_NiPSysPositionModifier_SaveBinary {
void NiPSysModifier_SaveBinary();

void NiPSysPositionModifier_SaveBinary(void)
{
    NiPSysModifier_SaveBinary();
    return;
}
}   // namespace ns_NiPSysPositionModifier_SaveBinary

// @f4 0x141c76e20
namespace ns_NiPSysPositionModifier_IsEqual {
void NiPSysModifier_IsEqual();

void NiPSysPositionModifier_IsEqual(void)
{
    NiPSysModifier_IsEqual();
    return;
}
}   // namespace ns_NiPSysPositionModifier_IsEqual

// @f4 0x141c76e30
namespace ns_NiPSysPositionModifier_CreateObject {
extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* NiPSysPositionModifier_vftable[];
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void NiPSysModifier_ctor_void(void* obj);
extern "C" __declspec(thread) uint32_t etMemContextS_2;

struct AutoTag {
    uint32_t prev;
    AutoTag(uint32_t v) {
        prev = etMemContextS_2;
        etMemContextS_2 = v;
    }
    ~AutoTag() {
        etMemContextS_2 = prev;
    }
};

struct CreatedObj {
    void* vtbl;
};

static inline void* GetMemMgr() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

// Allocates and initializes a NiPSysPositionModifier instance under TLS tag 0x3e.
// src: reasoned name
void* Create_NiPSysPositionModifier()
{
    AutoTag guard(0x3e);
    CreatedObj* obj = (CreatedObj*)MemoryManager_Allocate(GetMemMgr(), 0x30, 0, false);
    if (obj) {
        NiPSysModifier_ctor_void(obj);
        obj->vtbl = NiPSysPositionModifier_vftable;
        return obj;
    }
    return 0;
}
}   // namespace ns_NiPSysPositionModifier_CreateObject

// @f4 0x141c76f30
namespace ns_NiPSysPositionModifier_Update {
struct Vector3
{
    float x;
    float y;
    float z;

    Vector3 operator*(float scale) const
    {
        Vector3 result = { x * scale, y * scale, z * scale };
        return result;
    }

    Vector3 operator+(const Vector3& other) const
    {
        Vector3 result = { x + other.x, y + other.y, z + other.z };
        return result;
    }
};

struct MotionSample
{
    Vector3 velocity;
    float weight;
    uint32_t flags;
    float lastUpdate;
    uint64_t motionId;
};

struct MotionSource;
struct MotionSourceDispatch
{
    void (*inheritedMethods[45])();
    void (*refresh)(MotionSource* source);
};

struct MotionSource
{
    MotionSourceDispatch* dispatch;
    uint64_t ownerId;
    uint32_t flags;
    uint16_t count;
    uint8_t motionState[0x78];
    MotionSample* samples;
};

bool NiPSysPositionModifier_Update(void*, float time, MotionSource* source, Vector3* positions)
{
    source->dispatch->refresh(source);
    MotionSample* samples = source->samples;
    for (uint16_t index = 0; index < source->count; ++index)
    {
        MotionSample& sample = samples[index];
        float elapsed = time - sample.lastUpdate;
        Vector3 velocity = sample.velocity;
        if (!(elapsed >= 0.0f))
            elapsed = 0.0f;
        Vector3& position = positions[index];
        velocity.x *= elapsed;
        velocity.y *= elapsed;
        velocity.z *= elapsed;
        position.x = velocity.x + position.x;
        position.y = velocity.y + position.y;
        position.z = velocity.z + position.z;
        sample.lastUpdate = time;
    }
    return true;
}
}   // namespace ns_NiPSysPositionModifier_Update

// @f4 0x141c77000
namespace ns_NiPSysPositionModifier_ctor_void {
struct DispatchObject { const void* dispatch; };
extern const char NiPSysPositionModifier_vftable[];
void NiPSysModifier_ctor_void(DispatchObject* self);

DispatchObject* NiPSysPositionModifier_ctor_void(DispatchObject* self)
{
    NiPSysModifier_ctor_void(self);
    self->dispatch = NiPSysPositionModifier_vftable;
    return self;
}
}   // namespace ns_NiPSysPositionModifier_ctor_void

// @f4 0x141c77030
namespace ns_CreateNS_NiPSysPositionModifier_Create {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiPSysPositionModifier_CreateObject();

void CreateNS_NiPSysPositionModifier_Create(void)
{
    NiPSysPositionModifier_CreateObject();
    return;
}
}   // namespace ns_CreateNS_NiPSysPositionModifier_Create

// @f4 0x141c77050
namespace ns_NiPSysPositionModifier_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiPSysModifier_dtor(void*, int);

void* NiPSysPositionModifier_scalar_deleting_dtor(void* apArg1, int apArg2)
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
}   // namespace ns_NiPSysPositionModifier_scalar_deleting_dtor

// @f4 0x141c770b0
namespace ns_NiPSysPositionModifier_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiPSysPositionModifier_ms_RTTI;

class NiPSysPositionModifier {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysPositionModifier::GetRTTI() const
{
    return &NiPSysPositionModifier_ms_RTTI;
}
}   // namespace ns_NiPSysPositionModifier_GetRTTI

// @f4 0x142af3b00
namespace ns_init_NiPSysPositionModifier_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysPositionModifier_ms_RTTI;
extern TypeInfo NiPSysModifier_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysPositionModifier type by name.  src: STRING "NiPSysPositionModifier"
void init_NiPSysPositionModifier_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysPositionModifier_ms_RTTI, "NiPSysPositionModifier", &NiPSysModifier_ms_RTTI);
}
}   // namespace ns_init_NiPSysPositionModifier_ms_RTTI
