// Functions of bsshader/ImageSpaceEffectScalableAmbientObscurance in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1428731b0
namespace ns_ImageSpaceEffectScalableAmbientObscurance_Render {
// Gamebryo's NiTArray (vtable, base, max, size, used count, grow-by).  src: PC_PDB_2019 (class name)
template <class T>
class NiTPrimitiveArray {
public:
    virtual ~NiTPrimitiveArray();

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

class BSTriShape;

// src: PC_PDB_2019 (class name)
class ImageSpaceEffectParam {
public:
    virtual ~ImageSpaceEffectParam();
};

// src: PC_PDB_2019 (class name)
class ImageSpaceShaderParam : public ImageSpaceEffectParam {
};

// src: PC_PDB_2019 (class name).  Virtual slot names past Render are reasoned.
class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    virtual void Render(BSTriShape* apGeometry, ImageSpaceEffectParam* apParam);
    virtual void Setup(void* apManager, ImageSpaceEffectParam* apParam);
    virtual void Shutdown();
    virtual void Unk04();
    virtual void BorrowTextures(ImageSpaceEffectParam* apParam);
    virtual void ReturnTextures();
    virtual void Unk07();
    virtual void Unk08();
    virtual void SetRenderStates(ImageSpaceEffectParam* apParam);
    virtual void SetShaderParam(ImageSpaceShaderParam* apParam);
    virtual void RestoreShaderParam(ImageSpaceShaderParam* apParam);

    void AcquireRenderTargets();
    void ReleaseRenderTargets();
    void ApplyEffectTextures(int aiIndex);

    uint8_t unk08[0x10 - 0x08];
    NiTPrimitiveArray<ImageSpaceEffect*> kEffects;
    NiTPrimitiveArray<ImageSpaceShaderParam*> kEffectParams;
    uint8_t unk40[0xb0 - 0x40];
};

// src: PC_PDB_2019 (class layout)
class ImageSpaceEffectScalableAmbientObscurance : public ImageSpaceEffect {
public:
    virtual void Render(BSTriShape* apGeometry, ImageSpaceEffectParam* apParam);

    int m_CurrentFrame;
    bool EditorMode;
};

// Files this thread's allocations under a memory context until the end of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~ScopedMemoryContext() { etMemContextS_2 = uiPrevious; }

private:
    uint32_t uiPrevious;
};

// src: PC_PDB_2019 0x1428731b0
void ImageSpaceEffectScalableAmbientObscurance::Render(BSTriShape* apGeometry, ImageSpaceEffectParam* apParam)
{
    ScopedMemoryContext context(31);

    // The obscurance passes alternate between two frames.
    ++m_CurrentFrame;
    if (m_CurrentFrame >= 2) {
        m_CurrentFrame = 0;
    }

    BorrowTextures(apParam);
    AcquireRenderTargets();
    for (unsigned int i = 0; i < kEffects.m_usSize; ++i) {
        if ((i == 6 || i == 8) && m_CurrentFrame == 0) {
            continue;
        }
        if ((i == 5 || i == 7) && m_CurrentFrame == 1) {
            continue;
        }
        ApplyEffectTextures(i);
        SetRenderStates(apParam);
        ImageSpaceShaderParam* param = kEffectParams.m_pBase[i];
        SetShaderParam(param);
        kEffects.m_pBase[i]->Render(apGeometry, param);
        RestoreShaderParam(param);
    }
    ReleaseRenderTargets();
    ReturnTextures();
}
}   // namespace ns_ImageSpaceEffectScalableAmbientObscurance_Render

// @f4 0x142873300
namespace ns_ImageSpaceEffectScalableAmbientObscurance_ActivateEditorMode {
class MemoryManager;
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char*, unsigned*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);

class ImageSpaceEffectParam {};
class ImageSpaceShaderParam : public ImageSpaceEffectParam {
    char constantsAndTextures[0x90];
public:
    ImageSpaceShaderParam();
    void ResizeConstantGroup(int aiVSize, int aiPSize);
    static void* operator new(size_t size) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer), size, 0, false);
    }
};

