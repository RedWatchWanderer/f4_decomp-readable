// Functions of bsmenu/BSScaleformManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include <math.h>
#include <cmath>

// @f4 0x142111210
namespace ns_BSScaleformManager_InitMovieViewport {
namespace Scaleform {
template <class T> struct Rect {
  T Left, Top, Right, Bottom;
};
namespace GFx {
struct Viewport {
  int BufferWidth, BufferHeight;
  int Left, Top, Width, Height;
  int ScissorLeft, ScissorTop, ScissorWidth, ScissorHeight;
  unsigned Flags;
  float Scale, AspectRatio;
  Viewport(int bw, int bh, int left, int top, int w, int h)
      : BufferWidth(bw), BufferHeight(bh), Left(left), Top(top), Width(w),
        Height(h) {
    // Q14: assignment order chosen to match the game's store order
    Flags = 0;
    ScissorHeight = 0;
    ScissorWidth = 0;
    ScissorTop = 0;
    ScissorLeft = 0;
    AspectRatio = 1.0f;
    Scale = 1.0f;
  }
};
class Movie {
public:
  virtual void Slot00();
  virtual void Slot01();
  virtual void Slot02();
  virtual void Slot03();
  virtual void Slot04();
  virtual void Slot05();
  virtual void Slot06();
  virtual void Slot07();
  virtual void Slot08();
  virtual void Slot09();
  virtual void Slot10();
  virtual void Slot11();
  virtual void SetViewport(const Viewport &viewDesc);
  virtual void Slot13();
  virtual void Slot14();
  virtual void Slot15();
  virtual void Slot16();
  virtual void Slot17();
  virtual void Slot18();
  virtual void Slot19();
  virtual void SetSafeRect(const Rect<float> &rect);
};
} // namespace GFx
} // namespace Scaleform

struct NiRect {
  float left, right, top, bottom;
};

extern unsigned BSGraphics_gState_uiBackBufferWidth, BSGraphics_gState_uiBackBufferHeight;
extern unsigned char BSGraphics_gState_bLetterbox;
extern NiRect BSShaderManager_kFramebufferViewport;
extern SettingT<INISettingCollection> fSafeZoneX_2, fSafeZoneY_2, fSafeZoneXWide_2,
    fSafeZoneYWide_2, fSafeZoneXWide16x10_2, fSafeZoneYWide16x10_2;

static const float fTolerance = 0.0001f;
static __forceinline float SafeZone(float fAspect,
                                    const SettingT<INISettingCollection> &narrow,
                                    const SettingT<INISettingCollection> &wide,
                                    const SettingT<INISettingCollection> &ratio16x10) {
  if (fAspect > 1.3333334f) {
    if (fTolerance >= fabsf(1.6f - fAspect))
      return ratio16x10.uValue.f;
    return wide.uValue.f;
  }
  return narrow.uValue.f;
}

class BSScaleformManager {
public:
  void InitMovieViewport(Scaleform::GFx::Movie &arMovie, float afDynamicWidthRatio,
                         float afDynamicHeightRatio);
};

// src: PC_PDB_2019 0x142111210
void BSScaleformManager::InitMovieViewport(Scaleform::GFx::Movie &arMovie,
                                           float afDynamicWidthRatio,
                                           float afDynamicHeightRatio) {
  unsigned uiHeight = BSGraphics_gState_uiBackBufferHeight;
  float fWidth = (float)BSGraphics_gState_uiBackBufferWidth;
  int iWidth = (int)(fWidth * afDynamicWidthRatio);
  float fHeight = (float)uiHeight;
  int iHeight = (int)(fHeight * afDynamicHeightRatio);
  unsigned uiTop = 0;
  if (BSGraphics_gState_bLetterbox) {
    iHeight = (int)((BSShaderManager_kFramebufferViewport.top - BSShaderManager_kFramebufferViewport.bottom) * (float)iHeight);
    uiTop = (uiHeight - iHeight) >> 1;
  }
  float fRight = (float)iWidth;
  float fBottom = (float)iHeight;
  float fAspect = fWidth / fHeight;
  float fLeft = SafeZone(fAspect, fSafeZoneX_2, fSafeZoneXWide_2, fSafeZoneXWide16x10_2);
  float fTop = SafeZone(fAspect, fSafeZoneY_2, fSafeZoneYWide_2, fSafeZoneYWide16x10_2);
  Scaleform::Rect<float> safeRect = {fLeft, fTop, fRight - fLeft,
                                     fBottom - fTop};
  arMovie.SetSafeRect(safeRect);
  Scaleform::GFx::Viewport viewDesc(iWidth, iHeight, 0, uiTop, iWidth, iHeight);
  arMovie.SetViewport(viewDesc);
}
}   // namespace ns_BSScaleformManager_InitMovieViewport

// @f4 0x142113480
namespace ns_Scaleform_Render_Matrix2x4_float_GetXScale {
// Reasoned: the length of the (x, z) part of a vector (x at 0x00, z at 0x10).
struct Scaleform_Render_Matrix2x4_float_GetXScale_Vector
{
    float Scaleform_Render_Matrix2x4_float_GetXScale() const;

    float x;        // 0x00
    float unk04[3];
    float z;        // 0x10
};

float Scaleform_Render_Matrix2x4_float_GetXScale_Vector::Scaleform_Render_Matrix2x4_float_GetXScale() const
{
    return sqrtf(x * x + z * z);
}
}   // namespace ns_Scaleform_Render_Matrix2x4_float_GetXScale

// @f4 0x1421134a0
namespace ns_Scaleform_Render_Matrix2x4_float_GetYScale {
struct Scaleform_Render_Matrix2x4_float_GetYScale_Struct {
    float val0;
    float val1;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    float val2;
};

float Scaleform_Render_Matrix2x4_float_GetYScale(Scaleform_Render_Matrix2x4_float_GetYScale_Struct* self)
{
    float a = self->val1 * self->val1;
    float b = self->val2 * self->val2;
    return sqrtf(a + b);
}
}   // namespace ns_Scaleform_Render_Matrix2x4_float_GetYScale

// @f4 0x142b154f0
namespace ns_init_ISQRT_ADDITIVE_CONSTANT_BSScaleformManager {
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_BSScaleformManager;

void init_ISQRT_ADDITIVE_CONSTANT_BSScaleformManager()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_BSScaleformManager = result;
}
}   // namespace ns_init_ISQRT_ADDITIVE_CONSTANT_BSScaleformManager

// @f4 0x142b15510
namespace ns_init_ISQRT_FACTOR_BSScaleformManager {
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_BSScaleformManager;

void init_ISQRT_FACTOR_BSScaleformManager()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_BSScaleformManager = result;
}
}   // namespace ns_init_ISQRT_FACTOR_BSScaleformManager
