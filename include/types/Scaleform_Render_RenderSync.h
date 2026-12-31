// Scaleform::Render::RenderSync: class
// src: PC_PDB_2019 (the virtual functions in the order of the table; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"

namespace Scaleform { namespace Render { class FenceFrame; }}

namespace Scaleform { namespace Render {
class RenderSync
{
public:
    virtual ~RenderSync();
    virtual void BeginFrame();
    virtual bool EndFrame();
    virtual void KickOffFences(int);
    virtual bool IsPending(int, unsigned __int64, const Scaleform::Render::FenceFrame &);
    virtual void WaitFence(int, unsigned __int64, const Scaleform::Render::FenceFrame &);
    virtual unsigned __int64 SetFence();
    virtual bool CheckWraparound(unsigned __int64);
    virtual void ReleaseFence(unsigned __int64);
};
}}   // namespace Scaleform::Render
