// Functions of bsshader/BSShaderMaterial in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xutility>
#include "MemoryManager.h"
#include <vector>
#include "BSTArray.h"
#include <new>
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x14283ab50
namespace ns_BSShaderMaterial_ctor {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A point or a size in 2D.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct NiPoint2 {
    float x;
    float y;
};

// A count of the owners of an object.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}

    uint32_t refCount;
};

// The settings a shader draws with.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSShaderMaterial : public BSIntrusiveRefCounted {
public:
    BSShaderMaterial();

    virtual ~BSShaderMaterial();
    NiPoint2 texCoordOffset[2];
    NiPoint2 texCoordScale[2];
    int32_t hashKey;
    uint32_t uniqueCode;
};

// src: modding community (Buffout 4 PDB)
BSShaderMaterial::BSShaderMaterial() : hashKey(-1), uniqueCode(0)
{
    texCoordOffset[0].x = 0.0f;
    texCoordOffset[0].y = 0.0f;
    texCoordOffset[1].x = 0.0f;
    texCoordOffset[1].y = 0.0f;
    texCoordScale[0].x = 1.0f;
    texCoordScale[1].x = 1.0f;
    texCoordScale[0].y = 1.0f;
    texCoordScale[1].y = 1.0f;
}
}   // namespace ns_BSShaderMaterial_ctor

// @f4 0x14283aba0
namespace ns_BSShaderMaterial_dtor {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char BSShaderMaterial_vftable[];
}

void BSShaderMaterial_dtor(void* self)
{
    *(void**)self = BSShaderMaterial_vftable;
}
}   // namespace ns_BSShaderMaterial_dtor

// @f4 0x14283ac80
namespace ns_BSShaderMaterial_Create {
// src: PC_PDB_2019 0x14283ac80 (BSShaderMaterial::Create, BSShader/BSShaderMaterial.cpp): makes a new default material.

// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();   // MemoryManager::UpdateInitState
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool alignedBlock) throw();   // MemoryManager::Allocate

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: modding community (NiPoint2)
class NiPoint2
{
public:
    float x;
    float y;
};

// src: PC_PDB_2019 (BSIntrusiveRefCounted)
class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    unsigned int uiRefCount;   // 00
};

// src: PC_PDB_2019 (BSShaderMaterial)
class BSShaderMaterial : public BSIntrusiveRefCounted
{
public:
    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* p);

    BSShaderMaterial() : uiHashKey(0xffffffff), uiUniqueCode(0)
    {
        kTexCoordOffset[0].x = 0.0f;
        kTexCoordOffset[0].y = 0.0f;
        kTexCoordOffset[1].x = 0.0f;
        kTexCoordOffset[1].y = 0.0f;
        kTexCoordScale[0].x = 1.0f;
        kTexCoordScale[1].x = 1.0f;
        kTexCoordScale[0].y = 1.0f;
        kTexCoordScale[1].y = 1.0f;
    }

    virtual ~BSShaderMaterial();
    virtual BSShaderMaterial* Create() const;

    NiPoint2 kTexCoordOffset[2];   // 0c
    NiPoint2 kTexCoordScale[2];    // 1c
    unsigned int uiHashKey;        // 2c
    unsigned int uiUniqueCode;     // 30
};

BSShaderMaterial* BSShaderMaterial::Create() const
{
    MemoryContextScope scope(0x1c);
    return new BSShaderMaterial;
}
}   // namespace ns_BSShaderMaterial_Create

// @f4 0x14283ad60
namespace ns_BSShaderMaterial_CopyMembers {
struct RecordPayload
{
    uint32_t firstWordPair[2];
    uint32_t secondWordPair[2];
    uint32_t thirdWordPair[2];
    uint32_t fourthWordPair[2];
};

struct Record
{
    uint32_t header[3];
    RecordPayload payload;
};

void BSShaderMaterial_CopyMembers(Record* destination, const Record& source)
{
    memcpy(destination->payload.firstWordPair, source.payload.firstWordPair, sizeof(source.payload.firstWordPair));
    memcpy(destination->payload.secondWordPair, source.payload.secondWordPair, sizeof(source.payload.secondWordPair));
    memcpy(destination->payload.thirdWordPair, source.payload.thirdWordPair, sizeof(source.payload.thirdWordPair));
    memcpy(destination->payload.fourthWordPair, source.payload.fourthWordPair, sizeof(source.payload.fourthWordPair));
}
}   // namespace ns_BSShaderMaterial_CopyMembers

