// Functions of bsmain/BSMergeInstancedTriShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>
#include "NiObject.h"
#include "NiPoint3.h"
#include "fields/BSFadeNode.h"

// @f4 0x141cd7c60
namespace ns_BSMergeInstancedTriShape_CopyMembers {
uint64_t BSTriShape_CopyMembers();
uint64_t BSGraphics_Renderer_IncRef_ByteBuffer(uint64_t, uint64_t);
uint64_t BSGraphics_Renderer_IncRef_StructuredBuffer(uint64_t, uint64_t);

extern unsigned char BSGraphics_gRenderer[];

uint64_t BSMergeInstancedTriShape_CopyMembers(uint64_t self, uint64_t pkDest)
{
    const uint64_t callResult1 = BSTriShape_CopyMembers();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0x170);
    if (value2 == 0) {
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self + 0x178);
        if (value3 == 0) {
            return callResult1;
        }
        const uint64_t callResult2 = BSGraphics_Renderer_IncRef_ByteBuffer(reinterpret_cast<uintptr_t>(BSGraphics_gRenderer), value3);
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(self + 0x178);
        *reinterpret_cast<uint64_t*>(pkDest + 0x178) = value5;
        return value5;
    }
    const uint64_t callResult2 = BSGraphics_Renderer_IncRef_StructuredBuffer(reinterpret_cast<uintptr_t>(BSGraphics_gRenderer), value2);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(self + 0x170);
    *reinterpret_cast<uint64_t*>(pkDest + 0x170) = value4;
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(self + 0x178);
    if (value6 == 0) {
        return value4;
    }
    BSGraphics_Renderer_IncRef_ByteBuffer(reinterpret_cast<uintptr_t>(BSGraphics_gRenderer), value6);
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(self + 0x178);
    *reinterpret_cast<uint64_t*>(pkDest + 0x178) = value8;
    return value8;
}
}   // namespace ns_BSMergeInstancedTriShape_CopyMembers

// @f4 0x141cd7ce0
namespace ns_BSMergeInstancedTriShape_LoadBinary {
class BSMergeInstancedTriShape;

void BSMergeInstancedTriShape_LoadBinary(BSMergeInstancedTriShape*)
{
}
}   // namespace ns_BSMergeInstancedTriShape_LoadBinary

// @f4 0x141cd7cf0
namespace ns_BSMergeInstancedTriShape_LinkObject {
void BSTriShape_LinkObject();

void BSMergeInstancedTriShape_LinkObject(void)
{
    BSTriShape_LinkObject();
    return;
}
}   // namespace ns_BSMergeInstancedTriShape_LinkObject

// @f4 0x141cd7d00
namespace ns_BSMergeInstancedTriShape_RegisterStreamables {
void BSTriShape_RegisterStreamables();

void BSMergeInstancedTriShape_RegisterStreamables(void)
{
    BSTriShape_RegisterStreamables();
    return;
}
}   // namespace ns_BSMergeInstancedTriShape_RegisterStreamables

// @f4 0x141cd7d10
namespace ns_BSMergeInstancedTriShape_SaveBinary {
class BSMergeInstancedTriShape;

void BSMergeInstancedTriShape_SaveBinary(BSMergeInstancedTriShape*)
{
}
}   // namespace ns_BSMergeInstancedTriShape_SaveBinary

// @f4 0x141cd7d20
namespace ns_BSMergeInstancedTriShape_IsEqual {
class BSMergeInstancedTriShape;

bool BSMergeInstancedTriShape_IsEqual(const BSMergeInstancedTriShape*)
{
    return false;
}
}   // namespace ns_BSMergeInstancedTriShape_IsEqual

// @f4 0x141cd7e00
namespace ns_BSMergeInstancedTriShape_ctor {
struct Object
{
	void** pVtable;
	char pad08[0x168];
	unsigned __int64 u170;
	unsigned __int64 u178;
};
extern void* BSMergeInstancedTriShape_vftable[];
void BSTriShape_ctor(Object* apThis);

Object* BSMergeInstancedTriShape_ctor(Object* apThis)
{
	BSTriShape_ctor(apThis);
	apThis->pVtable = BSMergeInstancedTriShape_vftable;
	apThis->u170 = 0;
	apThis->u178 = 0;
	return apThis;
}
}   // namespace ns_BSMergeInstancedTriShape_ctor

