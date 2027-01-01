// Functions of bsshader/DebrisInstanceNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint2.h"
#include <stdint.h>
#include <intrin.h>
#include <math.h>
#include "BSTArray.h"
#include "NiRefObject.h"
#include <functional>
#include "shared/NiColor.h"
#include "NiPointer.h"
#include "MemoryManager.h"
#include "types/NiCamera.h"
#include "types/NiUpdateData.h"
#include "types/BSGeometry.h"
#include "types/NiProperty.h"
#include "shared/NiColorA.h"
#include "layout/BSResource_RHandleType_Entry_NiTexture.h"
#include "layout/NiPointer_BSGeometry.h"

// @f4 0x1428343c0  bsshader/DebrisInstanceNode.cpp:37
namespace ns_NVFlex_DebrisInstanceNode_CreateClone {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// Allocates aligned memory from the game heap, setting the heap up first if needed.
inline void* GameHeapAllocateAligned(size_t size, uint32_t alignment)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, alignment, true);
}

class DebrisInstanceNode;
struct NiCloningProcess;

DebrisInstanceNode* NVFlex_DebrisInstanceNode_ctor(void* memory);

class DebrisInstanceNode
{
public:
    DebrisInstanceNode* NVFlex_DebrisInstanceNode_CreateClone(NiCloningProcess* source);
    void NVFlex_DebrisInstanceNode_CopyMembers(DebrisInstanceNode* clone, NiCloningProcess* source);
};

// Creates a 16-byte aligned copy of this node and fills it from the source.
DebrisInstanceNode* DebrisInstanceNode::NVFlex_DebrisInstanceNode_CreateClone(NiCloningProcess* cloneData)
{
    void* memory = GameHeapAllocateAligned(0x1f0, 0x10);
    DebrisInstanceNode* node = memory ? NVFlex_DebrisInstanceNode_ctor(memory) : 0;
    NVFlex_DebrisInstanceNode_CopyMembers(node, cloneData);
    return node;
}
}   // namespace ns_NVFlex_DebrisInstanceNode_CreateClone

// @f4 0x142834450  bsshader/DebrisInstanceNode.cpp:47
namespace ns_NVFlex_DebrisInstanceNode_CopyMembers {
// A reference-counted engine object: the vtable comes first and the reference
// count is the second word; the second virtual entry deletes the object.
// src: Fallout 3 / New Vegas twin (Gamebryo NiRefObject)
struct NiRefObject {
    void** vtbl;    // 0x00
    long m_uiRefCount;  // 0x08
};

// A smart pointer to a reference-counted object.  Copying one takes a
// reference on the new object and releases the old one.  src: Fallout 3 /
// New Vegas twin (Gamebryo NiPointer)
struct NiPointer {
    NiRefObject* m_pObject;  // 0x00

    NiPointer& operator=(const NiPointer& other)
    {
        NiRefObject* old = m_pObject;
        NiRefObject* src = other.m_pObject;
        if (old != src) {
            if (src != 0) {
                _InterlockedIncrement(&src->m_uiRefCount);
            }
            m_pObject = src;
            if (old != 0) {
                reinterpret_cast< ::NiRefObject*>(old)->DecRefCount();
            }
        }
        return *this;
    }
};

// The simulation state a debris instance carries.  src: reasoned name (the
// four trailing pointers are cleared by the node's constructor)
struct __declspec(align(16)) DebrisInstanceState {
    uint8_t unknown000[0x70];  // 0x00
    void* unknown070;          // 0x70
    void* unknown078;          // 0x78
    void* unknown080;          // 0x80
    void* unknown088;          // 0x88
};

// A Flex debris instance node.  src: RTTI (??_7DebrisInstanceNode@NVFlex@@6B@)
struct DebrisInstanceNode {
    uint8_t base000[0x140];      // 0x000  the node part the base copy routine owns
    uint64_t m_key;         // 0x140
    NiPointer m_geom;        // 0x148
    DebrisInstanceState m_data;   // 0x150
    uint8_t unknown1E0[0x10];    // 0x1E0

