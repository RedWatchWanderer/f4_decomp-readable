// Functions of game/ai/PlayerCharacter in the original source (src: PDB 1.10.155).
#define BSPOINTERHANDLE_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define BSTARRAYITERATORS_SPECIAL_MEMBERS
#define BSTARRAYNOTHROW_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTEVENTSOURCE_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint2.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <math.h>
#include "shared/BSFixedStringIBSTCreatorIProcedureEntry.h"
#include "shared/BSTArrayIterator.h"
#include "shared/HashEntry.h"
#include "shared/RefBase.h"
#include "shared/TableEntry.h"
#include "havok_base.h"
#include "shared/HashTable.h"
#include "MemoryManager.h"
#include "shared/NiTMapItem.h"
#include "fields/TESObjectCELL.h"
#include "types/TESFaction.h"
#include "types/CrimeGoldStruct.h"
#include "types/EaseOutInterpolator.h"
#include "types/ScrapHeap.h"
#include "types/CombatGroup.h"
#include "types/FindReplacementSlotFunctor.h"
#include "types/OtherEventEnabledEvent.h"
#include "layout/BSPointerHandle_Actor.h"
#include "layout/BSPointerHandle_TESObjectREFR.h"
#include "layout/PlayerCharacter.h"
#include "BSTArray.inl"
#include "AITimeStamp.h"
#include "NiPoint3.h"
#include "shared/BSTTuple.h"
#include "BSTEventSource.inl"
#include "types/SayOnceTimeStampStruct.h"
#include "types/FriendshipFactionsStruct.h"
#include "types/StolenItemValueStruct.h"
#include "BSPointerHandle.h"
#include "BSTSmartPointer.h"
#include "BSTScatterTable.h"
#include "BSTScrapHashMap.h"
#include "BSTHashMap.h"

class TESQuest;
class QuestTargetArray;
struct FriendshipFactionsStruct;
struct StolenItemValueStruct;
template <class T0, class T1> class BSPointerHandle;
template <int V0, int V1> class BSUntypedPointerHandle;

// @f4 0x140ee02f0  bscore/BSTArray.inl:731
namespace FatmanDeaths { struct Event; }
template unsigned int BSTArray<BSTEventSink<FatmanDeaths::Event>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140ee0330  bscore/BSTArray.inl:731
namespace FinePaid { struct Event; }
template unsigned int BSTArray<BSTEventSink<FinePaid::Event>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140ee0370  bscore/BSTArray.inl:731
namespace FirstThirdPersonSwitch { struct Event; }
template unsigned int BSTArray<BSTEventSink<FirstThirdPersonSwitch::Event>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140ee03b0  bscore/BSTArray.inl:731
namespace FusionCoreConsumed { struct Event; }
template unsigned int BSTArray<BSTEventSink<FusionCoreConsumed::Event>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140ee03f0  bscore/BSTArray.inl:731
namespace FusionCoreEjected { struct Event; }
template unsigned int BSTArray<BSTEventSink<FusionCoreEjected::Event>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140ee0430  bscore/BSTArray.inl:731
namespace HolotapeStateChanged { struct Event; }
template unsigned int BSTArray<BSTEventSink<HolotapeStateChanged::Event>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140ee0470  bscore/BSTArray.inl:731
namespace InvestmentMade { struct Event; }
template unsigned int BSTArray<BSTEventSink<InvestmentMade::Event>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140ee04b0  bscore/BSTArray.inl:731
namespace ItemCrafted { struct Event; }
template unsigned int BSTArray<BSTEventSink<ItemCrafted::Event>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140ee04f0  bscore/BSTArray.inl:731
namespace ItemPickpocketed { struct Event; }
template unsigned int BSTArray<BSTEventSink<ItemPickpocketed::Event>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140ee0530  bscore/BSTArray.inl:731
namespace ItemSteal { struct Event; }
template unsigned int BSTArray<BSTEventSink<ItemSteal::Event>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140ee0570  bscore/BSTArray.inl:731
namespace JailEscape { struct Event; }
template unsigned int BSTArray<BSTEventSink<JailEscape::Event>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140ee05b0  bscore/BSTArray.inl:731
namespace Jailing { struct Event; }
template unsigned int BSTArray<BSTEventSink<Jailing::Event>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140ee05f0  bscore/BSTArray.inl:731
namespace JunkItemFound { struct Event; }
template unsigned int BSTArray<BSTEventSink<JunkItemFound::Event>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140ee0630  bscore/BSTArray.inl:731
namespace LevelIncrease { struct Event; }
template unsigned int BSTArray<BSTEventSink<LevelIncrease::Event>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140ee0670  bscore/BSTArray.inl:731
namespace LocationMarkerArrayUpdate { struct Event; }
template unsigned int BSTArray<BSTEventSink<LocationMarkerArrayUpdate::Event>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140ee06b0  bscore/BSTArray.inl:731
namespace MineDisarmed { struct Event; }
template unsigned int BSTArray<BSTEventSink<MineDisarmed::Event>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140ee06f0  bscore/BSTArray.inl:731
namespace MysteriousStrangerVisits { struct Event; }
template unsigned int BSTArray<BSTEventSink<MysteriousStrangerVisits::Event>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140ee0730  bscore/BSTArray.inl:731
namespace PlayerActiveEffectChanged { struct Event; }
template unsigned int BSTArray<BSTEventSink<PlayerActiveEffectChanged::Event>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140ee0770  bscore/BSTArray.inl:731
namespace PlayerAddicted { struct Event; }
template unsigned int BSTArray<BSTEventSink<PlayerAddicted::Event>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140ee07b0  bscore/BSTArray.inl:731
namespace PlayerCharacterQuestEvent { struct Event; }
template unsigned int BSTArray<BSTEventSink<PlayerCharacterQuestEvent::Event>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140ee07f0  bscore/BSTArray.inl:731
namespace PlayerDifficultySettingChanged { struct Event; }
template unsigned int BSTArray<BSTEventSink<PlayerDifficultySettingChanged::Event>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140ee0830  bscore/BSTArray.inl:731
namespace PlayerInDialogueChanged { struct Event; }
template unsigned int BSTArray<BSTEventSink<PlayerInDialogueChanged::Event>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140ee0870  bscore/BSTArray.inl:731
namespace PlayerLifeStateChanged { struct Event; }
template unsigned int BSTArray<BSTEventSink<PlayerLifeStateChanged::Event>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140ee08b0  bscore/BSTArray.inl:731
namespace PoisonedWeapon { struct Event; }
template unsigned int BSTArray<BSTEventSink<PoisonedWeapon::Event>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140ee08f0  bscore/BSTArray.inl:731
namespace RelationshipChange { struct Event; }
template unsigned int BSTArray<BSTEventSink<RelationshipChange::Event>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140ee0930  bscore/BSTArray.inl:731
namespace RicochetHit { struct Event; }
template unsigned int BSTArray<BSTEventSink<RicochetHit::Event>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140ee0970  bscore/BSTArray.inl:731
namespace SandmanKill { struct Event; }
template unsigned int BSTArray<BSTEventSink<SandmanKill::Event>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140ee09b0  bscore/BSTArray.inl:731
namespace SpeechChallengeSucceeded { struct Event; }
template unsigned int BSTArray<BSTEventSink<SpeechChallengeSucceeded::Event>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140ee09f0  bscore/BSTArray.inl:731
namespace TerminalHacked { struct Event; }
template unsigned int BSTArray<BSTEventSink<TerminalHacked::Event>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140ee0a30  bscore/BSTArray.inl:731
namespace TravelMarkerStateChange { struct Event; }
template unsigned int BSTArray<BSTEventSink<TravelMarkerStateChange::Event>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140ee0a70  bscore/BSTArray.inl:731
namespace WeaponAttack { struct Event; }
template unsigned int BSTArray<BSTEventSink<WeaponAttack::Event>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140ee0ab0  bscore/BSTArray.inl:731
struct BSMovementDataChangedEvent;
template unsigned int BSTArray<BSTEventSource<BSMovementDataChangedEvent>*, BSScrapArrayAllocator>::AddUninitialized();

// @f4 0x140ee0af0  bscore/BSTArray.inl:731
class BSTransformDeltaEvent;
template unsigned int BSTArray<BSTEventSource<BSTransformDeltaEvent>*, BSScrapArrayAllocator>::AddUninitialized();

