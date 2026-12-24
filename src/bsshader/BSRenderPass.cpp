// Functions of bsshader/BSRenderPass in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x14287d2a0
namespace ns_BSRenderPass_ctor_void {
struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned __int64 u48;
	unsigned char u50;
};


Object* BSRenderPass_ctor_void(Object* apThis)
{
	apThis->u0 = 0;
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->u30 = 0;
	apThis->u38 = 0;
	apThis->u40 = 0;
	apThis->u48 = 0;
	apThis->u50 = 0;
	return apThis;
}
}   // namespace ns_BSRenderPass_ctor_void

// @f4 0x14287d2e0
namespace ns_BSRenderPass_ctor_BSShader_BSShaderProperty_BSGeometry_u_int_u_char_BSLight {
class BSShader;
class BSShaderProperty;
class BSGeometry;
class BSLight;

class BSRenderPass
{
public:
    BSRenderPass(BSShader* shader, BSShaderProperty* property, BSGeometry* geometry, uint32_t technique, uint8_t numLights, BSLight** lights);

    void SetLights(uint8_t numLights, BSLight** lights);

    void* unk00;
    BSShader* shader;
    BSShaderProperty* shaderProperty;
    BSGeometry* geometry;
    void* unk20;
    struct PassLinks
    {
        void* unk00;
        void* unk08;
        void* unk10;
        void* unk18;
        void Clear() { unk00 = 0; unk08 = 0; unk10 = 0; unk18 = 0; }
    } links;
    uint32_t technique;
    uint16_t unk4C;
    uint8_t unk4E;
    uint8_t unk4F;
    uint8_t numLights;
};

// src: reasoned (initialises every field of the pass and returns it; BSRenderPass::SetLights is named in the symbol map)
BSRenderPass::BSRenderPass(BSShader* newShader, BSShaderProperty* property, BSGeometry* newGeometry, uint32_t newTechnique, uint8_t count, BSLight** lights)
{
    shader = newShader;
    unk00 = 0;
    unk20 = 0;
    shaderProperty = property;
    geometry = newGeometry;
    links.Clear();
    unk4C = 0;
    unk4E = 3;
    unk4F = 0;
    numLights = count;
    technique = newTechnique;
    if (count)
        SetLights(count, lights);
}
}   // namespace ns_BSRenderPass_ctor_BSShader_BSShaderProperty_BSGeometry_u_int_u_char_BSLight

// @f4 0x14287d350
namespace ns_BSRenderPass_dtor {
// src: PC_PDB_2019 0x14287d350 (declaration types; members are read and written at byte offsets)

extern uint64_t pLightArrayCacheAlloc;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t MemoryManager_Instance_uiinitFence[];
extern uint8_t BSGraphics_gRenderer[];
void MemoryManager_Deallocate(uint8_t*, uint8_t*, bool);
void MemoryManager_UpdateInitState(uint8_t*, uint8_t*);
void BSGraphics_Renderer_CleanupCommandBuffer(uint8_t*, uint8_t*);
void BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_BSGraphicsRenderer(uint8_t*, uint8_t*);

void BSRenderPass_dtor(uint8_t* a0)
{
    uint64_t v0;
    uint64_t v1;
    uint64_t t0;
    uint64_t t1;
    uint64_t t2;
    uint64_t t3;
    int32_t r4;
    t0 = *(uint64_t*)(a0 + 0x30);
    *(uint32_t*)(a0 + 0x48) = 0;
    if ((t0 != (uint64_t)0)) {
        if ((*(uint8_t*)(a0 + 0x50) <= (uint8_t)0x4)) {
            BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_BSGraphicsRenderer((uint8_t*)pLightArrayCacheAlloc, (uint8_t*)t0);
        } else {
            if ((*(uint32_t*)MemoryManager_Instance_uiinitFence != 2)) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, (uint8_t*)t0, false);
        }
        v0 = t0;
    } else {
        v0 = (uint64_t)0;
    }
    t1 = *(uint64_t*)(a0);
    *(uint64_t*)(a0 + 0x30) = (uint64_t)0;
    *(uint8_t*)(a0 + 0x4d) = (uint8_t)0x0;
    if ((t1 != (uint64_t)0)) {
        BSGraphics_Renderer_CleanupCommandBuffer(BSGraphics_gRenderer, (uint8_t*)t1);
        t2 = *(uint64_t*)(a0);
        if ((*(uint32_t*)MemoryManager_Instance_uiinitFence != 2)) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, (uint8_t*)t2, false);
        v1 = t2;
    } else {
        v1 = v0;
    }
    t3 = *(uint64_t*)(a0 + 0x28);
    *(uint64_t*)(a0) = (uint64_t)0;
    if ((t3 != (uint64_t)0)) {
        r4 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t3 + 0x8));
        if ((r4 == 0)) {
            ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t3) + 0x8))();
        }
    }
}
}   // namespace ns_BSRenderPass_dtor

