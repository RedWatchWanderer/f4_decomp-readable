// Functions of Scaleform/render/d3d1x/D3D1x_HAL in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <type_traits>
#include <string.h>

// @f4 0x142149550
namespace ns_Scaleform_Render_operator_mul_D3D1x_HAL {
namespace Scaleform { namespace Render {
template<class T> class Matrix2x4Data { public: T M[2][4]; };
template<class T> class Matrix2x4 : public Matrix2x4Data<T> {
public:
    Matrix2x4(const Matrix2x4& other)
    {
        M[0][0] = other.M[0][0]; M[0][1] = other.M[0][1];
        M[0][2] = other.M[0][2]; M[0][3] = other.M[0][3];
        M[1][0] = other.M[1][0]; M[1][1] = other.M[1][1];
        M[1][2] = other.M[1][2]; M[1][3] = other.M[1][3];
    }

    Matrix2x4& Prepend(const Matrix2x4& m)
    {
        const Matrix2x4 old(*this);
        M[0][0] = old.M[0][0] * m.M[0][0] + old.M[0][1] * m.M[1][0];
        M[1][0] = old.M[1][0] * m.M[0][0] + old.M[1][1] * m.M[1][0];
        M[0][1] = old.M[0][0] * m.M[0][1] + old.M[0][1] * m.M[1][1];
        M[1][1] = old.M[1][0] * m.M[0][1] + old.M[1][1] * m.M[1][1];
        M[0][2] = M[1][2] = 0;
        M[0][3] += old.M[0][0] * m.M[0][3] + old.M[0][1] * m.M[1][3];
        M[1][3] += old.M[1][0] * m.M[0][3] + old.M[1][1] * m.M[1][3];
        return *this;
    }
};

// src: PC_PDB_2019 0x142149550
const Matrix2x4<float> operator*(const Matrix2x4<float>& m1, const Matrix2x4<float>& m2)
{
    return Matrix2x4<float>(m1).Prepend(m2);
}
}}
}   // namespace ns_Scaleform_Render_operator_mul_D3D1x_HAL

// @f4 0x14214b960
namespace ns_Scaleform_Render_ShaderHAL_DrawableCopyback {
struct ID3D11InputLayout;
struct ID3D11VertexShader;
struct ID3D11PixelShader;
struct ID3D11ShaderResourceView;
struct ID3D11SamplerState;

namespace Scaleform
{
// src: Reasoned names for the heap interface and tagged string storage.
class MemoryHeap
{
public:
    virtual void ReservedSlot0();
    virtual void ReservedSlot1();
    virtual void ReservedSlot2();
    virtual void ReservedSlot3();
    virtual void ReservedSlot4();
    virtual void ReservedSlot5();
    virtual void ReservedSlot6();
    virtual void ReservedSlot7();
    virtual void ReservedSlot8();
    virtual void ReservedSlot9();
    virtual void ReservedSlot10();
    virtual void ReservedSlot11();
    virtual void Free(void* allocation);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

class String
{
public:
    String(const char* text);
    String(const String& other);
    void Release()
    {
        DataDesc* data = reinterpret_cast<DataDesc*>(TaggedData & ~uintptr_t(3));
        if (_InterlockedDecrement(&data->RefCount) == 0)
            Scaleform_Memory_pGlobalHeap->Free(data);
    }

private:
    struct DataDesc
    {
        size_t Size;
        long RefCount;
    };

    uintptr_t TaggedData;
};

namespace Render
{
class Texture;
struct VertexFormat;

// src: PC_PDB_2019 0x14214b960
template <class T>
class Matrix2x4Data
{
public:
    T M[2][4]; // src: Reasoned name for the row-major coefficients.
};

template <class T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};

// src: Reasoned names for the default image sampler mode.
struct ImageFillMode
{
    ImageFillMode() : Mode(0) {}
    ImageFillMode(const ImageFillMode& other) : Mode(other.Mode) {}

    unsigned char Mode;
};

enum EventType
{
    Event_DrawableCopyback = 22 // src: "HAL::DrawableCopyback"
};

class RenderEvent
{
public:
    virtual void ReservedSlot0();
    virtual void ReservedSlot1();
    virtual void Begin(String label); // src: Reasoned from the scoped render event.
    virtual void End(); // src: Reasoned from the scoped render event.
};

class ScopedRenderEvent
{
public:
    ScopedRenderEvent(RenderEvent& event, String label) : Event(event)
    {
        Event.Begin(label);
        label.Release();
    }

    void End()
    {
        Event.End();
    }

private:
    RenderEvent& Event;
};

namespace D3D1x
{
struct Uniform;
struct VertexShaderDesc;
struct ShaderDesc
{
    enum ShaderType
    {
        ST_Copyback = 3 // src: Reasoned from the copyback shader selection.
    };
};
class VertexShader;
class PixelShader;
class HAL;

// src: Reasoned names for the shader and input layout bindings.
struct ShaderPair
{
    const VertexShaderDesc* VertexDesc;
    const ShaderDesc* PixelDesc;
    VertexShader* Vertex;
    PixelShader* Pixel;
    ID3D11InputLayout* Layout;
};

class ShaderManager
{
    // src: PC_PDB_2019 0x14214b960. The shader manager occupies this subobject.
    std::aligned_storage<225648, 8>::type ManagerState;
};
}

// src: PC_PDB_2019 0x142152070
template <class UniformType, class ShaderPairType>
class ShaderInterfaceBase
{
public:
    void SetUniform(const ShaderPairType& shaders, unsigned index, const float* values,
                    unsigned count, unsigned batch, unsigned arrayOffset);

protected:
    // src: Reasoned names for the constant and resource state used by the shader interface.
    float UniformData[1024];
    bool UniformSet[256];
    struct ShaderBindings
    {
        ID3D11VertexShader* VertexShader;
        ID3D11PixelShader* PixelShader;
        ID3D11InputLayout* InputLayout;
    };
    ShaderBindings AppliedShaders;
    bool HasAppliedShaders;
    ID3D11ShaderResourceView* AppliedTextures[4];
    bool PrimitiveOpen;
};

namespace D3D1x
{
// src: PC_PDB_2019 0x14233c6a0
class ShaderInterface : public ShaderInterfaceBase<Uniform, ShaderPair>
{
public:
    bool SetStaticShader(ShaderDesc::ShaderType type, const VertexFormat* format);
    void SetTexture(ShaderPair shaders, unsigned index, Texture* texture,
                    ImageFillMode fillMode, unsigned stage);
    void Finish(unsigned meshCount);

    void BeginPrimitive()
    {
        if (PrimitiveOpen)
            return;

        PrimitiveOpen = true;
        memset(&AppliedShaders, 0, sizeof(AppliedShaders));
        HasAppliedShaders = false;
        memset(AppliedTextures, 0, sizeof(AppliedTextures));
    }