// @f4 0x141cd7e40
namespace ns_BSMergeInstancedTriShape_ctor_BSTriShape {
extern char BSMergeInstancedTriShape_vftable;
extern float NiPoint3_UNIT_ALL;
extern float NiPoint3_UNIT_ALL_y;
extern float NiPoint3_UNIT_ALL_z;
extern char BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256;
extern char BSTScatterTableKernel_deadbeef_NiObject_bool_256;
extern uint32_t NiObjectNET_ms_eCopyType;
extern uint8_t NiObjectNET_ms_cAppendCharacter;

struct ShapeObject
{
    void* vtable;
    uint8_t unk08[0x168];
    void* unk170;
    void* unk178;
};

struct Local1
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    void* unk10;
    uint64_t unk18;
    void* unk20;
    uint64_t unk28;
};

struct Local2
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    void* unk10;
    uint64_t unk18;
    void* unk20;
    uint32_t unk28;
    uint8_t unk2c;
    float unk30;
    float unk34;
    float unk38;
};

struct StackData
{
    void* scratch;
    Local1 local1;
    Local2 local2;
};

extern "C" void BSTriShape_ctor(ShapeObject* shape, void* record);
extern "C" void BSTriShape_CopyMembers(void* record, ShapeObject* shape, void* scratch);
extern "C" void BSTScatterTableBase_dtor_NiObject_bool_256(Local2* data);
extern "C" void BSTScatterTableBase_dtor_NiObject_BSTScatterTableHeapAllocator_256(Local1* data);

ShapeObject* BSMergeInstancedTriShape_ctor_BSTriShape(ShapeObject* shape, void* record)
{
    BSTriShape_ctor(shape, record);
    shape->vtable = &BSMergeInstancedTriShape_vftable;
    shape->unk170 = 0;
    shape->unk178 = 0;

    StackData data;
    data.local1.unk04 = 0;
    data.local1.unk08 = 0;
    data.local1.unk0c = 0;
    data.local2.unk30 = NiPoint3_UNIT_ALL;
    data.local2.unk34 = NiPoint3_UNIT_ALL_y;
    data.local2.unk38 = NiPoint3_UNIT_ALL_z;
    data.local1.unk10 = &BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256;
    data.local1.unk20 = 0;
    data.local2.unk10 = &BSTScatterTableKernel_deadbeef_NiObject_bool_256;
    data.local2.unk04 = 0;
    data.local2.unk08 = 0;
    data.local2.unk28 = NiObjectNET_ms_eCopyType;
    data.local2.unk0c = 0;
    data.local2.unk20 = 0;
    data.local2.unk2c = NiObjectNET_ms_cAppendCharacter;

    BSTriShape_CopyMembers(record, shape, &data.scratch);
    BSTScatterTableBase_dtor_NiObject_bool_256(&data.local2);
    BSTScatterTableBase_dtor_NiObject_BSTScatterTableHeapAllocator_256(&data.local1);
    return shape;
}
}   // namespace ns_BSMergeInstancedTriShape_ctor_BSTriShape

// @f4 0x141cd7f40
namespace ns_BSMergeInstancedTriShape_dtor {
// The object owning the two heap blocks.  src: reasoned name
struct Object {
    void*    vtable;     // +0x000
    uint8_t  pad008[0x168];
    void*    field170;   // +0x170
    void*    field178;   // +0x178
};

// The vtable restored by the destructor.  src: reasoned name
extern "C" char BSMergeInstancedTriShape_vftable[];

// The two block allocators.  src: reasoned name
extern "C" char BSGraphics_gRenderer[];
extern "C" char BSGraphics_gRenderer[];

extern "C" void BSGraphics_Renderer_DecRef_StructuredBuffer(void* allocator, void* block);
extern "C" void BSGraphics_Renderer_DecRef_ByteBuffer(void* allocator, void* block);
extern "C" void BSTriShape_dtor(Object* self);

// Releases the two blocks and runs the base destructor.  src: reasoned name
void BSMergeInstancedTriShape_dtor(Object* self)
{
    self->vtable = BSMergeInstancedTriShape_vftable;

    if (self->field170 != NULL)
    {
        BSGraphics_Renderer_DecRef_StructuredBuffer(BSGraphics_gRenderer, self->field170);
        self->field170 = NULL;
    }

    if (self->field178 != NULL)
    {
        BSGraphics_Renderer_DecRef_ByteBuffer(BSGraphics_gRenderer, self->field178);
        self->field178 = NULL;
    }

    BSTriShape_dtor(self);
}
}   // namespace ns_BSMergeInstancedTriShape_dtor