// @f4 0x14283ad90
namespace ns_BSShaderMaterial_ComputeCRC32 {
class Object;
struct Localm28;

#pragma pack(push, 1)
class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual unsigned int V6();
	char pad08[0x4];
	unsigned __int64 uc;
	char pad14[0x8];
	unsigned __int64 u1c;
};
#pragma pack(pop)

struct Localm28
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
	unsigned int u14;
};

void BSCRC32_GenerateCRC_2(void*, unsigned int, unsigned int);
void BSCRC32_GenerateCRC(void*, void*, unsigned int, unsigned int);

unsigned int BSShaderMaterial_ComputeCRC32(Object* apThis, unsigned int auiArg1)
{
	Localm28 kLocalm28;
	kLocalm28.u10 = auiArg1;
	kLocalm28.u14 = 0;
	kLocalm28.u0 = apThis->uc;
	kLocalm28.u8 = apThis->u1c;
	unsigned int r0 = apThis->V6();
	unsigned int uiHash;
	BSCRC32_GenerateCRC_2(&uiHash, r0, 0);
	unsigned int uiResult;
	BSCRC32_GenerateCRC(&uiResult, &kLocalm28, 0x18, uiHash);
	return uiResult;
}
}   // namespace ns_BSShaderMaterial_ComputeCRC32

// @f4 0x14283adf0
namespace ns_BSShaderMaterial_GetDefault {
extern void* BSShaderMaterial_pDefault;

void* BSShaderMaterial_GetDefault()
{
    return BSShaderMaterial_pDefault;
}
}   // namespace ns_BSShaderMaterial_GetDefault

// @f4 0x14283ae00
namespace ns_BSShaderMaterial_CreateDefault {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    int m18; // +0x18
    int m1c; // +0x1c
    int m20; // +0x20
    int m24; // +0x24
    int m28; // +0x28
    unsigned int m2c; // +0x2c
    int m30; // +0x30
};

extern unsigned char BSShaderMaterial_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_BSMaterialManager;
extern void* BSShaderMaterial_pDefault;
void* BSMaterialManager_RegisterMaterial(void*, void*, int, int);

void BSShaderMaterial_CreateDefault()
{
    StackObj20 tmp;
    if (BSShaderMaterial_pDefault == 0)
    {
        tmp.m8 = 0;
        tmp.m30 = 0;
        tmp.m10 = 0;
        tmp.m0 = BSShaderMaterial_vftable;
        tmp.m18 = 0;
        tmp.m2c = 0xffffffff;
        tmp.m1c = 0x3f800000;
        tmp.m24 = 0x3f800000;
        tmp.m20 = 0x3f800000;
        tmp.m28 = 0x3f800000;
        BSShaderMaterial_pDefault = BSMaterialManager_RegisterMaterial(BSTSingletonSDMBase_pinstanceS_BSMaterialManager, &tmp, 0, 0);
    }
}
}   // namespace ns_BSShaderMaterial_CreateDefault

// @f4 0x14283ae80
namespace ns_BSShaderMaterial_DestroyDefault {
extern void* BSTSingletonSDMBase_pinstanceS_BSMaterialManager;
extern void* BSShaderMaterial_pDefault;
void BSMaterialManager_UnregisterMaterial(void*, void*);

void BSShaderMaterial_DestroyDefault()
{
    BSMaterialManager_UnregisterMaterial(BSTSingletonSDMBase_pinstanceS_BSMaterialManager, BSShaderMaterial_pDefault);
    BSShaderMaterial_pDefault = 0;
}
}   // namespace ns_BSShaderMaterial_DestroyDefault

// @f4 0x14283aeb0
namespace ns_BSShaderMaterial_DoIsCopy {
class BSShaderMaterial;

bool BSShaderMaterial_DoIsCopy(const BSShaderMaterial*)
{
    return true;
}
}   // namespace ns_BSShaderMaterial_DoIsCopy

// @f4 0x14283aec0
namespace ns_BSCRC32_CRC_BSShaderMaterial_ComputeCRC32_2_Databuffer {
// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

struct Object;
void BSCRC32_GenerateCRC(Handle* handle, Object* object, int kind, uint32_t value);

// The kind-24 handle for the object and value.
uint32_t BSCRC32_CRC_BSShaderMaterial_ComputeCRC32_2_Databuffer(Object* object, uint32_t value)
{
    Handle handle;
    BSCRC32_GenerateCRC(&handle, object, 24, value);
    return handle.value;
}
}   // namespace ns_BSCRC32_CRC_BSShaderMaterial_ComputeCRC32_2_Databuffer

