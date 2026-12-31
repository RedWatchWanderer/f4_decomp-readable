// BSTextureArray::MasterTexture: class
// src: PC_PDB_2019 (the first base and the new virtual functions; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "types/BSTextureArray_Texture.h"

namespace BSTextureArray {
class MasterTexture : public BSTextureArray::Texture
{
public:
    virtual ~MasterTexture();
};
}   // namespace BSTextureArray
