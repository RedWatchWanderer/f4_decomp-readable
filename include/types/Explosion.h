// Explosion: class
// src: PC_PDB_2019 (the first base and the new virtual functions; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "TESObjectREFR.h"

class Explosion : public TESObjectREFR
{
public:
    virtual ~Explosion();
    virtual void Initialize();
    virtual void Update(float);
    virtual void FindTargets();
};
