// Functions of Scaleform/render/d3d1x/D3D1x_HAL in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x142152070
namespace ns_Scaleform_Render_ShaderInterfaceBase_SetUniform {
namespace Scaleform { namespace Render {

namespace D3D1x {
struct UniformVar { int8_t Location; int8_t ShadowOffset; int8_t ElementSize; int8_t Size; int8_t ElementCount; int8_t pad5; int8_t pad6; int8_t pad7; int8_t pad8; uint8_t BatchSize; };
struct BatchVar { int8_t Array; int8_t Offset; int8_t Size; };
struct ShaderDesc { uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18; const UniformVar* Uniforms; const BatchVar* BatchUniforms; };
struct Uniform;
struct ShaderPair { void* pShaders; const ShaderDesc* pVDesc; void* pFShader; const ShaderDesc* pFDesc; };
}

template <class U, class S>
class ShaderInterfaceBase {
public:
    void SetUniform0(const S& sd, unsigned var, const float* v, unsigned n, unsigned index, unsigned batch);
    void SetUniform(const S& sd, unsigned var, const float* v, unsigned n, unsigned index, unsigned batch);
};

// src: PC_PDB_2019 0x142152070
template <>
void ShaderInterfaceBase<D3D1x::Uniform, D3D1x::ShaderPair>::SetUniform(const D3D1x::ShaderPair& sd, unsigned var, const float* v, unsigned n, unsigned index, unsigned batch)
{
    const D3D1x::BatchVar& vb = sd.pVDesc->BatchUniforms[var];
    int8_t voff = vb.Offset;
    if (voff >= 0)
    {
        unsigned arr = vb.Array;
        SetUniform0(sd, arr, v, n, index + sd.pVDesc->Uniforms[arr].BatchSize * batch + voff, 0);
        return;
    }
    int8_t foff = sd.pFDesc->BatchUniforms[var].Offset;
    if (foff >= 0)
    {
        unsigned arr = sd.pFDesc->BatchUniforms[var].Array;
        SetUniform0(sd, arr, v, n, index + sd.pFDesc->Uniforms[arr].BatchSize * batch + foff, 0);
        return;
    }
    SetUniform0(sd, var, v, n, index, batch);
}

}}
}   // namespace ns_Scaleform_Render_ShaderInterfaceBase_SetUniform

// @f4 0x142152150
namespace ns_Scaleform_Render_HAL_SetUserMatrix_D3D1x_HAL {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
};


void Scaleform_Render_HAL_SetUserMatrix_D3D1x_HAL(Object* apArg1)
{
    apArg1->m28->vf2();
}
}   // namespace ns_Scaleform_Render_HAL_SetUserMatrix_D3D1x_HAL

// @f4 0x142152160
namespace ns_Scaleform_Render_HAL_SetUserMatrix_Scaleform_Render_Matrix2x4_float {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
};


void Scaleform_Render_HAL_SetUserMatrix_Scaleform_Render_Matrix2x4_float(Object* apArg1)
{
    apArg1->m28->vf3();
}
}   // namespace ns_Scaleform_Render_HAL_SetUserMatrix_Scaleform_Render_Matrix2x4_float

// @f4 0x142152170
namespace ns_Scaleform_Render_ShaderInterfaceBase_SetUserUniforms {
namespace Scaleform
{
    typedef unsigned char UByte;
}

// Scaleform::Render::MatrixPoolImpl format element offsets (user data column)
extern const Scaleform::UByte Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable_0_Offsets_3[];

namespace Scaleform
{

    namespace Render
    {
        template <class T>
        class Size
        {
        public:
            Size(T w, T h) : Width(w), Height(h) {}
            Size(const Size& sz) : Width(sz.Width), Height(sz.Height) {}

            T Width, Height;
        };

        typedef Size<unsigned> ImageSize;

        class Texture
        {
        public:
            ImageSize GetSize() const { return ImgSize; }

            char pad00[0x30];
            ImageSize ImgSize;
        };

        class MatrixPoolImpl
        {
        public:
            enum
            {
                Has_UserData = 0x08
            };

            class DataHeader
            {
            public:
                char pad00[0xf];
                UByte Format;
            };

            struct EntryHandle
            {
                DataHeader* pHeader;
            };

