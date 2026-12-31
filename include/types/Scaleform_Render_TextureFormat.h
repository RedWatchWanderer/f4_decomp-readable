// Scaleform::Render::TextureFormat: struct
// src: PC_PDB_2019 (the virtual functions in the order of the table; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"

namespace Scaleform { namespace Render {
struct TextureFormat
{
    virtual ~TextureFormat();
    virtual int GetImageFormat() const;
    virtual void *GetScanlineCopyFn() const;   // returns void (*)(unsigned char *, const unsigned char *, unsigned __int64, Scaleform::Render::Palette *, void *)
    virtual void *GetScanlineUncopyFn() const;   // returns void (*)(unsigned char *, const unsigned char *, unsigned __int64, Scaleform::Render::Palette *, void *)
};
}}   // namespace Scaleform::Render
