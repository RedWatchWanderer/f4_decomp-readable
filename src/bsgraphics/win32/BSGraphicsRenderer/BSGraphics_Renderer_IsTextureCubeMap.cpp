#include "f4_common.h"

struct TextureInfo {
    uint8_t type; // +0x0
    uint32_t ViewDimension; // +0x4
    unsigned char permtail[12]; // +0x8
    __forceinline TextureInfo(const TextureInfo& rhs_) { type = rhs_.type; ViewDimension = rhs_.ViewDimension; memcpy(permtail, rhs_.permtail, sizeof(permtail)); }
    TextureInfo() {}
    ~TextureInfo() throw() {}
};

struct ID3D11ShaderResourceView {
    void** vtable;
};

struct Texture {
    ID3D11ShaderResourceView* pSRView;
    ~Texture() throw() {}
};

struct NiTexture {
    uint8_t pad0[0x38];
    Texture* pRendererTexture;
    __forceinline Texture* GetTextureData() const { return pRendererTexture; }
    __forceinline NiTexture& operator=(const NiTexture& rhs_) { pRendererTexture = rhs_.pRendererTexture; memcpy(pad0, rhs_.pad0, sizeof(pad0)); return *this; }
};

typedef void (*GetDescFunction)(ID3D11ShaderResourceView*, TextureInfo*);

bool BSGraphics_Renderer_IsTextureCubeMap(void* self, NiTexture* apTexture)
{
    __declspec(align(8)) Texture* __restrict ptex;
    ptex = apTexture ? apTexture->GetTextureData() : nullptr;
    if (ptex && (&ptex->pSRView)[0]) {
        __declspec(align(16)) TextureInfo kSRVDesc;
        ((GetDescFunction)ptex->pSRView->vtable[8])((&ptex->pSRView)[0], &kSRVDesc);
        return kSRVDesc.ViewDimension == 9;
    }
    return false;
}