// @f4 0x141cd7fb0
namespace ns_BSMergeInstancedTriShape_GetStartIndex {
struct Counter {
    int32_t BSMergeInstancedTriShape_GetStartIndex(uint32_t flags) const;

    uint8_t unk000[0x1a0];
    int32_t counts[32];
};

// Returns three times the sum of the first counts when bit 7 is set.
int32_t Counter::BSMergeInstancedTriShape_GetStartIndex(uint32_t flags) const {
    int32_t total = 0;
    if ((flags & 0x80) > 0) {
        uint32_t count = flags & ~0x80u;
        for (uint32_t i = 0; i < count; ++i) {
            total += counts[i];
        }
    }
    return total * 3;
}
}   // namespace ns_BSMergeInstancedTriShape_GetStartIndex

// @f4 0x141cd8040
namespace ns_BSMergeInstancedTriShape_GetNumPrimitivesAtLodMode {
class BSTriShape
{
public:
    uint64_t unk00[46];
};

class BSMergeInstancedTriShape : public BSTriShape
{
public:
    unsigned int GetNumPrimitivesAtLodMode(unsigned int auiLODMode) const;

    void* pShapeDataBuffer;
    void* pLookupTableBuffer;
    uint32_t pVertexShaderConstants[8];
    unsigned int NumberOfPrimitivesInLodLevelA[3];
};

// src: PC_PDB_2019 0x141cd8040
unsigned int BSMergeInstancedTriShape::GetNumPrimitivesAtLodMode(unsigned int auiLODMode) const
{
    unsigned int uiTotal = 0;
    if ((auiLODMode & 0x80) > 0)
    {
        uiTotal = NumberOfPrimitivesInLodLevelA[auiLODMode & ~0x80u];
    }
    else
    {
        for (unsigned int i = 0; i < auiLODMode; ++i)
        {
            uiTotal += NumberOfPrimitivesInLodLevelA[i];
        }
    }
    return uiTotal;
}
}   // namespace ns_BSMergeInstancedTriShape_GetNumPrimitivesAtLodMode

// @f4 0x141cd80d0
namespace ns_BSMergeInstancedTriShape_SetupVertexShaderConstants {
struct Settings_141cd80d0 {
    uint8_t unk000[0x180];
    uint32_t unk180;
    uint32_t unk184;
    uint32_t unk188;
    uint32_t unk18c;
    uint32_t unk190;
    uint32_t unk194;
    uint64_t unk198;
};

void BSMergeInstancedTriShape_SetupVertexShaderConstants(Settings_141cd80d0* self, uint64_t mask, uint32_t value)
{
    uint64_t zero = 0;
    if (mask & 0x200800000000000ULL)
        self->unk180 = (uint32_t)(mask >> 14) & 0x3c;
    else
        self->unk180 = (uint32_t)zero;
    if (mask & 0x401000000000000ULL)
        self->unk184 = (uint32_t)(mask >> 18) & 0x3c;
    else
        self->unk184 = (uint32_t)zero;
    if (mask & 0x80200000000000ULL)
        self->unk188 = (uint32_t)(mask >> 6) & 0x3c;
    else
        self->unk188 = (uint32_t)zero;
    if (mask & 0x802000000000000ULL)
        self->unk18c = (uint32_t)(mask >> 22) & 0x3c;
    else
        self->unk18c = (uint32_t)zero;
    self->unk190 = (uint32_t)(mask << 2) & 0x3c;
    self->unk194 = value;
    self->unk198 = zero;
}
}   // namespace ns_BSMergeInstancedTriShape_SetupVertexShaderConstants

