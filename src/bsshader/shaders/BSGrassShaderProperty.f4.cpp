// Functions of bsshader/shaders/BSGrassShaderProperty in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSTArray.h"

// @f4 0x1428254a0
namespace ns_BSGrassShaderProperty_CreateClone {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    __declspec(nothrow) void* Allocate(size_t size, unsigned int alignment, bool aligned);

protected:
    static __declspec(nothrow) void UpdateInitState(char* buffer, unsigned int* fence);
};

enum MEM_CONTEXT : int
{
    kGrass = 0x1c
};

extern __declspec(thread) MEM_CONTEXT etMemContextS_2;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS_2)
    {
        etMemContextS_2 = context;
    }

    ~AutoMemContext()
    {
        etMemContextS_2 = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* memory);
};

class NiCloningProcess;

class BSLightingShaderProperty : public NiObject
{
public:
    void CopyMembers(BSLightingShaderProperty* clone, NiCloningProcess& kCloning);

protected:
    unsigned char m_padding[232 - 16];
};

class BSGrassShaderProperty : public BSLightingShaderProperty
{
public:
    __declspec(nothrow) BSGrassShaderProperty();
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);

private:
    void* TextureFilename;
    int TextureClampMode;
    float fWavePeriod;
    float fPreviousTimer;
    unsigned char m_pad0[4];
    void* pDepthRenderPass;
    unsigned char m_pad1[48];
};

static_assert(sizeof(BSGrassShaderProperty) == 312, "layout");

// src: PC_PDB_2019 0x1428254a0
NiObject* BSGrassShaderProperty::CreateClone(NiCloningProcess& arCloneData)
{
    AutoMemContext context(kGrass);
    BSGrassShaderProperty* clone = new BSGrassShaderProperty;
    BSLightingShaderProperty::CopyMembers(clone, arCloneData);
    clone->TextureClampMode = TextureClampMode;
    clone->fWavePeriod = fWavePeriod;
    return clone;
}
}   // namespace ns_BSGrassShaderProperty_CreateClone

// @f4 0x1428256b0
namespace ns_BSGrassShaderProperty_ctor {
// src: PC_PDB_2019 0x1428256b0

extern __declspec(thread) uint32_t etMemContextS_2;

// Switches the thread's memory context for the lifetime of the scope.
struct MemoryContextScope
{
    MemoryContextScope(const uint32_t& context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = saved; }

    uint32_t saved;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

class BSShaderMaterial;
class BSRenderPass;

// src: PC_PDB_2019 (BSFixedString)
class BSFixedString {
public:
    BSFixedString();

    const char* data;
};

// src: PC_PDB_2019 (BSShaderProperty)
class BSShaderProperty {
public:
    virtual ~BSShaderProperty();

    void SetMaterial(BSShaderMaterial* material, bool unique) throw();

    uint8_t baseData[0x50];
    BSShaderMaterial* pMaterial;    // 58
    uint8_t propertyData[0x88];
};

// src: PC_PDB_2019 (BSLightingShaderProperty)
class BSLightingShaderProperty : public BSShaderProperty {
public:
    BSLightingShaderProperty();
};

// src: PC_PDB_2019 (BSShaderPropertyLightData)
struct BSShaderPropertyLightData {
    BSShaderPropertyLightData() : iLightListFence(-1), uiShadowAccumFlags(0), uiLightListChangedFrame(0)
    {
        BSTArrayHeapAllocator_ctor(&kLightAllocator);
        BSTArrayBase_ctor(&kLightList);
    }

    int32_t iLightListFence;
    uint32_t uiShadowAccumFlags;
    uint32_t uiLightListChangedFrame;
    BSTArrayHeapAllocator kLightAllocator;
    BSTArrayBase kLightList;
};

// src: PC_PDB_2019 (BSShaderProperty::RenderPassArray)
struct RenderPassArray {
    RenderPassArray() : pPassList(0) {}

    BSRenderPass* pPassList;
};

// src: PC_PDB_2019
class BSGrassShaderProperty : public BSLightingShaderProperty {
public:
    BSGrassShaderProperty();

    BSFixedString TextureFilename;              // e8
    uint32_t TextureClampMode;                  // f0
    float fWavePeriod;                          // f4
    float fPreviousTimer;                       // f8
    BSRenderPass* pDepthRenderPass;             // 100
    BSShaderPropertyLightData kLightData;       // 108
    RenderPassArray kDepthRenderPassList;       // 130
};

// src: PC_PDB_2019 0x1428256b0
BSGrassShaderProperty::BSGrassShaderProperty()
{
    MemoryContextScope scope(0x1c);
    SetMaterial(pMaterial, true);
    pDepthRenderPass = 0;
    fWavePeriod = 0.0f;
    fPreviousTimer = 0.0f;
}
}   // namespace ns_BSGrassShaderProperty_ctor