    void CopyTo(DebrisInstanceNode* dest) const;
};

// Copy the node part shared with the base class from src into dest.
// src: reasoned name
extern "C" void BSNiNode_CopyMembers(const DebrisInstanceNode* src, DebrisInstanceNode* dest);

void DebrisInstanceNode::CopyTo(DebrisInstanceNode* dest) const
{
    BSNiNode_CopyMembers(this, dest);
    dest->m_key = m_key;
    dest->m_geom = m_geom;
    dest->m_data = m_data;
}
}   // namespace ns_NVFlex_DebrisInstanceNode_CopyMembers

// @f4 0x1428345d0  bsshader/DebrisInstanceNode.cpp:67
namespace ns_NVFlex_DebrisInstanceNode_dtor {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};
struct DebrisInstanceNode
{
	void** pVtable;
	char pad08[0x140];
	NiRefObject* m_geom;
};
extern void* NVFlex_DebrisInstanceNode_vftable[];
void BSNiNode_dtor(DebrisInstanceNode* apThis);

void NVFlex_DebrisInstanceNode_dtor(DebrisInstanceNode* apThis)
{
	apThis->pVtable = NVFlex_DebrisInstanceNode_vftable;
	if (NiRefObject* p148 = apThis->m_geom)
	{
		if (_InterlockedDecrement(&p148->m_uiRefCount) == 0)
			p148->DeleteThis();
	}
	BSNiNode_dtor(apThis);
}
}   // namespace ns_NVFlex_DebrisInstanceNode_dtor

// @f4 0x142834880  bsshader/DebrisInstanceNode.cpp:159
namespace ns_NVFlex_DebrisInstanceNode_UpdateDownwardPass {
struct NiUpdateData
{
    unsigned char updateContext[0x10];
    uint8_t flags;
};

struct BSGeometry
{
    unsigned char sceneState[0x108];
    uint64_t m_uFlags;

    bool NeedsRefresh() const
    {
        return (static_cast<uint8_t>(m_uFlags >> 46) & 1) != 0;
    }
};

struct DebrisInstanceNode
{
    unsigned char objectState[0x148];
    BSGeometry* m_geom;

    void NVFlex_DebrisInstanceNode_UpdateDownwardPass(NiUpdateData& update, uint32_t phase);
};

void NiNode_UpdateDownwardPass(DebrisInstanceNode* object, NiUpdateData* update, uint32_t phase);
void NVFlex_DebrisInstanceNode_CacheProperties(DebrisInstanceNode* object);

void DebrisInstanceNode::NVFlex_DebrisInstanceNode_UpdateDownwardPass(NiUpdateData& data, uint32_t phase)
{
    NiNode_UpdateDownwardPass(this, &data, phase);
    if ((data.flags & 1) && m_geom->NeedsRefresh())
        NVFlex_DebrisInstanceNode_CacheProperties(this);
}
}   // namespace ns_NVFlex_DebrisInstanceNode_UpdateDownwardPass

// @f4 0x1428348d0  bsshader/DebrisInstanceNode.cpp:171
namespace ns_NVFlex_DebrisInstanceNode_UpdateSelectedDownwardPass {


class NiNode {
public:
    virtual void UpdateSelectedDownwardPass(NiUpdateData& data, uint32_t flags);
    void NiNode_UpdateSelectedDownwardPass(NiUpdateData& data, uint32_t flags);

