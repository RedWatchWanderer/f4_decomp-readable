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
#include "types/BSTriShape.h"
#include "types/BSMergeInstancedTriShape.h"
#include "types/BSFadeNode.h"

// @f4 0x141cd7c60  bsmain/BSMergeInstancedTriShape.cpp:65
namespace ns_BSMergeInstancedTriShape_CopyMembers {
uint64_t BSTriShape_CopyMembers();
uint64_t BSGraphics_Renderer_IncRef_ByteBuffer(uint64_t, uint64_t);
uint64_t BSGraphics_Renderer_IncRef_StructuredBuffer(uint64_t, uint64_t);

extern unsigned char BSGraphics_gRenderer[];

uint64_t BSMergeInstancedTriShape_CopyMembers(BSMergeInstancedTriShape* self, uint64_t pkDest)
{
    const uint64_t callResult1 = BSTriShape_CopyMembers();
    const uint64_t value2 = reinterpret_cast<uint64_t>(self->pShapeDataBuffer);
    if (value2 == 0) {
        const uint64_t value3 = reinterpret_cast<uint64_t>(self->pLookupTableBuffer);
        if (value3 == 0) {
            return callResult1;
        }
        const uint64_t callResult2 = BSGraphics_Renderer_IncRef_ByteBuffer(reinterpret_cast<uintptr_t>(BSGraphics_gRenderer), value3);
        const uint64_t value5 = reinterpret_cast<uint64_t>(self->pLookupTableBuffer);
        *reinterpret_cast<uint64_t*>(pkDest + 0x178) = value5;
        return value5;
    }
    const uint64_t callResult2 = BSGraphics_Renderer_IncRef_StructuredBuffer(reinterpret_cast<uintptr_t>(BSGraphics_gRenderer), value2);
    const uint64_t value4 = reinterpret_cast<uint64_t>(self->pShapeDataBuffer);
    *reinterpret_cast<uint64_t*>(pkDest + 0x170) = value4;
    const uint64_t value6 = reinterpret_cast<uint64_t>(self->pLookupTableBuffer);
    if (value6 == 0) {
        return value4;
    }
    BSGraphics_Renderer_IncRef_ByteBuffer(reinterpret_cast<uintptr_t>(BSGraphics_gRenderer), value6);
    const uint64_t value8 = reinterpret_cast<uint64_t>(self->pLookupTableBuffer);
    *reinterpret_cast<uint64_t*>(pkDest + 0x178) = value8;
    return value8;
}
}   // namespace ns_BSMergeInstancedTriShape_CopyMembers

// @f4 0x141cd7ce0  bsmain/BSMergeInstancedTriShape.cpp:86
class BSMergeInstancedTriShape;

void BSMergeInstancedTriShape_LoadBinary(BSMergeInstancedTriShape*)
{
}

// @f4 0x141cd7cf0  bsmain/BSMergeInstancedTriShape.cpp:92
void BSTriShape_LinkObject();

void BSMergeInstancedTriShape_LinkObject(void)
{
    BSTriShape_LinkObject();
    return;
}

// @f4 0x141cd7d00  bsmain/BSMergeInstancedTriShape.cpp:97
void BSTriShape_RegisterStreamables();

void BSMergeInstancedTriShape_RegisterStreamables(void)
{
    BSTriShape_RegisterStreamables();
    return;
}

// @f4 0x141cd7d10  bsmain/BSMergeInstancedTriShape.cpp:102
namespace ns_BSMergeInstancedTriShape_SaveBinary {
class BSMergeInstancedTriShape;

void BSMergeInstancedTriShape_SaveBinary(BSMergeInstancedTriShape*)
{
}
}   // namespace ns_BSMergeInstancedTriShape_SaveBinary

// @f4 0x141cd7d20  bsmain/BSMergeInstancedTriShape.cpp:108
class BSMergeInstancedTriShape;

bool BSMergeInstancedTriShape_IsEqual(const BSMergeInstancedTriShape*)
{
    return false;
}

// @f4 0x141cd7e00  bsmain/BSMergeInstancedTriShape.cpp:33
namespace ns_BSMergeInstancedTriShape_ctor {
struct BSMergeInstancedTriShape
{
	void** pVtable;
	char pad08[0x168];
	unsigned __int64 pShapeDataBuffer;
	unsigned __int64 pLookupTableBuffer;
};
extern void* BSMergeInstancedTriShape_vftable[];
void BSTriShape_ctor(BSMergeInstancedTriShape* apThis);

BSMergeInstancedTriShape* BSMergeInstancedTriShape_ctor(BSMergeInstancedTriShape* apThis)
{
	BSTriShape_ctor(apThis);
	apThis->pVtable = BSMergeInstancedTriShape_vftable;
	apThis->pShapeDataBuffer = 0;
	apThis->pLookupTableBuffer = 0;
	return apThis;
}
}   // namespace ns_BSMergeInstancedTriShape_ctor

