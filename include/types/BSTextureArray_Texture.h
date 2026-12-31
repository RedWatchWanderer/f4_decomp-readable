// BSTextureArray::Texture: class
// src: PC_PDB_2019 (the first base and the new virtual functions; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "types/NiTexture.h"

namespace BSGraphics { class Texture; }
namespace BSResource { struct ID; }

namespace BSTextureArray {
class Texture : public NiTexture
{
public:
    virtual ~Texture();
    virtual unsigned int AddDataFromTexture(const BSResource::ID &);
    virtual unsigned int AddDataFromTexture(const BSResource::ID &, BSGraphics::Texture *);
    virtual void RemoveDataFromTexture(unsigned int);
    virtual unsigned int GetVirtualTextureIndex(const BSResource::ID &);
    virtual void PrefetchVirtualTextureIndex(unsigned int, unsigned int);
    virtual void ReleaseVirtualIndexes(const unsigned int *, unsigned int);
    virtual void UpdateVirtualPriority(unsigned int, const unsigned int *, unsigned int);
    virtual void GetPhysicalIndexes(void *, unsigned int, const unsigned int *, unsigned int);
    virtual void UpdateMapping();
};
}   // namespace BSTextureArray