    const ShaderPair& GetCurrentShaders() const { return CurrentShaders; }

private:
    HAL* RenderHAL;
    ShaderPair CurrentShaders;
    ID3D11SamplerState* AppliedSamplers[3];
};
}

// src: PC_PDB_2019 0x142332fd0
class HAL
{
public:
    virtual void ReservedSlot0();
    virtual void ReservedSlot1();
    virtual void ReservedSlot2();
    virtual void ReservedSlot3();
    virtual void ReservedSlot4();
    virtual void ReservedSlot5();
    virtual void ReservedSlot6();
    virtual void ReservedSlot7();
    virtual void ReservedSlot8();
    virtual void ReservedSlot9();
    virtual void ReservedSlot10();
    virtual void ReservedSlot11();
    virtual void ReservedSlot12();
    virtual void ReservedSlot13();
    virtual void ReservedSlot14();
    virtual void ReservedSlot15();
    virtual void ReservedSlot16();
    virtual void ReservedSlot17();
    virtual void ReservedSlot18();
    virtual void ReservedSlot19();
    virtual void ReservedSlot20();
    virtual void ReservedSlot21();
    virtual void ReservedSlot22();
    virtual void ReservedSlot23();
    virtual void ReservedSlot24();
    virtual void ReservedSlot25();
    virtual void ReservedSlot26();
    virtual void ReservedSlot27();
    virtual void ReservedSlot28();
    virtual void ReservedSlot29();
    virtual void ReservedSlot30();
    virtual void ReservedSlot31();
    virtual void ReservedSlot32();
    virtual void ReservedSlot33();
    virtual void ReservedSlot34();
    virtual void ReservedSlot35();
    virtual void ReservedSlot36();
    virtual void ReservedSlot37();
    virtual void ReservedSlot38();
    virtual void ReservedSlot39();
    virtual void ReservedSlot40();
    virtual void ReservedSlot41();
    virtual void ReservedSlot42();
    virtual void ReservedSlot43();
    virtual void ReservedSlot44();
    virtual void ReservedSlot45();
    virtual void ReservedSlot46();
    virtual void ReservedSlot47();
    virtual void ReservedSlot48();
    virtual void ReservedSlot49();
    virtual void ReservedSlot50();
    virtual void ReservedSlot51();
    virtual void ReservedSlot52();
    virtual void ReservedSlot53();
    virtual void ReservedSlot54();
    virtual void ReservedSlot55();
    virtual void ReservedSlot56();
    virtual void ReservedSlot57();
    virtual void ReservedSlot58();
    virtual void ReservedSlot59();
    virtual RenderEvent& GetEvent(EventType event);
    virtual void ReservedSlot61();
    virtual void ReservedSlot62();
    virtual void ReservedSlot63();
    virtual void ReservedSlot64();
    virtual void ReservedSlot65();
    virtual void ReservedSlot66();
    virtual void ReservedSlot67();
    virtual void ReservedSlot68();
    virtual void ReservedSlot69();
    virtual void ReservedSlot70();
    virtual void ReservedSlot71();
    virtual void ReservedSlot72();
    virtual void ReservedSlot73();
    virtual void ReservedSlot74();
    virtual void drawScreenQuad(); // src: PC_PDB_2019 0x142154900

private:
    // src: PC_PDB_2019 0x14214b960. The base subobject ends at Shader.
    std::aligned_storage<808, 8>::type RenderState;
};

// src: PC_PDB_2019 0x14214b960
template <class Manager, class Interface>
class ShaderHAL : public HAL
{
public:
    virtual void DrawableCopyback(Texture* source, const Matrix2x4<float>& mvpOriginal,
                                  const Matrix2x4<float>& texgen, unsigned int flagMask);

private:
    const D3D1x::ShaderPair Shader;
    Manager SManager;
    Interface ShaderData;
    VertexFormat* MappedXY16iAlphaTexture[3];
    VertexFormat* MappedXY16iAlphaSolid[3];
};

enum CopybackUniform
{
    Uniform_MVP = 12,     // src: Reasoned from the transformed quad.
    Uniform_Texture = 19, // src: Reasoned from the source texture binding.
    Uniform_Texgen = 20   // src: Reasoned from the texture coordinate matrix.
};

// src: PC_PDB_2019 0x14214b960
template <>
void ShaderHAL<D3D1x::ShaderManager, D3D1x::ShaderInterface>::DrawableCopyback(
    Texture* source, const Matrix2x4<float>& mvpOriginal, const Matrix2x4<float>& texgen,
    unsigned int)
{
    ScopedRenderEvent event(GetEvent(Event_DrawableCopyback), String("HAL::DrawableCopyback"));

    D3D1x::ShaderInterface& shaderData = ShaderData;
    shaderData.SetStaticShader(D3D1x::ShaderDesc::ST_Copyback, MappedXY16iAlphaTexture[1]);
    shaderData.BeginPrimitive();

    Matrix2x4Data<float> mvp = {{
        { mvpOriginal.M[0][0], mvpOriginal.M[0][1], mvpOriginal.M[0][2], mvpOriginal.M[0][3] },
        { mvpOriginal.M[1][0], mvpOriginal.M[1][1], mvpOriginal.M[1][2], mvpOriginal.M[1][3] }
    }};
    shaderData.SetUniform(shaderData.GetCurrentShaders(), Uniform_MVP, mvp.M[0], 8, 0, 0);
    shaderData.SetUniform(shaderData.GetCurrentShaders(), Uniform_Texgen, texgen.M[0], 8, 0, 0);
    shaderData.SetTexture(shaderData.GetCurrentShaders(), Uniform_Texture, source, ImageFillMode(), 0);
    shaderData.Finish(1);
    drawScreenQuad();
    event.End();
}
}
}
}   // namespace ns_Scaleform_Render_ShaderHAL_DrawableCopyback

// @f4 0x14214bce0
namespace ns_Scaleform_Render_StaticShaderManager_DrawableFinish {
// src: PC_PDB_2019 0x14214bce0 (function name, parameter names)
// src: PDB 1.10.155 (class, struct and member names, template arguments and layouts of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (class template Size)
        template <class T>
        class Size
        {
        public:
            Size() {}
            Size(const Size<T>& sz) { Width = sz.Width; Height = sz.Height; }

            T Width;
            T Height;
        };

        // src: PDB 1.10.155 (class template Matrix2x4, written after the Scaleform GFx 4.3 source: the data sits in a base so the float form can be 16-byte aligned)
        template <class T>
        class Matrix2x4Data
        {
        public:
            static const unsigned Rows = 2;
            T M[Rows][4];
        };

        template <>
        class Matrix2x4Data<float>
        {
        public:
            static const unsigned Rows = 2;
            __declspec(align(16)) float M[Rows][4];
        };

        template <class T>
        class Matrix2x4 : public Matrix2x4Data<T>
        {
        public:
            using Matrix2x4Data<T>::M;
            Matrix2x4() {}
            Matrix2x4(T m00, T m01, T m02, T m03, T m10, T m11, T m12, T m13)
            {
                M[0][0] = m00; M[0][1] = m01; M[0][2] = m02; M[0][3] = m03;
                M[1][0] = m10; M[1][1] = m11; M[1][2] = m12; M[1][3] = m13;
            }
            Matrix2x4(const Matrix2x4& src) { *this = src; }

            Matrix2x4& operator=(const Matrix2x4& src)
            {
                M[0][0] = src.M[0][0]; M[0][1] = src.M[0][1]; M[0][2] = src.M[0][2]; M[0][3] = src.M[0][3];
                M[1][0] = src.M[1][0]; M[1][1] = src.M[1][1]; M[1][2] = src.M[1][2]; M[1][3] = src.M[1][3];
                return *this;
            }

            T& Tx() { return M[0][3]; }
            T& Ty() { return M[1][3]; }

            static Matrix2x4 Translation(T dx, T dy) { return Matrix2x4(1, 0, 0, dx, 0, 1, 0, dy); }
            static Matrix2x4 Scaling(T sx, T sy) { return Matrix2x4(sx, 0, 0, 0, 0, sy, 0, 0); }