// @f4 0x140ee0b30  bscore/BSTArray.inl:731
namespace ns_BSTArray_MagicItem_BSTSmallArrayHeapAllocator_32_AddUninitialized {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x20>, public BSTArrayBase {
public:
    uint32_t BSTArray_MagicItem_BSTSmallArrayHeapAllocator_32_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_MagicItem_BSTSmallArrayHeapAllocator_32_AddUninitialized()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x20> > functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace ns_BSTArray_MagicItem_BSTSmallArrayHeapAllocator_32_AddUninitialized

// @f4 0x140ee0b70  bscore/BSTArray.inl:731
template unsigned int BSTArray<BSTTuple<int,int>, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140ee0bb0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_PlayerCharacter {
struct BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Float;  // BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,float>

// BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,float>, BSTArrayHeapAllocator>
struct BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215FloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215FloatArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,float>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_PlayerCharacter

// @f4 0x140ee0bf0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_NiLight {
struct BSTTupleNiPointerNiLightBool;  // BSTTuple<NiPointer<NiLight>,bool>

// BSTArray<BSTTuple<NiPointer<NiLight>,bool>, BSTArrayHeapAllocator>
struct BSTTupleNiPointerNiLightBoolArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleNiPointerNiLightBoolArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<NiPointer<NiLight>,bool>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_NiLight

// @f4 0x140ee0c30  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSPointerHandle_Projectile {
struct BSPointerHandleProjectileBSUntypedPointerHandle215;  // BSPointerHandle<Projectile,BSUntypedPointerHandle<21,5>>

// BSTArray<BSPointerHandle<Projectile,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>
struct BSPointerHandleProjectileBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPointerHandleProjectileBSUntypedPointerHandle215Array::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 4  /* sizeof(BSPointerHandle<Projectile,BSUntypedPointerHandle<21,5>>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSPointerHandle_Projectile

// @f4 0x140ee0c70  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_hknpBSMouseSpringAction {
struct HkRefPtrHknpBSMouseSpringAction;  // hkRefPtr<hknpBSMouseSpringAction>

// BSTArray<hkRefPtr<hknpBSMouseSpringAction>, BSTArrayHeapAllocator>
struct HkRefPtrHknpBSMouseSpringActionArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t HkRefPtrHknpBSMouseSpringActionArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(hkRefPtr<hknpBSMouseSpringAction>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_hknpBSMouseSpringAction

// @f4 0x140ee0cb0  bscore/BSTScatterTable.h:1665
struct SayOnceTimeStampStruct;
template BSTScatterTableEntry<unsigned int, SayOnceTimeStampStruct, BSTScatterTableDefaultKVStorage>* BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, SayOnceTimeStampStruct, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;

// @f4 0x140ee0d00  bscore/BSTScatterTable.h:1665
class TESQuest;
class QuestTargetArray;
template BSTScatterTableEntry<TESQuest*, QuestTargetArray*, BSTScatterTableDefaultKVStorage>* BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest*, QuestTargetArray*, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;

// @f4 0x140ee0d50  bscore/BSTScatterTable.h:1665
template BSTScatterTableEntry<TESFaction const*, CrimeGoldStruct, BSTScatterTableDefaultKVStorage>* BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESFaction const*, CrimeGoldStruct, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;

// @f4 0x140ee0da0  bscore/BSTScatterTable.h:1665
struct FriendshipFactionsStruct;
template BSTScatterTableEntry<TESFaction const*, FriendshipFactionsStruct, BSTScatterTableDefaultKVStorage>* BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESFaction const*, FriendshipFactionsStruct, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;

// @f4 0x140ee0df0  bscore/BSTScatterTable.h:1665
struct StolenItemValueStruct;
template BSTScatterTableEntry<TESFaction const*, StolenItemValueStruct, BSTScatterTableDefaultKVStorage>* BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESFaction const*, StolenItemValueStruct, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;

// @f4 0x140ee0e40  bscore/BSTScatterTable.h:1665
class VatsEffectTarget;
template BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultKVStorage>* BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;

// @f4 0x140ee0eb0  gamebryo/corelibs/nimain/nitdefaultallocator.h:30
namespace ns_DFALL_NiTMapItem_unsigned_int_unsigned_char_Allocate {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* DFALL_NiTMapItem_unsigned_int_unsigned_char_Allocate()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 16, 0, false);
}
}   // namespace ns_DFALL_NiTMapItem_unsigned_int_unsigned_char_Allocate

// @f4 0x140ee1240  bscore/BSTArray.inl:1188
struct BGSActorCellEvent;
template void BSTArray<BSTEventSink<BGSActorCellEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140ee1270  bscore/BSTArray.inl:1188
struct BGSActorDeathEvent;
template void BSTArray<BSTEventSink<BGSActorDeathEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140ee12a0  bscore/BSTArray.inl:1188
namespace BobbleheadCollected { struct Event; }
template void BSTArray<BSTEventSink<BobbleheadCollected::Event>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140ee12d0  bscore/BSTArray.inl:1188
namespace Bounty { struct Event; }
template void BSTArray<BSTEventSink<Bounty::Event>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140ee1300  bscore/BSTArray.inl:1188
namespace ChestLooted { struct Event; }
template void BSTArray<BSTEventSink<ChestLooted::Event>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140ee1330  bscore/BSTArray.inl:1188
namespace CorpseEaten { struct Event; }
template void BSTArray<BSTEventSink<CorpseEaten::Event>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140ee1360  bscore/BSTArray.inl:1188
namespace CriticalHitEvent { struct Event; }
template void BSTArray<BSTEventSink<CriticalHitEvent::Event>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140ee1390  bscore/BSTArray.inl:1188
namespace CustomMarkerUpdate { struct Event; }
template void BSTArray<BSTEventSink<CustomMarkerUpdate::Event>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140ee13c0  bscore/BSTArray.inl:1188
namespace DaysJailed { struct Event; }
template void BSTArray<BSTEventSink<DaysJailed::Event>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140ee13f0  bscore/BSTArray.inl:1188
namespace FatmanDeaths { struct Event; }
template void BSTArray<BSTEventSink<FatmanDeaths::Event>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140ee1420  bscore/BSTArray.inl:1188
namespace FinePaid { struct Event; }
template void BSTArray<BSTEventSink<FinePaid::Event>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140ee1450  bscore/BSTArray.inl:1188
namespace FirstThirdPersonSwitch { struct Event; }
template void BSTArray<BSTEventSink<FirstThirdPersonSwitch::Event>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140ee1480  bscore/BSTArray.inl:1188
namespace FusionCoreConsumed { struct Event; }
template void BSTArray<BSTEventSink<FusionCoreConsumed::Event>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140ee14b0  bscore/BSTArray.inl:1188
namespace FusionCoreEjected { struct Event; }
template void BSTArray<BSTEventSink<FusionCoreEjected::Event>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140ee14e0  bscore/BSTArray.inl:1188
namespace HolotapeStateChanged { struct Event; }
template void BSTArray<BSTEventSink<HolotapeStateChanged::Event>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140ee1510  bscore/BSTArray.inl:1188
namespace InvestmentMade { struct Event; }
template void BSTArray<BSTEventSink<InvestmentMade::Event>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140ee1540  bscore/BSTArray.inl:1188
namespace ItemCrafted { struct Event; }
template void BSTArray<BSTEventSink<ItemCrafted::Event>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140ee1570  bscore/BSTArray.inl:1188
namespace ItemPickpocketed { struct Event; }
template void BSTArray<BSTEventSink<ItemPickpocketed::Event>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140ee15a0  bscore/BSTArray.inl:1188
namespace ItemSteal { struct Event; }
template void BSTArray<BSTEventSink<ItemSteal::Event>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140ee15d0  bscore/BSTArray.inl:1188
namespace JailEscape { struct Event; }
template void BSTArray<BSTEventSink<JailEscape::Event>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140ee1600  bscore/BSTArray.inl:1188
namespace Jailing { struct Event; }
template void BSTArray<BSTEventSink<Jailing::Event>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140ee1630  bscore/BSTArray.inl:1188
namespace JunkItemFound { struct Event; }
template void BSTArray<BSTEventSink<JunkItemFound::Event>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140ee1660  bscore/BSTArray.inl:1188
namespace LevelIncrease { struct Event; }
template void BSTArray<BSTEventSink<LevelIncrease::Event>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140ee1690  bscore/BSTArray.inl:1188
namespace LocationMarkerArrayUpdate { struct Event; }
template void BSTArray<BSTEventSink<LocationMarkerArrayUpdate::Event>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140ee16c0  bscore/BSTArray.inl:1188
namespace MineDisarmed { struct Event; }
template void BSTArray<BSTEventSink<MineDisarmed::Event>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140ee16f0  bscore/BSTArray.inl:1188
namespace MysteriousStrangerVisits { struct Event; }
template void BSTArray<BSTEventSink<MysteriousStrangerVisits::Event>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140ee1720  bscore/BSTArray.inl:1188
namespace PlayerActiveEffectChanged { struct Event; }
template void BSTArray<BSTEventSink<PlayerActiveEffectChanged::Event>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140ee1750  bscore/BSTArray.inl:1188
namespace PlayerAddicted { struct Event; }
template void BSTArray<BSTEventSink<PlayerAddicted::Event>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140ee1780  bscore/BSTArray.inl:1188
namespace PlayerCharacterQuestEvent { struct Event; }
template void BSTArray<BSTEventSink<PlayerCharacterQuestEvent::Event>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140ee17b0  bscore/BSTArray.inl:1188
namespace PlayerDifficultySettingChanged { struct Event; }
template void BSTArray<BSTEventSink<PlayerDifficultySettingChanged::Event>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140ee17e0  bscore/BSTArray.inl:1188
namespace PlayerInDialogueChanged { struct Event; }
template void BSTArray<BSTEventSink<PlayerInDialogueChanged::Event>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140ee1810  bscore/BSTArray.inl:1188
namespace PlayerLifeStateChanged { struct Event; }
template void BSTArray<BSTEventSink<PlayerLifeStateChanged::Event>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140ee1840  bscore/BSTArray.inl:1188
namespace PoisonedWeapon { struct Event; }
template void BSTArray<BSTEventSink<PoisonedWeapon::Event>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140ee1870  bscore/BSTArray.inl:1188
namespace RelationshipChange { struct Event; }
template void BSTArray<BSTEventSink<RelationshipChange::Event>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140ee18a0  bscore/BSTArray.inl:1188
namespace RicochetHit { struct Event; }
template void BSTArray<BSTEventSink<RicochetHit::Event>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140ee18d0  bscore/BSTArray.inl:1188
namespace SandmanKill { struct Event; }
template void BSTArray<BSTEventSink<SandmanKill::Event>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140ee1900  bscore/BSTArray.inl:1188
namespace SpeechChallengeSucceeded { struct Event; }
template void BSTArray<BSTEventSink<SpeechChallengeSucceeded::Event>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140ee1930  bscore/BSTArray.inl:1188
namespace TerminalHacked { struct Event; }
template void BSTArray<BSTEventSink<TerminalHacked::Event>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140ee1960  bscore/BSTArray.inl:1188
namespace TravelMarkerStateChange { struct Event; }
template void BSTArray<BSTEventSink<TravelMarkerStateChange::Event>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140ee1990  bscore/BSTArray.inl:1188
namespace WeaponAttack { struct Event; }
template void BSTArray<BSTEventSink<WeaponAttack::Event>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140ee19c0  bscore/BSTArray.inl:1188
struct PositionPlayerEvent;
template void BSTArray<BSTEventSink<PositionPlayerEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140ee19f0  bscore/BSTArray.inl:1188
struct BSMovementDataChangedEvent;
template void BSTArray<BSTEventSource<BSMovementDataChangedEvent>*, BSScrapArrayAllocator>::Clear(bool);

// @f4 0x140ee1a20  bscore/BSTArray.inl:1188
class BSTransformDeltaEvent;
template void BSTArray<BSTEventSource<BSTransformDeltaEvent>*, BSScrapArrayAllocator>::Clear(bool);

// @f4 0x140ee1a50  bscore/BSTArray.inl:1188
class ImageSpaceModifierInstanceForm;
template void BSTArray<ImageSpaceModifierInstanceForm*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140ee1a80  bscore/BSTArray.inl:1188
// BSTArray_MagicItem_BSTSmallArrayHeapAllocator_32_Clear: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
};

struct SmallArray {
    void BSTArray_MagicItem_BSTSmallArrayHeapAllocator_32_Clear(bool a_freeMemory);

    SmallArrayAllocator ExtendedBuffer;  // 00
    BSTArrayBase              base;       // 28
};

void SmallArray::BSTArray_MagicItem_BSTSmallArrayHeapAllocator_32_Clear(bool a_freeMemory)
{
    if (ExtendedBuffer.Data()) {
        if (a_freeMemory) {
            ExtendedBuffer.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}

// @f4 0x140ee1ac0  bscore/BSTArray.inl:1188
class TESImageSpaceModifier;
template void BSTArray<TESImageSpaceModifier*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140ee1af0  bscore/BSTArray.inl:1188
template void BSTArray<BSTTuple<int,int>, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140ee1b20  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_PlayerCharacter {
struct BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Float;  // BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,float>

// BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,float>, BSTArrayHeapAllocator>
struct BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215FloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215FloatArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_PlayerCharacter

// @f4 0x140ee1b50  bscore/BSTArray.inl:1188
struct Elem8 {
    RefBase* obj;
};
struct Elem16 {
    RefBase* First;
    uint64_t unk08;
};

struct ScrapArr {
    Elem16* pBuffer;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_BSTTuple_NiPointer_NiLight_bool_BSTArrayHeapAllocator_Clear(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr::BSTArray_BSTTuple_NiPointer_NiLight_bool_BSTArrayHeapAllocator_Clear(bool freeMem) {
    Elem16* p = pBuffer;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->First) {
                    p->First->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (freeMem) {
            BSTArrayHeapAllocator_Deallocate();
        }
        size = 0;
    }
}

// @f4 0x140ee1bd0  bscore/BSTArray.inl:1188
template void BSTArray<BSTTuple<NiPoint3,AITimeStamp>, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140ee1c00  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSPointerHandle_Projectile {
struct BSPointerHandleProjectileBSUntypedPointerHandle215;  // BSPointerHandle<Projectile,BSUntypedPointerHandle<21,5>>

// BSTArray<BSPointerHandle<Projectile,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>
struct BSPointerHandleProjectileBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSPointerHandleProjectileBSUntypedPointerHandle215Array::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSPointerHandle_Projectile

// @f4 0x140ee1c30  bscore/BSTArray.inl:1188
// An object whose low 16 bits at +08 hold the reference count.
class RefCountedObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void DeleteThis();

    void DecRef()
    {
        uint32_t oldValue;
        uint32_t newValue;
        do {
            oldValue = refCount;
            newValue = ((oldValue - 1) ^ oldValue) & 0xFFFF ^ oldValue;
        } while ((uint32_t)_InterlockedCompareExchange((long*)&refCount, (long)newValue, (long)oldValue) != oldValue);
        if ((newValue & 0xFFFF) == 0) {
            DeleteThis();
        }
    }

    uint32_t refCount;
};

struct RefCountedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_hkRefPtr_hknpBSMouseSpringAction_BSTArrayHeapAllocator_Clear(RefCountedArray* array, bool freeMemory)
{
    RefCountedObject** item = static_cast<RefCountedObject**>(array->allocator.data);
    if (item) {
        uint32_t size = array->base.size;
        for (uint32_t i = 0; i < size; ++i) {
            RefCountedObject* object = *item;
            if (object && (uint16_t)(object->refCount >> 16) != 0) {
                object->DecRef();
            }
            *item = 0;
            ++item;
        }
        if (freeMemory) {
            array->allocator.Deallocate();
        }
        array->base.size = 0;
    }
}

// @f4 0x140ee1ce0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSBezierCurve_Sample_BSTArrayHeapAllocator_Clear {
struct Sample {
    uint64_t f[2];   // size 0x10
};
}   // namespace ns_BSTArray_BSBezierCurve_Sample_BSTArrayHeapAllocator_Clear
template void BSTArray<ns_BSTArray_BSBezierCurve_Sample_BSTArrayHeapAllocator_Clear::Sample, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140ee1ee0  bscore/BSTValueEvent.h:392
namespace ns_BSTValueEventSource_PlayerAutoAimActorEvent_ClearValue {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. A BSTValueEventSource<Event> seen as its fields: a 0x4-byte held value, its flag at
// +0xc and the lock at +0x10.
struct BSTValueEventSource_PlayerAutoAimActorEvent {
    void* vtable;            // 00
    char OptionalValue_AlignedBuffer[0x4];        // 08
    bool OptionalValue_hasValue;            // c
    char padd[0x3];     // d
    BSSpinLock DataLock;         // 10
};

void BSTValueEventSource_PlayerAutoAimActorEvent_BroadcastEvent(BSTValueEventSource_PlayerAutoAimActorEvent* source) throw();  // sends the (now empty) value to the sinks

// src: reasoned name (one instance of the BSTValueEventSource<Event> template; which event is not recorded where
// it can be read). Under the lock, forgets the held value and tells the sinks.
void BSTValueEventSource_PlayerAutoAimActorEvent_ClearValue(BSTValueEventSource_PlayerAutoAimActorEvent* source)
{
    BSAutoSpinLock locker(&source->DataLock);
    if (source->OptionalValue_hasValue) {
        source->OptionalValue_hasValue = false;
    }
    BSTValueEventSource_PlayerAutoAimActorEvent_BroadcastEvent(source);
}
}   // namespace ns_BSTValueEventSource_PlayerAutoAimActorEvent_ClearValue

// @f4 0x140ee1f40  bscore/BSTValueEvent.h:392
namespace ns_BSTValueEventSource_PlayerCommandTypeEvent_ClearValue {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. A BSTValueEventSource<Event> seen as its fields: a 0x4-byte held value, its flag at
// +0xc and the lock at +0x10.
struct BSTValueEventSource_PlayerCommandTypeEvent {
    void* vtable;            // 00
    char OptionalValue_AlignedBuffer[0x4];        // 08
    bool OptionalValue_hasValue;            // c
    char padd[0x3];     // d
    BSSpinLock DataLock;         // 10
};

void BSTValueEventSource_PlayerCommandTypeEvent_BroadcastEvent(BSTValueEventSource_PlayerCommandTypeEvent* source) throw();  // sends the (now empty) value to the sinks

// src: reasoned name (one instance of the BSTValueEventSource<Event> template; which event is not recorded where
// it can be read). Under the lock, forgets the held value and tells the sinks.
void BSTValueEventSource_PlayerCommandTypeEvent_ClearValue(BSTValueEventSource_PlayerCommandTypeEvent* source)
{
    BSAutoSpinLock locker(&source->DataLock);
    if (source->OptionalValue_hasValue) {
        source->OptionalValue_hasValue = false;
    }
    BSTValueEventSource_PlayerCommandTypeEvent_BroadcastEvent(source);
}
}   // namespace ns_BSTValueEventSource_PlayerCommandTypeEvent_ClearValue

// @f4 0x140ee1fa0  gamebryo/corelibs/nimain/nitmapbase.inl:197
namespace ns_NiTMapBase_ClearValue_uchar {
template <class T> class DFALL;

template <class T0, class T1, class T2> class NiTMapBase;

template <class T0, class T1> class NiTMapItem;

// src: RTTI (slot 4 of NiTMapBase<DFALL<NiTMapItem<unsigned int, unsigned char>>, unsigned int, unsigned char>'s vtable, shared with 1 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void NiTMapBase_ClearValue_uchar(NiTMapBase<DFALL<NiTMapItem<unsigned int, unsigned char>>, unsigned int, unsigned char>* object)
{
}
}   // namespace ns_NiTMapBase_ClearValue_uchar

// @f4 0x140ee1fb0  bscore/BSTArray.inl:1313
// Does nothing (an empty override or callback).
class ImageSpaceModifierInstanceForm;
template void BSTArray<ImageSpaceModifierInstanceForm*, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);

// @f4 0x140ee1fc0  bscore/BSTArray.inl:1313
// Does nothing (an empty override or callback).
class TESImageSpaceModifier;
template void BSTArray<TESImageSpaceModifier*, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);

// @f4 0x140ee1fd0  bscore/BSTArray.inl:1313
struct Element
{
    uint8_t unknown000[0xc];
    float Second;
};

void BSTArray_ConstructDefaultItems_AITimeStamp(Element** elements, uint32_t aiStartIndex, uint32_t aiCount)
{
    Element* ploc = *elements + aiStartIndex;
    if (aiCount != 0)
    {
        uint64_t remaining = aiCount;
        do
        {
            if (ploc != nullptr)
                ploc->Second = -3.402823466e+38f;
            ++ploc;
        } while (--remaining != 0);
    }
}

// @f4 0x140ee2000  bscore/BSTArray.inl:1313
namespace ns_BSTArray_ConstructDefaultItems_BGSInstancedQuestObjective {
struct Entry
{
    uint64_t pObjective;
    uint64_t value1;
};

struct BSTArray_BGSInstancedQuestObjective
{
    Entry* pBuffer;
};

void BSTArray_ConstructDefaultItems_BGSInstancedQuestObjective(BSTArray_BGSInstancedQuestObjective* object, uint32_t aiStartIndex, uint32_t aiCount)
{
    Entry* ploc = &object->pBuffer[aiStartIndex];
    if (aiCount != 0)
    {
        uint64_t remaining = aiCount;
        uint64_t zero = 0;
        do
        {
            if (ploc != nullptr)
            {
                ploc->pObjective = zero;
                ploc->value1 = zero;
            }
            ++ploc;
        } while (--remaining != 0);
    }
}
}   // namespace ns_BSTArray_ConstructDefaultItems_BGSInstancedQuestObjective

// @f4 0x140ee2030  bscore/BSTScatterTable.h:209
template void BSTDefaultScatterTable<unsigned int, SayOnceTimeStampStruct>::TableKernel::ConstructEntry(BSTDefaultScatterTable<unsigned int, SayOnceTimeStampStruct>::TableEntry*, BSTDefaultScatterTable<unsigned int, SayOnceTimeStampStruct>::TableEntry*, const unsigned int&, const SayOnceTimeStampStruct&);

// @f4 0x140ee2050  bscore/BSTScatterTable.h:209
class TESQuest;
class QuestTargetArray;
template void BSTDefaultScatterTable<TESQuest*, QuestTargetArray*>::TableKernel::ConstructEntry(BSTDefaultScatterTable<TESQuest*, QuestTargetArray*>::TableEntry*, BSTDefaultScatterTable<TESQuest*, QuestTargetArray*>::TableEntry*, TESQuest* const&, QuestTargetArray* const&);

// @f4 0x140ee2070  bscore/BSTScatterTable.h:209
void BSTScatterTableKernel_ConstructEntry_CrimeGoldStruct(uint64_t *apEntry,uint64_t apNext,uint64_t *aKey,uint32_t *aValue)
{
  CrimeGoldStruct* pCrimeGoldStruct = reinterpret_cast<CrimeGoldStruct*>(aValue);
  if (apEntry != nullptr) {
    *apEntry = *aKey;
    *(uint32_t *)(apEntry + 1) = *aValue;
    *(uint32_t *)((int64_t)apEntry + 0xc) = pCrimeGoldStruct->iNonViolent;
    *(uint32_t *)(apEntry + 2) = pCrimeGoldStruct->iTotalNonViolentAccumulated;
    *(uint32_t *)((int64_t)apEntry + 0x14) = pCrimeGoldStruct->iTotalViolentAccumulated;
    apEntry[3] = apNext;
  }
}

// @f4 0x140ee20a0  bscore/BSTScatterTable.h:209
struct SourceData
{
    uint16_t iFriendCountArray[4];
};

struct DestinationData
{
    uint64_t Key;
    uint16_t Value[4];
    uint64_t pNext;
};

void BSTScatterTableKernel_ConstructEntry_FriendshipFactionsStruct(DestinationData* apEntry, uint64_t apNext, const uint64_t* aKey, const SourceData* aValue)
{
    if (apEntry == nullptr)
        return;

    apEntry->Key = *aKey;
    apEntry->Value[0] = aValue->iFriendCountArray[0];
    apEntry->Value[1] = aValue->iFriendCountArray[1];
    apEntry->Value[2] = aValue->iFriendCountArray[2];
    apEntry->Value[3] = aValue->iFriendCountArray[3];
    apEntry->pNext = apNext;
}

// @f4 0x140ee20e0  bscore/BSTScatterTable.h:209
struct BSTScatterTableKernel_ConstructEntry_StolenItemValueStruct_Pair
{
    BSTScatterTableKernel_ConstructEntry_StolenItemValueStruct_Pair(const BSTScatterTableKernel_ConstructEntry_StolenItemValueStruct_Pair& o) : iStolenItemValueNoCrime(o.iStolenItemValueNoCrime), iStolenItemValueCrime(o.iStolenItemValueCrime) {}
    uint32_t iStolenItemValueNoCrime;
    uint32_t iStolenItemValueCrime;
};

// Reasoned: an entry (key, pair, owner) constructed in place.
struct BSTScatterTableKernel_ConstructEntry_StolenItemValueStruct_Entry
{
    BSTScatterTableKernel_ConstructEntry_StolenItemValueStruct_Entry(void* o, const uint64_t& k, const BSTScatterTableKernel_ConstructEntry_StolenItemValueStruct_Pair& p) : key(k), pair(p), pNext(o) {}

    uint64_t           key;   // 0x00
    BSTScatterTableKernel_ConstructEntry_StolenItemValueStruct_Pair pair;  // 0x08
    void*              pNext; // 0x10
};

void BSTScatterTableKernel_ConstructEntry_StolenItemValueStruct(BSTScatterTableKernel_ConstructEntry_StolenItemValueStruct_Entry* apEntry, void* apNext, const uint64_t* aKey, const BSTScatterTableKernel_ConstructEntry_StolenItemValueStruct_Pair* aValue)
{
    new (apEntry) BSTScatterTableKernel_ConstructEntry_StolenItemValueStruct_Entry(apNext, *aKey, *aValue);
}

// @f4 0x140ee2100  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_PlayerCharacter {
struct VatsEffectTarget {
    long uiRefCount;
};

struct BSTScatterTableEntry {
    uint32_t Key;
    VatsEffectTarget* Value;
    void* pNext;
};

void BSTScatterTableKernel_ConstructEntry_PlayerCharacter(BSTScatterTableEntry* apEntry, void* apNext, const layout::BSPointerHandle_TESObjectREFR* aKey, VatsEffectTarget** aValue) {
    if (!apEntry)
        return;

    apEntry->Key = aKey->iBits;
    apEntry->Value = *aValue;

    if (*aValue)
        _InterlockedIncrement(&(*aValue)->uiRefCount);

    apEntry->pNext = apNext;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_PlayerCharacter

// @f4 0x140ee2130  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_PlayerCharacter_2 {
struct VatsEffectTarget {
    long uiRefCount;
};

struct BSTScatterTableEntry {
    uint32_t Key;
    VatsEffectTarget* Value;
    void* pNext;
};

void BSTScatterTableKernel_ConstructEntry_PlayerCharacter_2(BSTScatterTableEntry* apEntry, void* apNext, const layout::BSPointerHandle_TESObjectREFR* aKey, VatsEffectTarget** aValue) {
    if (!apEntry)
        return;

    apEntry->Key = aKey->iBits;
    apEntry->Value = *aValue;

    if (*aValue)
        _InterlockedIncrement(&(*aValue)->uiRefCount);

    apEntry->pNext = apNext;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_PlayerCharacter_2

// @f4 0x140ee2160  bscore/bstsingleton.h:217
namespace ns_BSTSingletonSDMOpStaticBuffer_PlayerCamera_Create {
extern uint8_t BSTSingletonSDMOpStaticBuffer_PlayerCamera_QBuffer_cBuffer;
void* PlayerCamera_ctor(void*);

void* BSTSingletonSDMOpStaticBuffer_PlayerCamera_Create(void) {
    return PlayerCamera_ctor(&BSTSingletonSDMOpStaticBuffer_PlayerCamera_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_PlayerCamera_Create

// @f4 0x140ee2170  bscore/bstsingleton.h:217
namespace ns_BSTSingletonSDMOpStaticBuffer_ViewCaster_Create {
extern uint8_t BSTSingletonSDMOpStaticBuffer_ViewCaster_QBuffer_cBuffer;
void* ViewCaster_ctor(void*);

void* BSTSingletonSDMOpStaticBuffer_ViewCaster_Create(void) {
    return ViewCaster_ctor(&BSTSingletonSDMOpStaticBuffer_ViewCaster_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_ViewCaster_Create

// @f4 0x140ee2180  bscore/BSTScatterTable.h:1666
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, SayOnceTimeStampStruct, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<unsigned int, SayOnceTimeStampStruct, BSTScatterTableDefaultKVStorage>*) const;

// @f4 0x140ee21c0  bscore/BSTScatterTable.h:1666
class TESQuest;
class QuestTargetArray;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESQuest*, QuestTargetArray*, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<TESQuest*, QuestTargetArray*, BSTScatterTableDefaultKVStorage>*) const;

// @f4 0x140ee2200  bscore/BSTScatterTable.h:1666
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESFaction const*, CrimeGoldStruct, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<TESFaction const*, CrimeGoldStruct, BSTScatterTableDefaultKVStorage>*) const;

// @f4 0x140ee2240  bscore/BSTScatterTable.h:1666
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESFaction const*, FriendshipFactionsStruct, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<TESFaction const*, FriendshipFactionsStruct, BSTScatterTableDefaultKVStorage>*) const;

// @f4 0x140ee2280  bscore/BSTScatterTable.h:1666
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESFaction const*, StolenItemValueStruct, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<TESFaction const*, StolenItemValueStruct, BSTScatterTableDefaultKVStorage>*) const;

// @f4 0x140ee22c0  bscore/BSTScatterTable.h:1666
class VatsEffectTarget;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultKVStorage>*) const;

// @f4 0x140ee2310  gamebryo/corelibs/nimain/nitdefaultallocator.h:34
namespace ns_DFALL_NiTMapItem_unsigned_int_unsigned_char_Deallocate {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void DFALL_NiTMapItem_unsigned_int_unsigned_char_Deallocate(void*, void* p)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
}
}   // namespace ns_DFALL_NiTMapItem_unsigned_int_unsigned_char_Deallocate

// @f4 0x140ee2350  gamebryo/corelibs/nimain/nitmap.inl:33
namespace ns_NiTMap_unsigned_int_unsigned_char_DeleteItem {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct NiTMapItem_unsigned_int_unsigned_char {
    uint64_t m_pkNext;
    uint8_t unk08;
    uint8_t unk09;
    uint8_t unk0a;
    uint8_t unk0b;
    uint8_t m_val;
};

extern "C" void NiTMap_unsigned_int_unsigned_char_DeleteItem(void* self, NiTMapItem_unsigned_int_unsigned_char* pkItem)
{
    pkItem->m_val = 0;
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, pkItem, false);
}
}   // namespace ns_NiTMap_unsigned_int_unsigned_char_DeleteItem

// @f4 0x140ee2420  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
namespace BobbleheadCollected { struct Event; }
template void BSTArray<BSTEventSink<BobbleheadCollected::Event>*, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);

// @f4 0x140ee2430  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
namespace Bounty { struct Event; }
template void BSTArray<BSTEventSink<Bounty::Event>*, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);

// @f4 0x140ee2440  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
namespace ChestLooted { struct Event; }
template void BSTArray<BSTEventSink<ChestLooted::Event>*, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);

// @f4 0x140ee2450  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
namespace CorpseEaten { struct Event; }
template void BSTArray<BSTEventSink<CorpseEaten::Event>*, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);

// @f4 0x140ee2460  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
namespace CriticalHitEvent { struct Event; }
template void BSTArray<BSTEventSink<CriticalHitEvent::Event>*, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);

// @f4 0x140ee2470  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
namespace CustomMarkerUpdate { struct Event; }
template void BSTArray<BSTEventSink<CustomMarkerUpdate::Event>*, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);

// @f4 0x140ee2480  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
namespace DaysJailed { struct Event; }
template void BSTArray<BSTEventSink<DaysJailed::Event>*, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);

// @f4 0x140ee2490  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
namespace FatmanDeaths { struct Event; }
template void BSTArray<BSTEventSink<FatmanDeaths::Event>*, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);

// @f4 0x140ee24a0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
namespace FinePaid { struct Event; }
template void BSTArray<BSTEventSink<FinePaid::Event>*, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);

// @f4 0x140ee24b0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
namespace FirstThirdPersonSwitch { struct Event; }
template void BSTArray<BSTEventSink<FirstThirdPersonSwitch::Event>*, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);

// @f4 0x140ee24c0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
namespace FusionCoreConsumed { struct Event; }
template void BSTArray<BSTEventSink<FusionCoreConsumed::Event>*, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);

// @f4 0x140ee24d0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
namespace FusionCoreEjected { struct Event; }
template void BSTArray<BSTEventSink<FusionCoreEjected::Event>*, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);

// @f4 0x140ee24e0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
namespace HolotapeStateChanged { struct Event; }
template void BSTArray<BSTEventSink<HolotapeStateChanged::Event>*, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);

// @f4 0x140ee24f0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
namespace InvestmentMade { struct Event; }
template void BSTArray<BSTEventSink<InvestmentMade::Event>*, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);

// @f4 0x140ee2500  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
namespace ItemCrafted { struct Event; }
template void BSTArray<BSTEventSink<ItemCrafted::Event>*, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);

// @f4 0x140ee2510  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
namespace ItemPickpocketed { struct Event; }
template void BSTArray<BSTEventSink<ItemPickpocketed::Event>*, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);

// @f4 0x140ee2520  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
namespace ItemSteal { struct Event; }
template void BSTArray<BSTEventSink<ItemSteal::Event>*, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);

// @f4 0x140ee2530  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
namespace JailEscape { struct Event; }
template void BSTArray<BSTEventSink<JailEscape::Event>*, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);

// @f4 0x140ee2540  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
namespace Jailing { struct Event; }
template void BSTArray<BSTEventSink<Jailing::Event>*, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);

// @f4 0x140ee2550  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
namespace JunkItemFound { struct Event; }
template void BSTArray<BSTEventSink<JunkItemFound::Event>*, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);

// @f4 0x140ee2560  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
namespace LevelIncrease { struct Event; }
template void BSTArray<BSTEventSink<LevelIncrease::Event>*, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);

// @f4 0x140ee2570  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
namespace LocationMarkerArrayUpdate { struct Event; }
template void BSTArray<BSTEventSink<LocationMarkerArrayUpdate::Event>*, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);

// @f4 0x140ee2580  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
namespace MineDisarmed { struct Event; }
template void BSTArray<BSTEventSink<MineDisarmed::Event>*, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);

// @f4 0x140ee2590  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
namespace MysteriousStrangerVisits { struct Event; }
template void BSTArray<BSTEventSink<MysteriousStrangerVisits::Event>*, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);

// @f4 0x140ee25a0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
namespace PlayerActiveEffectChanged { struct Event; }
template void BSTArray<BSTEventSink<PlayerActiveEffectChanged::Event>*, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);

// @f4 0x140ee25b0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
namespace PlayerAddicted { struct Event; }
template void BSTArray<BSTEventSink<PlayerAddicted::Event>*, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);

// @f4 0x140ee25c0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
namespace PlayerCharacterQuestEvent { struct Event; }
template void BSTArray<BSTEventSink<PlayerCharacterQuestEvent::Event>*, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);

// @f4 0x140ee25d0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
namespace PlayerDifficultySettingChanged { struct Event; }
template void BSTArray<BSTEventSink<PlayerDifficultySettingChanged::Event>*, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);

// @f4 0x140ee25e0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
namespace PlayerInDialogueChanged { struct Event; }
template void BSTArray<BSTEventSink<PlayerInDialogueChanged::Event>*, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);

// @f4 0x140ee25f0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
namespace PlayerLifeStateChanged { struct Event; }
template void BSTArray<BSTEventSink<PlayerLifeStateChanged::Event>*, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);

// @f4 0x140ee2600  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
namespace PoisonedWeapon { struct Event; }
template void BSTArray<BSTEventSink<PoisonedWeapon::Event>*, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);

// @f4 0x140ee2610  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
namespace RelationshipChange { struct Event; }
template void BSTArray<BSTEventSink<RelationshipChange::Event>*, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);

// @f4 0x140ee2620  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
namespace RicochetHit { struct Event; }
template void BSTArray<BSTEventSink<RicochetHit::Event>*, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);

// @f4 0x140ee2630  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
namespace SandmanKill { struct Event; }
template void BSTArray<BSTEventSink<SandmanKill::Event>*, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);

// @f4 0x140ee2640  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
namespace SpeechChallengeSucceeded { struct Event; }
template void BSTArray<BSTEventSink<SpeechChallengeSucceeded::Event>*, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);

// @f4 0x140ee2650  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
namespace TerminalHacked { struct Event; }
template void BSTArray<BSTEventSink<TerminalHacked::Event>*, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);

// @f4 0x140ee2660  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
namespace TravelMarkerStateChange { struct Event; }
template void BSTArray<BSTEventSink<TravelMarkerStateChange::Event>*, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);

// @f4 0x140ee2670  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
namespace WeaponAttack { struct Event; }
template void BSTArray<BSTEventSink<WeaponAttack::Event>*, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);

// @f4 0x140ee2680  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
struct BSMovementDataChangedEvent;
template void BSTArray<BSTEventSource<BSMovementDataChangedEvent>*, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);

// @f4 0x140ee2690  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
class BSTransformDeltaEvent;
template void BSTArray<BSTEventSource<BSTransformDeltaEvent>*, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);

// @f4 0x140ee26a0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
class ImageSpaceModifierInstanceForm;
template void BSTArray<ImageSpaceModifierInstanceForm*, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);

// @f4 0x140ee26b0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_MagicItem_BSTSmallArrayHeapAllocator_32_DestructItems()
{
}

// @f4 0x140ee26c0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
class TESImageSpaceModifier;
template void BSTArray<TESImageSpaceModifier*, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);

// @f4 0x140ee26d0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
template void BSTArray<BSTTuple<int,int>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);

// @f4 0x140ee26e0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_PlayerCharacter()
{
}

// @f4 0x140ee26f0  bscore/BSTArray.inl:1452
struct BSTArray_DestructItems_NiLight_RefObject {
    virtual void Unknown00();
    virtual void Destroy();
    volatile long m_uiRefCount;
};

struct BSTArray_DestructItems_NiLight_Entry {
    BSTArray_DestructItems_NiLight_RefObject* First;
    void* extra;
};

struct BSTArray_DestructItems_NiLight_Array {
    BSTArray_DestructItems_NiLight_Entry* pBuffer;
};

// Releases the reference held by each entry in the given range.
void BSTArray_DestructItems_NiLight(BSTArray_DestructItems_NiLight_Array* array, uint32_t aiStartIndex, uint32_t aiCount)
{
    BSTArray_DestructItems_NiLight_Entry* ploc = array->pBuffer + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i) {
        BSTArray_DestructItems_NiLight_RefObject* object = ploc->First;
        if (object && _InterlockedDecrement(&object->m_uiRefCount) == 0) {
            object->Destroy();
        }
        ++ploc;
    }
}

// @f4 0x140ee2760  bscore/BSTArray.inl:1452
// src: PDB 1.10.155 name BSTArray::DestructItems.

// An hkArray of hkRefPtr<T>: only its data pointer is used here.  src: reasoned
struct hkRefPtrArray {
    hkReferencedObject** pBuffer;
};

// description (ours): (drops the references of count pointers from start and clears them)
void BSTArray_hkRefPtr_hknpBSMouseSpringAction_BSTArrayHeapAllocator_DestructItems(hkRefPtrArray* array, unsigned int aiStartIndex, unsigned int aiCount)
{
    hkReferencedObject** pointers = array->pBuffer + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; i++) {
        if (pointers[i])
            pointers[i]->removeReference();
        pointers[i] = 0;
    }
}

// @f4 0x140ee2860  game/ai/PlayerCharacter.h:694
namespace ns_PlayerCharacter_EndDialogue {
class PlayerCharacter;

// src: RTTI (slot 246 of PlayerCharacter's vtable). It does nothing (an empty virtual function).
void PlayerCharacter_EndDialogue(PlayerCharacter* object)
{
}
}   // namespace ns_PlayerCharacter_EndDialogue

// @f4 0x140ee2870  bscore/BSTScatterTable.h:1354
template BSTDefaultScatterTable<unsigned int, SayOnceTimeStampStruct>::TableBase::Iterator BSTDefaultScatterTable<unsigned int, SayOnceTimeStampStruct>::TableBase::EndImpl();

// @f4 0x140ee28a0  bscore/BSTScatterTable.h:1340
template BSTDefaultScatterTable<unsigned int, SayOnceTimeStampStruct>::TableBase::ConstIterator BSTDefaultScatterTable<unsigned int, SayOnceTimeStampStruct>::TableBase::EndImpl() const;

// @f4 0x140ee28d0  bscore/BSTScatterTable.h:1354
class TESQuest;
class QuestTargetArray;
template BSTDefaultScatterTable<TESQuest*, QuestTargetArray*>::TableBase::Iterator BSTDefaultScatterTable<TESQuest*, QuestTargetArray*>::TableBase::EndImpl();

// @f4 0x140ee2900  bscore/BSTScatterTable.h:1340
template BSTDefaultScatterTable<TESFaction const*, CrimeGoldStruct>::TableBase::ConstIterator BSTDefaultScatterTable<TESFaction const*, CrimeGoldStruct>::TableBase::EndImpl() const;

// @f4 0x140ee2930  bscore/BSTScatterTable.h:1340
template BSTDefaultScatterTable<TESFaction const*, FriendshipFactionsStruct>::TableBase::ConstIterator BSTDefaultScatterTable<TESFaction const*, FriendshipFactionsStruct>::TableBase::EndImpl() const;

// @f4 0x140ee2960  bscore/BSTScatterTable.h:1340
template BSTDefaultScatterTable<TESFaction const*, StolenItemValueStruct>::TableBase::ConstIterator BSTDefaultScatterTable<TESFaction const*, StolenItemValueStruct>::TableBase::EndImpl() const;

// @f4 0x140ee2990  bscore/BSTScatterTable.h:1340
class VatsEffectTarget;
template BSTDefaultScatterTable<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>>::TableBase::ConstIterator BSTDefaultScatterTable<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>>::TableBase::EndImpl() const;

// @f4 0x140ee29c0  bscore/BSTScatterTable.h:1340
class VatsEffectTarget;
template BSTDefaultScrapScatterTable<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>>::TableBase::ConstIterator BSTDefaultScrapScatterTable<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>>::TableBase::EndImpl() const;

// @f4 0x140ee29f0  shared/sky/Sky.h:522
struct Sky
{
    void Sky_ForceNextRoom();

    uint8_t unk00[0x394];
    uint32_t uiFlags; // 0x394
};

// Sets flag 0x100.
void Sky::Sky_ForceNextRoom()
{
    uiFlags |= 0x100;
}

// @f4 0x140ee2a00  bscore/bsthashmap.h:388
#pragma pack(push, 4)
// A packed record: a 32-bit id followed by a 64-bit value.
struct Record {
    uint32_t Key;     // 00
    uint64_t Value;  // 04
};
#pragma pack(pop)

// Visitor: copy the record's id and value out when there is a record.
void BSTHashMapBase_GetAt_SayOnceTimeStampStruct(void* context, Record* const* record, uint32_t* id, uint64_t* value)
{
    if (*record != NULL)
    {
        *id = (*record)->Key;
        *value = (*record)->Value;
    }
}

// @f4 0x140ee2a20  bscore/bsthashmap.h:211
class TESQuest;
class QuestTargetArray;
template bool BSTHashMap<TESQuest*, QuestTargetArray*>::MapBase::GetAt(TESQuest* const&, QuestTargetArray*&) const;

// @f4 0x140ee2a30  bscore/bsthashmap.h:211
template bool BSTHashMap<TESFaction const*, CrimeGoldStruct>::MapBase::GetAt(const TESFaction* const&, CrimeGoldStruct&) const;

// @f4 0x140ee2a40  bscore/bsthashmap.h:211
template bool BSTHashMap<TESFaction const*, FriendshipFactionsStruct>::MapBase::GetAt(const TESFaction* const&, FriendshipFactionsStruct&) const;

// @f4 0x140ee2a50  bscore/bsthashmap.h:211
template bool BSTHashMap<TESFaction const*, StolenItemValueStruct>::MapBase::GetAt(const TESFaction* const&, StolenItemValueStruct&) const;

// @f4 0x140ee2a60  bscore/BSTScatterTable.h:301
template const BSTDefaultScatterTable<unsigned int, SayOnceTimeStampStruct>::TableEntry* BSTDefaultScatterTable<unsigned int, SayOnceTimeStampStruct>::TableKernel::GetAt(const BSTDefaultScatterTable<unsigned int, SayOnceTimeStampStruct>::TableEntry*, unsigned int, const unsigned int&) const;

// @f4 0x140ee2ac0  bscore/BSTScatterTable.h:301
class TESQuest;
class QuestTargetArray;
template const BSTDefaultScatterTable<TESQuest*, QuestTargetArray*>::TableEntry* BSTDefaultScatterTable<TESQuest*, QuestTargetArray*>::TableKernel::GetAt(const BSTDefaultScatterTable<TESQuest*, QuestTargetArray*>::TableEntry*, unsigned int, TESQuest* const&) const;

// @f4 0x140ee2b70  bscore/BSTScatterTable.h:301
template const BSTDefaultScatterTable<TESFaction const*, FriendshipFactionsStruct>::TableEntry* BSTDefaultScatterTable<TESFaction const*, FriendshipFactionsStruct>::TableKernel::GetAt(const BSTDefaultScatterTable<TESFaction const*, FriendshipFactionsStruct>::TableEntry*, unsigned int, const TESFaction* const&) const;

// @f4 0x140ee2bd0  bscore/BSTScatterTable.h:301
template const BSTDefaultScatterTable<TESFaction const*, StolenItemValueStruct>::TableEntry* BSTDefaultScatterTable<TESFaction const*, StolenItemValueStruct>::TableKernel::GetAt(const BSTDefaultScatterTable<TESFaction const*, StolenItemValueStruct>::TableEntry*, unsigned int, const TESFaction* const&) const;

// @f4 0x140ee2c30  bscore/BSTScatterTable.h:301
class VatsEffectTarget;
template const BSTDefaultScatterTable<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>>::TableEntry* BSTDefaultScatterTable<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>>::TableKernel::GetAt(const BSTDefaultScatterTable<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>>::TableEntry*, unsigned int, const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>&) const;

// @f4 0x140ee2c90  gamebryo/corelibs/nimain/nitmapbase.inl:148
struct Cls {
    void** vtable;
    uint8_t unk08[8];
    void** m_ppkHashTable;
};

extern "C" bool NiTMapBase_GetAt_uchar(Cls* self, uint32_t key, uint8_t* val)
{
    uint32_t uiIndex = reinterpret_cast<uint32_t(*)(Cls*)>(self->vtable[1])(self);
    void* pkItem = self->m_ppkHashTable[uiIndex];
    if (pkItem != nullptr) {
        do {
            uint32_t nodeKey = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(pkItem) + 8);
            if (reinterpret_cast<bool(*)(Cls*, uint32_t, uint32_t)>(self->vtable[2])(self, key, nodeKey)) {
                *val = *(reinterpret_cast<uint8_t*>(pkItem) + 0xc);
                return true;
            }
            pkItem = *reinterpret_cast<void**>(pkItem);
        } while (pkItem != nullptr);
    }
    return false;
}

// @f4 0x140ee2d30  bscore/BSTScatterTable.h:1133
class TESQuest;
class QuestTargetArray;
template bool BSTDefaultScatterTable<TESQuest*, QuestTargetArray*>::TableBase::GetAtImpl(TESQuest* const&, QuestTargetArray*&) const;

// @f4 0x140ee2dd0  bscore/BSTScatterTable.h:1133
template bool BSTDefaultScatterTable<TESFaction const*, CrimeGoldStruct>::TableBase::GetAtImpl(const TESFaction* const&, CrimeGoldStruct&) const;

// @f4 0x140ee2e70  bscore/BSTScatterTable.h:1133
template bool BSTDefaultScatterTable<TESFaction const*, FriendshipFactionsStruct>::TableBase::GetAtImpl(const TESFaction* const&, FriendshipFactionsStruct&) const;

// @f4 0x140ee2f10  bscore/BSTScatterTable.h:1133
template bool BSTDefaultScatterTable<TESFaction const*, StolenItemValueStruct>::TableBase::GetAtImpl(const TESFaction* const&, StolenItemValueStruct&) const;

// @f4 0x140ee2ff0  game/ai/PlayerCharacter.h:719
// src: reasoned - read qword at offset 0xc78
CombatGroup* PlayerCharacter_GetCombatGroup(layout::PlayerCharacter* self)
{
    return self->pCombatGroup;
}

// @f4 0x140ee3000  game/ai/combat/CombatManager.h:112
namespace ns_CombatManager_GetCombatGroupByIndex {
class CombatGroup;
// CombatManager_GetCombatGroupByIndex: returns entry a_index of the pointer array whose data is at +0x10.
// src: reasoned (name unknown)
struct CombatManager {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    void**   CombatGroups_m_pBase;  // 10

    void* CombatManager_GetCombatGroupByIndex(uint32_t a_index);
};

void* CombatManager::CombatManager_GetCombatGroupByIndex(uint32_t auiIndex)
{
    return CombatGroups_m_pBase[auiIndex];
}
}   // namespace ns_CombatManager_GetCombatGroupByIndex

// @f4 0x140ee3010  game/ai/combat/CombatManager.h:111
struct CombatManager {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t CombatGroups_m_pBase;
    uint16_t CombatGroups_m_usMaxSize;
    uint16_t CombatGroups_m_usSize;
    unsigned int GetCombatGroupCount();
};

unsigned int CombatManager::GetCombatGroupCount() {
    return CombatGroups_m_usSize;
}

// @f4 0x140ee3020  bsmenu/bstinterpolator.inl:49
namespace ns_BSTInterpolator_GetCurrent_NiPoint2 {
struct GetCurrentPositionFunctor
{
    uint8_t pad0[3];
};

struct BSTInterpolator
{
    EaseOutInterpolator Interpolate;
    GetCurrentPositionFunctor GetCurr;
    NiPoint2 Start;
    NiPoint2 Finish;
    float fDuration;
    float fStartTime;
    bool bFinished;

    void GetCurrent(NiPoint2& aCurrent);
};

extern "C" float BSTInterpolator_GetInterpolationValue_NiPoint2(BSTInterpolator* obj);

// src: PC_PDB_2019 0x140ee3020
void BSTInterpolator::GetCurrent(NiPoint2& aCurrent)
{
    float value = BSTInterpolator_GetInterpolationValue_NiPoint2(this);
    NiPoint2 start = Start;
    NiPoint2 finish = Finish;
    NiPoint2 result = finish;

    result.x -= start.x;
    result.y -= start.y;

    NiPoint2 scaled = result;
    scaled.x *= value;
    scaled.y *= value;

    result = scaled;
    result.x += start.x;
    result.y += start.y;

    aCurrent = result;
}
}   // namespace ns_BSTInterpolator_GetCurrent_NiPoint2

// @f4 0x140ee3160  bsmenu/bstinterpolator.inl:81
namespace ns_BSTInterpolator_GetInterpolationValue_NiPoint2 {
extern uint64_t appTimer_uiLastTime;

class GetCurrentPositionFunctor {};
class EaseOutInterpolator {
public:
    float operator()(float fraction) const {
        const float pi = 3.14159265358979323846f;
        return cosf((pi - fraction * pi) * 0.5f);
    }
};

template<class T, class Ease, class ReadCurrent>
class BSTInterpolator {
protected:
    float GetInterpolationValue();
    Ease Interpolate;
    ReadCurrent GetCurr;
    T Start, Finish;
    float fDuration, fStartTime;
    bool bFinished;
};

// src: PC_PDB_2019 0x140ee3160
template<>
float BSTInterpolator<NiPoint2, EaseOutInterpolator, GetCurrentPositionFunctor>::GetInterpolationValue()
{
    if (bFinished)
        return 1.0f;
    float fraction = 1.0f;
    float current = static_cast<float>(appTimer_uiLastTime);
    float end = fStartTime + fDuration;
    if (!(current >= end))
        fraction = (current - fStartTime) / (end - fStartTime);
    bFinished = current >= end;
    float value = Interpolate(fraction);
    if (value > 1.0f)
        value = 1.0f;
    else if (!(value >= 0.0f))
        value = 0.0f;
    return value;
}
}   // namespace ns_BSTInterpolator_GetInterpolationValue_NiPoint2

// @f4 0x140ee3230  shared/tesforms/character/BGSScene.h:499
namespace ns_BGSScene_GetMaxDialogueFOV {
// Hash map at 0x1437146c0: capacity +0x04, end sentinel +0x10, entry array +0x20.
extern unsigned char BGSScene_PlayerDialogueFOVOverrideMap_uiSize[]; // unsigned int capacity (power of two)
extern unsigned char BGSScene_PlayerDialogueFOVOverrideMap_pTerminator[]; // Entry* end-of-chain sentinel
extern unsigned char BGSScene_PlayerDialogueFOVOverrideMap_pTable[]; // Entry* bucket array
extern unsigned char real_41a00000[]; // float minimum value

struct BGSScene {
    char pad00[0xB0];
    BGSScene* pTemplateScene;        // +0xB0
    unsigned int uiFlags; // +0xB8
    float GetMaxDialogueFOV(__int64 argArg);
};
struct Entry {
    BGSScene* key;           // +0x00
    float value;        // +0x08
    int pad0C;
    Entry* next;        // +0x10
};
struct It { Entry* e; Entry* end; };

unsigned char BGSScene_QPlayerDialogueScene(void* owner);
float BGSScene_GetDialogueActionPlayerFOV(BGSScene* obj, __int64 arg);
void BSCRC32_GenerateCRC_uint64(int* outHash, BGSScene* key, int seed);

inline It Find(BGSScene* key, unsigned int hash)
{
    It r; r.e = 0; r.end = 0;
    Entry* entries = *(Entry**)BGSScene_PlayerDialogueFOVOverrideMap_pTable;
    if (!entries) return r;
    Entry* e = &entries[(*(unsigned int*)BGSScene_PlayerDialogueFOVOverrideMap_uiSize - 1) & hash];
    if (!e || !e->next) return r;
    Entry* sentinel = *(Entry**)BGSScene_PlayerDialogueFOVOverrideMap_pTerminator;
    do {
        if (e->key == key) { r.e = e; return r; }
        e = e->next;
    } while (e && e != sentinel);
    return r;
}

float BGSScene::GetMaxDialogueFOV(__int64 afChangeRate)
{
    BGSScene* obj = this;    // Q14: copying the parameters frees their home slots for the hash local
    __int64 arg = afChangeRate;
    int hash;

    unsigned char useMap;
    if (obj->pTemplateScene)
        useMap = BGSScene_QPlayerDialogueScene(obj->pTemplateScene);
    else
        useMap = (obj->uiFlags >> 5) & 1;

    if (useMap) {
        BSCRC32_GenerateCRC_uint64(&hash, obj, 0);
        It it = Find(obj, hash);
        if (it.e && it.e->value >= *(float*)real_41a00000)
            return it.e->value;
        return 0;
    }
    return BGSScene_GetDialogueActionPlayerFOV(obj, arg);
}
}   // namespace ns_BGSScene_GetMaxDialogueFOV

// @f4 0x140ee3310  bscore/BSTScatterTable.h:236
template BSTDefaultScatterTable<unsigned int, SayOnceTimeStampStruct>::TableEntry* BSTDefaultScatterTable<unsigned int, SayOnceTimeStampStruct>::TableKernel::GetNewEntry(BSTDefaultScatterTable<unsigned int, SayOnceTimeStampStruct>::TableEntry*);

// @f4 0x140ee3370  bscore/BSTScatterTable.h:236
class TESQuest;
class QuestTargetArray;
template BSTDefaultScatterTable<TESQuest*, QuestTargetArray*>::TableEntry* BSTDefaultScatterTable<TESQuest*, QuestTargetArray*>::TableKernel::GetNewEntry(BSTDefaultScatterTable<TESQuest*, QuestTargetArray*>::TableEntry*);

// @f4 0x140ee33d0  bscore/BSTScatterTable.h:236
template BSTDefaultScatterTable<TESFaction const*, CrimeGoldStruct>::TableEntry* BSTDefaultScatterTable<TESFaction const*, CrimeGoldStruct>::TableKernel::GetNewEntry(BSTDefaultScatterTable<TESFaction const*, CrimeGoldStruct>::TableEntry*);

// @f4 0x140ee3420  bscore/BSTScatterTable.h:236
template BSTDefaultScatterTable<TESFaction const*, FriendshipFactionsStruct>::TableEntry* BSTDefaultScatterTable<TESFaction const*, FriendshipFactionsStruct>::TableKernel::GetNewEntry(BSTDefaultScatterTable<TESFaction const*, FriendshipFactionsStruct>::TableEntry*);

// @f4 0x140ee3480  bscore/BSTScatterTable.h:236
template BSTDefaultScatterTable<TESFaction const*, StolenItemValueStruct>::TableEntry* BSTDefaultScatterTable<TESFaction const*, StolenItemValueStruct>::TableKernel::GetNewEntry(BSTDefaultScatterTable<TESFaction const*, StolenItemValueStruct>::TableEntry*);

// @f4 0x140ee34e0  bscore/BSTScatterTable.h:236
class VatsEffectTarget;
template BSTDefaultScatterTable<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>>::TableEntry* BSTDefaultScatterTable<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>>::TableKernel::GetNewEntry(BSTDefaultScatterTable<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>>::TableEntry*);

// @f4 0x140ee3540  bscore/BSTScatterTable.h:236
class VatsEffectTarget;
template BSTDefaultScrapScatterTable<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>>::TableEntry* BSTDefaultScrapScatterTable<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>>::TableKernel::GetNewEntry(BSTDefaultScrapScatterTable<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>>::TableEntry*);

// @f4 0x140ee3740  bscore/BSTScatterTable.h:1634
template unsigned int BSTScatterTableDefaultHashPolicy<TESFaction const*>::Hash(const TESFaction* const&) const;

// @f4 0x140ee3970  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_PlayerCamera_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_PlayerCamera_QBuffer_cBuffer;
Singleton* PlayerCamera_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_PlayerCamera_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_PlayerCamera)
        BSTSingletonSDMBase_pinstanceS_PlayerCamera = PlayerCamera_ctor(&BSTSingletonSDMOpStaticBuffer_PlayerCamera_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_PlayerCamera_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140ee39a0  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_ViewCaster_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_ViewCaster;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_ViewCaster_QBuffer_cBuffer;
Singleton* ViewCaster_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_ViewCaster_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_ViewCaster)
        BSTSingletonSDMBase_pinstanceS_ViewCaster = ViewCaster_ctor(&BSTSingletonSDMOpStaticBuffer_ViewCaster_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_ViewCaster_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140ee39d0  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_PlayerCamera {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_PlayerCamera_QBuffer_cBuffer;
Singleton* PlayerCamera_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_PlayerCamera()
{
    if (!BSTSingletonSDMBase_pinstanceS_PlayerCamera)
        BSTSingletonSDMBase_pinstanceS_PlayerCamera = PlayerCamera_ctor(&BSTSingletonSDMOpStaticBuffer_PlayerCamera_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_PlayerCamera

// @f4 0x140ee3a00  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_ViewCaster {
struct EngineService;

extern EngineService BSTSingletonSDMOpStaticBuffer_ViewCaster_QBuffer_cBuffer;
extern EngineService* BSTSingletonSDMBase_pinstanceS_ViewCaster;

EngineService* ViewCaster_ctor(EngineService* storage);

void BSTSingletonSDMBase_InitSDM_ViewCaster()
{
    if (!BSTSingletonSDMBase_pinstanceS_ViewCaster)
        BSTSingletonSDMBase_pinstanceS_ViewCaster = ViewCaster_ctor(&BSTSingletonSDMOpStaticBuffer_ViewCaster_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_ViewCaster

// @f4 0x140ee3a30  bscore/BSTArray.inl:1486
struct BSMovementDataChangedEvent;
template bool BSTArray<BSTEventSource<BSMovementDataChangedEvent>*, BSScrapArrayAllocator>::InitialReserve(unsigned int);

// @f4 0x140ee3a70  bscore/BSTArray.inl:1486
class BSTransformDeltaEvent;
template bool BSTArray<BSTEventSource<BSTransformDeltaEvent>*, BSScrapArrayAllocator>::InitialReserve(unsigned int);

// @f4 0x140ee3ab0  bscore/BSTArray.inl:1486
class TESQuestTarget;
template bool BSTArray<TESQuestTarget*, BSScrapArrayAllocator>::InitialReserve(unsigned int);

// @f4 0x140ee3bd0  game/ai/PlayerCharacter.h:686
namespace ns_PlayerCharacter_InitiateDialogue {
class PlayerCharacter;

// src: RTTI (slot 245 of PlayerCharacter's vtable). It returns false.
bool PlayerCharacter_InitiateDialogue(PlayerCharacter* object)
{
    return false;
}
}   // namespace ns_PlayerCharacter_InitiateDialogue

// @f4 0x140ee3be0  game/ai/PlayerCharacter.h:695
// Does nothing (an empty override or callback).
void PlayerCharacter_InitiateSpectator()
{
}

// @f4 0x140ee3bf0  bscore/BSTArray.inl:745
template bool BSTArray<TESObjectREFR*, BSScrapArrayAllocator>::Insert(unsigned int, TESObjectREFR* const&);

// @f4 0x140ee3c70  bscore/BSTArray.inl:1024
template bool BSTArray<TESObjectREFR*, BSScrapArrayAllocator>::InsertUninitialized(unsigned int);

// @f4 0x140ee3cb0  game/ai/PlayerCharacter.h:1164
namespace ns_PlayerCharacter_Is3rdPersonVisible {
struct PlayerCharacter
{
	char pad00[0xdfe];
	unsigned char ucLow : 4;
	unsigned char ucField : 1;
};

bool PlayerCharacter_Is3rdPersonVisible(const PlayerCharacter* apThis)
{
	return apThis->ucField;
}
}   // namespace ns_PlayerCharacter_Is3rdPersonVisible

// @f4 0x140ee3cc0  bscore/BSTOptional.h:306
struct TargetStruct
{
    uint32_t AlignedBuffer;
    uint8_t hasValue;
};

extern "C" bool BSTOptional_IsEqualValue(TargetStruct* self, layout::BSPointerHandle_Actor* arValue)
{
    if (self->hasValue != 0)
    {
        if (self->AlignedBuffer == arValue->iBits)
        {
            return true;
        }
    }

    return false;
}

// @f4 0x140ee3ce0  game/ai/PlayerCharacter.h:716
namespace ns_PlayerCharacter_IsInCombat {
struct PlayerCharacter
{
	char pad00[0xdff];
	unsigned char ucLow : 1;
	unsigned char ucField : 1;
};

bool PlayerCharacter_IsInCombat(const PlayerCharacter* apThis)
{
	return apThis->ucField;
}
}   // namespace ns_PlayerCharacter_IsInCombat

// @f4 0x140ee3cf0  game/ai/camera/PlayerCamera.h:148
namespace ns_PlayerCamera_IsInVATSState {
class TESCameraState;

// src: PC_PDB_2019 (BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount>, reduced)
template <class T>
struct BSTSmartPointer
{
    T* pObject;
};

// src: PC_PDB_2019 (BSTSmallArray<T,N>: the top bit of the first dword marks the inline buffer in use)
template <class T, unsigned int N>
struct BSTSmallArray
{
    unsigned int GetItemIndex(TESCameraState* apItem) const
    {
        unsigned int iIndex = (unsigned int)-1;
        for (unsigned int i = 0; i < Base.size; ++i)
        {
            if (iIndex != (unsigned int)-1)
                break;
            if (((uiCapacityAndLocal & 0x80000000) ? (const T*)cLocal : pHeap)[i].pObject == apItem)
                iIndex = i;
        }
        return iIndex;
    }

    unsigned int uiCapacityAndLocal;
    union
    {
        T* pHeap;
        char cLocal[N * sizeof(T)];
    };
    BSTArrayBase Base;
};

// src: PC_PDB_2019 (PlayerCamera, reduced)
class PlayerCamera
{
public:
    enum
    {
        VATS_STATE = 2
    };

    bool IsInVATSState() const;

private:
    bool QCameraEquals(unsigned int auiState) const;

public:
    TESCameraState* QCameraState(unsigned int auiState) const;  // PlayerCamera::QCameraState

    char unk00[0x68];
    BSTSmallArray<BSTSmartPointer<TESCameraState>, 13> TempReturnStatesA;  // 68
};

// src: PC_PDB_2019 0x140ee3cf0
bool PlayerCamera::IsInVATSState() const
{
    return QCameraEquals(VATS_STATE) || TempReturnStatesA.GetItemIndex(QCameraState(VATS_STATE)) != (unsigned int)-1;
}
}   // namespace ns_PlayerCamera_IsInVATSState

// @f4 0x140ee3d70  gamebryo/corelibs/nimain/nitmapbase.inl:181
bool NiTMapBase_IsKeysEqual_uchar(const void* context, unsigned int key1, unsigned int key2)
{
    return key1 == key2;
}

// @f4 0x140ee3d80  gamebryo/corelibs/nimain/nitmapbase.inl:171
// Reasoned: the bucket of a 32-bit key (key modulo the bucket count at 0x08).
struct NiTMapBase_KeyToHashIndex_uchar_Table
{
    uint32_t NiTMapBase_KeyToHashIndex_uchar(uint32_t key) const;

    uint64_t unk00;
    uint32_t m_uiHashSize; // 0x08
};

uint32_t NiTMapBase_KeyToHashIndex_uchar_Table::NiTMapBase_KeyToHashIndex_uchar(uint32_t key) const
{
    return (uint32_t)((uint64_t)key % (uint64_t)m_uiHashSize);
}

// @f4 0x140ee3d90  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_PlayerCamera_BSTSingletonSDMOpStaticBuffer_KillSDM {
class PlayerCamera {
public:
    virtual void Destroy(bool releaseStorage);
};
extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;

// src: REASONED; Runs the virtual destructor and clears the static pointer.
void BSTSingletonSDM_PlayerCamera_BSTSingletonSDMOpStaticBuffer_KillSDM() {
    if (BSTSingletonSDMBase_pinstanceS_PlayerCamera) {
        BSTSingletonSDMBase_pinstanceS_PlayerCamera->Destroy(false);
        BSTSingletonSDMBase_pinstanceS_PlayerCamera = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_PlayerCamera_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140ee3dc0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_ViewCaster_BSTSingletonSDMOpStaticBuffer_KillSDM {
extern void* BSTSingletonSDMBase_pinstanceS_ViewCaster;
void ViewCaster_dtor(void*);

void BSTSingletonSDM_ViewCaster_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_ViewCaster != 0)
    {
        ViewCaster_dtor(BSTSingletonSDMBase_pinstanceS_ViewCaster);
        BSTSingletonSDMBase_pinstanceS_ViewCaster = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_ViewCaster_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140ee3df0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_PlayerCamera {
// PlayerCamera: the singleton object (destroyed through its virtual destructor).
class PlayerCamera {
public:
    virtual ~PlayerCamera();
};

extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<PlayerCamera,BSTSingletonSDMOpStaticBuffer<PlayerCamera>>>
struct PlayerCameraSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void PlayerCameraSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_PlayerCamera_global) {
        BSTSingletonSDMBase_pinstanceS_PlayerCamera_global->~PlayerCamera();
        BSTSingletonSDMBase_pinstanceS_PlayerCamera_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_PlayerCamera

// @f4 0x140ee3e20  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_ViewCaster {
extern void* BSTSingletonSDMBase_pinstanceS_ViewCaster;
void ViewCaster_dtor(void*);

void BSTSingletonSDMBase_KillSDM_ViewCaster()
{
    if (BSTSingletonSDMBase_pinstanceS_ViewCaster != 0)
    {
        ViewCaster_dtor(BSTSingletonSDMBase_pinstanceS_ViewCaster);
        BSTSingletonSDMBase_pinstanceS_ViewCaster = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_ViewCaster

// @f4 0x140ee3e50  bscore/BSTArray.inl:1478
namespace BobbleheadCollected { struct Event; }
template void BSTArray<BSTEventSink<BobbleheadCollected::Event>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140ee3e80  bscore/BSTArray.inl:1478
namespace Bounty { struct Event; }
template void BSTArray<BSTEventSink<Bounty::Event>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140ee3eb0  bscore/BSTArray.inl:1478
namespace ChestLooted { struct Event; }
template void BSTArray<BSTEventSink<ChestLooted::Event>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140ee3ee0  bscore/BSTArray.inl:1478
namespace CorpseEaten { struct Event; }
template void BSTArray<BSTEventSink<CorpseEaten::Event>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140ee3f10  bscore/BSTArray.inl:1478
namespace CriticalHitEvent { struct Event; }
template void BSTArray<BSTEventSink<CriticalHitEvent::Event>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140ee3f40  bscore/BSTArray.inl:1478
namespace CustomMarkerUpdate { struct Event; }
template void BSTArray<BSTEventSink<CustomMarkerUpdate::Event>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140ee3f70  bscore/BSTArray.inl:1478
namespace DaysJailed { struct Event; }
template void BSTArray<BSTEventSink<DaysJailed::Event>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140ee3fa0  bscore/BSTArray.inl:1478
namespace FatmanDeaths { struct Event; }
template void BSTArray<BSTEventSink<FatmanDeaths::Event>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140ee3fd0  bscore/BSTArray.inl:1478
namespace FinePaid { struct Event; }
template void BSTArray<BSTEventSink<FinePaid::Event>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140ee4000  bscore/BSTArray.inl:1478
namespace FirstThirdPersonSwitch { struct Event; }
template void BSTArray<BSTEventSink<FirstThirdPersonSwitch::Event>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140ee4030  bscore/BSTArray.inl:1478
namespace FusionCoreConsumed { struct Event; }
template void BSTArray<BSTEventSink<FusionCoreConsumed::Event>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140ee4060  bscore/BSTArray.inl:1478
namespace FusionCoreEjected { struct Event; }
template void BSTArray<BSTEventSink<FusionCoreEjected::Event>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140ee4090  bscore/BSTArray.inl:1478
namespace HolotapeStateChanged { struct Event; }
template void BSTArray<BSTEventSink<HolotapeStateChanged::Event>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140ee40c0  bscore/BSTArray.inl:1478
namespace InvestmentMade { struct Event; }
template void BSTArray<BSTEventSink<InvestmentMade::Event>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140ee40f0  bscore/BSTArray.inl:1478
namespace ItemCrafted { struct Event; }
template void BSTArray<BSTEventSink<ItemCrafted::Event>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140ee4120  bscore/BSTArray.inl:1478
namespace ItemPickpocketed { struct Event; }
template void BSTArray<BSTEventSink<ItemPickpocketed::Event>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140ee4150  bscore/BSTArray.inl:1478
namespace ItemSteal { struct Event; }
template void BSTArray<BSTEventSink<ItemSteal::Event>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140ee4180  bscore/BSTArray.inl:1478
namespace JailEscape { struct Event; }
template void BSTArray<BSTEventSink<JailEscape::Event>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140ee41b0  bscore/BSTArray.inl:1478
namespace Jailing { struct Event; }
template void BSTArray<BSTEventSink<Jailing::Event>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140ee41e0  bscore/BSTArray.inl:1478
namespace JunkItemFound { struct Event; }
template void BSTArray<BSTEventSink<JunkItemFound::Event>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140ee4210  bscore/BSTArray.inl:1478
namespace LevelIncrease { struct Event; }
template void BSTArray<BSTEventSink<LevelIncrease::Event>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140ee4240  bscore/BSTArray.inl:1478
namespace LocationMarkerArrayUpdate { struct Event; }
template void BSTArray<BSTEventSink<LocationMarkerArrayUpdate::Event>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140ee4270  bscore/BSTArray.inl:1478
namespace MineDisarmed { struct Event; }
template void BSTArray<BSTEventSink<MineDisarmed::Event>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140ee42a0  bscore/BSTArray.inl:1478
namespace MysteriousStrangerVisits { struct Event; }
template void BSTArray<BSTEventSink<MysteriousStrangerVisits::Event>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140ee42d0  bscore/BSTArray.inl:1478
namespace PlayerActiveEffectChanged { struct Event; }
template void BSTArray<BSTEventSink<PlayerActiveEffectChanged::Event>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140ee4300  bscore/BSTArray.inl:1478
namespace PlayerAddicted { struct Event; }
template void BSTArray<BSTEventSink<PlayerAddicted::Event>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140ee4330  bscore/BSTArray.inl:1478
namespace PlayerCharacterQuestEvent { struct Event; }
template void BSTArray<BSTEventSink<PlayerCharacterQuestEvent::Event>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140ee4360  bscore/BSTArray.inl:1478
namespace PlayerDifficultySettingChanged { struct Event; }
template void BSTArray<BSTEventSink<PlayerDifficultySettingChanged::Event>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140ee4390  bscore/BSTArray.inl:1478
namespace PlayerInDialogueChanged { struct Event; }
template void BSTArray<BSTEventSink<PlayerInDialogueChanged::Event>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140ee43c0  bscore/BSTArray.inl:1478
namespace PlayerLifeStateChanged { struct Event; }
template void BSTArray<BSTEventSink<PlayerLifeStateChanged::Event>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140ee43f0  bscore/BSTArray.inl:1478
namespace PoisonedWeapon { struct Event; }
template void BSTArray<BSTEventSink<PoisonedWeapon::Event>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140ee4420  bscore/BSTArray.inl:1478
namespace RelationshipChange { struct Event; }
template void BSTArray<BSTEventSink<RelationshipChange::Event>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140ee4450  bscore/BSTArray.inl:1478
namespace RicochetHit { struct Event; }
template void BSTArray<BSTEventSink<RicochetHit::Event>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140ee4480  bscore/BSTArray.inl:1478
namespace SandmanKill { struct Event; }
template void BSTArray<BSTEventSink<SandmanKill::Event>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140ee44b0  bscore/BSTArray.inl:1478
namespace SpeechChallengeSucceeded { struct Event; }
template void BSTArray<BSTEventSink<SpeechChallengeSucceeded::Event>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140ee44e0  bscore/BSTArray.inl:1478
namespace TerminalHacked { struct Event; }
template void BSTArray<BSTEventSink<TerminalHacked::Event>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140ee4510  bscore/BSTArray.inl:1478
namespace TravelMarkerStateChange { struct Event; }
template void BSTArray<BSTEventSink<TravelMarkerStateChange::Event>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140ee4540  bscore/BSTArray.inl:1478
namespace WeaponAttack { struct Event; }
template void BSTArray<BSTEventSink<WeaponAttack::Event>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140ee4570  bscore/BSTArray.inl:1478
// src: PDB 1.10.155 name BSTArray::MoveItems; description (ours): chooses inline or heap data using the storage flag, then moves the requested elements.
void BSTArray_MagicItem_ptr_BSTSmallArrayHeapAllocator_MoveItems(uint8_t* array, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount) {
    void* items = (*reinterpret_cast<const uint32_t*>(array) & 0x80000000u)
        ? array + 8 : *reinterpret_cast<void**>(array + 8);
    reinterpret_cast<BSTArrayBase*>(array + 0x28)->MoveItems(items, aiDestIndex, aiSrcIndex, aiCount, 0x8);
}

// @f4 0x140ee45b0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_TESObjectREFR_float {
struct BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Float;  // BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,float>

// BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,float>, BSTArrayHeapAllocator>
struct BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215FloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215FloatArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 8  /* sizeof(BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,float>) */);
}
}   // namespace ns_BSTArray_MoveItems_TESObjectREFR_float

