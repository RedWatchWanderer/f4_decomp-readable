// Scaleform::Render::ThreadCommandQueue: class
// src: PC_PDB_2019 (the virtual functions in the order of the table; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"

namespace Scaleform { namespace Render { struct Interfaces; class ThreadCommand; }}

namespace Scaleform { namespace Render {
class ThreadCommandQueue
{
public:
    virtual ~ThreadCommandQueue();
    virtual void PushThreadCommand(Scaleform::Render::ThreadCommand *);
    virtual void GetRenderInterfaces(Scaleform::Render::Interfaces *);
};
}}   // namespace Scaleform::Render
