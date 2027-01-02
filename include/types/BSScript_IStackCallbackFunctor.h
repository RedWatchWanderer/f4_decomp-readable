// BSScript::IStackCallbackFunctor: class
// src: PDB 1.10.155 type record (bases, members, virtual functions, member functions). Declarations only.
#pragma once
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"

namespace BSScript { class Variable; }

namespace BSScript {
class IStackCallbackFunctor : public BSIntrusiveRefCounted
{
public:
    // virtual functions of this class in vftable order
    virtual ~IStackCallbackFunctor();
    virtual void CallQueued() = 0;
    virtual void CallCanceled() = 0;
    virtual void StartMultiDispatch() = 0;
    virtual void EndMultiDispatch() = 0;
    virtual void operator()(BSScript::Variable) = 0;
    virtual bool CanSave() const;
};   // size 0x10
}

static_assert(sizeof(BSScript::IStackCallbackFunctor) == 0x10, "sizeof(BSScript::IStackCallbackFunctor)");
