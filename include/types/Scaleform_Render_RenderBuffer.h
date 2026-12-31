// Scaleform::Render::RenderBuffer: class
// src: PC_PDB_2019 (the first base and the new virtual functions; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "types/Scaleform_RefCountVImpl.h"

namespace Scaleform { namespace Render {
class RenderBuffer : public Scaleform::RefCountVImpl
{
public:
    virtual ~RenderBuffer();
};
}}   // namespace Scaleform::Render
