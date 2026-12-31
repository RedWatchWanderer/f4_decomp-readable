// BSScript::IStackCallbackFunctor: class
// src: PC_PDB_2019 (the virtual functions in the order of the table; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"

namespace BSScript {
class IStackCallbackFunctor
{
public:
    virtual ~IStackCallbackFunctor();
    virtual void CallQueued();
    virtual void CallCanceled();
    virtual void StartMultiDispatch();
    virtual void EndMultiDispatch();
    virtual void operator()(void *);   // BSScript::Variable by value
    virtual bool CanSave() const;
};
}   // namespace BSScript
