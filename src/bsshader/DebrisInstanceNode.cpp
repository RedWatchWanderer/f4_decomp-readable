// Functions of bsshader/DebrisInstanceNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <math.h>
#include "BSTArray.h"
#include "NiRefObject.h"
#include <functional>

// @f4 0x1428343c0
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
struct NodeSource;

DebrisInstanceNode* NVFlex_DebrisInstanceNode_ctor(void* memory);

class DebrisInstanceNode
{
public:
    DebrisInstanceNode* NVFlex_DebrisInstanceNode_CreateClone(NodeSource* source);
    void NVFlex_DebrisInstanceNode_CopyMembers(DebrisInstanceNode* clone, NodeSource* source);
};

// Creates a 16-byte aligned copy of this node and fills it from the source.
DebrisInstanceNode* DebrisInstanceNode::NVFlex_DebrisInstanceNode_CreateClone(NodeSource* source)
{
    void* memory = GameHeapAllocateAligned(0x1f0, 0x10);
    DebrisInstanceNode* clone = memory ? NVFlex_DebrisInstanceNode_ctor(memory) : 0;
    NVFlex_DebrisInstanceNode_CopyMembers(clone, source);
    return clone;
}
}   // namespace ns_NVFlex_DebrisInstanceNode_CreateClone

// @f4 0x142834450
namespace ns_NVFlex_DebrisInstanceNode_CopyMembers {
// A reference-counted engine object: the vtable comes first and the reference
// count is the second word; the second virtual entry deletes the object.
// src: Fallout 3 / New Vegas twin (Gamebryo NiRefObject)
struct NiRefObject {
    void** vtbl;    // 0x00
    long refCount;  // 0x08
};

// A smart pointer to a reference-counted object.  Copying one takes a
// reference on the new object and releases the old one.  src: Fallout 3 /
// New Vegas twin (Gamebryo NiPointer)
struct NiPointer {
    NiRefObject* object;  // 0x00

    NiPointer& operator=(const NiPointer& other)
    {
        NiRefObject* old = object;
        NiRefObject* src = other.object;
        if (old != src) {
            if (src != 0) {
                _InterlockedIncrement(&src->refCount);
            }
            object = src;
            if (old != 0) {
                long refs = _InterlockedDecrement(&old->refCount);
                if (refs == 0) {
                    void** vtbl = old->vtbl;
                    reinterpret_cast<void(__fastcall*)(NiRefObject*)>(vtbl[1])(old);
                }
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
    uint64_t unknown140;         // 0x140
    NiPointer pointer148;        // 0x148
    DebrisInstanceState state;   // 0x150
    uint8_t unknown1E0[0x10];    // 0x1E0

    void CopyTo(DebrisInstanceNode* dest) const;
};

// Copy the node part shared with the base class from src into dest.
// src: reasoned name
extern "C" void BSNiNode_CopyMembers(const DebrisInstanceNode* src, DebrisInstanceNode* dest);

void DebrisInstanceNode::CopyTo(DebrisInstanceNode* dest) const
{
    BSNiNode_CopyMembers(this, dest);
    dest->unknown140 = unknown140;
    dest->pointer148 = pointer148;
    dest->state = state;
}
}   // namespace ns_NVFlex_DebrisInstanceNode_CopyMembers

// @f4 0x1428345d0
namespace ns_NVFlex_DebrisInstanceNode_dtor {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};
struct Object
{
	void** pVtable;
	char pad08[0x140];
	NiRefObject* p148;
};
extern void* NVFlex_DebrisInstanceNode_vftable[];
void BSNiNode_dtor(Object* apThis);

void NVFlex_DebrisInstanceNode_dtor(Object* apThis)
{
	apThis->pVtable = NVFlex_DebrisInstanceNode_vftable;
	if (NiRefObject* p148 = apThis->p148)
	{
		if (_InterlockedDecrement(&p148->m_uiRefCount) == 0)
			p148->DeleteThis();
	}
	BSNiNode_dtor(apThis);
}
}   // namespace ns_NVFlex_DebrisInstanceNode_dtor

// @f4 0x142834880
namespace ns_NVFlex_DebrisInstanceNode_UpdateDownwardPass {
struct RenderUpdate
{
    unsigned char updateContext[0x10];
    uint8_t flags;
};

struct RenderState
{
    unsigned char sceneState[0x108];
    uint64_t flags;

