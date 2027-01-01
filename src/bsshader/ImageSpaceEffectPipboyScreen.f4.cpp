// Functions of bsshader/ImageSpaceEffectPipboyScreen in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>
#include "Setting.h"
#include "shared/ImageSpaceEffectParam.h"
#include "MemoryManager.h"
#include "enums/BSGraphics.h"

// @f4 0x142895fe0  bsshader/ImageSpaceEffectPipboyScreen.cpp:57
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager *, unsigned *);

class ImageSpaceShaderParam : public ImageSpaceEffectParam {
public:
  char constantGroupState[0x90];
  ImageSpaceShaderParam();
  static void *operator new(size_t n) {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(n, 0, false);
  }
};
void ImageSpaceShaderParam_ResizeConstantGroup(ImageSpaceShaderParam *, int, int);
template <class T> struct EffectArray {
  void *vtable;
  T *data;
  unsigned short capacity, size, used, growBy;

  void SetAt(unsigned index, const T &value) {
    if (index >= size) {
      size = static_cast<unsigned short>(index + 1);
      if (value)
        ++used;
    } else if (value) {
      if (!data[index])
        ++used;
    } else if (data[index]) {
      --used;
    }
    data[index] = value;
  }
};

struct ImageSpaceTexture;
class ImageSpaceManager;
class ImageSpaceEffect {
public:
  void SetEffectCount(unsigned);
  virtual void Setup(ImageSpaceManager *, ImageSpaceEffectParam *);
  bool bIsActive, bParamsChanged;
  EffectArray<ImageSpaceEffect *> pEffectList;
  EffectArray<ImageSpaceEffectParam *> pEffectParamList;
  EffectArray<ImageSpaceTexture *> pTextures;
  char textureAndOutputState[80];
  bool bEffectFlag;
  char padding[7];
};
struct ShaderBase {
  virtual void Bind();
  char shaderState[0x110];
};
struct ImageSpaceShader : ShaderBase, ImageSpaceEffect {
  char constantGroupState[0x1f0 - 0x118 - 176];
  int vertexConstants;
  char pixelGroupState[0x14];
  int pixelConstants;
};
class ImageSpaceManager {
public:
  int ScissorRect[4];
  EffectArray<ImageSpaceEffect *> pEffectList;
};

class NiTexture {
public:
  virtual ~NiTexture();
  virtual void DeleteThis();
  long m_uiRefCount;
  void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
  void DecRefCount() {
    unsigned remaining = _InterlockedDecrement(&m_uiRefCount);
    if (remaining == 0)
      DeleteThis();
  }
};
template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer(T *value = 0) : m_pObject(value) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(const NiPointer &other) {
    T *next = other.m_pObject;
    T *old = m_pObject;
    if (old == next)
      return *this;
    if (next)
      next->IncRefCount();
    m_pObject = next;
    if (!old)
      return *this;
    old->DecRefCount();
    return *this;
  }
};
struct ImageSpaceTexture {
  bool bForceAniso;
  NiPointer<NiTexture> pTexture;
  int iRenderTarget, iDepthBuffer, iStencilBuffer;
  int iFilterMode, iClampMode;
  bool AcquiredTarget;
  ImageSpaceTexture()
      : bForceAniso(false), iRenderTarget(-1), iDepthBuffer(-1),
        iStencilBuffer(-1), iFilterMode(0), iClampMode(0),
        AcquiredTarget(false) {}
  static void *operator new(size_t size) {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
  }
};
class ImageSpaceEffectPipboyScreen : public ImageSpaceEffect {
public:
  virtual void Setup(ImageSpaceManager *apManager, ImageSpaceEffectParam *);
  NiPointer<NiTexture> spScanlineTexture, spVScanTexture;
};
extern void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(void *, unsigned);
extern void ImageSpaceEffect_SetTexture(ImageSpaceEffect *, int, ImageSpaceTexture *, int);
extern void ImageSpaceTexture_SetClampMode(ImageSpaceTexture *, int);
extern void BSShaderManager_GetTexture(const char *, bool, NiPointer<NiTexture> &, bool,
                          bool, bool);
extern void ImageSpaceTexture_SetTexture(ImageSpaceTexture *, NiTexture *);
extern void ImageSpaceEffect_SetEffectInputs_3(ImageSpaceEffect *, int, int, int, int, int, int,
                          int);
extern void ImageSpaceEffect_SetEffect(ImageSpaceEffect *, int, ImageSpaceEffect *,
                          ImageSpaceEffectParam *, int);

