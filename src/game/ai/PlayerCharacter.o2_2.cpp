// Functions of game/ai/PlayerCharacter in the original source (src: PDB 1.10.155).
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

// @f4 0x140ee02f0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_FatmanDeaths {
struct BSTEventSinkFatmanDeaths_Event;  // BSTEventSink<FatmanDeaths::Event>

// BSTArray<BSTEventSink<FatmanDeaths::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFatmanDeaths_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkFatmanDeaths_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkFatmanDeaths_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_FatmanDeaths

// @f4 0x140ee0330  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_FinePaid {
struct BSTEventSinkFinePaid_Event;  // BSTEventSink<FinePaid::Event>

// BSTArray<BSTEventSink<FinePaid::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFinePaid_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkFinePaid_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkFinePaid_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_FinePaid

// @f4 0x140ee0370  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_FirstThirdPersonSwitch {
struct BSTEventSinkFirstThirdPersonSwitch_Event;  // BSTEventSink<FirstThirdPersonSwitch::Event>

// BSTArray<BSTEventSink<FirstThirdPersonSwitch::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFirstThirdPersonSwitch_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkFirstThirdPersonSwitch_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkFirstThirdPersonSwitch_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_FirstThirdPersonSwitch

// @f4 0x140ee03b0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_FusionCoreConsumed {
struct BSTEventSinkFusionCoreConsumed_Event;  // BSTEventSink<FusionCoreConsumed::Event>

// BSTArray<BSTEventSink<FusionCoreConsumed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFusionCoreConsumed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkFusionCoreConsumed_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkFusionCoreConsumed_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_FusionCoreConsumed

// @f4 0x140ee03f0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_FusionCoreEjected {
struct BSTEventSinkFusionCoreEjected_Event;  // BSTEventSink<FusionCoreEjected::Event>

// BSTArray<BSTEventSink<FusionCoreEjected::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFusionCoreEjected_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkFusionCoreEjected_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkFusionCoreEjected_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_FusionCoreEjected

// @f4 0x140ee0430  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_HolotapeStateChanged {
struct BSTEventSinkHolotapeStateChanged_Event;  // BSTEventSink<HolotapeStateChanged::Event>

// BSTArray<BSTEventSink<HolotapeStateChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkHolotapeStateChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkHolotapeStateChanged_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkHolotapeStateChanged_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_HolotapeStateChanged

// @f4 0x140ee0470  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_InvestmentMade {
struct BSTEventSinkInvestmentMade_Event;  // BSTEventSink<InvestmentMade::Event>

// BSTArray<BSTEventSink<InvestmentMade::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkInvestmentMade_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkInvestmentMade_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkInvestmentMade_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_InvestmentMade

// @f4 0x140ee04b0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_ItemCrafted {
struct BSTEventSinkItemCrafted_Event;  // BSTEventSink<ItemCrafted::Event>

// BSTArray<BSTEventSink<ItemCrafted::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkItemCrafted_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkItemCrafted_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkItemCrafted_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_ItemCrafted

// @f4 0x140ee04f0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_ItemPickpocketed {
struct BSTEventSinkItemPickpocketed_Event;  // BSTEventSink<ItemPickpocketed::Event>

// BSTArray<BSTEventSink<ItemPickpocketed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkItemPickpocketed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkItemPickpocketed_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkItemPickpocketed_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_ItemPickpocketed

// @f4 0x140ee0530  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_ItemSteal {
struct BSTEventSinkItemSteal_Event;  // BSTEventSink<ItemSteal::Event>

// BSTArray<BSTEventSink<ItemSteal::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkItemSteal_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkItemSteal_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkItemSteal_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_ItemSteal

// @f4 0x140ee0570  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_JailEscape {
struct BSTEventSinkJailEscape_Event;  // BSTEventSink<JailEscape::Event>

// BSTArray<BSTEventSink<JailEscape::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkJailEscape_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkJailEscape_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkJailEscape_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_JailEscape

// @f4 0x140ee05b0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_Jailing {
struct BSTEventSinkJailing_Event;  // BSTEventSink<Jailing::Event>

// BSTArray<BSTEventSink<Jailing::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkJailing_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkJailing_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkJailing_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_Jailing

// @f4 0x140ee05f0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_JunkItemFound {
struct BSTEventSinkJunkItemFound_Event;  // BSTEventSink<JunkItemFound::Event>

// BSTArray<BSTEventSink<JunkItemFound::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkJunkItemFound_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkJunkItemFound_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkJunkItemFound_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_JunkItemFound

// @f4 0x140ee0630  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_LevelIncrease {
struct BSTEventSinkLevelIncrease_Event;  // BSTEventSink<LevelIncrease::Event>

// BSTArray<BSTEventSink<LevelIncrease::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLevelIncrease_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkLevelIncrease_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkLevelIncrease_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_LevelIncrease

// @f4 0x140ee0670  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_LocationMarkerArrayUpdate {
struct BSTEventSinkLocationMarkerArrayUpdate_Event;  // BSTEventSink<LocationMarkerArrayUpdate::Event>

// BSTArray<BSTEventSink<LocationMarkerArrayUpdate::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocationMarkerArrayUpdate_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkLocationMarkerArrayUpdate_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkLocationMarkerArrayUpdate_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_LocationMarkerArrayUpdate

// @f4 0x140ee06b0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_MineDisarmed {
struct BSTEventSinkMineDisarmed_Event;  // BSTEventSink<MineDisarmed::Event>

// BSTArray<BSTEventSink<MineDisarmed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkMineDisarmed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkMineDisarmed_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkMineDisarmed_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_MineDisarmed

// @f4 0x140ee06f0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_MysteriousStrangerVisits {
struct BSTEventSinkMysteriousStrangerVisits_Event;  // BSTEventSink<MysteriousStrangerVisits::Event>

// BSTArray<BSTEventSink<MysteriousStrangerVisits::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkMysteriousStrangerVisits_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkMysteriousStrangerVisits_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkMysteriousStrangerVisits_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_MysteriousStrangerVisits

// @f4 0x140ee0730  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_PlayerActiveEffectChanged {
struct BSTEventSinkPlayerActiveEffectChanged_Event;  // BSTEventSink<PlayerActiveEffectChanged::Event>

// BSTArray<BSTEventSink<PlayerActiveEffectChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerActiveEffectChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkPlayerActiveEffectChanged_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkPlayerActiveEffectChanged_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_PlayerActiveEffectChanged

// @f4 0x140ee0770  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_PlayerAddicted {
struct BSTEventSinkPlayerAddicted_Event;  // BSTEventSink<PlayerAddicted::Event>

// BSTArray<BSTEventSink<PlayerAddicted::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerAddicted_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkPlayerAddicted_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkPlayerAddicted_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_PlayerAddicted

// @f4 0x140ee07b0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_PlayerCharacterQuestEvent {
struct BSTEventSinkPlayerCharacterQuestEvent_Event;  // BSTEventSink<PlayerCharacterQuestEvent::Event>

// BSTArray<BSTEventSink<PlayerCharacterQuestEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerCharacterQuestEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkPlayerCharacterQuestEvent_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkPlayerCharacterQuestEvent_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_PlayerCharacterQuestEvent

// @f4 0x140ee07f0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_PlayerDifficultySettingChanged {
struct BSTEventSinkPlayerDifficultySettingChanged_Event;  // BSTEventSink<PlayerDifficultySettingChanged::Event>

// BSTArray<BSTEventSink<PlayerDifficultySettingChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerDifficultySettingChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkPlayerDifficultySettingChanged_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkPlayerDifficultySettingChanged_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_PlayerDifficultySettingChanged

// @f4 0x140ee0830  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_PlayerInDialogueChanged {
struct BSTEventSinkPlayerInDialogueChanged_Event;  // BSTEventSink<PlayerInDialogueChanged::Event>

// BSTArray<BSTEventSink<PlayerInDialogueChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerInDialogueChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkPlayerInDialogueChanged_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkPlayerInDialogueChanged_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_PlayerInDialogueChanged

// @f4 0x140ee0870  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_PlayerLifeStateChanged {
struct BSTEventSinkPlayerLifeStateChanged_Event;  // BSTEventSink<PlayerLifeStateChanged::Event>

// BSTArray<BSTEventSink<PlayerLifeStateChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerLifeStateChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkPlayerLifeStateChanged_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkPlayerLifeStateChanged_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_PlayerLifeStateChanged

// @f4 0x140ee08b0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_PoisonedWeapon {
struct BSTEventSinkPoisonedWeapon_Event;  // BSTEventSink<PoisonedWeapon::Event>

// BSTArray<BSTEventSink<PoisonedWeapon::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPoisonedWeapon_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkPoisonedWeapon_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkPoisonedWeapon_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_PoisonedWeapon

// @f4 0x140ee08f0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_RelationshipChange {
struct BSTEventSinkRelationshipChange_Event;  // BSTEventSink<RelationshipChange::Event>

// BSTArray<BSTEventSink<RelationshipChange::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkRelationshipChange_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkRelationshipChange_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkRelationshipChange_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_RelationshipChange

// @f4 0x140ee0930  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_RicochetHit {
struct BSTEventSinkRicochetHit_Event;  // BSTEventSink<RicochetHit::Event>

// BSTArray<BSTEventSink<RicochetHit::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkRicochetHit_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkRicochetHit_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkRicochetHit_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_RicochetHit

// @f4 0x140ee0970  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_SandmanKill {
struct BSTEventSinkSandmanKill_Event;  // BSTEventSink<SandmanKill::Event>

// BSTArray<BSTEventSink<SandmanKill::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkSandmanKill_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkSandmanKill_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkSandmanKill_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_SandmanKill

// @f4 0x140ee09b0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_SpeechChallengeSucceeded {
struct BSTEventSinkSpeechChallengeSucceeded_Event;  // BSTEventSink<SpeechChallengeSucceeded::Event>

// BSTArray<BSTEventSink<SpeechChallengeSucceeded::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkSpeechChallengeSucceeded_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkSpeechChallengeSucceeded_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkSpeechChallengeSucceeded_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_SpeechChallengeSucceeded

// @f4 0x140ee09f0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_TerminalHacked {
struct BSTEventSinkTerminalHacked_Event;  // BSTEventSink<TerminalHacked::Event>

// BSTArray<BSTEventSink<TerminalHacked::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkTerminalHacked_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkTerminalHacked_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkTerminalHacked_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_TerminalHacked

// @f4 0x140ee0a30  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_TravelMarkerStateChange {
struct BSTEventSinkTravelMarkerStateChange_Event;  // BSTEventSink<TravelMarkerStateChange::Event>

// BSTArray<BSTEventSink<TravelMarkerStateChange::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkTravelMarkerStateChange_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkTravelMarkerStateChange_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkTravelMarkerStateChange_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_TravelMarkerStateChange

// @f4 0x140ee0a70  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_WeaponAttack {
struct BSTEventSinkWeaponAttack_Event;  // BSTEventSink<WeaponAttack::Event>

// BSTArray<BSTEventSink<WeaponAttack::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkWeaponAttack_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkWeaponAttack_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkWeaponAttack_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_WeaponAttack

// @f4 0x140ee0ab0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTEventSource_BSMovementDataChangedEvent {
struct BSTEventSourceBSMovementDataChangedEvent;  // BSTEventSource<BSMovementDataChangedEvent>
class ScrapHeap;

// BSTArray<BSTEventSource<BSMovementDataChangedEvent>*, BSScrapArrayAllocator>
struct BSTEventSourceBSMovementDataChangedEventPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSourceBSMovementDataChangedEventPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSourceBSMovementDataChangedEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTEventSource_BSMovementDataChangedEvent

// @f4 0x140ee0af0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTEventSource_BSTransformDeltaEvent_BSScrapArrayAllocator {
struct BSTEventSourceBSTransformDeltaEvent;  // BSTEventSource<BSTransformDeltaEvent>
class ScrapHeap;