// @f4 0x141cd81a0
namespace ns_BSMergeInstancedTriShape_SetupShapeDataBuffer {
uint64_t BSGraphics_Renderer_CreateStructuredBuffer(uint64_t, uint32_t, uint64_t, uint32_t, uint8_t, uint64_t, uint8_t, uint8_t);

extern unsigned char BSGraphics_gRenderer[];

uint64_t BSMergeInstancedTriShape_SetupShapeDataBuffer(uint64_t self, uint64_t apShapeData, uint64_t aShapeCount)
{
    const uint64_t callResult1 = BSGraphics_Renderer_CreateStructuredBuffer(reinterpret_cast<uintptr_t>(BSGraphics_gRenderer), static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x50), aShapeCount, 0, 0, apShapeData, 0, 0);
    *reinterpret_cast<uint64_t*>(self + 0x170) = callResult1;
    return callResult1;
}
}   // namespace ns_BSMergeInstancedTriShape_SetupShapeDataBuffer

// @f4 0x141cd81f0
namespace ns_BSMergeInstancedTriShape_SetupShapeIdLookupTable {
struct Object;

struct Object
{
	char pad00[0x178];
	unsigned __int64 u178;
};

extern char BSGraphics_gRenderer[];
unsigned __int64 BSGraphics_Renderer_CreateByteBuffer(void*, unsigned int, unsigned __int64);

void BSMergeInstancedTriShape_SetupShapeIdLookupTable(Object* apThis, unsigned __int64 auiArg1, unsigned int auiArg2)
{
	unsigned __int64 createByteBuffer = BSGraphics_Renderer_CreateByteBuffer(BSGraphics_gRenderer, (unsigned int)auiArg2, auiArg1);
	unsigned __int64 v0 = createByteBuffer;
	apThis->u178 = v0;
}
}   // namespace ns_BSMergeInstancedTriShape_SetupShapeIdLookupTable

// @f4 0x141cd8220
namespace ns_BSMergeInstancedTriShape_OnVisible {
extern __declspec(thread) int etMemContextS;

struct Settings {
    uint8_t pad0[0x11d];
    uint8_t mode;
    uint8_t value;
};

struct Inner {
    uint8_t pad0[0x48];
    Settings* settings;
};

int BSMergeInstancedTriShape_GetNumPrimitivesAtLodMode(void* data, uint32_t value) throw();
void BSGeometry_OnVisible(void* data, void* value) throw();

struct ContextGuard {
    int saved;
    ContextGuard(int value) { saved = etMemContextS; etMemContextS = value; }
    ~ContextGuard() { etMemContextS = saved; }
};

class Data {
public:
    uint8_t pad0[0x138];
    Inner* inner;
    void BSMergeInstancedTriShape_OnVisible(void* arg);
};

void Data::BSMergeInstancedTriShape_OnVisible(void* arg)
{
    ContextGuard guard(0x3f);
    Settings* s = inner->settings;
    uint32_t value = s->value;
    bool other = s->mode != 2;
    bool first = BSMergeInstancedTriShape_GetNumPrimitivesAtLodMode(this, value) != 0;
    if (other) {
        other = BSMergeInstancedTriShape_GetNumPrimitivesAtLodMode(this, value | 0x80) != 0;
    }
    if (first || other) {
        BSGeometry_OnVisible(this, arg);
    }
}
}   // namespace ns_BSMergeInstancedTriShape_OnVisible

// @f4 0x141cd82f0
namespace ns_BSMergeInstancedTriShape_GetRenderable {
class BSMergeInstancedTriShape
{
public:
    unsigned int GetNumPrimitivesAtLodMode(unsigned int auiLODMode) const;
    bool GetRenderable(unsigned int auiLODMode, unsigned int auiFadeLOD, bool abMeshLODFade);
};

// src: PC_PDB_2019 0x141cd82f0
bool BSMergeInstancedTriShape::GetRenderable(unsigned int auiLODMode, unsigned int auiFadeLOD, bool abMeshLODFade)
{
    bool lodRenderable = GetNumPrimitivesAtLodMode(auiLODMode) != 0;
    bool fadeRenderable = abMeshLODFade;
    if (abMeshLODFade)
        fadeRenderable = GetNumPrimitivesAtLodMode(auiFadeLOD) != 0;
    return lodRenderable || fadeRenderable;
}
}   // namespace ns_BSMergeInstancedTriShape_GetRenderable