// @f4 0x141cd7e40  bsmain/BSMergeInstancedTriShape.cpp:40
namespace ns_BSMergeInstancedTriShape_ctor_BSTriShape {
class BSTriShape;
extern char BSMergeInstancedTriShape_vftable;
extern float NiPoint3_UNIT_ALL;
extern float NiPoint3_UNIT_ALL_y;
extern float NiPoint3_UNIT_ALL_z;
extern char BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256;
extern char BSTScatterTableKernel_deadbeef_NiObject_bool_256;
extern uint32_t NiObjectNET_ms_eCopyType;
extern uint8_t NiObjectNET_ms_cAppendCharacter;

struct BSMergeInstancedTriShape
{
    void* vtable;
    uint8_t unk08[0x168];
    void* pShapeDataBuffer;
    void* pLookupTableBuffer;
};

struct Local1
{
    uint32_t unk00;
    uint32_t m_kCloneMap_uiSize;
    uint32_t m_kCloneMap_uiFree;
    uint32_t m_kCloneMap_uiLastFree;
    void* m_kCloneMap_pTerminator;
    uint64_t unk18;
    void* m_kCloneMap_pTable;
    uint64_t unk28;
};

struct Local2
{
    uint32_t unk00;
    uint32_t m_kProcessMap_uiSize;
    uint32_t m_kProcessMap_uiFree;
    uint32_t m_kProcessMap_uiLastFree;
    void* m_kProcessMap_pTerminator;
    uint64_t unk18;
    void* m_kProcessMap_pTable;
    uint32_t m_eCopyType;
    uint8_t m_cAppendChar;
    float Scale_x;
    float Scale_y;
    float Scale_z;
};

struct StackData
{
    void* scratch;
    Local1 local1;
    Local2 local2;
};

extern "C" void BSTriShape_ctor(BSMergeInstancedTriShape* shape, void* record);
extern "C" void BSTriShape_CopyMembers(void* record, BSMergeInstancedTriShape* shape, void* scratch);
extern "C" void BSTScatterTableBase_dtor_NiObject_bool_256(Local2* data);
extern "C" void BSTScatterTableBase_dtor_NiObject_BSTScatterTableHeapAllocator_256(Local1* data);

BSMergeInstancedTriShape* BSMergeInstancedTriShape_ctor_BSTriShape(BSMergeInstancedTriShape* shape, BSTriShape* apTriShapeToCopy)
{
    BSTriShape_ctor(shape, apTriShapeToCopy);
    shape->vtable = &BSMergeInstancedTriShape_vftable;
    shape->pShapeDataBuffer = 0;
    shape->pLookupTableBuffer = 0;

    StackData dummyProcess;
    dummyProcess.local1.m_kCloneMap_uiSize = 0;
    dummyProcess.local1.m_kCloneMap_uiFree = 0;
    dummyProcess.local1.m_kCloneMap_uiLastFree = 0;
    dummyProcess.local2.Scale_x = NiPoint3_UNIT_ALL;
    dummyProcess.local2.Scale_y = NiPoint3_UNIT_ALL_y;
    dummyProcess.local2.Scale_z = NiPoint3_UNIT_ALL_z;
    dummyProcess.local1.m_kCloneMap_pTerminator = &BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256;
    dummyProcess.local1.m_kCloneMap_pTable = 0;
    dummyProcess.local2.m_kProcessMap_pTerminator = &BSTScatterTableKernel_deadbeef_NiObject_bool_256;
    dummyProcess.local2.m_kProcessMap_uiSize = 0;
    dummyProcess.local2.m_kProcessMap_uiFree = 0;
    dummyProcess.local2.m_eCopyType = NiObjectNET_ms_eCopyType;
    dummyProcess.local2.m_kProcessMap_uiLastFree = 0;
    dummyProcess.local2.m_kProcessMap_pTable = 0;
    dummyProcess.local2.m_cAppendChar = NiObjectNET_ms_cAppendCharacter;

    BSTriShape_CopyMembers(apTriShapeToCopy, shape, &dummyProcess.scratch);
    BSTScatterTableBase_dtor_NiObject_bool_256(&dummyProcess.local2);
    BSTScatterTableBase_dtor_NiObject_BSTScatterTableHeapAllocator_256(&dummyProcess.local1);
    return shape;
}
}   // namespace ns_BSMergeInstancedTriShape_ctor_BSTriShape