// BSTArray<BSTEventSource<BSTransformDeltaEvent>*, BSScrapArrayAllocator>
struct BSTEventSourceBSTransformDeltaEventPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSourceBSTransformDeltaEventPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSourceBSTransformDeltaEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTEventSource_BSTransformDeltaEvent_BSScrapArrayAllocator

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
namespace ns_BSTArray_BSTTuple_int_int_BSTArrayHeapAllocator_AddUninitialized {
struct BSTTupleIntInt;  // BSTTuple<int,int>

// BSTArray<BSTTuple<int,int>, BSTArrayHeapAllocator>
struct BSTTupleIntIntArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleIntIntArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTTuple<int,int>) */);
}
}   // namespace ns_BSTArray_BSTTuple_int_int_BSTArrayHeapAllocator_AddUninitialized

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
namespace ns_BSTScatterTableHeapAllocator_Allocate_SayOnceTimeStampStruct {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_SayOnceTimeStampStruct(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_SayOnceTimeStampStruct

// @f4 0x140ee0d00  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_QuestTargetArray {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_QuestTargetArray(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_QuestTargetArray

// @f4 0x140ee0d50  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_CrimeGoldStruct {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_CrimeGoldStruct(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 32;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_CrimeGoldStruct

// @f4 0x140ee0da0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_FriendshipFactionsStruct {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_FriendshipFactionsStruct(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_FriendshipFactionsStruct

// @f4 0x140ee0df0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_StolenItemValueStruct {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_StolenItemValueStruct(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_StolenItemValueStruct

// @f4 0x140ee0e40  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_VatsEffectTarget {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_VatsEffectTarget(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_VatsEffectTarget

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
namespace ns_BSTArray_BSTEventSink_BGSActorCellEvent_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkBGSActorCellEvent;  // BSTEventSink<BGSActorCellEvent>

// BSTArray<BSTEventSink<BGSActorCellEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSActorCellEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBGSActorCellEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_BGSActorCellEvent_BSTArrayHeapAllocator_Clear

// @f4 0x140ee1270  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_BGSActorDeathEvent_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkBGSActorDeathEvent;  // BSTEventSink<BGSActorDeathEvent>

// BSTArray<BSTEventSink<BGSActorDeathEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSActorDeathEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBGSActorDeathEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_BGSActorDeathEvent_BSTArrayHeapAllocator_Clear

// @f4 0x140ee12a0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BobbleheadCollected {
struct BSTEventSinkBobbleheadCollected_Event;  // BSTEventSink<BobbleheadCollected::Event>

// BSTArray<BSTEventSink<BobbleheadCollected::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBobbleheadCollected_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBobbleheadCollected_EventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BobbleheadCollected

// @f4 0x140ee12d0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_Bounty_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkBounty_Event;  // BSTEventSink<Bounty::Event>

// BSTArray<BSTEventSink<Bounty::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBounty_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBounty_EventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_Bounty_Event_BSTArrayHeapAllocator_Clear

// @f4 0x140ee1300  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_ChestLooted_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkChestLooted_Event;  // BSTEventSink<ChestLooted::Event>

// BSTArray<BSTEventSink<ChestLooted::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkChestLooted_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkChestLooted_EventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_ChestLooted_Event_BSTArrayHeapAllocator_Clear

// @f4 0x140ee1330  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_CorpseEaten_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkCorpseEaten_Event;  // BSTEventSink<CorpseEaten::Event>

// BSTArray<BSTEventSink<CorpseEaten::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkCorpseEaten_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkCorpseEaten_EventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_CorpseEaten_Event_BSTArrayHeapAllocator_Clear

// @f4 0x140ee1360  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_CriticalHitEvent_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkCriticalHitEvent_Event;  // BSTEventSink<CriticalHitEvent::Event>

// BSTArray<BSTEventSink<CriticalHitEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkCriticalHitEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkCriticalHitEvent_EventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_CriticalHitEvent_Event_BSTArrayHeapAllocator_Clear

// @f4 0x140ee1390  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_CustomMarkerUpdate {
struct BSTEventSinkCustomMarkerUpdate_Event;  // BSTEventSink<CustomMarkerUpdate::Event>

// BSTArray<BSTEventSink<CustomMarkerUpdate::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkCustomMarkerUpdate_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkCustomMarkerUpdate_EventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_CustomMarkerUpdate

// @f4 0x140ee13c0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_DaysJailed_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkDaysJailed_Event;  // BSTEventSink<DaysJailed::Event>

// BSTArray<BSTEventSink<DaysJailed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDaysJailed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkDaysJailed_EventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_DaysJailed_Event_BSTArrayHeapAllocator_Clear

// @f4 0x140ee13f0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_FatmanDeaths_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkFatmanDeaths_Event;  // BSTEventSink<FatmanDeaths::Event>

// BSTArray<BSTEventSink<FatmanDeaths::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFatmanDeaths_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkFatmanDeaths_EventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_FatmanDeaths_Event_BSTArrayHeapAllocator_Clear

// @f4 0x140ee1420  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_FinePaid_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkFinePaid_Event;  // BSTEventSink<FinePaid::Event>

// BSTArray<BSTEventSink<FinePaid::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFinePaid_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkFinePaid_EventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_FinePaid_Event_BSTArrayHeapAllocator_Clear

// @f4 0x140ee1450  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_FirstThirdPersonSwitch {
struct BSTEventSinkFirstThirdPersonSwitch_Event;  // BSTEventSink<FirstThirdPersonSwitch::Event>

// BSTArray<BSTEventSink<FirstThirdPersonSwitch::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFirstThirdPersonSwitch_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkFirstThirdPersonSwitch_EventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_FirstThirdPersonSwitch

// @f4 0x140ee1480  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_FusionCoreConsumed {
struct BSTEventSinkFusionCoreConsumed_Event;  // BSTEventSink<FusionCoreConsumed::Event>

// BSTArray<BSTEventSink<FusionCoreConsumed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFusionCoreConsumed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkFusionCoreConsumed_EventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_FusionCoreConsumed

// @f4 0x140ee14b0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_FusionCoreEjected {
struct BSTEventSinkFusionCoreEjected_Event;  // BSTEventSink<FusionCoreEjected::Event>

// BSTArray<BSTEventSink<FusionCoreEjected::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFusionCoreEjected_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkFusionCoreEjected_EventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_FusionCoreEjected

// @f4 0x140ee14e0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_HolotapeStateChanged {
struct BSTEventSinkHolotapeStateChanged_Event;  // BSTEventSink<HolotapeStateChanged::Event>

// BSTArray<BSTEventSink<HolotapeStateChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkHolotapeStateChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkHolotapeStateChanged_EventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_HolotapeStateChanged

// @f4 0x140ee1510  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_InvestmentMade_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkInvestmentMade_Event;  // BSTEventSink<InvestmentMade::Event>

// BSTArray<BSTEventSink<InvestmentMade::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkInvestmentMade_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkInvestmentMade_EventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_InvestmentMade_Event_BSTArrayHeapAllocator_Clear

// @f4 0x140ee1540  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_ItemCrafted_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkItemCrafted_Event;  // BSTEventSink<ItemCrafted::Event>

// BSTArray<BSTEventSink<ItemCrafted::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkItemCrafted_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkItemCrafted_EventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_ItemCrafted_Event_BSTArrayHeapAllocator_Clear

// @f4 0x140ee1570  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_ItemPickpocketed_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkItemPickpocketed_Event;  // BSTEventSink<ItemPickpocketed::Event>

// BSTArray<BSTEventSink<ItemPickpocketed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkItemPickpocketed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkItemPickpocketed_EventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_ItemPickpocketed_Event_BSTArrayHeapAllocator_Clear

// @f4 0x140ee15a0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_ItemSteal_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkItemSteal_Event;  // BSTEventSink<ItemSteal::Event>

// BSTArray<BSTEventSink<ItemSteal::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkItemSteal_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkItemSteal_EventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_ItemSteal_Event_BSTArrayHeapAllocator_Clear

// @f4 0x140ee15d0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_JailEscape_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkJailEscape_Event;  // BSTEventSink<JailEscape::Event>

// BSTArray<BSTEventSink<JailEscape::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkJailEscape_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkJailEscape_EventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_JailEscape_Event_BSTArrayHeapAllocator_Clear

// @f4 0x140ee1600  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_Jailing_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkJailing_Event;  // BSTEventSink<Jailing::Event>

// BSTArray<BSTEventSink<Jailing::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkJailing_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkJailing_EventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_Jailing_Event_BSTArrayHeapAllocator_Clear

// @f4 0x140ee1630  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_JunkItemFound_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkJunkItemFound_Event;  // BSTEventSink<JunkItemFound::Event>

// BSTArray<BSTEventSink<JunkItemFound::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkJunkItemFound_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkJunkItemFound_EventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_JunkItemFound_Event_BSTArrayHeapAllocator_Clear

// @f4 0x140ee1660  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_LevelIncrease_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkLevelIncrease_Event;  // BSTEventSink<LevelIncrease::Event>

// BSTArray<BSTEventSink<LevelIncrease::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLevelIncrease_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkLevelIncrease_EventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_LevelIncrease_Event_BSTArrayHeapAllocator_Clear

// @f4 0x140ee1690  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_LocationMarkerArrayUpdate {
struct BSTEventSinkLocationMarkerArrayUpdate_Event;  // BSTEventSink<LocationMarkerArrayUpdate::Event>

// BSTArray<BSTEventSink<LocationMarkerArrayUpdate::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocationMarkerArrayUpdate_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkLocationMarkerArrayUpdate_EventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_LocationMarkerArrayUpdate

// @f4 0x140ee16c0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_MineDisarmed_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkMineDisarmed_Event;  // BSTEventSink<MineDisarmed::Event>

// BSTArray<BSTEventSink<MineDisarmed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkMineDisarmed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkMineDisarmed_EventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_MineDisarmed_Event_BSTArrayHeapAllocator_Clear

// @f4 0x140ee16f0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_MysteriousStrangerVisits {
struct BSTEventSinkMysteriousStrangerVisits_Event;  // BSTEventSink<MysteriousStrangerVisits::Event>

// BSTArray<BSTEventSink<MysteriousStrangerVisits::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkMysteriousStrangerVisits_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkMysteriousStrangerVisits_EventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_MysteriousStrangerVisits

// @f4 0x140ee1720  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_PlayerActiveEffectChanged {
struct BSTEventSinkPlayerActiveEffectChanged_Event;  // BSTEventSink<PlayerActiveEffectChanged::Event>

// BSTArray<BSTEventSink<PlayerActiveEffectChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerActiveEffectChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkPlayerActiveEffectChanged_EventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_PlayerActiveEffectChanged

// @f4 0x140ee1750  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_PlayerAddicted_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkPlayerAddicted_Event;  // BSTEventSink<PlayerAddicted::Event>

// BSTArray<BSTEventSink<PlayerAddicted::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerAddicted_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkPlayerAddicted_EventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_PlayerAddicted_Event_BSTArrayHeapAllocator_Clear

// @f4 0x140ee1780  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_PlayerCharacterQuestEvent {
struct BSTEventSinkPlayerCharacterQuestEvent_Event;  // BSTEventSink<PlayerCharacterQuestEvent::Event>

// BSTArray<BSTEventSink<PlayerCharacterQuestEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerCharacterQuestEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkPlayerCharacterQuestEvent_EventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_PlayerCharacterQuestEvent

// @f4 0x140ee17b0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_PlayerDifficultySettingChanged {
struct BSTEventSinkPlayerDifficultySettingChanged_Event;  // BSTEventSink<PlayerDifficultySettingChanged::Event>

// BSTArray<BSTEventSink<PlayerDifficultySettingChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerDifficultySettingChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkPlayerDifficultySettingChanged_EventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_PlayerDifficultySettingChanged

// @f4 0x140ee17e0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_PlayerInDialogueChanged {
struct BSTEventSinkPlayerInDialogueChanged_Event;  // BSTEventSink<PlayerInDialogueChanged::Event>

// BSTArray<BSTEventSink<PlayerInDialogueChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerInDialogueChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkPlayerInDialogueChanged_EventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_PlayerInDialogueChanged

// @f4 0x140ee1810  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_PlayerLifeStateChanged {
struct BSTEventSinkPlayerLifeStateChanged_Event;  // BSTEventSink<PlayerLifeStateChanged::Event>

// BSTArray<BSTEventSink<PlayerLifeStateChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerLifeStateChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkPlayerLifeStateChanged_EventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_PlayerLifeStateChanged

// @f4 0x140ee1840  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_PoisonedWeapon_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkPoisonedWeapon_Event;  // BSTEventSink<PoisonedWeapon::Event>

// BSTArray<BSTEventSink<PoisonedWeapon::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPoisonedWeapon_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkPoisonedWeapon_EventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_PoisonedWeapon_Event_BSTArrayHeapAllocator_Clear

// @f4 0x140ee1870  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_RelationshipChange {
struct BSTEventSinkRelationshipChange_Event;  // BSTEventSink<RelationshipChange::Event>

// BSTArray<BSTEventSink<RelationshipChange::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkRelationshipChange_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkRelationshipChange_EventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_RelationshipChange

// @f4 0x140ee18a0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_RicochetHit_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkRicochetHit_Event;  // BSTEventSink<RicochetHit::Event>

// BSTArray<BSTEventSink<RicochetHit::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkRicochetHit_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkRicochetHit_EventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_RicochetHit_Event_BSTArrayHeapAllocator_Clear

// @f4 0x140ee18d0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_SandmanKill_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkSandmanKill_Event;  // BSTEventSink<SandmanKill::Event>

// BSTArray<BSTEventSink<SandmanKill::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkSandmanKill_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkSandmanKill_EventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_SandmanKill_Event_BSTArrayHeapAllocator_Clear

// @f4 0x140ee1900  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_SpeechChallengeSucceeded {
struct BSTEventSinkSpeechChallengeSucceeded_Event;  // BSTEventSink<SpeechChallengeSucceeded::Event>

// BSTArray<BSTEventSink<SpeechChallengeSucceeded::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkSpeechChallengeSucceeded_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkSpeechChallengeSucceeded_EventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_SpeechChallengeSucceeded

// @f4 0x140ee1930  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_TerminalHacked_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkTerminalHacked_Event;  // BSTEventSink<TerminalHacked::Event>

// BSTArray<BSTEventSink<TerminalHacked::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkTerminalHacked_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkTerminalHacked_EventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_TerminalHacked_Event_BSTArrayHeapAllocator_Clear

// @f4 0x140ee1960  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_TravelMarkerStateChange {
struct BSTEventSinkTravelMarkerStateChange_Event;  // BSTEventSink<TravelMarkerStateChange::Event>

// BSTArray<BSTEventSink<TravelMarkerStateChange::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkTravelMarkerStateChange_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkTravelMarkerStateChange_EventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_TravelMarkerStateChange

// @f4 0x140ee1990  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_WeaponAttack_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkWeaponAttack_Event;  // BSTEventSink<WeaponAttack::Event>

// BSTArray<BSTEventSink<WeaponAttack::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkWeaponAttack_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkWeaponAttack_EventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_WeaponAttack_Event_BSTArrayHeapAllocator_Clear

// @f4 0x140ee19c0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_PositionPlayerEvent_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkPositionPlayerEvent;  // BSTEventSink<PositionPlayerEvent>

// BSTArray<BSTEventSink<PositionPlayerEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPositionPlayerEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkPositionPlayerEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_PositionPlayerEvent_BSTArrayHeapAllocator_Clear

// @f4 0x140ee19f0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTEventSource_BSMovementDataChangedEvent {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_BSMovementDataChangedEvent(bool enable);
};

void NiCamera::BSTArray_Clear_BSMovementDataChangedEvent(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTEventSource_BSMovementDataChangedEvent

// @f4 0x140ee1a20  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTEventSource_BSTransformDeltaEvent_BSScrapArrayAllocator {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_BSTransformDeltaEvent(bool enable);
};

void NiCamera::BSTArray_Clear_BSTransformDeltaEvent(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTEventSource_BSTransformDeltaEvent_BSScrapArrayAllocator

// @f4 0x140ee1a50  bscore/BSTArray.inl:1188
namespace ns_BSTArray_ImageSpaceModifierInstanceForm_BSTArrayHeapAllocator_Clear {
struct ImageSpaceModifierInstanceForm;  // ImageSpaceModifierInstanceForm

// BSTArray<ImageSpaceModifierInstanceForm*, BSTArrayHeapAllocator>
struct ImageSpaceModifierInstanceFormPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void ImageSpaceModifierInstanceFormPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_ImageSpaceModifierInstanceForm_BSTArrayHeapAllocator_Clear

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
namespace ns_BSTArray_TESImageSpaceModifier_BSTArrayHeapAllocator_Clear {
struct TESImageSpaceModifier;  // TESImageSpaceModifier

// BSTArray<TESImageSpaceModifier*, BSTArrayHeapAllocator>
struct TESImageSpaceModifierPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESImageSpaceModifierPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_TESImageSpaceModifier_BSTArrayHeapAllocator_Clear

// @f4 0x140ee1af0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTTuple_int_int_BSTArrayHeapAllocator_Clear {
struct BSTTupleIntInt;  // BSTTuple<int,int>

// BSTArray<BSTTuple<int,int>, BSTArrayHeapAllocator>
struct BSTTupleIntIntArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleIntIntArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTTuple_int_int_BSTArrayHeapAllocator_Clear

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
namespace ns_BSTArray_BSTTuple_NiPoint3_AITimeStamp_BSTArrayHeapAllocator_Clear {
struct BSTTupleNiPoint3AITimeStamp;  // BSTTuple<NiPoint3,AITimeStamp>

// BSTArray<BSTTuple<NiPoint3,AITimeStamp>, BSTArrayHeapAllocator>
struct BSTTupleNiPoint3AITimeStampArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleNiPoint3AITimeStampArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTTuple_NiPoint3_AITimeStamp_BSTArrayHeapAllocator_Clear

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
struct BSBezierCurve_Sample;  // BSBezierCurve::Sample

// BSTArray<BSBezierCurve::Sample, BSTArrayHeapAllocator>
struct BSBezierCurve_SampleArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSBezierCurve_SampleArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSBezierCurve_Sample_BSTArrayHeapAllocator_Clear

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
void BSTArray_ConstructDefaultItems_ImageSpaceModifierInstanceForm()
{
}

// @f4 0x140ee1fc0  bscore/BSTArray.inl:1313
// Does nothing (an empty override or callback).
void BSTArray_ConstructDefaultItems_TESImageSpaceModifier()
{
}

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
void BSTScatterTableKernel_ConstructEntry_SayOnceTimeStampStruct(uint64_t apEntry, uint64_t apNext, uint64_t aKey, uint64_t aValue)
{
    if (!(apEntry == 0)) {
        const uint32_t value1 = *reinterpret_cast<const uint32_t*>(aKey);
        *reinterpret_cast<uint32_t*>(apEntry) = value1;
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(aValue);
        *reinterpret_cast<uint64_t*>(apEntry + 0x10) = apNext;
        *reinterpret_cast<uint64_t*>(apEntry + 0x4) = value3;
    }
}

// @f4 0x140ee2050  bscore/BSTScatterTable.h:209
void BSTScatterTableKernel_ConstructEntry_TESQuest(void* apEntry, void* apNext, void* aKey, void* aValue)
{
    if (apEntry != nullptr)
    {
        void* ptr = *(void**)aKey;
        *(void**)apEntry = ptr;

        void* ptr1 = *(void**)aValue;
        *(void**)((uint8_t*)apEntry + 8) = ptr1;
        *(void**)((uint8_t*)apEntry + 0x10) = apNext;
    }
}

// @f4 0x140ee2070  bscore/BSTScatterTable.h:209
void BSTScatterTableKernel_ConstructEntry_CrimeGoldStruct(uint64_t *apEntry,uint64_t apNext,uint64_t *aKey,uint32_t *aValue)

{

  if (apEntry != (uint64_t *)0x0) {

    *apEntry = *aKey;

    *(uint32_t *)(apEntry + 1) = *aValue;

    *(uint32_t *)((int64_t)apEntry + 0xc) = aValue[1];

    *(uint32_t *)(apEntry + 2) = aValue[2];

    *(uint32_t *)((int64_t)apEntry + 0x14) = aValue[3];

    apEntry[3] = apNext;

  }

  return;

}

// @f4 0x140ee20a0  bscore/BSTScatterTable.h:209
struct FriendshipFactionsStruct
{
    uint16_t iFriendCountArray[4];
};

struct DestinationData
{
    uint64_t Key;
    uint16_t Value[4];
    uint64_t pNext;
};

void BSTScatterTableKernel_ConstructEntry_FriendshipFactionsStruct(DestinationData* apEntry, uint64_t apNext, const uint64_t* aKey, const FriendshipFactionsStruct* aValue)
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
namespace ns_BSTScatterTableHeapAllocator_Deallocate_SayOnceTimeStampStruct {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_SayOnceTimeStampStruct(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_SayOnceTimeStampStruct

// @f4 0x140ee21c0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_QuestTargetArray {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_QuestTargetArray(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_QuestTargetArray

// @f4 0x140ee2200  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_CrimeGoldStruct {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_CrimeGoldStruct(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_CrimeGoldStruct

// @f4 0x140ee2240  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_FriendshipFactionsStruct {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_FriendshipFactionsStruct(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_FriendshipFactionsStruct

// @f4 0x140ee2280  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_StolenItemValueStruct {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_StolenItemValueStruct(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_StolenItemValueStruct

// @f4 0x140ee22c0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_VatsEffectTarget {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_VatsEffectTarget(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_VatsEffectTarget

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
void BSTArray_DestructItems_BobbleheadCollected()
{
}

// @f4 0x140ee2430  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_BSTEventSink_Bounty_Event_BSTArrayHeapAllocator_DestructItems()
{
}

// @f4 0x140ee2440  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_ChestLooted()
{
}

// @f4 0x140ee2450  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_CorpseEaten()
{
}

// @f4 0x140ee2460  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_CriticalHitEvent()
{
}

// @f4 0x140ee2470  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_CustomMarkerUpdate()
{
}

// @f4 0x140ee2480  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_DaysJailed()
{
}

// @f4 0x140ee2490  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_FatmanDeaths()
{
}

// @f4 0x140ee24a0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_BSTEventSink_FinePaid_Event_BSTArrayHeapAllocator_DestructItems()
{
}

// @f4 0x140ee24b0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_FirstThirdPersonSwitch()
{
}

// @f4 0x140ee24c0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_FusionCoreConsumed()
{
}

// @f4 0x140ee24d0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_FusionCoreEjected()
{
}

// @f4 0x140ee24e0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_HolotapeStateChanged()
{
}

// @f4 0x140ee24f0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_InvestmentMade()
{
}

// @f4 0x140ee2500  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_ItemCrafted()
{
}

// @f4 0x140ee2510  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_ItemPickpocketed()
{
}

// @f4 0x140ee2520  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_ItemSteal()
{
}

// @f4 0x140ee2530  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_JailEscape()
{
}

// @f4 0x140ee2540  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_BSTEventSink_Jailing_Event_BSTArrayHeapAllocator_DestructItems()
{
}

// @f4 0x140ee2550  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_JunkItemFound()
{
}

// @f4 0x140ee2560  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_LevelIncrease()
{
}

// @f4 0x140ee2570  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_LocationMarkerArrayUpdate()
{
}

// @f4 0x140ee2580  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_MineDisarmed()
{
}

// @f4 0x140ee2590  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_MysteriousStrangerVisits()
{
}

// @f4 0x140ee25a0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_PlayerActiveEffectChanged()
{
}

// @f4 0x140ee25b0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_PlayerAddicted()
{
}

// @f4 0x140ee25c0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_PlayerCharacterQuestEvent()
{
}

// @f4 0x140ee25d0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_PlayerDifficultySettingChanged()
{
}

// @f4 0x140ee25e0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_PlayerInDialogueChanged()
{
}

// @f4 0x140ee25f0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_PlayerLifeStateChanged()
{
}

// @f4 0x140ee2600  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_PoisonedWeapon()
{
}

// @f4 0x140ee2610  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_RelationshipChange()
{
}

// @f4 0x140ee2620  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_RicochetHit()
{
}

// @f4 0x140ee2630  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_SandmanKill()
{
}

// @f4 0x140ee2640  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_SpeechChallengeSucceeded()
{
}

// @f4 0x140ee2650  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_TerminalHacked()
{
}

// @f4 0x140ee2660  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_TravelMarkerStateChange()
{
}

// @f4 0x140ee2670  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_WeaponAttack()
{
}

// @f4 0x140ee2680  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_BSMovementDataChangedEvent()
{
}

// @f4 0x140ee2690  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_BSTransformDeltaEvent()
{
}

// @f4 0x140ee26a0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_ImageSpaceModifierInstanceForm()
{
}

// @f4 0x140ee26b0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_MagicItem_BSTSmallArrayHeapAllocator_32_DestructItems()
{
}

// @f4 0x140ee26c0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_TESImageSpaceModifier_BSTArrayHeapAllocator_DestructItems()
{
}

// @f4 0x140ee26d0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_BSTTuple_int_int_BSTArrayHeapAllocator_DestructItems()
{
}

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

// An hkArray of hkRefPtr<T>: only its data pointer is used here.  src: reasoned
struct hkRefPtrArray {
    hkReferencedObject** pBuffer;
};

// src: reasoned name (drops the references of count pointers from start and clears them)
void ClearReferences(hkRefPtrArray* array, unsigned int aiStartIndex, unsigned int aiCount)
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
namespace ns_BSTScatterTableBase_EndImpl_PlayerCharacter {
struct TargetObject {
    uint32_t unk_field_1;
    uint32_t field_0x04;
    uint64_t unk_field_2;
    void* field_0x10;
    uint64_t unk_field_3;
    void* field_0x20;
};

extern "C" void* BSTScatterTableBase_EndImpl_PlayerCharacter(TargetObject* this_ptr, void** out_ptr_pair) {
    void* base_ptr = this_ptr->field_0x20;

    if (base_ptr != nullptr) {
        uint32_t index = this_ptr->field_0x04;


        void* calculated_ptr = (void*)((uint8_t*)base_ptr + (uintptr_t)index * 24);

        out_ptr_pair[0] = calculated_ptr;
        out_ptr_pair[1] = calculated_ptr;
        return out_ptr_pair;
    }

    out_ptr_pair[0] = nullptr;
    out_ptr_pair[1] = nullptr;
    return out_ptr_pair;
}
}   // namespace ns_BSTScatterTableBase_EndImpl_PlayerCharacter

// @f4 0x140ee28a0  bscore/BSTScatterTable.h:1340
namespace ns_BSTScatterTableBase_EndImpl_PlayerCharacter_2 {
struct TargetObject {
    uint32_t unk_field_1;
    uint32_t field_0x04;
    uint64_t unk_field_2;
    void* field_0x10;
    uint64_t unk_field_3;
    void* field_0x20;
};

extern "C" void* BSTScatterTableBase_EndImpl_PlayerCharacter_2(TargetObject* this_ptr, void** out_ptr_pair) {
    void* base_ptr = this_ptr->field_0x20;

    if (base_ptr != nullptr) {
        uint32_t index = this_ptr->field_0x04;


        void* calculated_ptr = (void*)((uint8_t*)base_ptr + (uintptr_t)index * 24);

        out_ptr_pair[0] = calculated_ptr;
        out_ptr_pair[1] = calculated_ptr;
        return out_ptr_pair;
    }

    out_ptr_pair[0] = nullptr;
    out_ptr_pair[1] = nullptr;
    return out_ptr_pair;
}
}   // namespace ns_BSTScatterTableBase_EndImpl_PlayerCharacter_2

// @f4 0x140ee28d0  bscore/BSTScatterTable.h:1354
namespace ns_BSTScatterTableBase_EndImpl_TESQuest {
struct TargetObject {
    uint32_t unk_field_1;
    uint32_t field_0x04;
    uint64_t unk_field_2;
    void* field_0x10;
    uint64_t unk_field_3;
    void* field_0x20;
};

extern "C" void* BSTScatterTableBase_EndImpl_TESQuest(TargetObject* this_ptr, void** out_ptr_pair) {
    void* base_ptr = this_ptr->field_0x20;

    if (base_ptr != nullptr) {
        uint32_t index = this_ptr->field_0x04;


        void* calculated_ptr = (void*)((uint8_t*)base_ptr + (uintptr_t)index * 24);

        out_ptr_pair[0] = calculated_ptr;
        out_ptr_pair[1] = calculated_ptr;
        return out_ptr_pair;
    }

    out_ptr_pair[0] = nullptr;
    out_ptr_pair[1] = nullptr;
    return out_ptr_pair;
}
}   // namespace ns_BSTScatterTableBase_EndImpl_TESQuest

// @f4 0x140ee2900  bscore/BSTScatterTable.h:1340
namespace ns_BSTScatterTableBase_EndImpl_CrimeGoldStruct {
struct Entry {
    char data[0x20];
};
struct BSTScatterTableBase_ConstIterator {
    Entry* pCurr;
    Entry* pEnd;
};
struct BSTScatterTableBase {
    char pad00[4];
    uint32_t uiSize;             // 04
    char pad08[0x18];
    Entry* pTable;   // 20
};

// The empty range at the end of the entries (both null when there are none).
BSTScatterTableBase_ConstIterator* BSTScatterTableBase_EndImpl_CrimeGoldStruct(BSTScatterTableBase* object, BSTScatterTableBase_ConstIterator* range)
{
    Entry* entries = object->pTable;
    if (entries) {
        Entry* end = entries + object->uiSize;
        range->pCurr = end;
        range->pEnd = end;
        return range;
    }
    range->pCurr = 0;
    range->pEnd = 0;
    return range;
}
}   // namespace ns_BSTScatterTableBase_EndImpl_CrimeGoldStruct

// @f4 0x140ee2930  bscore/BSTScatterTable.h:1340
namespace ns_BSTScatterTableBase_EndImpl_FriendshipFactionsStruct {
struct TargetObject {
    uint32_t unk_field_1;
    uint32_t field_0x04;
    uint64_t unk_field_2;
    void* field_0x10;
    uint64_t unk_field_3;
    void* field_0x20;
};

extern "C" void* BSTScatterTableBase_EndImpl_FriendshipFactionsStruct(TargetObject* this_ptr, void** out_ptr_pair) {
    void* base_ptr = this_ptr->field_0x20;

    if (base_ptr != nullptr) {
        uint32_t index = this_ptr->field_0x04;


        void* calculated_ptr = (void*)((uint8_t*)base_ptr + (uintptr_t)index * 24);

        out_ptr_pair[0] = calculated_ptr;
        out_ptr_pair[1] = calculated_ptr;
        return out_ptr_pair;
    }

    out_ptr_pair[0] = nullptr;
    out_ptr_pair[1] = nullptr;
    return out_ptr_pair;
}
}   // namespace ns_BSTScatterTableBase_EndImpl_FriendshipFactionsStruct

// @f4 0x140ee2960  bscore/BSTScatterTable.h:1340
namespace ns_BSTScatterTableBase_EndImpl_StolenItemValueStruct {
struct TargetObject {
    uint32_t unk_field_1;
    uint32_t field_0x04;
    uint64_t unk_field_2;
    void* field_0x10;
    uint64_t unk_field_3;
    void* field_0x20;
};

extern "C" void* BSTScatterTableBase_EndImpl_StolenItemValueStruct(TargetObject* this_ptr, void** out_ptr_pair) {
    void* base_ptr = this_ptr->field_0x20;

    if (base_ptr != nullptr) {
        uint32_t index = this_ptr->field_0x04;


        void* calculated_ptr = (void*)((uint8_t*)base_ptr + (uintptr_t)index * 24);

        out_ptr_pair[0] = calculated_ptr;
        out_ptr_pair[1] = calculated_ptr;
        return out_ptr_pair;
    }

    out_ptr_pair[0] = nullptr;
    out_ptr_pair[1] = nullptr;
    return out_ptr_pair;
}
}   // namespace ns_BSTScatterTableBase_EndImpl_StolenItemValueStruct

// @f4 0x140ee2990  bscore/BSTScatterTable.h:1340
namespace ns_BSTScatterTableBase_EndImpl_TESObjectREFR_VatsEffectTarget {
struct TargetObject {
    uint32_t unk_field_1;
    uint32_t field_0x04;
    uint64_t unk_field_2;
    void* field_0x10;
    uint64_t unk_field_3;
    void* field_0x20;
};

extern "C" void* BSTScatterTableBase_EndImpl_TESObjectREFR_VatsEffectTarget(TargetObject* this_ptr, void** out_ptr_pair) {
    void* base_ptr = this_ptr->field_0x20;

    if (base_ptr != nullptr) {
        uint32_t index = this_ptr->field_0x04;


        void* calculated_ptr = (void*)((uint8_t*)base_ptr + (uintptr_t)index * 24);

        out_ptr_pair[0] = calculated_ptr;
        out_ptr_pair[1] = calculated_ptr;
        return out_ptr_pair;
    }

    out_ptr_pair[0] = nullptr;
    out_ptr_pair[1] = nullptr;
    return out_ptr_pair;
}
}   // namespace ns_BSTScatterTableBase_EndImpl_TESObjectREFR_VatsEffectTarget

// @f4 0x140ee29c0  bscore/BSTScatterTable.h:1340
struct Arr { uint8_t unknown0[4]; uint32_t uiSize; uint8_t unknown8[0x18]; void* pTable; };
struct Out { void* pCurr; void* pEnd; };
// Resolves the indexed 24-byte record into both out slots (null when no data).
Out* BSTScatterTableBase_EndImpl_VatsEffectTarget_BSTScatterTableScrapAllocator(Arr* arr, Out* out)
{
    void* data = arr->pTable;
    if (data) {
        void* p = (char*)data + (size_t)arr->uiSize * 24;
        out->pCurr = p;
        out->pEnd = p;
    } else {
        out->pCurr = 0;
        out->pEnd = 0;
    }
    return out;
}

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
namespace ns_BSTHashMapBase_GetAt_TESQuest {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_QuestTargetArray(void*);

void BSTHashMapBase_GetAt_TESQuest(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_QuestTargetArray(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_GetAt_TESQuest

// @f4 0x140ee2a30  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_CrimeGoldStruct {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_CrimeGoldStruct(void*);

void BSTHashMapBase_GetAt_CrimeGoldStruct(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_CrimeGoldStruct(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_GetAt_CrimeGoldStruct

// @f4 0x140ee2a40  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_FriendshipFactionsStruct {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_FriendshipFactionsStruct(void*);

void BSTHashMapBase_GetAt_FriendshipFactionsStruct(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_FriendshipFactionsStruct(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_GetAt_FriendshipFactionsStruct

// @f4 0x140ee2a50  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_StolenItemValueStruct {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_StolenItemValueStruct(void*);

void BSTHashMapBase_GetAt_StolenItemValueStruct(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_StolenItemValueStruct(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_GetAt_StolenItemValueStruct

// @f4 0x140ee2a60  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_SayOnceTimeStampStruct_BSTScatterTableHeapAllocator {
struct BSTScatterTableEntry_unsigned_int_SayOnceTimeStampStruct {
    uint32_t Key;
    uint32_t pad04;
    uint64_t value;
    BSTScatterTableEntry_unsigned_int_SayOnceTimeStampStruct* pNext;
};

struct BSTScatterTableKernel {
    uint32_t unk00;
    uint32_t uiSize;
    uint64_t m_next;
    BSTScatterTableEntry_unsigned_int_SayOnceTimeStampStruct* pTerminator;

    BSTScatterTableEntry_unsigned_int_SayOnceTimeStampStruct* BSTScatterTableKernel_GetAt_SayOnceTimeStampStruct_BSTScatterTableHeapAllocator(BSTScatterTableEntry_unsigned_int_SayOnceTimeStampStruct* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

BSTScatterTableEntry_unsigned_int_SayOnceTimeStampStruct* BSTScatterTableKernel::BSTScatterTableKernel_GetAt_SayOnceTimeStampStruct_BSTScatterTableHeapAllocator(BSTScatterTableEntry_unsigned_int_SayOnceTimeStampStruct* apTable, uint32_t aHashValue, const uint32_t& aKey) const {
    BSTScatterTableEntry_unsigned_int_SayOnceTimeStampStruct* presult = 0;
    if (apTable) {
        BSTScatterTableEntry_unsigned_int_SayOnceTimeStampStruct* pentry = &apTable[aHashValue & (uiSize - 1)];
        if (pentry && pentry->pNext) {
            uint32_t k = aKey;
            do {
                if (pentry->Key == k) {
                    presult = pentry;
                    break;
                }
                pentry = pentry->pNext;
            } while (pentry && pentry != pTerminator);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_SayOnceTimeStampStruct_BSTScatterTableHeapAllocator

// @f4 0x140ee2ac0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESQuest_QuestTargetArray_PlayerCharacter_2 {
// src: reasoned name unknown; kept as the placeholder.

struct BSTScatterTableEntry_TESQuest_ptr_QuestTargetArray_ptr
{
    uint64_t Key;              // 00
    uint64_t Value;            // 08
    BSTScatterTableEntry_TESQuest_ptr_QuestTargetArray_ptr* pNext;      // 10
};

struct BSTScatterTableKernel
{
    uint32_t unk00;            // 00
    uint32_t uiSize;         // 04
    uint64_t unk08;            // 08
    BSTScatterTableEntry_TESQuest_ptr_QuestTargetArray_ptr* pTerminator;  // 10

    BSTScatterTableEntry_TESQuest_ptr_QuestTargetArray_ptr* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESQuest_QuestTargetArray_PlayerCharacter_2(BSTScatterTableEntry_TESQuest_ptr_QuestTargetArray_ptr* entries, uint32_t hash, const uint64_t* key);
};

// Looks up the entry whose key equals *key in the bucket chain selected by hash.
BSTScatterTableEntry_TESQuest_ptr_QuestTargetArray_ptr* BSTScatterTableKernel::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESQuest_QuestTargetArray_PlayerCharacter_2(BSTScatterTableEntry_TESQuest_ptr_QuestTargetArray_ptr* apTable, uint32_t aHashValue, const uint64_t* aKey)
{
    BSTScatterTableEntry_TESQuest_ptr_QuestTargetArray_ptr* presult = nullptr;
    if (apTable) {
        BSTScatterTableEntry_TESQuest_ptr_QuestTargetArray_ptr* pentry = &apTable[aHashValue & (uiSize - 1)];
        if (pentry && pentry->pNext) {
            do {
                if (pentry->Key == *aKey) {
                    presult = pentry;
                    break;
                }
                pentry = pentry->pNext;
            } while (pentry && pentry != pTerminator);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESQuest_QuestTargetArray_PlayerCharacter_2

// @f4 0x140ee2b70  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_PlayerCharacter_3 {
struct BSTScatterTableKernel {
    uint32_t unk00;
    uint32_t uiSize;
    uint64_t m_next;
    TableEntry* pTerminator;

    TableEntry* BSTScatterTableKernel_GetAt_PlayerCharacter_3(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* BSTScatterTableKernel::BSTScatterTableKernel_GetAt_PlayerCharacter_3(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
    TableEntry* presult = 0;
    if (apTable) {
        TableEntry* pentry = &apTable[aHashValue & (uiSize - 1)];
        if (pentry && pentry->next) {
            uint64_t k = aKey;
            do {
                if (pentry->key == k) {
                    presult = pentry;
                    break;
                }
                pentry = pentry->next;
            } while (pentry && pentry != pTerminator);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_PlayerCharacter_3

// @f4 0x140ee2bd0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_PlayerCharacter_4 {
struct BSTScatterTableKernel {
    uint32_t unk00;
    uint32_t uiSize;
    uint64_t m_next;
    TableEntry* pTerminator;

    TableEntry* BSTScatterTableKernel_GetAt_PlayerCharacter_4(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* BSTScatterTableKernel::BSTScatterTableKernel_GetAt_PlayerCharacter_4(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
    TableEntry* presult = 0;
    if (apTable) {
        TableEntry* pentry = &apTable[aHashValue & (uiSize - 1)];
        if (pentry && pentry->next) {
            uint64_t k = aKey;
            do {
                if (pentry->key == k) {
                    presult = pentry;
                    break;
                }
                pentry = pentry->next;
            } while (pentry && pentry != pTerminator);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_PlayerCharacter_4

// @f4 0x140ee2c30  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSPointerHandle_VatsEffectTarget {
struct BSTScatterTableEntry {
    uint32_t Key;
    uint32_t pad04;
    uint64_t Value;
    BSTScatterTableEntry* pNext;
};

struct BSTScatterTableKernel {
    uint32_t unk00;
    uint32_t uiSize;
    uint64_t m_next;
    BSTScatterTableEntry* pTerminator;

    BSTScatterTableEntry* BSTScatterTableKernel_GetAt_BSPointerHandle_VatsEffectTarget(BSTScatterTableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

BSTScatterTableEntry* BSTScatterTableKernel::BSTScatterTableKernel_GetAt_BSPointerHandle_VatsEffectTarget(BSTScatterTableEntry* apTable, uint32_t aHashValue, const uint32_t& aKey) const {
    BSTScatterTableEntry* presult = 0;
    if (apTable) {
        BSTScatterTableEntry* pentry = &apTable[aHashValue & (uiSize - 1)];
        if (pentry && pentry->pNext) {
            uint32_t k = aKey;
            do {
                if (pentry->Key == k) {
                    presult = pentry;
                    break;
                }
                pentry = pentry->pNext;
            } while (pentry && pentry != pTerminator);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSPointerHandle_VatsEffectTarget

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
namespace ns_BSTScatterTableBase_GetAtImpl_QuestTargetArray {
void BSCRC32_GenerateCRC_uint64(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct BSTScatterTableEntry_TESQuest_ptr_QuestTargetArray_ptr {
    const void *Key;    // +0x00
    uint64_t Value;     // +0x08
    BSTScatterTableEntry_TESQuest_ptr_QuestTargetArray_ptr *pNext;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct BSTScatterTableBase {
    uint32_t unk000;      // +0x00
    uint32_t uiSize;        // +0x04
    uint32_t uiFree;      // +0x08
    uint32_t uiLastFree;      // +0x0c
    BSTScatterTableEntry_TESQuest_ptr_QuestTargetArray_ptr *pTerminator;       // +0x10
    uint64_t unk018;      // +0x18
    BSTScatterTableEntry_TESQuest_ptr_QuestTargetArray_ptr *pTable;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl_QuestTargetArray(BSTScatterTableBase *table, const void **aKey, uint64_t *aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);

    BSTScatterTableEntry_TESQuest_ptr_QuestTargetArray_ptr *found = 0;
    BSTScatterTableEntry_TESQuest_ptr_QuestTargetArray_ptr *buckets = table->pTable;
    if (buckets) {
        uint64_t index = (table->uiSize - 1) & (uint64_t)hash;
        BSTScatterTableEntry_TESQuest_ptr_QuestTargetArray_ptr *entry = &buckets[index];
        if (entry && entry->pNext) {
            do {
                if (entry->Key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->pNext;
                if (!entry)
                    break;
            } while (entry != table->pTerminator);
        }
    }

    bool result = found != 0;
    if (result)
        *aValue = found->Value;

    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_QuestTargetArray

// @f4 0x140ee2dd0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_CrimeGoldStruct {


struct BSTScatterTableEntry_TESFaction_ptr_CrimeGoldStruct {
  const TESFaction* Key;
  CrimeGoldStruct Value;
  BSTScatterTableEntry_TESFaction_ptr_CrimeGoldStruct* pNext;
};

struct BSTScatterTableBase {
  char gap0;
  uint32_t uiSize;
  uint32_t uiFree;
  uint32_t uiLastFree;
  BSTScatterTableEntry_TESFaction_ptr_CrimeGoldStruct* pTerminator;
  char gap18[8];
  BSTScatterTableEntry_TESFaction_ptr_CrimeGoldStruct* pTable;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t data, uint32_t seed);

bool BSTScatterTableBase_GetAtImpl_CrimeGoldStruct(BSTScatterTableBase* table, const TESFaction* const* aKey, CrimeGoldStruct* aValue)
{
  uint32_t hash;
  BSCRC32_GenerateCRC_uint64(&hash, (uint64_t)*aKey, 0);

  BSTScatterTableEntry_TESFaction_ptr_CrimeGoldStruct* pTable = table->pTable;
  BSTScatterTableEntry_TESFaction_ptr_CrimeGoldStruct* found = nullptr;
  if (pTable != nullptr)
  {
    BSTScatterTableEntry_TESFaction_ptr_CrimeGoldStruct* entry = &pTable[hash & (table->uiSize - 1)];
    if (entry != nullptr && entry->pNext != nullptr)
    {
      do
      {
        if (entry->Key == *aKey)
        {
          found = entry;
          break;
        }
        entry = entry->pNext;
      } while (entry != nullptr && entry != table->pTerminator);
    }
  }

  const bool result = found != nullptr;
  if (result)
    *aValue = found->Value;
  return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_CrimeGoldStruct

// @f4 0x140ee2e70  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_FriendshipFactionsStruct {
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

struct BSTScatterTableBase
{
    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    HashEntry* pTerminator;
    uint64_t unk18;
    HashEntry* pTable;
};

bool BSTScatterTableBase_GetAtImpl_FriendshipFactionsStruct(BSTScatterTableBase* map, const uint64_t* aKey, uint64_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    HashEntry* found = nullptr;
    if (map->pTable) {
        HashEntry* entry = &map->pTable[hash & (map->uiSize - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->pTerminator);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *aValue = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_FriendshipFactionsStruct

// @f4 0x140ee2f10  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_StolenItemValueStruct {
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

struct BSTScatterTableBase
{
    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    HashEntry* pTerminator;
    uint64_t unk18;
    HashEntry* pTable;
};

bool BSTScatterTableBase_GetAtImpl_StolenItemValueStruct(BSTScatterTableBase* map, const uint64_t* aKey, uint64_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    HashEntry* found = nullptr;
    if (map->pTable) {
        HashEntry* entry = &map->pTable[hash & (map->uiSize - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->pTerminator);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *aValue = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_StolenItemValueStruct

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

    result.x = result.x - start.x;
    result.y = result.y - start.y;

    NiPoint2 scaled = result;
    scaled.x = scaled.x * value;
    scaled.y = scaled.y * value;

    result = scaled;
    result.x = result.x + start.x;
    result.y = result.y + start.y;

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
namespace ns_BSTScatterTableKernel_GetNewEntry_SayOnceTimeStampStruct {
// The same machine code as BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedure>*,256,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>>,256>>::GetNewEntry(BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>*) (0x140011ca0); the declarations below are named after that copy's types.

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IProcedure>*: the counts of a hash table.
struct BSTScatterTableKernel {
    uint32_t pad00;
    uint32_t uiSize;   // a power of two
    uint32_t uiFree;
    uint32_t uiLastFree;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIProcedureEntry* BSTScatterTableKernel_GetNewEntry_SayOnceTimeStampStruct(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSTScatterTableKernel::BSTScatterTableKernel_GetNewEntry_SayOnceTimeStampStruct(BSFixedStringIBSTCreatorIProcedureEntry* apTable)
{
    BSFixedStringIBSTCreatorIProcedureEntry* presult = nullptr;
    if (uiFree) {
        uint32_t mask = uiSize - 1;
        do {
            uiLastFree = (uiLastFree - 1) & mask;
            if (!apTable[uiLastFree].next) {
                presult = &apTable[uiLastFree];
            }
        } while (!presult);
        --uiFree;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_SayOnceTimeStampStruct

// @f4 0x140ee3370  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_QuestTargetArray {
// BSTScatterTableEntry<TESQuest*, QuestTargetArray*>: one slot of the hash table.
struct BSTScatterTableEntry_TESQuest_ptr_QuestTargetArray_ptr {
    void* Key;
    void* Value;
    BSTScatterTableEntry_TESQuest_ptr_QuestTargetArray_ptr* pNext;
};

// BSTScatterTableKernel for keys TESQuest* and values QuestTargetArray*: the counts of a hash table.
struct BSTScatterTableKernel {
    uint32_t pad00;
    uint32_t uiSize;   // a power of two
    uint32_t uiFree;
    uint32_t uiLastFree;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSTScatterTableEntry_TESQuest_ptr_QuestTargetArray_ptr* GetNewEntry(BSTScatterTableEntry_TESQuest_ptr_QuestTargetArray_ptr* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSTScatterTableEntry_TESQuest_ptr_QuestTargetArray_ptr* BSTScatterTableKernel::GetNewEntry(BSTScatterTableEntry_TESQuest_ptr_QuestTargetArray_ptr* apTable)
{
    BSTScatterTableEntry_TESQuest_ptr_QuestTargetArray_ptr* presult = nullptr;
    if (uiFree) {
        uint32_t mask = uiSize - 1;
        do {
            uiLastFree = (uiLastFree - 1) & mask;
            if (!apTable[uiLastFree].pNext) {
                presult = &apTable[uiLastFree];
            }
        } while (!presult);
        --uiFree;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_QuestTargetArray

// @f4 0x140ee33d0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_CrimeGoldStruct {
struct BSTScatterTableEntry_TESFaction_ptr_CrimeGoldStruct {
    uint64_t Key, u8, u10;
    BSTScatterTableEntry_TESFaction_ptr_CrimeGoldStruct* pNext;
};
struct BSTScatterTableKernel {
    uint32_t u0;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
};
BSTScatterTableEntry_TESFaction_ptr_CrimeGoldStruct* BSTScatterTableKernel_GetNewEntry_CrimeGoldStruct(BSTScatterTableKernel* t, BSTScatterTableEntry_TESFaction_ptr_CrimeGoldStruct* apTable) {
    BSTScatterTableEntry_TESFaction_ptr_CrimeGoldStruct* presult = 0;
    if (t->uiFree) {
        uint32_t mask = t->uiSize - 1;
        do {
            t->uiLastFree = (t->uiLastFree - 1) & mask;
            BSTScatterTableEntry_TESFaction_ptr_CrimeGoldStruct* pentry = &apTable[t->uiLastFree];
            if (!pentry->pNext) {
                presult = pentry;
            }
        } while (!presult);
        t->uiFree--;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_CrimeGoldStruct

// @f4 0x140ee3420  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_FriendshipFactionsStruct {
// The same machine code as BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedure>*,256,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>>,256>>::GetNewEntry(BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>*) (0x140011ca0); the declarations below are named after that copy's types.

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IProcedure>*: the counts of a hash table.
struct BSTScatterTableKernel {
    uint32_t pad00;
    uint32_t uiSize;   // a power of two
    uint32_t uiFree;
    uint32_t uiLastFree;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIProcedureEntry* BSTScatterTableKernel_GetNewEntry_FriendshipFactionsStruct(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSTScatterTableKernel::BSTScatterTableKernel_GetNewEntry_FriendshipFactionsStruct(BSFixedStringIBSTCreatorIProcedureEntry* apTable)
{
    BSFixedStringIBSTCreatorIProcedureEntry* presult = nullptr;
    if (uiFree) {
        uint32_t mask = uiSize - 1;
        do {
            uiLastFree = (uiLastFree - 1) & mask;
            if (!apTable[uiLastFree].next) {
                presult = &apTable[uiLastFree];
            }
        } while (!presult);
        --uiFree;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_FriendshipFactionsStruct

// @f4 0x140ee3480  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_StolenItemValueStruct {
// The same machine code as BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedure>*,256,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>>,256>>::GetNewEntry(BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>*) (0x140011ca0); the declarations below are named after that copy's types.

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IProcedure>*: the counts of a hash table.
struct BSTScatterTableKernel {
    uint32_t pad00;
    uint32_t uiSize;   // a power of two
    uint32_t uiFree;
    uint32_t uiLastFree;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIProcedureEntry* BSTScatterTableKernel_GetNewEntry_StolenItemValueStruct(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSTScatterTableKernel::BSTScatterTableKernel_GetNewEntry_StolenItemValueStruct(BSFixedStringIBSTCreatorIProcedureEntry* apTable)
{
    BSFixedStringIBSTCreatorIProcedureEntry* presult = nullptr;
    if (uiFree) {
        uint32_t mask = uiSize - 1;
        do {
            uiLastFree = (uiLastFree - 1) & mask;
            if (!apTable[uiLastFree].next) {
                presult = &apTable[uiLastFree];
            }
        } while (!presult);
        --uiFree;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_StolenItemValueStruct

// @f4 0x140ee34e0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_PlayerCharacter {
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, BSTSmartPointer<VatsEffectTarget,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSTScatterTableEntry {
    uint32_t Key;
    void* Value;
    BSTScatterTableEntry* pNext;
};

// BSTScatterTableKernel for keys BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>> and values BSTSmartPointer<VatsEffectTarget,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSTScatterTableKernel {
    uint32_t pad00;
    uint32_t uiSize;   // a power of two
    uint32_t uiFree;
    uint32_t uiLastFree;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSTScatterTableEntry* GetNewEntry(BSTScatterTableEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSTScatterTableEntry* BSTScatterTableKernel::GetNewEntry(BSTScatterTableEntry* apTable)
{
    BSTScatterTableEntry* presult = nullptr;
    if (uiFree) {
        uint32_t mask = uiSize - 1;
        do {
            uiLastFree = (uiLastFree - 1) & mask;
            if (!apTable[uiLastFree].pNext) {
                presult = &apTable[uiLastFree];
            }
        } while (!presult);
        --uiFree;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_PlayerCharacter

// @f4 0x140ee3540  bscore/BSTScatterTable.h:236


HashEntry* BSTScatterTableKernel_GetNewEntry_PlayerCharacter_2(HashTable* table, HashEntry* apTable)
{
    HashEntry* presult = nullptr;
    const uint32_t freeCount = table->freeCount;
    if (freeCount != 0)
    {
        const uint32_t mask = table->capacity - 1;
        size_t cursor = table->freeCursor;
        do
        {
            const uint32_t index = static_cast<uint32_t>(cursor - 1) & mask;
            cursor = index;
            table->freeCursor = static_cast<uint32_t>(cursor);
            HashEntry* pentry = &apTable[index];
            presult = pentry->next == nullptr ? pentry : presult;
        }
        while (presult == nullptr);
        table->freeCount = freeCount - 1;
    }
    return presult;
}

// @f4 0x140ee3740  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_TESFaction_Hash {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const void* key, uint32_t seed);

// Hashes a pointer key for a scatter table.
struct PointerKeyHashPolicy {
    uint32_t Hash(const void* const& key) const;
};

// src: reasoned name (CRC of the pointer key with a zero seed)
uint32_t PointerKeyHashPolicy::Hash(const void* const& aKey) const
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);
    return hash;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_TESFaction_Hash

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
namespace ns_BSTArray_InitialReserve_BSMovementDataChangedEvent {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_InitialReserve_BSMovementDataChangedEvent(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray::BSTArray_InitialReserve_BSMovementDataChangedEvent(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, sizeof(void*));
}
}   // namespace ns_BSTArray_InitialReserve_BSMovementDataChangedEvent

// @f4 0x140ee3a70  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_BSTEventSource_BSTransformDeltaEvent_BSScrapArrayAllocator {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_InitialReserve_BSTEventSource_BSTransformDeltaEvent_BSScrapArrayAllocator(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray::BSTArray_InitialReserve_BSTEventSource_BSTransformDeltaEvent_BSScrapArrayAllocator(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, sizeof(void*));
}
}   // namespace ns_BSTArray_InitialReserve_BSTEventSource_BSTransformDeltaEvent_BSScrapArrayAllocator

// @f4 0x140ee3ab0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_TESQuestTarget_BSScrapArrayAllocator_InitialReserve {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_TESQuestTarget_BSScrapArrayAllocator_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray::BSTArray_TESQuestTarget_BSScrapArrayAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, sizeof(void*));
}
}   // namespace ns_BSTArray_TESQuestTarget_BSScrapArrayAllocator_InitialReserve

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
namespace ns_BSTArray_TESObjectREFR_BSScrapArrayAllocator_Insert {
// The array allocator that hands out blocks from a scrap heap.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    ScrapHeap* scrapHeap;      // 0x00
    void* items;          // 0x08
    uint32_t capacity;    // 0x10
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapArrayAllocatorFunctor;

// The engine's array whose storage comes from a scrap heap.  src: reasoned name
class ScrapArray : public BSScrapArrayAllocator {
public:
    BSTArrayBase base;    // 0x18
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void** items,
                   uint32_t capacity, uint32_t position, uint32_t itemSize);

bool BSTArray_TESObjectREFR_BSScrapArrayAllocator_Insert(ScrapArray* array, uint32_t aiIndex, void* const& aValue)
{
    ScrapArrayAllocatorFunctor allocator(array);
    bool bres = BSTArrayBase_InsertUninitialized(&array->base, allocator, static_cast<void**>(array->items),
                                  array->capacity, aiIndex, sizeof(void*));
    if (bres)
    {
        void** slot = static_cast<void**>(array->items) + aiIndex;
        if (slot)
            *slot = aValue;
    }
    return bres;
}
}   // namespace ns_BSTArray_TESObjectREFR_BSScrapArrayAllocator_Insert

// @f4 0x140ee3c70  bscore/BSTArray.inl:1024
namespace ns_BSTArray_TESObjectREFR_BSScrapArrayAllocator_InsertUninitialized {
uint32_t BSTArrayBase_InsertUninitialized(char*, void*, char*, uint32_t, uint32_t, uint32_t);
extern char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BSTArray_TESObjectREFR_BSScrapArrayAllocator_InsertUninitialized(char* self, uint32_t aiIndex)
{
    struct Local30 {
        char* f0;
        char* f8;
    };
    Local30 out1;
    uint32_t value1 = *reinterpret_cast<uint32_t*>((self + 0x10));
    char* value2 = *reinterpret_cast<char**>((self + 0x8));
    out1.f8 = self;
    out1.f0 = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    uint32_t result3 = BSTArrayBase_InsertUninitialized((self + 0x18), &out1, value2, value1, aiIndex, 0x8);
    return result3;
}
}   // namespace ns_BSTArray_TESObjectREFR_BSScrapArrayAllocator_InsertUninitialized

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
namespace ns_BSTArray_MoveItems_BobbleheadCollected {
struct BSTEventSinkBobbleheadCollected_Event;  // BSTEventSink<BobbleheadCollected::Event>

// BSTArray<BSTEventSink<BobbleheadCollected::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBobbleheadCollected_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBobbleheadCollected_EventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkBobbleheadCollected_Event*));
}
}   // namespace ns_BSTArray_MoveItems_BobbleheadCollected

// @f4 0x140ee3e80  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BSTEventSink_Bounty_Event_BSTArrayHeapAllocator_MoveItems {
struct BSTEventSinkBounty_Event;  // BSTEventSink<Bounty::Event>

// BSTArray<BSTEventSink<Bounty::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBounty_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBounty_EventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkBounty_Event*));
}
}   // namespace ns_BSTArray_BSTEventSink_Bounty_Event_BSTArrayHeapAllocator_MoveItems

// @f4 0x140ee3eb0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BSTEventSink_ChestLooted_Event_BSTArrayHeapAllocator_MoveItems {
struct BSTEventSinkChestLooted_Event;  // BSTEventSink<ChestLooted::Event>

// BSTArray<BSTEventSink<ChestLooted::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkChestLooted_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkChestLooted_EventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkChestLooted_Event*));
}
}   // namespace ns_BSTArray_BSTEventSink_ChestLooted_Event_BSTArrayHeapAllocator_MoveItems

// @f4 0x140ee3ee0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BSTEventSink_CorpseEaten_Event_BSTArrayHeapAllocator_MoveItems {
struct BSTEventSinkCorpseEaten_Event;  // BSTEventSink<CorpseEaten::Event>

// BSTArray<BSTEventSink<CorpseEaten::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkCorpseEaten_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkCorpseEaten_EventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkCorpseEaten_Event*));
}
}   // namespace ns_BSTArray_BSTEventSink_CorpseEaten_Event_BSTArrayHeapAllocator_MoveItems

// @f4 0x140ee3f10  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_CriticalHitEvent {
struct BSTEventSinkCriticalHitEvent_Event;  // BSTEventSink<CriticalHitEvent::Event>

// BSTArray<BSTEventSink<CriticalHitEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkCriticalHitEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkCriticalHitEvent_EventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkCriticalHitEvent_Event*));
}
}   // namespace ns_BSTArray_MoveItems_CriticalHitEvent

// @f4 0x140ee3f40  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_CustomMarkerUpdate {
struct BSTEventSinkCustomMarkerUpdate_Event;  // BSTEventSink<CustomMarkerUpdate::Event>

// BSTArray<BSTEventSink<CustomMarkerUpdate::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkCustomMarkerUpdate_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkCustomMarkerUpdate_EventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkCustomMarkerUpdate_Event*));
}
}   // namespace ns_BSTArray_MoveItems_CustomMarkerUpdate

// @f4 0x140ee3f70  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BSTEventSink_DaysJailed_Event_BSTArrayHeapAllocator_MoveItems {
struct BSTEventSinkDaysJailed_Event;  // BSTEventSink<DaysJailed::Event>

// BSTArray<BSTEventSink<DaysJailed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDaysJailed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkDaysJailed_EventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkDaysJailed_Event*));
}
}   // namespace ns_BSTArray_BSTEventSink_DaysJailed_Event_BSTArrayHeapAllocator_MoveItems

// @f4 0x140ee3fa0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BSTEventSink_FatmanDeaths_Event_BSTArrayHeapAllocator_MoveItems {
struct BSTEventSinkFatmanDeaths_Event;  // BSTEventSink<FatmanDeaths::Event>

// BSTArray<BSTEventSink<FatmanDeaths::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFatmanDeaths_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkFatmanDeaths_EventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkFatmanDeaths_Event*));
}
}   // namespace ns_BSTArray_BSTEventSink_FatmanDeaths_Event_BSTArrayHeapAllocator_MoveItems

// @f4 0x140ee3fd0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BSTEventSink_FinePaid_Event_BSTArrayHeapAllocator_MoveItems {
struct BSTEventSinkFinePaid_Event;  // BSTEventSink<FinePaid::Event>

// BSTArray<BSTEventSink<FinePaid::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFinePaid_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkFinePaid_EventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkFinePaid_Event*));
}
}   // namespace ns_BSTArray_BSTEventSink_FinePaid_Event_BSTArrayHeapAllocator_MoveItems

// @f4 0x140ee4000  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_FirstThirdPersonSwitch {
struct BSTEventSinkFirstThirdPersonSwitch_Event;  // BSTEventSink<FirstThirdPersonSwitch::Event>

// BSTArray<BSTEventSink<FirstThirdPersonSwitch::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFirstThirdPersonSwitch_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkFirstThirdPersonSwitch_EventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkFirstThirdPersonSwitch_Event*));
}
}   // namespace ns_BSTArray_MoveItems_FirstThirdPersonSwitch

// @f4 0x140ee4030  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_FusionCoreConsumed {
struct BSTEventSinkFusionCoreConsumed_Event;  // BSTEventSink<FusionCoreConsumed::Event>

// BSTArray<BSTEventSink<FusionCoreConsumed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFusionCoreConsumed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkFusionCoreConsumed_EventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkFusionCoreConsumed_Event*));
}
}   // namespace ns_BSTArray_MoveItems_FusionCoreConsumed

// @f4 0x140ee4060  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_FusionCoreEjected {
struct BSTEventSinkFusionCoreEjected_Event;  // BSTEventSink<FusionCoreEjected::Event>

// BSTArray<BSTEventSink<FusionCoreEjected::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFusionCoreEjected_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkFusionCoreEjected_EventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkFusionCoreEjected_Event*));
}
}   // namespace ns_BSTArray_MoveItems_FusionCoreEjected

// @f4 0x140ee4090  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_HolotapeStateChanged {
struct BSTEventSinkHolotapeStateChanged_Event;  // BSTEventSink<HolotapeStateChanged::Event>

// BSTArray<BSTEventSink<HolotapeStateChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkHolotapeStateChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkHolotapeStateChanged_EventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkHolotapeStateChanged_Event*));
}
}   // namespace ns_BSTArray_MoveItems_HolotapeStateChanged

// @f4 0x140ee40c0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_InvestmentMade {
struct BSTEventSinkInvestmentMade_Event;  // BSTEventSink<InvestmentMade::Event>

// BSTArray<BSTEventSink<InvestmentMade::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkInvestmentMade_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkInvestmentMade_EventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkInvestmentMade_Event*));
}
}   // namespace ns_BSTArray_MoveItems_InvestmentMade

// @f4 0x140ee40f0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BSTEventSink_ItemCrafted_Event_BSTArrayHeapAllocator_MoveItems {
struct BSTEventSinkItemCrafted_Event;  // BSTEventSink<ItemCrafted::Event>

// BSTArray<BSTEventSink<ItemCrafted::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkItemCrafted_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkItemCrafted_EventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkItemCrafted_Event*));
}
}   // namespace ns_BSTArray_BSTEventSink_ItemCrafted_Event_BSTArrayHeapAllocator_MoveItems

// @f4 0x140ee4120  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_ItemPickpocketed {
struct BSTEventSinkItemPickpocketed_Event;  // BSTEventSink<ItemPickpocketed::Event>

// BSTArray<BSTEventSink<ItemPickpocketed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkItemPickpocketed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkItemPickpocketed_EventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkItemPickpocketed_Event*));
}
}   // namespace ns_BSTArray_MoveItems_ItemPickpocketed

// @f4 0x140ee4150  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BSTEventSink_ItemSteal_Event_BSTArrayHeapAllocator_MoveItems {
struct BSTEventSinkItemSteal_Event;  // BSTEventSink<ItemSteal::Event>

// BSTArray<BSTEventSink<ItemSteal::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkItemSteal_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkItemSteal_EventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkItemSteal_Event*));
}
}   // namespace ns_BSTArray_BSTEventSink_ItemSteal_Event_BSTArrayHeapAllocator_MoveItems

// @f4 0x140ee4180  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BSTEventSink_JailEscape_Event_BSTArrayHeapAllocator_MoveItems {
struct BSTEventSinkJailEscape_Event;  // BSTEventSink<JailEscape::Event>

// BSTArray<BSTEventSink<JailEscape::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkJailEscape_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkJailEscape_EventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkJailEscape_Event*));
}
}   // namespace ns_BSTArray_BSTEventSink_JailEscape_Event_BSTArrayHeapAllocator_MoveItems

// @f4 0x140ee41b0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BSTEventSink_Jailing_Event_BSTArrayHeapAllocator_MoveItems {
struct BSTEventSinkJailing_Event;  // BSTEventSink<Jailing::Event>

// BSTArray<BSTEventSink<Jailing::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkJailing_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkJailing_EventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkJailing_Event*));
}
}   // namespace ns_BSTArray_BSTEventSink_Jailing_Event_BSTArrayHeapAllocator_MoveItems

// @f4 0x140ee41e0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_JunkItemFound {
struct BSTEventSinkJunkItemFound_Event;  // BSTEventSink<JunkItemFound::Event>

// BSTArray<BSTEventSink<JunkItemFound::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkJunkItemFound_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkJunkItemFound_EventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkJunkItemFound_Event*));
}
}   // namespace ns_BSTArray_MoveItems_JunkItemFound

// @f4 0x140ee4210  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_LevelIncrease {
struct BSTEventSinkLevelIncrease_Event;  // BSTEventSink<LevelIncrease::Event>

// BSTArray<BSTEventSink<LevelIncrease::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLevelIncrease_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkLevelIncrease_EventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkLevelIncrease_Event*));
}
}   // namespace ns_BSTArray_MoveItems_LevelIncrease

// @f4 0x140ee4240  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_LocationMarkerArrayUpdate {
struct BSTEventSinkLocationMarkerArrayUpdate_Event;  // BSTEventSink<LocationMarkerArrayUpdate::Event>

// BSTArray<BSTEventSink<LocationMarkerArrayUpdate::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocationMarkerArrayUpdate_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkLocationMarkerArrayUpdate_EventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkLocationMarkerArrayUpdate_Event*));
}
}   // namespace ns_BSTArray_MoveItems_LocationMarkerArrayUpdate

// @f4 0x140ee4270  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BSTEventSink_MineDisarmed_Event_BSTArrayHeapAllocator_MoveItems {
struct BSTEventSinkMineDisarmed_Event;  // BSTEventSink<MineDisarmed::Event>

// BSTArray<BSTEventSink<MineDisarmed::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkMineDisarmed_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkMineDisarmed_EventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkMineDisarmed_Event*));
}
}   // namespace ns_BSTArray_BSTEventSink_MineDisarmed_Event_BSTArrayHeapAllocator_MoveItems

// @f4 0x140ee42a0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_MysteriousStrangerVisits {
struct BSTEventSinkMysteriousStrangerVisits_Event;  // BSTEventSink<MysteriousStrangerVisits::Event>

// BSTArray<BSTEventSink<MysteriousStrangerVisits::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkMysteriousStrangerVisits_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkMysteriousStrangerVisits_EventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkMysteriousStrangerVisits_Event*));
}
}   // namespace ns_BSTArray_MoveItems_MysteriousStrangerVisits

// @f4 0x140ee42d0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_PlayerActiveEffectChanged {
struct BSTEventSinkPlayerActiveEffectChanged_Event;  // BSTEventSink<PlayerActiveEffectChanged::Event>

// BSTArray<BSTEventSink<PlayerActiveEffectChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerActiveEffectChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkPlayerActiveEffectChanged_EventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkPlayerActiveEffectChanged_Event*));
}
}   // namespace ns_BSTArray_MoveItems_PlayerActiveEffectChanged

// @f4 0x140ee4300  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_PlayerAddicted {
struct BSTEventSinkPlayerAddicted_Event;  // BSTEventSink<PlayerAddicted::Event>

// BSTArray<BSTEventSink<PlayerAddicted::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerAddicted_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkPlayerAddicted_EventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkPlayerAddicted_Event*));
}
}   // namespace ns_BSTArray_MoveItems_PlayerAddicted

// @f4 0x140ee4330  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_PlayerCharacterQuestEvent {
struct BSTEventSinkPlayerCharacterQuestEvent_Event;  // BSTEventSink<PlayerCharacterQuestEvent::Event>

// BSTArray<BSTEventSink<PlayerCharacterQuestEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerCharacterQuestEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkPlayerCharacterQuestEvent_EventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkPlayerCharacterQuestEvent_Event*));
}
}   // namespace ns_BSTArray_MoveItems_PlayerCharacterQuestEvent

// @f4 0x140ee4360  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_PlayerDifficultySettingChanged {
struct BSTEventSinkPlayerDifficultySettingChanged_Event;  // BSTEventSink<PlayerDifficultySettingChanged::Event>

// BSTArray<BSTEventSink<PlayerDifficultySettingChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerDifficultySettingChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkPlayerDifficultySettingChanged_EventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkPlayerDifficultySettingChanged_Event*));
}
}   // namespace ns_BSTArray_MoveItems_PlayerDifficultySettingChanged

// @f4 0x140ee4390  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_PlayerInDialogueChanged {
struct BSTEventSinkPlayerInDialogueChanged_Event;  // BSTEventSink<PlayerInDialogueChanged::Event>

// BSTArray<BSTEventSink<PlayerInDialogueChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerInDialogueChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkPlayerInDialogueChanged_EventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkPlayerInDialogueChanged_Event*));
}
}   // namespace ns_BSTArray_MoveItems_PlayerInDialogueChanged

// @f4 0x140ee43c0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_PlayerLifeStateChanged {
struct BSTEventSinkPlayerLifeStateChanged_Event;  // BSTEventSink<PlayerLifeStateChanged::Event>

// BSTArray<BSTEventSink<PlayerLifeStateChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPlayerLifeStateChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkPlayerLifeStateChanged_EventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkPlayerLifeStateChanged_Event*));
}
}   // namespace ns_BSTArray_MoveItems_PlayerLifeStateChanged

// @f4 0x140ee43f0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_PoisonedWeapon {
struct BSTEventSinkPoisonedWeapon_Event;  // BSTEventSink<PoisonedWeapon::Event>

// BSTArray<BSTEventSink<PoisonedWeapon::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPoisonedWeapon_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkPoisonedWeapon_EventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkPoisonedWeapon_Event*));
}
}   // namespace ns_BSTArray_MoveItems_PoisonedWeapon

// @f4 0x140ee4420  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_RelationshipChange {
struct BSTEventSinkRelationshipChange_Event;  // BSTEventSink<RelationshipChange::Event>

// BSTArray<BSTEventSink<RelationshipChange::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkRelationshipChange_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkRelationshipChange_EventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkRelationshipChange_Event*));
}
}   // namespace ns_BSTArray_MoveItems_RelationshipChange

// @f4 0x140ee4450  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BSTEventSink_RicochetHit_Event_BSTArrayHeapAllocator_MoveItems {
struct BSTEventSinkRicochetHit_Event;  // BSTEventSink<RicochetHit::Event>

// BSTArray<BSTEventSink<RicochetHit::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkRicochetHit_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkRicochetHit_EventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkRicochetHit_Event*));
}
}   // namespace ns_BSTArray_BSTEventSink_RicochetHit_Event_BSTArrayHeapAllocator_MoveItems

// @f4 0x140ee4480  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BSTEventSink_SandmanKill_Event_BSTArrayHeapAllocator_MoveItems {
struct BSTEventSinkSandmanKill_Event;  // BSTEventSink<SandmanKill::Event>

// BSTArray<BSTEventSink<SandmanKill::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkSandmanKill_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkSandmanKill_EventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkSandmanKill_Event*));
}
}   // namespace ns_BSTArray_BSTEventSink_SandmanKill_Event_BSTArrayHeapAllocator_MoveItems

// @f4 0x140ee44b0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_SpeechChallengeSucceeded {
struct BSTEventSinkSpeechChallengeSucceeded_Event;  // BSTEventSink<SpeechChallengeSucceeded::Event>

// BSTArray<BSTEventSink<SpeechChallengeSucceeded::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkSpeechChallengeSucceeded_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkSpeechChallengeSucceeded_EventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkSpeechChallengeSucceeded_Event*));
}
}   // namespace ns_BSTArray_MoveItems_SpeechChallengeSucceeded

