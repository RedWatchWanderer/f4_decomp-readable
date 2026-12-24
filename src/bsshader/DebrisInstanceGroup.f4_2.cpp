// Functions of bsshader/DebrisInstanceGroup in the original source (src: PDB 1.10.155).
#define NIREFOBJECT_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <functional>

// @f4 0x142835800
#pragma push_macro("NIREFOBJECT_SPECIAL_MEMBERS")
namespace ns_NVFlex_DebrisInstanceGroup_GetRenderPasses_function_BSShaderProperty_RenderPassArray_void {
#define NIREFOBJECT_SPECIAL_MEMBERS

extern __declspec(thread) unsigned etMemContextS_2;

struct MemoryContext {
    unsigned saved;
    explicit MemoryContext(unsigned id) : saved(etMemContextS_2) { etMemContextS_2 = id; }
    ~MemoryContext() { etMemContextS_2 = saved; }
};

template<class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject) {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer() { Release(m_pObject); }
    static void Release(T* object) {
        if (object)
            object->DecRefCount();
    }
    NiPointer& operator=(const NiPointer& other) { return *this = other.m_pObject; }
    NiPointer& operator=(T* object) {
        T* old = m_pObject;
        if (old != object) {
            if (object)
                object->IncRefCount();
            m_pObject = object;
            Release(old);
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
};

class BSRenderPass;
class BSShaderProperty {
public:
    class RenderPassArray {
    public:
        BSRenderPass* pPassList;
    };
};
class BSShader : public NiRefObject {
public:
    void* reloadShaderInterface;
    int iShaderType;
};
class BSGeometry;
class BSLight;
class BSInstanceGroupPass;
namespace BSGraphics {
class Renderer {
public:
    void CleanupCommandBuffer(char* apBuffer);
};
}
extern BSGraphics::Renderer BSGraphics_gRenderer;

namespace NVFlex {
class DebrisInstanceData : public NiRefObject {
public:
    bool QEmpty() const;
};

// The object count rises while the NiRefObject table is active. This base supplies
// the missing constructor work without introducing another virtual table.
class __declspec(novtable) DebrisPassBase : public NiRefObject {
protected:
    DebrisPassBase() {
        m_uiRefCount = 0;
        _InterlockedIncrement(reinterpret_cast<long*>(&ms_uiObjects));
    }
};

class DebrisInstanceGroupPass : public DebrisPassBase {
public:
    BSRenderPass* m_renderPass;
    NiPointer<DebrisInstanceData> m_visibleInstances;
    static void* operator new(size_t size) {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }
    explicit DebrisInstanceGroupPass(BSRenderPass* pass) : m_renderPass(pass) {}
    virtual ~DebrisInstanceGroupPass();
};
}

class BSRenderPass {
public:
    char* pCommandBuffer;
    BSShader* pShader;
    BSShaderProperty* pShaderProperty;
    BSGeometry* pGeometry;
    BSInstanceGroupPass* pInstanceGroupPass;
    NiPointer<NVFlex::DebrisInstanceGroupPass> pDebrisInstanceGroupPass;
    BSLight** ppSceneLights;
    BSRenderPass* pNext;
    BSRenderPass* pPassGroupNext;
    unsigned uiPassEnum;
    unsigned char eAccumulationHint, ucExtraParam, ucLODMode;
    bool bFirstPerson;
    unsigned char ucNumLights;

    void SetNext(BSRenderPass* apPass);
    ~BSRenderPass();
    static void operator delete(void* apPtr, size_t);
};

namespace NVFlex {
class DebrisInstanceDataOwner {
protected:
    // The geometry base gives the owner its 16-byte alignment and 384-byte size.
    __declspec(align(16)) unsigned char geometry[0x160];
    struct InstanceDataPool : BSTArrayHeapAllocator, BSTArrayBase {} m_instanceDataPool;
};
class DebrisInstanceGroup : public DebrisInstanceDataOwner {
    NiPointer<DebrisInstanceData> m_visibleInstances;
    __forceinline void UpdatePasses(BSShaderProperty::RenderPassArray* passes, const NiPointer<DebrisInstanceData>& visible) {
        for (BSRenderPass* pass = passes->pPassList; pass; pass = pass->pNext) {
            unsigned flags = 0;
            if (pass->pShader) {
                switch (pass->pShader->iShaderType) {
                case 1: flags = 0x800000; break;
                case 4: flags = 0x8000000; break;
                }
            }
            pass->uiPassEnum |= flags;
            if (!pass->pDebrisInstanceGroupPass)
                pass->pDebrisInstanceGroupPass = new DebrisInstanceGroupPass(pass);
            pass->pDebrisInstanceGroupPass->m_visibleInstances = visible;

            if (pass->pCommandBuffer) {
                BSGraphics_gRenderer.CleanupCommandBuffer(pass->pCommandBuffer);
                char* buffer = pass->pCommandBuffer;
                MemoryManager::Instance().Deallocate(buffer, false);
                pass->pCommandBuffer = 0;
            }
            BSRenderPass* next = pass->pNext;
            while (next && next->eAccumulationHint == 25) {
                pass->SetNext(next->pNext);
                delete next;
                next = pass->pNext;
            }
        }
    }
    BSShaderProperty::RenderPassArray* GetRenderPasses(std::function<BSShaderProperty::RenderPassArray*()> getPasses);
};

// src: PC_PDB_2019 0x142835800
BSShaderProperty::RenderPassArray* DebrisInstanceGroup::GetRenderPasses(
    std::function<BSShaderProperty::RenderPassArray*()> getPasses)
{
    MemoryContext context(30);
    NiPointer<DebrisInstanceData> visible;
    visible = m_visibleInstances;
    if (visible && !visible->QEmpty()) {
        BSShaderProperty::RenderPassArray* passes = getPasses();
        if (passes) {
            UpdatePasses(passes, visible);
            return passes;
        }
    }
    return 0;
}
}
}   // namespace ns_NVFlex_DebrisInstanceGroup_GetRenderPasses_function_BSShaderProperty_RenderPassArray_void
#pragma pop_macro("NIREFOBJECT_SPECIAL_MEMBERS")