// @f4 0x141cd7f40  bsmain/BSMergeInstancedTriShape.cpp:46
namespace ns_BSMergeInstancedTriShape_dtor {
// The object owning the two heap blocks.  src: reasoned name
struct BSMergeInstancedTriShape {
    void*    vtable;     // +0x000
    uint8_t  pad008[0x168];
    void*    pShapeDataBuffer;   // +0x170
    void*    pLookupTableBuffer;   // +0x178
};

// The vtable restored by the destructor.  src: reasoned name
extern "C" char BSMergeInstancedTriShape_vftable[];

// The two block allocators.  src: reasoned name
extern "C" char BSGraphics_gRenderer[];
extern "C" char BSGraphics_gRenderer[];

extern "C" void BSGraphics_Renderer_DecRef_StructuredBuffer(void* allocator, void* block);
extern "C" void BSGraphics_Renderer_DecRef_ByteBuffer(void* allocator, void* block);
extern "C" void BSTriShape_dtor(BSMergeInstancedTriShape* self);

// Releases the two blocks and runs the base destructor.  src: reasoned name
void BSMergeInstancedTriShape_dtor(BSMergeInstancedTriShape* self)
{
    self->vtable = BSMergeInstancedTriShape_vftable;

    if (self->pShapeDataBuffer != NULL)
    {
        BSGraphics_Renderer_DecRef_StructuredBuffer(BSGraphics_gRenderer, self->pShapeDataBuffer);
        self->pShapeDataBuffer = NULL;
    }

    if (self->pLookupTableBuffer != NULL)
    {
        BSGraphics_Renderer_DecRef_ByteBuffer(BSGraphics_gRenderer, self->pLookupTableBuffer);
        self->pLookupTableBuffer = NULL;
    }

    BSTriShape_dtor(self);
}
}   // namespace ns_BSMergeInstancedTriShape_dtor

// @f4 0x141cd7fb0  bsmain/BSMergeInstancedTriShape.cpp:203
struct Counter {
    int32_t BSMergeInstancedTriShape_GetStartIndex(uint32_t aLodLevel) const;

    uint8_t unk000[0x1a0];
    int32_t counts[32];
};

// Returns three times the sum of the first counts when bit 7 is set.
int32_t Counter::BSMergeInstancedTriShape_GetStartIndex(uint32_t aLodLevel) const {
    unsigned int startPrimitive = 0;
    if ((aLodLevel & 0x80) > 0) {
        uint32_t activeindex = aLodLevel & ~0x80u;
        for (uint32_t i = 0; i < activeindex; ++i) {
            startPrimitive += counts[i];
        }
    }
    return startPrimitive * 3;
}

// @f4 0x141cd8040  bsmain/BSMergeInstancedTriShape.cpp:228
namespace ns_BSMergeInstancedTriShape_GetNumPrimitivesAtLodMode {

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
    unsigned int activePrimCount = 0;
    if ((auiLODMode & 0x80) > 0)
    {
        activePrimCount = NumberOfPrimitivesInLodLevelA[auiLODMode & ~0x80u];
    }
    else
    {
        for (unsigned int i = 0; i < auiLODMode; ++i)
        {
            activePrimCount += NumberOfPrimitivesInLodLevelA[i];
        }
    }
    return activePrimCount;
}
}   // namespace ns_BSMergeInstancedTriShape_GetNumPrimitivesAtLodMode

// @f4 0x141cd80d0  bsmain/BSMergeInstancedTriShape.cpp:114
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

void BSMergeInstancedTriShape_SetupVertexShaderConstants(Settings_141cd80d0* self, uint64_t aVertexDesc, uint32_t aIndexAlignment)
{
    uint64_t zero = 0;
    if (aVertexDesc & 0x200800000000000ULL)
        self->unk180 = (uint32_t)(aVertexDesc >> 14) & 0x3c;
    else
        self->unk180 = (uint32_t)zero;
    if (aVertexDesc & 0x401000000000000ULL)
        self->unk184 = (uint32_t)(aVertexDesc >> 18) & 0x3c;
    else
        self->unk184 = (uint32_t)zero;
    if (aVertexDesc & 0x80200000000000ULL)
        self->unk188 = (uint32_t)(aVertexDesc >> 6) & 0x3c;
    else
        self->unk188 = (uint32_t)zero;
    if (aVertexDesc & 0x802000000000000ULL)
        self->unk18c = (uint32_t)(aVertexDesc >> 22) & 0x3c;
    else
        self->unk18c = (uint32_t)zero;
    self->unk190 = (uint32_t)(aVertexDesc << 2) & 0x3c;
    self->unk194 = aIndexAlignment;
    self->unk198 = zero;
}

// @f4 0x141cd81a0  bsmain/BSMergeInstancedTriShape.cpp:163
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

