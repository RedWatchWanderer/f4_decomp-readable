// ActiveEffectFactory: namespace
// src: PDB 1.10.155 (members, method)
#pragma once
#include "f4_common.h"
#include "enums/EffectArchetypes.h"

class ActiveEffect;
class Actor;
class EffectItem;
class MagicCaster;
class MagicItem;

namespace ActiveEffectFactory
{
struct CheckTargetArgs;

// An object of this class tells the factory how to make the active effects of one archetype
class AutoAERegistrar
{
public:
    AutoAERegistrar(EffectArchetypes::ArchetypeID, ActiveEffect *(*)(Actor *, MagicItem *, EffectItem *), bool (*)(MagicCaster *, MagicItem *, EffectItem *, unsigned int &), bool (*)(CheckTargetArgs &));
};
}
