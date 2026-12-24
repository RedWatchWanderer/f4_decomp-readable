// Functions of gamebryo/corelibs/niparticle/NiPSysMeshEmitter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "NiPoint3.h"

// @f4 0x141c588d0
namespace ns_NiPSysMeshEmitter_CreateClone {
// NiPSysMeshEmitter::CreateClone (vtable slot 26): makes a new mesh emitter on
// the game heap (memory context 0x3E, 16-byte aligned), copies the base emitter
// members, the mesh array grow size, the emission settings and the emit axis.

extern __declspec(thread) uint32_t etMemContextS_2;

struct NiObject;
struct NiCloningProcess;

struct EmitterMeshArray_NiPSysMeshEmitter_CreateClone
{
	void* vtbl;             // +0x00
	void* data;             // +0x08
	uint16_t capacity;      // +0x10
	uint16_t freeIndex;     // +0x12
	uint16_t size;          // +0x14
	uint16_t growBy;        // +0x16
};

struct NiPSysMeshEmitter
{
	void* vtbl;
	char pad08[0x98];
	bool dirty;                             // +0xA0
	char padA1[0xF];
	EmitterMeshArray_NiPSysMeshEmitter_CreateClone meshes;  // +0xB0
	char padC8[0x18];
	uint32_t initVelocityType;              // +0xE0
	uint32_t emissionType;                  // +0xE4
	char padE8[8];
	__m128 emissionAxis;                    // +0xF0
};

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);
NiPSysMeshEmitter* NiPSysMeshEmitter_ctor(void* memory);
void NiPSysEmitter_CopyMembers(void* self, void* clone, void* cloning);
void NiTArray_SetSize_NiPSysMeshEmitter(EmitterMeshArray_NiPSysMeshEmitter_CreateClone* array, uint16_t growBy);

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

struct ContextSave_NiPSysMeshEmitter_CreateClone
{
	explicit ContextSave_NiPSysMeshEmitter_CreateClone(uint32_t a_context) : old(etMemContextS_2) { etMemContextS_2 = a_context; }
	void Restore() { etMemContextS_2 = old; }
	uint32_t old;
};

NiObject* NiPSysMeshEmitter_CreateClone(NiPSysMeshEmitter* self, NiCloningProcess* cloning)
{
	ContextSave_NiPSysMeshEmitter_CreateClone save(0x3E);
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(NiPSysMeshEmitter), 0x10, true);
	NiPSysMeshEmitter* clone;
	if (memory)
		clone = NiPSysMeshEmitter_ctor(memory);
	else
		clone = 0;
	NiPSysEmitter_CopyMembers(self, clone, cloning);
	NiTArray_SetSize_NiPSysMeshEmitter(&clone->meshes, self->meshes.freeIndex);
	clone->initVelocityType = self->initVelocityType;
	clone->emissionType = self->emissionType;
	_mm_store_ps((float*)&clone->emissionAxis, _mm_load_ps((float*)&self->emissionAxis));
	clone->dirty = true;
	save.Restore();
	return (NiObject*)clone;
}
}   // namespace ns_NiPSysMeshEmitter_CreateClone

// @f4 0x141c589e0
namespace ns_NiPSysMeshEmitter_CopyMembers {
uint64_t NiPSysEmitter_CopyMembers();
uint64_t NiTArray_SetSize_NiPSysMeshEmitter(uint64_t, uint32_t);

uint32_t NiPSysMeshEmitter_CopyMembers(uint64_t arg1, uint64_t arg2)
{
    NiPSysEmitter_CopyMembers();
    const uint16_t value2 = *reinterpret_cast<const uint16_t*>(arg1 + 0xc2);
    NiTArray_SetSize_NiPSysMeshEmitter(arg2 + 0xb0, static_cast<uint32_t>(value2));
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg1 + 0xe0);
    *reinterpret_cast<uint32_t*>(arg2 + 0xe0) = value4;
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(arg1 + 0xe4);
    *reinterpret_cast<uint32_t*>(arg2 + 0xe4) = value6;
    const __m128 value8 = _mm_load_ps(reinterpret_cast<const float*>(arg1 + 0xf0));
    _mm_store_ps(reinterpret_cast<float*>(arg2 + 0xf0), value8);
    *reinterpret_cast<uint8_t*>(arg2 + 0xa0) = 1;
    return value6;
}
}   // namespace ns_NiPSysMeshEmitter_CopyMembers

