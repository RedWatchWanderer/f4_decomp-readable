// Functions of bsmenu/win32/BSScaleformRenderer_Win32 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <d3d11.h>
#include "MemoryManager.h"
#include "Setting.h"
#include <memory>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>
#include <utility>

// @f4 0x14204f300
namespace ns_Scaleform_Render_D3D1x_RenderTargetData_UpdateData {
namespace Scaleform {
class MemoryHeap {
    struct AllocInfo;
    struct VTable {
        void* management[10];
        void* (*Alloc)(MemoryHeap*, size_t, const AllocInfo*);
    };
    const VTable* methods;

public:
    void* Alloc(size_t size) { return methods->Alloc(this, size, nullptr); }
};
}
extern "C" Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {
namespace Render {
class DepthStencilBuffer {
public:
    virtual ~DepthStencilBuffer();
    virtual void AddRef();
    virtual void Release();
};
namespace D3D1x {
class RenderTargetData;
}
class RenderBuffer {
    unsigned char bufferState[0x20];

public:
    D3D1x::RenderTargetData* pRenderTargetData;
};

namespace D3D1x {
class RenderTargetData {
public:
    static void UpdateData(RenderBuffer* buffer, ID3D11View* renderTargetView, DepthStencilBuffer* depthStencil,
                           ID3D11View* depthStencilView);
    static void* operator new(size_t size) { return Scaleform_Memory_pGlobalHeap->Alloc(size); }
    static void operator delete(void* storage);

private:
    RenderTargetData(RenderBuffer*, ID3D11View*, DepthStencilBuffer*, ID3D11View*);

    const void* vtable;
    RenderBuffer* buffer;
    DepthStencilBuffer* depthStencil;
    void* auxiliaryData;
    ID3D11View* renderTargetView;
    ID3D11View* depthStencilView;
};
static_assert(sizeof(RenderTargetData) == 0x30, "render target data allocation size");

// src: PC_PDB_2019 0x14204f300
void RenderTargetData::UpdateData(RenderBuffer* buffer, ID3D11View* renderTargetView, DepthStencilBuffer* depthStencil,
                                  ID3D11View* depthStencilView) {
    if (buffer) {
        RenderTargetData* data = buffer->pRenderTargetData;
        if (!data) {
            buffer->pRenderTargetData = new RenderTargetData(buffer, renderTargetView, depthStencil, depthStencilView);
        } else {
            if (renderTargetView)
                renderTargetView->AddRef();
            if (depthStencilView)
                depthStencilView->AddRef();
            if (data->renderTargetView)
                data->renderTargetView->Release();
            if (data->depthStencilView)
                data->depthStencilView->Release();
            if (depthStencil)
                depthStencil->AddRef();
            if (data->depthStencil)
                data->depthStencil->Release();
            data->depthStencil = depthStencil;
            data->depthStencilView = depthStencilView;
            data->renderTargetView = renderTargetView;
        }
    }
}
}
}
}
}   // namespace ns_Scaleform_Render_D3D1x_RenderTargetData_UpdateData

// @f4 0x14204f420
namespace ns_Scaleform_Render_D3D1x_TextureManager_createMappedTexture {
namespace Scaleform {

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

class MemoryHeap
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b(); virtual void v0c(); virtual void v0d();
    virtual void* AllocAutoHeap(const void* thisPtr, size_t size, const AllocInfo* info);   // slot 14
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform { namespace Render {

class MappedTextureBase
{
public:
    virtual ~MappedTextureBase();
    char data[0xd8 - 8];
};

namespace D3D1x {

class MappedTexture : public MappedTextureBase
{
public:
    MappedTexture();
    static void* operator new(size_t size, const void* thisPtr)
    {
        AllocInfo info(72);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(thisPtr, size, &info);
    }
    static void operator delete(void*, const void*) {}
};

class TextureManager
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b(); virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual MappedTextureBase* createMappedTexture();    // slot 24
};

// src: PC_PDB_2019 0x14204f420
MappedTextureBase* TextureManager::createMappedTexture()
{
    return new (this) MappedTexture();
}

} } }
}   // namespace ns_Scaleform_Render_D3D1x_TextureManager_createMappedTexture