    uint64_t unk08[32];
    uint64_t m_uFlags;
    uint64_t unk110[7];
};

namespace NVFlex {

class DebrisInstanceNode : public NiNode {
public:
    virtual void UpdateSelectedDownwardPass(NiUpdateData& data, uint32_t flags);

private:
    void CacheProperties();

public:
    BSGeometry* m_geom;
};

// src: PC_PDB_2019 0x1428348d0
void DebrisInstanceNode::UpdateSelectedDownwardPass(NiUpdateData& data, uint32_t flags) {
    NiNode_UpdateSelectedDownwardPass(data, flags);
    if ((static_cast<uint8_t>(m_uFlags >> 3) & 1) != 0 &&
        (static_cast<uint8_t>(m_geom->m_uFlags >> 46) & 1) != 0) {
        CacheProperties();
    }
}

}
}   // namespace ns_NVFlex_DebrisInstanceNode_UpdateSelectedDownwardPass

// @f4 0x142834920  bsshader/DebrisInstanceNode.cpp:183
namespace ns_NVFlex_DebrisInstanceNode_UpdateRigidDownwardPass {

class BSNiNode
{
public:
    virtual ~BSNiNode();
};

void NiNode_UpdateRigidDownwardPass(BSNiNode* node, NiUpdateData& data, unsigned int flags);
void NVFlex_DebrisInstanceNode_CacheProperties(BSNiNode* node);

class DebrisInstanceNode : public BSNiNode
{
public:
    uint8_t pad008[0x100];
    unsigned __int64 m_uFlags;
    uint8_t pad110[0x38];
    void* m_geom;
};

// src: PC_PDB_2019 0x142834920
void UpdateRigidDownwardPass(DebrisInstanceNode* node, NiUpdateData& data, unsigned int flags)
{
    NiNode_UpdateRigidDownwardPass(node, data, flags);
    if (((uint8_t)(node->m_uFlags >> 3) & 1) != 0) {
        unsigned __int64* geomFlags = (unsigned __int64*)node->m_geom;
        if (((uint8_t)(geomFlags[0x108 / 8] >> 0x2e) & 1) != 0) {
            NVFlex_DebrisInstanceNode_CacheProperties(node);
        }
    }
}
}   // namespace ns_NVFlex_DebrisInstanceNode_UpdateRigidDownwardPass

// @f4 0x142834970  bsshader/DebrisInstanceNode.cpp:195
namespace ns_NVFlex_DebrisInstanceNode_UpdateWorldData {
struct DebrisData
{
    union
    {
        float rows[3][4];
        uint64_t packedRows[6];
    };
};

struct DebrisInstanceNode
{
    uint8_t trackingState[0x150];
    DebrisData current;
    DebrisData previous;

    void NVFlex_DebrisInstanceNode_UpdateWorldData();
};

void NiAVObject_UpdateWorldData(DebrisInstanceNode* tracker);
void NVFlex_DebrisInstanceNode_CacheWorldTransform(DebrisInstanceNode* tracker);

void DebrisInstanceNode::NVFlex_DebrisInstanceNode_UpdateWorldData()
{
    NiAVObject_UpdateWorldData(this);
    previous = current;
    NVFlex_DebrisInstanceNode_CacheWorldTransform(this);
}
}   // namespace ns_NVFlex_DebrisInstanceNode_UpdateWorldData

// @f4 0x1428349f0  bsshader/DebrisInstanceNode.cpp:206
namespace ns_NVFlex_DebrisInstanceNode_ctor {
struct DebrisInstanceNode;

struct DebrisInstanceNode
{
    void* m0; // +0x0
    uint8_t pad8[0x140];
    void* m148; // +0x148
    uint8_t pad150[0x70];
    void* m1c0; // +0x1c0
    void* m1c8; // +0x1c8
    void* m1d0; // +0x1d0
    void* m1d8; // +0x1d8
};

extern unsigned char NVFlex_DebrisInstanceNode_vftable[];
void* BSFixedString_ctor_char(void*, const char*);
void BSFixedString_dtor(void*);
void NiObjectNET_SetName_2(void*, void*);
void BSNiNode_ctor(void*);

void* NVFlex_DebrisInstanceNode_ctor(DebrisInstanceNode* apArg1)
{
    __int64 tmp;
    BSNiNode_ctor(apArg1);
    apArg1->m0 = NVFlex_DebrisInstanceNode_vftable;
    apArg1->m1c0 = 0;
    (&apArg1->m1c8)[0] = 0;
    apArg1->m1d0 = 0;
    apArg1->m1d8 = 0;
    apArg1->m148 = 0;
    void* result2 = BSFixedString_ctor_char(&tmp, "FLEX");
    NiObjectNET_SetName_2(apArg1, result2);
    BSFixedString_dtor(&tmp);
    return apArg1;
}
}   // namespace ns_NVFlex_DebrisInstanceNode_ctor

