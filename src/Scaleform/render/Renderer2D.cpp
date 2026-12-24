// Functions of Scaleform/render/Renderer2D in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>

// @f4 0x142142040
namespace ns_Scaleform_Render_Renderer2D_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0(int);
};

extern unsigned char Scaleform_Render_Renderer2D_vftable[];
void Scaleform_RefCountImplCore_dtor(void*);

void Scaleform_Render_Renderer2D_dtor(Object* apArg1)
{
    apArg1->m0 = Scaleform_Render_Renderer2D_vftable;
    if (apArg1->m10 != 0)
    {
        apArg1->m10->vf0(1);
    }
    Scaleform_RefCountImplCore_dtor(apArg1);
}
}   // namespace ns_Scaleform_Render_Renderer2D_dtor

// @f4 0x142142080
namespace ns_Scaleform_NewOverrideBase_65_operator_new {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14(void*, void*, void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;

void Scaleform_NewOverrideBase_65_operator_new(void* apArg1, void* apArg2)
{
    int tmp;
    tmp = 0x41;
    Scaleform_Memory_pGlobalHeap->vf14(apArg2, apArg1, &tmp);
}
}   // namespace ns_Scaleform_NewOverrideBase_65_operator_new

// @f4 0x142142100
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_Renderer2D {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountBase_scalar_deleting_dtor_Renderer2D(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_Renderer2D

// @f4 0x142142140
namespace ns_Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_Renderer2D {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_Renderer2D(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_Renderer2D

// @f4 0x142142180
namespace ns_Scaleform_Render_Renderer2D_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0(int);
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object3* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_Render_Renderer2D_vftable[];
void Scaleform_RefCountImplCore_dtor(void*);

void* Scaleform_Render_Renderer2D_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_Render_Renderer2D_vftable;
    if (apArg1->m10 != 0)
    {
        apArg1->m10->vf0(1);
    }
    Scaleform_RefCountImplCore_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_Renderer2D_scalar_deleting_dtor

// @f4 0x1421421e0
namespace ns_Scaleform_Render_Renderer2D_BeginDisplay {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void Scaleform_Render_Renderer2DImpl_BeginDisplay(void*, void*);

void Scaleform_Render_Renderer2D_BeginDisplay(Object2* apArg1, Object* apArg2)
{
    int tmp;
    void* value = apArg1->m10;
    tmp = apArg2->m0;
    Scaleform_Render_Renderer2DImpl_BeginDisplay(value, &tmp);
}
}   // namespace ns_Scaleform_Render_Renderer2D_BeginDisplay

// @f4 0x142142230
namespace ns_Scaleform_Render_Renderer2D_Display_Scaleform_Render_TreeRoot {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void Scaleform_Render_Renderer2DImpl_Draw(void*);

void Scaleform_Render_Renderer2D_Display_Scaleform_Render_TreeRoot(Object* apArg1)
{
    Scaleform_Render_Renderer2DImpl_Draw(apArg1->m10);
}
}   // namespace ns_Scaleform_Render_Renderer2D_Display_Scaleform_Render_TreeRoot

// @f4 0x142142240
namespace ns_Scaleform_Render_Renderer2D_EndDisplay {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void Scaleform_Render_Renderer2DImpl_EndDisplay(void*);

void Scaleform_Render_Renderer2D_EndDisplay(Object* apArg1)
{
    Scaleform_Render_Renderer2DImpl_EndDisplay(apArg1->m10);
}
}   // namespace ns_Scaleform_Render_Renderer2D_EndDisplay

// @f4 0x142142250
namespace ns_Scaleform_Render_Renderer2D_EndFrame {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void Scaleform_Render_Renderer2DImpl_EndFrame(void*);

void Scaleform_Render_Renderer2D_EndFrame(Object* apArg1)
{
    Scaleform_Render_Renderer2DImpl_EndFrame(apArg1->m10);
}
}   // namespace ns_Scaleform_Render_Renderer2D_EndFrame

// @f4 0x142142260
namespace ns_Scaleform_Render_Renderer2D_EndScene {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x50];
    Object3* m50; // +0x50
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
};


void Scaleform_Render_Renderer2D_EndScene(Object* apArg1)
{
    apArg1->m10->m50->vf10();
}
}   // namespace ns_Scaleform_Render_Renderer2D_EndScene

// @f4 0x142142270
namespace ns_Scaleform_Render_Renderer2DImpl_EndScene {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x50];
    Object2* m50; // +0x50
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
};


void Scaleform_Render_Renderer2DImpl_EndScene(Object* apArg1)
{
    apArg1->m50->vf10();
}
}   // namespace ns_Scaleform_Render_Renderer2DImpl_EndScene

// @f4 0x142142280
namespace ns_Scaleform_Render_Renderer2D_FinishFrame {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void Scaleform_Render_Renderer2DImpl_FinishFrame(void*);

void Scaleform_Render_Renderer2D_FinishFrame(Object* apArg1)
{
    Scaleform_Render_Renderer2DImpl_FinishFrame(apArg1->m10);
}
}   // namespace ns_Scaleform_Render_Renderer2D_FinishFrame

// @f4 0x142142290
namespace ns_Scaleform_Render_Renderer2D_GetContextNotify {
// Scaleform_Render_Renderer2D_GetContextNotify: returns the 64-bit value stored at offset 0x10 of its object.
struct Scaleform_ArrayDataBase_GetCapacity_GFx_ButtonDef_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t Scaleform_Render_Renderer2D_GetContextNotify(Scaleform_ArrayDataBase_GetCapacity_GFx_ButtonDef_Object *object)
{
    return object->unk10;
}
}   // namespace ns_Scaleform_Render_Renderer2D_GetContextNotify

// @f4 0x1421422a0
namespace ns_Scaleform_Render_Renderer2DImpl_GetGlyphCache {
struct Object;

struct Object
{
    uint8_t pad0[0xdd8];
    void* mdd8; // +0xdd8
};


void* Scaleform_Render_Renderer2DImpl_GetGlyphCache(Object* apArg1)
{
    return apArg1->mdd8;
}
}   // namespace ns_Scaleform_Render_Renderer2DImpl_GetGlyphCache

// @f4 0x1421422b0
namespace ns_Scaleform_Render_Renderer2D_GetGlyphCacheConfig {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform { namespace Render {

class GlyphCacheConfig
{
};

struct GlyphCacheHolder
{
    uint8_t unknown000[0x18];
    GlyphCacheConfig glyphCacheConfig;
};

struct Renderer2DImpl
{
    uint8_t unknown000[0xdd8];
    GlyphCacheHolder* glyphCacheHolder;
};

class Renderer2D
{
    uint8_t unknown000[0x10];

public:
    Renderer2DImpl* pImpl;

