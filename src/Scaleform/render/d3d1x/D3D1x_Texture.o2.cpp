// Functions of Scaleform/render/d3d1x/D3D1x_Texture in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <d3d11.h>
#include <string.h>
#include <new>

// @f4 0x142145040
namespace ns_Scaleform_Render_D3D1x_TextureManager_SetSamplerState {
// src: PC_PDB_2019 0x142145040 (function name, parameter names)
// src: PDB 1.10.155 (class, struct and member names, layouts of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    namespace Render
    {
        namespace D3D1x
        {
            // src: PDB 1.10.155 (class TextureManager: the context at +0xb8 and the two caches of the bound sampler states and views)
            class TextureManager
            {
            public:
                void SetSamplerState(unsigned stage, unsigned viewCount, ID3D11ShaderResourceView** views, ID3D11SamplerState* state);

                unsigned char unknown000[0xb8];
                ID3D11DeviceContext* pDeviceContext;
                unsigned char unknown0c0[0x128];
                enum { MaximumStages = 4 };
                ID3D11SamplerState* CurrentSamplers[MaximumStages];
                ID3D11View* CurrentTextures[MaximumStages];
            };

            void TextureManager::SetSamplerState(unsigned stage, unsigned viewCount, ID3D11ShaderResourceView** views, ID3D11SamplerState* state)
            {
                bool loadSamplers = false;
                bool loadTextures = false;
                ID3D11SamplerState* states[16];
                for (unsigned i = 0; i < viewCount; ++i)
                {
                    states[i] = state;
                    if (CurrentSamplers[i + stage] != state)
                    {
                        loadSamplers = true;
                    }

                    if (CurrentTextures[i + stage] != views[i])
                    {
                        loadTextures = true;
                    }
                }
                if (loadSamplers)
                {
                    pDeviceContext->PSSetSamplers(stage, viewCount, states);
                    memcpy(&CurrentSamplers[stage], states, viewCount * sizeof(ID3D11SamplerState*));
                }
                if (loadTextures)
                {
                    pDeviceContext->PSSetShaderResources(stage, viewCount, views);
                    memcpy(&CurrentTextures[stage], views, viewCount * sizeof(ID3D11ShaderResourceView*));
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_D3D1x_TextureManager_SetSamplerState

// @f4 0x142145380
namespace ns_Scaleform_Render_D3D1x_Texture_Update {
// src: PC_PDB_2019 0x142145380 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, template arguments, virtual slots)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, operator->)
    template <class T>
    class Ptr
    {
    public:
        T* operator->() const { return pObject; }

        T* pObject;
    };

    namespace Render
    {
        class Palette;
        class Texture;

        // src: PDB 1.10.155 (enum type)
        enum ImageFormat
        {
        };

        typedef void (*ScanlineCopyFn)(unsigned char* dest, const unsigned char* source, unsigned __int64 size,
                                       Palette* palette, void* arg);

        // src: PDB 1.10.155 (members)
        template <class T>
        class Size
        {
        public:
            Size(T width, T height) : Width(width), Height(height) {}

            T Width;
            T Height;
        };

        // src: PDB 1.10.155 (members, GetSize)
        template <class T>
        class Rect
        {
        public:
            Size<T> GetSize() const { return Size<T>(x2 - x1, y2 - y1); }

            T x1;
            T y1;
            T x2;
            T y2;
        };

        // src: PDB 1.10.155 (members, constructors, SetSize)
        struct ImagePlane
        {
            ImagePlane() : Width(0), Height(0), Pitch(0), DataSize(0), pData(0) {}
            ImagePlane(const ImagePlane& other)
                : Width(other.Width), Height(other.Height), Pitch(other.Pitch), DataSize(other.DataSize),
                  pData(other.pData)
            {
            }

            void SetSize(const Size<unsigned long>& size)
            {
                Width = size.Width;
                Height = size.Height;
            }

            unsigned long Width;
            unsigned long Height;
            unsigned __int64 Pitch;
            unsigned __int64 DataSize;
            unsigned char* pData;
        };

        // src: PDB 1.10.155 (GetPlane, layout)
        class ImageData
        {
        public:
            void GetPlane(unsigned int index, ImagePlane* plane) const;

            uint8_t unknown000[0x40];
        };

        void ConvertImagePlane(const ImagePlane& dest, const ImagePlane& source, ImageFormat format,
                               unsigned int formatPlaneIndex, ScanlineCopyFn copyScanline, Palette* palette,
                               void* arg);

        // src: PDB 1.10.155 (slot 0, member)
        class MappedTextureBase
        {
        public:
            virtual ~MappedTextureBase();

            uint8_t unknown008[0x10];
            ImageData Data;
        };

        // src: PDB 1.10.155 (slot 0, mapTexture's and unmapTexture's slots)
        class TextureManager
        {
        public:
            virtual ~TextureManager();
            virtual void unknownVirtual008();
            virtual void unknownVirtual010();
            virtual void unknownVirtual018();
            virtual void unknownVirtual020();
            virtual void unknownVirtual028();
            virtual void unknownVirtual030();
            virtual void unknownVirtual038();
            virtual void unknownVirtual040();
            virtual void unknownVirtual048();
            virtual void unknownVirtual050();
            virtual void unknownVirtual058();
            virtual void unknownVirtual060();
            virtual void unknownVirtual068();
            virtual void unknownVirtual070();
            virtual void unknownVirtual078();
            virtual void unknownVirtual080();
            virtual void unknownVirtual088();
            virtual void unknownVirtual090();
            virtual void unknownVirtual098();
            virtual void unknownVirtual0a0();
            virtual MappedTextureBase* mapTexture(Texture* texture, unsigned int mipLevel, unsigned int levelCount);
            virtual void unmapTexture(Texture* texture, bool applyUpdate);
        };

        // src: PDB 1.10.155 (members)
        class TextureManagerLocks
        {
        public:
            uint8_t unknown000[0x10];
            TextureManager* pManager;
        };

        // src: PDB 1.10.155 (slots)
        struct TextureFormat
        {
            virtual ~TextureFormat();
            virtual ImageFormat GetImageFormat() const = 0;
            virtual ScanlineCopyFn GetScanlineCopyFn() const = 0;
        };

        // src: PDB 1.10.155 (slots, members, UpdateDesc)
        class Texture
        {
        public:
            struct UpdateDesc
            {
                ImagePlane SourcePlane;
                Rect<unsigned long> DestRect;
                unsigned int PlaneIndex;
            };

            virtual ~Texture();
            virtual void unknownVirtual008();
            virtual void unknownVirtual010();
            virtual void unknownVirtual018();
            virtual void unknownVirtual020();
            virtual ImageFormat GetImageFormat() const;

            uint8_t unknown008[0x18];
            Ptr<TextureManagerLocks> pManagerLocks;
            uint8_t unknown028[0x20];
            MappedTextureBase* pMap;
            const TextureFormat* pFormat;
            uint8_t unknown058[0x8];
        };

        namespace D3D1x
        {
            class TextureManager : public Render::TextureManager
            {
            };

            // src: PDB 1.10.155 (base, members)
            struct TextureFormat : public Render::TextureFormat
            {
                // src: PDB 1.10.155 (members)
                struct Mapping
                {
                    ImageFormat Format;
                    int D3DFormat;
                    unsigned char BytesPerPixel;
                };

                const Mapping* pMapping;
            };

            // src: PDB 1.10.155 (base, Update, GetManager, GetTextureFormat)
            class Texture : public Render::Texture
            {
            public:
                TextureManager* GetManager() const { return static_cast<TextureManager*>(pManagerLocks->pManager); }
                const TextureFormat* GetTextureFormat() const { return static_cast<const TextureFormat*>(pFormat); }

                virtual bool Update(const UpdateDesc* updates, unsigned int count, unsigned int mipLevel);
            };

            bool Texture::Update(const UpdateDesc* updates, unsigned int count, unsigned int mipLevel)
            {
                if (!GetManager()->mapTexture(this, mipLevel, 1))
                {
                    return false;
                }

                ImageFormat imageFormat = GetImageFormat();
                ImagePlane dplane;

                // copy each update's source plane into its rectangle of the mapped texture
                for (unsigned int index = 0; index < count; index++)
                {
                    const UpdateDesc& update = updates[index];
                    ImagePlane splane(update.SourcePlane);

                    pMap->Data.GetPlane(update.PlaneIndex, &dplane);
                    dplane.pData += update.DestRect.y1 * dplane.Pitch +
                                    update.DestRect.x1 * GetTextureFormat()->pMapping->BytesPerPixel;

                    splane.SetSize(update.DestRect.GetSize());
                    dplane.SetSize(update.DestRect.GetSize());
                    ConvertImagePlane(dplane, splane, imageFormat, update.PlaneIndex, pFormat->GetScanlineCopyFn(), 0, 0);
                }

                GetManager()->unmapTexture(this, true);
                return true;
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_D3D1x_Texture_Update

// @f4 0x142145500
namespace ns_Scaleform_Render_Texture_UpdateRenderTargetData {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_Render_Texture_UpdateRenderTargetData()
{
    return false;
}
}   // namespace ns_Scaleform_Render_Texture_UpdateRenderTargetData

// @f4 0x142145510
namespace ns_Scaleform_Render_Texture_UpdateStagingData {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_Render_Texture_UpdateStagingData()
{
    return false;
}
}   // namespace ns_Scaleform_Render_Texture_UpdateStagingData

// @f4 0x142145520
namespace ns_Scaleform_Render_D3D1x_Texture_computeUpdateConvertRescaleFlags {
// src: PC_PDB_2019 0x142145520
// Scaleform/Render/D3D1x/D3D1x_Texture.cpp: picks the rescale filter and buffer format for the texture's DXGI
// format, and asks for a conversion when the format can't be rescaled or mip-mapped in software directly.

// Whether software mip generation handles this DXGI format.
bool Scaleform_Render_D3D1x_IsD3DFormatMipGenCompatible(unsigned int d3dFormat);

namespace Scaleform
{
namespace Render
{
    enum ImageFormat
    {
        Image_None = 0,
        Image_R8G8B8A8 = 1,
        Image_A8 = 9
    };

    enum ResizeImageType
    {
        ResizeNone = 0,
        ResizeRgbToRgb = 1,
        ResizeRgbaToRgba = 2,
        ResizeRgbToRgba = 3,
        ResizeGray = 4
    };

    // src: Scaleform (TextureFormat, reduced)
    struct TextureFormat
    {
        virtual ~TextureFormat();
    };

    // src: Scaleform (Render::Texture, reduced)
    class Texture
    {
    public:
        virtual ~Texture();

        char m_pad[0x48];
        const TextureFormat* pFormat;   // 50
    };

namespace D3D1x
{
    enum DXGI_FORMAT
    {
        DXGI_FORMAT_R8G8B8A8_UNORM = 28,
        DXGI_FORMAT_A8_UNORM = 65,
        DXGI_FORMAT_B8G8R8A8_UNORM = 87
    };

    // src: Scaleform (D3D1x::TextureFormat::Mapping, reduced)
    struct TextureFormatMapping
    {
        ImageFormat Format;             // 00
        DXGI_FORMAT D3DFormat;          // 04
    };

    // src: Scaleform (D3D1x::TextureFormat, reduced)
    struct TextureFormat : public Render::TextureFormat
    {
        const TextureFormatMapping* pMapping;   // 08
    };

    // src: PC_PDB_2019 (Scaleform::Render::D3D1x::Texture, reduced)
    class Texture : public Render::Texture
    {
    public:
        const TextureFormat* GetTextureFormat() const { return static_cast<const TextureFormat*>(pFormat); }

        virtual void computeUpdateConvertRescaleFlags(bool rescale, bool swMipGen, ImageFormat inputFormat,
                                                      ResizeImageType& rescaleType, ImageFormat& rescaleBuffFromat,
                                                      bool& convert);
    };

    void Texture::computeUpdateConvertRescaleFlags(bool rescale, bool swMipGen, ImageFormat inputFormat,
                                                   ResizeImageType& rescaleType, ImageFormat& rescaleBuffFromat,
                                                   bool& convert)
    {
        if (rescale)
        {
            switch (GetTextureFormat()->pMapping->D3DFormat)
            {
            case DXGI_FORMAT_R8G8B8A8_UNORM:
            case DXGI_FORMAT_B8G8R8A8_UNORM:
                rescaleBuffFromat = Image_R8G8B8A8;
                rescaleType = ResizeRgbaToRgba;
                break;
            case DXGI_FORMAT_A8_UNORM:
                rescaleBuffFromat = Image_A8;
                rescaleType = ResizeGray;
                break;
            default:
                convert = true;
                break;
            }
        }
        if (swMipGen && !Scaleform_Render_D3D1x_IsD3DFormatMipGenCompatible(GetTextureFormat()->pMapping->D3DFormat))
        {
            convert = true;
        }
    }
}
}
}
}   // namespace ns_Scaleform_Render_D3D1x_Texture_computeUpdateConvertRescaleFlags

// @f4 0x1421455a0
namespace ns_Scaleform_Render_D3D1x_TextureManager_initTextureFormats {
extern const void* Scaleform_Render_D3D1x_TextureFormat_vftable[];
namespace Scaleform {
class MemoryHeap {
public:
    void* AllocAutoHeap(const void* owner, size_t bytes, const unsigned int* stat) {
        typedef void* (*Allocate)(MemoryHeap*, const void*, size_t, const unsigned int*);
        return reinterpret_cast<Allocate>((*reinterpret_cast<void***>(this))[14])(this, owner, bytes, stat);
    }
};
template<class T, int Stat> struct AllocatorLH {};
struct ArrayDefaultPolicy {};
template<class T, class Allocator, class Policy> struct ArrayDataBase {
    T* Data;
    size_t Size, Capacity;
    void Reserve(const void* heapAddress, size_t capacity);
    void PushBack(T value) {
        size_t size = Size + 1;
        if (size < Size) {
            if (size < Capacity / 2) Reserve(this, size);
        } else if (size > Capacity) {
            Reserve(this, size + size / 4);
        }
        Size = size;
        new (Data + size - 1) T(value);
    }
};
namespace Render {
struct TextureFormat;
namespace D3D1x {
struct FormatMapping {
    unsigned int Format;
    DXGI_FORMAT D3DFormat;
    unsigned int BytesPerPixel;
    D3D_FEATURE_LEVEL FeatureLevel;
    void* CopyFunction;
    void* UncopyFunction;
};
struct NativeTextureFormat {
    const void* VTable;
    const FormatMapping* pMapping;
    unsigned int Flags;
    NativeTextureFormat(const FormatMapping* mapping) : VTable(Scaleform_Render_D3D1x_TextureFormat_vftable), pMapping(mapping), Flags(0) {}
};
class TextureManager {
    void initTextureFormats();
    ID3D11Device* Device() const { return *reinterpret_cast<ID3D11Device* const*>(reinterpret_cast<const char*>(this) + 0xb0); }
    ArrayDataBase<TextureFormat*,AllocatorLH<TextureFormat*,2>,ArrayDefaultPolicy>& Formats() { return *reinterpret_cast<ArrayDataBase<TextureFormat*,AllocatorLH<TextureFormat*,2>,ArrayDefaultPolicy>*>(reinterpret_cast<char*>(this) + 0x68); }
};
}}}
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern Scaleform::Render::D3D1x::FormatMapping Scaleform_Render_D3D1x_TextureFormatMapping[];
extern const void* Scaleform_Render_D3D1x_TextureFormat_vftable[];
// src: PC_PDB_2019 0x1421455a0
void Scaleform::Render::D3D1x::TextureManager::initTextureFormats()
{
    D3D_FEATURE_LEVEL level = Device()->GetFeatureLevel();
    for (FormatMapping* mapping = Scaleform_Render_D3D1x_TextureFormatMapping; mapping->Format; ++mapping) {
        if (level < mapping->FeatureLevel) continue;
        unsigned int support;
        if (FAILED(Device()->CheckFormatSupport(mapping->D3DFormat, &support))) continue;
        if (!(support & D3D11_FORMAT_SUPPORT_TEXTURE2D)) continue;
        unsigned int stat = 72;
        void* memory = Scaleform_Memory_pGlobalHeap->AllocAutoHeap(this, sizeof(NativeTextureFormat), &stat);
        NativeTextureFormat* format = new (memory) NativeTextureFormat(mapping);
        ArrayDataBase<TextureFormat*,AllocatorLH<TextureFormat*,2>,ArrayDefaultPolicy>& formats = Formats();
        size_t size = formats.Size + 1;
        if (size < formats.Size) {
            if (size < formats.Capacity / 2) formats.Reserve(&formats, size);
        } else if (size > formats.Capacity) {
            formats.Reserve(&formats, size + size / 4);
        }
        formats.Size = size;
        new (formats.Data + size - 1) TextureFormat*(reinterpret_cast<TextureFormat*>(format));
        while ((mapping + 1)->Format == mapping->Format) ++mapping;
    }
}
}   // namespace ns_Scaleform_Render_D3D1x_TextureManager_initTextureFormats

// @f4 0x142145700
namespace ns_Scaleform_Render_D3D1x_TextureManager_processInitTextures {
namespace Scaleform {
class WaitCondition {
public:
    void NotifyAll();
};

class RefCountImpl {
public:
    virtual ~RefCountImpl();

private:
    int RefCount;
};

template <class T>
struct ListNode {
    T* pPrev;
    T* pNext;

    void RemoveNode()
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
        pPrev = reinterpret_cast<T*>(-1);
        pNext = reinterpret_cast<T*>(-1);
    }
};

template <class T>
class List {
public:
    bool IsEmpty() const { return Root.pNext == static_cast<const T*>(&Root); }
    T* GetFirst() const { return Root.pNext; }

    void PushBack(T* node)
    {
        node->pPrev = Root.pPrev;
        node->pNext = static_cast<T*>(&Root);
        Root.pPrev->pNext = node;
        Root.pPrev = node;
    }

private:
    ListNode<T> Root;
};

namespace Render {
class Texture : public RefCountImpl, public ListNode<Texture> {
public:
    virtual bool Initialize();
};

class DepthStencilSurface : public RefCountImpl, public ListNode<DepthStencilSurface> {
public:
    virtual void GetSize() const;
    virtual void LoseManager();
    virtual bool Initialize();
};

class TextureManagerLocks {
    char lockState[0x68];

public:
    WaitCondition TextureInitWC;
};

class TextureManager : public RefCountImpl {
protected:
    virtual void processInitTextures();

    char managerState[0x38];
    TextureManagerLocks* pLocks;
    char textureState[0x30];
    List<Texture> Textures;
    List<Texture> TextureInitQueue;
    List<DepthStencilSurface> DepthStencilInitQueue;
};

namespace D3D1x {
class TextureManager : public Render::TextureManager {
private:
    virtual void processInitTextures();
};

// src: PC_PDB_2019 0x142145700
void TextureManager::processInitTextures()
{
    if (TextureInitQueue.IsEmpty() && DepthStencilInitQueue.IsEmpty())
        return;

    while (!TextureInitQueue.IsEmpty()) {
        Texture* texture = TextureInitQueue.GetFirst();
        texture->RemoveNode();
        texture->pPrev = texture->pNext = 0;
        if (texture->Initialize())
            Textures.PushBack(texture);
    }

    while (!DepthStencilInitQueue.IsEmpty()) {
        DepthStencilSurface* surface = DepthStencilInitQueue.GetFirst();
        surface->RemoveNode();
        surface->pPrev = surface->pNext = 0;
        surface->Initialize();
    }

    pLocks->TextureInitWC.NotifyAll();
}
} // namespace D3D1x
} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_D3D1x_TextureManager_processInitTextures

// @f4 0x142145850
namespace ns_Scaleform_Render_D3D1x_TextureManager_processTextureKillList {
namespace Scaleform {
class SysAllocPaged;

class MemoryHeap {
public:
    struct HeapDesc;
    class LimitHandler;
    struct AllocInfo { unsigned int StatId; };

    virtual ~MemoryHeap();
    virtual void CreateArena(size_t arena, SysAllocPaged* allocator);
    virtual void DestroyArena(size_t arena);
    virtual bool ArenaIsEmpty(size_t arena);
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc);
    virtual void SetLimitHandler(LimitHandler* handler);
    virtual void SetLimit(size_t limit);
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(size_t size, const AllocInfo* info);
    virtual void* Alloc(size_t size, size_t alignment, const AllocInfo* info);
    virtual void* Realloc(void* allocation, size_t size);
    virtual void Free(void* allocation);
    virtual MemoryHeap* GetAllocHeap(const void* address);
    virtual void* AllocAutoHeap(const void* address, size_t size, const AllocInfo* info);
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

template <unsigned Minimum, unsigned Granularity, bool NeverShrink> struct ArrayConstPolicy {
    enum { MinCapacity = Minimum };
    size_t Capacity;
};

template <class T, int Stat, class Policy> class ArrayLH {
public:
    size_t GetSize() const { return Size; }
    T operator[](size_t index) const { return Data[index]; }

    void Clear() {
        if (Size > 0 && PolicyData.Capacity / 2 > 0)
            Reserve(Policy::MinCapacity);
        Size = 0;
    }

private:
    void Reserve(size_t capacity) {
        const size_t bytes = capacity * sizeof(T);
        if (Data) {
            Data = static_cast<T*>(Scaleform_Memory_pGlobalHeap->Realloc(Data, bytes));
        } else {
            const MemoryHeap::AllocInfo info = {Stat};
            Data = static_cast<T*>(Scaleform_Memory_pGlobalHeap->AllocAutoHeap(this, bytes, &info));
        }
        PolicyData.Capacity = capacity;
    }

    T* Data;
    size_t Size;
    Policy PolicyData;
};

namespace Render {
namespace D3D1x {
class TextureManager {
    virtual void processTextureKillList();

    typedef ArrayConstPolicy<8, 8, false> KillListPolicy;
    char TextureManagerState[0x190];
    ArrayLH<ID3D11Resource*, 72, KillListPolicy> D3DTextureKillList;
    ArrayLH<ID3D11View*, 72, KillListPolicy> D3DTexViewKillList;
};

// src: PC_PDB_2019 0x142145850
void TextureManager::processTextureKillList() {
    for (unsigned int i = 0; i < D3DTexViewKillList.GetSize(); ++i)
        D3DTexViewKillList[i]->Release();
    for (unsigned int i = 0; i < D3DTextureKillList.GetSize(); ++i)
        D3DTextureKillList[i]->Release();
    D3DTexViewKillList.Clear();
    D3DTextureKillList.Clear();
}
}
}
}
}   // namespace ns_Scaleform_Render_D3D1x_TextureManager_processTextureKillList

// @f4 0x142145980
namespace ns_Scaleform_Render_Texture_uploadImage {
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_Texture_uploadImage() {
}
}   // namespace ns_Scaleform_Render_Texture_uploadImage
