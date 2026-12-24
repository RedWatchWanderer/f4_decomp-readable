// Functions of bsshader/ImageSpaceEffectBlurCS in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1428d3130
namespace ns_ImageSpaceEffectBlurCS_ctor {
// The blur effect's vftable.  // src: RTTI
extern const unsigned char ImageSpaceEffectBlurCS_vftable[];

// ImageSpaceEffect's constructor.  // src: PDB 1.10.155
extern "C" void ImageSpaceEffect_ctor(void* self);

// NiTArray<ImageSpaceTexture*>::SetSize.  // src: PDB 1.10.155
extern "C" void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(void* array, unsigned int count);

// ImageSpaceEffectBlurCS object layout.  // src: PDB 1.10.155
struct ImageSpaceEffectBlurCS {
    const void* vftable;   // +0x00
    char base[0x38];       // +0x08
    char pTextures[0x70];  // +0x40
    int iRadius;           // +0xb0
    bool bBrightPass;      // +0xb4
    bool bHDRPass;         // +0xb5
    char padB6[2];         // +0xb6
    int iBlurWidth;        // +0xb8
    int iBlurHeight;       // +0xbc
};

// ImageSpaceEffectBlurCS::ImageSpaceEffectBlurCS.  // src: PDB 1.10.155
ImageSpaceEffectBlurCS* ImageSpaceEffectBlurCS_ctor(ImageSpaceEffectBlurCS* self)
{
    ImageSpaceEffect_ctor(self);
    self->vftable = ImageSpaceEffectBlurCS_vftable;
    self->iBlurWidth = 0;
    self->iBlurHeight = 0;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&self->pTextures, 4);
    self->iRadius = -1;
    self->bBrightPass = false;
    self->bHDRPass = true;
    return self;
}
}   // namespace ns_ImageSpaceEffectBlurCS_ctor

// @f4 0x1428d3180
namespace ns_ImageSpaceEffectBlurCS_dtor {
struct Object;
struct Type1_30;
class Type2_0;
class Type3_8;

struct Object
{
	void** pVtable;
	char pad08[0x28];
	Type1_30* p30;
	char pad38[0x2];
	unsigned short u3a;
	unsigned short u3c;
};

struct Type1_30
{
	Type2_0* p0;
	Type3_8* p8;
};

class Type2_0
{

public:
	virtual void V0(unsigned int);
};

class Type3_8
{

public:
	virtual void V0(unsigned int);
};

extern void* ImageSpaceEffectBlurCS_vftable[];
void ImageSpaceEffect_dtor(Object*);

void ImageSpaceEffectBlurCS_dtor(Object* apThis)
{
	apThis->pVtable = ImageSpaceEffectBlurCS_vftable;
	Type2_0* v0 = apThis->p30->p0;
	if (v0)
	{
	v0->V0(1);
	if (0 >= apThis->u3a)
	{
	apThis->u3a = 1;
	}
	else
	{
	if (apThis->p30->p0)
	{
	apThis->u3c = apThis->u3c + 0xffff;
	}
	}
	apThis->p30->p0 = 0;
	}
	Type3_8* v1 = apThis->p30->p8;
	if (v1)
	{
	v1->V0(1);
	if (1 >= apThis->u3a)
	{
	apThis->u3a = 2;
	}
	else
	{
	if (apThis->p30->p8)
	{
	apThis->u3c = apThis->u3c + 0xffff;
	}
	}
	apThis->p30->p8 = 0;
	}
	ImageSpaceEffect_dtor(apThis);
}
}   // namespace ns_ImageSpaceEffectBlurCS_dtor

// @f4 0x1428d3520
namespace ns_ImageSpaceEffectBlurCS_UpdateParams {
// src: PC_PDB_2019 (class name)
class ImageSpaceTexture {
public:
    void GetDimensions(int& aiWidth, int& aiHeight) const;
};

// src: PC_PDB_2019 (class name)
class ImageSpaceShaderParam {
public:
    void SetBlurClearMode();
    void SetPixelConstant(int aiIndex, float afX, float afY, float afZ, float afW);

