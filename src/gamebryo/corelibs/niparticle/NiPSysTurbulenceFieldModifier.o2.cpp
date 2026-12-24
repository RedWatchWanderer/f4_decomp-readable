// Functions of gamebryo/corelibs/niparticle/NiPSysTurbulenceFieldModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "MemoryManager.h"
#include <float.h>

// @f4 0x141c7ad10
namespace ns_NiPSysTurbulenceFieldModifier_CreateClone {
// NiPSysTurbulenceFieldModifier::CreateClone (vtable slot 26): makes a new
// modifier on the game heap (memory context 0x3E), copies the base members,
// then copies the frequency and works out the frequency timer from it.

extern __declspec(thread) uint32_t etMemContextS_2;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);
void NiPSysFieldModifier_ctor_void(void* self) throw();
void NiPSysFieldModifier_CopyMembers(void* self, void* clone, void* cloning);

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern const float real_38d1b717;
extern const float real_3f800000;
extern void* NiPSysTurbulenceFieldModifier_vftable;  // NiPSysTurbulenceFieldModifier vtable

struct NiObject;
struct NiCloningProcess;

struct ContextSave_NiPSysTurbulenceFieldModifier_CreateClone
{
	explicit ContextSave_NiPSysTurbulenceFieldModifier_CreateClone(uint32_t a_context) : old(etMemContextS_2) { etMemContextS_2 = a_context; }
	void Restore() { etMemContextS_2 = old; }
	uint32_t old;
};

struct NiPSysTurbulenceFieldModifier
{
	void* vtbl;
	char pad08[0x48];
	float frequency;       // +0x50
	float frequencyTimer;  // +0x54
	float lastUpdateTime;  // +0x58
	uint32_t pad5C;
};

NiObject* NiPSysTurbulenceFieldModifier_CreateClone(NiPSysTurbulenceFieldModifier* self, NiCloningProcess* cloning)
{
	ContextSave_NiPSysTurbulenceFieldModifier_CreateClone save(0x3E);
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(NiPSysTurbulenceFieldModifier), 0, false);
	NiPSysTurbulenceFieldModifier* clone;
	if (memory) {
		NiPSysFieldModifier_ctor_void(memory);
		clone = (NiPSysTurbulenceFieldModifier*)memory;
		clone->frequency = 0.0f;
		clone->vtbl = &NiPSysTurbulenceFieldModifier_vftable;
		clone->lastUpdateTime = -3.402823466e+38f;
		clone->frequencyTimer = 10000.0f;
	} else
		clone = 0;
	NiPSysFieldModifier_CopyMembers(self, clone, cloning);
	float frequency = self->frequency;
	if (!(frequency >= real_38d1b717)) {
		clone->frequency = frequency;
		clone->frequencyTimer = 10000.0f;
	} else {
		clone->frequency = frequency;
		clone->frequencyTimer = real_3f800000 / frequency;
	}
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace ns_NiPSysTurbulenceFieldModifier_CreateClone

// @f4 0x141c7ae80
namespace ns_NiPSysTurbulenceFieldModifier_LoadBinary {
// NiPSysTurbulenceFieldModifier::LoadBinary (vtable slot 27): reads the base
// field-modifier data, then the frequency, and works out the frequency timer.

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
    char pad000[0x398];
    NiBinaryStream* istr;
};

struct NiPSysTurbulenceFieldModifier
{
    char pad00[0x50];
    float frequency;       // +0x50
    float frequencyTimer;  // +0x54
};

void NiPSysFieldModifier_LoadBinary(NiPSysTurbulenceFieldModifier* self, NiStream* stream);

extern const float real_38d1b717;
extern const float real_3f800000;

inline void StreamRead(NiStream* stream, float* value)
{
    NiBinaryStream* s = stream->istr;
    s->absolutePos += s->DoRead(value, 4);
}

void NiPSysTurbulenceFieldModifier_LoadBinary(NiPSysTurbulenceFieldModifier* self, NiStream* stream)
{
    NiPSysFieldModifier_LoadBinary(self, stream);
    StreamRead(stream, &self->frequency);
    float frequency = self->frequency;
    if (!(frequency >= real_38d1b717))
        self->frequencyTimer = 10000.0f;
    else
        self->frequencyTimer = real_3f800000 / frequency;
}
}   // namespace ns_NiPSysTurbulenceFieldModifier_LoadBinary