            Matrix2x4& Prepend(const Matrix2x4& m)
            {
                Matrix2x4 t = *this;
                M[0][0] = t.M[0][0] * m.M[0][0] + t.M[0][1] * m.M[1][0];
                M[1][0] = t.M[1][0] * m.M[0][0] + t.M[1][1] * m.M[1][0];
                M[0][1] = t.M[0][0] * m.M[0][1] + t.M[0][1] * m.M[1][1];
                M[1][1] = t.M[1][0] * m.M[0][1] + t.M[1][1] * m.M[1][1];
                M[0][2] = M[1][2] = 0;
                M[0][3] = t.M[0][0] * m.M[0][3] + t.M[0][1] * m.M[1][3] + t.M[0][3];
                M[1][3] = t.M[1][0] * m.M[0][3] + t.M[1][1] * m.M[1][3] + t.M[1][3];
                return *this;
            }

            Matrix2x4& PrependScaling(T sx, T sy) { return Prepend(Scaling(sx, sy)); }
            Matrix2x4& PrependTranslation(T dx, T dy)
            {
                M[0][3] += M[0][0] * dx + M[0][1] * dy;
                M[1][3] += M[1][0] * dx + M[1][1] * dy;
                return *this;
            }
        };

        // src: PDB 1.10.155 (class and struct stand-ins: only named)
        class Cxform;
        class Texture;
        struct VertexFormat;

        // src: PDB 1.10.155 (enums of the image fill mode, written after the Scaleform GFx 4.3 source)
        enum WrapMode
        {
            Wrap_Repeat = 0x00,
            Wrap_Clamp = 0x01
        };
        enum SampleMode
        {
            Sample_Point = 0x00,
            Sample_Linear = 0x02
        };

        // src: PDB 1.10.155 (struct ImageFillMode)
        struct ImageFillMode
        {
            unsigned char Fill;
            ImageFillMode(WrapMode wrap, SampleMode sample) : Fill((unsigned char)(wrap | sample)) {}
            ImageFillMode(const ImageFillMode& s) : Fill(s.Fill) {}
        };

        namespace D3D1x
        {
            struct Uniform;
            struct ShaderDesc;
            class Texture;
            struct VertexShader;
            struct FragShader;

            // src: PDB 1.10.155 (struct UniformVar, written after the Scaleform GFx 4.3 source)
            struct UniformVar
            {
                short Location;
                short ShadowOffset;
                unsigned char ElementSize;
                short Size;
                unsigned char ElementCount;
                unsigned char BatchSize;
            };

            // src: PDB 1.10.155 (struct BatchVar)
            struct BatchVar
            {
                signed char Array;
                signed char Offset;
                unsigned char Size;
            };

            // src: PDB 1.10.155 (struct, the shader descriptions: only the uniform tables are used here)
            struct VertexShaderDesc
            {
                unsigned char unknown000[0x20];
                const UniformVar* Uniforms;         // +0x20
                const BatchVar* BatchUniforms;      // +0x28
                unsigned char unknown030[0x88];
            };
            struct FragShaderDesc
            {
                unsigned char unknown000[0x20];
                const UniformVar* Uniforms;         // +0x20
                const BatchVar* BatchUniforms;      // +0x28
            };

            // src: PDB 1.10.155 (struct, the pair of current shaders)
            struct ShaderPair
            {
                const VertexShader* pVS;
                const VertexShaderDesc* pVDesc;
                const FragShader* pFS;
                const FragShaderDesc* pFDesc;
                const VertexFormat* pVFormat;
            };
        }

        // src: PDB 1.10.155 (uniform slot numbers, the ones used here)
        namespace Uniforms
        {
            enum
            {
                SU_mvp = 0xc,
                SU_tex = 0x13,
                SU_texgen = 0x14
            };
        }

        // src: PDB 1.10.155 (class template ShaderInterfaceBase: the uniform and texture bookkeeping)
        template <class UniformT, class ShaderPairT>
        class ShaderInterfaceBase
        {
        public:
            // src: PC_PDB_2019 0x142151fa0 (function name, parameter names)
            // @f4-second-body 0x142151fa0
            void SetUniform0(const ShaderPairT& sd, unsigned var, const float* v, unsigned n, unsigned index = 0, unsigned batch = 0)
            {
                if (sd.pVDesc->Uniforms[var].Size)
                    memcpy(UniformData + sd.pVDesc->Uniforms[var].ShadowOffset + sd.pVDesc->Uniforms[var].ElementSize * index, v, n * sizeof(float));
                if (sd.pFDesc->Uniforms[var].Size)
                    memcpy(UniformData + sd.pFDesc->Uniforms[var].ShadowOffset + sd.pFDesc->Uniforms[var].ElementSize * index, v, n * sizeof(float));
                UniformSet[var] = 1;
            }

            // src: PC_PDB_2019 0x142152070 (function name, parameter names)
            // @f4-second-body 0x142152070
            void SetUniform(const ShaderPairT& sd, unsigned var, const float* v, unsigned n, unsigned index = 0, unsigned batch = 0)
            {
                if (sd.pVDesc->BatchUniforms[var].Offset >= 0)
                {
                    unsigned arrayVar = sd.pVDesc->BatchUniforms[var].Array;
                    SetUniform0(sd, sd.pVDesc->BatchUniforms[var].Array, v, n,
                                batch * sd.pVDesc->Uniforms[arrayVar].BatchSize + sd.pVDesc->BatchUniforms[var].Offset + index);
                }
                else if (sd.pFDesc->BatchUniforms[var].Offset >= 0)
                {
                    unsigned arrayVar = sd.pFDesc->BatchUniforms[var].Array;
                    SetUniform0(sd, sd.pFDesc->BatchUniforms[var].Array, v, n,
                                batch * sd.pFDesc->Uniforms[arrayVar].BatchSize + sd.pFDesc->BatchUniforms[var].Offset + index);
                }
                else
                    SetUniform0(sd, var, v, n, index, batch);
            }

            void SetMatrix(const ShaderPairT& sd, unsigned var, const Matrix2x4<float>& m, unsigned index = 0, unsigned batch = 0)
            {
                const float* rows = &m.M[0][0];
                SetUniform(sd, var, rows, 8, index * 2, batch);
            }

            const ShaderPairT& GetCurrentShaders() const { return CurShaders; }

            float UniformData[0x440];           // +0x0
            unsigned char UniformSet[0x19];     // +0x1100
            Render::Texture* Textures[4];       // +0x1120
            bool PrimitiveOpen;                 // +0x1140
            unsigned char unknown141[0xf];
            ShaderPairT CurShaders;             // +0x1150
        };

        namespace D3D1x
        {
            // src: PDB 1.10.155 (class)
            class ShaderInterface : public ShaderInterfaceBase<Uniform, ShaderPair>
            {
            public:
                void SetTexture(ShaderPair pso, unsigned stage, Render::Texture* ptexture, Render::ImageFillMode fm, unsigned index = 0);
                void Finish(unsigned meshCount);
            };
        }

        // src: PDB 1.10.155 (class template; only the drawable finish entry is written here)
        template <class SDesc, class VSDesc, class UDesc, class SI, class Tex>
        class StaticShaderManager
        {
        public:
            enum DrawableImageFlags
            {
                CPF_HalfPixelOffset = 0x1,
                CPF_InvertedViewport = 0x2
            };

            bool DrawableFinish(unsigned srcCount, Render::Texture** tex, const Matrix2x4<float>* texgen, Size<int> texsize,
                                const Matrix2x4<float>& mvpOriginal, SI* psi, unsigned flags);
        };