    uint8_t unk00[0x80];
    int iDispatchX;
    int iDispatchY;
};

// src: PC_PDB_2019 (class name)
class ImageSpaceEffectParam;

extern float ImageSpaceEffectBlurCS_fBrightPassThresh;   // blur setting
extern float ImageSpaceEffectBlurCS_fBrightPassOffset;   // blur setting

// src: PC_PDB_2019 (class name)
class ImageSpaceEffectBlurCS {
public:
    virtual bool UpdateParams(ImageSpaceEffectParam* apParam);

    uint8_t unk08[0x30 - 0x08];
    ImageSpaceShaderParam** pShaderParams;   // BSTArray data
    uint8_t unk38[0x48 - 0x38];
    ImageSpaceTexture** pTextures;           // BSTArray data
};

// src: PC_PDB_2019 0x1428d3520
bool ImageSpaceEffectBlurCS::UpdateParams(ImageSpaceEffectParam* apParam)
{
    int iwidth;
    int iheight;
    pTextures[2]->GetDimensions(iwidth, iheight);
    const float fWidth = static_cast<float>(iwidth);
    const float fHeight = static_cast<float>(iheight);

    ImageSpaceShaderParam* param = pShaderParams[0];
    param->SetBlurClearMode();
    param->SetPixelConstant(1, ImageSpaceEffectBlurCS_fBrightPassThresh, ImageSpaceEffectBlurCS_fBrightPassOffset, 0.0f, 0.0f);
    const float fInvHeight = 1.0f / fHeight;
    param->SetPixelConstant(2, 0.0f, fInvHeight, 0.0f, 0.0f);
    const float fInvWidth = 1.0f / fWidth;
    param->SetPixelConstant(0, static_cast<float>(iwidth), static_cast<float>(iheight), fInvWidth, fInvHeight);
    param->iDispatchX = iwidth;
    param->iDispatchY = 1;

    param = pShaderParams[1];
    param->SetBlurClearMode();
    param->SetPixelConstant(1, fInvWidth, 0.0f, 0.0f, 0.0f);
    param->SetPixelConstant(0, static_cast<float>(iwidth), static_cast<float>(iheight), fInvWidth, fInvHeight);
    param->iDispatchX = 1;
    param->iDispatchY = iheight;
    return false;
}
}   // namespace ns_ImageSpaceEffectBlurCS_UpdateParams

// @f4 0x1428d36e0
namespace ns_ImageSpaceEffectBlurCS_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void ImageSpaceEffectBlurCS_dtor(void*, int);

void* ImageSpaceEffectBlurCS_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    ImageSpaceEffectBlurCS_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_ImageSpaceEffectBlurCS_scalar_deleting_dtor

// @f4 0x1428d3740
namespace ns_ImageSpaceEffectBlurCS_SetBlurHeight {
struct Obj {
    char m_pad_0x0[0xbc];
    int m_value;
};

void ImageSpaceEffectBlurCS_SetBlurHeight(Obj* self, int v) { self->m_value = v; }
}   // namespace ns_ImageSpaceEffectBlurCS_SetBlurHeight

// @f4 0x1428d3750
namespace ns_ImageSpaceEffectBlurCS_SetBlurWidth {
struct Obj {
    char m_pad_0x0[0xb8];
    int m_value;
};

void ImageSpaceEffectBlurCS_SetBlurWidth(Obj* self, int v) { self->m_value = v; }
}   // namespace ns_ImageSpaceEffectBlurCS_SetBlurWidth

// @f4 0x1428d3760
namespace ns_ImageSpaceEffectBlurCS_SetBrightPass {
struct Obj {
    char m_pad_0x0[0xb4];
    unsigned char m_value;
};

void ImageSpaceEffectBlurCS_SetBrightPass(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace ns_ImageSpaceEffectBlurCS_SetBrightPass

// @f4 0x1428d3770
namespace ns_ImageSpaceEffectBlurCS_SetHDRPass {
struct Obj {
    char m_pad_0x0[0xb5];
    unsigned char m_value;
};

void ImageSpaceEffectBlurCS_SetHDRPass(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace ns_ImageSpaceEffectBlurCS_SetHDRPass

// @f4 0x1428d3780
namespace ns_ImageSpaceEffectBlurCS_SetRadius {
struct Obj {
    char m_pad_0x0[0xb0];
    int m_value;
};

void ImageSpaceEffectBlurCS_SetRadius(Obj* self, int v) { self->m_value = v; }
}   // namespace ns_ImageSpaceEffectBlurCS_SetRadius
