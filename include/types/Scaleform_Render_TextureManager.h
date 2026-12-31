// Scaleform::Render::TextureManager: class
// src: PC_PDB_2019 (the virtual functions in the order of the table; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"

namespace Scaleform { namespace Render { class DepthStencilBuffer; class DepthStencilSurface; class ImageBase; class ImageSwizzler; class MappedTextureBase; class Texture; struct TextureFormat; }}

namespace Scaleform { namespace Render {
class TextureManager
{
public:
    virtual ~TextureManager();
    virtual Scaleform::Render::Texture *CreateTexture(int, unsigned int, void *, unsigned int, Scaleform::Render::ImageBase *, void *);   // const Scaleform::Render::Size<unsigned long> &; Scaleform::Render::MemoryManager *
    virtual unsigned int GetTextureFormatSupport() const;
    virtual unsigned int GetTextureUseCaps(int);
    virtual bool IsNonPow2Supported(int, unsigned short);
    virtual Scaleform::Render::DepthStencilSurface *CreateDepthStencilSurface(void *, void *);   // const Scaleform::Render::Size<unsigned long> &; Scaleform::Render::MemoryManager *
    virtual Scaleform::Render::DepthStencilBuffer *CreateDSBuffer(void *, void *);   // const Scaleform::Render::Size<unsigned long> &; Scaleform::Render::MemoryManager *
    virtual bool CanCreateTextureCurrentThread() const;
    virtual void ProcessQueues();
    virtual void BeginFrame();
    virtual void EndFrame();
    virtual void BeginScene();
    virtual void EndScene();
    virtual int GetDrawableImageFormat() const;
    virtual bool IsDrawableImageFormat(int) const;
    virtual Scaleform::Render::ImageSwizzler &GetImageSwizzler() const;
    virtual void processTextureKillList();
    virtual void processInitTextures();
    virtual const Scaleform::Render::TextureFormat *getTextureFormat(int) const;
    virtual bool isScanlineCompatible(const Scaleform::Render::TextureFormat *);
    virtual Scaleform::Render::MappedTextureBase *mapTexture(Scaleform::Render::Texture *, unsigned int, unsigned int);
    virtual Scaleform::Render::MappedTextureBase *mapTexture(Scaleform::Render::Texture *);
    virtual void unmapTexture(Scaleform::Render::Texture *, bool);
    virtual Scaleform::Render::MappedTextureBase &getDefaultMappedTexture();
    virtual Scaleform::Render::MappedTextureBase *createMappedTexture();
};
}}   // namespace Scaleform::Render
