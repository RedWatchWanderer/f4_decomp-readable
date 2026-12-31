// Scaleform::GFx::FunctionHandler: class
// src: PC_PDB_2019 (the virtual functions in the order of the table; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"

namespace Scaleform { namespace GFx {
class FunctionHandler
{
public:
    virtual ~FunctionHandler();
    virtual void Call(void *);   // const Scaleform::GFx::FunctionHandler::Params &
};
}}   // namespace Scaleform::GFx