// @f4 0x14287d430
namespace ns_BSRenderPass_Set {
class BSLight;

struct BSRenderPass
{
    uint8_t unknown000[0x08];
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
    uint8_t unknown020[0x28];
    uint32_t unknown048;
    uint8_t unknown04c;
    uint8_t unknown04d;
    uint8_t unknown04e;
    uint8_t unknown04f;
};

void BSRenderPass_SetLights(BSRenderPass* object, uint8_t count, BSLight** lights);

void BSRenderPass_Set(BSRenderPass* object, uint64_t source, uint64_t value, uint64_t data, uint32_t flags, uint8_t count, BSLight** lights)
{
    object->unknown008 = source;
    object->unknown010 = value;
    object->unknown048 = flags;
    object->unknown018 = data;
    object->unknown04c = 0;
    BSRenderPass_SetLights(object, count, lights);
    object->unknown04d = 0;
    object->unknown04e = 3;
    object->unknown04f = 0;
}
}   // namespace ns_BSRenderPass_Set

// @f4 0x14287d480
namespace ns_BSRenderPass_SetLights {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton
extern void* pLightArrayCacheAlloc;         // small block pool for short light lists

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_BSGraphicsRenderer(void* pool, void* block);

class BSLight;

class BSRenderPass
{
public:
    static BSLight** AllocateLightArray(unsigned int count);  // allocates a light list

    void SetLights(unsigned char numLights, BSLight** lights);

    char m_pad[0x30];
    BSLight** m_SceneLights;    // +0x30
    char m_pad2[0x18];
    unsigned char m_NumLights;  // +0x50
};

// src: reasoned name (Skyrim/Fallout 4 BSRenderPass keeps its scene light list at this spot; the
// render pass setup function stores its light count argument here).
// Reuses the light list when it is big enough, otherwise frees it and allocates one for numLights.
void BSRenderPass::SetLights(unsigned char numLights, BSLight** lights)
{
    BSLight** sceneLights = m_SceneLights;
    if (sceneLights && numLights > m_NumLights)
    {
        if (m_NumLights <= 4)
        {
            BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_BSGraphicsRenderer(pLightArrayCacheAlloc, sceneLights);
        }
        else
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, sceneLights, false);
        }
        m_SceneLights = 0;
    }
    if (!m_SceneLights && numLights)
        m_SceneLights = AllocateLightArray(numLights);
    m_NumLights = numLights;
    for (unsigned char i = 0; i < numLights; ++i)
        m_SceneLights[i] = lights[i];
}
}   // namespace ns_BSRenderPass_SetLights

// @f4 0x14287d570
namespace ns_BSRenderPass_GetAlphaProperty {
struct RenderResource;

struct RenderState {
    uint64_t state[38];
    RenderResource* resource;
};

struct RenderContext {
    uint64_t contextState[3];
    RenderState* state;

    RenderResource* BSRenderPass_GetAlphaProperty() const;
};

RenderResource* RenderContext::BSRenderPass_GetAlphaProperty() const
{
    return state->resource;
}
}   // namespace ns_BSRenderPass_GetAlphaProperty

