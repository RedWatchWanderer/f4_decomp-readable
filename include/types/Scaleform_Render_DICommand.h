// Scaleform::Render::DICommand: struct
// src: PC_PDB_2019 (the virtual functions in the order of the table; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"

namespace Scaleform { namespace Render { struct DICommandContext; struct DISourceImages; class ImageData; }}

namespace Scaleform { namespace Render {
struct DICommand
{
    virtual ~DICommand();
    virtual int GetType() const;
    virtual unsigned int GetCPUCaps() const;
    virtual unsigned int GetRenderCaps() const;
    virtual unsigned int GetSize() const;
    virtual unsigned int GetSourceImages(Scaleform::Render::DISourceImages *) const;
    virtual void ExecuteHW(Scaleform::Render::DICommandContext &) const;
    virtual void ExecuteSW(Scaleform::Render::DICommandContext &, Scaleform::Render::ImageData &, Scaleform::Render::ImageData **) const;
    virtual void ExecuteDiscard();
};
}}   // namespace Scaleform::Render