            class HMatrix
            {
            public:
                bool HasUserData() const { return (pHandle->pHeader->Format & Has_UserData) != 0; }
                const float* GetUserDataFloat() const
                {
                    DataHeader* pheader = pHandle->pHeader;
                    return (const float*)((UByte*)(pheader + 1) + (Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable_0_Offsets_3[(pheader->Format & 0xf) * 5] << 4));
                }

                EntryHandle* pHandle;
            };
        };
    }
}

// 1.0f
extern const float real_3f800000;
// Scaleform::Render::D3D1x::Uniform::UniformFlags
extern const Scaleform::UByte Scaleform_Render_D3D1x_Uniform_UniformFlags[];

namespace Scaleform
{
    namespace Render
    {
        namespace D3D1x
        {
            struct Uniform
            {
                enum UniformType
                {
                    SU_Count = 25
                };

                enum UniformFlags
                {
                    Uniform_Builtin = 0x01,
                    Uniform_TexScale = 0x02
                };
            };

            struct ShaderPair
            {
                const void* pVS;
                const void* pVDesc;
                const void* pFS;
                const void* pFDesc;
                const void* pVFormat;
            };
        }

        template <class Uniform, class ShaderPair>
        class ShaderInterfaceBase
        {
        public:
            unsigned GetUniformSize(const ShaderPair& sd, unsigned var);
            void SetUniform(const ShaderPair& sd, unsigned var, const float* v, unsigned n, unsigned index, unsigned batch);
            void SetUserUniforms(const ShaderPair& sd, const MatrixPoolImpl::HMatrix& m, int batch);

            float UniformData[1088];
            bool UniformSet[Uniform::SU_Count];
            Texture* Textures[4];
            bool PrimitiveOpen;
        };

        // src: PC_PDB_2019 0x142152170
        template <class Uniform, class ShaderPair>
        void ShaderInterfaceBase<Uniform, ShaderPair>::SetUserUniforms(const ShaderPair& sd, const MatrixPoolImpl::HMatrix& m, int batch)
        {
            const float* userData = !m.HasUserData() ? 0 : m.GetUserDataFloat();
            const float one = real_3f800000;
            for (int i = 0; i < Uniform::SU_Count; i++)
            {
                UByte flags = Scaleform_Render_D3D1x_Uniform_UniformFlags[i];
                if (flags & Uniform::Uniform_Builtin)
                    continue;
                unsigned size = GetUniformSize(sd, i);
                if (size == 0)
                    continue;
                if ((flags & Uniform::Uniform_TexScale) && size <= 4 && Textures[0])
                {
                    float scaled[4];
                    unsigned dimension = Textures[0]->GetSize().Width;
                    const float invWidth = one / dimension;
                    dimension = Textures[0]->GetSize().Height;
                    scaled[0] = userData[0] * invWidth;
                    scaled[1] = userData[1] * (one / dimension);
                    scaled[2] = userData[2];
                    scaled[3] = userData[3];
                    SetUniform(sd, i, scaled, size, 0, batch);
                }
                else
                    SetUniform(sd, i, userData, size, 0, batch);
                userData += size;
            }
        }

        template void ShaderInterfaceBase<D3D1x::Uniform, D3D1x::ShaderPair>::SetUserUniforms(const D3D1x::ShaderPair&, const MatrixPoolImpl::HMatrix&, int);
    }
}
}   // namespace ns_Scaleform_Render_ShaderInterfaceBase_SetUserUniforms

// @f4 0x1421522e0
namespace ns_Scaleform_Render_ProfileModifier_ShouldDrawCachedPrimArea {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_Render_ProfileModifier_ShouldDrawCachedPrimArea()
{
    return false;
}
}   // namespace ns_Scaleform_Render_ProfileModifier_ShouldDrawCachedPrimArea

// @f4 0x1421522f0
namespace ns_Scaleform_Render_ProfileViews_ShouldDrawCachedPrimArea {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_Render_ProfileViews_ShouldDrawCachedPrimArea()
{
    return false;
}
}   // namespace ns_Scaleform_Render_ProfileViews_ShouldDrawCachedPrimArea

// @f4 0x142152300
namespace ns_Scaleform_Render_ProfileModifier_ShouldDrawMaskVisible {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_Render_ProfileModifier_ShouldDrawMaskVisible()
{
    return false;
}
}   // namespace ns_Scaleform_Render_ProfileModifier_ShouldDrawMaskVisible