// @f4 0x14287d590
namespace ns_BSRenderPass_SetNext {
struct Node
{
    uint8_t unknown000[0x38];
    Node* next;
};

void BSRenderPass_SetNext(Node* object, Node* next)
{
    if (next != nullptr)
    {
        next->next = object->next;
    }
    object->next = next;
}
}   // namespace ns_BSRenderPass_SetNext

// @f4 0x14287d5b0
namespace ns_BSRenderPass_operator_new {
extern __declspec(thread) uint32_t etMemContextS_2;
struct Counter {
    char pad00[0x34];
    volatile long count;  // 34
};
extern Counter* pRenderPassCacheAlloc;
void BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_BSD3DResourceCreator_2(Counter* counter);

// Runs BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_BSD3DResourceCreator_2 on the object at 0x146732b70 in allocation context 0x1c.
void BSRenderPass_operator_new()
{
    const uint32_t savedContext = etMemContextS_2;
    etMemContextS_2 = 0x1C;
    BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_BSD3DResourceCreator_2(pRenderPassCacheAlloc);
    etMemContextS_2 = savedContext;
}
}   // namespace ns_BSRenderPass_operator_new

// @f4 0x14287d600
namespace ns_BSRenderPass_operator_delete {
extern void* pRenderPassCacheAlloc;
void BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_BSD3DResourceCreator(void*, void*);

void BSRenderPass_operator_delete(void* apArg1)
{
    BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_BSD3DResourceCreator(pRenderPassCacheAlloc, apArg1);
}
}   // namespace ns_BSRenderPass_operator_delete

// @f4 0x14287d620
namespace ns_BSRenderPass_InitSDM {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t iRenderPassCacheSize_uValue_str;
extern void* cbuffer_1072;
void MemoryManager_UpdateInitState(MemoryManager*, uint32_t*) throw();

class BSNonReentrantSpinLock;
namespace BSGraphics { struct ResourceCacheAllocator; }

class __declspec(novtable) BSSmallBlockAllocatorUtil_UserPoolBase_ctor_
{
public:
    BSSmallBlockAllocatorUtil_UserPoolBase_ctor_(void* manager, uint32_t size, uint32_t count) throw();
    virtual void Dummy() = 0;
    char pad[0x30];
    uint32_t extra;
};

namespace BSSmallBlockAllocatorUtil
{
    template <int N, class A, class L>
    class TLockingUserPool : public BSSmallBlockAllocatorUtil_UserPoolBase_ctor_
    {
    public:
        TLockingUserPool(void* manager, uint32_t count) throw()
            : BSSmallBlockAllocatorUtil_UserPoolBase_ctor_(manager, N, count) { extra = 0; }
        virtual void Dummy();
    };
    template <int N, class A, class L>
    void TLockingUserPool<N, A, L>::Dummy() {}
}

typedef BSSmallBlockAllocatorUtil::TLockingUserPool<0x58, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock> Pool58;
typedef BSSmallBlockAllocatorUtil::TLockingUserPool<0x20, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock> Pool20;
template class BSSmallBlockAllocatorUtil::TLockingUserPool<0x58, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>;
template class BSSmallBlockAllocatorUtil::TLockingUserPool<0x20, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>;

extern uint8_t bInitialized_5;
extern Pool58 renderPassCacheAllocInstanceBuffer;
extern Pool20 lightArrayCacheAllocInstanceBuffer;
extern Pool58* pRenderPassCacheAlloc;
extern Pool20* pLightArrayCacheAlloc;

void BSRenderPass_InitSDM()
{
    if (!bInitialized_5)
    {
        uint32_t count = iRenderPassCacheSize_uValue_str;
        bInitialized_5 = 1;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        new (&renderPassCacheAllocInstanceBuffer) Pool58(cbuffer_1072, count);
        pRenderPassCacheAlloc = &renderPassCacheAllocInstanceBuffer;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        new (&lightArrayCacheAllocInstanceBuffer) Pool20(cbuffer_1072, 0x1000);
        pLightArrayCacheAlloc = &lightArrayCacheAllocInstanceBuffer;
    }
}
}   // namespace ns_BSRenderPass_InitSDM

