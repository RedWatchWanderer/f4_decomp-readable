// Functions of bsshader/ImageSpaceEffectDepthOfField in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>
#include "Setting.h"
#include <new>

// @f4 0x1428d0750
namespace ns_ImageSpaceEffectDepthOfField_ctor {
template <class T>
class NiTMallocInterface
{
public:
    static T* Allocate(unsigned int uiNumElements);
    static void Deallocate(T* pArray);
};

template <class T, class TAlloc>
class NiTArray
{
public:
    NiTArray(unsigned int uiMaxSize = 0, unsigned int uiGrowBy = 1)
    {
        m_usMaxSize = (unsigned short)uiMaxSize;
        m_usGrowBy = (unsigned short)uiGrowBy;
        m_usSize = 0;
        m_usESize = 0;
        if (m_usMaxSize > 0)
            m_pBase = TAlloc::Allocate(m_usMaxSize);
        else
            m_pBase = 0;
    }
    virtual ~NiTArray();
    void SetSize(unsigned int uiSize);

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

template <class T>
class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> >
{
public:
    NiTPrimitiveArray(unsigned int uiMaxSize = 0, unsigned int uiGrowBy = 1)
        : NiTArray<T, NiTMallocInterface<T> >(uiMaxSize, uiGrowBy)
    {
    }
};

class ImageSpaceTexture
{
public:
    ImageSpaceTexture()
        : bAcquiredTarget(false), pTexture(0), iRenderTarget(-1), iDepthTarget(-1), iStencilTarget(-1),
          eFilterMode(0), eClampMode(0), bIsRenderTarget(false)
    {
    }

    bool bAcquiredTarget;
    void* pTexture;
    int iRenderTarget;
    int iDepthTarget;
    int iStencilTarget;
    int eFilterMode;
    int eClampMode;
    bool bIsRenderTarget;
};

class ImageSpaceEffect
{
public:
    ImageSpaceEffect();
    virtual ~ImageSpaceEffect();

    char cUnk08[0x38];
    NiTPrimitiveArray<ImageSpaceTexture*> kTextures;   // +0x40
    char cUnk58[0x58];
};

// src: RTTI (base class)
class ImageSpaceEffectOption : public ImageSpaceEffect
{
public:
    virtual ~ImageSpaceEffectOption();

    NiTPrimitiveArray<bool> kFlags;      // +0xb0
};

class ImageSpaceEffectDepthOfField : public ImageSpaceEffectOption
{
public:
    ImageSpaceEffectDepthOfField();
    virtual ~ImageSpaceEffectDepthOfField();
    void DoStandard();

    ImageSpaceTexture MaskBuffer;           // +0xc8
    ImageSpaceTexture pBufferA[3];          // +0xf0
    bool UseFog;                            // +0x168
};

// src: PC_PDB_2019 0x1428d0750
ImageSpaceEffectDepthOfField::ImageSpaceEffectDepthOfField() : UseFog(false)
{
    kTextures.SetSize(6);
    kFlags.SetSize(5);
    DoStandard();
}
}   // namespace ns_ImageSpaceEffectDepthOfField_ctor

// @f4 0x1428d0a40
namespace ns_ImageSpaceEffectDepthOfField_Setup {
class MemoryManager {
public:
  void *Allocate(size_t, unsigned, bool);
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager *, unsigned *);

class ImageSpaceEffectParam {};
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