// @f4 0x14283aef0
namespace ns_BSCRC32_CRC_BSShaderMaterial_ComputeCRC32_2_Databuffer_BSIntToType_24 {
void BSCRC32_GenerateCRC(uint32_t* result, const void* data, uint32_t size, uint32_t seed);  // checksum of a block of bytes

// Returns the checksum of the 0x18-byte object, continuing from seed.
uint32_t BSCRC32_CRC_BSShaderMaterial_ComputeCRC32_2_Databuffer_BSIntToType_24(const void* object, uint32_t seed, void* unused)
{
    uint32_t result;
    BSCRC32_GenerateCRC(&result, object, 0x18, seed);
    return result;
}
}   // namespace ns_BSCRC32_CRC_BSShaderMaterial_ComputeCRC32_2_Databuffer_BSIntToType_24

// @f4 0x14283af20
namespace ns_BSShaderMaterial_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (BSShaderMaterial, vtable slot 0 is its scalar deleting destructor)
class BSShaderMaterial
{
public:
	virtual ~BSShaderMaterial() {}

	void* BSShaderMaterial_scalar_deleting_dtor(unsigned int flags);
};

void* BSShaderMaterial::BSShaderMaterial_scalar_deleting_dtor(unsigned int flags)
{
	this->BSShaderMaterial::~BSShaderMaterial();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSShaderMaterial_scalar_deleting_dtor

// @f4 0x14283afa0
namespace ns_BSShaderMaterial_GetFeature {
class BSShaderMaterial;

int BSShaderMaterial_GetFeature(const BSShaderMaterial*)
{
    return 0;
}
}   // namespace ns_BSShaderMaterial_GetFeature

// @f4 0x14283afb0
namespace ns_BSShaderMaterial_GetType {
class BSShaderMaterial;

int BSShaderMaterial_GetType(const BSShaderMaterial*)
{
    return 0;
}
}   // namespace ns_BSShaderMaterial_GetType

// @f4 0x14283afc0
namespace ns_BSShaderMaterial_ReceiveValuesFromRootMaterial {
class BSShaderProperty;

class BSShaderMaterial {
public:
    virtual void ReceiveValuesFromRootMaterial(BSShaderProperty* property);
};

// src: RTTI identifies the owner. The modding community documents this BSShaderMaterial slot.
void BSShaderMaterial::ReceiveValuesFromRootMaterial(BSShaderProperty* property)
{
}
}   // namespace ns_BSShaderMaterial_ReceiveValuesFromRootMaterial

// @f4 0x142b4be20
namespace ns_init_BSShaderMaterialExtraData_TagS {
class BSFixedString;

extern BSFixedString BSShaderMaterialExtraData_TagS;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_BSShaderMaterialExtraData_TagS();

// src: The initializer's string literal supplies the name.
void InitializeSMEDFixedString()
{
    BSFixedString_ctor_char(&BSShaderMaterialExtraData_TagS, "SMED");
    atexit_atonexit(atexit_BSShaderMaterialExtraData_TagS);
}
}   // namespace ns_init_BSShaderMaterialExtraData_TagS

// @f4 0x142b4be50
namespace ns_init_BSShaderMaterialExtraData_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSShaderMaterialExtraData_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSShaderMaterialExtraData type by name.  src: STRING "BSShaderMaterialExtraData"
void init_BSShaderMaterialExtraData_ms_RTTI()
{
    NiRTTI_ctor(&BSShaderMaterialExtraData_ms_RTTI, "BSShaderMaterialExtraData", &NiExtraData_ms_RTTI);
}
}   // namespace ns_init_BSShaderMaterialExtraData_ms_RTTI

// @f4 0x142c094b0
namespace ns_atexit_BSShaderMaterialExtraData_TagS {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSShaderMaterialExtraData_TagS;
void BSFixedString_dtor(void *object);

void atexit_BSShaderMaterialExtraData_TagS() { BSFixedString_dtor(&BSShaderMaterialExtraData_TagS); }
}   // namespace ns_atexit_BSShaderMaterialExtraData_TagS
