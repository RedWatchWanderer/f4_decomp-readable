// Scaleform::GFx::StateBag: class
// src: PC_PDB_2019 (the virtual functions in the order of the table; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"

namespace Scaleform { namespace GFx { class State; }}

namespace Scaleform { namespace GFx {
class StateBag
{
public:
    virtual Scaleform::GFx::StateBag *GetStateBagImpl() const;
    virtual ~StateBag();
    virtual void SetState(int, Scaleform::GFx::State *);
    virtual Scaleform::GFx::State *GetStateAddRef(int) const;
    virtual void GetStatesAddRef(Scaleform::GFx::State **, const int *, unsigned int) const;
};
}}   // namespace Scaleform::GFx
