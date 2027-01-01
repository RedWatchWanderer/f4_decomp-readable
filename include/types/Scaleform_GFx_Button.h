// Scaleform::GFx::Button: class
// src: PC_PDB_2019 (the first base and the new virtual functions; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "types/Scaleform_GFx_InteractiveObject.h"

namespace Scaleform { namespace GFx {
class Button : public Scaleform::GFx::InteractiveObject
{
public:
    // src: PC_PDB_2019
    enum ButtonState
    {
        Up,
        Over,
        Down,
        Hit,
        StatesCount,
    };

    virtual ~Button();
};
}}   // namespace Scaleform::GFx