// @f4 0x140ee44e0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_TerminalHacked {
struct BSTEventSinkTerminalHacked_Event;  // BSTEventSink<TerminalHacked::Event>

// BSTArray<BSTEventSink<TerminalHacked::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkTerminalHacked_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkTerminalHacked_EventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkTerminalHacked_Event*));
}
}   // namespace ns_BSTArray_MoveItems_TerminalHacked

// @f4 0x140ee4510  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_TravelMarkerStateChange {
struct BSTEventSinkTravelMarkerStateChange_Event;  // BSTEventSink<TravelMarkerStateChange::Event>

// BSTArray<BSTEventSink<TravelMarkerStateChange::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkTravelMarkerStateChange_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkTravelMarkerStateChange_EventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkTravelMarkerStateChange_Event*));
}
}   // namespace ns_BSTArray_MoveItems_TravelMarkerStateChange

// @f4 0x140ee4540  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BSTEventSink_WeaponAttack_Event_BSTArrayHeapAllocator_MoveItems {
struct BSTEventSinkWeaponAttack_Event;  // BSTEventSink<WeaponAttack::Event>

// BSTArray<BSTEventSink<WeaponAttack::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkWeaponAttack_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkWeaponAttack_EventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkWeaponAttack_Event*));
}
}   // namespace ns_BSTArray_BSTEventSink_WeaponAttack_Event_BSTArrayHeapAllocator_MoveItems