    bool NeedsRefresh() const
    {
        return (static_cast<uint8_t>(flags >> 46) & 1) != 0;
    }
};

struct RenderObject
{
    unsigned char objectState[0x148];
    RenderState* state;

    void NVFlex_DebrisInstanceNode_UpdateDownwardPass(RenderUpdate* update, uint32_t phase);
};

void NiNode_UpdateDownwardPass(RenderObject* object, RenderUpdate* update, uint32_t phase);
void NVFlex_DebrisInstanceNode_CacheProperties(RenderObject* object);

void RenderObject::NVFlex_DebrisInstanceNode_UpdateDownwardPass(RenderUpdate* update, uint32_t phase)
{
    NiNode_UpdateDownwardPass(this, update, phase);
    if ((update->flags & 1) && state->NeedsRefresh())
        NVFlex_DebrisInstanceNode_CacheProperties(this);
}
}   // namespace ns_NVFlex_DebrisInstanceNode_UpdateDownwardPass

// @f4 0x1428348d0
namespace ns_NVFlex_DebrisInstanceNode_UpdateSelectedDownwardPass {
class NiUpdateData {
public:
    float fTime;
    uint32_t pad04;
    void* pCamera;
    uint32_t Flags;
    uint32_t RenderObjects;
    uint32_t FadeNodeDepth;
    uint32_t pad1C;
};

class BSGeometry {
public:
    uint64_t unk00[33];
    uint64_t m_uFlags;
};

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

// @f4 0x142834920
namespace ns_NVFlex_DebrisInstanceNode_UpdateRigidDownwardPass {
class NiUpdateData
{
public:
    float fTime;
    void* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

class BSNiNode
{
public:
    virtual ~BSNiNode();
};

void NiNode_UpdateRigidDownwardPass(BSNiNode* node, NiUpdateData& data, unsigned int flags);
void NVFlex_DebrisInstanceNode_CacheProperties(BSNiNode* node);

class NVFlexDebrisInstanceNode_142834920 : public BSNiNode
{
public:
    uint8_t pad008[0x100];
    unsigned __int64 m_flags;
    uint8_t pad110[0x38];
    void* m_geom;
};

// src: PC_PDB_2019 0x142834920
void UpdateRigidDownwardPass(NVFlexDebrisInstanceNode_142834920* node, NiUpdateData& data, unsigned int flags)
{
    NiNode_UpdateRigidDownwardPass(node, data, flags);
    if (((uint8_t)(node->m_flags >> 3) & 1) != 0) {
        unsigned __int64* geomFlags = (unsigned __int64*)node->m_geom;
        if (((uint8_t)(geomFlags[0x108 / 8] >> 0x2e) & 1) != 0) {
            NVFlex_DebrisInstanceNode_CacheProperties(node);
        }
    }
}
}   // namespace ns_NVFlex_DebrisInstanceNode_UpdateRigidDownwardPass

// @f4 0x142834970
namespace ns_NVFlex_DebrisInstanceNode_UpdateWorldData {
struct AffineTransform
{
    union
    {
        float rows[3][4];
        uint64_t packedRows[6];
    };
};

struct TransformTracker
{
    uint8_t trackingState[0x150];
    AffineTransform current;
    AffineTransform previous;