// @f4 0x142152310
namespace ns_Scaleform_Render_ProfileViews_ShouldDrawMaskVisible {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_Render_ProfileViews_ShouldDrawMaskVisible()
{
    return false;
}
}   // namespace ns_Scaleform_Render_ProfileViews_ShouldDrawMaskVisible

// @f4 0x142152320
namespace ns_Scaleform_Render_D3D1x_FenceWrapperList_Shutdown {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
};

void Scaleform_Render_FenceWrapperList_Shutdown(void*);

void Scaleform_Render_D3D1x_FenceWrapperList_Shutdown(Object* apArg1)
{
    if (apArg1->m20 != 0)
    {
        apArg1->m20->vf2();
    }
    apArg1->m20 = 0;
    Scaleform_Render_FenceWrapperList_Shutdown(apArg1);
}
}   // namespace ns_Scaleform_Render_D3D1x_FenceWrapperList_Shutdown

// @f4 0x142152350
namespace ns_Scaleform_Render_FenceWrapperList_Shutdown {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct FenceWrapperEntry;

struct FenceLink
{
    FenceWrapperEntry* previous;
    FenceWrapperEntry* next;
};

struct EntryHeader
{
    uint8_t unknown000[0x10];
};

struct FenceWrapperEntry : EntryHeader, FenceLink
{
};

struct FenceWrapperList
{
    uint8_t unknown000[8];
    FenceLink link;
};

void Scaleform_RefCountImpl_Release(FenceWrapperEntry* entry);

void Scaleform_Render_FenceWrapperList_Shutdown(FenceWrapperList* object)
{
    FenceLink* link = &object->link;
    while (link->next != static_cast<FenceWrapperEntry*>(link))
    {
        FenceWrapperEntry* node = object->link.next;
        node->previous->next = node->next;
        node->next->previous = node->previous;
        node->previous = (FenceWrapperEntry*)-1;
        node->next = (FenceWrapperEntry*)-1;
        Scaleform_RefCountImpl_Release(node);
    }
}
}   // namespace ns_Scaleform_Render_FenceWrapperList_Shutdown

// @f4 0x1421523c0
namespace ns_Scaleform_Render_D3D1x_RenderEvent_ShutdownEvents {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
};

extern Object* Scaleform_Render_D3D1x_RenderEvent_pContext;

void Scaleform_Render_D3D1x_RenderEvent_ShutdownEvents()
{
    Scaleform_Render_D3D1x_RenderEvent_pContext->vf2();
    Scaleform_Render_D3D1x_RenderEvent_pContext = 0;
}
}   // namespace ns_Scaleform_Render_D3D1x_RenderEvent_ShutdownEvents

// @f4 0x1421523f0
namespace ns_Scaleform_Render_D3D1x_HAL_ShutdownHAL {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual unsigned char vf3();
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
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void* vf27();
    uint8_t pad8[0x8];
    unsigned char m10;
    uint8_t pad11[0x8f];
    void* ma0;
    uint8_t pada8[0x2b0];
    unsigned char m358;
    uint8_t pad359[0x3832f];
    Object9* m38688;
    Object8* m38690;
    Object3* m38698;
    Object4* m386a0;
    unsigned char m386a8;
    uint8_t pad386a9[0x21f];
    unsigned char m388c8;
    uint8_t pad388c9[0xef];
    void* m389b8;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2();
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2();
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2();
};

struct Object5
{
    uint8_t pad0[0xb0];
    Object6* mb0;
    Object7* mb8;
    unsigned char mc0;
};

struct Object6
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2();
};

struct Object7
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2();
};

struct Object8
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2();
};

struct Object9
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2();
};

extern Object2* Scaleform_Render_D3D1x_RenderEvent_pContext;
void* Scaleform_RefCountImpl_Release(void*);
void* Scaleform_Render_D3D1x_TextureManager_Reset(void*);
void* Scaleform_Render_D3D1x_FenceWrapperList_SetDevice(void*, int, int);
void* Scaleform_Render_D3D1x_HAL_destroyBlendStates(Object*);
void* Scaleform_Render_D3D1x_HAL_destroyConstantBuffers(Object*);
void* Scaleform_Render_D3D1x_HAL_destroyDepthStencilStates(Object*);
void* Scaleform_Render_D3D1x_HAL_destroyRasterStates(Object*);
void* Scaleform_Render_RenderSync_ReleaseOutstandingFrames(Object5*);
void* Scaleform_Render_D3D1x_MeshCache_Reset(void*);
void* Scaleform_Render_D3D1x_ShaderManager_Reset(void*);

