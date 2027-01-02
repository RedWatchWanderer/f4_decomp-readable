// The active effect that damages an actor value, game/magic/DamageEffect.cpp in the original source (src: PDB 1.10.155).
#define BSREADWRITELOCK_SPECIAL_MEMBERS
#define SUBGRAPHIDENTIFIER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NewOverloads.h"
#include "ActorValue.h"
#include "BSPointerHandleManager.h"
#include "BSQueuedResourceCollection.h"
#include "BSSubGraphDataTypes.h"
#include "MovementDefines.h"
#include "bhkconvert.h"
#include "types/ActiveEffectFactory.h"
#include "types/DamageEffect.h"

// @f4 0x140c59b60  game/magic/DamageEffect.cpp:34
DamageEffect::DamageEffect(Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect)
    : ValueModifierEffect(apCaster, apSpell, apEffect, *ActorValue::QInstance().pHEALTH)
{
}

// @f4 0x140c59be0
// The scalar deleting destructor, made by the compiler. The destructors of DamageEffect and ValueModifierEffect are empty.

// @f4 0x142a951b0  game/magic/DamageEffect.cpp:89
namespace
{
ActiveEffectFactory::AutoAERegistrar damageRegistrar(EffectArchetypes::DAMAGE, DamageEffect::Instantiate, nullptr, ValueModifierEffect::CheckTarget);
}

// This file's own copies of functions that the compiler makes from the shared headers

// @f4 0x140c59900  bsmain/BSQueuedResourceCollection.h:216
// @f4 0x140c59ab0  bsmain/BSQueuedResourceCollection.h:251
// @f4 0x140c59b00  bsmain/BSQueuedResourceCollection.h:251
template class BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 1>;

// @f4 0x140c59750  bsmain/BSQueuedResourceCollection.h:216
// @f4 0x140c597a0  bsmain/BSQueuedResourceCollection.h:251
template class BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2>;

// @f4 0x140c59800  bsmain/BSQueuedResourceCollection.h:216
// @f4 0x140c59990  bsmain/BSQueuedResourceCollection.h:251
// @f4 0x140c599e0  bsmain/BSQueuedResourceCollection.h:251
template class BSQueuedResourceCollection<BSResource::EntryDB<BShkbHkxDB::DBTraits>, 2>;

// @f4 0x140c59880  bsmain/BSQueuedResourceCollection.h:216
// @f4 0x140c59a60  bsmain/BSQueuedResourceCollection.h:251
// @f4 0x140c59a80  bsmain/BSQueuedResourceCollection.h:251
template class BSQueuedResourceCollection<BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>, 2>;

// @f4 0x142a950f0  bsmain/bspointerhandlemanager.h:615
// @f4 0x142a95120  bsmain/bspointerhandlemanager.h:614
// @f4 0x142bd4c90
template class BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >;

// @f4 0x142a95130  bsresource/bsresourcestreamer.h:162
// @f4 0x142bd4cf0
template struct BSResource::StreamerTraits<BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>::HandleType, 16384>;

// @f4 0x142a95140  bsresource/bsresourcestreamer.h:162
// @f4 0x142bd4d00
template struct BSResource::StreamerTraits<BSResource::EntryDB<BShkbHkxDB::DBTraits>::HandleType, 1024>;

// @f4 0x142a95150  bsresource/bsresourcestreamer.h:162
// @f4 0x142bd4d10
template struct BSResource::StreamerTraits<BSResource::EntryDB<BSModelDB::DBTraits>::HandleType, 4096>;

// Start-up functions of the constants in the shared headers
// @f4 0x142a95160  bscore/bscoremath.h:47
// @f4 0x142a95180  bscore/bscoremath.h:44
// @f4 0x142a951a0  bsanimation/BSSubGraphDataTypes.h:71
// @f4 0x142a951e0  bshavok/bhkconvert.h:58
// @f4 0x142a95200  bspathfinding/MovementDefines.h:247
// @f4 0x142a95220  bspathfinding/MovementDefines.h:205
// @f4 0x142a95240  bspathfinding/MovementDefines.h:208
// @f4 0x142a95260  bshavok/bhkconvert.h:61
// @f4 0x142a95290  bshavok/bhkconvert.h:55