    void NVFlex_DebrisInstanceNode_UpdateWorldData();
};

void NiAVObject_UpdateWorldData(TransformTracker* tracker);
void NVFlex_DebrisInstanceNode_CacheWorldTransform(TransformTracker* tracker);

void TransformTracker::NVFlex_DebrisInstanceNode_UpdateWorldData()
{
    NiAVObject_UpdateWorldData(this);
    previous = current;
    NVFlex_DebrisInstanceNode_CacheWorldTransform(this);
}
}   // namespace ns_NVFlex_DebrisInstanceNode_UpdateWorldData

// @f4 0x1428349f0
namespace ns_NVFlex_DebrisInstanceNode_ctor {
struct Object;

struct Object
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

void* NVFlex_DebrisInstanceNode_ctor(Object* apArg1)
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

// @f4 0x142834a70
namespace ns_NVFlex_DebrisInstanceNode_ctor_uint64 {
extern uint8_t str_FLEX[];
extern uint8_t NVFlex_DebrisInstanceNode_vftable[];
void BSNiNode_ctor();
uint64_t BSFixedString_ctor_char(uint64_t, uint64_t);
void NiObjectNET_SetName_2(uint64_t, uint64_t);
void BSFixedString_dtor(uint64_t);
void NVFlex_DebrisInstanceNode_CacheProperties(uint64_t);
void NVFlex_DebrisInstanceNode_CachePreviousWorldTransform(uint64_t);
void NVFlex_DebrisInstanceNode_CacheWorldTransform(uint64_t);

uint64_t * NVFlex_DebrisInstanceNode_ctor_uint64(uint64_t *argument1,uint64_t argument2,int64_t argument3)

{
  uint64_t value1;
  uint8_t auStackX_8 [8];

  BSNiNode_ctor();
  argument1[0x28] = argument2;
  *argument1 = (uint64_t)NVFlex_DebrisInstanceNode_vftable;
  argument1[0x29] = argument3;
  if (argument3 != 0) {
        _InterlockedIncrement((long *)((int *)(argument3 + 8)));
  }
  argument1[0x38] = 0;
  argument1[0x39] = 0;
  argument1[0x3a] = 0;
  argument1[0x3b] = 0;
  value1 = BSFixedString_ctor_char((uint64_t)(auStackX_8),(uint64_t)((uint64_t)str_FLEX));
  NiObjectNET_SetName_2((uint64_t)(argument1),(uint64_t)(value1));
  BSFixedString_dtor((uint64_t)(auStackX_8));
  NVFlex_DebrisInstanceNode_CacheProperties((uint64_t)(argument1));
  NVFlex_DebrisInstanceNode_CachePreviousWorldTransform((uint64_t)(argument1));
  NVFlex_DebrisInstanceNode_CacheWorldTransform((uint64_t)(argument1));
  return argument1;
}
}   // namespace ns_NVFlex_DebrisInstanceNode_ctor_uint64

// @f4 0x142834b30
namespace ns_NVFlex_DebrisInstanceNode_CacheProperties {
struct NiPoint2
{
    float x;
    float y;
};

struct NiColor
{
    float r;
    float g;
    float b;
};

struct NiColorA
{
    float r;
    float g;
    float b;
    float a;