  void SetAt(unsigned short index, const T &value) {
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
  char textureAndOutputState[88];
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

class ImageSpaceEffectOption : public ImageSpaceEffect {};
class ImageSpaceEffectDepthOfField : public ImageSpaceEffectOption {
public:
  virtual void Setup(ImageSpaceManager *, ImageSpaceEffectParam *);
};
extern float fDownSample1024[];
extern void ImageSpaceShaderParam_SetBlurClearMode(ImageSpaceShaderParam *);
extern void ImageSpaceShaderParam_SetPixelConstant_int_float_int(ImageSpaceShaderParam *, int, float *, int);
extern void ImageSpaceEffect_SetEffect_int_ImageSpaceEffect_ImageSpaceEffectParam_int(ImageSpaceEffect *, int, ImageSpaceEffect *,
                          ImageSpaceEffectParam *, int);
extern void ImageSpaceEffect_SetEffectInputs_int_int_BSGraphics_TextureFilterMode(ImageSpaceEffect *, int, int, int);
extern void ImageSpaceEffect_SetEffectInputs_ImageSpaceEffect(ImageSpaceEffect *, int, int, int, int, int);
extern void ImageSpaceEffect_SetEffectInputs_ImageSpaceEffect_2(ImageSpaceEffect *, int, int, int, int, int, int,
                          int);
// src: PC_PDB_2019 0x1428d0a40
void ImageSpaceEffectDepthOfField::Setup(ImageSpaceManager *apManager,
                                         ImageSpaceEffectParam *__formal) {
  SetEffectCount(5);
  ImageSpaceShaderParam *param = new ImageSpaceShaderParam;
  ImageSpaceShaderParam_SetBlurClearMode(param);
  ImageSpaceShader *shader =
      static_cast<ImageSpaceShader *>(apManager->pEffectList.data[102]);
  ImageSpaceShaderParam_ResizeConstantGroup(param, shader->vertexConstants - 1, shader->pixelConstants);
  ImageSpaceShaderParam_SetPixelConstant_int_float_int(param, 2, fDownSample1024, 64);
  ImageSpaceEffect_SetEffect_int_ImageSpaceEffect_ImageSpaceEffectParam_int(this, 0, shader, param, 2);
  pEffectParamList.SetAt(0, param);
  ImageSpaceEffect_SetEffectInputs_int_int_BSGraphics_TextureFilterMode(this, 0, 1, 1);
  pEffectParamList.SetAt(1, 0);
  ImageSpaceEffect_SetEffectInputs_ImageSpaceEffect(this, 1, 2, 3, 0, 0);
  ImageSpaceEffect_SetEffect_int_ImageSpaceEffect_ImageSpaceEffectParam_int(this, 1, apManager->pEffectList.data[25], 0, 2);
  param = new ImageSpaceShaderParam;
  shader = static_cast<ImageSpaceShader *>(apManager->pEffectList.data[86]);
  ImageSpaceShaderParam_ResizeConstantGroup(param, shader->vertexConstants - 1, shader->pixelConstants);
  pEffectParamList.SetAt(2, param);
  ImageSpaceEffect_SetEffectInputs_ImageSpaceEffect_2(this, 2, 1, 2, 4, 0, 1, 0);
  ImageSpaceEffect_SetEffect_int_ImageSpaceEffect_ImageSpaceEffectParam_int(this, 2, shader, param, 0);
  param = new ImageSpaceShaderParam;
  shader = static_cast<ImageSpaceShader *>(apManager->pEffectList.data[87]);
  ImageSpaceShaderParam_ResizeConstantGroup(param, shader->vertexConstants - 1, shader->pixelConstants);
  pEffectParamList.SetAt(4, param);
  ImageSpaceEffect_SetEffectInputs_ImageSpaceEffect_2(this, 4, 1, 2, 4, 3, 1, 0);
  ImageSpaceEffect_SetEffect_int_ImageSpaceEffect_ImageSpaceEffectParam_int(this, 4, shader, param, 0);
}
}   // namespace ns_ImageSpaceEffectDepthOfField_Setup

// @f4 0x142b4ff70
namespace ns_init_bDoDepthOfField {
// src: PC_PDB_2019 0x142b4ff70: bDoDepthOfField. One definition, two functions: its dynamic initializer 0x142b4ff70 and its atexit
// destructor 0x142c0b9f0.
SettingT<INIPrefSettingCollection> bDoDepthOfField("bDoDepthOfField:Imagespace", true);
}   // namespace ns_init_bDoDepthOfField

// @f4 0x142c0b9f0
namespace ns_atexit_bDoDepthOfField {
// src: PC_PDB_2019 0x142b4ff70: bDoDepthOfField. One definition, two functions: its dynamic initializer 0x142b4ff70 and its atexit
// destructor 0x142c0b9f0.
SettingT<INIPrefSettingCollection> bDoDepthOfField("bDoDepthOfField:Imagespace", true);
}   // namespace ns_atexit_bDoDepthOfField

// @f4 0x142c0ba30
namespace ns_atexit_fRenderDepthMaxDepth {
// src: PC_PDB_2019 0x142b4ffd0: fRenderDepthMaxDepth. One definition, two functions: its dynamic initializer 0x142b4ffd0 and its atexit
// destructor 0x142c0ba30.
SettingT<INISettingCollection> fRenderDepthMaxDepth("fRenderDepthMaxDepth:Imagespace", 10000.0f);
}   // namespace ns_atexit_fRenderDepthMaxDepth
