// Functions of bsshader/ImageSpaceEffectRefraction in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "fields/ImageSpaceEffectRefraction.h"

// @f4 0x1428d0320
namespace ns_ImageSpaceEffectRefraction_ctor {
#pragma pack(push, 1)
struct Object
{
	void** pVtable;
	char pad08[0xa8];
	unsigned char ub0;
	char padb1[0x7];
	unsigned __int64 ub8;
	unsigned __int64 uc0;
	unsigned int uc8;
	unsigned __int64 ucc;
	unsigned char ud4;
};
#pragma pack(pop)
void ImageSpaceEffect_ctor(Object* apThis);
extern void* ImageSpaceEffectRefraction_vftable[];

Object* ImageSpaceEffectRefraction_ctor(Object* apThis)
{
	ImageSpaceEffect_ctor(apThis);
	apThis->pVtable = ImageSpaceEffectRefraction_vftable;
	apThis->ub0 = 0;
	apThis->ub8 = 0;
	apThis->ucc = 0;
	apThis->ud4 = 0;
	apThis->uc0 = 0xffffffffffffffff;
	apThis->uc8 = 0xffffffff;
	return apThis;
}
}   // namespace ns_ImageSpaceEffectRefraction_ctor

// @f4 0x1428d0380
namespace ns_ImageSpaceEffectRefraction_dtor {
struct Object;
struct Type1_30;
class Type2_0;

struct Memberb0_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x28];
	Type1_30* p30;
	char pad38[0x2];
	unsigned short u3a;
	unsigned short u3c;
	char pad3e[0x72];
	Memberb0_Object kb0;
};

struct Type1_30
{
	Type2_0* p0;
};

class Type2_0
{

public:
	virtual void V0(unsigned int);
};

extern void* ImageSpaceEffectRefraction_vftable[];
unsigned __int64 ImageSpaceTexture_GetTexture(void*);
void ImageSpaceTexture_ClearTexture(void*);
void ImageSpaceTexture_dtor(void*);
void ImageSpaceEffect_dtor(Object*);

void ImageSpaceEffectRefraction_dtor(Object* apThis)
{
	apThis->pVtable = ImageSpaceEffectRefraction_vftable;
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
	unsigned __int64 kb02 = ImageSpaceTexture_GetTexture(&apThis->kb0);
	if (kb02)
	{
	ImageSpaceTexture_ClearTexture(&apThis->kb0);
	}
	ImageSpaceTexture_dtor(&apThis->kb0);
	ImageSpaceEffect_dtor(apThis);
}
}   // namespace ns_ImageSpaceEffectRefraction_dtor

// @f4 0x1428d0590
namespace ns_ImageSpaceEffectRefraction_Render {
// src: PC_PDB_2019 0x1428d0590 (declaration types; members are read and written at byte offsets)

extern uint8_t ImageSpaceEffectRefraction_bClearedNormalsTexture;
extern uint8_t ImageSpaceEffectRefraction_bActive;
void ImageSpaceEffect_SetTexture(uint8_t*, int32_t, uint8_t*, int32_t);

void ImageSpaceEffectRefraction_Render(uint8_t* self, uint8_t* apGeometry, uint8_t* apParam)
{
    uint64_t v0;
    uint64_t t0;
    uint64_t r1;
    uint64_t t2;
    uint64_t t3;
    if ((*(uint8_t *)&((fields::ImageSpaceEffectRefraction *)self)->bParamsChanged != (uint8_t)0x0)) {
        t0 = *(uint64_t*)(self);
        r1 = ((uint64_t (*)(uint8_t*, uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t0 + 0x48))(self, apParam);
        *(uint8_t *)&((fields::ImageSpaceEffectRefraction *)self)->bParamsChanged = (uint8_t)r1;
    }
    if ((*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t *)&((fields::ImageSpaceEffectRefraction *)self)->pEffectList_m_pBase) != (uint64_t)0)) {
        v0 = (*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t *)&((fields::ImageSpaceEffectRefraction *)self)->pEffectList_m_pBase) + 0xfffffffffffffee8ull);
    } else {
        v0 = 0;
    }
    t2 = *(uint64_t *)&((fields::ImageSpaceEffectRefraction *)self)->pEffectParamList_m_pBase;
    t3 = *(uint64_t*)((uint8_t*)(uint8_t*)t2);
    ImageSpaceEffect_SetTexture((uint8_t*)(v0 + (uint64_t)0x118), 0, (uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t *)&((fields::ImageSpaceEffectRefraction *)self)->pTextures_m_pBase), 0);
    ImageSpaceEffect_SetTexture((uint8_t*)(v0 + (uint64_t)0x118), 1, (uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t *)&((fields::ImageSpaceEffectRefraction *)self)->pTextures_m_pBase + 0x8), 1);
    ImageSpaceEffect_SetTexture((uint8_t*)(v0 + (uint64_t)0x118), (int32_t)(0 + 2), (self + 0xb0), 0);
    ((void (*)(uint64_t, uint8_t*, uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)(v0 + (uint64_t)0x118)) + 0x8))((v0 + (uint64_t)0x118), apGeometry, t3);
    ImageSpaceEffect_SetTexture((uint8_t*)(v0 + (uint64_t)0x118), 0, 0, 0);
    ImageSpaceEffect_SetTexture((uint8_t*)(v0 + (uint64_t)0x118), (int32_t)(0 + 1), 0, 0);
    ImageSpaceEffect_SetTexture((uint8_t*)(v0 + (uint64_t)0x118), (int32_t)(0 + 2), 0, 0);
    ImageSpaceEffectRefraction_bClearedNormalsTexture = (uint8_t)0x0;
    ImageSpaceEffectRefraction_bActive = (uint8_t)0x0;
}
}   // namespace ns_ImageSpaceEffectRefraction_Render