// @f4 0x141c58a50
namespace ns_NiPSysMeshEmitter_LoadBinary {
// NiPSysMeshEmitter::LoadBinary (vtable slot 27): loads the base emitter
// data, the mesh link array, the initial velocity and emission types and the
// emission axis.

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
struct NiPSysMeshEmitter
{
	char pad00[0xE0];
	uint32_t velocityType;   // +0xE0
	uint32_t emissionType;   // +0xE4
	char padE8[8];
	NiPoint3 emissionAxis;   // +0xF0
};

void NiPSysEmitter_LoadBinary(NiPSysMeshEmitter* self, NiStream* stream);
void NiStream_ReadMultipleLinkIDs(NiStream* stream);

void NiPSysMeshEmitter_LoadBinary(NiPSysMeshEmitter* self, NiStream* stream)
{
	NiPSysEmitter_LoadBinary(self, stream);
	NiStream_ReadMultipleLinkIDs(stream);
	StreamRead(stream, &self->velocityType, 4);
	StreamRead(stream, &self->emissionType, 4);
	NiPoint3_LoadBinary_NiStream(&self->emissionAxis, stream);
}
}   // namespace ns_NiPSysMeshEmitter_LoadBinary

// @f4 0x141c58bd0
namespace ns_NiPSysMeshEmitter_RegisterStreamables {
// src: PC_PDB_2019 0x141c58bd0
class NiStream;

class NiPSysMeshEmitter
{
public:
    virtual bool RegisterStreamables(NiStream& kStream);
};

extern bool NiPSysEmitter_RegisterStreamables(NiPSysMeshEmitter* emitter, NiStream& kStream);

// src: PC_PDB_2019 0x141c58bd0
bool NiPSysMeshEmitter::RegisterStreamables(NiStream& kStream)
{
    return NiPSysEmitter_RegisterStreamables(this, kStream);
}
}   // namespace ns_NiPSysMeshEmitter_RegisterStreamables

// @f4 0x141c58be0
namespace ns_NiPSysMeshEmitter_SaveBinary {
class NiBinaryStream {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual uint64_t Write(const void* buffer, uint32_t size);

    uint64_t position;
};

class NiObject;

class NiStream {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void SaveLinkID(NiObject* object);

    uint8_t unk08[0x3a0 - 8];
    NiBinaryStream* output;
};

__forceinline void WriteValue(NiStream* stream, const void* value) {
    NiBinaryStream* output = stream->output;
    output->position += output->Write(value, 4);
}

struct NiBoundData {
    void NiPoint3_SaveBinary_NiStream(NiStream* stream);
};

struct NiSkinPartitionHolder {
    void NiPSysEmitter_SaveBinary(NiStream* stream);
    void NiPSysMeshEmitter_SaveBinary(NiStream* stream);

    uint8_t unk00[0xb8];
    NiObject** objects;
    uint8_t unkc0[2];
    uint16_t objectCount;
    uint8_t unkc4[0x1c];
    uint32_t first;
    uint32_t second;
    uint8_t unke8[8];
    NiBoundData bound;
};

// Saves the holder to the stream.
void NiSkinPartitionHolder::NiPSysMeshEmitter_SaveBinary(NiStream* stream) {
    NiPSysEmitter_SaveBinary(stream);
    uint32_t count = objectCount;
    WriteValue(stream, &count);
    for (uint32_t i = 0; i < count; ++i) {
        stream->SaveLinkID(objects[i]);
    }
    WriteValue(stream, &first);
    WriteValue(stream, &second);
    bound.NiPoint3_SaveBinary_NiStream(stream);
}
}   // namespace ns_NiPSysMeshEmitter_SaveBinary