// @f4 0x142834a70  bsshader/DebrisInstanceNode.cpp:217
namespace ns_NVFlex_DebrisInstanceNode_ctor_uint64 {
struct DebrisData { char pad00[0x70]; NiColorA specular; NiColorA emissive; };   // the members used here
struct DebrisInstanceNode   // the members used here
{
    char pad00[0x140];
    unsigned __int64 m_key;   // 0x140
    layout::NiPointer_BSGeometry m_geom;   // 0x148
    DebrisData m_data;   // 0x150
};

extern uint8_t NVFlex_DebrisInstanceNode_vftable[];
void BSNiNode_ctor();
uint64_t BSFixedString_ctor_char(uint64_t, uint64_t);
void NiObjectNET_SetName_2(uint64_t, uint64_t);
void BSFixedString_dtor(uint64_t);
void NVFlex_DebrisInstanceNode_CacheProperties(uint64_t);
void NVFlex_DebrisInstanceNode_CachePreviousWorldTransform(uint64_t);
void NVFlex_DebrisInstanceNode_CacheWorldTransform(uint64_t);

DebrisInstanceNode* NVFlex_DebrisInstanceNode_ctor_uint64(DebrisInstanceNode* self,uint64_t key,int64_t geom)

{
  uint64_t value1;
  uint8_t auStackX_8 [8];

  BSNiNode_ctor();
  self->m_key = key;
  *reinterpret_cast<uint64_t*>(self) = (uint64_t)NVFlex_DebrisInstanceNode_vftable;
  self->m_geom.m_pObject = reinterpret_cast<BSGeometry*>(geom);
  if (geom != 0) {
        _InterlockedIncrement((long *)((int *)(geom + 8)));
  }
  self->m_data.specular.r = 0.0f;
  self->m_data.specular.g = 0.0f;
  self->m_data.specular.b = 0.0f;
  self->m_data.specular.a = 0.0f;
  self->m_data.emissive.r = 0.0f;
  self->m_data.emissive.g = 0.0f;
  self->m_data.emissive.b = 0.0f;
  self->m_data.emissive.a = 0.0f;
  value1 = BSFixedString_ctor_char((uint64_t)(auStackX_8),(uint64_t)((uint64_t)"FLEX"));
  NiObjectNET_SetName_2((uint64_t)(self),(uint64_t)(value1));
  BSFixedString_dtor((uint64_t)(auStackX_8));
  NVFlex_DebrisInstanceNode_CacheProperties((uint64_t)(self));
  NVFlex_DebrisInstanceNode_CachePreviousWorldTransform((uint64_t)(self));
  NVFlex_DebrisInstanceNode_CacheWorldTransform((uint64_t)(self));
  return self;
}
}   // namespace ns_NVFlex_DebrisInstanceNode_ctor_uint64

// @f4 0x142834b30  bsshader/DebrisInstanceNode.cpp:229
namespace ns_NVFlex_DebrisInstanceNode_CacheProperties {


struct NiColorA
{
    float r;
    float g;
    float b;
    float a;

    NiColorA() {}
    NiColorA(float fR, float fG, float fB, float fA) : r(fR), g(fG), b(fB), a(fA) {}
};



// Alpha property flags word; bit 9 enables the alpha test.
class NiAlphaProperty : public NiProperty
{
public:
    uint16_t m_uFlags;