bool Scaleform_Render_D3D1x_HAL_ShutdownHAL(Object* apArg1)
{
    if ((apArg1->m10 & 1) != 0)
    {
        unsigned char result = apArg1->vf3();
        if (result == 0)
        {
            return 0;
        }
        Scaleform_Render_D3D1x_RenderEvent_pContext->vf2();
        Scaleform_Render_D3D1x_RenderEvent_pContext = 0;
        Scaleform_Render_D3D1x_HAL_destroyBlendStates(apArg1);
        Scaleform_Render_D3D1x_HAL_destroyDepthStencilStates(apArg1);
        Scaleform_Render_D3D1x_HAL_destroyRasterStates(apArg1);
        Scaleform_Render_D3D1x_HAL_destroyConstantBuffers(apArg1);
        if (apArg1->m38698 != 0)
        {
            apArg1->m38698->vf2();
        }
        (&apArg1->m38698)[0] = 0;
        if (apArg1->m386a0 != 0)
        {
            apArg1->m386a0->vf2();
        }
        (&apArg1->m386a0)[0] = 0;
        apArg1->vf27();
        if (apArg1->ma0 != 0)
        {
            Scaleform_RefCountImpl_Release(apArg1->ma0);
        }
        apArg1->ma0 = 0;
        Object5* sub = (Object5*)&apArg1->m388c8;
        if (sub->mb0 != 0)
        {
            sub->mb0->vf2();
        }
        (&sub->mb0)[0] = 0;
        if (sub->mb8 != 0)
        {
            sub->mb8->vf2();
        }
        (&sub->mb8)[0] = 0;
        Scaleform_Render_RenderSync_ReleaseOutstandingFrames(sub);
        Scaleform_Render_D3D1x_FenceWrapperList_SetDevice(&sub->mc0, 0, 0);
        Scaleform_Render_D3D1x_TextureManager_Reset(apArg1->m389b8);
        if (apArg1->m389b8 != 0)
        {
            Scaleform_RefCountImpl_Release(apArg1->m389b8);
        }
        apArg1->m389b8 = 0;
        Scaleform_Render_D3D1x_ShaderManager_Reset(&apArg1->m358);
        Scaleform_Render_D3D1x_MeshCache_Reset(&apArg1->m386a8);
        apArg1->m38690->vf2();
        Object9* value21 = apArg1->m38688;
        apArg1->m38690 = 0;
        value21->vf2();
        apArg1->m38688 = 0;
    }
    return true;
}
}   // namespace ns_Scaleform_Render_D3D1x_HAL_ShutdownHAL

// @f4 0x142152580
namespace ns_Scaleform_Render_StaticShaderManager_StaticShaderForFill_Scaleform_Render_PrimitiveFill_u_int_u_int {
class Texture
{
public:
    __declspec(nothrow) virtual void Slot0() = 0;
    __declspec(nothrow) virtual void Slot1() = 0;
    __declspec(nothrow) virtual void Slot2() = 0;
    __declspec(nothrow) virtual void Slot3() = 0;
    __declspec(nothrow) virtual uint32_t GetFormat() = 0;
};

struct PrimitiveFill
{
    uint8_t pad0[0x10];
    uint32_t m_type;
    uint8_t pad14[0xc];
    Texture* m_texture;
};

class ProfileViews
{
public:
    __declspec(nothrow) virtual void Slot0() = 0;
    __declspec(nothrow) virtual void Slot1() = 0;
    __declspec(nothrow) virtual void Slot2() = 0;
    __declspec(nothrow) virtual void Slot3() = 0;
    __declspec(nothrow) virtual void Slot4() = 0;
    __declspec(nothrow) virtual void Slot5() = 0;
    __declspec(nothrow) virtual void Slot6() = 0;
    __declspec(nothrow) virtual void Slot7() = 0;
    __declspec(nothrow) virtual void Slot8() = 0;
    __declspec(nothrow) virtual uint32_t GetFillType(uint32_t type) = 0;
};

struct StaticShaderManager
{
    void* VTable;
    uint8_t pad8[0x20];
    ProfileViews* Profiler;

