// Functions of shared/tesforms/objects/BGSLensFlareSprite in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <stdint.h>

// @f4 0x1402f0290
namespace ns_BGSLensFlareSpriteData_LoadFrom {
namespace record_detail {
struct Reader {
    uintptr_t unknown00;
    uintptr_t unknown08;
    const uint8_t* cursor;
    void ReadByte(uint8_t& destination) {
        destination = *cursor;
        ++cursor;
    }
};
struct Quartet {
    uint8_t bytes[4];

    void Read(Reader& stream) {
        uint8_t* destination = bytes;
        for (unsigned i = 0; i < sizeof(bytes); ++i)
            stream.ReadByte(*destination++);
    }
};
}

// src: reasoned from copying 36 consecutive bytes and advancing the input cursor.
void ReadNineByteQuartets(record_detail::Quartet* out, record_detail::Reader* reader) {
    out[0].Read(*reader);
    out[1].Read(*reader);
    out[2].Read(*reader);
    out[3].Read(*reader);
    out[4].Read(*reader);
    out[5].Read(*reader);
    out[6].Read(*reader);
    out[7].Read(*reader);
    out[8].Read(*reader);
}
}   // namespace ns_BGSLensFlareSpriteData_LoadFrom

// @f4 0x1402f04c0
namespace ns_BGSLensFlareSprite_ctor {
struct Member50
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x48];
	Member50 k50;
};
void BSLensFlareSpriteRenderData_ctor(Object* apThis);
extern void* BGSLensFlareSprite_vftable[];
void TESTexture_ctor(void* apThis);

Object* BGSLensFlareSprite_ctor(Object* apThis)
{
	BSLensFlareSpriteRenderData_ctor(apThis);
	apThis->pVtable = BGSLensFlareSprite_vftable;
	TESTexture_ctor(&apThis->k50);
	return apThis;
}
}   // namespace ns_BGSLensFlareSprite_ctor

// @f4 0x1402f04f0
namespace ns_BGSLensFlareSprite_StartTextureLoad {
struct Object;

struct Member38_Object
{
	char data[0x20];
};

struct Member58_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x38];
	Member38_Object k38;
	Member58_Object k58;
};

void BSFixedString_operator_assign(void*, void*);
void BSLensFlareSpriteRenderData_StartTextureLoad(Object*);

void BGSLensFlareSprite_StartTextureLoad(Object* apThis)
{
	BSFixedString_operator_assign(&apThis->k38, &apThis->k58);
	BSLensFlareSpriteRenderData_StartTextureLoad(apThis);
}
}   // namespace ns_BGSLensFlareSprite_StartTextureLoad

// @f4 0x1402f0520
namespace ns_BGSLensFlareSprite_Load {
struct Object;

struct Member10_Object
{
	char data[0x40];
};

struct Member50_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
	Member50_Object k50;
};

unsigned int TESFile_GetTESChunk(unsigned __int64);
void TESFile_NextChunk(unsigned __int64);
void TESTexture_LoadTextureChunk(void*, unsigned __int64);
void TESFile_GetChunkDataStructStream_BGSLensFlareSpriteData(unsigned __int64, void*);

unsigned char BGSLensFlareSprite_Load(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned int tESChunk = TESFile_GetTESChunk(auiArg1);
	if ((unsigned int)tESChunk == 0x4d414e44)
	{
	TESFile_NextChunk(auiArg1);
	}
	unsigned int tESChunk2 = TESFile_GetTESChunk(auiArg1);
	if ((unsigned int)tESChunk2 == 0x4d414e46)
	{
	TESTexture_LoadTextureChunk(&apThis->k50, auiArg1);
	TESFile_NextChunk(auiArg1);
	}
	unsigned int tESChunk3 = TESFile_GetTESChunk(auiArg1);
	if ((unsigned int)tESChunk3 == 0x4453464c)
	{
	TESFile_GetChunkDataStructStream_BGSLensFlareSpriteData(auiArg1, &apThis->k10);
	TESFile_NextChunk(auiArg1);
	}
	return 1;
}
}   // namespace ns_BGSLensFlareSprite_Load

// @f4 0x1402f05f0
namespace ns_TESFile_GetChunkDataStructStream_BGSLensFlareSpriteData {
struct Object;

struct Object
{
    uint8_t pad0[0x2b0];
    unsigned short m2b0; // +0x2b0
    uint8_t pad2b2[0x6];
    int m2b8; // +0x2b8
};

struct StackObj20
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    unsigned short m18; // +0x18
};

unsigned char TESFile_GetChunkData_uint(Object*, void*, int);
void* BGSLensFlareSpriteData_LoadFrom(void*, void*);
void* BSStreamer_ScrapAllocator_Allocate(void*, void*);
void* BSStreamer_ScrapAllocator_Free(void*);

int TESFile_GetChunkDataStructStream_BGSLensFlareSpriteData(Object* apArg1, void* apArg2)
{
    StackObj20 tmp;
    tmp.m8 = apArg1->m2b8;
    BSStreamer_ScrapAllocator_Allocate(&tmp, apArg2);
    int value2 = apArg1->m2b0;
    tmp.m10 = tmp.m0;
    tmp.m18 = value2;
    unsigned char result2 = TESFile_GetChunkData_uint(apArg1, tmp.m0, tmp.m8);
    if (result2 != 0)
    {
        BGSLensFlareSpriteData_LoadFrom(apArg2, &tmp);
    }
    BSStreamer_ScrapAllocator_Free(&tmp);
    return result2;
}
}   // namespace ns_TESFile_GetChunkDataStructStream_BGSLensFlareSpriteData

// @f4 0x1402f0740
namespace ns_BGSLensFlareSprite_dtor {
// BGSLensFlareSprite_dtor: runs TESTexture_dtor on its part at +0x50, then BSLensFlareSpriteRenderData_dtor on itself.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00

    void TESTexture_dtor();
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    Inner part;  // 50

    void BSLensFlareSpriteRenderData_dtor();
    void BGSLensFlareSprite_dtor();
};

void Object::BGSLensFlareSprite_dtor()
{
    part.TESTexture_dtor();
    BSLensFlareSpriteRenderData_dtor();
}
}   // namespace ns_BGSLensFlareSprite_dtor

// @f4 0x1402f07f0
namespace ns_BGSLensFlareSprite_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap's start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* heap, int32_t* state);  // starts the heap on first use

void TESTexture_dtor(void* texture);  // TESTexture's destructor
void BSLensFlareSpriteRenderData_dtor(void* renderData);  // BSLensFlareSpriteRenderData's destructor

// One sprite of a lens flare; it extends BSLensFlareSpriteRenderData and holds its texture at +0x50.  src: RTTI
struct BGSLensFlareSprite {
    void* DeletingDestructor(uint32_t flags);
};

// Vtable slot 0: destroys the sprite and, when bit 0 of flags is set, returns its memory to the heap.
// src: RTTI (slot 0 of BGSLensFlareSprite's vtable, its scalar deleting destructor)
void* BGSLensFlareSprite::DeletingDestructor(uint32_t flags)
{
    TESTexture_dtor((char*)this + 0x50);
    BSLensFlareSpriteRenderData_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BGSLensFlareSprite_scalar_deleting_dtor

// @f4 0x1402f0860
namespace ns_BSLensFlareSpriteRenderData_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSLensFlareSpriteRenderData_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSLensFlareSpriteRenderData_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BSLensFlareSpriteRenderData_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSLensFlareSpriteRenderData_scalar_deleting_dtor