    GlyphCacheConfig* GetGlyphCacheConfig() const;
};

}}

Scaleform::Render::GlyphCacheConfig* Scaleform::Render::Renderer2D::GetGlyphCacheConfig() const
{
    GlyphCacheHolder* holder = pImpl->glyphCacheHolder;
    if (holder != nullptr)
        return &holder->glyphCacheConfig;
    return nullptr;
}
}   // namespace ns_Scaleform_Render_Renderer2D_GetGlyphCacheConfig

// @f4 0x1421422d0
namespace ns_Scaleform_Render_Renderer2D_GetHAL {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
};


void* Scaleform_Render_Renderer2D_GetHAL(Object* apArg1)
{
    return apArg1->m10->m50;
}
}   // namespace ns_Scaleform_Render_Renderer2D_GetHAL

// @f4 0x1421422e0
namespace ns_Scaleform_Render_Renderer2DImpl_GetHAL {
// src: PC_PDB_2019 0x1421422e0
namespace Scaleform {
namespace Render {

class HAL;

class Renderer2DImpl {
    unsigned char reserved[80];
public:
    HAL* pHal;
    HAL* GetHAL() const;
};

HAL* Renderer2DImpl::GetHAL() const { return pHal; }

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_Renderer2DImpl_GetHAL

// @f4 0x1421422f0
namespace ns_Scaleform_Render_Renderer2D_GetMeshCacheConfig {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void Scaleform_Render_Renderer2DImpl_GetMeshCacheConfig(void*);

void Scaleform_Render_Renderer2D_GetMeshCacheConfig(Object* apArg1)
{
    Scaleform_Render_Renderer2DImpl_GetMeshCacheConfig(apArg1->m10);
}
}   // namespace ns_Scaleform_Render_Renderer2D_GetMeshCacheConfig

// @f4 0x142142300
namespace ns_Scaleform_Render_Renderer2D_GetToleranceParams {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0xcd8];
    unsigned char mcd8; // +0xcd8
};


void* Scaleform_Render_Renderer2D_GetToleranceParams(Object* apArg1)
{
    return &apArg1->m10->mcd8;
}
}   // namespace ns_Scaleform_Render_Renderer2D_GetToleranceParams

// @f4 0x142142310
namespace ns_Scaleform_Render_Renderer2DImpl_GetToleranceParams {
struct Object;

struct Object
{
    uint8_t pad0[0xcd8];
    unsigned char mcd8; // +0xcd8
};


void* Scaleform_Render_Renderer2DImpl_GetToleranceParams(Object* apArg1)
{
    return &apArg1->mcd8;
}
}   // namespace ns_Scaleform_Render_Renderer2DImpl_GetToleranceParams

// @f4 0x142142320
namespace ns_Scaleform_Render_Renderer2D_SetToleranceParams {
void Scaleform_Render_Renderer2D_SetToleranceParams(int64_t argument1,uint32_t *argument2)
{
  int64_t value1;

  value1 = *(int64_t *)(argument1 + 0x10);
  *(uint32_t *)(value1 + 0xcd8) = *argument2;
  *(uint32_t *)(value1 + 0xcdc) = argument2[1];
  *(uint32_t *)(value1 + 0xce0) = argument2[2];
  *(uint32_t *)(value1 + 0xce4) = argument2[3];
  *(uint32_t *)(value1 + 0xce8) = argument2[4];
  *(uint32_t *)(value1 + 0xcec) = argument2[5];
  *(uint32_t *)(value1 + 0xcf0) = argument2[6];
  *(uint32_t *)(value1 + 0xcf4) = argument2[7];
  *(uint32_t *)(value1 + 0xcf8) = argument2[8];
  *(uint32_t *)(value1 + 0xcfc) = argument2[9];
  *(uint32_t *)(value1 + 0xd00) = argument2[10];
  *(uint32_t *)(value1 + 0xd04) = argument2[0xb];
  *(uint32_t *)(value1 + 0xd08) = argument2[0xc];
  *(uint32_t *)(value1 + 0xd0c) = argument2[0xd];
  *(uint32_t *)(value1 + 0xd10) = argument2[0xe];
  *(uint32_t *)(value1 + 0xd14) = argument2[0xf];
  *(uint32_t *)(value1 + 0xd18) = argument2[0x10];
  *(uint32_t *)(value1 + 0xd1c) = argument2[0x11];
  return;
}
}   // namespace ns_Scaleform_Render_Renderer2D_SetToleranceParams

// @f4 0x1421423e0
namespace ns_Scaleform_Render_Renderer2DImpl_SetToleranceParams {
void Scaleform_Render_Renderer2DImpl_SetToleranceParams(int64_t argument1,uint32_t *argument2)
{
  *(uint32_t *)(argument1 + 0xcd8) = *argument2;
  *(uint32_t *)(argument1 + 0xcdc) = argument2[1];
  *(uint32_t *)(argument1 + 0xce0) = argument2[2];
  *(uint32_t *)(argument1 + 0xce4) = argument2[3];
  *(uint32_t *)(argument1 + 0xce8) = argument2[4];
  *(uint32_t *)(argument1 + 0xcec) = argument2[5];
  *(uint32_t *)(argument1 + 0xcf0) = argument2[6];
  *(uint32_t *)(argument1 + 0xcf4) = argument2[7];
  *(uint32_t *)(argument1 + 0xcf8) = argument2[8];
  *(uint32_t *)(argument1 + 0xcfc) = argument2[9];
  *(uint32_t *)(argument1 + 0xd00) = argument2[10];
  *(uint32_t *)(argument1 + 0xd04) = argument2[0xb];
  *(uint32_t *)(argument1 + 0xd08) = argument2[0xc];
  *(uint32_t *)(argument1 + 0xd0c) = argument2[0xd];
  *(uint32_t *)(argument1 + 0xd10) = argument2[0xe];
  *(uint32_t *)(argument1 + 0xd14) = argument2[0xf];
  *(uint32_t *)(argument1 + 0xd18) = argument2[0x10];
  *(uint32_t *)(argument1 + 0xd1c) = argument2[0x11];
  return;
}
}   // namespace ns_Scaleform_Render_Renderer2DImpl_SetToleranceParams

// @f4 0x142b16070
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_Renderer2D {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Scaleform_Render_Matrix3x4_float_Identity;

// Sets the global matrix to identity.
void init_Scaleform_Render_Matrix3x4_float_Identity_Renderer2D()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.entry[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[2][2] = 1.0f;
}
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_Renderer2D