        template <>
        bool StaticShaderManager<D3D1x::ShaderDesc, D3D1x::VertexShaderDesc, D3D1x::Uniform, D3D1x::ShaderInterface,
                                 D3D1x::Texture>::DrawableFinish(unsigned srcCount, Render::Texture** tex,
                                                                 const Matrix2x4<float>* texgen, Size<int> texsize,
                                                                 const Matrix2x4<float>& mvpOriginal,
                                                                 D3D1x::ShaderInterface* psi, unsigned flags)
        {
            const D3D1x::ShaderPair& pso = psi->GetCurrentShaders();

            Matrix2x4<float> mvp = mvpOriginal;

            if (flags & CPF_InvertedViewport)
            {
                mvp.PrependTranslation(0.0f, 1.0f);
                mvp.PrependScaling(1.0f, -1.0f);
            }
            if (flags & CPF_HalfPixelOffset)
            {
                mvp.Tx() -= 1.0f / texsize.Width;
                mvp.Ty() += 1.0f / texsize.Height;
            }

            psi->SetMatrix(pso, Uniforms::SU_mvp, mvp);

            for (unsigned i = 0; i < srcCount; ++i)
            {
                psi->SetTexture(pso, Uniforms::SU_tex, tex[i], ImageFillMode(Wrap_Clamp, Sample_Point), i);
                psi->SetMatrix(pso, Uniforms::SU_texgen, texgen[i], i);
            }
            psi->Finish(1);
            return true;
        }
    }
}
}   // namespace ns_Scaleform_Render_StaticShaderManager_DrawableFinish

// @f4 0x142151290
namespace ns_Scaleform_Render_ShaderInterfaceBase_SetMatrix_D3D1x_HAL {
// src: PC_PDB_2019 0x142151290
extern const unsigned char Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[16][5];
namespace Scaleform { namespace Render {
template<class T> class Matrix2x4 { public: T rows[2][4]; void SetToAppend(const Matrix2x4&,const Matrix2x4&,const Matrix2x4&); };
template<class T> class Matrix3x4 { public: T rows[3][4]; void MultiplyMatrix(const Matrix3x4&,const Matrix2x4<T>&); };
template<class T> class Matrix4x4 { public: T rows[4][4]; void MultiplyMatrix(const Matrix4x4&,const Matrix3x4<T>&); };
class MatrixState { public: char matrixData[0x1e0]; Matrix2x4<float> viewport; const Matrix4x4<float>& GetUVP() const; };
namespace MatrixPoolImpl {
struct DataHeader { void* owner; unsigned refs; unsigned short size; unsigned char units,format; };
class HMatrix {
public: DataHeader** handle;
    template<class M> const M& Get() const {
        DataHeader* data=*handle;
        int offset = Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[data->format&15][4]*16;
        return *reinterpret_cast<const M*>(reinterpret_cast<const char*>(data+1)+offset);
    }
    bool Has3D() const { return ((*handle)->format & 16)!=0; }
};
}
namespace D3D1x { struct Uniform; struct ShaderPair; }
template<class U,class S> class ShaderInterfaceBase {
public:
    void SetUniform(const S&,unsigned,const float*,unsigned,unsigned,unsigned);
    void SetMatrix(const S&,unsigned,const Matrix2x4<float>&,const MatrixPoolImpl::HMatrix&,const MatrixState*,unsigned,unsigned);
};
template<> void ShaderInterfaceBase<D3D1x::Uniform,D3D1x::ShaderPair>::SetMatrix(const D3D1x::ShaderPair& sd,unsigned var,const Matrix2x4<float>& m1,const MatrixPoolImpl::HMatrix& m2,const MatrixState* matrices,unsigned index,unsigned batch) {
    if (m2.Has3D()) {
        Matrix3x4<float> model;
        model.MultiplyMatrix(m2.Get<Matrix3x4<float> >(),m1);
        Matrix4x4<float> final;
        final.MultiplyMatrix(matrices->GetUVP(),model);
        SetUniform(sd,var,final.rows[0],16,index,batch);
    } else {
        Matrix2x4<float> final;
        final.SetToAppend(m1,m2.Get<Matrix2x4<float> >(),matrices->viewport);
        SetUniform(sd,var,final.rows[0],8,index*2,batch);
    }
}
}}
}   // namespace ns_Scaleform_Render_ShaderInterfaceBase_SetMatrix_D3D1x_HAL

// @f4 0x1421513e0
namespace ns_Scaleform_Render_StaticShaderManager_SetPrimitiveFill {
// src: PC_PDB_2019 0x1421513e0 (function name, parameter names, local names)
// src: PDB 1.10.155 (class, struct and member names, layouts and virtual slots of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (class template Ptr: the smart pointer, only the conversion to the pointer is used here)
    template <class T>
    class Ptr
    {
    public:
        T* operator->() const { return pObject; }
        operator T*() const { return pObject; }

        T* pObject;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (enum WrapMode and SampleMode, the values used here)
        enum WrapMode
        {
            Wrap_Clamp = 1
        };
        enum SampleMode
        {
            Sample_Linear = 2
        };

        // src: PDB 1.10.155 (enum PrimitiveFillType)
        enum PrimitiveFillType
        {
            PrimFill_None = 0,
            PrimFill_Mask = 1,
            PrimFill_SolidColor = 2,
            PrimFill_VColor = 3,
            PrimFill_VColor_EAlpha = 4,
            PrimFill_Texture = 5,
            PrimFill_Texture_EAlpha = 6,
            PrimFill_Texture_VColor = 7,
            PrimFill_Texture_VColor_EAlpha = 8,
            PrimFill_2Texture = 9,
            PrimFill_2Texture_EAlpha = 10,
            PrimFill_UVTexture = 11,
            PrimFill_UVTextureAlpha_VColor = 12,
            PrimFill_UVTextureDFAlpha_VColor = 13
        };

        // src: PDB 1.10.155 (enum PrimitiveFillFlags)
        enum PrimitiveFillFlags
        {
            FF_Multiply = 1,
            FF_Invert = 2,
            FF_AlphaWrite = 4,
            FF_Cxform = 8,
            FF_3DProjection = 0x10,
            FF_Blending = 0x20
        };

        // src: PDB 1.10.155 (class template Size)
        template <class T>
        class Size
        {
        public:
            T Width;
            T Height;
        };

        typedef Size<unsigned long> ImageSize;

        // src: PDB 1.10.155 (class template Matrix2x4, written after the Scaleform GFx 4.3 source: the data sits in a base so the float form can be 16-byte aligned)
        template <class T>
        class Matrix2x4Data
        {
        public:
            T M[2][4];
        };

        template <>
        class Matrix2x4Data<float>
        {
        public:
            __declspec(align(16)) float M[2][4];
        };

        template <class T>
        class Matrix2x4 : public Matrix2x4Data<T>
        {
        public:
            using Matrix2x4Data<T>::M;

            Matrix2x4() { SetIdentity(); }
            Matrix2x4(const Matrix2x4& src) { *this = src; }
            Matrix2x4& operator=(const Matrix2x4& src)
            {
                M[0][0] = src.M[0][0]; M[0][1] = src.M[0][1]; M[0][2] = src.M[0][2]; M[0][3] = src.M[0][3];
                M[1][0] = src.M[1][0]; M[1][1] = src.M[1][1]; M[1][2] = src.M[1][2]; M[1][3] = src.M[1][3];
                return *this;
            }

            void SetIdentity()
            {
                M[0][0] = 1; M[0][1] = 0; M[0][2] = 0; M[0][3] = 0;
                M[1][0] = 0; M[1][1] = 1; M[1][2] = 0; M[1][3] = 0;
            }