// @f4 0x140ee45e0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BSTTuple_NiPointer_NiLight_bool_BSTArrayHeapAllocator_MoveItems {
struct BSTTupleNiPointerNiLightBool;  // BSTTuple<NiPointer<NiLight>,bool>

// BSTArray<BSTTuple<NiPointer<NiLight>,bool>, BSTArrayHeapAllocator>
struct BSTTupleNiPointerNiLightBoolArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTTupleNiPointerNiLightBoolArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 16  /* sizeof(BSTTuple<NiPointer<NiLight>,bool>) */);
}
}   // namespace ns_BSTArray_BSTTuple_NiPointer_NiLight_bool_BSTArrayHeapAllocator_MoveItems

// @f4 0x140ee4610  bscore/BSTArray.inl:1478
extern "C" {
    void BSTArrayBase_MoveItems(BSTArrayBase* self, void* dest, uint32_t count, uint32_t typeSize, uint32_t moveCount, uint32_t unused);
}

void BSTArray_BGSBehaviorRootData_BSScrapArrayAllocator_MoveItems(BSTArrayBase* self, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    void* param_rdx_dest = *(void**)((uint8_t*)self + 0x8);
    BSTArrayBase* param_rcx_adj = (BSTArrayBase*)((uint8_t*)self + 0x18);

    BSTArrayBase_MoveItems(param_rcx_adj, param_rdx_dest, aiDestIndex, aiSrcIndex, aiCount, 0x20);
}

