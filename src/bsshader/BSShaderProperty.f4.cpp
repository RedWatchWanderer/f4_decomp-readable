// Functions of bsshader/BSShaderProperty in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>

// @f4 0x1427bb950  bsshader/BSShaderProperty.cpp:157
namespace ns_BSShaderProperty_ctor {
class NiObjectNET;
void NiObjectNET_ctor(NiObjectNET* object);

class __declspec(novtable) NiObjectNET {
public:
    __forceinline NiObjectNET() {
        NiObjectNET_ctor(this);
    }
    virtual ~NiObjectNET();

    uint8_t unk08[0x20];
};

extern void* BSShaderMaterial_pDefault;
extern uint64_t BSFadeNode_spNullFadeNode;

class BSShaderProperty;
void BSShaderProperty_SetMaterial(BSShaderProperty* property, void* flags, void* extra);

class BSShaderProperty : public NiObjectNET {
public:
    __forceinline BSShaderProperty() : ulFlags(0), kRenderPassList_pPassList(0), kDebugRenderPassList_pPassList(0), pEffectData(0), pMaterial(0), uiLastAccumTime(0) {
        BSShaderProperty_SetMaterial(this, BSShaderMaterial_pDefault, 0);
        fAlpha = 1.0f;
        iLastRenderPassState = 0x7fffffff;
        pFadeNode = BSFadeNode_spNullFadeNode;
    }
    virtual ~BSShaderProperty();

    BSShaderProperty* BSShaderProperty_ctor();

    float fAlpha;
    uint32_t iLastRenderPassState;
    uint64_t ulFlags;
    uint64_t kRenderPassList_pPassList;
    uint64_t kDebugRenderPassList_pPassList;
    uint64_t pFadeNode;
    uint64_t pEffectData;
    uint64_t pMaterial;
    uint32_t uiLastAccumTime;
    struct Alpha {
        __forceinline Alpha() : value(1.0f), unk04(0) {}

        float value;
        uint32_t unk04;
    } alpha;
};

// Constructs the shader property in place.
BSShaderProperty* BSShaderProperty::BSShaderProperty_ctor() {
    this->BSShaderProperty::BSShaderProperty();
    return this;
}
}   // namespace ns_BSShaderProperty_ctor

// @f4 0x1427bbb70  bsshader/BSShaderProperty.cpp:657
namespace ns_BSShaderProperty_RenderPassArray_Add {
class BSShader;
class BSGeometry;
class BSLight;
class BSRenderPass;

enum MEM_CONTEXT { kRenderPassContext = 28 };
extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS) {
        etMemContextS = context;
    }
    ~AutoMemContext() { etMemContextS = previousContext; }

private:
    MEM_CONTEXT previousContext;
};

class BSShaderProperty {
public:
    class RenderPassArray {
    public:
        BSRenderPass* Add(BSShader* shader, BSShaderProperty* property, BSGeometry* geometry,
                          unsigned int technique, unsigned char lightCount,
                          BSLight* light0, BSLight* light1, BSLight* light2, BSLight* light3);

    private:
        BSRenderPass* pPassList;
    };
};

class BSRenderPass {
public:
    static void* operator new(size_t size);
    BSRenderPass(BSShader* shader, BSShaderProperty* property, BSGeometry* geometry,
                 unsigned int technique, unsigned char lightCount, BSLight** lights);
    BSRenderPass* GetNext() const { return pNext; }
    void SetNext(BSRenderPass* pass);

private:
    unsigned char pCommandBuffer[8];
    BSShader* pShader;
    BSShaderProperty* pShaderProperty;
    BSGeometry* pGeometry;
    unsigned char batchState[16];
    BSLight** ppSceneLights;
    BSRenderPass* pNext;
    unsigned char pPassGroupNext[8];
    unsigned int uiPassEnum;
    unsigned int flags;
    unsigned char ucNumLights;
};

static_assert(sizeof(BSRenderPass) == 0x58, "Render pass size");

// src: PC_PDB_2019 0x1427bbb70
BSRenderPass* BSShaderProperty::RenderPassArray::Add(BSShader* apShader, BSShaderProperty* apShaderProperty,
                                                   BSGeometry* apGeometry, unsigned int auiPassEnum,
                                                   unsigned char aucNumLights, BSLight* apSceneLight,
                                                   BSLight* apSceneLight1, BSLight* apSceneLight2, BSLight* apSceneLight3)
{
    AutoMemContext context(kRenderPassContext);
    BSLight* lights[] = {apSceneLight, apSceneLight1, apSceneLight2, apSceneLight3};
    BSRenderPass* prenderPass = new BSRenderPass(apShader, apShaderProperty, apGeometry, auiPassEnum, aucNumLights, lights);
    if (pPassList) {
        BSRenderPass* ptail = pPassList;
        while (ptail->GetNext())
            ptail = ptail->GetNext();
        ptail->SetNext(prenderPass);
    } else {
        pPassList = prenderPass;
    }
    return prenderPass;
}
}   // namespace ns_BSShaderProperty_RenderPassArray_Add