            Matrix2x4& Append(const Matrix2x4& m);
        };

        // The library's static identity matrix has no name in the shared map.
        extern const Matrix2x4<float> Scaleform_Render_Matrix2x4_float_Identity;

        // src: PDB 1.10.155 (class Color: the four 8-bit channels share the 32-bit value; the copy constructor is user-declared)
        class Color
        {
        public:
            struct Rgb32
            {
                unsigned char Blue;
                unsigned char Green;
                unsigned char Red;
                unsigned char Alpha;
            };

            Color() {}
            Color(const Color& c) { Channels = c.Channels; }
            Color(unsigned char red, unsigned char green, unsigned char blue, unsigned char a8 = 0)
            {
                Channels.Red = red;
                Channels.Green = green;
                Channels.Blue = blue;
                Channels.Alpha = a8;
            }

            unsigned char GetAlpha() const { return Channels.Alpha; }
            unsigned char GetRed() const { return Channels.Red; }
            unsigned char GetGreen() const { return Channels.Green; }
            unsigned char GetBlue() const { return Channels.Blue; }

            Rgb32 Channels;
        };

        // src: PDB 1.10.155 (class Cxform: two rows of four floats; the comparison stays in the library)
        class Cxform
        {
        public:
            bool operator!=(const Cxform& cx) const;
            bool RequiresBlend() const { return M[0][3] < 1.0f; }

            float M[2][4];
        };

        // The library's static identity transform has no name in the shared map.
        extern const Cxform Scaleform_Render_Cxform_Identity;

        // src: PDB 1.10.155 (struct ImageFillMode: one byte of wrap and sample bits; the copy constructor is user-declared)
        struct ImageFillMode
        {
            ImageFillMode(WrapMode wrap, SampleMode sample) : Fill((unsigned char)(wrap | sample)) {}
            ImageFillMode(const ImageFillMode& s) : Fill(s.Fill) {}

            unsigned char Fill;
        };

        // src: PDB 1.10.155 (class Texture: the stage count sits at +0x3d)
        class Texture
        {
        public:
            unsigned GetTextureStageCount() const { return TextureCount; }

            unsigned char unknown000[0x30];
            ImageSize ImgSize;                      // +0x30
            unsigned char unknown038[5];
            unsigned char TextureCount;             // +0x3d
        };

        // src: PDB 1.10.155 (class Mesh: the vertex matrix sits at +0xc0)
        class Mesh
        {
        public:
            unsigned char unknown000[0xc0];
            Matrix2x4<float> VertexMatrix;          // +0xc0
        };

        // src: PDB 1.10.155 (class MatrixState: only passed on here)
        class MatrixState;

        // src: PDB 1.10.155 (the matrix pool: handles to matrix data blocks; the element table has no name in the shared map)
        namespace MatrixPoolImpl
        {
            enum
            {
                Pool_DataUnitSize = 16
            };

            struct HMatrixConstants
            {
                enum ElementIndex
                {
                    Element_Cxform = 0,
                    Element_T0 = 1,
                    Element_T1 = 2,
                    Element_UserData = 3,
                    Element_Matrix = 4
                };

                enum FormatBits
                {
                    Has_TableMask = 15
                };

                struct ElementsInfo
                {
                    unsigned char Offsets[5];
                };
            };

            extern const HMatrixConstants::ElementsInfo Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[16];

            // src: PDB 1.10.155 (class DataHeader: sits in memory before every matrix data set; the format byte is at +0xf)
            class DataHeader : public HMatrixConstants
            {
            public:
                unsigned char* GetDataStart() { return (unsigned char*)this + Pool_DataUnitSize; }
                void* GetData(ElementIndex index) { return GetDataStart() + GetElementInfo().Offsets[index] * Pool_DataUnitSize; }
                Matrix2x4<float>* GetTextureMatrixPtr(ElementIndex e) { return (Matrix2x4<float>*)GetData(e); }
                Cxform* GetCxformPtr() { return (Cxform*)GetData(Element_Cxform); }
                const ElementsInfo& GetElementInfo() const { return Scaleform_Render_MatrixPoolImpl_HMatrixConstants_MatrixElementSizeTable[Format & Has_TableMask]; }
                bool FormatHasElement(ElementIndex index) { return (Format & (1 << index)) != 0; }

                void* pHandle;                      // +0x0
                unsigned long RefCount;             // +0x8
                short DataPageOffset;               // +0xc
                unsigned char UnitSize;             // +0xe
                unsigned char Format;               // +0xf
            };

            // src: PDB 1.10.155 (struct EntryHandle: points to the data header)
            struct EntryHandle
            {
                Matrix2x4<float>* GetTextureMatrixPtr(HMatrixConstants::ElementIndex e) { return pHeader->GetTextureMatrixPtr(e); }
                Cxform* GetCxformPtr() { return pHeader->GetCxformPtr(); }
                bool FormatHasElement(HMatrixConstants::ElementIndex index) const { return pHeader->FormatHasElement(index); }

                DataHeader* pHeader;
            };

            // src: PDB 1.10.155 (class HMatrix: a handle to the matrix data, the null handle points at the identity)
            class HMatrix : public HMatrixConstants
            {
            public:


                const Cxform& GetCxform() const
                {
                    if (!pHandle->FormatHasElement(Element_Cxform))
                        return Scaleform_Render_Cxform_Identity;
                    return *pHandle->GetCxformPtr();
                }

                const Matrix2x4<float>& GetTextureMatrix(unsigned index) const
                {
                    ElementIndex element = (ElementIndex)(Element_T0 + index);
                    if (!pHandle->FormatHasElement(element))
                        return Scaleform_Render_Matrix2x4_float_Identity;
                    return *pHandle->GetTextureMatrixPtr(element);
                }

                EntryHandle* pHandle;
            };
        }

        // src: PDB 1.10.155 (struct: the fill's data)
        struct PrimitiveFillData
        {
            PrimitiveFillType Type;                 // +0x0
            Color SolidColor;                       // +0x4
            ImageFillMode FillModes[2];             // +0x8
            Ptr<Texture> Textures[2];               // +0x10
            const void* pFormat;                    // +0x20
        };

        // The library's blend test on the fill data has no name in the shared map.
        bool Scaleform_Render_PrimitiveFillData_RequiresBlend(const PrimitiveFillData* data);
        // The library's solid test on a fill type has no name in the shared map.
        bool Scaleform_Render_PrimitiveFill_IsSolid(unsigned type);

        // src: PDB 1.10.155 (class PrimitiveFill: the fill data sits at +0x10)
        class PrimitiveFill
        {
        public:
            PrimitiveFillType GetType() const { return Data.Type; }
            Color GetSolidColor() const { return Data.SolidColor; }
            Texture* GetTexture(unsigned index) const { return Data.Textures[index]; }
            ImageFillMode GetFillMode(unsigned index) const { return Data.FillModes[index]; }

            unsigned char unknown000[0x10];
            PrimitiveFillData Data;                 // +0x10
            unsigned char unknown038[8];
        };

        // src: PDB 1.10.155 (class Primitive: only the mesh entry is used here)
        class Primitive
        {
        public:
            struct MeshEntry
            {
                MatrixPoolImpl::HMatrix M;          // +0x0
                Ptr<Mesh> pMesh;                    // +0x8
            };
        };