    __declspec(nothrow) uint32_t StaticShaderForFill(PrimitiveFill* pfill, uint32_t& fillflags, uint32_t batchType);
};

extern "C" __declspec(nothrow) uint32_t Scaleform_Render_ImageData_GetFormatPlaneCount(uint32_t format);
extern "C" __declspec(nothrow) uint32_t Scaleform_Render_StaticShaderManager_StaticShaderForFill_Scaleform_Render_PrimitiveFillType_u_int_u_int(StaticShaderManager* manager, uint32_t fillType, uint32_t& fillflags, uint32_t batchType);

uint32_t StaticShaderManager::StaticShaderForFill(PrimitiveFill* pfill, uint32_t& fillflags, uint32_t batchType)
{
    uint32_t type = pfill->m_type;
    uint32_t fillType = Profiler->GetFillType(type);
    uint32_t primitiveType = 0;
    uint32_t shaderFlags = 0;

    if (fillType - 5u > 1u)
        goto fallback;

    primitiveType = pfill->m_type;
    if (primitiveType - 5u > 3u && static_cast<int32_t>(primitiveType) < 0xb)
        goto fallback;

    if (Scaleform_Render_ImageData_GetFormatPlaneCount(pfill->m_texture->GetFormat()) < 3u)
        goto fallback;

    shaderFlags = (pfill->m_type == 6u) ? 0x40020u : 0x40000u;
    if (Scaleform_Render_ImageData_GetFormatPlaneCount(pfill->m_texture->GetFormat()) == 4u)
        shaderFlags += 0x2000u;

    if (shaderFlags != 0x20800u)
    {
        uint32_t flags = fillflags;
        if ((flags & 0xcu) == 0xcu)
            shaderFlags += 0x100u;
        else if (flags & 8u)
            shaderFlags += 0x10u;
    }

    switch (batchType)
    {
    case 1u:
        shaderFlags += 2u;
        break;
    case 2u:
        shaderFlags += 4u;
        break;
    }

    if (fillflags & 1u)
        ++shaderFlags;
    if (fillflags & 0x10u)
        shaderFlags += 8u;

    return shaderFlags;

fallback:
    return Scaleform_Render_StaticShaderManager_StaticShaderForFill_Scaleform_Render_PrimitiveFillType_u_int_u_int(this, fillType, fillflags, batchType);
}
}   // namespace ns_Scaleform_Render_StaticShaderManager_StaticShaderForFill_Scaleform_Render_PrimitiveFill_u_int_u_int

// @f4 0x142152690
namespace ns_Scaleform_Render_StaticShaderManager_StaticShaderForFill_Scaleform_Render_PrimitiveFillType_u_int_u_int {
uint32_t Scaleform_Render_StaticShaderManager_StaticShaderForFill_Scaleform_Render_PrimitiveFillType_u_int_u_int(void* context, int32_t format, uint32_t* flags, uint32_t count)
{
    uint32_t result;

    switch (format)
    {
    case 3:
        result = 0x8001u;
        break;
    case 4:
        result = 0x8021u;
        break;
    case 5:
        result = 1u;
        break;
    case 6:
        result = 0x21u;
        break;
    case 7:
        result = 0x401u;
        break;
    case 8:
        result = 0x421u;
        break;
    case 9:
        result = 0x201u;
        break;
    case 10:
        result = 0x221u;
        break;
    case 11:
        result = 0x21000u;
        break;
    case 12:
        *flags |= 8u;
        result = 0x20800u;
        goto countAdjust;
    default:
        *flags &= ~8u;
        result = 0x20000u;
        break;
    }

    {
        uint32_t bits = *flags;
        if ((bits & 0xCu) == 0xCu)
            result += 0x100u;
        else if (bits & 8u)
            result += 0x10u;
    }

countAdjust:
    switch (count)
    {
    case 1:
        result += 2u;
        break;
    case 2:
        result += 4u;
        break;
    }

    {
        uint32_t bits = *flags;
        if (bits & 1u)
            ++result;
        if (bits & 2u)
            result += 0x40u;
        if (bits & 0x10u)
            result += 8u;
    }

    return result;
}
}   // namespace ns_Scaleform_Render_StaticShaderManager_StaticShaderForFill_Scaleform_Render_PrimitiveFillType_u_int_u_int