// @f4 0x140ee4640  gamebryo/corelibs/nimain/nitmap.inl:26
namespace ns_NiTMap_unsigned_int_unsigned_char_NewItem {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);


template <class Key, class Value>
class NiTMap;


// src: RTTI and modding community, map item allocation.
NiTMapItem<uint32_t, uint8_t>* NiTMap_unsigned_int_unsigned_char_NewItem(NiTMap<uint32_t, uint8_t>*)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    return static_cast<NiTMapItem<uint32_t, uint8_t>*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(NiTMapItem<uint32_t, uint8_t>), 0, false));
}
}   // namespace ns_NiTMap_unsigned_int_unsigned_char_NewItem

// @f4 0x140ee4680  bscore/BSTScatterTable.h:148
template void BSTDefaultScatterTable<unsigned int, SayOnceTimeStampStruct>::TableKernel::NoOpFunctor(const unsigned int&, const SayOnceTimeStampStruct&);

// @f4 0x140ee4690  bscore/BSTScatterTable.h:148
class TESQuest;
class QuestTargetArray;
template void BSTDefaultScatterTable<TESQuest*, QuestTargetArray*>::TableKernel::NoOpFunctor(TESQuest* const&, QuestTargetArray* const&);

// @f4 0x140ee46a0  bscore/BSTScatterTable.h:148
template void BSTDefaultScatterTable<TESFaction const*, CrimeGoldStruct>::TableKernel::NoOpFunctor(const TESFaction* const&, const CrimeGoldStruct&);