        // src: PDB 1.10.155 (class ProfileViews: the profiler; the slots this function calls are named, the others by their offset)
        class ProfileViews
        {
        public:
            virtual ~ProfileViews();
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknown030();
            virtual void unknown038();
            virtual void unknown040();
            virtual PrimitiveFillType GetFillType(PrimitiveFillType type) const;
            virtual Color GetColor(Color c) const;
            virtual void unknown058();
            virtual Cxform GetCxform(const Cxform& cx) const;
            virtual void SetFillFlags(unsigned flags);
        };

        // src: PDB 1.10.155 (struct VertexFormat: only named)
        struct VertexFormat;

        namespace D3D1x
        {
            struct Uniform;
            struct VertexShader;
            struct FragShader;

            // src: PDB 1.10.155 (class Texture: the renderer's texture)
            class Texture : public Render::Texture
            {
            };

            // src: PDB 1.10.155 (struct, the shader type values used here)
            struct ShaderDesc
            {
                enum ShaderType
                {
                    ST_None = 0
                };
            };

            // src: PDB 1.10.155 (struct UniformVar, written after the Scaleform GFx 4.3 source)
            struct UniformVar
            {
                short Location;
                short ShadowOffset;
                unsigned char ElementSize;
                short Size;
                unsigned char ElementCount;
                unsigned char BatchSize;
            };

            // src: PDB 1.10.155 (struct BatchVar)
            struct BatchVar
            {
                signed char Array;
                signed char Offset;
                unsigned char Size;
            };

            // src: PDB 1.10.155 (struct, the shader descriptions: only the uniform tables are used here)
            struct VertexShaderDesc
            {
                unsigned char unknown000[0x20];
                const UniformVar* Uniforms;         // +0x20
                const BatchVar* BatchUniforms;      // +0x28
                unsigned char unknown030[0x88];
            };
            struct FragShaderDesc
            {
                unsigned char unknown000[0x20];
                const UniformVar* Uniforms;         // +0x20
                const BatchVar* BatchUniforms;      // +0x28
            };

            // src: PDB 1.10.155 (struct, the pair of current shaders)
            struct ShaderPair
            {
                const VertexShader* pVS;
                const VertexShaderDesc* pVDesc;
                const FragShader* pFS;
                const FragShaderDesc* pFDesc;
                const VertexFormat* pVFormat;
            };
        }

        // src: PDB 1.10.155 (uniform slot numbers, the ones used here)
        namespace Uniforms
        {
            enum
            {
                SU_cxmul = 5,
                SU_cxadd = 4,
                SU_mvp = 0xc,
                SU_tex = 0x13,
                SU_texgen = 0x14
            };
        }

        // src: PDB 1.10.155 (class template ShaderInterfaceBase: the uniform bookkeeping; SetUniform0, SetUniform, SetColor, SetCxform and
        // GetParameterStage written in the class after the Scaleform GFx 4.3 source)
        template <class UniformT, class ShaderPairT>
        class ShaderInterfaceBase
        {
        public:
            unsigned GetParameterStage(const ShaderPairT& sd, unsigned var, int index = 0) const
            {
                if (sd.pVDesc->BatchUniforms[var].Offset >= 0 && index < sd.pVDesc->BatchUniforms[var].Size)
                    return 0x10000 | sd.pVDesc->BatchUniforms[var].Size;
                else if (sd.pVDesc->Uniforms[var].Location >= 0 && index < sd.pVDesc->Uniforms[var].Size)
                    return 0x10000 | sd.pVDesc->Uniforms[var].Size / sd.pVDesc->Uniforms[var].ElementSize;
                else if (sd.pFDesc->BatchUniforms[var].Offset >= 0 && index < sd.pFDesc->BatchUniforms[var].Size)
                    return 0x20000 | sd.pFDesc->BatchUniforms[var].Size;
                else if (sd.pFDesc->Uniforms[var].Location >= 0 && index < sd.pFDesc->Uniforms[var].Size)
                    return 0x20000 | sd.pFDesc->Uniforms[var].Size / sd.pVDesc->Uniforms[var].ElementSize;
                else
                    return 0;
            }

            void SetUniform0(const ShaderPairT& sd, unsigned var, const float* v, unsigned n, unsigned index = 0, unsigned batch = 0)
            {
                if (sd.pVDesc->Uniforms[var].Size)
                    memcpy(UniformData + sd.pVDesc->Uniforms[var].ShadowOffset + sd.pVDesc->Uniforms[var].ElementSize * index, v, n * sizeof(float));
                if (sd.pFDesc->Uniforms[var].Size)
                    memcpy(UniformData + sd.pFDesc->Uniforms[var].ShadowOffset + sd.pFDesc->Uniforms[var].ElementSize * index, v, n * sizeof(float));
                UniformSet[var] = 1;
            }

            void SetUniform(const ShaderPairT& sd, unsigned var, const float* v, unsigned n, unsigned index = 0, unsigned batch = 0)
            {
                if (sd.pVDesc->BatchUniforms[var].Offset >= 0)
                {
                    unsigned arrayVar = sd.pVDesc->BatchUniforms[var].Array;
                    SetUniform0(sd, sd.pVDesc->BatchUniforms[var].Array, v, n,
                                batch * sd.pVDesc->Uniforms[arrayVar].BatchSize + sd.pVDesc->BatchUniforms[var].Offset + index);
                }
                else if (sd.pFDesc->BatchUniforms[var].Offset >= 0)
                {
                    unsigned arrayVar = sd.pFDesc->BatchUniforms[var].Array;
                    SetUniform0(sd, sd.pFDesc->BatchUniforms[var].Array, v, n,
                                batch * sd.pFDesc->Uniforms[arrayVar].BatchSize + sd.pFDesc->BatchUniforms[var].Offset + index);
                }
                else
                    SetUniform0(sd, var, v, n, index, batch);
            }

            void SetColor(const ShaderPairT& sd, unsigned var, Color c, unsigned index = 0, unsigned batch = 0)
            {
                const float scale = 1.0f / 255.0f;
                float rgba[4] =
                {
                    c.GetRed() * scale, c.GetGreen() * scale,
                    c.GetBlue() * scale, c.GetAlpha() * scale
                };
                SetUniform(sd, var, rgba, 4, index, batch);
            }

            void SetCxform(const ShaderPairT& sd, const Cxform& cx, unsigned index = 0, unsigned batch = 0)
            {
                const float (*channels)[4] = &cx.M[0];

                SetUniform(sd, Uniforms::SU_cxmul, channels[0], 4, index, batch);
                SetUniform(sd, Uniforms::SU_cxadd, channels[1], 4, index, batch);
            }

            void SetMatrix(const ShaderPairT& sd, unsigned var, const Matrix2x4<float>& m, unsigned index = 0, unsigned batch = 0)
            {
                const float* elements = &m.M[0][0];
                SetUniform(sd, var, elements, 8, index * 2, batch);
            }

            void SetMatrix(const ShaderPairT& sd, unsigned var, const Matrix2x4<float>& m1, const MatrixPoolImpl::HMatrix& m2,
                           const MatrixState* Matrices, unsigned index = 0, unsigned batch = 0);

            void SetUserUniforms(const ShaderPairT& sd, const MatrixPoolImpl::HMatrix& m, int batch = 0);

            float UniformData[0x440];           // +0x0
            unsigned char UniformSet[0x19];     // +0x1100
            Render::Texture* Textures[4];       // +0x1120
            bool PrimitiveOpen;                 // +0x1140
        };