// @f4 0x141c7af10
namespace ns_NiPSysTurbulenceFieldModifier_LinkObject {
void NiPSysFieldModifier_LinkObject();

void NiPSysTurbulenceFieldModifier_LinkObject(void)
{
    NiPSysFieldModifier_LinkObject();
    return;
}
}   // namespace ns_NiPSysTurbulenceFieldModifier_LinkObject

// @f4 0x141c7af20
namespace ns_NiPSysTurbulenceFieldModifier_RegisterStreamables {
void NiPSysFieldModifier_RegisterStreamables();

void NiPSysTurbulenceFieldModifier_RegisterStreamables(void)
{
    NiPSysFieldModifier_RegisterStreamables();
    return;
}
}   // namespace ns_NiPSysTurbulenceFieldModifier_RegisterStreamables

// @f4 0x141c7af30
namespace ns_NiPSysTurbulenceFieldModifier_SaveBinary {
struct BinaryStream
{
    virtual void Destroy();
    virtual bool IsValid() const;
    virtual void Seek(int32_t distance);
    virtual size_t Position() const;
    virtual void SetEndianSwap(bool enabled);
    virtual size_t Read(void* data, size_t size);
    virtual size_t Write(const void* data, size_t size);

    size_t bytesTransferred;
};

struct NiStream
{
    BinaryStream* Output() const
    {
        const size_t outputOffset = 0x3a0;
        const char* storage = reinterpret_cast<const char*>(this);
        return *reinterpret_cast<BinaryStream* const*>(storage + outputOffset);
    }
};

struct NiPSysTurbulenceFieldModifier
{
    const float& Frequency() const
    {
        const size_t frequencyOffset = 0x50;
        const char* storage = reinterpret_cast<const char*>(this);
        return *reinterpret_cast<const float*>(storage + frequencyOffset);
    }

    void SaveBinary(NiStream* stream);
};

void NiPSysFieldModifier_SaveBinary(NiPSysTurbulenceFieldModifier* modifier, NiStream* stream);

void NiPSysTurbulenceFieldModifier::SaveBinary(NiStream* stream)
{
    NiPSysFieldModifier_SaveBinary(this, stream);
    BinaryStream* output = stream->Output();
    output->bytesTransferred += output->Write(&Frequency(), sizeof(float));
}
}   // namespace ns_NiPSysTurbulenceFieldModifier_SaveBinary

// @f4 0x141c7afd0
namespace ns_NiPSysTurbulenceFieldModifier_CreateObject {
extern __declspec(thread) uint32_t etMemContextS_2;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

extern const void* NiPSysTurbulenceFieldModifier_vftable[];

struct SavedContext
{
    uint32_t value;
};

// Particle-system turbulence field modifier (RTTI NiPSysTurbulenceFieldModifier).
struct NiPSysTurbulenceFieldModifier
{
    const void* const* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint32_t unk50;
    float unk54;
    float unk58;
    uint32_t unk5C;

    NiPSysTurbulenceFieldModifier* NiPSysFieldModifier_ctor_void();
};

// Creates a turbulence field modifier in the particle-system memory context.
NiPSysTurbulenceFieldModifier* NiPSysTurbulenceFieldModifier_CreateObject()
{
    SavedContext saved = { etMemContextS_2 };
    etMemContextS_2 = 0x3e;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Instance_cbuffer.Allocate(0x60, 0, false);
    NiPSysTurbulenceFieldModifier* object = static_cast<NiPSysTurbulenceFieldModifier*>(memory);
    if (object)
    {
        object->NiPSysFieldModifier_ctor_void();
        object->unk50 = 0;
        object->vtable = NiPSysTurbulenceFieldModifier_vftable;
        object->unk58 = -FLT_MAX;
        object->unk54 = 10000.0f;
    }
    etMemContextS_2 = saved.value;
    return object;
}
}   // namespace ns_NiPSysTurbulenceFieldModifier_CreateObject

// @f4 0x142af3e10
namespace ns_init_NiPSysTurbulenceFieldModifier_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiPSysTurbulenceFieldModifier_ms_RTTI;
extern TypeInfo NiPSysFieldModifier_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiPSysTurbulenceFieldModifier type by name.  src: STRING "NiPSysTurbulenceFieldModifier"
void init_NiPSysTurbulenceFieldModifier_ms_RTTI()
{
    NiRTTI_ctor(&NiPSysTurbulenceFieldModifier_ms_RTTI, "NiPSysTurbulenceFieldModifier", &NiPSysFieldModifier_ms_RTTI);
}
}   // namespace ns_init_NiPSysTurbulenceFieldModifier_ms_RTTI