// @f4 0x140ee46b0  bscore/BSTScatterTable.h:148
template void BSTDefaultScatterTable<TESFaction const*, FriendshipFactionsStruct>::TableKernel::NoOpFunctor(const TESFaction* const&, const FriendshipFactionsStruct&);

// @f4 0x140ee46c0  bscore/BSTScatterTable.h:148
template void BSTDefaultScatterTable<TESFaction const*, StolenItemValueStruct>::TableKernel::NoOpFunctor(const TESFaction* const&, const StolenItemValueStruct&);

// @f4 0x140ee46d0  bscore/BSTScatterTable.h:148
class VatsEffectTarget;
template void BSTDefaultScatterTable<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>>::TableKernel::NoOpFunctor(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>&, const BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>&);

// @f4 0x140ee46e0  bscore/BSTScatterTable.h:148
class VatsEffectTarget;
template void BSTDefaultScrapScatterTable<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>>::TableKernel::NoOpFunctor(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>&, const BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>&);

// @f4 0x140ee46f0  bscore/bstevent.h:207
struct BGSActorCellEvent;
template void BSTEventSource<BGSActorCellEvent>::Notify(const BGSActorCellEvent&);

// @f4 0x140ee49f0  bscore/bstevent.h:207
struct BGSActorDeathEvent;
template void BSTEventSource<BGSActorDeathEvent>::Notify(const BGSActorDeathEvent&);

