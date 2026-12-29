// MagicFormulas: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class ActorValueInfo;
class ActorValueOwner;

class MagicFormulas
{
public:
    static float GetMagicEffectCost(float, int, int, float, bool, bool);
    static int CalcWortcraftMagnitude(float, int);
    static float CalcAccumulatingModifierEffectRate(const ActorValueInfo &, float, float);
    static float CalcActiveEffectMagnitude(float, float, float, float, float);
    static float CalcDualCastCost(ActorValueOwner *, float);
    static int GetActorSoulLevel(unsigned int, bool);
    static unsigned int CalcMaxPlayerRunes();
};   // 0x1