        namespace D3D1x
        {
            // src: PDB 1.10.155 (class)
            class ShaderInterface : public ShaderInterfaceBase<Uniform, ShaderPair>
            {
            public:
                const ShaderPair& GetCurrentShaders() const { return CurShaders; }
                bool SetStaticShader(ShaderDesc::ShaderType shader, const VertexFormat* pvf);
                void SetTexture(const ShaderPair sd, unsigned var, Render::Texture* ptexture, ImageFillMode fm, unsigned index = 0);

                void* pHal;                     // +0x1148
                ShaderPair CurShaders;          // +0x1150
                unsigned char unknown1178[0x18];
            };
        }

        // src: PDB 1.10.155 (class template StaticShaderManager: the shader choice for a fill, written after the Scaleform GFx 4.3 source)
        template <class Q1, class Q2, class Q3, class Q4, class Q5>
        class StaticShaderManager
        {
        public:
            typedef typename Q1::ShaderType ShaderType;
            typedef Q5 NativeTexture;

            virtual ~StaticShaderManager();

            ShaderType StaticShaderForFill(PrimitiveFill* pfill, unsigned& fillflags, unsigned batchType);

            const D3D1x::ShaderPair& SetPrimitiveFill(PrimitiveFill* pfill, unsigned& fillFlags, unsigned batchType, const VertexFormat* pvf,
                                                      unsigned meshCount, const MatrixState* Matrices, const Primitive::MeshEntry* pmeshes,
                                                      Q4* psi);

            unsigned char unknown008[0x20];
            ProfileViews* Profiler;                 // +0x28
            unsigned char unknown030[0x37138];
        };


        // src: PC_PDB_2019 0x1421513e0 (function name, parameter names, local names)
        template <>
        const D3D1x::ShaderPair& StaticShaderManager<D3D1x::ShaderDesc, D3D1x::VertexShaderDesc, D3D1x::Uniform, D3D1x::ShaderInterface,
                                                     D3D1x::Texture>::SetPrimitiveFill(PrimitiveFill* pfill, unsigned& fillFlags, unsigned batchType,
                                                                                       const VertexFormat* pvf, unsigned meshCount,
                                                                                       const MatrixState* Matrices, const Primitive::MeshEntry* pmeshes,
                                                                                       D3D1x::ShaderInterface* psi)
        {
            PrimitiveFillType kind = Profiler->GetFillType(pfill->GetType());

            if ((fillFlags & FF_Blending) == 0 && Scaleform_Render_PrimitiveFillData_RequiresBlend(&pfill->Data))
                fillFlags |= FF_Blending;

            if ((fillFlags & (FF_Blending | FF_Cxform)) != (FF_Blending | FF_Cxform))
            {
                for (unsigned i = 0; i < meshCount; i++)
                {
                    Cxform finalCx = Profiler->GetCxform(pmeshes[i].M.GetCxform());
                    if (finalCx != Scaleform_Render_Cxform_Identity)
                    {
                        fillFlags |= FF_Cxform;
                        if (finalCx.RequiresBlend())
                            fillFlags |= FF_Blending;
                        break;
                    }
                }
            }

            ShaderType shaderType = StaticShaderForFill(pfill, fillFlags, batchType);

            Profiler->SetFillFlags(fillFlags);

            psi->SetStaticShader(shaderType, pvf);
            const D3D1x::ShaderPair& current = psi->GetCurrentShaders();
            bool isSolid = Scaleform_Render_PrimitiveFill_IsSolid(kind);

            if (isSolid)
                psi->SetColor(current, Uniforms::SU_cxmul, Profiler->GetColor(pfill->GetSolidColor()));
            else if (kind >= PrimFill_Texture)
            {
                NativeTexture* texture0 = (NativeTexture*)pfill->GetTexture(0);

                ImageFillMode mode0 = pfill->GetFillMode(0);

                psi->SetTexture(current, Uniforms::SU_tex, texture0, mode0);
                if ((kind == PrimFill_2Texture) || (kind == PrimFill_2Texture_EAlpha))
                {
                    NativeTexture* texture1 = (NativeTexture*)pfill->GetTexture(1);
                    ImageFillMode mode1 = pfill->GetFillMode(1);

                    psi->SetTexture(current, Uniforms::SU_tex, texture1, mode1, texture0->GetTextureStageCount());
                }
            }

            if (kind == PrimFill_UVTextureDFAlpha_VColor)
            {
                for (unsigned i = 0; i < meshCount; i++)
                {
                    psi->SetUserUniforms(current, pmeshes[i].M, i);
                }
            }

            unsigned texgenCount = (psi->GetParameterStage(current, Uniforms::SU_texgen) & 0xffff) >> 1;

            for (unsigned i = 0; i < meshCount; i++)
            {
                psi->SetMatrix(current, Uniforms::SU_mvp, pmeshes[i].pMesh->VertexMatrix, pmeshes[i].M, Matrices, 0, i);

                if (kind == PrimFill_Mask)
                    psi->SetColor(current, Uniforms::SU_cxmul, Profiler->GetColor(Color(128, 0, 0, 128)));
                else if (fillFlags & FF_Cxform)
                    psi->SetCxform(current, Profiler->GetCxform(pmeshes[i].M.GetCxform()), 0, i);

                for (unsigned stage = 0; stage < texgenCount; stage++)
                {
                    Matrix2x4<float> m(pmeshes[i].pMesh->VertexMatrix);
                    m.Append(pmeshes[i].M.GetTextureMatrix(stage));
                    psi->SetMatrix(current, Uniforms::SU_texgen, m, stage, i);
                }
            }

            return current;
        }


    }
}
}   // namespace ns_Scaleform_Render_StaticShaderManager_SetPrimitiveFill

// @f4 0x142151cf0
namespace ns_Scaleform_Render_D3D1x_HAL_SetRenderTarget {
struct MatrixState;
struct RefCountVImpl;
struct RenderTargetEntry;
struct RenderTargetArray;
struct RenderContext;
struct HAL;

void Scaleform_Render_MatrixState_ctor_void(MatrixState* state);
void Scaleform_RefCountImplCore_dtor(MatrixState* state);
void Scaleform_RefCountImpl_Release(RefCountVImpl* object);
void Scaleform_Render_HAL_RenderTargetEntry_operator_assign(RenderTargetEntry* destination, const RenderTargetEntry* source);
void Scaleform_ArrayDataBase_ResizeNoConstruct_D3D1x_HAL_2(RenderTargetArray* array, const void* source, uint64_t count);
void Scaleform_Render_HAL_RenderTargetEntry_ctor_Scaleform_Render_HAL_RenderTargetEntry(RenderTargetEntry* destination, const RenderTargetEntry* source);

struct RefCounted {
    virtual void unk00() = 0;
    virtual void addRef() = 0;
    virtual void release() = 0;
};

struct RenderTargetState {
    uint8_t unk00[0x20];
    void* object;
    void* unk28;
};

struct RenderTarget {
    virtual void unk00() = 0;
    virtual void addRef() = 0;
    virtual void release() = 0;

    uint8_t unk08[0x18];
    RenderTargetState* state;
};

struct RenderContext {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual void unk80() = 0;
    virtual void unk88() = 0;
    virtual void unk90() = 0;
    virtual void unk98() = 0;
    virtual void unka0() = 0;
    virtual void unka8() = 0;
    virtual void unkb0() = 0;
    virtual void unkb8() = 0;
    virtual void unkc0() = 0;
    virtual void unkc8() = 0;
    virtual void unkd0() = 0;
    virtual void unkd8() = 0;
    virtual void unke0() = 0;
    virtual void unke8() = 0;
    virtual void unkf0() = 0;
    virtual void unkf8() = 0;
    virtual void unk100() = 0;
    virtual void unk108(uint32_t flags, void* data, void* extra) = 0;
};

struct RefCountVImpl {
    virtual void unk00() = 0;
};

struct MatrixState {
    uint8_t unk00[0x288];
    RefCountVImpl* refCount;
};

struct RenderTargetEntry {
    RenderTargetEntry()
    {
        target = 0;
        Scaleform_Render_MatrixState_ctor_void(&matrixState);
    }