// @f4 0x140ee4cf0  bscore/bstevent.h:207
namespace BobbleheadCollected { struct Event; }
template void BSTEventSource<BobbleheadCollected::Event>::Notify(const BobbleheadCollected::Event&);

// @f4 0x140ee4ff0  bscore/bstevent.h:207
namespace Bounty { struct Event; }
template void BSTEventSource<Bounty::Event>::Notify(const Bounty::Event&);

// @f4 0x140ee52f0  bscore/bstevent.h:207
namespace ChestLooted { struct Event; }
template void BSTEventSource<ChestLooted::Event>::Notify(const ChestLooted::Event&);

// @f4 0x140ee55f0  bscore/bstevent.h:207
namespace CorpseEaten { struct Event; }
template void BSTEventSource<CorpseEaten::Event>::Notify(const CorpseEaten::Event&);

// @f4 0x140ee58f0  bscore/bstevent.h:207
namespace CriticalHitEvent { struct Event; }
template void BSTEventSource<CriticalHitEvent::Event>::Notify(const CriticalHitEvent::Event&);

// @f4 0x140ee5bf0  bscore/bstevent.h:207
namespace CustomMarkerUpdate { struct Event; }
template void BSTEventSource<CustomMarkerUpdate::Event>::Notify(const CustomMarkerUpdate::Event&);

// @f4 0x140ee5ef0  bscore/bstevent.h:207
namespace DaysJailed { struct Event; }
template void BSTEventSource<DaysJailed::Event>::Notify(const DaysJailed::Event&);

// @f4 0x140ee61f0  bscore/bstevent.h:207
namespace FatmanDeaths { struct Event; }
template void BSTEventSource<FatmanDeaths::Event>::Notify(const FatmanDeaths::Event&);

// @f4 0x140ee64f0  bscore/bstevent.h:207
namespace FinePaid { struct Event; }
template void BSTEventSource<FinePaid::Event>::Notify(const FinePaid::Event&);

// @f4 0x140ee67f0  bscore/bstevent.h:207
namespace FirstThirdPersonSwitch { struct Event; }
template void BSTEventSource<FirstThirdPersonSwitch::Event>::Notify(const FirstThirdPersonSwitch::Event&);

// @f4 0x140ee6af0  bscore/bstevent.h:207
namespace FusionCoreConsumed { struct Event; }
template void BSTEventSource<FusionCoreConsumed::Event>::Notify(const FusionCoreConsumed::Event&);

// @f4 0x140ee6df0  bscore/bstevent.h:207
namespace FusionCoreEjected { struct Event; }
template void BSTEventSource<FusionCoreEjected::Event>::Notify(const FusionCoreEjected::Event&);

// @f4 0x140ee70f0  bscore/bstevent.h:207
namespace HolotapeStateChanged { struct Event; }
template void BSTEventSource<HolotapeStateChanged::Event>::Notify(const HolotapeStateChanged::Event&);

// @f4 0x140ee73f0  bscore/bstevent.h:207
namespace InvestmentMade { struct Event; }
template void BSTEventSource<InvestmentMade::Event>::Notify(const InvestmentMade::Event&);

// @f4 0x140ee76f0  bscore/bstevent.h:207
namespace ItemCrafted { struct Event; }
template void BSTEventSource<ItemCrafted::Event>::Notify(const ItemCrafted::Event&);

// @f4 0x140ee79f0  bscore/bstevent.h:207
namespace ItemPickpocketed { struct Event; }
template void BSTEventSource<ItemPickpocketed::Event>::Notify(const ItemPickpocketed::Event&);

// @f4 0x140ee7cf0  bscore/bstevent.h:207
namespace ItemSteal { struct Event; }
template void BSTEventSource<ItemSteal::Event>::Notify(const ItemSteal::Event&);

// @f4 0x140ee7ff0  bscore/bstevent.h:207
namespace JailEscape { struct Event; }
template void BSTEventSource<JailEscape::Event>::Notify(const JailEscape::Event&);

// @f4 0x140ee82f0  bscore/bstevent.h:207
namespace Jailing { struct Event; }
template void BSTEventSource<Jailing::Event>::Notify(const Jailing::Event&);

// @f4 0x140ee85f0  bscore/bstevent.h:207
namespace JunkItemFound { struct Event; }
template void BSTEventSource<JunkItemFound::Event>::Notify(const JunkItemFound::Event&);

// @f4 0x140ee88f0  bscore/bstevent.h:207
namespace LevelIncrease { struct Event; }
template void BSTEventSource<LevelIncrease::Event>::Notify(const LevelIncrease::Event&);

// @f4 0x140ee8bf0  bscore/bstevent.h:207
namespace LocationMarkerArrayUpdate { struct Event; }
template void BSTEventSource<LocationMarkerArrayUpdate::Event>::Notify(const LocationMarkerArrayUpdate::Event&);

// @f4 0x140ee8ef0  bscore/bstevent.h:207
namespace MineDisarmed { struct Event; }
template void BSTEventSource<MineDisarmed::Event>::Notify(const MineDisarmed::Event&);

// @f4 0x140ee91f0  bscore/bstevent.h:207
namespace MysteriousStrangerVisits { struct Event; }
template void BSTEventSource<MysteriousStrangerVisits::Event>::Notify(const MysteriousStrangerVisits::Event&);

// @f4 0x140ee94f0  bscore/bstevent.h:207
namespace PlayerActiveEffectChanged { struct Event; }
template void BSTEventSource<PlayerActiveEffectChanged::Event>::Notify(const PlayerActiveEffectChanged::Event&);

// @f4 0x140ee97f0  bscore/bstevent.h:207
namespace PlayerAddicted { struct Event; }
template void BSTEventSource<PlayerAddicted::Event>::Notify(const PlayerAddicted::Event&);

// @f4 0x140ee9af0  bscore/bstevent.h:207
namespace PlayerCharacterQuestEvent { struct Event; }
template void BSTEventSource<PlayerCharacterQuestEvent::Event>::Notify(const PlayerCharacterQuestEvent::Event&);

// @f4 0x140ee9df0  bscore/bstevent.h:207
namespace PlayerDifficultySettingChanged { struct Event; }
template void BSTEventSource<PlayerDifficultySettingChanged::Event>::Notify(const PlayerDifficultySettingChanged::Event&);

// @f4 0x140eea0f0  bscore/bstevent.h:207
namespace PlayerInDialogueChanged { struct Event; }
template void BSTEventSource<PlayerInDialogueChanged::Event>::Notify(const PlayerInDialogueChanged::Event&);

// @f4 0x140eea3f0  bscore/bstevent.h:207
namespace PlayerLifeStateChanged { struct Event; }
template void BSTEventSource<PlayerLifeStateChanged::Event>::Notify(const PlayerLifeStateChanged::Event&);

// @f4 0x140eea6f0  bscore/bstevent.h:207
namespace PoisonedWeapon { struct Event; }
template void BSTEventSource<PoisonedWeapon::Event>::Notify(const PoisonedWeapon::Event&);

// @f4 0x140eea9f0  bscore/bstevent.h:207
namespace RelationshipChange { struct Event; }
template void BSTEventSource<RelationshipChange::Event>::Notify(const RelationshipChange::Event&);

// @f4 0x140eeacf0  bscore/bstevent.h:207
namespace RicochetHit { struct Event; }
template void BSTEventSource<RicochetHit::Event>::Notify(const RicochetHit::Event&);

// @f4 0x140eeaff0  bscore/bstevent.h:207
namespace SandmanKill { struct Event; }
template void BSTEventSource<SandmanKill::Event>::Notify(const SandmanKill::Event&);

// @f4 0x140eeb2f0  bscore/bstevent.h:207
namespace SpeechChallengeSucceeded { struct Event; }
template void BSTEventSource<SpeechChallengeSucceeded::Event>::Notify(const SpeechChallengeSucceeded::Event&);

// @f4 0x140eeb5f0  bscore/bstevent.h:207
namespace TerminalHacked { struct Event; }
template void BSTEventSource<TerminalHacked::Event>::Notify(const TerminalHacked::Event&);

// @f4 0x140eeb8f0  bscore/bstevent.h:207
namespace TravelMarkerStateChange { struct Event; }
template void BSTEventSource<TravelMarkerStateChange::Event>::Notify(const TravelMarkerStateChange::Event&);

// @f4 0x140eebbf0  bscore/bstevent.h:207
namespace WeaponAttack { struct Event; }
template void BSTEventSource<WeaponAttack::Event>::Notify(const WeaponAttack::Event&);

// @f4 0x140eebef0  bscore/bstevent.h:207
struct PerkPointIncreaseEvent;
template void BSTEventSource<PerkPointIncreaseEvent>::Notify(const PerkPointIncreaseEvent&);

// @f4 0x140eec1f0  bscore/bstevent.h:207
struct PositionPlayerEvent;
template void BSTEventSource<PositionPlayerEvent>::Notify(const PositionPlayerEvent&);

// @f4 0x140eec4f0  bscore/bstevent.h:207
struct QueueSurvivalBumpDownMessage;
template void BSTEventSource<QueueSurvivalBumpDownMessage>::Notify(const QueueSurvivalBumpDownMessage&);

// @f4 0x140eec7f0  bscore/bstevent.h:207
struct RevertPlayerCharacterEvent;
template void BSTEventSource<RevertPlayerCharacterEvent>::Notify(const RevertPlayerCharacterEvent&);

// @f4 0x140eecaf0  bscore/bstevent.h:207
class HUDExperienceUpdateEvent;
template void BSTEventSource<HUDExperienceUpdateEvent>::Notify(const HUDExperienceUpdateEvent&);

// @f4 0x140eecdf0  bscore/bstevent.h:207
class PlayerAutoAimActorEvent;
template void BSTEventSource<PlayerAutoAimActorEvent>::Notify(const PlayerAutoAimActorEvent&);

// @f4 0x140eed0f0  bsanimation/BSAnimationGraphChannel.h:119
extern "C" void PlayerControllerXRawChannel_Actor_float_operator_call(void* self, void* out, uint8_t flag, void* arg, void* stackPtr);

struct BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorCCNormDotUpChannel_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t ChannelName;
    uint32_t iValue;
    uint32_t unk1c;
    uint64_t rotObject;
};

extern "C" void BSTAnimationGraphDataChannel_PollChannelUpdateImpl_PlayerControllerXRawChannel(BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorCCNormDotUpChannel_Struct* self, uint8_t abAllowEventQueuesC)
{
    uint64_t unk20 = self->rotObject;
    float val;
    PlayerControllerXRawChannel_Actor_float_operator_call(&self->rotObject, &self->ChannelName, abAllowEventQueuesC, (void*)unk20, &val);
    float copy = val;
    self->iValue = *reinterpret_cast<uint32_t*>(&copy);
}

// @f4 0x140eed140  bsanimation/BSAnimationGraphChannel.h:119
namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_PlayerControllerXSmoothedChannel {
extern "C" void ActorMovementDeltaSmoothedChannel_Actor_float_operator_call(void* self, void* out, uint8_t flag, void* arg, void* stackArg);

extern "C" void BSTAnimationGraphDataChannel_PollChannelUpdateImpl_PlayerControllerXSmoothedChannel(void* self, uint8_t abAllowEventQueuesC)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    float val;
    ActorMovementDeltaSmoothedChannel_Actor_float_operator_call(p + 0x20, p + 0x10, abAllowEventQueuesC, *reinterpret_cast<void**>(p + 0x40), &val);
    val = val;
    uint32_t bits = *reinterpret_cast<uint32_t*>(&val);
    *reinterpret_cast<uint32_t*>(p + 0x18) = bits;
}
}   // namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_PlayerControllerXSmoothedChannel

// @f4 0x140eed190  bsanimation/BSAnimationGraphChannel.h:119
namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_PlayerControllerXSumChannel {
struct BSTAnimationGraphDataChannel
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
    uint8_t unknown011[0x7];
    uint32_t iValue;
    uint64_t unknown020;
    uint64_t rotObject;
};

void PlayerControllerXSumChannel_Actor_float_operator_call(uint64_t* field, uint8_t* data, uint8_t flag, uint64_t value, float* result);

void BSTAnimationGraphDataChannel_PollChannelUpdateImpl_PlayerControllerXSumChannel(BSTAnimationGraphDataChannel* object, uint8_t abAllowEventQueuesC)
{
    float val;
    PlayerControllerXSumChannel_Actor_float_operator_call(&object->unknown020, &object->unknown010, abAllowEventQueuesC, object->rotObject, &val);
    float copy = val;
    object->iValue = *(uint32_t*)&copy;
}
}   // namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_PlayerControllerXSumChannel

// @f4 0x140eed1e0  bsanimation/BSAnimationGraphChannel.h:119
namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_PlayerControllerYRawChannel {
class Actor;
class BSFixedString;

template <class A, class T> class PlayerControllerYRawChannel
{
public:
    void operator()(BSFixedString& name, bool flag, A& actor, T& value);
    A* actor;
};

// A float value copied as a whole.
struct Value
{
    float f;
};

struct Object
{
    void BSTAnimationGraphDataChannel_PollChannelUpdateImpl_PlayerControllerYRawChannel(bool flag);

    uint8_t                                    unk00[0x10];
    uint8_t                                    ChannelName[8];  // 0x10
    Value                            iValue;    // 0x18
    uint8_t                                    unk1C[4];
    PlayerControllerYRawChannel<Actor, float>  channel;  // 0x20
};

void Object::BSTAnimationGraphDataChannel_PollChannelUpdateImpl_PlayerControllerYRawChannel(bool abAllowEventQueuesC)
{
    float val;
    channel(*(BSFixedString*)ChannelName, abAllowEventQueuesC, *channel.actor, val);
    Value result;
    result.f = val;
    iValue = result;
}
}   // namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_PlayerControllerYRawChannel

// @f4 0x140eed230  bsanimation/BSAnimationGraphChannel.h:119
namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_PlayerControllerYSmoothedChannel {
extern "C" void ActorMovementDeltaSmoothedChannel_Actor_float_operator_call(void* self, void* out, uint8_t flag, void* arg, void* stackArg);

extern "C" void BSTAnimationGraphDataChannel_PollChannelUpdateImpl_PlayerControllerYSmoothedChannel(void* self, uint8_t abAllowEventQueuesC)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    float val;
    ActorMovementDeltaSmoothedChannel_Actor_float_operator_call(p + 0x20, p + 0x10, abAllowEventQueuesC, *reinterpret_cast<void**>(p + 0x40), &val);
    val = val;
    uint32_t bits = *reinterpret_cast<uint32_t*>(&val);
    *reinterpret_cast<uint32_t*>(p + 0x18) = bits;
}
}   // namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_PlayerControllerYSmoothedChannel

// @f4 0x140eed280  bsanimation/BSAnimationGraphChannel.h:119
namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_PlayerControllerYSumChannel {
struct BSTAnimationGraphDataChannel
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
    uint8_t unknown011[0x7];
    uint32_t iValue;
    uint64_t unknown020;
    uint64_t rotObject;
};

void PlayerControllerYSumChannel_Actor_float_operator_call(uint64_t* field, uint8_t* data, uint8_t flag, uint64_t value, float* result);

void BSTAnimationGraphDataChannel_PollChannelUpdateImpl_PlayerControllerYSumChannel(BSTAnimationGraphDataChannel* object, uint8_t abAllowEventQueuesC)
{
    float val;
    PlayerControllerYSumChannel_Actor_float_operator_call(&object->unknown020, &object->unknown010, abAllowEventQueuesC, object->rotObject, &val);
    float copy = val;
    object->iValue = *(uint32_t*)&copy;
}
}   // namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_PlayerControllerYSumChannel

// @f4 0x140eed2d0  bsanimation/BSAnimationGraphChannel.h:119
namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_PlayerDirectionSmoothedChannel {
struct BSTAnimationGraphDataChannel
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
    uint8_t unknown011[0x7];
    uint32_t iValue;
    uint64_t unknown020;
    uint64_t rotObject;
};

void PlayerDirectionSmoothedChannel_Actor_float_operator_call(uint64_t* field, uint8_t* data, uint8_t flag, uint64_t value, float* result);

void BSTAnimationGraphDataChannel_PollChannelUpdateImpl_PlayerDirectionSmoothedChannel(BSTAnimationGraphDataChannel* object, uint8_t abAllowEventQueuesC)
{
    float val;
    PlayerDirectionSmoothedChannel_Actor_float_operator_call(&object->unknown020, &object->unknown010, abAllowEventQueuesC, object->rotObject, &val);
    float copy = val;
    object->iValue = *(uint32_t*)&copy;
}
}   // namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_PlayerDirectionSmoothedChannel