// @f4 0x1428d0690
namespace ns_ImageSpaceEffectRefraction_UpdateParams {
struct Settings {
    char pad00[0x50];
    float a;  // 50
    float b;  // 54
    float c;  // 58
    float d;  // 5C
};
extern Settings* ImageSpaceManager_pInstance;
struct Object {
    char pad00[0x30];
    void** target;  // 30
};
void ImageSpaceShaderParam_SetPixelConstant_2(void* shader, int index, float x, float y, float z, float w);

// Sets constant 0 of the target from the four settings at +0x50 of 0x1467220e8; true.
bool ImageSpaceEffectRefraction_UpdateParams(Object* object)
{
    Settings* settings = ImageSpaceManager_pInstance;
    ImageSpaceShaderParam_SetPixelConstant_2(*object->target, 0, settings->a, settings->b, settings->c, settings->d);
    return true;
}
}   // namespace ns_ImageSpaceEffectRefraction_UpdateParams

// @f4 0x1428d06d0
namespace ns_ImageSpaceEffectRefraction_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void ImageSpaceEffectRefraction_dtor(void*, int);

void* ImageSpaceEffectRefraction_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    ImageSpaceEffectRefraction_dtor(apArg1, apArg2);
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
}   // namespace ns_ImageSpaceEffectRefraction_scalar_deleting_dtor

// @f4 0x1428d0740
namespace ns_ImageSpaceEffectRefraction_IsActive {
extern uint8_t ImageSpaceEffectRefraction_bActive;

uint32_t ImageSpaceEffectRefraction_IsActive()
{
    return ImageSpaceEffectRefraction_bActive;
}
}   // namespace ns_ImageSpaceEffectRefraction_IsActive

// @f4 0x142b4fef0
namespace ns_init_ImageSpaceEffectRefraction_kRenderNormalScreenSpaceBoundMax {
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern float ImageSpaceEffectRefraction_kRenderNormalScreenSpaceBoundMax;
extern float ImageSpaceEffectRefraction_kRenderNormalScreenSpaceBoundMax_y;
extern float ImageSpaceEffectRefraction_kRenderNormalScreenSpaceBoundMax_z;

void init_ImageSpaceEffectRefraction_kRenderNormalScreenSpaceBoundMax()
{
    ImageSpaceEffectRefraction_kRenderNormalScreenSpaceBoundMax = NiPoint3_ZERO;
    ImageSpaceEffectRefraction_kRenderNormalScreenSpaceBoundMax_y = NiPoint3_ZERO_y;
    ImageSpaceEffectRefraction_kRenderNormalScreenSpaceBoundMax_z = NiPoint3_ZERO_z;
}
}   // namespace ns_init_ImageSpaceEffectRefraction_kRenderNormalScreenSpaceBoundMax

// @f4 0x142b4ff30
namespace ns_init_ImageSpaceEffectRefraction_kRenderNormalScreenSpaceBoundMin {
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern float ImageSpaceEffectRefraction_kRenderNormalScreenSpaceBoundMin;
extern float ImageSpaceEffectRefraction_kRenderNormalScreenSpaceBoundMin_y;
extern float ImageSpaceEffectRefraction_kRenderNormalScreenSpaceBoundMin_z;

void init_ImageSpaceEffectRefraction_kRenderNormalScreenSpaceBoundMin()
{
    ImageSpaceEffectRefraction_kRenderNormalScreenSpaceBoundMin = NiPoint3_ZERO;
    ImageSpaceEffectRefraction_kRenderNormalScreenSpaceBoundMin_y = NiPoint3_ZERO_y;
    ImageSpaceEffectRefraction_kRenderNormalScreenSpaceBoundMin_z = NiPoint3_ZERO_z;
}
}   // namespace ns_init_ImageSpaceEffectRefraction_kRenderNormalScreenSpaceBoundMin