// src: PC_PDB_2019 0x142895fe0
void ImageSpaceEffectPipboyScreen::Setup(ImageSpaceManager *apManager,
                                         ImageSpaceEffectParam *) {
  SetEffectCount(1);
  NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&pTextures, 4);
  ImageSpaceEffect_SetTexture(this, 2, new ImageSpaceTexture, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
  ImageSpaceTexture *pscanlines = pTextures.data[2];
  NiPointer<NiTexture> ptex;
  BSShaderManager_GetTexture("Textures\\AnimObjects\\Pipboy\\PipboyScan.dds", true, ptex,
                false, false, false);
  spScanlineTexture = ptex;
  ImageSpaceTexture_SetTexture(pscanlines, spScanlineTexture.m_pObject);
  ImageSpaceTexture_SetClampMode(pscanlines, BSGraphics::TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T);
  ImageSpaceEffect_SetTexture(this, 3, new ImageSpaceTexture, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
  ImageSpaceTexture *pvscan = pTextures.data[3];
  BSShaderManager_GetTexture("Textures\\AnimObjects\\Pipboy\\PipboyVScan.dds", true, ptex,
                false, false, false);
  spVScanTexture = ptex;
  ImageSpaceTexture_SetTexture(pvscan, spVScanTexture.m_pObject);
  ImageSpaceTexture_SetClampMode(pvscan, BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T);

  ImageSpaceShaderParam *pparam = new ImageSpaceShaderParam;
  ImageSpaceShader *pshader =
      static_cast<ImageSpaceShader *>(apManager->pEffectList.data[155]);
  pshader->bIsActive = true;
  pshader->bEffectFlag = false;
  ImageSpaceShaderParam_ResizeConstantGroup(pparam, pshader->vertexConstants - 1, pshader->pixelConstants);
  pEffectParamList.SetAt(0, pparam);
  ImageSpaceEffect_SetEffectInputs_3(this, 0, 1, 2, 3, BSGraphics::TEXTURE_FILTER_MODE_BILERP, BSGraphics::TEXTURE_FILTER_MODE_TRILERP, BSGraphics::TEXTURE_FILTER_MODE_TRILERP);
  ImageSpaceEffect_SetEffect(this, 0, pshader, pparam, 0);
}

// @f4 0x142b4eb10  bsshader/ImageSpaceEffectPipboyScreen.cpp:23
namespace ns_init_fPAEffectColorB {
// src: PC_PDB_2019 0x142b4eb10: fPAEffectColorB. One definition, two functions: its dynamic initializer 0x142b4eb10 and its atexit
// destructor 0x142c0b320.
SettingT<INISettingCollection> fPAEffectColorB("fPAEffectColorB:Pipboy", 0.41f);
}   // namespace ns_init_fPAEffectColorB

// @f4 0x142c0b320
// src: PC_PDB_2019 0x142b4eb10: fPAEffectColorB. One definition, two functions: its dynamic initializer 0x142b4eb10 and its atexit
// destructor 0x142c0b320.
SettingT<INISettingCollection> fPAEffectColorB("fPAEffectColorB:Pipboy", 0.41f);

// @f4 0x142c0b360
// src: PC_PDB_2019 0x142b4eb80: fPAEffectColorG. One definition, two functions: its dynamic initializer 0x142b4eb80 and its atexit
// destructor 0x142c0b360.
SettingT<INISettingCollection> fPAEffectColorG("fPAEffectColorG:Pipboy", 0.82f);

// @f4 0x142c0b3e0
// src: PC_PDB_2019 0x142b4ec60: fPipboyEffectColorB. One definition, two functions: its dynamic initializer 0x142b4ec60 and its atexit
// destructor 0x142c0b3e0.
SettingT<INIPrefSettingCollection> fPipboyEffectColorB("fPipboyEffectColorB:Pipboy", 0.09f);

// @f4 0x142c0b420
// src: PC_PDB_2019 0x142b4ecd0: fPipboyEffectColorG. One definition, two functions: its dynamic initializer 0x142b4ecd0 and its atexit
// destructor 0x142c0b420.
SettingT<INIPrefSettingCollection> fPipboyEffectColorG("fPipboyEffectColorG:Pipboy", 1.0f);

// @f4 0x142c0b460
// src: PC_PDB_2019 0x142b4ed40: fPipboyEffectColorR. One definition, two functions: its dynamic initializer 0x142b4ed40 and its atexit
// destructor 0x142c0b460.
SettingT<INIPrefSettingCollection> fPipboyEffectColorR("fPipboyEffectColorR:Pipboy", 0.08f);