// @f4 0x14287d710
namespace ns_BSRenderPass_KillSDM {
struct Object
{
    virtual ~Object();
};

extern Object* pRenderPassCacheAlloc;
extern Object* pLightArrayCacheAlloc;
extern bool              bInitialized_5; // set while the two objects exist

// Destroys the two objects in place, when they exist.
void BSRenderPass_KillSDM()
{
    if (bInitialized_5)
    {
        pRenderPassCacheAlloc->~Object();
        pRenderPassCacheAlloc = NULL;
        pLightArrayCacheAlloc->~Object();
        pLightArrayCacheAlloc = NULL;
        bInitialized_5 = false;
    }
}
}   // namespace ns_BSRenderPass_KillSDM

// @f4 0x14287d770
namespace ns_BSRenderPass_EnableBatchAllocMode {
struct RefCounted
{
    char pad00[0x34];
    long refCount;
};

extern RefCounted* pRenderPassCacheAlloc;
extern RefCounted* pLightArrayCacheAlloc;

void BSRenderPass_EnableBatchAllocMode(bool enable)
{
    if (enable)
    {
        _InterlockedIncrement(&pRenderPassCacheAlloc->refCount);
        _InterlockedIncrement(&pLightArrayCacheAlloc->refCount);
    }
    else
    {
        _InterlockedDecrement(&pLightArrayCacheAlloc->refCount);
        _InterlockedDecrement(&pRenderPassCacheAlloc->refCount);
    }
}
}   // namespace ns_BSRenderPass_EnableBatchAllocMode

// @f4 0x14287d7b0
namespace ns_AllocateLightArray {
void* MemoryManager_Allocate(void* pool, size_t size, size_t alignment, int flags);
void MemoryManager_UpdateInitState(void* pool, void* flag);
void* BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_BSGraphicsRenderer(void* heap);

extern void* pLightArrayCacheAlloc;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

struct PoolSlot {
    void* value;

    static void* operator new[](size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, 0);
    }
};

// Returns a shared small-array block for counts up to four, otherwise allocates count pointer slots from the pool.
void* AllocateLightArray(unsigned int count)
{
    if (count <= 4) {
        return BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_BSGraphicsRenderer(pLightArrayCacheAlloc);
    }
    return new PoolSlot[count];
}
}   // namespace ns_AllocateLightArray

// @f4 0x14287d830
namespace ns_DeallocateLightArray {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void* pLightArrayCacheAlloc;

void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_BSGraphicsRenderer(void*, void*);

void DeallocateLightArray(void* object, uint32_t value)
{
    if (value <= 4) {
        BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_BSGraphicsRenderer(pLightArrayCacheAlloc, object);
        return;
    }
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
}
}   // namespace ns_DeallocateLightArray

// @f4 0x142b4e1a0
namespace ns_init_iRenderPassCacheSize {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting iRenderPassCacheSize_2;   // INISetting "iRenderPassCacheSize:Display"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_iRenderPassCacheSize();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iRenderPassCacheSize:Display": registers it with the INISettingCollection.
// src: STRING "iRenderPassCacheSize:Display" (the key of the setting at iRenderPassCacheSize_2)
void InitINISetting_iRenderPassCacheSize_Display()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&iRenderPassCacheSize_2);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_iRenderPassCacheSize);
}
}   // namespace ns_init_iRenderPassCacheSize

// @f4 0x142c0adb0
namespace ns_atexit_iRenderPassCacheSize {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* iRenderPassCacheSize_2;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "iRenderPassCacheSize:Display" (the key of the setting at iRenderPassCacheSize_2)
void DestroyINISetting_iRenderPassCacheSize_Display()
{
	iRenderPassCacheSize_2 = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&iRenderPassCacheSize_2));
	Setting_dtor(&iRenderPassCacheSize_2);
}
}   // namespace ns_atexit_iRenderPassCacheSize