    bool GetAlphaTesting() const { return (m_uFlags >> 9) & 1; }
    uint8_t m_ucAlphaTestRef;   // +0x2a
};

// Material parameter block of the lighting shader.
class BSLightingShaderMaterialBase
{
public:
    char unknown_00[0x0c];
    NiPoint2 m_texCoordOffset[2];   // +0x0c
    NiPoint2 m_texCoordScale[2];    // +0x1c
    char unknown_2c[0x5c];
    float m_specularR;              // +0x88
    float m_specularG;              // +0x8c
    char unknown_90[0x1c];
    float m_specularA;              // +0xac
    char unknown_b0[4];
    float m_specularB;              // +0xb4
};

class BSLightingShaderProperty : public NiProperty
{
public:
    char unknown_28[0x08];
    uint64_t ulFlags;                               // +0x30
    char unknown_38[0x20];
    BSLightingShaderMaterialBase* pMaterial;        // +0x58
    char unknown_60[0x58];
    NiColor* pEmitColor;                            // +0xb8
    char unknown_c0[0x08];
    float fEmitColorScale;                          // +0xc8

    NiColor GetEmitColor() const { return *pEmitColor; }
};


namespace NVFlex
{
    struct DebrisData
    {
        float transform[12];
        float previousTransform[12];
        NiPoint2 uvOffset;      // +0x60
        NiPoint2 uvScale;       // +0x68
        NiColorA specular;      // +0x70
        NiColorA emissive;      // +0x80
    };

    class DebrisInstanceNode
    {
    public:
        char unknown_00[0x140];
        uint64_t m_key;                 // +0x140
        NiPointer<BSGeometry> m_geom;   // +0x148
        DebrisData m_data;              // +0x150
        bool m_initialUpdate;           // +0x1e0

    private:
        void CacheProperties();
    };
}

extern uint32_t BSShaderManager_St_uiTextureTransformCurrentBuffer;

// Converts a gamma-space color to linear space; alpha is kept.
inline NiColorA ToLinear(const NiColorA& color)
{
    return NiColorA(powf(color.r, 2.2f), powf(color.g, 2.2f), powf(color.b, 2.2f),
        color.a);
}

// src: PC_PDB_2019 0x142834b30
void NVFlex::DebrisInstanceNode::CacheProperties()
{
    BSGeometry* pGeometry = m_geom;
    BSLightingShaderProperty* lightingProperty = (BSLightingShaderProperty*)(NiProperty*)pGeometry->spProperties[1];
    BSLightingShaderMaterialBase* material = lightingProperty->pMaterial;

    m_data.uvOffset = material->m_texCoordOffset[BSShaderManager_St_uiTextureTransformCurrentBuffer];
    m_data.uvScale = material->m_texCoordScale[BSShaderManager_St_uiTextureTransformCurrentBuffer];
    m_data.specular.b = material->m_specularB;
    m_data.specular.a = material->m_specularA;
    m_data.specular.r = material->m_specularR;
    m_data.specular.g = (lightingProperty->ulFlags & 1) > 0 ? material->m_specularG : 0.0f;

    m_data.emissive.r = lightingProperty->GetEmitColor().r * lightingProperty->fEmitColorScale;
    m_data.emissive.g = lightingProperty->GetEmitColor().g * lightingProperty->fEmitColorScale;
    m_data.emissive.b = lightingProperty->GetEmitColor().b * lightingProperty->fEmitColorScale;
    m_data.emissive.a = 1.0f;

    m_data.emissive = ToLinear(m_data.emissive);

    NiAlphaProperty* alphaProp = (NiAlphaProperty*)(NiProperty*)pGeometry->spProperties[0];
    if (alphaProp != nullptr && alphaProp->GetAlphaTesting())
    {
        const float kAlphaScale = 0.003921569f;
        m_data.emissive.a = alphaProp->m_ucAlphaTestRef * kAlphaScale + 0.00392152928f;
        if (alphaProp->m_ucAlphaTestRef == 4)
        {
            m_data.emissive.a += kAlphaScale;
        }
    }
}
}   // namespace ns_NVFlex_DebrisInstanceNode_CacheProperties