    NiColorA() {}
    NiColorA(float fR, float fG, float fB, float fA) : r(fR), g(fG), b(fB), a(fA) {}
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
};

class NiProperty
{
public:
    char unknown_00[0x28];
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

class BSGeometry
{
public:
    char unknown_00[0x130];
    NiPointer<NiProperty> spProperties[2];   // +0x130 alpha, +0x138 shader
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

extern const float real_400ccccd;
extern const float real_3b808081;
extern const float real_3b80802c;
extern uint32_t BSShaderManager_St_uiTextureTransformCurrentBuffer;

// Converts a gamma-space color to linear space; alpha is kept.
inline NiColorA ToLinear(const NiColorA& color)
{
    return NiColorA(powf(color.r, real_400ccccd), powf(color.g, real_400ccccd), powf(color.b, real_400ccccd),
        color.a);
}

// src: PC_PDB_2019 0x142834b30
void NVFlex::DebrisInstanceNode::CacheProperties()
{
    BSGeometry* pGeometry = m_geom;
    BSLightingShaderProperty* pProperty = (BSLightingShaderProperty*)(NiProperty*)pGeometry->spProperties[1];
    BSLightingShaderMaterialBase* pMaterial = pProperty->pMaterial;

    m_data.uvOffset = pMaterial->m_texCoordOffset[BSShaderManager_St_uiTextureTransformCurrentBuffer];
    m_data.uvScale = pMaterial->m_texCoordScale[BSShaderManager_St_uiTextureTransformCurrentBuffer];
    m_data.specular.b = pMaterial->m_specularB;
    m_data.specular.a = pMaterial->m_specularA;
    m_data.specular.r = pMaterial->m_specularR;
    m_data.specular.g = (pProperty->ulFlags & 1) > 0 ? pMaterial->m_specularG : 0.0f;

    m_data.emissive.r = pProperty->GetEmitColor().r * pProperty->fEmitColorScale;
    m_data.emissive.g = pProperty->GetEmitColor().g * pProperty->fEmitColorScale;
    m_data.emissive.b = pProperty->GetEmitColor().b * pProperty->fEmitColorScale;
    m_data.emissive.a = 1.0f;

    m_data.emissive = ToLinear(m_data.emissive);

    NiAlphaProperty* pAlpha = (NiAlphaProperty*)(NiProperty*)pGeometry->spProperties[0];
    if (pAlpha != nullptr && pAlpha->GetAlphaTesting())
    {
        const float kAlphaScale = real_3b808081;
        m_data.emissive.a = pAlpha->m_ucAlphaTestRef * kAlphaScale + real_3b80802c;
        if (pAlpha->m_ucAlphaTestRef == 4)
        {
            m_data.emissive.a += kAlphaScale;
        }
    }
}
}   // namespace ns_NVFlex_DebrisInstanceNode_CacheProperties

// @f4 0x142834d50
namespace ns_DebrisInstanceNode_lambda_dde78b9c_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* apList, void* apObject, unsigned int auiValue);

bool DebrisInstanceNode_lambda_dde78b9c_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_DebrisInstanceNode_lambda_dde78b9c_operator_call

// @f4 0x142834de0
namespace ns_DebrisInstanceNode_lambda_78ff440d_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool DebrisInstanceNode_lambda_78ff440d_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, handle);
    return true;
}
}   // namespace ns_DebrisInstanceNode_lambda_78ff440d_operator_call

// @f4 0x142834e00
namespace ns_DebrisInstanceNode_lambda_78ff440d_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool DebrisInstanceNode_lambda_78ff440d_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, apArg);
	return true;
}
}   // namespace ns_DebrisInstanceNode_lambda_78ff440d_helper_func_cdecl

// @f4 0x142834e50
namespace ns_NVFlex_DebrisInstanceNode_scalar_deleting_dtor {
struct RefCountedObject
{
    virtual ~RefCountedObject();
    virtual void DeleteThis();

    volatile long references;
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
        RefCountedObject* instanceData;
    };
}

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const void* NVFlex_DebrisInstanceNode_vftable[];

void BSNiNode_dtor(SceneNode* node);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

NVFlex::DebrisInstanceNode* NVFlex_DebrisInstanceNode_scalar_deleting_dtor(NVFlex::DebrisInstanceNode* node, uint32_t flags)
{
    node->dispatch = NVFlex_DebrisInstanceNode_vftable;
    RefCountedObject* instance = node->instanceData;
    if (instance && !_InterlockedDecrement(&instance->references))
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

// @f4 0x142835080
namespace ns_NVFlex_DebrisInstanceNode_GetRTTI {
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

// @f4 0x1428350e0
namespace ns_NiPointer_BSTextureSet_getPtr {
struct UnkObject {
    void* unk00;
};

void* NiPointer_BSTextureSet_getPtr(UnkObject* self) {
    return self->unk00;
}
}   // namespace ns_NiPointer_BSTextureSet_getPtr

// @f4 0x142b4bd70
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
