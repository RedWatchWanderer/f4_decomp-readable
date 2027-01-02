// Functions of Scaleform/render/Renderer2D in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include "shared/Scaleform_ArrayDataBase_GetCapacity_ButtonActionBase_Object.h"

namespace Scaleform { namespace Render { class Viewport; } }

// @f4 0x142142040  Scaleform/render/Renderer2D.cpp:34
namespace ns_Scaleform_Render_Renderer2D_dtor {
struct Renderer2D;
struct Renderer2DImpl;

struct Renderer2D
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Renderer2DImpl* pImpl; // +0x10
};

struct Renderer2DImpl
{
    virtual ~Renderer2DImpl();
};

extern unsigned char Scaleform_Render_Renderer2D_vftable[];
void Scaleform_RefCountImplCore_dtor(void*);

void Scaleform_Render_Renderer2D_dtor(Renderer2D* apArg1)
{
    apArg1->m0 = Scaleform_Render_Renderer2D_vftable;
    if (apArg1->pImpl != 0)
    {
        delete apArg1->pImpl;
    }
    Scaleform_RefCountImplCore_dtor(apArg1);
}
}   // namespace ns_Scaleform_Render_Renderer2D_dtor

// @f4 0x142142080  Scaleform/kernel/sf_memory.h:238
namespace ns_Scaleform_NewOverrideBase_65_operator_new {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free();
    virtual void vf13();
    virtual void AllocAutoHeap(void*, void*, void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_NewOverrideBase_65_operator_new(void* sz, void* adr)
{
    int tmp = 0x41;
    Scaleform_Memory_pGlobalHeap->AllocAutoHeap(adr, sz, &tmp);
}
}   // namespace ns_Scaleform_NewOverrideBase_65_operator_new

// @f4 0x142142100
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_Renderer2D {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountBase_scalar_deleting_dtor_Renderer2D(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_Renderer2D

// @f4 0x142142140
namespace ns_Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountImpl_65 {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountImpl_65(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountImpl_65

// @f4 0x142142180
namespace ns_Scaleform_Render_Renderer2D_scalar_deleting_dtor {
struct Renderer2D;
struct Renderer2DImpl;
struct MemoryHeap;

struct Renderer2D
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Renderer2DImpl* pImpl; // +0x10
};

struct Renderer2DImpl
{
    virtual void vf0(int);
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_Render_Renderer2D_vftable[];
void Scaleform_RefCountImplCore_dtor(void*);

void* Scaleform_Render_Renderer2D_scalar_deleting_dtor(Renderer2D* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_Render_Renderer2D_vftable;
    if (apArg1->pImpl != 0)
    {
        apArg1->pImpl->vf0(1);
    }
    Scaleform_RefCountImplCore_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_Renderer2D_scalar_deleting_dtor

// @f4 0x1421421e0  Scaleform/render/Renderer2D.cpp:88
namespace ns_Scaleform_Render_Renderer2D_BeginDisplay {
struct Object;
struct Renderer2D;

struct Object
{
    int m0; // +0x0
};

struct Renderer2D
{
    uint8_t pad0[0x10];
    void* pImpl; // +0x10
    void BeginDisplay(Object* apArg2, const Scaleform::Render::Viewport& viewport);
};

void Scaleform_Render_Renderer2DImpl_BeginDisplay(void*, void*, const Scaleform::Render::Viewport&);

void Renderer2D::BeginDisplay(Object* backgroundColor, const Scaleform::Render::Viewport& viewport)
{
    void* value = pImpl;
    int    tmp = backgroundColor->m0;
    Scaleform_Render_Renderer2DImpl_BeginDisplay(value, &tmp, viewport);
}
}   // namespace ns_Scaleform_Render_Renderer2D_BeginDisplay

// @f4 0x142142230  Scaleform/render/Renderer2D.cpp:97
namespace ns_Scaleform_Render_Renderer2D_Display {
struct Renderer2D;

struct Renderer2D
{
    uint8_t pad0[0x10];
    void* pImpl; // +0x10
    void Display();
};

void Scaleform_Render_Renderer2DImpl_Draw(void*);

void Renderer2D::Display()
{
    Scaleform_Render_Renderer2DImpl_Draw(pImpl);
}
}   // namespace ns_Scaleform_Render_Renderer2D_Display

// @f4 0x142142240  Scaleform/render/Renderer2D.cpp:92
namespace ns_Scaleform_Render_Renderer2D_EndDisplay {
struct Renderer2D;

struct Renderer2D
{
    uint8_t pad0[0x10];
    void* pImpl; // +0x10
    void EndDisplay();
};

void Scaleform_Render_Renderer2DImpl_EndDisplay(void*);

void Renderer2D::EndDisplay()
{
    Scaleform_Render_Renderer2DImpl_EndDisplay(pImpl);
}
}   // namespace ns_Scaleform_Render_Renderer2D_EndDisplay

// @f4 0x142142250  Scaleform/render/Renderer2D.cpp:72
namespace ns_Scaleform_Render_Renderer2D_EndFrame {
struct Renderer2D;

struct Renderer2D
{
    uint8_t pad0[0x10];
    void* pImpl; // +0x10
    void EndFrame();
};

void Scaleform_Render_Renderer2DImpl_EndFrame(void*);

void Renderer2D::EndFrame()
{
    Scaleform_Render_Renderer2DImpl_EndFrame(pImpl);
}
}   // namespace ns_Scaleform_Render_Renderer2D_EndFrame

// @f4 0x142142260  Scaleform/render/Renderer2D.cpp:84
namespace ns_Scaleform_Render_Renderer2D_EndScene {
struct Renderer2D;
struct Renderer2DImpl;
struct HAL;

struct Renderer2D
{
    uint8_t pad0[0x10];
    Renderer2DImpl* pImpl; // +0x10
    void EndScene();
};

struct Renderer2DImpl
{
    uint8_t pad0[0x50];
    HAL* pHal; // +0x50
};

struct HAL
{
    virtual void vf0();
    virtual void initHAL();
    virtual void initMatrices();
    virtual void shutdownHAL();
    virtual void IsInitialized();
    virtual void BeginFrame();
    virtual void EndFrame();
    virtual void FinishFrame();
    virtual void Flush();
    virtual void BeginScene();
    virtual void EndScene();
};


void Renderer2D::EndScene()
{
    pImpl->pHal->EndScene();
}
}   // namespace ns_Scaleform_Render_Renderer2D_EndScene

// @f4 0x142142270  Scaleform/render/Renderer2DImpl.h:104
namespace ns_Scaleform_Render_Renderer2DImpl_EndScene {
struct Renderer2DImpl;
struct HAL;

struct Renderer2DImpl
{
    uint8_t pad0[0x50];
    HAL* pHal; // +0x50
    void EndScene();
};

struct HAL
{
    virtual void vf0();
    virtual void initHAL();
    virtual void initMatrices();
    virtual void shutdownHAL();
    virtual void IsInitialized();
    virtual void BeginFrame();
    virtual void EndFrame();
    virtual void FinishFrame();
    virtual void Flush();
    virtual void BeginScene();
    virtual void EndScene();
};


void Renderer2DImpl::EndScene()
{
    pHal->EndScene();
}
}   // namespace ns_Scaleform_Render_Renderer2DImpl_EndScene

// @f4 0x142142280  Scaleform/render/Renderer2D.cpp:76
namespace ns_Scaleform_Render_Renderer2D_FinishFrame {
struct Renderer2D;

struct Renderer2D
{
    uint8_t pad0[0x10];
    void* pImpl; // +0x10
    void FinishFrame();
};

void Scaleform_Render_Renderer2DImpl_FinishFrame(void*);

void Renderer2D::FinishFrame()
{
    Scaleform_Render_Renderer2DImpl_FinishFrame(pImpl);
}
}   // namespace ns_Scaleform_Render_Renderer2D_FinishFrame

// @f4 0x142142290  Scaleform/render/Renderer2D.cpp:39
uint64_t Scaleform_Render_Renderer2D_GetContextNotify(Scaleform_ArrayDataBase_GetCapacity_ButtonActionBase_Object *object)
{
    return object->unk10;
}

// @f4 0x1421422a0  Scaleform/render/Renderer2DImpl.h:88
namespace ns_Scaleform_Render_Renderer2DImpl_GetGlyphCache {
struct Renderer2DImpl;

struct Renderer2DImpl
{
    uint8_t pad0[0xdd8];
    void* pGlyphCache; // +0xdd8
    void* GetGlyphCache();
};


void* Renderer2DImpl::GetGlyphCache()
{
    return pGlyphCache;
}
}   // namespace ns_Scaleform_Render_Renderer2DImpl_GetGlyphCache

// @f4 0x1421422b0  Scaleform/render/Renderer2D.cpp:53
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
    GlyphCacheHolder* pGlyphCache;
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
    GlyphCacheHolder* holder = pImpl->pGlyphCache;
    if (holder != nullptr)
        return &holder->glyphCacheConfig;
    return nullptr;
}
}   // namespace ns_Scaleform_Render_Renderer2D_GetGlyphCacheConfig

// @f4 0x1421422d0  Scaleform/render/Renderer2D.cpp:44
namespace ns_Scaleform_Render_Renderer2D_GetHAL {
struct Renderer2D;
struct Renderer2DImpl;

struct Renderer2D
{
    uint8_t pad0[0x10];
    Renderer2DImpl* pImpl; // +0x10
    void* GetHAL();
};

struct Renderer2DImpl
{
    uint8_t pad0[0x50];
    void* pHal; // +0x50
};


void* Renderer2D::GetHAL()
{
    return pImpl->pHal;
}
}   // namespace ns_Scaleform_Render_Renderer2D_GetHAL

// @f4 0x1421422e0  Scaleform/render/Renderer2DImpl.h:85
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

// @f4 0x1421422f0  Scaleform/render/Renderer2D.cpp:49
namespace ns_Scaleform_Render_Renderer2D_GetMeshCacheConfig {
struct MeshCacheConfig;
struct Renderer2D;

struct Renderer2D
{
    uint8_t pad0[0x10];
    void* pImpl; // +0x10
    MeshCacheConfig* GetMeshCacheConfig();
};

MeshCacheConfig* Scaleform_Render_Renderer2DImpl_GetMeshCacheConfig(void*);

MeshCacheConfig* Renderer2D::GetMeshCacheConfig()
{
    return Scaleform_Render_Renderer2DImpl_GetMeshCacheConfig(pImpl);
}
}   // namespace ns_Scaleform_Render_Renderer2D_GetMeshCacheConfig

// @f4 0x142142300  Scaleform/render/Renderer2D.cpp:58
namespace ns_Scaleform_Render_Renderer2D_GetToleranceParams {
struct Renderer2D;
struct Renderer2DImpl;

struct Renderer2D
{
    uint8_t pad0[0x10];
    Renderer2DImpl* pImpl; // +0x10
    void* GetToleranceParams();
};

struct Renderer2DImpl
{
    uint8_t pad0[0xcd8];
    unsigned char mcd8; // +0xcd8
};


void* Renderer2D::GetToleranceParams()
{
    return &pImpl->mcd8;
}
}   // namespace ns_Scaleform_Render_Renderer2D_GetToleranceParams

// @f4 0x142142310  Scaleform/render/Renderer2DImpl.h:91
namespace ns_Scaleform_Render_Renderer2DImpl_GetToleranceParams {
struct Renderer2DImpl;

struct Renderer2DImpl
{
    uint8_t pad0[0xcd8];
    unsigned char Tolerances[0x48]; // +0xcd8
    void* GetToleranceParams();
};


void* Renderer2DImpl::GetToleranceParams()
{
    return Tolerances;
}
}   // namespace ns_Scaleform_Render_Renderer2DImpl_GetToleranceParams

// @f4 0x142142320  Scaleform/render/Renderer2D.cpp:62
namespace Scaleform
{
namespace Render
{
struct ToleranceParams
{
    char pad0[0x4];
    uint32_t CurveTolerance; // +0x4
    uint32_t CollinearityTolerance; // +0x8
    uint32_t IntersectionEpsilon; // +0xC
    uint32_t FillLowerScale; // +0x10
    uint32_t FillUpperScale; // +0x14
    uint32_t FillAliasedLowerScale; // +0x18
    uint32_t FillAliasedUpperScale; // +0x1C
    uint32_t StrokeLowerScale; // +0x20
    uint32_t StrokeUpperScale; // +0x24
    uint32_t HintedStrokeLowerScale; // +0x28
    uint32_t HintedStrokeUpperScale; // +0x2C
    uint32_t Scale9LowerScale; // +0x30
    uint32_t Scale9UpperScale; // +0x34
    uint32_t EdgeAAScale; // +0x38
    uint32_t MorphTolerance; // +0x3C
    uint32_t MinDet3D; // +0x40
    uint32_t MinScale3D; // +0x44
};
}
}

namespace Scaleform
{
namespace Render
{
struct Renderer2DImpl
{
    char pad0[0xCD8];
    uint32_t Tolerances_Epsilon; // +0xCD8
    uint32_t Tolerances_CurveTolerance; // +0xCDC
    uint32_t Tolerances_CollinearityTolerance; // +0xCE0
    uint32_t Tolerances_IntersectionEpsilon; // +0xCE4
    uint32_t Tolerances_FillLowerScale; // +0xCE8
    uint32_t Tolerances_FillUpperScale; // +0xCEC
    uint32_t Tolerances_FillAliasedLowerScale; // +0xCF0
    uint32_t Tolerances_FillAliasedUpperScale; // +0xCF4
    uint32_t Tolerances_StrokeLowerScale; // +0xCF8
    uint32_t Tolerances_StrokeUpperScale; // +0xCFC
    uint32_t Tolerances_HintedStrokeLowerScale; // +0xD00
    uint32_t Tolerances_HintedStrokeUpperScale; // +0xD04
    uint32_t Tolerances_Scale9LowerScale; // +0xD08
    uint32_t Tolerances_Scale9UpperScale; // +0xD0C
    uint32_t Tolerances_EdgeAAScale; // +0xD10
    uint32_t Tolerances_MorphTolerance; // +0xD14
    uint32_t Tolerances_MinDet3D; // +0xD18
    uint32_t Tolerances_MinScale3D; // +0xD1C
};
}
}

namespace Scaleform
{
namespace Render
{
struct Renderer2D
{
    char pad0[0x10];
    int64_t pImpl; // +0x10
};
}
}

void Scaleform_Render_Renderer2D_SetToleranceParams(int64_t self,uint32_t *params)
{
  Scaleform::Render::ToleranceParams* pToleranceParams = reinterpret_cast<Scaleform::Render::ToleranceParams*>(params);
  int64_t value1 = reinterpret_cast<Scaleform::Render::Renderer2D*>(self)->pImpl;
  Scaleform::Render::Renderer2DImpl* pRenderer2DImpl = reinterpret_cast<Scaleform::Render::Renderer2DImpl*>(value1);
  pRenderer2DImpl->Tolerances_Epsilon = *params;
  pRenderer2DImpl->Tolerances_CurveTolerance = pToleranceParams->CurveTolerance;
  pRenderer2DImpl->Tolerances_CollinearityTolerance = pToleranceParams->CollinearityTolerance;
  pRenderer2DImpl->Tolerances_IntersectionEpsilon = pToleranceParams->IntersectionEpsilon;
  pRenderer2DImpl->Tolerances_FillLowerScale = pToleranceParams->FillLowerScale;
  pRenderer2DImpl->Tolerances_FillUpperScale = pToleranceParams->FillUpperScale;
  pRenderer2DImpl->Tolerances_FillAliasedLowerScale = pToleranceParams->FillAliasedLowerScale;
  pRenderer2DImpl->Tolerances_FillAliasedUpperScale = pToleranceParams->FillAliasedUpperScale;
  pRenderer2DImpl->Tolerances_StrokeLowerScale = pToleranceParams->StrokeLowerScale;
  pRenderer2DImpl->Tolerances_StrokeUpperScale = pToleranceParams->StrokeUpperScale;
  pRenderer2DImpl->Tolerances_HintedStrokeLowerScale = pToleranceParams->HintedStrokeLowerScale;
  pRenderer2DImpl->Tolerances_HintedStrokeUpperScale = pToleranceParams->HintedStrokeUpperScale;
  pRenderer2DImpl->Tolerances_Scale9LowerScale = pToleranceParams->Scale9LowerScale;
  pRenderer2DImpl->Tolerances_Scale9UpperScale = pToleranceParams->Scale9UpperScale;
  pRenderer2DImpl->Tolerances_EdgeAAScale = pToleranceParams->EdgeAAScale;
  pRenderer2DImpl->Tolerances_MorphTolerance = pToleranceParams->MorphTolerance;
  pRenderer2DImpl->Tolerances_MinDet3D = pToleranceParams->MinDet3D;
  pRenderer2DImpl->Tolerances_MinScale3D = pToleranceParams->MinScale3D;
}

// @f4 0x1421423e0  Scaleform/render/Renderer2DImpl.h:92
void Scaleform_Render_Renderer2DImpl_SetToleranceParams(int64_t self,uint32_t *params)
{
  Scaleform::Render::Renderer2DImpl* pThis = reinterpret_cast<Scaleform::Render::Renderer2DImpl*>(self);
  Scaleform::Render::ToleranceParams* pToleranceParams = reinterpret_cast<Scaleform::Render::ToleranceParams*>(params);
  pThis->Tolerances_Epsilon = *params;
  pThis->Tolerances_CurveTolerance = pToleranceParams->CurveTolerance;
  pThis->Tolerances_CollinearityTolerance = pToleranceParams->CollinearityTolerance;
  pThis->Tolerances_IntersectionEpsilon = pToleranceParams->IntersectionEpsilon;
  pThis->Tolerances_FillLowerScale = pToleranceParams->FillLowerScale;
  pThis->Tolerances_FillUpperScale = pToleranceParams->FillUpperScale;
  pThis->Tolerances_FillAliasedLowerScale = pToleranceParams->FillAliasedLowerScale;
  pThis->Tolerances_FillAliasedUpperScale = pToleranceParams->FillAliasedUpperScale;
  pThis->Tolerances_StrokeLowerScale = pToleranceParams->StrokeLowerScale;
  pThis->Tolerances_StrokeUpperScale = pToleranceParams->StrokeUpperScale;
  pThis->Tolerances_HintedStrokeLowerScale = pToleranceParams->HintedStrokeLowerScale;
  pThis->Tolerances_HintedStrokeUpperScale = pToleranceParams->HintedStrokeUpperScale;
  pThis->Tolerances_Scale9LowerScale = pToleranceParams->Scale9LowerScale;
  pThis->Tolerances_Scale9UpperScale = pToleranceParams->Scale9UpperScale;
  pThis->Tolerances_EdgeAAScale = pToleranceParams->EdgeAAScale;
  pThis->Tolerances_MorphTolerance = pToleranceParams->MorphTolerance;
  pThis->Tolerances_MinDet3D = pToleranceParams->MinDet3D;
  pThis->Tolerances_MinScale3D = pToleranceParams->MinScale3D;
}

// @f4 0x142b16070  Scaleform/kernel/sf_array.h:61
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