// @f4 0x141cd8370
namespace ns_BSMergeInstancedTriShape_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void BSMergeInstancedTriShape_dtor(void*, int);

void* BSMergeInstancedTriShape_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSMergeInstancedTriShape_dtor(apArg1, apArg2);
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
}   // namespace ns_BSMergeInstancedTriShape_scalar_deleting_dtor

// @f4 0x141cd83d0
namespace ns_BSMergeInstancedTriShape_GetRTTI {
class NiRTTI;
class BSMergeInstancedTriShape;
extern const NiRTTI BSMergeInstancedTriShape_ms_RTTI;

// src: RTTI identifies the receiver of BSMergeInstancedTriShape_GetRTTI_2. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSMergeInstancedTriShape_GetRTTI(const BSMergeInstancedTriShape*)
{
    return &BSMergeInstancedTriShape_ms_RTTI;
}
}   // namespace ns_BSMergeInstancedTriShape_GetRTTI

// @f4 0x141cd83e0
namespace ns_BSMergeInstancedTriShape_GetRenderableTris {
void BSMergeInstancedTriShape_GetNumPrimitivesAtLodMode();

void BSMergeInstancedTriShape_GetRenderableTris(void)
{
    BSMergeInstancedTriShape_GetNumPrimitivesAtLodMode();
    return;
}
}   // namespace ns_BSMergeInstancedTriShape_GetRenderableTris

// @f4 0x141cd83f0
namespace ns_BSMergeInstancedTriShape_IsBSMergeInstancedTriShape {
class BSMergeInstancedTriShape;

BSMergeInstancedTriShape* BSMergeInstancedTriShape_IsBSMergeInstancedTriShape(BSMergeInstancedTriShape* self)
{
    return self;
}
}   // namespace ns_BSMergeInstancedTriShape_IsBSMergeInstancedTriShape

// @f4 0x141cd8400
namespace ns_BSFadeNode_IsMeshLODFading {
bool BSFadeNode_IsMeshLODFading(const void* self)
{
    return *reinterpret_cast<const uint8_t*>(static_cast<const unsigned char*>(self) + 0x11d) != 0x2u;
}
}   // namespace ns_BSFadeNode_IsMeshLODFading

// @f4 0x141cd8410
namespace ns_BSFadeNode_QCurrentMeshLODFadingLevel {
// Reasoned: the flag byte at 0x11e with bit 7 forced on.
struct BSFadeNode_QCurrentMeshLODFadingLevel_Object
{
    uint32_t BSFadeNode_QCurrentMeshLODFadingLevel() const;

    uint8_t unk000[0x11e];
    uint8_t flags; // 0x11e
};

uint32_t BSFadeNode_QCurrentMeshLODFadingLevel_Object::BSFadeNode_QCurrentMeshLODFadingLevel() const
{
    return flags | 0x80;
}
}   // namespace ns_BSFadeNode_QCurrentMeshLODFadingLevel

// @f4 0x141cd8420
namespace ns_BSFadeNode_QCurrentMeshLODLevel {
// movzx eax, byte ptr [rcx + 0x11e]. // src: reasoned name

unsigned char BSFadeNode_QCurrentMeshLODLevel(void* self, void* a2)
{
    return ((fields::BSFadeNode *)self)->ucCurrentMeshLODLevel;
}
}   // namespace ns_BSFadeNode_QCurrentMeshLODLevel

// @f4 0x142af4dd0
namespace ns_init_BSMergeInstancedTriShape_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSMergeInstancedTriShape_ms_RTTI;
extern TypeInfo BSTriShape_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSMergeInstancedTriShape type by name.  src: STRING "BSMergeInstancedTriShape"
void init_BSMergeInstancedTriShape_ms_RTTI()
{
    NiRTTI_ctor(&BSMergeInstancedTriShape_ms_RTTI, "BSMergeInstancedTriShape", &BSTriShape_ms_RTTI);
}
}   // namespace ns_init_BSMergeInstancedTriShape_ms_RTTI
