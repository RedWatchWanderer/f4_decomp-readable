// Functions of bsshader/shaders/BSBloodSplatterShader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <stdint.h>
#include "NiRefObject.h"
#include "BSTArray.h"

// @f4 0x142832b20
namespace ns_BSBloodSplatterShader_ctor {
// src: PC_PDB_2019 0x142832b20 (declaration types; members are read and written at byte offsets)
// BSBloodSplatterShader::BSBloodSplatterShader(void) (symbols file); callees BSShader::BSShader(char const *),
// BSShaderManager::GetTexture; the strings "BloodSplatter" and "Textures\Blood\FXBloodFlare.dds" in the executable

class NiTexture;

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

// src: RTTI
class BSReloadShaderI
{
public:
    virtual void ReloadShaders(void* a_stream) = 0;
};

// src: RTTI
class BSShader : public NiRefObject, public BSReloadShaderI
{
public:
    BSShader(const char* a_name);
    virtual ~BSShader();

    int32_t m_type;               // 18
};

class BSShaderManager
{
public:
    static void GetTexture(const char* a_path, bool a_demand, NiPointer<NiTexture>& a_texture, bool a_flag1, bool a_flag2, bool a_flag3) throw();
};

// src: RTTI
class BSBloodSplatterShader : public BSShader
{
public:
    BSBloodSplatterShader();
    virtual ~BSBloodSplatterShader();
};

extern BSBloodSplatterShader* BSBloodSplatterShader_pInstance;      // the shader instance
extern NiPointer<NiTexture> BSBloodSplatterShader_spDefaultFlareTexture;        // the blood flare texture
extern float BSBloodSplatterShader_LightLoc;
extern float BSBloodSplatterShader_LightLoc_g;
extern float BSBloodSplatterShader_LightLoc_b;
extern float BSBloodSplatterShader_LightLoc_a;

BSBloodSplatterShader::BSBloodSplatterShader() : BSShader("BloodSplatter")
{
    m_type = 9;
    BSBloodSplatterShader_LightLoc = 0.9f;
    BSBloodSplatterShader_LightLoc_g = 0.9f;
    BSBloodSplatterShader_LightLoc_b = 0.0f;
    BSBloodSplatterShader_LightLoc_a = 0.1f;
    BSShaderManager::GetTexture("Textures\\Blood\\FXBloodFlare.dds", true, BSBloodSplatterShader_spDefaultFlareTexture, false, false, false);
    BSBloodSplatterShader_pInstance = this;
}
}   // namespace ns_BSBloodSplatterShader_ctor

// @f4 0x142832bc0
namespace ns_BSBloodSplatterShader_dtor {
extern "C" void* BSBloodSplatterShader_vftable;
extern "C" void* BSBloodSplatterShader_vftable_2;
extern "C" void* BSBloodSplatterShader_pInstance;
extern "C" void* BSBloodSplatterShader_spDefaultFlareTexture;
extern "C" void BSShader_dtor(void* self);

struct RefCounted {
    void* vtable;
    volatile long refCount;
};

struct BSBloodSplatterShader {
    void* vtable;
    uint64_t unk08;
    void* vtable10;
};

extern "C" void BSBloodSplatterShader_dtor(BSBloodSplatterShader* self)
{
    self->vtable = &BSBloodSplatterShader_vftable;
    self->vtable10 = &BSBloodSplatterShader_vftable_2;
    RefCounted* p = static_cast<RefCounted*>(BSBloodSplatterShader_spDefaultFlareTexture);
    BSBloodSplatterShader_pInstance = nullptr;
    if (p != nullptr) {
        BSBloodSplatterShader_spDefaultFlareTexture = nullptr;
        if (_InterlockedDecrement(&p->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(p);
            reinterpret_cast<void(*)(void*)>(vt[1])(p);
        }
    }
    BSShader_dtor(self);
}
}   // namespace ns_BSBloodSplatterShader_dtor

// @f4 0x142832c20
namespace ns_BSBloodSplatterShader_RestoreTechnique {
struct BloodSplatterShaderState {
    uint32_t dirtyFlags;
    char unknown0[0xa4];
    uint32_t renderMode;
    char unknown1[0x1c];
    uint32_t samplerMode;

