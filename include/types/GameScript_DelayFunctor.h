// GameScript::DelayFunctor: class
// src: PC_PDB_2019 (the virtual functions in the order of the table; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"

class BSStorage;

namespace GameScript {
class DelayFunctor
{
public:
    virtual ~DelayFunctor();
    virtual void *operator()(void *);   // returns BSScript::Variable
    virtual bool IsLatent() const;
    virtual bool WantsRequeue() const;
    virtual int GetType() const;
    virtual bool SaveImpl(BSStorage &) const;
    virtual bool LoadImpl(const BSStorage &, unsigned int, bool &);
};
}   // namespace GameScript
