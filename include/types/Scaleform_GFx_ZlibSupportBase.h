// Scaleform::GFx::ZlibSupportBase: class
// src: PC_PDB_2019 (the first base and the new virtual functions; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "types/Scaleform_GFx_State.h"

namespace Scaleform { class File; }
namespace Scaleform { namespace GFx { class Stream; }}

namespace Scaleform { namespace GFx {
class ZlibSupportBase : public Scaleform::GFx::State
{
public:
    virtual ~ZlibSupportBase();
    virtual Scaleform::File *CreateZlibFile(Scaleform::File *);
    virtual void InflateWrapper(Scaleform::GFx::Stream *, void *, int);
};
}}   // namespace Scaleform::GFx
