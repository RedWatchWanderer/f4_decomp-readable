// BSTextureStreamer::TextureModifyBatch: struct
// src: PC_PDB_2019 (the virtual functions in the order of the table; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"

namespace BSTextureStreamer { struct TextureRequest; }

namespace BSTextureStreamer {
struct TextureModifyBatch
{
    virtual ~TextureModifyBatch();
    virtual BSTextureStreamer::TextureRequest *AllocRequest();
    virtual void Cleanup();
};
}   // namespace BSTextureStreamer