// @f4 0x142834d50  bsmain/BSQueuedResourceCollection.h:216
namespace ns_DebrisInstanceNode_lambda_dde78b9c_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* apList, void* apObject, unsigned int auiValue);

bool DebrisInstanceNode_lambda_dde78b9c_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_NiTexture* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, aHandle->pEntry, *apValue);
	return false;
}
}   // namespace ns_DebrisInstanceNode_lambda_dde78b9c_operator_call

// @f4 0x142834de0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DebrisInstanceNode_lambda_78ff440d_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool DebrisInstanceNode_lambda_78ff440d_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_DebrisInstanceNode_lambda_78ff440d_operator_call

// @f4 0x142834e00  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool DebrisInstanceNode_lambda_78ff440d_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, apArg);
	return true;
}

// @f4 0x142834e50
namespace ns_NVFlex_DebrisInstanceNode_scalar_deleting_dtor {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount;
};

struct SceneNode
{
    const void* dispatch;
    uint8_t sceneNodeState[0x140];
};

namespace NVFlex
{
    struct DebrisInstanceNode : SceneNode
    {
        NiRefObject* m_geom;
    };
}

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const void* NVFlex_DebrisInstanceNode_vftable[];

void BSNiNode_dtor(SceneNode* node);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

NVFlex::DebrisInstanceNode* NVFlex_DebrisInstanceNode_scalar_deleting_dtor(NVFlex::DebrisInstanceNode* node, uint32_t flags)
{
    node->dispatch = NVFlex_DebrisInstanceNode_vftable;
    NiRefObject* instance = node->m_geom;
    if (instance && !_InterlockedDecrement(&instance->m_uiRefCount))
        instance->DeleteThis();

    BSNiNode_dtor(node);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, true);
    }
    return node;
}
}   // namespace ns_NVFlex_DebrisInstanceNode_scalar_deleting_dtor

// @f4 0x142835080  bsshader/DebrisInstanceNode.h:29
namespace ns_NVFlex_DebrisInstanceNode_GetRTTI {
class NiRTTI;
extern char NVFlex_DebrisInstanceNode_ms_RTTI;

class BGSProcedureRangeExecState
{
public:
    const void* NVFlex_DebrisInstanceNode_GetRTTI() const;
};

const void* BGSProcedureRangeExecState::NVFlex_DebrisInstanceNode_GetRTTI() const
{
    return &NVFlex_DebrisInstanceNode_ms_RTTI;
}
}   // namespace ns_NVFlex_DebrisInstanceNode_GetRTTI

// @f4 0x1428350e0  gamebryo/corelibs/nimain/nismartpointer.h:191
struct UnkObject {
    void* m_pObject;
};

void* NiPointer_BSTextureSet_getPtr(UnkObject* self) {
    return self->m_pObject;
}

// @f4 0x142b4bd70  bsshader/DebrisInstanceNode.cpp:31
namespace ns_init_NVFlex_DebrisInstanceNode_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NVFlex_DebrisInstanceNode_ms_RTTI;
extern TypeInfo BSNiNode_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the DebrisInstanceNode type by name.  src: STRING "DebrisInstanceNode"
void init_NVFlex_DebrisInstanceNode_ms_RTTI()
{
    NiRTTI_ctor(&NVFlex_DebrisInstanceNode_ms_RTTI, "DebrisInstanceNode", &BSNiNode_ms_RTTI);
}
}   // namespace ns_init_NVFlex_DebrisInstanceNode_ms_RTTI