    void SetSamplerMode(uint32_t mode)
    {
        if (samplerMode != mode) {
            dirtyFlags |= 0x10;
            samplerMode = mode;
        }
    }

    void SetRenderMode(uint32_t mode)
    {
        if (renderMode != mode) {
            dirtyFlags |= 4;
            renderMode = mode;
        }
    }
};

struct BloodSplatterShaderContext {
    char unknown[0x1b70];
    BloodSplatterShaderState state;
};

extern __declspec(thread) BloodSplatterShaderContext* BSGraphics_pCurContext;
extern BloodSplatterShaderContext* BSGraphics_pDefaultContext;

struct BSBloodSplatterShader {
    void RestoreTechnique();
};

void BSShader_EndTechnique(BSBloodSplatterShader* shader);

void BSBloodSplatterShader::RestoreTechnique()
{
    BloodSplatterShaderContext* context = BSGraphics_pCurContext;
    BloodSplatterShaderState& samplerState = context ? context->state : BSGraphics_pDefaultContext->state;
    samplerState.SetSamplerMode(0);

    context = BSGraphics_pCurContext;
    BloodSplatterShaderState& renderState = context ? context->state : BSGraphics_pDefaultContext->state;
    renderState.SetRenderMode(3);

    BSShader_EndTechnique(this);
}
}   // namespace ns_BSBloodSplatterShader_RestoreTechnique

// @f4 0x142832cb0
namespace ns_BSBloodSplatterShader_SetupTechnique {
struct Texture;

struct RendererState {
  unsigned int dirtyFlags;  // +0x00
  unsigned int reserved04[5];
  unsigned int dirtyFlags2;  // +0x18
  unsigned int reserved1c[35];
  unsigned int stateA8;  // +0xa8
  unsigned int reservedAc[7];
  unsigned int stateC8;  // +0xc8
  unsigned int reservedCc[168];
  unsigned int state36C;  // +0x36c
  unsigned int reserved370[15];
  unsigned int state3AC;  // +0x3ac
};

struct RendererGlobals {
  char reserved[0x1b70];
  RendererState state;
};

struct ThreadData {
  RendererGlobals* renderer;
};

extern __declspec(thread) ThreadData BSGraphics_pCurContext;

extern RendererGlobals* BSGraphics_pDefaultContext;
extern int BSBloodSplatterShader_iAdaptedLightRenderTarget;
extern char BSGraphics_gRenderTargetManager;
extern char BSGraphics_gRenderer;
struct TexHolder {
  char reserved[0x38];
  Texture* texture;
};
extern TexHolder* BSGraphics_gState_pDefaultHeightMap_m_pObject;

unsigned int BSBloodSplatterShaderMacros_GetVertexShaderID(unsigned int pass);
unsigned int BSBloodSplatterShaderMacros_GetPixelShaderID(unsigned int pass);
void BSGraphics_Renderer_SetTexture_u_int_BSGraphics_Texture(void* renderer, unsigned int slot, Texture* tex);
void BSGraphics_RenderTargetManager_SetTextureRenderTarget_u_int_int_bool(void* mgr, unsigned int a, int b, bool c);

struct BSShader {
  virtual ~BSShader();
  virtual void Reserved1();
  virtual bool SetupTechnique(unsigned int auiCurrentPass);
  char reserved[0x118 - 8];
 protected:
  bool BeginTechnique(unsigned int a, unsigned int b, unsigned int c, unsigned int d);
};

struct BSBloodSplatterShader : BSShader {
  unsigned int uiCurrentTechniqueID;
  virtual bool SetupTechnique(unsigned int auiCurrentPass);
};

inline RendererState& GetState() {
  RendererGlobals* g = BSGraphics_pCurContext.renderer;
  if (g) return g->state;
  return BSGraphics_pDefaultContext->state;
}

// src: PC_PDB_2019 0x142832cb0
bool BSBloodSplatterShader::SetupTechnique(unsigned int auiCurrentPass) {
  unsigned int zero = 0;
  unsigned int vs = BSBloodSplatterShaderMacros_GetVertexShaderID(auiCurrentPass);
  unsigned int ps = BSBloodSplatterShaderMacros_GetPixelShaderID(auiCurrentPass);
  bool ok = BeginTechnique(vs, 0, 0, ps);
  if (ok) {
    if (auiCurrentPass == 0) {
      RendererState& s = GetState();
      if (s.stateC8 != 3) {
        s.dirtyFlags |= 0x10;
        s.stateC8 = 3;
      }
      RendererState& t = GetState();
      if (t.stateA8) {
        t.stateA8 = zero;
        t.dirtyFlags |= 4;
      }
    } else if (auiCurrentPass == 1) {
      int targetCount = BSBloodSplatterShader_iAdaptedLightRenderTarget;
      if (targetCount > 0) {
        BSGraphics_RenderTargetManager_SetTextureRenderTarget_u_int_int_bool(&BSGraphics_gRenderTargetManager, auiCurrentPass + 2, targetCount, false);
      } else {
        Texture* tex = BSGraphics_gState_pDefaultHeightMap_m_pObject ? BSGraphics_gState_pDefaultHeightMap_m_pObject->texture : 0;
        BSGraphics_Renderer_SetTexture_u_int_BSGraphics_Texture(&BSGraphics_gRenderer, 3, tex);
      }
      RendererState& s = GetState();
      if (s.state36C != zero) {
        s.dirtyFlags2 |= 8;
        s.state36C = zero;
      }
      if (s.state3AC != 1) {
        s.dirtyFlags2 |= 8;
        s.state3AC = 1;
      }
      RendererState& u = GetState();
      if (u.stateC8 != 5) {
        u.dirtyFlags |= 0x10;
        u.stateC8 = 5;
      }
      RendererState& v = GetState();
      if (v.stateA8 != zero) {
        v.stateA8 = zero;
        v.dirtyFlags |= 4;
      }
    }
    uiCurrentTechniqueID = auiCurrentPass;
  }
  return ok;
}
}   // namespace ns_BSBloodSplatterShader_SetupTechnique

// @f4 0x142b4bcc0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSBloodSplatterShader {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSBloodSplatterShader();

void init_BSResource_StreamerTraits_MaxKeyValue_BSBloodSplatterShader()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSBloodSplatterShader);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSBloodSplatterShader

// @f4 0x142b4bcd0
namespace ns_init_BSBloodSplatterShader_spDefaultFlareTexture {
void atexit_atonexit(void (*)());
void atexit_BSBloodSplatterShader_spDefaultFlareTexture();

void init_BSBloodSplatterShader_spDefaultFlareTexture()
{
    atexit_atonexit(atexit_BSBloodSplatterShader_spDefaultFlareTexture);
}
}   // namespace ns_init_BSBloodSplatterShader_spDefaultFlareTexture

// @f4 0x142c093f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSBloodSplatterShader {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSBloodSplatterShader()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSBloodSplatterShader

// @f4 0x142c09400
namespace ns_atexit_BSBloodSplatterShader_spDefaultFlareTexture {
struct RefObject
{
    virtual ~RefObject();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject* BSBloodSplatterShader_spDefaultFlareTexture;

void atexit_BSBloodSplatterShader_spDefaultFlareTexture()
{
    RefObject* object = BSBloodSplatterShader_spDefaultFlareTexture;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace ns_atexit_BSBloodSplatterShader_spDefaultFlareTexture