// @f4 0x142152780
namespace ns_Scaleform_Render_D3D1x_FenceWrapper_WaitFence {
class Worker
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual int unke8(void* arg, int a, int b, int c);
};

struct TaskOwner
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Worker* worker;
    void* task;
};

void Scaleform_Thread_Sleep(int unused);

void Scaleform_Render_D3D1x_FenceWrapper_WaitFence(TaskOwner* owner)
{
    Worker* worker = owner->worker;
    void* task = owner->task;

    while (worker->unke8(task, 0, 0, 0))
    {
        Scaleform_Thread_Sleep(0);
        worker = owner->worker;
        task = owner->task;
    }
}
}   // namespace ns_Scaleform_Render_D3D1x_FenceWrapper_WaitFence

// @f4 0x1421527f0
namespace ns_Scaleform_Render_D3D1x_RenderSync_WaitFence {
typedef void (*Callback0V)(void);
typedef void (*Callback1V)(uint64_t);
extern void Scaleform_Render_D3D1x_FenceWrapper_WaitFence(uint64_t);

void Scaleform_Render_D3D1x_RenderSync_WaitFence(int64_t *argument1,uint64_t argument2,int64_t argument3)
{
  if (argument3 != 0) {
    if (argument3 == argument1[0x15]) {
      ((Callback0V)(*(uint64_t *)(*argument1 + 0x10)))();
      ((Callback1V)(*(uint64_t *)(*argument1 + 8)))((uint64_t)(argument1));
    }
    Scaleform_Render_D3D1x_FenceWrapper_WaitFence((uint64_t)(argument3));
  }
  return;
}
}   // namespace ns_Scaleform_Render_D3D1x_RenderSync_WaitFence

// @f4 0x142152850
namespace ns_Scaleform_Render_D3D1x_FenceWrapperList_allocateWrapper {
struct Allocator
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void* Allocate(uint32_t size, uint32_t align);
};

extern Allocator* Scaleform_Memory_pGlobalHeap;

struct Source
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
    void* unk28;
};

void Scaleform_Render_D3D1x_FenceWrapper_ctor(void* dest, void* src1, void* src2);

void Scaleform_Render_D3D1x_FenceWrapperList_allocateWrapper(Source* source)
{
    Allocator* allocator = Scaleform_Memory_pGlobalHeap;
    void* block = allocator->Allocate(0x30, 0);
    if (block)
        Scaleform_Render_D3D1x_FenceWrapper_ctor(block, source->unk20, source->unk28);
}
}   // namespace ns_Scaleform_Render_D3D1x_FenceWrapperList_allocateWrapper

// @f4 0x142152890
namespace ns_Scaleform_Render_HAL_applyBlendModeEnableImpl {
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_HAL_applyBlendModeEnableImpl() {
}
}   // namespace ns_Scaleform_Render_HAL_applyBlendModeEnableImpl

// @f4 0x142152a20
namespace ns_Scaleform_Render_D3D1x_HAL_applyRasterModeImpl {
typedef void (*Callback2V)(uint64_t, uint64_t);

void Scaleform_Render_D3D1x_HAL_applyRasterModeImpl(int64_t argument1,int argument2)
{
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(argument1 + 0x38690) + 0x158)))((uint64_t)(*(int64_t **)(argument1 + 0x38690)), (uint64_t)(*(uint64_t *)(argument1 + 0x38b50 + (int64_t)argument2 * 8)));
  return;
}
}   // namespace ns_Scaleform_Render_D3D1x_HAL_applyRasterModeImpl

// @f4 0x142152b50
namespace ns_Scaleform_Render_HAL_checkState {
struct FlagsHolder
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t flags;
};

void Scaleform_Render_HAL_checkState_EmitWarnings(void* object);

bool Scaleform_Render_HAL_checkState(FlagsHolder* object, uint32_t mask)
{
    if ((object->flags & mask) != mask)
    {
        Scaleform_Render_HAL_checkState_EmitWarnings(object);
        return false;
    }
    return true;
}
}   // namespace ns_Scaleform_Render_HAL_checkState
