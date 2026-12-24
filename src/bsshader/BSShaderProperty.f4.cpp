// Functions of bsshader/BSShaderProperty in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>

// @f4 0x1427bb950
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
    __forceinline BSShaderProperty() : unk30(0), unk38(0), unk40(0), unk50(0), unk58(0), unk60(0) {
        BSShaderProperty_SetMaterial(this, BSShaderMaterial_pDefault, 0);
        scale = 1.0f;
        unk2c = 0x7fffffff;
        unk48 = BSFadeNode_spNullFadeNode;
    }
    virtual ~BSShaderProperty();

    BSShaderProperty* BSShaderProperty_ctor();

    float scale;
    uint32_t unk2c;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint32_t unk60;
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

// @f4 0x1427bbb70
namespace ns_BSShaderProperty_RenderPassArray_Add {
class BSShader;
class BSGeometry;
class BSLight;
class BSRenderPass;

enum MEM_CONTEXT { kRenderPassContext = 28 };
extern __declspec(thread) MEM_CONTEXT etMemContextS_2;

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS_2) {
        etMemContextS_2 = context;
    }
    ~AutoMemContext() { etMemContextS_2 = previousContext; }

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
        BSRenderPass* first;
    };
};

class BSRenderPass {
public:
    static void* operator new(size_t size);
    BSRenderPass(BSShader* shader, BSShaderProperty* property, BSGeometry* geometry,
                 unsigned int technique, unsigned char lightCount, BSLight** lights);
    BSRenderPass* GetNext() const { return next; }
    void SetNext(BSRenderPass* pass);

private:
    unsigned char passState[8];
    BSShader* shader;
    BSShaderProperty* property;
    BSGeometry* geometry;
    unsigned char batchState[16];
    BSLight** lights;
    BSRenderPass* next;
    unsigned char queueState[8];
    unsigned int technique;
    unsigned int flags;
    unsigned char lightCount;
};

static_assert(sizeof(BSRenderPass) == 0x58, "Render pass size");

// src: PC_PDB_2019 0x1427bbb70
BSRenderPass* BSShaderProperty::RenderPassArray::Add(BSShader* shader, BSShaderProperty* property,
                                                   BSGeometry* geometry, unsigned int technique,
                                                   unsigned char lightCount, BSLight* light0,
                                                   BSLight* light1, BSLight* light2, BSLight* light3)
{
    AutoMemContext context(kRenderPassContext);
    BSLight* lights[] = {light0, light1, light2, light3};
    BSRenderPass* pass = new BSRenderPass(shader, property, geometry, technique, lightCount, lights);
    if (first) {
        BSRenderPass* tail = first;
        while (tail->GetNext())
            tail = tail->GetNext();
        tail->SetNext(pass);
    } else {
        first = pass;
    }
    return pass;
}
}   // namespace ns_BSShaderProperty_RenderPassArray_Add
