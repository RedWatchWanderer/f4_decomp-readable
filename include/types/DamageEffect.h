// DamageEffect: class
// src: PDB 1.10.155 (base, virtual functions, methods)
#pragma once
#include "types/ValueModifierEffect.h"

class DamageEffect : public ValueModifierEffect
{
public:
    DamageEffect(Actor *, MagicItem *, EffectItem *);
    virtual void AdjustForPerks(Actor *, MagicTarget *);
    static ActiveEffect *Instantiate(Actor *, MagicItem *, EffectItem *);
};   // 0xa8
