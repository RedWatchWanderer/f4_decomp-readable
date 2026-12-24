// Functions of bsshader/ImageSpaceEffectVatsTarget in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x142833a40
namespace ns_ImageSpaceEffectVatsTarget_ctor {
struct Object
{
	void** pVtable;
	char pad08[0xa8];
	unsigned __int64 ub0;
	unsigned __int64 ub8;
};
extern void* ImageSpaceEffectVatsTarget_vftable[];
void ImageSpaceEffect_ctor(Object* apThis);

Object* ImageSpaceEffectVatsTarget_ctor(Object* apThis)
{
	ImageSpaceEffect_ctor(apThis);
	apThis->pVtable = ImageSpaceEffectVatsTarget_vftable;
	apThis->ub0 = 0;
	apThis->ub8 = 0;
	return apThis;
}
}   // namespace ns_ImageSpaceEffectVatsTarget_ctor

// @f4 0x142833a80
namespace ns_ImageSpaceEffectVatsTarget_dtor {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long refCount; // 0x08
};

struct Owned
{
    virtual ~Owned();
};

// src: Gamebryo (NiTArray)
struct ObjectArray
{
    void SetAt(uint16_t index, Owned* element)
    {
        if (index >= highWater)
        {
            highWater = index + 1;
            if (element)
            {
                ++count;
            }
        }
        else if (element)
        {
            if (!items[index])
            {
                ++count;
            }
        }
        else if (items[index])
        {
            --count;
        }
        items[index] = element;
    }

    void*             vtable;    // 0x00
    Owned** items;     // 0x08
    uint16_t          capacity;  // 0x10
    uint16_t          highWater; // 0x12
    uint16_t          count;     // 0x14
    uint16_t          growBy;    // 0x16
};

// src: RTTI
struct ImageSpaceEffectVatsTarget
{
    // Only installs the vtable: the base class is constructed and destroyed by address.
    ImageSpaceEffectVatsTarget() {}
    virtual void unk00();

    void ImageSpaceEffect_dtor(); // base class destructor
    void ImageSpaceEffectVatsTarget_dtor();

    uint8_t               unk08[0x20];
    ObjectArray effects;  // 0x28
    uint8_t               unk40[0x70];
    NiRefObject*          texture0; // 0xB0
    NiRefObject*          texture1; // 0xB8
};

inline void Release(NiRefObject* object)
{
    if (object)
    {
        long count = _InterlockedDecrement(&object->refCount);
        if (count == 0)
        {
            object->DeleteThis();
        }
    }
}

// Destructor, written out by hand: deletes the first effect, releases the two textures, then destroys
// the base class.
void ImageSpaceEffectVatsTarget::ImageSpaceEffectVatsTarget_dtor()
{
    this->ImageSpaceEffectVatsTarget::ImageSpaceEffectVatsTarget();
    if (effects.items[0])
    {
        delete effects.items[0];
        effects.SetAt(0, NULL);
    }
    Release(texture1);
    Release(texture0);
    ImageSpaceEffect_dtor();
}
}   // namespace ns_ImageSpaceEffectVatsTarget_dtor

// @f4 0x142833f00
namespace ns_ImageSpaceEffectVatsTarget_UpdateParams {
struct ModeEntry {
    uint32_t width;
    uint32_t height;
    char pad[24];
};

struct Vec3f {
    float x, y, z;
};

struct RenderTarget;
struct RenderSource {
    char pad[8];
    void* unused;
};
struct ViewHolder {
    void* mode;
    RenderSource* source;
};

extern ModeEntry BSGraphics_gRenderTargetManager[];
extern float real_3f800000;
extern float BSGraphics_gRenderTargetManager_fDynamicWidthRatio;
extern float BSGraphics_gRenderTargetManager_fDynamicHeightRatio;
extern float ImageSpaceEffectVatsTarget_fVScanState;
extern float ImageSpaceEffectVatsTarget_fBrightness;
extern float fVatsEffectScanlineFrequency_uValue_str;
extern Vec3f ImageSpaceEffectVatsTarget_VatsEffectColor_Linearized;
extern Vec3f ImageSpaceEffectVatsTarget_OverrideColor_Linearized;
extern float ImageSpaceEffectVatsTarget_fBurstAmount;
extern bool ImageSpaceEffectVatsTarget_UseOverrideColor;

void ImageSpaceTexture_SetFilterMode(RenderSource* source, int flag);
int ImageSpaceTexture_GetRenderTarget(void* mode);
void ImageSpaceShaderParam_SetPixelConstant_int_float_float_float_float(void* stage, int slot, float a, float b, float c, float d);

struct ViewSetup {
    char pad0[0x30];
    void** stagePtr;
    char pad1[0x10];
    ViewHolder* holder;

    bool ImageSpaceEffectVatsTarget_UpdateParams();
};

bool ViewSetup::ImageSpaceEffectVatsTarget_UpdateParams() {
    ImageSpaceTexture_SetFilterMode(holder->source, 1);
    void* stage = *stagePtr;
    int index = ImageSpaceTexture_GetRenderTarget(holder->mode);
    float one = real_3f800000;
    uint32_t h = (uint32_t)((float)BSGraphics_gRenderTargetManager[index].height * BSGraphics_gRenderTargetManager_fDynamicHeightRatio);
    uint32_t w = (uint32_t)((float)BSGraphics_gRenderTargetManager[index].width * BSGraphics_gRenderTargetManager_fDynamicWidthRatio);
    float invH = one / (float)h;
    float invW = one / (float)w;
    ImageSpaceShaderParam_SetPixelConstant_int_float_float_float_float(stage, 0, invW, invH, 0.0f, 0.0f);
    const Vec3f* color = ImageSpaceEffectVatsTarget_UseOverrideColor ? &ImageSpaceEffectVatsTarget_OverrideColor_Linearized : &ImageSpaceEffectVatsTarget_VatsEffectColor_Linearized;
    void* stage2 = *stagePtr;
    ImageSpaceShaderParam_SetPixelConstant_int_float_float_float_float(stage2, 1, ImageSpaceEffectVatsTarget_fBurstAmount, ImageSpaceEffectVatsTarget_fVScanState, ImageSpaceEffectVatsTarget_fBrightness, fVatsEffectScanlineFrequency_uValue_str);
    ImageSpaceShaderParam_SetPixelConstant_int_float_float_float_float(stage2, 2, color->x, color->y, color->z, one);
    return true;
}
}   // namespace ns_ImageSpaceEffectVatsTarget_UpdateParams