// @f4 0x141cd81f0  bsmain/BSMergeInstancedTriShape.cpp:172
namespace ns_BSMergeInstancedTriShape_SetupShapeIdLookupTable {
struct BSMergeInstancedTriShape;

struct BSMergeInstancedTriShape
{
	char pad00[0x178];
	unsigned __int64 pLookupTableBuffer;
    void SetupShapeIdLookupTable(unsigned __int64 auiArg1, unsigned int auiArg2);
};

extern char BSGraphics_gRenderer[];
unsigned __int64 BSGraphics_Renderer_CreateByteBuffer(void*, unsigned int, unsigned __int64);

void BSMergeInstancedTriShape::SetupShapeIdLookupTable(unsigned __int64 apLookupTableData, unsigned int aDataSize)
{
	unsigned __int64 createByteBuffer = BSGraphics_Renderer_CreateByteBuffer(BSGraphics_gRenderer, (unsigned int)aDataSize, apLookupTableData);
	unsigned __int64 v0 = createByteBuffer;
	pLookupTableBuffer = v0;
}
}   // namespace ns_BSMergeInstancedTriShape_SetupShapeIdLookupTable

// @f4 0x141cd8220  bsmain/BSMergeInstancedTriShape.cpp:184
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

class BSMergeInstancedTriShape {
public:
    uint8_t pad0[0x138];
    Inner* inner;
    void BSMergeInstancedTriShape_OnVisible(void* arg);
};

void BSMergeInstancedTriShape::BSMergeInstancedTriShape_OnVisible(void* kCuller)
{
    ContextGuard guard(0x3f);
    Settings* pfadenode = inner->settings;
    uint32_t value = pfadenode->value;
    bool other = pfadenode->mode != 2;
    bool first = BSMergeInstancedTriShape_GetNumPrimitivesAtLodMode(this, value) != 0;
    if (other) {
        other = BSMergeInstancedTriShape_GetNumPrimitivesAtLodMode(this, value | 0x80) != 0;
    }
    if (first || other) {
        BSGeometry_OnVisible(this, kCuller);
    }
}
}   // namespace ns_BSMergeInstancedTriShape_OnVisible

// @f4 0x141cd82f0  bsmain/BSMergeInstancedTriShape.cpp:263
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
    bool bmeshlodtorender = GetNumPrimitivesAtLodMode(auiLODMode) != 0;
    bool fadeRenderable = abMeshLODFade;
    if (abMeshLODFade)
        fadeRenderable = GetNumPrimitivesAtLodMode(auiFadeLOD) != 0;
    return bmeshlodtorender || fadeRenderable;
}
}   // namespace ns_BSMergeInstancedTriShape_GetRenderable

// @f4 0x141cd8370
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

// @f4 0x141cd83d0  bsmain/BSMergeInstancedTriShape.h:65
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

// @f4 0x141cd83e0  bsmain/BSMergeInstancedTriShape.h:89
void BSMergeInstancedTriShape_GetNumPrimitivesAtLodMode();

void BSMergeInstancedTriShape_GetRenderableTris(void)
{
    BSMergeInstancedTriShape_GetNumPrimitivesAtLodMode();
    return;
}

// @f4 0x141cd83f0  bsmain/BSMergeInstancedTriShape.h:73
namespace ns_BSMergeInstancedTriShape_IsBSMergeInstancedTriShape {
class BSMergeInstancedTriShape;

BSMergeInstancedTriShape* BSMergeInstancedTriShape_IsBSMergeInstancedTriShape(BSMergeInstancedTriShape* self)
{
    return self;
}
}   // namespace ns_BSMergeInstancedTriShape_IsBSMergeInstancedTriShape

// @f4 0x141cd8400  bsshader/BSFadeNode.h:302
bool BSFadeNode_IsMeshLODFading(const BSFadeNode* self)
{
    return self->cMeshLODFadingLevel != 0x2u;
}

// @f4 0x141cd8410  bsshader/BSFadeNode.h:301
// Reasoned: the flag byte at 0x11e with bit 7 forced on.
struct BSFadeNode_QCurrentMeshLODFadingLevel_Object
{
    uint32_t BSFadeNode_QCurrentMeshLODFadingLevel() const;

    uint8_t unk000[0x11e];
    uint8_t ucCurrentMeshLODLevel; // 0x11e
};

uint32_t BSFadeNode_QCurrentMeshLODFadingLevel_Object::BSFadeNode_QCurrentMeshLODFadingLevel() const
{
    return ucCurrentMeshLODLevel | 0x80;
}

// @f4 0x141cd8420  bsshader/BSFadeNode.h:299
// movzx eax, byte ptr [rcx + 0x11e]. // src: reasoned name

unsigned char BSFadeNode_QCurrentMeshLODLevel(void* self, void* a2)
{
    return ((fields::BSFadeNode *)self)->ucCurrentMeshLODLevel;
}

// @f4 0x142af4dd0  bsmain/BSMergeInstancedTriShape.cpp:61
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