// @f4 0x140eed320  bsanimation/BSAnimationGraphChannel.h:119
namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_PlayerFirstSpeedSmoothedChannel {
// Samples the smoothed channel for the actor and copies the resulting value bits into the channel.  src: reasoned name
extern "C" void ActorMovementDeltaSmoothedChannel_Actor_float_operator_call(void* channel, void* name, bool enabled, void* owner, float* value);

// An animation graph data channel: vtable, the cached name at 0x10, the value at 0x18,
// the smoothed channel at 0x20 and the actor at 0x48.  src: RTTI
struct BSTAnimationGraphDataChannel {
    void* vtable;             // 0x00
    uint32_t uiRefCount;         // 0x08
    void* ChannelName;               // 0x10
    uint32_t iValue;           // 0x18
    uint32_t pad1c;           // 0x1c
    char smoothed[0x28];      // 0x20
    void* rotObject;              // 0x48
};

// Reinterprets a value as its raw bits.  src: reasoned name
inline uint32_t AsBits(float value)
{
    return *(uint32_t*)&value;
}

void BSTAnimationGraphDataChannel_PollChannelUpdateImpl_PlayerFirstSpeedSmoothedChannel(BSTAnimationGraphDataChannel* self, bool abAllowEventQueuesC)
{
    float val;
    ActorMovementDeltaSmoothedChannel_Actor_float_operator_call(&self->smoothed, &self->ChannelName, abAllowEventQueuesC, self->rotObject, &val);
    self->iValue = AsBits(val);
}
}   // namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_PlayerFirstSpeedSmoothedChannel

// @f4 0x140eed370  bsanimation/BSAnimationGraphChannel.h:119
namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_PlayerPitchDeltaSmoothedChannel {
extern "C" void ActorMovementDeltaSmoothedChannel_Actor_float_operator_call(void* self, void* out, uint8_t flag, void* arg, void* stackArg);

extern "C" void BSTAnimationGraphDataChannel_PollChannelUpdateImpl_PlayerPitchDeltaSmoothedChannel(void* self, uint8_t abAllowEventQueuesC)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    float val;
    ActorMovementDeltaSmoothedChannel_Actor_float_operator_call(p + 0x20, p + 0x10, abAllowEventQueuesC, *reinterpret_cast<void**>(p + 0x40), &val);
    val = val;
    uint32_t bits = *reinterpret_cast<uint32_t*>(&val);
    *reinterpret_cast<uint32_t*>(p + 0x18) = bits;
}
}   // namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_PlayerPitchDeltaSmoothedChannel

// @f4 0x140eed3c0  game/ai/PlayerCharacter.h:1507
namespace ns_PlayerCharacter_PotentiallyFixRagdollState {
class PlayerCharacter;

// src: RTTI (slot 211 of PlayerCharacter's vtable). It does nothing (an empty virtual function).
void PlayerCharacter_PotentiallyFixRagdollState(PlayerCharacter* object)
{
}
}   // namespace ns_PlayerCharacter_PotentiallyFixRagdollState

// @f4 0x140eed5e0  game/ai/PlayerCharacter.h:1279
extern "C" uint8_t PlayerCharacter_QCanUpdateSync(const uint8_t* rcx);

uint8_t PlayerCharacter_QCanUpdateSync(const uint8_t* rcx) {
    uint8_t val = rcx[0xdff];
    uint8_t result = (~(val >> 4)) & 1;

    return result;
}

// @f4 0x140eed5f0  bscore/bsthashmap.h:216
template bool BSTHashMap<unsigned int, SayOnceTimeStampStruct>::MapBase::QContainsKey(const unsigned int&) const;

// @f4 0x140eed600  bscore/bsthashmap.h:216
class VatsEffectTarget;
template bool BSTHashMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>>::MapBase::QContainsKey(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>&) const;

// @f4 0x140eed610  bscore/BSTScatterTable.h:360
template bool BSTDefaultScatterTable<unsigned int, SayOnceTimeStampStruct>::TableKernel::QContainsKey(const BSTDefaultScatterTable<unsigned int, SayOnceTimeStampStruct>::TableEntry*, unsigned int, const unsigned int&) const;

// @f4 0x140eed670  bscore/BSTScatterTable.h:360
class VatsEffectTarget;
template bool BSTDefaultScatterTable<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>>::TableKernel::QContainsKey(const BSTDefaultScatterTable<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>>::TableEntry*, unsigned int, const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>&) const;

// @f4 0x140eed6d0  bscore/BSTScatterTable.h:1138
template bool BSTDefaultScatterTable<unsigned int, SayOnceTimeStampStruct>::TableBase::QContainsKeyImpl(const unsigned int&) const;

// @f4 0x140eed760  bscore/BSTScatterTable.h:1138
class VatsEffectTarget;
template bool BSTDefaultScatterTable<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>>::TableBase::QContainsKeyImpl(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>&) const;