template<class T> struct NiTPrimitiveArray {
    virtual ~NiTPrimitiveArray();
    T* data;
    unsigned short capacity, end, count, growBy;
    void SetAt(unsigned short index, T value) {
        if (index >= end) {
            end = index + 1;
            if (value) ++count;
        } else if (value) {
            if (!data[index]) ++count;
        } else if (data[index]) {
            --count;
        }
        data[index] = value;
    }
};

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    bool bIsActive, bParamsChanged;
    NiTPrimitiveArray<ImageSpaceEffect*> pEffectList;
    NiTPrimitiveArray<ImageSpaceEffectParam*> pEffectParamList;
    char textureAndOutputState[0x70];
};
class BSShader { public: virtual ~BSShader(); char shaderState[0x110]; };
struct ConstantNames : BSTArrayHeapAllocator, BSTArrayBase {};
class BSImagespaceShader : public BSShader, public ImageSpaceEffect {
public:
    char technique[0x18];
    ConstantNames VertexConstantNamesA, PixelConstantNamesA;
};
struct ImageSpaceManager {
    int ScissorRect[4];
    NiTPrimitiveArray<ImageSpaceEffect*> pEffectList;
};
extern ImageSpaceManager* ImageSpaceManager_pInstance;
extern float ImageSpaceEffectScalableAmbientObscurance_fBias;
extern void ImageSpaceEffect_SetEffectInputs_ImageSpaceEffect_3(ImageSpaceEffect*, int, int, int, int, int, int, int, int, int);
extern void ImageSpaceEffect_SetEffect_int_ImageSpaceEffect_ImageSpaceEffectParam_int(ImageSpaceEffect*, int, ImageSpaceEffect*, ImageSpaceEffectParam*, int);

class ImageSpaceEffectScalableAmbientObscurance : public ImageSpaceEffect {
public:
    int m_CurrentFrame;
    bool EditorMode;
    void ActivateEditorMode();
};

// src: PC_PDB_2019 0x142873300
void ImageSpaceEffectScalableAmbientObscurance::ActivateEditorMode() {
    if (EditorMode) return;
    ImageSpaceShaderParam* param = new ImageSpaceShaderParam;
    BSImagespaceShader* shader = static_cast<BSImagespaceShader*>(ImageSpaceManager_pInstance->pEffectList.data[181]);
    shader->bIsActive = true;
    param->ResizeConstantGroup(shader->VertexConstantNamesA.size - 1, shader->PixelConstantNamesA.size);
    pEffectParamList.SetAt(5, param);
    ImageSpaceEffect_SetEffectInputs_ImageSpaceEffect_3(this, 5, 5, 3, 12, 4, 2, 0, 0, 0);
    ImageSpaceEffect_SetEffect_int_ImageSpaceEffect_ImageSpaceEffectParam_int(this, 5, shader, param, 11);
    shader->bIsActive = true;
    param->ResizeConstantGroup(shader->VertexConstantNamesA.size - 1, shader->PixelConstantNamesA.size);
    pEffectParamList.SetAt(6, param);
    ImageSpaceEffect_SetEffectInputs_ImageSpaceEffect_3(this, 6, 5, 3, 11, 4, 2, 0, 0, 0);
    ImageSpaceEffect_SetEffect_int_ImageSpaceEffect_ImageSpaceEffectParam_int(this, 6, shader, param, 12);
    ImageSpaceEffectScalableAmbientObscurance_fBias = 5.0f;
    EditorMode = true;
}
}   // namespace ns_ImageSpaceEffectScalableAmbientObscurance_ActivateEditorMode

// @f4 0x142b4d440
namespace ns_init_bSAOEnable {
// src: PC_PDB_2019 0x142b4d440: bSAOEnable. One definition, two functions: its dynamic initializer 0x142b4d440 and its atexit
// destructor 0x142c0a5f0.
SettingT<INIPrefSettingCollection> bSAOEnable("bSAOEnable:Display", true);
}   // namespace ns_init_bSAOEnable

// @f4 0x142c0a5f0
namespace ns_atexit_bSAOEnable {
// src: PC_PDB_2019 0x142b4d440: bSAOEnable. One definition, two functions: its dynamic initializer 0x142b4d440 and its atexit
// destructor 0x142c0a5f0.
SettingT<INIPrefSettingCollection> bSAOEnable("bSAOEnable:Display", true);
}   // namespace ns_atexit_bSAOEnable

// @f4 0x142c0a630
namespace ns_atexit_fSAOBias {
// src: PC_PDB_2019 0x142b4d4a0: fSAOBias. One definition, two functions: its dynamic initializer 0x142b4d4a0 and its atexit
// destructor 0x142c0a630.
SettingT<INISettingCollection> fSAOBias("fSAOBias:Display", 0.6f);
}   // namespace ns_atexit_fSAOBias

// @f4 0x142c0a670
namespace ns_atexit_fSAOIntensity {
// src: PC_PDB_2019 0x142b4d510: fSAOIntensity. One definition, two functions: its dynamic initializer 0x142b4d510 and its atexit
// destructor 0x142c0a670.
SettingT<INISettingCollection> fSAOIntensity("fSAOIntensity:Display", 7.1f);
}   // namespace ns_atexit_fSAOIntensity

// @f4 0x142c0a6b0
namespace ns_atexit_fSAORadius {
// src: PC_PDB_2019 0x142b4d580: fSAORadius. One definition, two functions: its dynamic initializer 0x142b4d580 and its atexit
// destructor 0x142c0a6b0.
SettingT<INISettingCollection> fSAORadius("fSAORadius:Display", 108.2f);
}   // namespace ns_atexit_fSAORadius