// @f4 0x140ee4570  bscore/BSTArray.inl:1478
// src: REASONED chooses inline or heap data using the storage flag, then moves the requested elements.
void MoveInlineArrayItemsOfSize8(uint8_t* array, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount) {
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
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_SayOnceTimeStampStruct()
{
}

// @f4 0x140ee4690  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_QuestTargetArray()
{
}

// @f4 0x140ee46a0  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_CrimeGoldStruct()
{
}

// @f4 0x140ee46b0  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_FriendshipFactionsStruct()
{
}

// @f4 0x140ee46c0  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_StolenItemValueStruct()
{
}

// @f4 0x140ee46d0  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_PlayerCharacter()
{
}

// @f4 0x140ee46e0  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_PlayerCharacter_2()
{
}

// @f4 0x140ee46f0  bscore/bstevent.h:207
namespace ns_BSTEventSource_BGSActorCellEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class BGSActorCellEvent;
class BSTEventSource_BGSActorCellEvent;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const BGSActorCellEvent* event, BSTEventSource_BGSActorCellEvent* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class BSTEventSource_BGSActorCellEvent {
public:
    BSSpinLock mLock;
    BSTArray<UnknownSink*> pSinksA;
    BSTArray<UnknownSink*> pPendingRegistersA;
    BSTArray<UnknownSink*> pPendingUnregistersA;
    int8_t cNotifying;

    void BSTEventSource_BGSActorCellEvent_Notify(const BGSActorCellEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void BSTEventSource_BGSActorCellEvent::BSTEventSource_BGSActorCellEvent_Notify(const BGSActorCellEvent* arEvent)
{
    BSSpinLock_Lock(&mLock, nullptr);
    if (!cNotifying && pPendingRegistersA.size) {
        for (auto& sink : pPendingRegistersA) {
            if (pSinksA.GetItemIndex(sink) == (uint32_t)-1) {
                pSinksA.Add(sink);
            }
        }
        pPendingRegistersA.Clear();
    }
    ++cNotifying;
    for (auto& sink : pSinksA) {
        if (!pPendingUnregistersA.size || pPendingUnregistersA.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--cNotifying && pPendingUnregistersA.size) {
        for (auto& sink : pPendingUnregistersA) {
            uint32_t index = pSinksA.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                pSinksA.RemoveFast(index);
            }
        }
        pPendingUnregistersA.Clear();
    }
    mLock.Unlock();
}
}   // namespace ns_BSTEventSource_BGSActorCellEvent_Notify

// @f4 0x140ee49f0  bscore/bstevent.h:207
namespace ns_BSTEventSource_BGSActorDeathEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class BGSActorDeathEvent;
class BSTEventSource_BGSActorDeathEvent;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const BGSActorDeathEvent* event, BSTEventSource_BGSActorDeathEvent* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class BSTEventSource_BGSActorDeathEvent {
public:
    BSSpinLock mLock;
    BSTArray<UnknownSink*> pSinksA;
    BSTArray<UnknownSink*> pPendingRegistersA;
    BSTArray<UnknownSink*> pPendingUnregistersA;
    int8_t cNotifying;

    void BSTEventSource_BGSActorDeathEvent_Notify(const BGSActorDeathEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void BSTEventSource_BGSActorDeathEvent::BSTEventSource_BGSActorDeathEvent_Notify(const BGSActorDeathEvent* arEvent)
{
    BSSpinLock_Lock(&mLock, nullptr);
    if (!cNotifying && pPendingRegistersA.size) {
        for (auto& sink : pPendingRegistersA) {
            if (pSinksA.GetItemIndex(sink) == (uint32_t)-1) {
                pSinksA.Add(sink);
            }
        }
        pPendingRegistersA.Clear();
    }
    ++cNotifying;
    for (auto& sink : pSinksA) {
        if (!pPendingUnregistersA.size || pPendingUnregistersA.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--cNotifying && pPendingUnregistersA.size) {
        for (auto& sink : pPendingUnregistersA) {
            uint32_t index = pSinksA.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                pSinksA.RemoveFast(index);
            }
        }
        pPendingUnregistersA.Clear();
    }
    mLock.Unlock();
}
}   // namespace ns_BSTEventSource_BGSActorDeathEvent_Notify

// @f4 0x140ee4cf0  bscore/bstevent.h:207
namespace ns_BSTEventSource_BobbleheadCollected_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

namespace BobbleheadCollected {
class Event;
}
class BSTEventSource_BobbleheadCollected_Event;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const BobbleheadCollected::Event* event, BSTEventSource_BobbleheadCollected_Event* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class BSTEventSource_BobbleheadCollected_Event {
public:
    BSSpinLock mLock;
    BSTArray<UnknownSink*> pSinksA;
    BSTArray<UnknownSink*> pPendingRegistersA;
    BSTArray<UnknownSink*> pPendingUnregistersA;
    int8_t cNotifying;

    void BSTEventSource_BobbleheadCollected_Event_Notify(const BobbleheadCollected::Event* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void BSTEventSource_BobbleheadCollected_Event::BSTEventSource_BobbleheadCollected_Event_Notify(const BobbleheadCollected::Event* arEvent)
{
    BSSpinLock_Lock(&mLock, nullptr);
    if (!cNotifying && pPendingRegistersA.size) {
        for (auto& sink : pPendingRegistersA) {
            if (pSinksA.GetItemIndex(sink) == (uint32_t)-1) {
                pSinksA.Add(sink);
            }
        }
        pPendingRegistersA.Clear();
    }
    ++cNotifying;
    for (auto& sink : pSinksA) {
        if (!pPendingUnregistersA.size || pPendingUnregistersA.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--cNotifying && pPendingUnregistersA.size) {
        for (auto& sink : pPendingUnregistersA) {
            uint32_t index = pSinksA.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                pSinksA.RemoveFast(index);
            }
        }
        pPendingUnregistersA.Clear();
    }
    mLock.Unlock();
}
}   // namespace ns_BSTEventSource_BobbleheadCollected_Event_Notify

// @f4 0x140ee4ff0  bscore/bstevent.h:207
namespace ns_BSTEventSource_Bounty_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

namespace Bounty {
class Event;
}
class BSTEventSource_Bounty_Event;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const Bounty::Event* event, BSTEventSource_Bounty_Event* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class BSTEventSource_Bounty_Event {
public:
    BSSpinLock mLock;
    BSTArray<UnknownSink*> pSinksA;
    BSTArray<UnknownSink*> pPendingRegistersA;
    BSTArray<UnknownSink*> pPendingUnregistersA;
    int8_t cNotifying;

    void BSTEventSource_Bounty_Event_Notify(const Bounty::Event* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void BSTEventSource_Bounty_Event::BSTEventSource_Bounty_Event_Notify(const Bounty::Event* arEvent)
{
    BSSpinLock_Lock(&mLock, nullptr);
    if (!cNotifying && pPendingRegistersA.size) {
        for (auto& sink : pPendingRegistersA) {
            if (pSinksA.GetItemIndex(sink) == (uint32_t)-1) {
                pSinksA.Add(sink);
            }
        }
        pPendingRegistersA.Clear();
    }
    ++cNotifying;
    for (auto& sink : pSinksA) {
        if (!pPendingUnregistersA.size || pPendingUnregistersA.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--cNotifying && pPendingUnregistersA.size) {
        for (auto& sink : pPendingUnregistersA) {
            uint32_t index = pSinksA.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                pSinksA.RemoveFast(index);
            }
        }
        pPendingUnregistersA.Clear();
    }
    mLock.Unlock();
}
}   // namespace ns_BSTEventSource_Bounty_Event_Notify

// @f4 0x140ee52f0  bscore/bstevent.h:207
namespace ns_BSTEventSource_ChestLooted_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

namespace ChestLooted {
class Event;
}
class BSTEventSource_ChestLooted_Event;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const ChestLooted::Event* event, BSTEventSource_ChestLooted_Event* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class BSTEventSource_ChestLooted_Event {
public:
    BSSpinLock mLock;
    BSTArray<UnknownSink*> pSinksA;
    BSTArray<UnknownSink*> pPendingRegistersA;
    BSTArray<UnknownSink*> pPendingUnregistersA;
    int8_t cNotifying;

    void BSTEventSource_ChestLooted_Event_Notify(const ChestLooted::Event* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void BSTEventSource_ChestLooted_Event::BSTEventSource_ChestLooted_Event_Notify(const ChestLooted::Event* arEvent)
{
    BSSpinLock_Lock(&mLock, nullptr);
    if (!cNotifying && pPendingRegistersA.size) {
        for (auto& sink : pPendingRegistersA) {
            if (pSinksA.GetItemIndex(sink) == (uint32_t)-1) {
                pSinksA.Add(sink);
            }
        }
        pPendingRegistersA.Clear();
    }
    ++cNotifying;
    for (auto& sink : pSinksA) {
        if (!pPendingUnregistersA.size || pPendingUnregistersA.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--cNotifying && pPendingUnregistersA.size) {
        for (auto& sink : pPendingUnregistersA) {
            uint32_t index = pSinksA.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                pSinksA.RemoveFast(index);
            }
        }
        pPendingUnregistersA.Clear();
    }
    mLock.Unlock();
}
}   // namespace ns_BSTEventSource_ChestLooted_Event_Notify

// @f4 0x140ee55f0  bscore/bstevent.h:207
namespace ns_BSTEventSource_CorpseEaten_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

namespace CorpseEaten {
class Event;
}
class BSTEventSource_CorpseEaten_Event;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const CorpseEaten::Event* event, BSTEventSource_CorpseEaten_Event* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class BSTEventSource_CorpseEaten_Event {
public:
    BSSpinLock mLock;
    BSTArray<UnknownSink*> pSinksA;
    BSTArray<UnknownSink*> pPendingRegistersA;
    BSTArray<UnknownSink*> pPendingUnregistersA;
    int8_t cNotifying;

    void BSTEventSource_CorpseEaten_Event_Notify(const CorpseEaten::Event* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void BSTEventSource_CorpseEaten_Event::BSTEventSource_CorpseEaten_Event_Notify(const CorpseEaten::Event* arEvent)
{
    BSSpinLock_Lock(&mLock, nullptr);
    if (!cNotifying && pPendingRegistersA.size) {
        for (auto& sink : pPendingRegistersA) {
            if (pSinksA.GetItemIndex(sink) == (uint32_t)-1) {
                pSinksA.Add(sink);
            }
        }
        pPendingRegistersA.Clear();
    }
    ++cNotifying;
    for (auto& sink : pSinksA) {
        if (!pPendingUnregistersA.size || pPendingUnregistersA.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--cNotifying && pPendingUnregistersA.size) {
        for (auto& sink : pPendingUnregistersA) {
            uint32_t index = pSinksA.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                pSinksA.RemoveFast(index);
            }
        }
        pPendingUnregistersA.Clear();
    }
    mLock.Unlock();
}
}   // namespace ns_BSTEventSource_CorpseEaten_Event_Notify

// @f4 0x140ee58f0  bscore/bstevent.h:207
namespace ns_BSTEventSource_CriticalHitEvent_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

namespace CriticalHitEvent {
class Event;
}
class BSTEventSource_CriticalHitEvent_Event;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const CriticalHitEvent::Event* event, BSTEventSource_CriticalHitEvent_Event* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class BSTEventSource_CriticalHitEvent_Event {
public:
    BSSpinLock mLock;
    BSTArray<UnknownSink*> pSinksA;
    BSTArray<UnknownSink*> pPendingRegistersA;
    BSTArray<UnknownSink*> pPendingUnregistersA;
    int8_t cNotifying;

    void BSTEventSource_CriticalHitEvent_Event_Notify(const CriticalHitEvent::Event* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void BSTEventSource_CriticalHitEvent_Event::BSTEventSource_CriticalHitEvent_Event_Notify(const CriticalHitEvent::Event* arEvent)
{
    BSSpinLock_Lock(&mLock, nullptr);
    if (!cNotifying && pPendingRegistersA.size) {
        for (auto& sink : pPendingRegistersA) {
            if (pSinksA.GetItemIndex(sink) == (uint32_t)-1) {
                pSinksA.Add(sink);
            }
        }
        pPendingRegistersA.Clear();
    }
    ++cNotifying;
    for (auto& sink : pSinksA) {
        if (!pPendingUnregistersA.size || pPendingUnregistersA.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--cNotifying && pPendingUnregistersA.size) {
        for (auto& sink : pPendingUnregistersA) {
            uint32_t index = pSinksA.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                pSinksA.RemoveFast(index);
            }
        }
        pPendingUnregistersA.Clear();
    }
    mLock.Unlock();
}
}   // namespace ns_BSTEventSource_CriticalHitEvent_Event_Notify

// @f4 0x140ee5bf0  bscore/bstevent.h:207
namespace ns_BSTEventSource_CustomMarkerUpdate_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

namespace CustomMarkerUpdate {
class Event;
}
class BSTEventSource_CustomMarkerUpdate_Event;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const CustomMarkerUpdate::Event* event, BSTEventSource_CustomMarkerUpdate_Event* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class BSTEventSource_CustomMarkerUpdate_Event {
public:
    BSSpinLock mLock;
    BSTArray<UnknownSink*> pSinksA;
    BSTArray<UnknownSink*> pPendingRegistersA;
    BSTArray<UnknownSink*> pPendingUnregistersA;
    int8_t cNotifying;

    void BSTEventSource_CustomMarkerUpdate_Event_Notify(const CustomMarkerUpdate::Event* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void BSTEventSource_CustomMarkerUpdate_Event::BSTEventSource_CustomMarkerUpdate_Event_Notify(const CustomMarkerUpdate::Event* arEvent)
{
    BSSpinLock_Lock(&mLock, nullptr);
    if (!cNotifying && pPendingRegistersA.size) {
        for (auto& sink : pPendingRegistersA) {
            if (pSinksA.GetItemIndex(sink) == (uint32_t)-1) {
                pSinksA.Add(sink);
            }
        }
        pPendingRegistersA.Clear();
    }
    ++cNotifying;
    for (auto& sink : pSinksA) {
        if (!pPendingUnregistersA.size || pPendingUnregistersA.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--cNotifying && pPendingUnregistersA.size) {
        for (auto& sink : pPendingUnregistersA) {
            uint32_t index = pSinksA.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                pSinksA.RemoveFast(index);
            }
        }
        pPendingUnregistersA.Clear();
    }
    mLock.Unlock();
}
}   // namespace ns_BSTEventSource_CustomMarkerUpdate_Event_Notify

// @f4 0x140ee5ef0  bscore/bstevent.h:207
namespace ns_BSTEventSource_DaysJailed_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

namespace DaysJailed {
class Event;
}
class BSTEventSource_DaysJailed_Event;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const DaysJailed::Event* event, BSTEventSource_DaysJailed_Event* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class BSTEventSource_DaysJailed_Event {
public:
    BSSpinLock mLock;
    BSTArray<UnknownSink*> pSinksA;
    BSTArray<UnknownSink*> pPendingRegistersA;
    BSTArray<UnknownSink*> pPendingUnregistersA;
    int8_t cNotifying;

    void BSTEventSource_DaysJailed_Event_Notify(const DaysJailed::Event* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void BSTEventSource_DaysJailed_Event::BSTEventSource_DaysJailed_Event_Notify(const DaysJailed::Event* arEvent)
{
    BSSpinLock_Lock(&mLock, nullptr);
    if (!cNotifying && pPendingRegistersA.size) {
        for (auto& sink : pPendingRegistersA) {
            if (pSinksA.GetItemIndex(sink) == (uint32_t)-1) {
                pSinksA.Add(sink);
            }
        }
        pPendingRegistersA.Clear();
    }
    ++cNotifying;
    for (auto& sink : pSinksA) {
        if (!pPendingUnregistersA.size || pPendingUnregistersA.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--cNotifying && pPendingUnregistersA.size) {
        for (auto& sink : pPendingUnregistersA) {
            uint32_t index = pSinksA.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                pSinksA.RemoveFast(index);
            }
        }
        pPendingUnregistersA.Clear();
    }
    mLock.Unlock();
}
}   // namespace ns_BSTEventSource_DaysJailed_Event_Notify

// @f4 0x140ee61f0  bscore/bstevent.h:207
namespace ns_BSTEventSource_FatmanDeaths_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

namespace FatmanDeaths {
class Event;
}
class BSTEventSource_FatmanDeaths_Event;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const FatmanDeaths::Event* event, BSTEventSource_FatmanDeaths_Event* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class BSTEventSource_FatmanDeaths_Event {
public:
    BSSpinLock mLock;
    BSTArray<UnknownSink*> pSinksA;
    BSTArray<UnknownSink*> pPendingRegistersA;
    BSTArray<UnknownSink*> pPendingUnregistersA;
    int8_t cNotifying;

    void BSTEventSource_FatmanDeaths_Event_Notify(const FatmanDeaths::Event* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void BSTEventSource_FatmanDeaths_Event::BSTEventSource_FatmanDeaths_Event_Notify(const FatmanDeaths::Event* arEvent)
{
    BSSpinLock_Lock(&mLock, nullptr);
    if (!cNotifying && pPendingRegistersA.size) {
        for (auto& sink : pPendingRegistersA) {
            if (pSinksA.GetItemIndex(sink) == (uint32_t)-1) {
                pSinksA.Add(sink);
            }
        }
        pPendingRegistersA.Clear();
    }
    ++cNotifying;
    for (auto& sink : pSinksA) {
        if (!pPendingUnregistersA.size || pPendingUnregistersA.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--cNotifying && pPendingUnregistersA.size) {
        for (auto& sink : pPendingUnregistersA) {
            uint32_t index = pSinksA.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                pSinksA.RemoveFast(index);
            }
        }
        pPendingUnregistersA.Clear();
    }
    mLock.Unlock();
}
}   // namespace ns_BSTEventSource_FatmanDeaths_Event_Notify

// @f4 0x140ee64f0  bscore/bstevent.h:207
namespace ns_BSTEventSource_FinePaid_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

namespace FinePaid {
class Event;
}
class BSTEventSource_FinePaid_Event;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const FinePaid::Event* event, BSTEventSource_FinePaid_Event* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class BSTEventSource_FinePaid_Event {
public:
    BSSpinLock mLock;
    BSTArray<UnknownSink*> pSinksA;
    BSTArray<UnknownSink*> pPendingRegistersA;
    BSTArray<UnknownSink*> pPendingUnregistersA;
    int8_t cNotifying;

    void BSTEventSource_FinePaid_Event_Notify(const FinePaid::Event* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void BSTEventSource_FinePaid_Event::BSTEventSource_FinePaid_Event_Notify(const FinePaid::Event* arEvent)
{
    BSSpinLock_Lock(&mLock, nullptr);
    if (!cNotifying && pPendingRegistersA.size) {
        for (auto& sink : pPendingRegistersA) {
            if (pSinksA.GetItemIndex(sink) == (uint32_t)-1) {
                pSinksA.Add(sink);
            }
        }
        pPendingRegistersA.Clear();
    }
    ++cNotifying;
    for (auto& sink : pSinksA) {
        if (!pPendingUnregistersA.size || pPendingUnregistersA.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--cNotifying && pPendingUnregistersA.size) {
        for (auto& sink : pPendingUnregistersA) {
            uint32_t index = pSinksA.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                pSinksA.RemoveFast(index);
            }
        }
        pPendingUnregistersA.Clear();
    }
    mLock.Unlock();
}
}   // namespace ns_BSTEventSource_FinePaid_Event_Notify

// @f4 0x140ee67f0  bscore/bstevent.h:207
namespace ns_BSTEventSource_FirstThirdPersonSwitch_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

namespace FirstThirdPersonSwitch {
class Event;
}
class BSTEventSource_FirstThirdPersonSwitch_Event;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const FirstThirdPersonSwitch::Event* event, BSTEventSource_FirstThirdPersonSwitch_Event* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class BSTEventSource_FirstThirdPersonSwitch_Event {
public:
    BSSpinLock mLock;
    BSTArray<UnknownSink*> pSinksA;
    BSTArray<UnknownSink*> pPendingRegistersA;
    BSTArray<UnknownSink*> pPendingUnregistersA;
    int8_t cNotifying;

    void BSTEventSource_FirstThirdPersonSwitch_Event_Notify(const FirstThirdPersonSwitch::Event* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void BSTEventSource_FirstThirdPersonSwitch_Event::BSTEventSource_FirstThirdPersonSwitch_Event_Notify(const FirstThirdPersonSwitch::Event* arEvent)
{
    BSSpinLock_Lock(&mLock, nullptr);
    if (!cNotifying && pPendingRegistersA.size) {
        for (auto& sink : pPendingRegistersA) {
            if (pSinksA.GetItemIndex(sink) == (uint32_t)-1) {
                pSinksA.Add(sink);
            }
        }
        pPendingRegistersA.Clear();
    }
    ++cNotifying;
    for (auto& sink : pSinksA) {
        if (!pPendingUnregistersA.size || pPendingUnregistersA.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--cNotifying && pPendingUnregistersA.size) {
        for (auto& sink : pPendingUnregistersA) {
            uint32_t index = pSinksA.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                pSinksA.RemoveFast(index);
            }
        }
        pPendingUnregistersA.Clear();
    }
    mLock.Unlock();
}
}   // namespace ns_BSTEventSource_FirstThirdPersonSwitch_Event_Notify

// @f4 0x140ee6af0  bscore/bstevent.h:207
namespace ns_BSTEventSource_FusionCoreConsumed_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

namespace FusionCoreConsumed {
class Event;
}
class BSTEventSource_FusionCoreConsumed_Event;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const FusionCoreConsumed::Event* event, BSTEventSource_FusionCoreConsumed_Event* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class BSTEventSource_FusionCoreConsumed_Event {
public:
    BSSpinLock mLock;
    BSTArray<UnknownSink*> pSinksA;
    BSTArray<UnknownSink*> pPendingRegistersA;
    BSTArray<UnknownSink*> pPendingUnregistersA;
    int8_t cNotifying;

    void BSTEventSource_FusionCoreConsumed_Event_Notify(const FusionCoreConsumed::Event* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void BSTEventSource_FusionCoreConsumed_Event::BSTEventSource_FusionCoreConsumed_Event_Notify(const FusionCoreConsumed::Event* arEvent)
{
    BSSpinLock_Lock(&mLock, nullptr);
    if (!cNotifying && pPendingRegistersA.size) {
        for (auto& sink : pPendingRegistersA) {
            if (pSinksA.GetItemIndex(sink) == (uint32_t)-1) {
                pSinksA.Add(sink);
            }
        }
        pPendingRegistersA.Clear();
    }
    ++cNotifying;
    for (auto& sink : pSinksA) {
        if (!pPendingUnregistersA.size || pPendingUnregistersA.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--cNotifying && pPendingUnregistersA.size) {
        for (auto& sink : pPendingUnregistersA) {
            uint32_t index = pSinksA.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                pSinksA.RemoveFast(index);
            }
        }
        pPendingUnregistersA.Clear();
    }
    mLock.Unlock();
}
}   // namespace ns_BSTEventSource_FusionCoreConsumed_Event_Notify

// @f4 0x140ee6df0  bscore/bstevent.h:207
namespace ns_BSTEventSource_FusionCoreEjected_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

namespace FusionCoreEjected {
class Event;
}
class BSTEventSource_FusionCoreEjected_Event;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const FusionCoreEjected::Event* event, BSTEventSource_FusionCoreEjected_Event* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class BSTEventSource_FusionCoreEjected_Event {
public:
    BSSpinLock mLock;
    BSTArray<UnknownSink*> pSinksA;
    BSTArray<UnknownSink*> pPendingRegistersA;
    BSTArray<UnknownSink*> pPendingUnregistersA;
    int8_t cNotifying;

    void BSTEventSource_FusionCoreEjected_Event_Notify(const FusionCoreEjected::Event* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void BSTEventSource_FusionCoreEjected_Event::BSTEventSource_FusionCoreEjected_Event_Notify(const FusionCoreEjected::Event* arEvent)
{
    BSSpinLock_Lock(&mLock, nullptr);
    if (!cNotifying && pPendingRegistersA.size) {
        for (auto& sink : pPendingRegistersA) {
            if (pSinksA.GetItemIndex(sink) == (uint32_t)-1) {
                pSinksA.Add(sink);
            }
        }
        pPendingRegistersA.Clear();
    }
    ++cNotifying;
    for (auto& sink : pSinksA) {
        if (!pPendingUnregistersA.size || pPendingUnregistersA.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--cNotifying && pPendingUnregistersA.size) {
        for (auto& sink : pPendingUnregistersA) {
            uint32_t index = pSinksA.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                pSinksA.RemoveFast(index);
            }
        }
        pPendingUnregistersA.Clear();
    }
    mLock.Unlock();
}
}   // namespace ns_BSTEventSource_FusionCoreEjected_Event_Notify

// @f4 0x140ee70f0  bscore/bstevent.h:207
namespace ns_BSTEventSource_HolotapeStateChanged_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

namespace HolotapeStateChanged {
class Event;
}
class BSTEventSource_HolotapeStateChanged_Event;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const HolotapeStateChanged::Event* event, BSTEventSource_HolotapeStateChanged_Event* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class BSTEventSource_HolotapeStateChanged_Event {
public:
    BSSpinLock mLock;
    BSTArray<UnknownSink*> pSinksA;
    BSTArray<UnknownSink*> pPendingRegistersA;
    BSTArray<UnknownSink*> pPendingUnregistersA;
    int8_t cNotifying;

    void BSTEventSource_HolotapeStateChanged_Event_Notify(const HolotapeStateChanged::Event* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void BSTEventSource_HolotapeStateChanged_Event::BSTEventSource_HolotapeStateChanged_Event_Notify(const HolotapeStateChanged::Event* arEvent)
{
    BSSpinLock_Lock(&mLock, nullptr);
    if (!cNotifying && pPendingRegistersA.size) {
        for (auto& sink : pPendingRegistersA) {
            if (pSinksA.GetItemIndex(sink) == (uint32_t)-1) {
                pSinksA.Add(sink);
            }
        }
        pPendingRegistersA.Clear();
    }
    ++cNotifying;
    for (auto& sink : pSinksA) {
        if (!pPendingUnregistersA.size || pPendingUnregistersA.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--cNotifying && pPendingUnregistersA.size) {
        for (auto& sink : pPendingUnregistersA) {
            uint32_t index = pSinksA.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                pSinksA.RemoveFast(index);
            }
        }
        pPendingUnregistersA.Clear();
    }
    mLock.Unlock();
}
}   // namespace ns_BSTEventSource_HolotapeStateChanged_Event_Notify

// @f4 0x140ee73f0  bscore/bstevent.h:207
namespace ns_BSTEventSource_InvestmentMade_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

namespace InvestmentMade {
class Event;
}
class BSTEventSource_InvestmentMade_Event;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const InvestmentMade::Event* event, BSTEventSource_InvestmentMade_Event* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class BSTEventSource_InvestmentMade_Event {
public:
    BSSpinLock mLock;
    BSTArray<UnknownSink*> pSinksA;
    BSTArray<UnknownSink*> pPendingRegistersA;
    BSTArray<UnknownSink*> pPendingUnregistersA;
    int8_t cNotifying;

    void BSTEventSource_InvestmentMade_Event_Notify(const InvestmentMade::Event* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void BSTEventSource_InvestmentMade_Event::BSTEventSource_InvestmentMade_Event_Notify(const InvestmentMade::Event* arEvent)
{
    BSSpinLock_Lock(&mLock, nullptr);
    if (!cNotifying && pPendingRegistersA.size) {
        for (auto& sink : pPendingRegistersA) {
            if (pSinksA.GetItemIndex(sink) == (uint32_t)-1) {
                pSinksA.Add(sink);
            }
        }
        pPendingRegistersA.Clear();
    }
    ++cNotifying;
    for (auto& sink : pSinksA) {
        if (!pPendingUnregistersA.size || pPendingUnregistersA.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--cNotifying && pPendingUnregistersA.size) {
        for (auto& sink : pPendingUnregistersA) {
            uint32_t index = pSinksA.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                pSinksA.RemoveFast(index);
            }
        }
        pPendingUnregistersA.Clear();
    }
    mLock.Unlock();
}
}   // namespace ns_BSTEventSource_InvestmentMade_Event_Notify

// @f4 0x140ee76f0  bscore/bstevent.h:207
namespace ns_BSTEventSource_ItemCrafted_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

namespace ItemCrafted {
class Event;
}
class BSTEventSource_ItemCrafted_Event;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const ItemCrafted::Event* event, BSTEventSource_ItemCrafted_Event* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class BSTEventSource_ItemCrafted_Event {
public:
    BSSpinLock mLock;
    BSTArray<UnknownSink*> pSinksA;
    BSTArray<UnknownSink*> pPendingRegistersA;
    BSTArray<UnknownSink*> pPendingUnregistersA;
    int8_t cNotifying;

    void BSTEventSource_ItemCrafted_Event_Notify(const ItemCrafted::Event* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void BSTEventSource_ItemCrafted_Event::BSTEventSource_ItemCrafted_Event_Notify(const ItemCrafted::Event* arEvent)
{
    BSSpinLock_Lock(&mLock, nullptr);
    if (!cNotifying && pPendingRegistersA.size) {
        for (auto& sink : pPendingRegistersA) {
            if (pSinksA.GetItemIndex(sink) == (uint32_t)-1) {
                pSinksA.Add(sink);
            }
        }
        pPendingRegistersA.Clear();
    }
    ++cNotifying;
    for (auto& sink : pSinksA) {
        if (!pPendingUnregistersA.size || pPendingUnregistersA.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--cNotifying && pPendingUnregistersA.size) {
        for (auto& sink : pPendingUnregistersA) {
            uint32_t index = pSinksA.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                pSinksA.RemoveFast(index);
            }
        }
        pPendingUnregistersA.Clear();
    }
    mLock.Unlock();
}
}   // namespace ns_BSTEventSource_ItemCrafted_Event_Notify

// @f4 0x140ee79f0  bscore/bstevent.h:207
namespace ns_BSTEventSource_ItemPickpocketed_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

namespace ItemPickpocketed {
class Event;
}
class BSTEventSource_ItemPickpocketed_Event;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const ItemPickpocketed::Event* event, BSTEventSource_ItemPickpocketed_Event* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class BSTEventSource_ItemPickpocketed_Event {
public:
    BSSpinLock mLock;
    BSTArray<UnknownSink*> pSinksA;
    BSTArray<UnknownSink*> pPendingRegistersA;
    BSTArray<UnknownSink*> pPendingUnregistersA;
    int8_t cNotifying;

    void BSTEventSource_ItemPickpocketed_Event_Notify(const ItemPickpocketed::Event* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void BSTEventSource_ItemPickpocketed_Event::BSTEventSource_ItemPickpocketed_Event_Notify(const ItemPickpocketed::Event* arEvent)
{
    BSSpinLock_Lock(&mLock, nullptr);
    if (!cNotifying && pPendingRegistersA.size) {
        for (auto& sink : pPendingRegistersA) {
            if (pSinksA.GetItemIndex(sink) == (uint32_t)-1) {
                pSinksA.Add(sink);
            }
        }
        pPendingRegistersA.Clear();
    }
    ++cNotifying;
    for (auto& sink : pSinksA) {
        if (!pPendingUnregistersA.size || pPendingUnregistersA.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--cNotifying && pPendingUnregistersA.size) {
        for (auto& sink : pPendingUnregistersA) {
            uint32_t index = pSinksA.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                pSinksA.RemoveFast(index);
            }
        }
        pPendingUnregistersA.Clear();
    }
    mLock.Unlock();
}
}   // namespace ns_BSTEventSource_ItemPickpocketed_Event_Notify

// @f4 0x140ee7cf0  bscore/bstevent.h:207
namespace ns_BSTEventSource_ItemSteal_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

namespace ItemSteal {
class Event;
}
class BSTEventSource_ItemSteal_Event;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const ItemSteal::Event* event, BSTEventSource_ItemSteal_Event* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class BSTEventSource_ItemSteal_Event {
public:
    BSSpinLock mLock;
    BSTArray<UnknownSink*> pSinksA;
    BSTArray<UnknownSink*> pPendingRegistersA;
    BSTArray<UnknownSink*> pPendingUnregistersA;
    int8_t cNotifying;

    void BSTEventSource_ItemSteal_Event_Notify(const ItemSteal::Event* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void BSTEventSource_ItemSteal_Event::BSTEventSource_ItemSteal_Event_Notify(const ItemSteal::Event* arEvent)
{
    BSSpinLock_Lock(&mLock, nullptr);
    if (!cNotifying && pPendingRegistersA.size) {
        for (auto& sink : pPendingRegistersA) {
            if (pSinksA.GetItemIndex(sink) == (uint32_t)-1) {
                pSinksA.Add(sink);
            }
        }
        pPendingRegistersA.Clear();
    }
    ++cNotifying;
    for (auto& sink : pSinksA) {
        if (!pPendingUnregistersA.size || pPendingUnregistersA.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--cNotifying && pPendingUnregistersA.size) {
        for (auto& sink : pPendingUnregistersA) {
            uint32_t index = pSinksA.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                pSinksA.RemoveFast(index);
            }
        }
        pPendingUnregistersA.Clear();
    }
    mLock.Unlock();
}
}   // namespace ns_BSTEventSource_ItemSteal_Event_Notify

// @f4 0x140ee7ff0  bscore/bstevent.h:207
namespace ns_BSTEventSource_JailEscape_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

namespace JailEscape {
class Event;
}
class BSTEventSource_JailEscape_Event;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const JailEscape::Event* event, BSTEventSource_JailEscape_Event* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class BSTEventSource_JailEscape_Event {
public:
    BSSpinLock mLock;
    BSTArray<UnknownSink*> pSinksA;
    BSTArray<UnknownSink*> pPendingRegistersA;
    BSTArray<UnknownSink*> pPendingUnregistersA;
    int8_t cNotifying;

    void BSTEventSource_JailEscape_Event_Notify(const JailEscape::Event* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void BSTEventSource_JailEscape_Event::BSTEventSource_JailEscape_Event_Notify(const JailEscape::Event* arEvent)
{
    BSSpinLock_Lock(&mLock, nullptr);
    if (!cNotifying && pPendingRegistersA.size) {
        for (auto& sink : pPendingRegistersA) {
            if (pSinksA.GetItemIndex(sink) == (uint32_t)-1) {
                pSinksA.Add(sink);
            }
        }
        pPendingRegistersA.Clear();
    }
    ++cNotifying;
    for (auto& sink : pSinksA) {
        if (!pPendingUnregistersA.size || pPendingUnregistersA.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--cNotifying && pPendingUnregistersA.size) {
        for (auto& sink : pPendingUnregistersA) {
            uint32_t index = pSinksA.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                pSinksA.RemoveFast(index);
            }
        }
        pPendingUnregistersA.Clear();
    }
    mLock.Unlock();
}
}   // namespace ns_BSTEventSource_JailEscape_Event_Notify

// @f4 0x140ee82f0  bscore/bstevent.h:207
namespace ns_BSTEventSource_Jailing_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

namespace Jailing {
class Event;
}
class BSTEventSource_Jailing_Event;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const Jailing::Event* event, BSTEventSource_Jailing_Event* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class BSTEventSource_Jailing_Event {
public:
    BSSpinLock mLock;
    BSTArray<UnknownSink*> pSinksA;
    BSTArray<UnknownSink*> pPendingRegistersA;
    BSTArray<UnknownSink*> pPendingUnregistersA;
    int8_t cNotifying;

    void BSTEventSource_Jailing_Event_Notify(const Jailing::Event* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void BSTEventSource_Jailing_Event::BSTEventSource_Jailing_Event_Notify(const Jailing::Event* arEvent)
{
    BSSpinLock_Lock(&mLock, nullptr);
    if (!cNotifying && pPendingRegistersA.size) {
        for (auto& sink : pPendingRegistersA) {
            if (pSinksA.GetItemIndex(sink) == (uint32_t)-1) {
                pSinksA.Add(sink);
            }
        }
        pPendingRegistersA.Clear();
    }
    ++cNotifying;
    for (auto& sink : pSinksA) {
        if (!pPendingUnregistersA.size || pPendingUnregistersA.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--cNotifying && pPendingUnregistersA.size) {
        for (auto& sink : pPendingUnregistersA) {
            uint32_t index = pSinksA.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                pSinksA.RemoveFast(index);
            }
        }
        pPendingUnregistersA.Clear();
    }
    mLock.Unlock();
}
}   // namespace ns_BSTEventSource_Jailing_Event_Notify

// @f4 0x140ee85f0  bscore/bstevent.h:207
namespace ns_BSTEventSource_JunkItemFound_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

namespace JunkItemFound {
class Event;
}
class BSTEventSource_JunkItemFound_Event;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const JunkItemFound::Event* event, BSTEventSource_JunkItemFound_Event* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class BSTEventSource_JunkItemFound_Event {
public:
    BSSpinLock mLock;
    BSTArray<UnknownSink*> pSinksA;
    BSTArray<UnknownSink*> pPendingRegistersA;
    BSTArray<UnknownSink*> pPendingUnregistersA;
    int8_t cNotifying;

    void BSTEventSource_JunkItemFound_Event_Notify(const JunkItemFound::Event* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void BSTEventSource_JunkItemFound_Event::BSTEventSource_JunkItemFound_Event_Notify(const JunkItemFound::Event* arEvent)
{
    BSSpinLock_Lock(&mLock, nullptr);
    if (!cNotifying && pPendingRegistersA.size) {
        for (auto& sink : pPendingRegistersA) {
            if (pSinksA.GetItemIndex(sink) == (uint32_t)-1) {
                pSinksA.Add(sink);
            }
        }
        pPendingRegistersA.Clear();
    }
    ++cNotifying;
    for (auto& sink : pSinksA) {
        if (!pPendingUnregistersA.size || pPendingUnregistersA.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--cNotifying && pPendingUnregistersA.size) {
        for (auto& sink : pPendingUnregistersA) {
            uint32_t index = pSinksA.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                pSinksA.RemoveFast(index);
            }
        }
        pPendingUnregistersA.Clear();
    }
    mLock.Unlock();
}
}   // namespace ns_BSTEventSource_JunkItemFound_Event_Notify

// @f4 0x140ee88f0  bscore/bstevent.h:207
namespace ns_BSTEventSource_LevelIncrease_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

namespace LevelIncrease {
class Event;
}
class BSTEventSource_LevelIncrease_Event;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const LevelIncrease::Event* event, BSTEventSource_LevelIncrease_Event* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class BSTEventSource_LevelIncrease_Event {
public:
    BSSpinLock mLock;
    BSTArray<UnknownSink*> pSinksA;
    BSTArray<UnknownSink*> pPendingRegistersA;
    BSTArray<UnknownSink*> pPendingUnregistersA;
    int8_t cNotifying;

    void BSTEventSource_LevelIncrease_Event_Notify(const LevelIncrease::Event* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void BSTEventSource_LevelIncrease_Event::BSTEventSource_LevelIncrease_Event_Notify(const LevelIncrease::Event* arEvent)
{
    BSSpinLock_Lock(&mLock, nullptr);
    if (!cNotifying && pPendingRegistersA.size) {
        for (auto& sink : pPendingRegistersA) {
            if (pSinksA.GetItemIndex(sink) == (uint32_t)-1) {
                pSinksA.Add(sink);
            }
        }
        pPendingRegistersA.Clear();
    }
    ++cNotifying;
    for (auto& sink : pSinksA) {
        if (!pPendingUnregistersA.size || pPendingUnregistersA.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--cNotifying && pPendingUnregistersA.size) {
        for (auto& sink : pPendingUnregistersA) {
            uint32_t index = pSinksA.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                pSinksA.RemoveFast(index);
            }
        }
        pPendingUnregistersA.Clear();
    }
    mLock.Unlock();
}
}   // namespace ns_BSTEventSource_LevelIncrease_Event_Notify

// @f4 0x140ee8bf0  bscore/bstevent.h:207
namespace ns_BSTEventSource_LocationMarkerArrayUpdate_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

namespace LocationMarkerArrayUpdate {
class Event;
}
class BSTEventSource_LocationMarkerArrayUpdate_Event;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const LocationMarkerArrayUpdate::Event* event, BSTEventSource_LocationMarkerArrayUpdate_Event* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class BSTEventSource_LocationMarkerArrayUpdate_Event {
public:
    BSSpinLock mLock;
    BSTArray<UnknownSink*> pSinksA;
    BSTArray<UnknownSink*> pPendingRegistersA;
    BSTArray<UnknownSink*> pPendingUnregistersA;
    int8_t cNotifying;

    void BSTEventSource_LocationMarkerArrayUpdate_Event_Notify(const LocationMarkerArrayUpdate::Event* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void BSTEventSource_LocationMarkerArrayUpdate_Event::BSTEventSource_LocationMarkerArrayUpdate_Event_Notify(const LocationMarkerArrayUpdate::Event* arEvent)
{
    BSSpinLock_Lock(&mLock, nullptr);
    if (!cNotifying && pPendingRegistersA.size) {
        for (auto& sink : pPendingRegistersA) {
            if (pSinksA.GetItemIndex(sink) == (uint32_t)-1) {
                pSinksA.Add(sink);
            }
        }
        pPendingRegistersA.Clear();
    }
    ++cNotifying;
    for (auto& sink : pSinksA) {
        if (!pPendingUnregistersA.size || pPendingUnregistersA.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--cNotifying && pPendingUnregistersA.size) {
        for (auto& sink : pPendingUnregistersA) {
            uint32_t index = pSinksA.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                pSinksA.RemoveFast(index);
            }
        }
        pPendingUnregistersA.Clear();
    }
    mLock.Unlock();
}
}   // namespace ns_BSTEventSource_LocationMarkerArrayUpdate_Event_Notify

// @f4 0x140ee8ef0  bscore/bstevent.h:207
namespace ns_BSTEventSource_MineDisarmed_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

namespace MineDisarmed {
class Event;
}
class BSTEventSource_MineDisarmed_Event;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const MineDisarmed::Event* event, BSTEventSource_MineDisarmed_Event* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class BSTEventSource_MineDisarmed_Event {
public:
    BSSpinLock mLock;
    BSTArray<UnknownSink*> pSinksA;
    BSTArray<UnknownSink*> pPendingRegistersA;
    BSTArray<UnknownSink*> pPendingUnregistersA;
    int8_t cNotifying;

    void BSTEventSource_MineDisarmed_Event_Notify(const MineDisarmed::Event* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void BSTEventSource_MineDisarmed_Event::BSTEventSource_MineDisarmed_Event_Notify(const MineDisarmed::Event* arEvent)
{
    BSSpinLock_Lock(&mLock, nullptr);
    if (!cNotifying && pPendingRegistersA.size) {
        for (auto& sink : pPendingRegistersA) {
            if (pSinksA.GetItemIndex(sink) == (uint32_t)-1) {
                pSinksA.Add(sink);
            }
        }
        pPendingRegistersA.Clear();
    }
    ++cNotifying;
    for (auto& sink : pSinksA) {
        if (!pPendingUnregistersA.size || pPendingUnregistersA.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--cNotifying && pPendingUnregistersA.size) {
        for (auto& sink : pPendingUnregistersA) {
            uint32_t index = pSinksA.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                pSinksA.RemoveFast(index);
            }
        }
        pPendingUnregistersA.Clear();
    }
    mLock.Unlock();
}
}   // namespace ns_BSTEventSource_MineDisarmed_Event_Notify

// @f4 0x140ee91f0  bscore/bstevent.h:207
namespace ns_BSTEventSource_MysteriousStrangerVisits_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

namespace MysteriousStrangerVisits {
class Event;
}
class BSTEventSource_MysteriousStrangerVisits_Event;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const MysteriousStrangerVisits::Event* event, BSTEventSource_MysteriousStrangerVisits_Event* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class BSTEventSource_MysteriousStrangerVisits_Event {
public:
    BSSpinLock mLock;
    BSTArray<UnknownSink*> pSinksA;
    BSTArray<UnknownSink*> pPendingRegistersA;
    BSTArray<UnknownSink*> pPendingUnregistersA;
    int8_t cNotifying;

    void BSTEventSource_MysteriousStrangerVisits_Event_Notify(const MysteriousStrangerVisits::Event* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void BSTEventSource_MysteriousStrangerVisits_Event::BSTEventSource_MysteriousStrangerVisits_Event_Notify(const MysteriousStrangerVisits::Event* arEvent)
{
    BSSpinLock_Lock(&mLock, nullptr);
    if (!cNotifying && pPendingRegistersA.size) {
        for (auto& sink : pPendingRegistersA) {
            if (pSinksA.GetItemIndex(sink) == (uint32_t)-1) {
                pSinksA.Add(sink);
            }
        }
        pPendingRegistersA.Clear();
    }
    ++cNotifying;
    for (auto& sink : pSinksA) {
        if (!pPendingUnregistersA.size || pPendingUnregistersA.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--cNotifying && pPendingUnregistersA.size) {
        for (auto& sink : pPendingUnregistersA) {
            uint32_t index = pSinksA.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                pSinksA.RemoveFast(index);
            }
        }
        pPendingUnregistersA.Clear();
    }
    mLock.Unlock();
}
}   // namespace ns_BSTEventSource_MysteriousStrangerVisits_Event_Notify

// @f4 0x140ee94f0  bscore/bstevent.h:207
namespace ns_BSTEventSource_PlayerActiveEffectChanged_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

namespace PlayerActiveEffectChanged {
class Event;
}
class BSTEventSource_PlayerActiveEffectChanged_Event;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const PlayerActiveEffectChanged::Event* event, BSTEventSource_PlayerActiveEffectChanged_Event* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class BSTEventSource_PlayerActiveEffectChanged_Event {
public:
    BSSpinLock mLock;
    BSTArray<UnknownSink*> pSinksA;
    BSTArray<UnknownSink*> pPendingRegistersA;
    BSTArray<UnknownSink*> pPendingUnregistersA;
    int8_t cNotifying;

    void BSTEventSource_PlayerActiveEffectChanged_Event_Notify(const PlayerActiveEffectChanged::Event* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void BSTEventSource_PlayerActiveEffectChanged_Event::BSTEventSource_PlayerActiveEffectChanged_Event_Notify(const PlayerActiveEffectChanged::Event* arEvent)
{
    BSSpinLock_Lock(&mLock, nullptr);
    if (!cNotifying && pPendingRegistersA.size) {
        for (auto& sink : pPendingRegistersA) {
            if (pSinksA.GetItemIndex(sink) == (uint32_t)-1) {
                pSinksA.Add(sink);
            }
        }
        pPendingRegistersA.Clear();
    }
    ++cNotifying;
    for (auto& sink : pSinksA) {
        if (!pPendingUnregistersA.size || pPendingUnregistersA.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--cNotifying && pPendingUnregistersA.size) {
        for (auto& sink : pPendingUnregistersA) {
            uint32_t index = pSinksA.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                pSinksA.RemoveFast(index);
            }
        }
        pPendingUnregistersA.Clear();
    }
    mLock.Unlock();
}
}   // namespace ns_BSTEventSource_PlayerActiveEffectChanged_Event_Notify

// @f4 0x140ee97f0  bscore/bstevent.h:207
namespace ns_BSTEventSource_PlayerAddicted_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

namespace PlayerAddicted {
class Event;
}
class BSTEventSource_PlayerAddicted_Event;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const PlayerAddicted::Event* event, BSTEventSource_PlayerAddicted_Event* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class BSTEventSource_PlayerAddicted_Event {
public:
    BSSpinLock mLock;
    BSTArray<UnknownSink*> pSinksA;
    BSTArray<UnknownSink*> pPendingRegistersA;
    BSTArray<UnknownSink*> pPendingUnregistersA;
    int8_t cNotifying;

    void BSTEventSource_PlayerAddicted_Event_Notify(const PlayerAddicted::Event* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void BSTEventSource_PlayerAddicted_Event::BSTEventSource_PlayerAddicted_Event_Notify(const PlayerAddicted::Event* arEvent)
{
    BSSpinLock_Lock(&mLock, nullptr);
    if (!cNotifying && pPendingRegistersA.size) {
        for (auto& sink : pPendingRegistersA) {
            if (pSinksA.GetItemIndex(sink) == (uint32_t)-1) {
                pSinksA.Add(sink);
            }
        }
        pPendingRegistersA.Clear();
    }
    ++cNotifying;
    for (auto& sink : pSinksA) {
        if (!pPendingUnregistersA.size || pPendingUnregistersA.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--cNotifying && pPendingUnregistersA.size) {
        for (auto& sink : pPendingUnregistersA) {
            uint32_t index = pSinksA.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                pSinksA.RemoveFast(index);
            }
        }
        pPendingUnregistersA.Clear();
    }
    mLock.Unlock();
}
}   // namespace ns_BSTEventSource_PlayerAddicted_Event_Notify

// @f4 0x140ee9af0  bscore/bstevent.h:207
namespace ns_BSTEventSource_PlayerCharacterQuestEvent_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

namespace PlayerCharacterQuestEvent {
class Event;
}
class BSTEventSource_PlayerCharacterQuestEvent_Event;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const PlayerCharacterQuestEvent::Event* event, BSTEventSource_PlayerCharacterQuestEvent_Event* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class BSTEventSource_PlayerCharacterQuestEvent_Event {
public:
    BSSpinLock mLock;
    BSTArray<UnknownSink*> pSinksA;
    BSTArray<UnknownSink*> pPendingRegistersA;
    BSTArray<UnknownSink*> pPendingUnregistersA;
    int8_t cNotifying;

    void BSTEventSource_PlayerCharacterQuestEvent_Event_Notify(const PlayerCharacterQuestEvent::Event* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void BSTEventSource_PlayerCharacterQuestEvent_Event::BSTEventSource_PlayerCharacterQuestEvent_Event_Notify(const PlayerCharacterQuestEvent::Event* arEvent)
{
    BSSpinLock_Lock(&mLock, nullptr);
    if (!cNotifying && pPendingRegistersA.size) {
        for (auto& sink : pPendingRegistersA) {
            if (pSinksA.GetItemIndex(sink) == (uint32_t)-1) {
                pSinksA.Add(sink);
            }
        }
        pPendingRegistersA.Clear();
    }
    ++cNotifying;
    for (auto& sink : pSinksA) {
        if (!pPendingUnregistersA.size || pPendingUnregistersA.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--cNotifying && pPendingUnregistersA.size) {
        for (auto& sink : pPendingUnregistersA) {
            uint32_t index = pSinksA.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                pSinksA.RemoveFast(index);
            }
        }
        pPendingUnregistersA.Clear();
    }
    mLock.Unlock();
}
}   // namespace ns_BSTEventSource_PlayerCharacterQuestEvent_Event_Notify

// @f4 0x140ee9df0  bscore/bstevent.h:207
namespace ns_BSTEventSource_PlayerDifficultySettingChanged_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

namespace PlayerDifficultySettingChanged {
class Event;
}
class BSTEventSource_PlayerDifficultySettingChanged_Event;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const PlayerDifficultySettingChanged::Event* event, BSTEventSource_PlayerDifficultySettingChanged_Event* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class BSTEventSource_PlayerDifficultySettingChanged_Event {
public:
    BSSpinLock mLock;
    BSTArray<UnknownSink*> pSinksA;
    BSTArray<UnknownSink*> pPendingRegistersA;
    BSTArray<UnknownSink*> pPendingUnregistersA;
    int8_t cNotifying;

    void BSTEventSource_PlayerDifficultySettingChanged_Event_Notify(const PlayerDifficultySettingChanged::Event* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void BSTEventSource_PlayerDifficultySettingChanged_Event::BSTEventSource_PlayerDifficultySettingChanged_Event_Notify(const PlayerDifficultySettingChanged::Event* arEvent)
{
    BSSpinLock_Lock(&mLock, nullptr);
    if (!cNotifying && pPendingRegistersA.size) {
        for (auto& sink : pPendingRegistersA) {
            if (pSinksA.GetItemIndex(sink) == (uint32_t)-1) {
                pSinksA.Add(sink);
            }
        }
        pPendingRegistersA.Clear();
    }
    ++cNotifying;
    for (auto& sink : pSinksA) {
        if (!pPendingUnregistersA.size || pPendingUnregistersA.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--cNotifying && pPendingUnregistersA.size) {
        for (auto& sink : pPendingUnregistersA) {
            uint32_t index = pSinksA.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                pSinksA.RemoveFast(index);
            }
        }
        pPendingUnregistersA.Clear();
    }
    mLock.Unlock();
}
}   // namespace ns_BSTEventSource_PlayerDifficultySettingChanged_Event_Notify

// @f4 0x140eea0f0  bscore/bstevent.h:207
namespace ns_BSTEventSource_PlayerInDialogueChanged_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

namespace PlayerInDialogueChanged {
class Event;
}
class BSTEventSource_PlayerInDialogueChanged_Event;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const PlayerInDialogueChanged::Event* event, BSTEventSource_PlayerInDialogueChanged_Event* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class BSTEventSource_PlayerInDialogueChanged_Event {
public:
    BSSpinLock mLock;
    BSTArray<UnknownSink*> pSinksA;
    BSTArray<UnknownSink*> pPendingRegistersA;
    BSTArray<UnknownSink*> pPendingUnregistersA;
    int8_t cNotifying;

    void BSTEventSource_PlayerInDialogueChanged_Event_Notify(const PlayerInDialogueChanged::Event* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void BSTEventSource_PlayerInDialogueChanged_Event::BSTEventSource_PlayerInDialogueChanged_Event_Notify(const PlayerInDialogueChanged::Event* arEvent)
{
    BSSpinLock_Lock(&mLock, nullptr);
    if (!cNotifying && pPendingRegistersA.size) {
        for (auto& sink : pPendingRegistersA) {
            if (pSinksA.GetItemIndex(sink) == (uint32_t)-1) {
                pSinksA.Add(sink);
            }
        }
        pPendingRegistersA.Clear();
    }
    ++cNotifying;
    for (auto& sink : pSinksA) {
        if (!pPendingUnregistersA.size || pPendingUnregistersA.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--cNotifying && pPendingUnregistersA.size) {
        for (auto& sink : pPendingUnregistersA) {
            uint32_t index = pSinksA.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                pSinksA.RemoveFast(index);
            }
        }
        pPendingUnregistersA.Clear();
    }
    mLock.Unlock();
}
}   // namespace ns_BSTEventSource_PlayerInDialogueChanged_Event_Notify

// @f4 0x140eea3f0  bscore/bstevent.h:207
namespace ns_BSTEventSource_PlayerLifeStateChanged_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

namespace PlayerLifeStateChanged {
class Event;
}
class BSTEventSource_PlayerLifeStateChanged_Event;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const PlayerLifeStateChanged::Event* event, BSTEventSource_PlayerLifeStateChanged_Event* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class BSTEventSource_PlayerLifeStateChanged_Event {
public:
    BSSpinLock mLock;
    BSTArray<UnknownSink*> pSinksA;
    BSTArray<UnknownSink*> pPendingRegistersA;
    BSTArray<UnknownSink*> pPendingUnregistersA;
    int8_t cNotifying;

    void BSTEventSource_PlayerLifeStateChanged_Event_Notify(const PlayerLifeStateChanged::Event* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void BSTEventSource_PlayerLifeStateChanged_Event::BSTEventSource_PlayerLifeStateChanged_Event_Notify(const PlayerLifeStateChanged::Event* arEvent)
{
    BSSpinLock_Lock(&mLock, nullptr);
    if (!cNotifying && pPendingRegistersA.size) {
        for (auto& sink : pPendingRegistersA) {
            if (pSinksA.GetItemIndex(sink) == (uint32_t)-1) {
                pSinksA.Add(sink);
            }
        }
        pPendingRegistersA.Clear();
    }
    ++cNotifying;
    for (auto& sink : pSinksA) {
        if (!pPendingUnregistersA.size || pPendingUnregistersA.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--cNotifying && pPendingUnregistersA.size) {
        for (auto& sink : pPendingUnregistersA) {
            uint32_t index = pSinksA.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                pSinksA.RemoveFast(index);
            }
        }
        pPendingUnregistersA.Clear();
    }
    mLock.Unlock();
}
}   // namespace ns_BSTEventSource_PlayerLifeStateChanged_Event_Notify

// @f4 0x140eea6f0  bscore/bstevent.h:207
namespace ns_BSTEventSource_PoisonedWeapon_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

namespace PoisonedWeapon {
class Event;
}
class BSTEventSource_PoisonedWeapon_Event;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const PoisonedWeapon::Event* event, BSTEventSource_PoisonedWeapon_Event* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class BSTEventSource_PoisonedWeapon_Event {
public:
    BSSpinLock mLock;
    BSTArray<UnknownSink*> pSinksA;
    BSTArray<UnknownSink*> pPendingRegistersA;
    BSTArray<UnknownSink*> pPendingUnregistersA;
    int8_t cNotifying;

    void BSTEventSource_PoisonedWeapon_Event_Notify(const PoisonedWeapon::Event* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void BSTEventSource_PoisonedWeapon_Event::BSTEventSource_PoisonedWeapon_Event_Notify(const PoisonedWeapon::Event* arEvent)
{
    BSSpinLock_Lock(&mLock, nullptr);
    if (!cNotifying && pPendingRegistersA.size) {
        for (auto& sink : pPendingRegistersA) {
            if (pSinksA.GetItemIndex(sink) == (uint32_t)-1) {
                pSinksA.Add(sink);
            }
        }
        pPendingRegistersA.Clear();
    }
    ++cNotifying;
    for (auto& sink : pSinksA) {
        if (!pPendingUnregistersA.size || pPendingUnregistersA.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--cNotifying && pPendingUnregistersA.size) {
        for (auto& sink : pPendingUnregistersA) {
            uint32_t index = pSinksA.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                pSinksA.RemoveFast(index);
            }
        }
        pPendingUnregistersA.Clear();
    }
    mLock.Unlock();
}
}   // namespace ns_BSTEventSource_PoisonedWeapon_Event_Notify

// @f4 0x140eea9f0  bscore/bstevent.h:207
namespace ns_BSTEventSource_RelationshipChange_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

namespace RelationshipChange {
class Event;
}
class BSTEventSource_RelationshipChange_Event;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const RelationshipChange::Event* event, BSTEventSource_RelationshipChange_Event* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class BSTEventSource_RelationshipChange_Event {
public:
    BSSpinLock mLock;
    BSTArray<UnknownSink*> pSinksA;
    BSTArray<UnknownSink*> pPendingRegistersA;
    BSTArray<UnknownSink*> pPendingUnregistersA;
    int8_t cNotifying;

    void BSTEventSource_RelationshipChange_Event_Notify(const RelationshipChange::Event* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void BSTEventSource_RelationshipChange_Event::BSTEventSource_RelationshipChange_Event_Notify(const RelationshipChange::Event* arEvent)
{
    BSSpinLock_Lock(&mLock, nullptr);
    if (!cNotifying && pPendingRegistersA.size) {
        for (auto& sink : pPendingRegistersA) {
            if (pSinksA.GetItemIndex(sink) == (uint32_t)-1) {
                pSinksA.Add(sink);
            }
        }
        pPendingRegistersA.Clear();
    }
    ++cNotifying;
    for (auto& sink : pSinksA) {
        if (!pPendingUnregistersA.size || pPendingUnregistersA.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--cNotifying && pPendingUnregistersA.size) {
        for (auto& sink : pPendingUnregistersA) {
            uint32_t index = pSinksA.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                pSinksA.RemoveFast(index);
            }
        }
        pPendingUnregistersA.Clear();
    }
    mLock.Unlock();
}
}   // namespace ns_BSTEventSource_RelationshipChange_Event_Notify

// @f4 0x140eeacf0  bscore/bstevent.h:207
namespace ns_BSTEventSource_RicochetHit_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

namespace RicochetHit {
class Event;
}
class BSTEventSource_RicochetHit_Event;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const RicochetHit::Event* event, BSTEventSource_RicochetHit_Event* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class BSTEventSource_RicochetHit_Event {
public:
    BSSpinLock mLock;
    BSTArray<UnknownSink*> pSinksA;
    BSTArray<UnknownSink*> pPendingRegistersA;
    BSTArray<UnknownSink*> pPendingUnregistersA;
    int8_t cNotifying;

    void BSTEventSource_RicochetHit_Event_Notify(const RicochetHit::Event* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void BSTEventSource_RicochetHit_Event::BSTEventSource_RicochetHit_Event_Notify(const RicochetHit::Event* arEvent)
{
    BSSpinLock_Lock(&mLock, nullptr);
    if (!cNotifying && pPendingRegistersA.size) {
        for (auto& sink : pPendingRegistersA) {
            if (pSinksA.GetItemIndex(sink) == (uint32_t)-1) {
                pSinksA.Add(sink);
            }
        }
        pPendingRegistersA.Clear();
    }
    ++cNotifying;
    for (auto& sink : pSinksA) {
        if (!pPendingUnregistersA.size || pPendingUnregistersA.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--cNotifying && pPendingUnregistersA.size) {
        for (auto& sink : pPendingUnregistersA) {
            uint32_t index = pSinksA.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                pSinksA.RemoveFast(index);
            }
        }
        pPendingUnregistersA.Clear();
    }
    mLock.Unlock();
}
}   // namespace ns_BSTEventSource_RicochetHit_Event_Notify

// @f4 0x140eeaff0  bscore/bstevent.h:207
namespace ns_BSTEventSource_SandmanKill_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

namespace SandmanKill {
class Event;
}
class BSTEventSource_SandmanKill_Event;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const SandmanKill::Event* event, BSTEventSource_SandmanKill_Event* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class BSTEventSource_SandmanKill_Event {
public:
    BSSpinLock mLock;
    BSTArray<UnknownSink*> pSinksA;
    BSTArray<UnknownSink*> pPendingRegistersA;
    BSTArray<UnknownSink*> pPendingUnregistersA;
    int8_t cNotifying;

    void BSTEventSource_SandmanKill_Event_Notify(const SandmanKill::Event* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void BSTEventSource_SandmanKill_Event::BSTEventSource_SandmanKill_Event_Notify(const SandmanKill::Event* arEvent)
{
    BSSpinLock_Lock(&mLock, nullptr);
    if (!cNotifying && pPendingRegistersA.size) {
        for (auto& sink : pPendingRegistersA) {
            if (pSinksA.GetItemIndex(sink) == (uint32_t)-1) {
                pSinksA.Add(sink);
            }
        }
        pPendingRegistersA.Clear();
    }
    ++cNotifying;
    for (auto& sink : pSinksA) {
        if (!pPendingUnregistersA.size || pPendingUnregistersA.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--cNotifying && pPendingUnregistersA.size) {
        for (auto& sink : pPendingUnregistersA) {
            uint32_t index = pSinksA.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                pSinksA.RemoveFast(index);
            }
        }
        pPendingUnregistersA.Clear();
    }
    mLock.Unlock();
}
}   // namespace ns_BSTEventSource_SandmanKill_Event_Notify

// @f4 0x140eeb2f0  bscore/bstevent.h:207
namespace ns_BSTEventSource_SpeechChallengeSucceeded_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

namespace SpeechChallengeSucceeded {
class Event;
}
class BSTEventSource_SpeechChallengeSucceeded_Event;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const SpeechChallengeSucceeded::Event* event, BSTEventSource_SpeechChallengeSucceeded_Event* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class BSTEventSource_SpeechChallengeSucceeded_Event {
public:
    BSSpinLock mLock;
    BSTArray<UnknownSink*> pSinksA;
    BSTArray<UnknownSink*> pPendingRegistersA;
    BSTArray<UnknownSink*> pPendingUnregistersA;
    int8_t cNotifying;

    void BSTEventSource_SpeechChallengeSucceeded_Event_Notify(const SpeechChallengeSucceeded::Event* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void BSTEventSource_SpeechChallengeSucceeded_Event::BSTEventSource_SpeechChallengeSucceeded_Event_Notify(const SpeechChallengeSucceeded::Event* arEvent)
{
    BSSpinLock_Lock(&mLock, nullptr);
    if (!cNotifying && pPendingRegistersA.size) {
        for (auto& sink : pPendingRegistersA) {
            if (pSinksA.GetItemIndex(sink) == (uint32_t)-1) {
                pSinksA.Add(sink);
            }
        }
        pPendingRegistersA.Clear();
    }
    ++cNotifying;
    for (auto& sink : pSinksA) {
        if (!pPendingUnregistersA.size || pPendingUnregistersA.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--cNotifying && pPendingUnregistersA.size) {
        for (auto& sink : pPendingUnregistersA) {
            uint32_t index = pSinksA.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                pSinksA.RemoveFast(index);
            }
        }
        pPendingUnregistersA.Clear();
    }
    mLock.Unlock();
}
}   // namespace ns_BSTEventSource_SpeechChallengeSucceeded_Event_Notify

// @f4 0x140eeb5f0  bscore/bstevent.h:207
namespace ns_BSTEventSource_TerminalHacked_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

namespace TerminalHacked {
class Event;
}
class BSTEventSource_TerminalHacked_Event;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const TerminalHacked::Event* event, BSTEventSource_TerminalHacked_Event* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class BSTEventSource_TerminalHacked_Event {
public:
    BSSpinLock mLock;
    BSTArray<UnknownSink*> pSinksA;
    BSTArray<UnknownSink*> pPendingRegistersA;
    BSTArray<UnknownSink*> pPendingUnregistersA;
    int8_t cNotifying;

    void BSTEventSource_TerminalHacked_Event_Notify(const TerminalHacked::Event* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void BSTEventSource_TerminalHacked_Event::BSTEventSource_TerminalHacked_Event_Notify(const TerminalHacked::Event* arEvent)
{
    BSSpinLock_Lock(&mLock, nullptr);
    if (!cNotifying && pPendingRegistersA.size) {
        for (auto& sink : pPendingRegistersA) {
            if (pSinksA.GetItemIndex(sink) == (uint32_t)-1) {
                pSinksA.Add(sink);
            }
        }
        pPendingRegistersA.Clear();
    }
    ++cNotifying;
    for (auto& sink : pSinksA) {
        if (!pPendingUnregistersA.size || pPendingUnregistersA.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--cNotifying && pPendingUnregistersA.size) {
        for (auto& sink : pPendingUnregistersA) {
            uint32_t index = pSinksA.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                pSinksA.RemoveFast(index);
            }
        }
        pPendingUnregistersA.Clear();
    }
    mLock.Unlock();
}
}   // namespace ns_BSTEventSource_TerminalHacked_Event_Notify

// @f4 0x140eeb8f0  bscore/bstevent.h:207
namespace ns_BSTEventSource_TravelMarkerStateChange_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

namespace TravelMarkerStateChange {
class Event;
}
class BSTEventSource_TravelMarkerStateChange_Event;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const TravelMarkerStateChange::Event* event, BSTEventSource_TravelMarkerStateChange_Event* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class BSTEventSource_TravelMarkerStateChange_Event {
public:
    BSSpinLock mLock;
    BSTArray<UnknownSink*> pSinksA;
    BSTArray<UnknownSink*> pPendingRegistersA;
    BSTArray<UnknownSink*> pPendingUnregistersA;
    int8_t cNotifying;

    void BSTEventSource_TravelMarkerStateChange_Event_Notify(const TravelMarkerStateChange::Event* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void BSTEventSource_TravelMarkerStateChange_Event::BSTEventSource_TravelMarkerStateChange_Event_Notify(const TravelMarkerStateChange::Event* arEvent)
{
    BSSpinLock_Lock(&mLock, nullptr);
    if (!cNotifying && pPendingRegistersA.size) {
        for (auto& sink : pPendingRegistersA) {
            if (pSinksA.GetItemIndex(sink) == (uint32_t)-1) {
                pSinksA.Add(sink);
            }
        }
        pPendingRegistersA.Clear();
    }
    ++cNotifying;
    for (auto& sink : pSinksA) {
        if (!pPendingUnregistersA.size || pPendingUnregistersA.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--cNotifying && pPendingUnregistersA.size) {
        for (auto& sink : pPendingUnregistersA) {
            uint32_t index = pSinksA.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                pSinksA.RemoveFast(index);
            }
        }
        pPendingUnregistersA.Clear();
    }
    mLock.Unlock();
}
}   // namespace ns_BSTEventSource_TravelMarkerStateChange_Event_Notify

// @f4 0x140eebbf0  bscore/bstevent.h:207
namespace ns_BSTEventSource_WeaponAttack_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

namespace WeaponAttack {
class Event;
}
class BSTEventSource_WeaponAttack_Event;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const WeaponAttack::Event* event, BSTEventSource_WeaponAttack_Event* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class BSTEventSource_WeaponAttack_Event {
public:
    BSSpinLock mLock;
    BSTArray<UnknownSink*> pSinksA;
    BSTArray<UnknownSink*> pPendingRegistersA;
    BSTArray<UnknownSink*> pPendingUnregistersA;
    int8_t cNotifying;

    void BSTEventSource_WeaponAttack_Event_Notify(const WeaponAttack::Event* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void BSTEventSource_WeaponAttack_Event::BSTEventSource_WeaponAttack_Event_Notify(const WeaponAttack::Event* arEvent)
{
    BSSpinLock_Lock(&mLock, nullptr);
    if (!cNotifying && pPendingRegistersA.size) {
        for (auto& sink : pPendingRegistersA) {
            if (pSinksA.GetItemIndex(sink) == (uint32_t)-1) {
                pSinksA.Add(sink);
            }
        }
        pPendingRegistersA.Clear();
    }
    ++cNotifying;
    for (auto& sink : pSinksA) {
        if (!pPendingUnregistersA.size || pPendingUnregistersA.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--cNotifying && pPendingUnregistersA.size) {
        for (auto& sink : pPendingUnregistersA) {
            uint32_t index = pSinksA.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                pSinksA.RemoveFast(index);
            }
        }
        pPendingUnregistersA.Clear();
    }
    mLock.Unlock();
}
}   // namespace ns_BSTEventSource_WeaponAttack_Event_Notify

// @f4 0x140eebef0  bscore/bstevent.h:207
namespace ns_BSTEventSource_PerkPointIncreaseEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class PerkPointIncreaseEvent;
class BSTEventSource_PerkPointIncreaseEvent;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const PerkPointIncreaseEvent* event, BSTEventSource_PerkPointIncreaseEvent* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class BSTEventSource_PerkPointIncreaseEvent {
public:
    BSSpinLock mLock;
    BSTArray<UnknownSink*> pSinksA;
    BSTArray<UnknownSink*> pPendingRegistersA;
    BSTArray<UnknownSink*> pPendingUnregistersA;
    int8_t cNotifying;

    void BSTEventSource_PerkPointIncreaseEvent_Notify(const PerkPointIncreaseEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void BSTEventSource_PerkPointIncreaseEvent::BSTEventSource_PerkPointIncreaseEvent_Notify(const PerkPointIncreaseEvent* arEvent)
{
    BSSpinLock_Lock(&mLock, nullptr);
    if (!cNotifying && pPendingRegistersA.size) {
        for (auto& sink : pPendingRegistersA) {
            if (pSinksA.GetItemIndex(sink) == (uint32_t)-1) {
                pSinksA.Add(sink);
            }
        }
        pPendingRegistersA.Clear();
    }
    ++cNotifying;
    for (auto& sink : pSinksA) {
        if (!pPendingUnregistersA.size || pPendingUnregistersA.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--cNotifying && pPendingUnregistersA.size) {
        for (auto& sink : pPendingUnregistersA) {
            uint32_t index = pSinksA.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                pSinksA.RemoveFast(index);
            }
        }
        pPendingUnregistersA.Clear();
    }
    mLock.Unlock();
}
}   // namespace ns_BSTEventSource_PerkPointIncreaseEvent_Notify

// @f4 0x140eec1f0  bscore/bstevent.h:207
namespace ns_BSTEventSource_PositionPlayerEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class PositionPlayerEvent;
class BSTEventSource_PositionPlayerEvent;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const PositionPlayerEvent* event, BSTEventSource_PositionPlayerEvent* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class BSTEventSource_PositionPlayerEvent {
public:
    BSSpinLock mLock;
    BSTArray<UnknownSink*> pSinksA;
    BSTArray<UnknownSink*> pPendingRegistersA;
    BSTArray<UnknownSink*> pPendingUnregistersA;
    int8_t cNotifying;

    void BSTEventSource_PositionPlayerEvent_Notify(const PositionPlayerEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void BSTEventSource_PositionPlayerEvent::BSTEventSource_PositionPlayerEvent_Notify(const PositionPlayerEvent* arEvent)
{
    BSSpinLock_Lock(&mLock, nullptr);
    if (!cNotifying && pPendingRegistersA.size) {
        for (auto& sink : pPendingRegistersA) {
            if (pSinksA.GetItemIndex(sink) == (uint32_t)-1) {
                pSinksA.Add(sink);
            }
        }
        pPendingRegistersA.Clear();
    }
    ++cNotifying;
    for (auto& sink : pSinksA) {
        if (!pPendingUnregistersA.size || pPendingUnregistersA.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--cNotifying && pPendingUnregistersA.size) {
        for (auto& sink : pPendingUnregistersA) {
            uint32_t index = pSinksA.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                pSinksA.RemoveFast(index);
            }
        }
        pPendingUnregistersA.Clear();
    }
    mLock.Unlock();
}
}   // namespace ns_BSTEventSource_PositionPlayerEvent_Notify

// @f4 0x140eec4f0  bscore/bstevent.h:207
namespace ns_BSTEventSource_QueueSurvivalBumpDownMessage_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class QueueSurvivalBumpDownMessage;
class BSTEventSource_QueueSurvivalBumpDownMessage;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const QueueSurvivalBumpDownMessage* event, BSTEventSource_QueueSurvivalBumpDownMessage* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class BSTEventSource_QueueSurvivalBumpDownMessage {
public:
    BSSpinLock mLock;
    BSTArray<UnknownSink*> pSinksA;
    BSTArray<UnknownSink*> pPendingRegistersA;
    BSTArray<UnknownSink*> pPendingUnregistersA;
    int8_t cNotifying;

    void BSTEventSource_QueueSurvivalBumpDownMessage_Notify(const QueueSurvivalBumpDownMessage* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void BSTEventSource_QueueSurvivalBumpDownMessage::BSTEventSource_QueueSurvivalBumpDownMessage_Notify(const QueueSurvivalBumpDownMessage* arEvent)
{
    BSSpinLock_Lock(&mLock, nullptr);
    if (!cNotifying && pPendingRegistersA.size) {
        for (auto& sink : pPendingRegistersA) {
            if (pSinksA.GetItemIndex(sink) == (uint32_t)-1) {
                pSinksA.Add(sink);
            }
        }
        pPendingRegistersA.Clear();
    }
    ++cNotifying;
    for (auto& sink : pSinksA) {
        if (!pPendingUnregistersA.size || pPendingUnregistersA.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--cNotifying && pPendingUnregistersA.size) {
        for (auto& sink : pPendingUnregistersA) {
            uint32_t index = pSinksA.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                pSinksA.RemoveFast(index);
            }
        }
        pPendingUnregistersA.Clear();
    }
    mLock.Unlock();
}
}   // namespace ns_BSTEventSource_QueueSurvivalBumpDownMessage_Notify

// @f4 0x140eec7f0  bscore/bstevent.h:207
namespace ns_BSTEventSource_RevertPlayerCharacterEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class RevertPlayerCharacterEvent;
class BSTEventSource_RevertPlayerCharacterEvent;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const RevertPlayerCharacterEvent* event, BSTEventSource_RevertPlayerCharacterEvent* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class BSTEventSource_RevertPlayerCharacterEvent {
public:
    BSSpinLock mLock;
    BSTArray<UnknownSink*> pSinksA;
    BSTArray<UnknownSink*> pPendingRegistersA;
    BSTArray<UnknownSink*> pPendingUnregistersA;
    int8_t cNotifying;

    void BSTEventSource_RevertPlayerCharacterEvent_Notify(const RevertPlayerCharacterEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void BSTEventSource_RevertPlayerCharacterEvent::BSTEventSource_RevertPlayerCharacterEvent_Notify(const RevertPlayerCharacterEvent* arEvent)
{
    BSSpinLock_Lock(&mLock, nullptr);
    if (!cNotifying && pPendingRegistersA.size) {
        for (auto& sink : pPendingRegistersA) {
            if (pSinksA.GetItemIndex(sink) == (uint32_t)-1) {
                pSinksA.Add(sink);
            }
        }
        pPendingRegistersA.Clear();
    }
    ++cNotifying;
    for (auto& sink : pSinksA) {
        if (!pPendingUnregistersA.size || pPendingUnregistersA.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--cNotifying && pPendingUnregistersA.size) {
        for (auto& sink : pPendingUnregistersA) {
            uint32_t index = pSinksA.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                pSinksA.RemoveFast(index);
            }
        }
        pPendingUnregistersA.Clear();
    }
    mLock.Unlock();
}
}   // namespace ns_BSTEventSource_RevertPlayerCharacterEvent_Notify

// @f4 0x140eecaf0  bscore/bstevent.h:207
namespace ns_BSTEventSource_HUDExperienceUpdateEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class HUDExperienceUpdateEvent;
class BSTEventSource_HUDExperienceUpdateEvent;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const HUDExperienceUpdateEvent* event, BSTEventSource_HUDExperienceUpdateEvent* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class BSTEventSource_HUDExperienceUpdateEvent {
public:
    BSSpinLock mLock;
    BSTArray<UnknownSink*> pSinksA;
    BSTArray<UnknownSink*> pPendingRegistersA;
    BSTArray<UnknownSink*> pPendingUnregistersA;
    int8_t cNotifying;

    void BSTEventSource_HUDExperienceUpdateEvent_Notify(const HUDExperienceUpdateEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void BSTEventSource_HUDExperienceUpdateEvent::BSTEventSource_HUDExperienceUpdateEvent_Notify(const HUDExperienceUpdateEvent* arEvent)
{
    BSSpinLock_Lock(&mLock, nullptr);
    if (!cNotifying && pPendingRegistersA.size) {
        for (auto& sink : pPendingRegistersA) {
            if (pSinksA.GetItemIndex(sink) == (uint32_t)-1) {
                pSinksA.Add(sink);
            }
        }
        pPendingRegistersA.Clear();
    }
    ++cNotifying;
    for (auto& sink : pSinksA) {
        if (!pPendingUnregistersA.size || pPendingUnregistersA.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--cNotifying && pPendingUnregistersA.size) {
        for (auto& sink : pPendingUnregistersA) {
            uint32_t index = pSinksA.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                pSinksA.RemoveFast(index);
            }
        }
        pPendingUnregistersA.Clear();
    }
    mLock.Unlock();
}
}   // namespace ns_BSTEventSource_HUDExperienceUpdateEvent_Notify

// @f4 0x140eecdf0  bscore/bstevent.h:207
namespace ns_BSTEventSource_PlayerAutoAimActorEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class PlayerAutoAimActorEvent;
class BSTEventSource_PlayerAutoAimActorEvent;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const PlayerAutoAimActorEvent* event, BSTEventSource_PlayerAutoAimActorEvent* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class BSTEventSource_PlayerAutoAimActorEvent {
public:
    BSSpinLock mLock;
    BSTArray<UnknownSink*> pSinksA;
    BSTArray<UnknownSink*> pPendingRegistersA;
    BSTArray<UnknownSink*> pPendingUnregistersA;
    int8_t cNotifying;

    void BSTEventSource_PlayerAutoAimActorEvent_Notify(const PlayerAutoAimActorEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void BSTEventSource_PlayerAutoAimActorEvent::BSTEventSource_PlayerAutoAimActorEvent_Notify(const PlayerAutoAimActorEvent* arEvent)
{
    BSSpinLock_Lock(&mLock, nullptr);
    if (!cNotifying && pPendingRegistersA.size) {
        for (auto& sink : pPendingRegistersA) {
            if (pSinksA.GetItemIndex(sink) == (uint32_t)-1) {
                pSinksA.Add(sink);
            }
        }
        pPendingRegistersA.Clear();
    }
    ++cNotifying;
    for (auto& sink : pSinksA) {
        if (!pPendingUnregistersA.size || pPendingUnregistersA.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--cNotifying && pPendingUnregistersA.size) {
        for (auto& sink : pPendingUnregistersA) {
            uint32_t index = pSinksA.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                pSinksA.RemoveFast(index);
            }
        }
        pPendingUnregistersA.Clear();
    }
    mLock.Unlock();
}
}   // namespace ns_BSTEventSource_PlayerAutoAimActorEvent_Notify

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
namespace ns_BSTHashMapBase_QContainsKey_SayOnceTimeStampStruct {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_QContainsKeyImpl_SayOnceTimeStampStruct(void*);

void BSTHashMapBase_QContainsKey_SayOnceTimeStampStruct(Object* apArg1)
{
    BSTScatterTableBase_QContainsKeyImpl_SayOnceTimeStampStruct(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_QContainsKey_SayOnceTimeStampStruct

// @f4 0x140eed600  bscore/bsthashmap.h:216
namespace ns_BSTHashMapBase_QContainsKey_VatsEffectTarget {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_QContainsKeyImpl_VatsEffectTarget(void*);

void BSTHashMapBase_QContainsKey_VatsEffectTarget(Object* apArg1)
{
    BSTScatterTableBase_QContainsKeyImpl_VatsEffectTarget(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_QContainsKey_VatsEffectTarget

// @f4 0x140eed610  bscore/BSTScatterTable.h:360
namespace ns_BSTScatterTableKernel_QContainsKey_SayOnceTimeStampStruct {
struct BSTScatterTableEntry_unsigned_int_SayOnceTimeStampStruct
{
    unsigned int Key;
    unsigned int pad04;
    void* value;
    BSTScatterTableEntry_unsigned_int_SayOnceTimeStampStruct* pNext;
};

struct BSTScatterTableKernel
{
    unsigned int pad00;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int pad0C;
    BSTScatterTableEntry_unsigned_int_SayOnceTimeStampStruct* pTerminator;
};

bool BSTScatterTableKernel_QContainsKey_SayOnceTimeStampStruct(BSTScatterTableKernel* table, BSTScatterTableEntry_unsigned_int_SayOnceTimeStampStruct* apTable, unsigned int auiHashValue, const unsigned int* aKey)
{
    BSTScatterTableEntry_unsigned_int_SayOnceTimeStampStruct* found = 0;
    BSTScatterTableEntry_unsigned_int_SayOnceTimeStampStruct* entry;
    if (apTable) {
        entry = &apTable[auiHashValue & (table->uiSize - 1)];
        if (entry && entry->pNext != 0) {
            do {
                if (entry->Key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry && entry != table->pTerminator);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_QContainsKey_SayOnceTimeStampStruct

// @f4 0x140eed670  bscore/BSTScatterTable.h:360
namespace ns_BSTScatterTableKernel_QContainsKey_VatsEffectTarget {
struct BSTScatterTableEntry
{
    unsigned int Key;
    unsigned int pad04;
    void* Value;
    BSTScatterTableEntry* pNext;
};

struct BSTScatterTableKernel
{
    unsigned int pad00;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int pad0C;
    BSTScatterTableEntry* pTerminator;
};

bool BSTScatterTableKernel_QContainsKey_VatsEffectTarget(BSTScatterTableKernel* table, BSTScatterTableEntry* apTable, unsigned int auiHashValue, const layout::BSPointerHandle_TESObjectREFR* aKey)
{
    BSTScatterTableEntry* found = 0;
    BSTScatterTableEntry* entry;
    if (apTable) {
        entry = &apTable[auiHashValue & (table->uiSize - 1)];
        if (entry && entry->pNext != 0) {
            do {
                if (entry->Key == aKey->iBits) {
                    found = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry && entry != table->pTerminator);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_QContainsKey_VatsEffectTarget

// @f4 0x140eed6d0  bscore/BSTScatterTable.h:1138
namespace ns_BSTScatterTableBase_QContainsKeyImpl_SayOnceTimeStampStruct {
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, int unused);

struct BSTScatterTableEntry_unsigned_int_SayOnceTimeStampStruct
{
    unsigned int Key;     // 0x00
    void* value;          // 0x08
    BSTScatterTableEntry_unsigned_int_SayOnceTimeStampStruct* pNext;      // 0x10
};

struct HashTable
{
    unsigned int pad;     // 0x00
    unsigned int capacity; // 0x04
    unsigned int free;    // 0x08
    unsigned int grow;    // 0x0C
    BSTScatterTableEntry_unsigned_int_SayOnceTimeStampStruct* eol;       // 0x10
    void* allocator;      // 0x18
    BSTScatterTableEntry_unsigned_int_SayOnceTimeStampStruct* entries;   // 0x20
};

bool BSTScatterTableBase_QContainsKeyImpl_SayOnceTimeStampStruct(HashTable* table, const unsigned int* aKey)
{
    unsigned int hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    BSTScatterTableEntry_unsigned_int_SayOnceTimeStampStruct* found = 0;
    if (table->entries) {
        BSTScatterTableEntry_unsigned_int_SayOnceTimeStampStruct* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->pNext) {
            do {
                if (entry->Key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->pNext;
                if (!entry)
                    break;
            } while (entry != table->eol);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableBase_QContainsKeyImpl_SayOnceTimeStampStruct

// @f4 0x140eed760  bscore/BSTScatterTable.h:1138
namespace ns_BSTScatterTableBase_QContainsKeyImpl_VatsEffectTarget {
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, int unused);

struct BSTScatterTableEntry
{
    unsigned int Key;     // 0x00
    void* Value;          // 0x08
    BSTScatterTableEntry* pNext;      // 0x10
};

struct HashTable
{
    unsigned int pad;     // 0x00
    unsigned int capacity; // 0x04
    unsigned int free;    // 0x08
    unsigned int grow;    // 0x0C
    BSTScatterTableEntry* eol;       // 0x10
    void* allocator;      // 0x18
    BSTScatterTableEntry* entries;   // 0x20
};

bool BSTScatterTableBase_QContainsKeyImpl_VatsEffectTarget(HashTable* table, const layout::BSPointerHandle_TESObjectREFR* aKey)
{
    unsigned int hash;
    BSCRC32_GenerateCRC_2(&hash, aKey->iBits, 0);
    BSTScatterTableEntry* found = 0;
    if (table->entries) {
        BSTScatterTableEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->pNext) {
            do {
                if (entry->Key == aKey->iBits) {
                    found = entry;
                    break;
                }
                entry = entry->pNext;
                if (!entry)
                    break;
            } while (entry != table->eol);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableBase_QContainsKeyImpl_VatsEffectTarget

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
namespace ns_BSTHashMapBase_QSize_SayOnceTimeStampStruct {
struct BSTHashMapBase {
    char m_pad_0x0[0xc];
    int uiSize;
    int uiFree;
};
int BSTHashMapBase_QSize_SayOnceTimeStampStruct(BSTHashMapBase* self) { return self->uiSize - self->uiFree; }
}   // namespace ns_BSTHashMapBase_QSize_SayOnceTimeStampStruct

// @f4 0x140eedaa0  bscore/bsthashmap.h:309
namespace ns_BSTHashMapBase_QSize_TESBoundObject_uint {
struct BSTHashMapBase {
    char m_pad_0x0[0xc];
    int uiSize;
    int uiFree;
};
int BSTHashMapBase_QSize_TESBoundObject_uint(BSTHashMapBase* self) { return self->uiSize - self->uiFree; }
}   // namespace ns_BSTHashMapBase_QSize_TESBoundObject_uint

// @f4 0x140eedab0  bscore/bsthashmap.h:309
namespace ns_BSTHashMapBase_QSize_CrimeGoldStruct {
struct BSTHashMapBase {
    char m_pad_0x0[0xc];
    int uiSize;
    int uiFree;
};
int BSTHashMapBase_QSize_CrimeGoldStruct(BSTHashMapBase* self) { return self->uiSize - self->uiFree; }
}   // namespace ns_BSTHashMapBase_QSize_CrimeGoldStruct

// @f4 0x140eedac0  bscore/bsthashmap.h:309
namespace ns_BSTHashMapBase_QSize_FriendshipFactionsStruct {
struct BSTHashMapBase {
    char m_pad_0x0[0xc];
    int uiSize;
    int uiFree;
};
int BSTHashMapBase_QSize_FriendshipFactionsStruct(BSTHashMapBase* self) { return self->uiSize - self->uiFree; }
}   // namespace ns_BSTHashMapBase_QSize_FriendshipFactionsStruct

// @f4 0x140eedad0  bscore/bsthashmap.h:309
namespace ns_BSTHashMapBase_QSize_StolenItemValueStruct {
struct BSTHashMapBase {
    char m_pad_0x0[0xc];
    int uiSize;
    int uiFree;
};
int BSTHashMapBase_QSize_StolenItemValueStruct(BSTHashMapBase* self) { return self->uiSize - self->uiFree; }
}   // namespace ns_BSTHashMapBase_QSize_StolenItemValueStruct

// @f4 0x140eedae0  bscore/bsthashmap.h:309
namespace ns_BSTHashMapBase_QSize_PlayerCharacter {
struct BSTHashMapBase {
    char m_pad_0x0[0xc];
    int uiSize;
    int uiFree;
};
int BSTHashMapBase_QSize_PlayerCharacter(BSTHashMapBase* self) { return self->uiSize - self->uiFree; }
}   // namespace ns_BSTHashMapBase_QSize_PlayerCharacter

// @f4 0x140eedaf0  bscore/bsthashmap.h:309
namespace ns_BSTHashMapBase_QSize_PlayerCharacter_2 {
struct BSTHashMapBase {
    char m_pad_0x0[0xc];
    int uiSize;
    int uiFree;
};
int BSTHashMapBase_QSize_PlayerCharacter_2(BSTHashMapBase* self) { return self->uiSize - self->uiFree; }
}   // namespace ns_BSTHashMapBase_QSize_PlayerCharacter_2

// @f4 0x140eedb00  bscore/BSTScatterTable.h:1243
namespace ns_BSTScatterTableBase_QSizeImpl_SayOnceTimeStampStruct {
struct BSTScatterTableBase {
    int unk00;
    int uiSize;
    int uiFree;
};

// Difference between the two counters held by the object.
int BSTScatterTableBase_QSizeImpl_SayOnceTimeStampStruct(BSTScatterTableBase* obj)
{
    return obj->uiSize - obj->uiFree;
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_SayOnceTimeStampStruct

// @f4 0x140eedb10  bscore/BSTScatterTable.h:1243
namespace ns_BSTScatterTableBase_QSizeImpl_TESBoundObject_uint {
struct BSTScatterTableBase {
    int unk00;
    int uiSize;
    int uiFree;
};

// Difference between the two counters held by the object.
int BSTScatterTableBase_QSizeImpl_TESBoundObject_uint(BSTScatterTableBase* obj)
{
    return obj->uiSize - obj->uiFree;
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_TESBoundObject_uint

// @f4 0x140eedb20  bscore/BSTScatterTable.h:1243
namespace ns_BSTScatterTableBase_QSizeImpl_CrimeGoldStruct {
// src: reasoned name (reads two counters and returns their difference)
struct BSTScatterTableBase
{
	uint32_t unk00;
	uint32_t uiSize;
	uint32_t uiFree;
};

int BSTScatterTableBase_QSizeImpl_CrimeGoldStruct(BSTScatterTableBase* obj)
{
	return obj->uiSize - obj->uiFree;
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_CrimeGoldStruct

// @f4 0x140eedb30  bscore/BSTScatterTable.h:1243
namespace ns_BSTScatterTableBase_QSizeImpl_FriendshipFactionsStruct {
// src: reasoned name (reads two counters and returns their difference)
struct BSTScatterTableBase
{
	uint32_t unk00;
	uint32_t uiSize;
	uint32_t uiFree;
};

int BSTScatterTableBase_QSizeImpl_FriendshipFactionsStruct(BSTScatterTableBase* obj)
{
	return obj->uiSize - obj->uiFree;
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_FriendshipFactionsStruct

// @f4 0x140eedb40  bscore/BSTScatterTable.h:1243
namespace ns_BSTScatterTableBase_QSizeImpl_StolenItemValueStruct {
// src: reasoned name (reads two counters and returns their difference)
struct BSTScatterTableBase
{
	uint32_t unk00;
	uint32_t uiSize;
	uint32_t uiFree;
};

int BSTScatterTableBase_QSizeImpl_StolenItemValueStruct(BSTScatterTableBase* obj)
{
	return obj->uiSize - obj->uiFree;
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_StolenItemValueStruct

// @f4 0x140eedb50  bscore/BSTScatterTable.h:1243
namespace ns_BSTScatterTableBase_QSizeImpl_PlayerCharacter {
// src: reasoned name (reads two counters and returns their difference)
struct BSTScatterTableBase
{
	uint32_t unk00;
	uint32_t uiSize;
	uint32_t uiFree;
};

int BSTScatterTableBase_QSizeImpl_PlayerCharacter(BSTScatterTableBase* obj)
{
	return obj->uiSize - obj->uiFree;
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_PlayerCharacter

// @f4 0x140eedb60  bscore/BSTScatterTable.h:1243
namespace ns_BSTScatterTableBase_QSizeImpl_PlayerCharacter_2 {
// src: reasoned name (reads two counters and returns their difference)
struct BSTScatterTableBase
{
	uint32_t unk00;
	uint32_t uiSize;
	uint32_t uiFree;
};

int BSTScatterTableBase_QSizeImpl_PlayerCharacter_2(BSTScatterTableBase* obj)
{
	return obj->uiSize - obj->uiFree;
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_PlayerCharacter_2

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
namespace ns_BSTScatterTableKernel_QTerminatorAddr_SayOnceTimeStampStruct {
extern char BSTScatterTableKernel_deadbeef_SayOnceTimeStampStruct;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_SayOnceTimeStampStruct() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_SayOnceTimeStampStruct() const
{
    return &BSTScatterTableKernel_deadbeef_SayOnceTimeStampStruct;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_SayOnceTimeStampStruct

// @f4 0x140eedbd0  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_QuestTargetArray {
extern char BSTScatterTableKernel_deadbeef_QuestTargetArray;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_QuestTargetArray() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_QuestTargetArray() const
{
    return &BSTScatterTableKernel_deadbeef_QuestTargetArray;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_QuestTargetArray

// @f4 0x140eedbe0  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_CrimeGoldStruct {
extern char BSTScatterTableKernel_deadbeef_CrimeGoldStruct;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_CrimeGoldStruct() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_CrimeGoldStruct() const
{
    return &BSTScatterTableKernel_deadbeef_CrimeGoldStruct;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_CrimeGoldStruct

// @f4 0x140eedbf0  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_FriendshipFactionsStruct {
extern char BSTScatterTableKernel_deadbeef_FriendshipFactionsStruct;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_FriendshipFactionsStruct() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_FriendshipFactionsStruct() const
{
    return &BSTScatterTableKernel_deadbeef_FriendshipFactionsStruct;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_FriendshipFactionsStruct

// @f4 0x140eedc00  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_StolenItemValueStruct {
extern char BSTScatterTableKernel_deadbeef_StolenItemValueStruct;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_StolenItemValueStruct() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_StolenItemValueStruct() const
{
    return &BSTScatterTableKernel_deadbeef_StolenItemValueStruct;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_StolenItemValueStruct

// @f4 0x140eedc10  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_PlayerCharacter {
extern char BSTScatterTableKernel_deadbeef_7;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_PlayerCharacter() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_PlayerCharacter() const
{
    return &BSTScatterTableKernel_deadbeef_7;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_PlayerCharacter

// @f4 0x140eedc20  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_PlayerCharacter_2 {
extern char BSTScatterTableKernel_deadbeef_6;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_PlayerCharacter_2() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_PlayerCharacter_2() const
{
    return &BSTScatterTableKernel_deadbeef_6;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_PlayerCharacter_2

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
namespace ns_BSTScatterTableDefaultKVStorage_QValue_SayOnceTimeStampStruct {
struct UnkObject {
    uint32_t Key;
    unsigned char Value[0x8];
};

void* BSTScatterTableDefaultKVStorage_QValue_SayOnceTimeStampStruct(UnkObject* self) {
    return self->Value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_SayOnceTimeStampStruct

// @f4 0x140eedc50  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_TESFaction_CrimeGoldStruct_QValue {
struct UnkObject {
    uint64_t Key;
    unsigned char Value[0x10];
};

void* BSTScatterTableDefaultKVStorage_TESFaction_CrimeGoldStruct_QValue(UnkObject* self) {
    return self->Value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_TESFaction_CrimeGoldStruct_QValue

// @f4 0x140eedc60  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_FriendshipFactionsStruct {
struct UnkObject {
    uint64_t Key;
    unsigned char Value[0x8];
};

void* BSTScatterTableDefaultKVStorage_QValue_FriendshipFactionsStruct(UnkObject* self) {
    return self->Value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_FriendshipFactionsStruct

// @f4 0x140eedc70  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_TESFaction_StolenItemValueStruct_QValue {
struct UnkObject {
    uint64_t Key;
    unsigned char Value[0x8];
};

void* BSTScatterTableDefaultKVStorage_TESFaction_StolenItemValueStruct_QValue(UnkObject* self) {
    return self->Value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_TESFaction_StolenItemValueStruct_QValue

// @f4 0x140eedc80  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_SayOnceTimeStampStruct {
struct UnkObject {
    uint32_t Key;
    unsigned char Value[0x8];
};

void* BSTScatterTableEntry_QValue_SayOnceTimeStampStruct(UnkObject* self) {
    return self->Value;
}
}   // namespace ns_BSTScatterTableEntry_QValue_SayOnceTimeStampStruct

// @f4 0x140eedc90  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_CrimeGoldStruct {
struct UnkObject {
    uint64_t Key;
    unsigned char Value[0x10];
};

void* BSTScatterTableEntry_QValue_CrimeGoldStruct(UnkObject* self) {
    return self->Value;
}
}   // namespace ns_BSTScatterTableEntry_QValue_CrimeGoldStruct

// @f4 0x140eedca0  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_FriendshipFactionsStruct {
struct UnkObject {
    uint64_t Key;
    unsigned char Value[0x8];
};

void* BSTScatterTableEntry_QValue_FriendshipFactionsStruct(UnkObject* self) {
    return self->Value;
}
}   // namespace ns_BSTScatterTableEntry_QValue_FriendshipFactionsStruct

// @f4 0x140eedcb0  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_StolenItemValueStruct {
struct UnkObject {
    uint64_t Key;
    unsigned char Value[0x8];
};

void* BSTScatterTableEntry_QValue_StolenItemValueStruct(UnkObject* self) {
    return self->Value;
}
}   // namespace ns_BSTScatterTableEntry_QValue_StolenItemValueStruct

// @f4 0x140eedcc0  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_VatsEffectTarget {
struct UnkObject {
    uint64_t unk00;
    void* Value;
};

void* BSTScatterTableEntry_QValue_VatsEffectTarget(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableEntry_QValue_VatsEffectTarget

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
    return *(unsigned short *)&((fields::TESObjectCELL *)self)->usVisCalcDate;
}

// @f4 0x140eedcf0  bscore/bstevent.h:131
namespace ns_BSTEventSource_BobbleheadCollected_Event_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct BSTEventSource_BobbleheadCollected_Event
{
    BSSpinLock mLock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pPendingUnregistersA;
    uint8_t cNotifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_BobbleheadCollected_Event_RegisterSink(BSTEventSource_BobbleheadCollected_Event* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->mLock, 0);
    if (source->cNotifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    uint32_t index = source->pPendingUnregistersA.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pPendingUnregistersA.RemoveAt(index);
    source->mLock.Unlock();
}
}   // namespace ns_BSTEventSource_BobbleheadCollected_Event_RegisterSink

// @f4 0x140eedea0  bscore/bstevent.h:131
namespace ns_BSTEventSource_Bounty_Event_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct BSTEventSource_Bounty_Event
{
    BSSpinLock mLock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pPendingUnregistersA;
    uint8_t cNotifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_Bounty_Event_RegisterSink(BSTEventSource_Bounty_Event* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->mLock, 0);
    if (source->cNotifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    uint32_t index = source->pPendingUnregistersA.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pPendingUnregistersA.RemoveAt(index);
    source->mLock.Unlock();
}
}   // namespace ns_BSTEventSource_Bounty_Event_RegisterSink

// @f4 0x140eee050  bscore/bstevent.h:131
namespace ns_BSTEventSource_ChestLooted_Event_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct BSTEventSource_ChestLooted_Event
{
    BSSpinLock mLock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pPendingUnregistersA;
    uint8_t cNotifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_ChestLooted_Event_RegisterSink(BSTEventSource_ChestLooted_Event* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->mLock, 0);
    if (source->cNotifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    uint32_t index = source->pPendingUnregistersA.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pPendingUnregistersA.RemoveAt(index);
    source->mLock.Unlock();
}
}   // namespace ns_BSTEventSource_ChestLooted_Event_RegisterSink

// @f4 0x140eee200  bscore/bstevent.h:131
namespace ns_BSTEventSource_CorpseEaten_Event_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct BSTEventSource_CorpseEaten_Event
{
    BSSpinLock mLock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pPendingUnregistersA;
    uint8_t cNotifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_CorpseEaten_Event_RegisterSink(BSTEventSource_CorpseEaten_Event* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->mLock, 0);
    if (source->cNotifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    uint32_t index = source->pPendingUnregistersA.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pPendingUnregistersA.RemoveAt(index);
    source->mLock.Unlock();
}
}   // namespace ns_BSTEventSource_CorpseEaten_Event_RegisterSink

// @f4 0x140eee3b0  bscore/bstevent.h:131
namespace ns_BSTEventSource_CriticalHitEvent_Event_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct BSTEventSource_CriticalHitEvent_Event
{
    BSSpinLock mLock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pPendingUnregistersA;
    uint8_t cNotifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_CriticalHitEvent_Event_RegisterSink(BSTEventSource_CriticalHitEvent_Event* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->mLock, 0);
    if (source->cNotifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    uint32_t index = source->pPendingUnregistersA.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pPendingUnregistersA.RemoveAt(index);
    source->mLock.Unlock();
}
}   // namespace ns_BSTEventSource_CriticalHitEvent_Event_RegisterSink

// @f4 0x140eee560  bscore/bstevent.h:131
namespace ns_BSTEventSource_CustomMarkerUpdate_Event_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct BSTEventSource_CustomMarkerUpdate_Event
{
    BSSpinLock mLock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pPendingUnregistersA;
    uint8_t cNotifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_CustomMarkerUpdate_Event_RegisterSink(BSTEventSource_CustomMarkerUpdate_Event* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->mLock, 0);
    if (source->cNotifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    uint32_t index = source->pPendingUnregistersA.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pPendingUnregistersA.RemoveAt(index);
    source->mLock.Unlock();
}
}   // namespace ns_BSTEventSource_CustomMarkerUpdate_Event_RegisterSink