    RenderTarget* target;
    uint64_t unk08;
    MatrixState matrixState;
    uint8_t unk2a0[0x30];
    __m128i unk2d0;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint32_t unk2f0;
    uint32_t unk2f4;
    uint64_t unk2f8;
    uint64_t unk300;
    uint32_t unk308;
    uint8_t unk30c[4];
};

struct RenderTargetArray {
    RenderTargetEntry* data;
    uint64_t size;
};

struct HAL {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void prepare() = 0;

    uint8_t unk08Data[8];
    uint8_t flags;
    uint8_t unk11[0x267];
    RenderTargetArray renderTargets;
    uint8_t unk288[0x38408];
    RenderContext* context;
};

// src: PC_PDB_2019 0x142151cf0
bool Scaleform_Render_D3D1x_HAL_SetRenderTarget(HAL* hal, RenderTarget* target, bool flag)
{
    if (hal->flags & 4)
        hal->prepare();

    if (hal->flags & 8)
        return false;

    RenderTargetEntry entry;

    RenderTargetState* state = target->state;

    entry.unk2d0 = _mm_setzero_si128();
    entry.unk2e0 = 0;
    entry.unk2e8 = 0;
    entry.unk300 = 0;
    entry.unk2f8 = 0;
    entry.unk308 = 0;
    entry.unk2f4 = 1;
    entry.unk2f0 = 1;

    void* arg = state->object;

    if (flag) {
        void* extra = state->unk28;
        hal->context->unk108(1, &arg, extra);
    }

    target->addRef();

    if (entry.target)
        entry.target->release();

    entry.target = target;

    if (hal->renderTargets.size > 0) {
        Scaleform_Render_HAL_RenderTargetEntry_operator_assign(&hal->renderTargets.data[0], &entry);
    } else {
        RenderTargetArray& array = hal->renderTargets;
        Scaleform_ArrayDataBase_ResizeNoConstruct_D3D1x_HAL_2(&array, &array, array.size + 1);
        RenderTargetEntry* dst = &array.data[array.size - 1];
        if (dst)
            Scaleform_Render_HAL_RenderTargetEntry_ctor_Scaleform_Render_HAL_RenderTargetEntry(dst, &entry);
    }

    if (entry.matrixState.refCount)
        Scaleform_RefCountImpl_Release(entry.matrixState.refCount);

    Scaleform_RefCountImplCore_dtor(&entry.matrixState);

    if (entry.target)
        entry.target->release();

    return true;
}
}   // namespace ns_Scaleform_Render_D3D1x_HAL_SetRenderTarget

// @f4 0x142152f90
#pragma push_macro("FAILED")
namespace ns_Scaleform_Render_D3D1x_HAL_createBlendStates {
// src: Scaleform GFx 4.3.28, Src/Render/D3D1x/D3D1x_HAL.cpp, HAL::createBlendStates (D3D11 instantiation)
// src: PC_PDB_2019 0x142152f90

extern "C" void* memset(void*, int, size_t);

struct D3D11_RENDER_TARGET_BLEND_DESC
{
    int           BlendEnable;
    unsigned      SrcBlend;
    unsigned      DestBlend;
    unsigned      BlendOp;
    unsigned      SrcBlendAlpha;
    unsigned      DestBlendAlpha;
    unsigned      BlendOpAlpha;
    unsigned char RenderTargetWriteMask;
};

struct D3D11_BLEND_DESC
{
    int AlphaToCoverageEnable;
    int IndependentBlendEnable;
    D3D11_RENDER_TARGET_BLEND_DESC RenderTarget[8];
};

class ID3D11BlendState;

class ID3D11Device
{
public:
    virtual long QueryInterface();
    virtual long AddRef();
    virtual long Release();
    virtual long s3();
    virtual long s4();
    virtual long s5();
    virtual long s6();
    virtual long s7();
    virtual long s8();
    virtual long s9();
    virtual long s10();
    virtual long s11();
    virtual long s12();
    virtual long s13();
    virtual long s14();
    virtual long s15();
    virtual long s16();
    virtual long s17();
    virtual long s18();
    virtual long s19();
    virtual long CreateBlendState(const D3D11_BLEND_DESC* pBlendStateDesc, ID3D11BlendState** ppBlendState);
};

#define FAILED(hr) (((long)(hr)) < 0)

namespace Scaleform { namespace Render {

enum { Blend_Count = 20, BlendTypeCount = 41 };

struct BlendModeDescriptor
{
    int Operator;
    int SourceColor;
    int DestColor;
    int AlphaOperator;
    int SourceAlpha;
    int DestAlpha;
};

extern const BlendModeDescriptor Scaleform_Render_HAL_BlendModeTable[Blend_Count];
extern const unsigned BlendOps_D3D1x_HAL[4];
extern const unsigned BlendFactors[6];

namespace D3D1x {

class HAL
{
public:
    bool createBlendStates();
private:
    char pad0[0x38688];
    ID3D11Device* pDevice;
    char pad1[0x389c8 - 0x38690];
    ID3D11BlendState* BlendStates[BlendTypeCount];
};

bool HAL::createBlendStates()
{
    memset(BlendStates, 0, sizeof BlendStates);
    for (unsigned i = 0; i < BlendTypeCount; ++i)
    {
        D3D11_BLEND_DESC desc;

        memset(&desc, 0, sizeof desc);
        unsigned mode = i;
        bool sourceAc = false;

        D3D11_RENDER_TARGET_BLEND_DESC& rt0 = desc.RenderTarget[0];

        if (i >= Blend_Count * 2)
        {
            rt0.BlendEnable = 0;
            rt0.RenderTargetWriteMask = 0;
        }
        else
        {
            rt0.BlendEnable = 1;
            rt0.RenderTargetWriteMask = 0xf;

            if (i >= Blend_Count)
            {
                mode -= Blend_Count;
                sourceAc = true;
            }
        }
        mode %= Blend_Count;

        rt0.BlendOp        = BlendOps_D3D1x_HAL[Scaleform_Render_HAL_BlendModeTable[mode].Operator];
        rt0.SrcBlend       = BlendFactors[Scaleform_Render_HAL_BlendModeTable[mode].SourceColor];
        rt0.DestBlend      = BlendFactors[Scaleform_Render_HAL_BlendModeTable[mode].DestColor];
        rt0.BlendOpAlpha   = BlendOps_D3D1x_HAL[Scaleform_Render_HAL_BlendModeTable[mode].AlphaOperator];
        rt0.SrcBlendAlpha  = BlendFactors[Scaleform_Render_HAL_BlendModeTable[mode].SourceAlpha];
        rt0.DestBlendAlpha = BlendFactors[Scaleform_Render_HAL_BlendModeTable[mode].DestAlpha];

        if (sourceAc && rt0.SrcBlend == 5)
            rt0.SrcBlend = 2;

        if (FAILED(pDevice->CreateBlendState(&desc, &BlendStates[i])))
            return false;
    }
    return true;
}

}}}
}   // namespace ns_Scaleform_Render_D3D1x_HAL_createBlendStates
#pragma pop_macro("FAILED")