// @f4 0x140eed9c0  game/ai/PlayerCharacter.h:1213
namespace ns_PlayerCharacter_QLastRiddenMount {
// PlayerCharacter_QLastRiddenMount: returns the 32-bit handle at +0xBB4 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle {
    Handle(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct PlayerCharacter {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t pParentCell;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t data_pObjectReference;  // E0
    uint64_t unkE8;  // E8
    uint64_t pLoadedData;  // F0
    uint64_t pInventoryList;  // F8
    uint64_t spExtraList;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t pPostUpdateDispelList;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t pEditorLocForm;  // 2F0
    uint64_t pEditorLocation;  // 2F8
    uint64_t pCurrentProcess;  // 300
    uint64_t pActorMover;  // 308
    uint64_t pSpeakingAnimArchType;  // 310
    uint64_t spMovementController;  // 318
    uint64_t pInitialPackage;  // 320
    uint64_t pCombatController;  // 328
    uint64_t pVendorFaction;  // 330
    uint64_t AVStorage_BaseValuesA_pBuffer;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t AVStorage_ModifiersA_pBuffer;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t AVStorage_AVLock;  // 368
    uint64_t pExclusiveBranch;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t AddedSpellsA_ExtendedBuffer_Core_Buffer;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint64_t unk3F8;  // 3F8
    uint64_t unk400;  // 400
    uint64_t pCastPowerItems;  // 408
    uint64_t pSelectedPower;  // 410
    uint64_t pRace;  // 418
    uint64_t pPerks;  // 420
    uint64_t spBiped;  // 428
    uint64_t unk430;  // 430
    uint64_t unk438;  // 438
    uint64_t unk440;  // 440
    uint64_t unk448;  // 448
    uint64_t unk450;  // 450
    uint64_t unk458;  // 458
    uint64_t unk460;  // 460
    uint64_t unk468;  // 468
    uint64_t unk470;  // 470
    uint64_t unk478;  // 478
    uint64_t unk480;  // 480
    uint64_t unk488;  // 488
    uint64_t unk490;  // 490
    uint64_t unk498;  // 498
    uint64_t unk4A0;  // 4A0
    uint64_t unk4A8;  // 4A8
    uint64_t unk4B0;  // 4B0
    uint64_t unk4B8;  // 4B8
    uint64_t unk4C0;  // 4C0
    uint64_t unk4C8;  // 4C8
    uint64_t unk4D0;  // 4D0
    uint64_t unk4D8;  // 4D8
    uint64_t unk4E0;  // 4E0
    uint64_t unk4E8;  // 4E8
    uint64_t unk4F0;  // 4F0
    uint64_t unk4F8;  // 4F8
    uint64_t unk500;  // 500
    uint64_t unk508;  // 508
    uint64_t unk510;  // 510
    uint64_t unk518;  // 518
    uint64_t unk520;  // 520
    uint64_t unk528;  // 528
    uint64_t unk530;  // 530
    uint64_t unk538;  // 538
    uint64_t unk540;  // 540
    uint64_t unk548;  // 548
    uint64_t unk550;  // 550
    uint64_t unk558;  // 558
    uint64_t unk560;  // 560
    uint64_t unk568;  // 568
    uint64_t unk570;  // 570
    uint64_t unk578;  // 578
    uint64_t unk580;  // 580
    uint64_t unk588;  // 588
    uint64_t unk590;  // 590
    uint64_t unk598;  // 598
    uint64_t unk5A0;  // 5A0
    uint64_t unk5A8;  // 5A8
    uint64_t unk5B0;  // 5B0
    uint64_t unk5B8;  // 5B8
    uint64_t unk5C0;  // 5C0
    uint64_t unk5C8;  // 5C8
    uint64_t mLock;  // 5D0
    uint64_t pSinksA_pBuffer;  // 5D8
    uint64_t unk5E0;  // 5E0
    uint64_t unk5E8;  // 5E8
    uint64_t pPendingRegistersA_pBuffer;  // 5F0
    uint64_t unk5F8;  // 5F8
    uint64_t unk600;  // 600
    uint64_t pPendingUnregistersA_pBuffer;  // 608
    uint64_t unk610;  // 610
    uint64_t unk618;  // 618
    uint64_t unk620;  // 620
    uint64_t ActorToDisplayOnHUDLock;  // 628
    uint64_t QuestTargetLock;  // 630
    uint64_t unk638;  // 638
    uint64_t unk640;  // 640
    uint64_t unk648;  // 648
    uint64_t CrimeGoldMap_pTerminator;  // 650
    uint64_t unk658;  // 658
    uint64_t CrimeGoldMap_pTable;  // 660
    uint64_t unk668;  // 668
    uint64_t unk670;  // 670
    uint64_t unk678;  // 678
    uint64_t StolenItemValueMap_pTerminator;  // 680
    uint64_t unk688;  // 688
    uint64_t StolenItemValueMap_pTable;  // 690
    uint64_t unk698;  // 698
    uint64_t unk6A0;  // 6A0
    uint64_t unk6A8;  // 6A8
    uint64_t unk6B0;  // 6B0
    uint64_t unk6B8;  // 6B8
    uint64_t unk6C0;  // 6C0
    uint64_t unk6C8;  // 6C8
    uint64_t unk6D0;  // 6D0
    uint64_t unk6D8;  // 6D8
    uint64_t FactionOwnerFriendsMap_pTerminator;  // 6E0
    uint64_t unk6E8;  // 6E8
    uint64_t FactionOwnerFriendsMap_pTable;  // 6F0
    uint64_t unk6F8;  // 6F8
    uint64_t unk700;  // 700
    uint64_t unk708;  // 708
    uint64_t unk710;  // 710
    uint64_t unk718;  // 718
    uint64_t unk720;  // 720
    uint64_t unk728;  // 728
    uint64_t unk730;  // 730
    uint64_t CurrentMapMarkers_pBuffer;  // 738
    uint64_t unk740;  // 740
    uint64_t unk748;  // 748
    uint64_t VelocityArray_pBuffer;  // 750
    uint64_t unk758;  // 758
    uint64_t unk760;  // 760
    uint64_t RunesCast_pBuffer;  // 768
    uint64_t unk770;  // 770
    uint64_t unk778;  // 778
    uint64_t pAnimationImageSpaceModifierA_pBuffer;  // 780
    uint64_t unk788;  // 788
    uint64_t unk790;  // 790
    uint64_t pAnimationImageSpaceInstanceA_pBuffer;  // 798
    uint64_t unk7A0;  // 7A0
    uint64_t unk7A8;  // 7A8
    uint64_t PlayerLights_pBuffer;  // 7B0
    uint64_t unk7B8;  // 7B8
    uint64_t unk7C0;  // 7C0
    uint64_t listQuestLog_m_item;  // 7C8
    uint64_t listQuestLog_m_pkNext;  // 7D0
    uint64_t listObjectives_pBuffer;  // 7D8
    uint64_t unk7E0;  // 7E0
    uint64_t unk7E8;  // 7E8
    uint64_t unk7F0;  // 7F0
    uint64_t unk7F8;  // 7F8
    uint64_t unk800;  // 800
    uint64_t QuestTargets_pTerminator;  // 808
    uint64_t unk810;  // 810
    uint64_t QuestTargets_pTable;  // 818
    uint64_t unk820;  // 820
    uint64_t unk828;  // 828
    uint64_t unk830;  // 830
    uint64_t CurrentSayOnceInfosMap_pTerminator;  // 838
    uint64_t unk840;  // 840
    uint64_t CurrentSayOnceInfosMap_pTable;  // 848
    uint64_t unk850;  // 850
    uint64_t unk858;  // 858
    uint64_t unk860;  // 860
    uint64_t CurrentSpeechRepeatMap_pTerminator;  // 868
    uint64_t unk870;  // 870
    uint64_t CurrentSpeechRepeatMap_pTable;  // 878
    uint64_t unk880;  // 880
    uint64_t DroppedRefList_m_pkNext;  // 888
    uint64_t unk890;  // 890
    uint64_t unk898;  // 898
    uint64_t RandomDoorSpaceMap_m_ppkHashTable;  // 8A0
    uint64_t unk8A8;  // 8A8
    uint64_t pCachedWorldspace;  // 8B0
    uint64_t unk8B8;  // 8B8
    uint64_t unk8C0;  // 8C0
    uint64_t unk8C8;  // 8C8
    uint64_t PipboyAnimSubGraph_ExtendedBuffer_Core_Buffer;  // 8D0
    uint64_t unk8D8;  // 8D8
    uint64_t unk8E0;  // 8E0
    uint64_t kQueuedTargetLoc_pWorld;  // 8E8
    uint64_t kQueuedTargetLoc_pInterior;  // 8F0
    uint64_t kQueuedTargetLoc_pTransitionTel;  // 8F8
    uint64_t unk900;  // 900
    uint64_t unk908;  // 908
    uint64_t unk910;  // 910
    uint64_t kQueuedTargetLoc_pWalkThroughDoor;  // 918
    uint64_t kQueuedTargetLoc_pfnArrivalFunc;  // 920
    uint64_t kQueuedTargetLoc_iArrivalFuncData;  // 928
    uint64_t unk930;  // 930
    uint64_t unk938;  // 938
    uint64_t unk940;  // 940
    uint64_t QueuedFlightLoc_pWorld;  // 948
    uint64_t QueuedFlightLoc_pInterior;  // 950
    uint64_t QueuedFlightLoc_pTransitionTel;  // 958
    uint64_t unk960;  // 960
    uint64_t unk968;  // 968
    uint64_t unk970;  // 970
    uint64_t QueuedFlightLoc_pWalkThroughDoor;  // 978
    uint64_t QueuedFlightLoc_pfnArrivalFunc;  // 980
    uint64_t QueuedFlightLoc_iArrivalFuncData;  // 988
    uint64_t unk990;  // 990
    uint64_t unk998;  // 998
    uint64_t unk9A0;  // 9A0
    uint64_t unk9A8;  // 9A8
    uint64_t unk9B0;  // 9B0
    uint64_t unk9B8;  // 9B8
    uint64_t pFlightMountPathingSolution;  // 9C0
    uint64_t pFlightMountPreloadCell;  // 9C8
    uint64_t MagicFailureSound;  // 9D0
    uint64_t RumorTopicInfoList_pBuffer;  // 9D8
    uint64_t unk9E0;  // 9E0
    uint64_t unk9E8;  // 9E8
    uint64_t unk9F0;  // 9F0
    uint64_t pClosestConversation;  // 9F8
    uint64_t pAIConversationRunning;  // A00
    uint64_t unkA08;  // A08
    uint64_t unkA10;  // A10
    uint64_t unkA18;  // A18
    uint64_t spIronsightsDOFInstance;  // A20
    uint64_t pCurrentPrisonFaction;  // A28
    uint64_t unkA30;  // A30
    uint64_t spAutoAimDebugSphere;  // A38
    uint64_t pCurrHolotape;  // A40
    uint64_t soundHand;  // A48
    uint64_t unkA50;  // A50
    uint64_t unkA58;  // A58
    uint64_t unkA60;  // A60
    uint64_t unkA68;  // A68
    uint64_t unkA70;  // A70
    uint64_t unkA78;  // A78
    uint64_t unkA80;  // A80
    uint64_t unkA88;  // A88
    uint64_t unkA90;  // A90
    uint64_t unkA98;  // A98
    uint64_t unkAA0;  // AA0
    uint64_t unkAA8;  // AA8
    uint64_t unkAB0;  // AB0
    uint64_t unkAB8;  // AB8
    uint64_t unkAC0;  // AC0
    uint64_t unkAC8;  // AC8
    uint64_t unkAD0;  // AD0
    uint64_t unkAD8;  // AD8
    uint64_t unkAE0;  // AE0
    uint64_t unkAE8;  // AE8
    uint64_t unkAF0;  // AF0
    uint64_t unkAF8;  // AF8
    uint64_t unkB00;  // B00
    uint64_t unkB08;  // B08
    uint64_t unkB10;  // B10
    uint64_t unkB18;  // B18
    uint64_t unkB20;  // B20
    uint64_t PlayerCurrentCommandType_OptionalValue;  // B28
    uint64_t PlayerCurrentCommandType_DataLock;  // B30
    uint64_t GrabSpringA_pBuffer;  // B38
    uint64_t unkB40;  // B40
    uint64_t unkB48;  // B48
    uint64_t unkB50;  // B50
    uint64_t unkB58;  // B58
    uint64_t unkB60;  // B60
    uint64_t unkB68;  // B68
    uint64_t sp1stPersonBipedAnim;  // B70
    uint64_t sp1stPerson3D;  // B78
    uint64_t p1stPersonTorso;  // B80
    uint64_t p1stPersonEye;  // B88
    uint64_t unkB90;  // B90
    uint64_t unkB98;  // B98
    uint64_t unkBA0;  // BA0
    uint64_t unkBA8;  // BA8
    uint32_t uiValueStolen;  // BB0
    uint32_t hLastRiddenMount;  // BB4

    Handle PlayerCharacter_QLastRiddenMount();
};

Handle PlayerCharacter::PlayerCharacter_QLastRiddenMount()
{
    return Handle(hLastRiddenMount);
}
}   // namespace ns_PlayerCharacter_QLastRiddenMount

// @f4 0x140eed9d0  game/ai/PlayerRegionState.h:60
struct PlayerRegionState {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t MyData_RegionSoundsA_pBuffer;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t MyData_BorderRegions_pBuffer;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t MyData_pLastKnownWeatherRegion;
    uint64_t MyData_pLastKnownRegionMusic;
    uint64_t unk58;
    uint8_t MyData_bPlayerCellFullyBorderContained;
    uint8_t MyData_bLastTestInBorderRegion;
    unsigned int QLastTestInBorderRegion();
};

unsigned int PlayerRegionState::QLastTestInBorderRegion() {
    return MyData_bLastTestInBorderRegion;
}

// @f4 0x140eed9e0  game/ai/movement/PlayerControls.h:170
struct PlayerControls {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t unk40;
    uint8_t unk44;
    void* QMoveInputVec();
};

void* PlayerControls::QMoveInputVec() {
    return &unk44;
}

// @f4 0x140eed9f0  bsanimation/BSAnimationGraphManager.h:209
// Reads the 32-bit value held at offset 0x50 of the object.
int BSAnimationGraphManager_QNumGraphs(void* object)
{
    char* bytes = static_cast<char*>(object);
    return *reinterpret_cast<int*>(bytes + 0x50);
}

// @f4 0x140eeda00  bsdevices/BSInputEnableManager.h:56
// Reads the 32-bit value held at offset 4 of the object.
int OtherEventEnabledEvent_QOldOtherEventFlag(OtherEventEnabledEvent* object)
{
    OtherEventEnabledEvent* bytes = object;
    return bytes->iOldOtherEventFlag;
}

// @f4 0x140eeda10  bsdevices/BSInputEnableManager.h:55
// Reads the 32-bit value the pointer refers to.
int32_t OtherEventEnabledEvent_QOtherEventFlag(const OtherEventEnabledEvent* value)
{
    return value->iNewOtherEventFlag;
}

// @f4 0x140eeda20  game/ai/ProcessLists.h:164
struct ProcessLists {
    void* f000; void* f008; void* MovementSyncSema; void* f018; void* f020; void* f028; void* f030; void* f038; void* HighActorHandleArray_pBuffer; void* f048; void* f050; void* LowActorHandleArray_pBuffer; void* f060; void* f068; void* MiddleHighActorHandleArray_pBuffer; void* f078; void* f080; void* MiddleLowActorHandleArray_pBuffer; void* f090; void* f098; void* f0a0; void* f0a8; void* f0b0; void* f0b8; void* f0c0; void* f0c8; void* f0d0; void* f0d8; void* f0e0; void* f0e8; void* f0f0; void* GlobalTempEffectA_pBuffer; void* f100; void* f108; void* f110; void* MagicEffectA_pBuffer; void* f120; void* f128; void* f130; void* InterfaceEffectA_pBuffer; void* f140; void* f148; void* f150; void* ReferenceMuzzleFlashList_m_item; void* ReferenceMuzzleFlashList_m_pkNext; void* TempShouldMoveArray_pBuffer; void* f170; void* f178; void* f180; void* AliveActorList_m_pkNext; void* f190; void* IdleChatterActorList_m_pkNext; void* f1a0; void* RandomDialogueActorList_m_pkNext; void* InitPackageLocationsQueue_pBuffer; void* f1b8; void* f1c0; void* f1c8; void* InitAnimPositionQueue_pBuffer; void* f1d8; void* f1e0; void* SyncPositionQueue_pBuffer; void* f1f0; void* f1f8;
    float fPlayerActionCommentTimer;
    float QPlayerActionsCommentTimer();
};

// src: reasoned - field accessor at offset 0x200
float ProcessLists::QPlayerActionsCommentTimer()
{
    return fPlayerActionCommentTimer;
}

// @f4 0x140eeda30  shared/misc/GlobalFunc.h:585
namespace ns_FixedStrings_QPlayerResponse {
extern char FixedStrings_strPlayerResponse;

class BGSProcedureRangeExecState
{
public:
    const void* FixedStrings_QPlayerResponse() const;
};

const void* BGSProcedureRangeExecState::FixedStrings_QPlayerResponse() const
{
    return &FixedStrings_strPlayerResponse;
}
}   // namespace ns_FixedStrings_QPlayerResponse

// @f4 0x140eeda40  bsmain/BSBezierCurve.h:57
// Returns its argument unchanged; the identity accessor.
void* BSBezierCurve_Sample_QPosition(void* object)
{
    return object;
}

// @f4 0x140eeda50  game/ai/camera/DialogueCameraState.h:69
// src: reasoned - address of subobject at 0x198
void* DialogueCameraState_QPrimary(void* self)
{
    return (char*)self + 0x198;
}

// @f4 0x140eeda60  game/dialogue/MenuTopic.h:136
struct MenuTopicManager {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t pInputLayer;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint32_t unk50;
    uint16_t unk54;
    uint8_t b3rdPersonCameraReady;
    unsigned int QReady3rdPersonCamera();
};

unsigned int MenuTopicManager::QReady3rdPersonCamera() {
    return b3rdPersonCameraReady;
}

// @f4 0x140eeda70  game/ai/PlayerCharacter.cpp:14300
// Reads the leading 32-bit field of the object.
int FindReplacementSlotFunctor_QReplacementIndex(const FindReplacementSlotFunctor* value)
{
    return value->uiReplacementIndex;
}

// @f4 0x140eeda80  bsmain/BSBezierCurve.h:114
struct BSBezierCurve {
    uint64_t PointsA_pBuffer;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
    void* QSamples();
};

void* BSBezierCurve::QSamples() {
    return &unk18;
}

// @f4 0x140eeda90  bscore/bsthashmap.h:309
template unsigned int BSTHashMap<unsigned int, SayOnceTimeStampStruct>::MapBase::QSize() const;

// @f4 0x140eedaa0  bscore/bsthashmap.h:309
template unsigned int BSTHashMap<TESBoundObject const*, unsigned int>::MapBase::QSize() const;

// @f4 0x140eedab0  bscore/bsthashmap.h:309
template unsigned int BSTHashMap<TESFaction const*, CrimeGoldStruct>::MapBase::QSize() const;

// @f4 0x140eedac0  bscore/bsthashmap.h:309
template unsigned int BSTHashMap<TESFaction const*, FriendshipFactionsStruct>::MapBase::QSize() const;

// @f4 0x140eedad0  bscore/bsthashmap.h:309
template unsigned int BSTHashMap<TESFaction const*, StolenItemValueStruct>::MapBase::QSize() const;

// @f4 0x140eedae0  bscore/bsthashmap.h:309
class VatsEffectTarget;
template unsigned int BSTHashMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>>::MapBase::QSize() const;

// @f4 0x140eedaf0  bscore/bsthashmap.h:309
class VatsEffectTarget;
template unsigned int BSTScrapHashMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>>::MapBase::QSize() const;

// @f4 0x140eedb00  bscore/BSTScatterTable.h:1243
template unsigned int BSTDefaultScatterTable<unsigned int, SayOnceTimeStampStruct>::TableBase::QSizeImpl() const;

// @f4 0x140eedb10  bscore/BSTScatterTable.h:1243
template unsigned int BSTDefaultScatterTable<TESBoundObject const*, unsigned int>::TableBase::QSizeImpl() const;

// @f4 0x140eedb20  bscore/BSTScatterTable.h:1243
template unsigned int BSTDefaultScatterTable<TESFaction const*, CrimeGoldStruct>::TableBase::QSizeImpl() const;

// @f4 0x140eedb30  bscore/BSTScatterTable.h:1243
template unsigned int BSTDefaultScatterTable<TESFaction const*, FriendshipFactionsStruct>::TableBase::QSizeImpl() const;

// @f4 0x140eedb40  bscore/BSTScatterTable.h:1243
template unsigned int BSTDefaultScatterTable<TESFaction const*, StolenItemValueStruct>::TableBase::QSizeImpl() const;

// @f4 0x140eedb50  bscore/BSTScatterTable.h:1243
class VatsEffectTarget;
template unsigned int BSTDefaultScatterTable<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>>::TableBase::QSizeImpl() const;

// @f4 0x140eedb60  bscore/BSTScatterTable.h:1243
class VatsEffectTarget;
template unsigned int BSTDefaultScrapScatterTable<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>>::TableBase::QSizeImpl() const;

// @f4 0x140eedb70  game/ai/camera/ThirdPersonState.h:73
// ThirdPersonState_QSkipDialogueCamera: reads a global byte flag.
// src: reasoned â€” movzx of a DAT_-bound global.
extern "C" unsigned char ThirdPersonState_bSkipDialogueCamera;

unsigned char ThirdPersonState_QSkipDialogueCamera(void* self) {
    return ThirdPersonState_bSkipDialogueCamera;
}

// @f4 0x140eedb80  shared/misc/GlobalFunc.h:726
namespace ns_FixedStrings_QSnapToDirectAtTarget {
extern char FixedStrings_strSnapToDirectAtTarget;

class BGSProcedureRangeExecState
{
public:
    const void* FixedStrings_QSnapToDirectAtTarget() const;
};

const void* BGSProcedureRangeExecState::FixedStrings_QSnapToDirectAtTarget() const
{
    return &FixedStrings_strSnapToDirectAtTarget;
}
}   // namespace ns_FixedStrings_QSnapToDirectAtTarget

// @f4 0x140eedb90  game/ai/combat/HitData.h:167
struct HitData {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* ImpactData_spColObj; void* f038; void* f040; void* f048; void* spAttackData; void* Weapon_pObject; void* Weapon_spInstanceData; void* pCriticalEffect; void* pHitEffect; void* spVATSCommand; void* pAmmo; void* pDamageTypesA; void* f090; void* f098; void* f0a0; void* f0a8;
    float fSneakAttackBonus;
    float QSneakAttackBonus();
};

// src: reasoned - field accessor at offset 0xb0
float HitData::QSneakAttackBonus()
{
    return fSneakAttackBonus;
}

// @f4 0x140eedba0  game/ai/PlayerCharacter.h:1309
namespace ns_PlayerCharacter_QSprinting {
struct PlayerCharacter
{
	char pad00[0xe00];
	unsigned char ucLow : 3;
	unsigned char ucField : 1;
    bool QSprinting() const;
};

bool PlayerCharacter::QSprinting() const
{
	return ucField;
}
}   // namespace ns_PlayerCharacter_QSprinting

// @f4 0x140eedbb0  bshavok/bhkCharacterController.inl:113
struct bhkCharacterController {
    char m_pad[0x388];
    int iSupportCount;
    int QSupportCount();
};

int bhkCharacterController::QSupportCount() { return iSupportCount; }

// @f4 0x140eedbc0  bscore/BSTScatterTable.h:163
template BSTDefaultScatterTable<unsigned int, SayOnceTimeStampStruct>::TableEntry* BSTDefaultScatterTable<unsigned int, SayOnceTimeStampStruct>::TableKernel::QTerminatorAddr();

// @f4 0x140eedbd0  bscore/BSTScatterTable.h:163
class TESQuest;
class QuestTargetArray;
template BSTDefaultScatterTable<TESQuest*, QuestTargetArray*>::TableEntry* BSTDefaultScatterTable<TESQuest*, QuestTargetArray*>::TableKernel::QTerminatorAddr();

// @f4 0x140eedbe0  bscore/BSTScatterTable.h:163
template BSTDefaultScatterTable<TESFaction const*, CrimeGoldStruct>::TableEntry* BSTDefaultScatterTable<TESFaction const*, CrimeGoldStruct>::TableKernel::QTerminatorAddr();

// @f4 0x140eedbf0  bscore/BSTScatterTable.h:163
template BSTDefaultScatterTable<TESFaction const*, FriendshipFactionsStruct>::TableEntry* BSTDefaultScatterTable<TESFaction const*, FriendshipFactionsStruct>::TableKernel::QTerminatorAddr();

// @f4 0x140eedc00  bscore/BSTScatterTable.h:163
template BSTDefaultScatterTable<TESFaction const*, StolenItemValueStruct>::TableEntry* BSTDefaultScatterTable<TESFaction const*, StolenItemValueStruct>::TableKernel::QTerminatorAddr();

// @f4 0x140eedc10  bscore/BSTScatterTable.h:163
class VatsEffectTarget;
template BSTDefaultScatterTable<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>>::TableEntry* BSTDefaultScatterTable<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>>::TableKernel::QTerminatorAddr();

// @f4 0x140eedc20  bscore/BSTScatterTable.h:163
class VatsEffectTarget;
template BSTDefaultScrapScatterTable<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>>::TableEntry* BSTDefaultScrapScatterTable<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>>::TableKernel::QTerminatorAddr();

// @f4 0x140eedc30  shared/misc/handletypes.h:118
namespace ns_HandleDetail_AsKeyStorage_QValue_BSTSmartPointer {
struct UnkObject {
    uint64_t unk00;
    void* Value;
};

void* HandleDetail_AsKeyStorage_QValue_BSTSmartPointer(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_HandleDetail_AsKeyStorage_QValue_BSTSmartPointer

// @f4 0x140eedc40  bscore/BSTScatterTable.h:1616
template const SayOnceTimeStampStruct& BSTScatterTableDefaultKVStorage<unsigned int, SayOnceTimeStampStruct>::QValue() const;

// @f4 0x140eedc50  bscore/BSTScatterTable.h:1616
template const CrimeGoldStruct& BSTScatterTableDefaultKVStorage<TESFaction const*, CrimeGoldStruct>::QValue() const;

// @f4 0x140eedc60  bscore/BSTScatterTable.h:1616
template const FriendshipFactionsStruct& BSTScatterTableDefaultKVStorage<TESFaction const*, FriendshipFactionsStruct>::QValue() const;

// @f4 0x140eedc70  bscore/BSTScatterTable.h:1616
template const StolenItemValueStruct& BSTScatterTableDefaultKVStorage<TESFaction const*, StolenItemValueStruct>::QValue() const;

// @f4 0x140eedc80  bscore/BSTScatterTable.h:78
template const SayOnceTimeStampStruct& BSTScatterTableEntry<unsigned int, SayOnceTimeStampStruct, BSTScatterTableDefaultKVStorage>::QValue() const;

// @f4 0x140eedc90  bscore/BSTScatterTable.h:78
template const CrimeGoldStruct& BSTScatterTableEntry<TESFaction const*, CrimeGoldStruct, BSTScatterTableDefaultKVStorage>::QValue() const;

// @f4 0x140eedca0  bscore/BSTScatterTable.h:78
template const FriendshipFactionsStruct& BSTScatterTableEntry<TESFaction const*, FriendshipFactionsStruct, BSTScatterTableDefaultKVStorage>::QValue() const;

// @f4 0x140eedcb0  bscore/BSTScatterTable.h:78
template const StolenItemValueStruct& BSTScatterTableEntry<TESFaction const*, StolenItemValueStruct, BSTScatterTableDefaultKVStorage>::QValue() const;

// @f4 0x140eedcc0  bscore/BSTScatterTable.h:78
class VatsEffectTarget;
template const BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>& BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultKVStorage>::QValue() const;

// @f4 0x140eedcd0  bscore/BSTValueEvent.h:377
namespace ns_BSTValueEventSource_PlayerAutoAimActorEvent_QValue {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTValueEventSource_PlayerAutoAimActorEvent_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTValueEventSource_PlayerAutoAimActorEvent_QValue

// @f4 0x140eedce0  shared/tesforms/world/TESObjectCELL.h:1097
// TESObjectCELL_QVisCalcDate: word field getter at far offset 0xec.
// src: reasoned â€” movzx word of an unknown owner's field; Q4 byte arithmetic.
unsigned short TESObjectCELL_QVisCalcDate(void* self) {
    return *&((fields::TESObjectCELL *)self)->usVisCalcDate;
}

// @f4 0x140eedcf0  bscore/bstevent.h:131
namespace BobbleheadCollected { struct Event; }
template void BSTEventSource<BobbleheadCollected::Event>::RegisterSink(BSTEventSink<BobbleheadCollected::Event>*);

// @f4 0x140eedea0  bscore/bstevent.h:131
namespace Bounty { struct Event; }
template void BSTEventSource<Bounty::Event>::RegisterSink(BSTEventSink<Bounty::Event>*);

// @f4 0x140eee050  bscore/bstevent.h:131
namespace ChestLooted { struct Event; }
template void BSTEventSource<ChestLooted::Event>::RegisterSink(BSTEventSink<ChestLooted::Event>*);

// @f4 0x140eee200  bscore/bstevent.h:131
namespace CorpseEaten { struct Event; }
template void BSTEventSource<CorpseEaten::Event>::RegisterSink(BSTEventSink<CorpseEaten::Event>*);

// @f4 0x140eee3b0  bscore/bstevent.h:131
namespace CriticalHitEvent { struct Event; }
template void BSTEventSource<CriticalHitEvent::Event>::RegisterSink(BSTEventSink<CriticalHitEvent::Event>*);

// @f4 0x140eee560  bscore/bstevent.h:131
namespace CustomMarkerUpdate { struct Event; }
template void BSTEventSource<CustomMarkerUpdate::Event>::RegisterSink(BSTEventSink<CustomMarkerUpdate::Event>*);
