// Functions of game/misc/TESTrackedEvents in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdlib.h>
#include <xmmintrin.h>

// @f4 0x142aa4090
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESTrackedEvents {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESTrackedEvents();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESTrackedEvents() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESTrackedEvents);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESTrackedEvents

// @f4 0x142aa40c0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESTrackedEvents {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESTrackedEvents()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESTrackedEvents

// @f4 0x142aa40d0
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_TESTrackedEvents {
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_TESTrackedEvents

// @f4 0x142aa4120
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESTrackedEvents {
void atexit_BSResource_StreamerTraits_MaxKeyValue_TESTrackedEvents();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_TESTrackedEvents()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TESTrackedEvents);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESTrackedEvents

// @f4 0x142aa4130
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESTrackedEvents_2 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_TESTrackedEvents_2();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_TESTrackedEvents_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TESTrackedEvents_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESTrackedEvents_2

// @f4 0x142aa4140
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESTrackedEvents_3 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_TESTrackedEvents_3();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_TESTrackedEvents_3()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TESTrackedEvents_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESTrackedEvents_3

// @f4 0x142aa4150
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESTrackedEvents_4 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_TESTrackedEvents_4();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_TESTrackedEvents_4()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TESTrackedEvents_4);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESTrackedEvents_4

// @f4 0x142aa4160
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESTrackedEvents_5 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_TESTrackedEvents_5();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_TESTrackedEvents_5()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TESTrackedEvents_5);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESTrackedEvents_5

// @f4 0x142aa4170
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESTrackedEvents_6 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_TESTrackedEvents_6();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_TESTrackedEvents_6()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TESTrackedEvents_6);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESTrackedEvents_6

// @f4 0x142aa4180
namespace ns_init_ActorItemEquippedHandler {
void atexit_ActorItemEquippedHandler();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object ActorItemEquippedHandler is statically initialised with the `anonymous namespace'::ActorItemEquippedToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::ActorItemEquippedToMiscStatHandler object.
int RegisterExitDestructor_ActorItemEquippedToMiscStatHandler()
{
    return atexit_atonexit(atexit_ActorItemEquippedHandler);
}
}   // namespace ns_init_ActorItemEquippedHandler

// @f4 0x142aa4190
namespace ns_init_ActorKillHandler {
void atexit_ActorKillHandler();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object ActorKillHandler is statically initialised with the `anonymous namespace'::ActorKillToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::ActorKillToMiscStatHandler object.
int RegisterExitDestructor_ActorKillToMiscStatHandler()
{
    return atexit_atonexit(atexit_ActorKillHandler);
}
}   // namespace ns_init_ActorKillHandler

// @f4 0x142aa41a0
namespace ns_init_AssaultsMiscHandler {
void atexit_AssaultsMiscHandler();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object AssaultsMiscHandler is statically initialised with the MiscStatIncrementer<AssaultCrime::Event> vtable)
// Registers the exit-time destructor of that MiscStatIncrementer<AssaultCrime::Event> object.
int RegisterExitDestructor_MiscStatIncrementer_AssaultCrimeEvent()
{
    return atexit_atonexit(atexit_AssaultsMiscHandler);
}
}   // namespace ns_init_AssaultsMiscHandler

// @f4 0x142aa41b0
namespace ns_init_BobbleheadCollectedMiscHandler {
void atexit_BobbleheadCollectedMiscHandler();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object BobbleheadCollectedMiscHandler is statically initialised with the MiscStatIncrementer<BobbleheadCollected::Event> vtable)
// Registers the exit-time destructor of that MiscStatIncrementer<BobbleheadCollected::Event> object.
int RegisterExitDestructor_MiscStatIncrementer_BobbleheadCollectedEvent()
{
    return atexit_atonexit(atexit_BobbleheadCollectedMiscHandler);
}
}   // namespace ns_init_BobbleheadCollectedMiscHandler

// @f4 0x142aa41c0
namespace ns_init_BookReadHandler {
void atexit_BookReadHandler();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object BookReadHandler is statically initialised with the `anonymous namespace'::BookReadToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::BookReadToMiscStatHandler object.
int RegisterExitDestructor_BookReadToMiscStatHandler()
{
    return atexit_atonexit(atexit_BookReadHandler);
}
}   // namespace ns_init_BookReadHandler

// @f4 0x142aa41d0
namespace ns_init_ChestLootedHandler {
void atexit_ChestLootedHandler();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object ChestLootedHandler is statically initialised with the `anonymous namespace'::ChestLootedToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::ChestLootedToMiscStatHandler object.
int RegisterExitDestructor_ChestLootedToMiscStatHandler()
{
    return atexit_atonexit(atexit_ChestLootedHandler);
}
}   // namespace ns_init_ChestLootedHandler

// @f4 0x142aa41e0
namespace ns_init_CorpseEatenMiscHandler {
void atexit_CorpseEatenMiscHandler();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object CorpseEatenMiscHandler is statically initialised with the MiscStatIncrementer<CorpseEaten::Event> vtable)
// Registers the exit-time destructor of that MiscStatIncrementer<CorpseEaten::Event> object.
int RegisterExitDestructor_MiscStatIncrementer_CorpseEatenEvent()
{
    return atexit_atonexit(atexit_CorpseEatenMiscHandler);
}
}   // namespace ns_init_CorpseEatenMiscHandler

// @f4 0x142aa41f0
namespace ns_init_CriticalHitMiscHandler {
void atexit_CriticalHitMiscHandler();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object CriticalHitMiscHandler is statically initialised with the `anonymous namespace'::CriticalHitToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::CriticalHitToMiscStatHandler object.
int RegisterExitDestructor_CriticalHitToMiscStatHandler()
{
    return atexit_atonexit(atexit_CriticalHitMiscHandler);
}
}   // namespace ns_init_CriticalHitMiscHandler

// @f4 0x142aa4200
namespace ns_init_DEG_15_TESTrackedEvents {
extern float DEG_1_TESTrackedEvents;
extern float real_41700000;
extern float DEG_15_TESTrackedEvents;

void init_DEG_15_TESTrackedEvents()
{
	DEG_15_TESTrackedEvents = real_41700000 * DEG_1_TESTrackedEvents;
}
}   // namespace ns_init_DEG_15_TESTrackedEvents

// @f4 0x142aa4220
namespace ns_init_DEG_1_TESTrackedEvents {
extern float DEG_TO_RAD_TESTrackedEvents;
extern float DEG_1_TESTrackedEvents;

void init_DEG_1_TESTrackedEvents()
{
    DEG_1_TESTrackedEvents = DEG_TO_RAD_TESTrackedEvents;
}
}   // namespace ns_init_DEG_1_TESTrackedEvents

// @f4 0x142aa4240
namespace ns_init_DaysPassedMiscHandler {
void atexit_DaysPassedMiscHandler();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object DaysPassedMiscHandler is statically initialised with the `anonymous namespace'::DaysPassedToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::DaysPassedToMiscStatHandler object.
int RegisterExitDestructor_DaysPassedToMiscStatHandler()
{
    return atexit_atonexit(atexit_DaysPassedMiscHandler);
}
}   // namespace ns_init_DaysPassedMiscHandler

// @f4 0x142aa4250
namespace ns_init_DisarmedMiscHandler {
void atexit_DisarmedMiscHandler();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object DisarmedMiscHandler is statically initialised with the `anonymous namespace'::DisarmedToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::DisarmedToMiscStatHandler object.
int RegisterExitDestructor_DisarmedToMiscStatHandler()
{
    return atexit_atonexit(atexit_DisarmedMiscHandler);
}
}   // namespace ns_init_DisarmedMiscHandler

// @f4 0x142aa4260
namespace ns_init_DungeonClearedHandler {
void atexit_DungeonClearedHandler();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object DungeonClearedHandler is statically initialised with the MiscStatIncrementer<LocationCleared::Event> vtable)
// Registers the exit-time destructor of that MiscStatIncrementer<LocationCleared::Event> object.
int RegisterExitDestructor_MiscStatIncrementer_LocationClearedEvent()
{
    return atexit_atonexit(atexit_DungeonClearedHandler);
}
}   // namespace ns_init_DungeonClearedHandler

// @f4 0x142aa4270
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TESTrackedEvents {
extern unsigned char EmptyIdentifierSC_TESTrackedEvents[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESTrackedEvents()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_TESTrackedEvents, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TESTrackedEvents

// @f4 0x142aa4280
namespace ns_init_FatmanDeathsHandler {
void atexit_FatmanDeathsHandler();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object FatmanDeathsHandler is statically initialised with the `anonymous namespace'::FatmanDeathsToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::FatmanDeathsToMiscStatHandler object.
int RegisterExitDestructor_FatmanDeathsToMiscStatHandler()
{
    return atexit_atonexit(atexit_FatmanDeathsHandler);
}
}   // namespace ns_init_FatmanDeathsHandler

// @f4 0x142aa4290
namespace ns_init_FusionCoreConsumedHandler {
void atexit_FusionCoreConsumedHandler();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object FusionCoreConsumedHandler is statically initialised with the `anonymous namespace'::FusionCoreConsumedToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::FusionCoreConsumedToMiscStatHandler object.
int RegisterExitDestructor_FusionCoreConsumedToMiscStatHandler()
{
    return atexit_atonexit(atexit_FusionCoreConsumedHandler);
}
}   // namespace ns_init_FusionCoreConsumedHandler

// @f4 0x142aa42a0
namespace ns_init_FusionCoreEjectedHandler {
void atexit_FusionCoreEjectedHandler();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object FusionCoreEjectedHandler is statically initialised with the `anonymous namespace'::FusionCoreEjectedToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::FusionCoreEjectedToMiscStatHandler object.
int RegisterExitDestructor_FusionCoreEjectedToMiscStatHandler()
{
    return atexit_atonexit(atexit_FusionCoreEjectedHandler);
}
}   // namespace ns_init_FusionCoreEjectedHandler

// @f4 0x142aa42b0
namespace ns_init_HarvestHandler {
void atexit_HarvestHandler();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object HarvestHandler is statically initialised with the `anonymous namespace'::HarvestToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::HarvestToMiscStatHandler object.
int RegisterExitDestructor_HarvestToMiscStatHandler()
{
    return atexit_atonexit(atexit_HarvestHandler);
}
}   // namespace ns_init_HarvestHandler

// @f4 0x142aa42c0
namespace ns_init_HoursPassedHandler {
void atexit_HoursPassedHandler();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object HoursPassedHandler_2 is statically initialised with the `anonymous namespace'::HoursPassedToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::HoursPassedToMiscStatHandler object.
int RegisterExitDestructor_HoursPassedToMiscStatHandler()
{
    return atexit_atonexit(atexit_HoursPassedHandler);
}
}   // namespace ns_init_HoursPassedHandler

// @f4 0x142aa42d0
namespace ns_init_InventoryKillHandler {
void atexit_InventoryKillHandler();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object InventoryKillHandler is statically initialised with the `anonymous namespace'::InventoryKillStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::InventoryKillStatHandler object.
int RegisterExitDestructor_InventoryKillStatHandler()
{
    return atexit_atonexit(atexit_InventoryKillHandler);
}
}   // namespace ns_init_InventoryKillHandler

// @f4 0x142aa42e0
namespace ns_init_InventoryMiscStatHandler {
void atexit_InventoryMiscStatHandler();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object InventoryMiscStatHandler is statically initialised with the `anonymous namespace'::InventoryToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::InventoryToMiscStatHandler object.
int RegisterExitDestructor_InventoryToMiscStatHandler()
{
    return atexit_atonexit(atexit_InventoryMiscStatHandler);
}
}   // namespace ns_init_InventoryMiscStatHandler

// @f4 0x142aa42f0
namespace ns_init_InvestmentMadeHandler {
void atexit_InvestmentMadeHandler();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object InvestmentMadeHandler is statically initialised with the MiscStatIncrementer<InvestmentMade::Event> vtable)
// Registers the exit-time destructor of that MiscStatIncrementer<InvestmentMade::Event> object.
int RegisterExitDestructor_MiscStatIncrementer_InvestmentMadeEvent()
{
    return atexit_atonexit(atexit_InvestmentMadeHandler);
}
}   // namespace ns_init_InvestmentMadeHandler

// @f4 0x142aa4300
namespace ns_init_ItemCraftedMiscHandler {
void atexit_ItemCraftedMiscHandler();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object ItemCraftedMiscHandler is statically initialised with the `anonymous namespace'::ItemCraftedToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::ItemCraftedToMiscStatHandler object.
int RegisterExitDestructor_ItemCraftedToMiscStatHandler()
{
    return atexit_atonexit(atexit_ItemCraftedMiscHandler);
}
}   // namespace ns_init_ItemCraftedMiscHandler

// @f4 0x142aa4310
namespace ns_init_ItemPlacedMiscHandler {
void atexit_ItemPlacedMiscHandler();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object ItemPlacedMiscHandler is statically initialised with the `anonymous namespace'::ItemPlacedToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::ItemPlacedToMiscStatHandler object.
int RegisterExitDestructor_ItemPlacedToMiscStatHandler()
{
    return atexit_atonexit(atexit_ItemPlacedMiscHandler);
}
}   // namespace ns_init_ItemPlacedMiscHandler

// @f4 0x142aa4320
namespace ns_init_ItemScrappedMiscHandler {
void atexit_ItemScrappedMiscHandler();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object ItemScrappedMiscHandler is statically initialised with the `anonymous namespace'::ItemScrappedToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::ItemScrappedToMiscStatHandler object.
int RegisterExitDestructor_ItemScrappedToMiscStatHandler()
{
    return atexit_atonexit(atexit_ItemScrappedMiscHandler);
}
}   // namespace ns_init_ItemScrappedMiscHandler

// @f4 0x142aa4330
namespace ns_init_ItemsPickpocketedMiscHandler {
void atexit_ItemsPickpocketedMiscHandler();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object ItemsPickpocketedMiscHandler is statically initialised with the `anonymous namespace'::ItemsPickpocketedToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::ItemsPickpocketedToMiscStatHandler object.
int RegisterExitDestructor_ItemsPickpocketedToMiscStatHandler()
{
    return atexit_atonexit(atexit_ItemsPickpocketedMiscHandler);
}
}   // namespace ns_init_ItemsPickpocketedMiscHandler

// @f4 0x142aa4340
namespace ns_init_ItemsStolenMiscHandler {
void atexit_ItemsStolenMiscHandler();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object ItemsStolenMiscHandler is statically initialised with the `anonymous namespace'::ItemsStolenToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::ItemsStolenToMiscStatHandler object.
int RegisterExitDestructor_ItemsStolenToMiscStatHandler()
{
    return atexit_atonexit(atexit_ItemsStolenMiscHandler);
}
}   // namespace ns_init_ItemsStolenMiscHandler

// @f4 0x142aa4350
namespace ns_init_JunkItemFoundHandler {
void atexit_JunkItemFoundHandler();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object JunkItemFoundHandler is statically initialised with the `anonymous namespace'::JunkItemFoundStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::JunkItemFoundStatHandler object.
int RegisterExitDestructor_JunkItemFoundStatHandler()
{
    return atexit_atonexit(atexit_JunkItemFoundHandler);
}
}   // namespace ns_init_JunkItemFoundHandler

// @f4 0x142aa4360
namespace ns_init_LevelIncreaseMiscHandler {
void atexit_LevelIncreaseMiscHandler();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object LevelIncreaseMiscHandler is statically initialised with the `anonymous namespace'::LevelIncreaseToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::LevelIncreaseToMiscStatHandler object.
int RegisterExitDestructor_LevelIncreaseToMiscStatHandler()
{
    return atexit_atonexit(atexit_LevelIncreaseMiscHandler);
}
}   // namespace ns_init_LevelIncreaseMiscHandler

// @f4 0x142aa4370
namespace ns_init_LocationDiscoveryHandler {
void atexit_LocationDiscoveryHandler();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object LocationDiscoveryHandler is statically initialised with the `anonymous namespace'::LocationDiscoveryMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::LocationDiscoveryMiscStatHandler object.
int RegisterExitDestructor_LocationDiscoveryMiscStatHandler()
{
    return atexit_atonexit(atexit_LocationDiscoveryHandler);
}
}   // namespace ns_init_LocationDiscoveryHandler

// @f4 0x142aa4380
namespace ns_init_LocksPickedMiscHandler {
void atexit_LocksPickedMiscHandler();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object LocksPickedMiscHandler is statically initialised with the MiscStatIncrementer<LocksPicked::Event> vtable)
// Registers the exit-time destructor of that MiscStatIncrementer<LocksPicked::Event> object.
int RegisterExitDestructor_MiscStatIncrementer_LocksPickedEvent()
{
    return atexit_atonexit(atexit_LocksPickedMiscHandler);
}
}   // namespace ns_init_LocksPickedMiscHandler

// @f4 0x142aa4390
namespace ns_init_MineDisarmedMiscHandler {
void atexit_MineDisarmedMiscHandler();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object MineDisarmedMiscHandler is statically initialised with the `anonymous namespace'::MineDisarmedToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::MineDisarmedToMiscStatHandler object.
int RegisterExitDestructor_MineDisarmedToMiscStatHandler()
{
    return atexit_atonexit(atexit_MineDisarmedMiscHandler);
}
}   // namespace ns_init_MineDisarmedMiscHandler

// @f4 0x142aa43a0
namespace ns_init_MurdersMiscHandler {
void atexit_MurdersMiscHandler();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object MurdersMiscHandler is statically initialised with the MiscStatIncrementer<MurderCrime::Event> vtable)
// Registers the exit-time destructor of that MiscStatIncrementer<MurderCrime::Event> object.
int RegisterExitDestructor_MiscStatIncrementer_MurderCrimeEvent()
{
    return atexit_atonexit(atexit_MurdersMiscHandler);
}
}   // namespace ns_init_MurdersMiscHandler

// @f4 0x142aa43b0
namespace ns_init_MysteriousStrangerMiscHandler {
void atexit_MysteriousStrangerMiscHandler();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object MysteriousStrangerMiscHandler is statically initialised with the `anonymous namespace'::MysteriousStrangerToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::MysteriousStrangerToMiscStatHandler object.
int RegisterExitDestructor_MysteriousStrangerToMiscStatHandler()
{
    return atexit_atonexit(atexit_MysteriousStrangerMiscHandler);
}
}   // namespace ns_init_MysteriousStrangerMiscHandler

// @f4 0x142aa43c0
namespace ns_init_ObjectiveStateHandler {
void atexit_ObjectiveStateHandler();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object ObjectiveStateHandler is statically initialised with the `anonymous namespace'::ObjectiveStateToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::ObjectiveStateToMiscStatHandler object.
int RegisterExitDestructor_ObjectiveStateToMiscStatHandler()
{
    return atexit_atonexit(atexit_ObjectiveStateHandler);
}
}   // namespace ns_init_ObjectiveStateHandler

// @f4 0x142aa43d0
namespace ns_init_PlayerAddictedHandler {
void atexit_PlayerAddictedHandler();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object PlayerAddictedHandler is statically initialised with the `anonymous namespace'::PlayerAddictedToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::PlayerAddictedToMiscStatHandler object.
int RegisterExitDestructor_PlayerAddictedToMiscStatHandler()
{
    return atexit_atonexit(atexit_PlayerAddictedHandler);
}
}   // namespace ns_init_PlayerAddictedHandler

// @f4 0x142aa43e0
namespace ns_init_QuestStatusHandler {
void atexit_QuestStatusHandler();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object QuestStatusHandler is statically initialised with the `anonymous namespace'::QuestStatusToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::QuestStatusToMiscStatHandler object.
int RegisterExitDestructor_QuestStatusToMiscStatHandler()
{
    return atexit_atonexit(atexit_QuestStatusHandler);
}
}   // namespace ns_init_QuestStatusHandler

// @f4 0x142aa43f0
namespace ns_init_RicochetHandler {
void atexit_RicochetHandler();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object RicochetHandler is statically initialised with the MiscStatIncrementer<RicochetHit::Event> vtable)
// Registers the exit-time destructor of that MiscStatIncrementer<RicochetHit::Event> object.
int RegisterExitDestructor_MiscStatIncrementer_RicochetHitEvent()
{
    return atexit_atonexit(atexit_RicochetHandler);
}
}   // namespace ns_init_RicochetHandler

// @f4 0x142aa4400
namespace ns_init_SandmanKillMiscHandler {
void atexit_SandmanKillMiscHandler();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object SandmanKillMiscHandler is statically initialised with the MiscStatIncrementer<SandmanKill::Event> vtable)
// Registers the exit-time destructor of that MiscStatIncrementer<SandmanKill::Event> object.
int RegisterExitDestructor_MiscStatIncrementer_SandmanKillEvent()
{
    return atexit_atonexit(atexit_SandmanKillMiscHandler);
}
}   // namespace ns_init_SandmanKillMiscHandler

// @f4 0x142aa4410
namespace ns_init_SpeechChallengeSucceededMiscHandler {
void atexit_SpeechChallengeSucceededMiscHandler();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object SpeechChallengeSucceededMiscHandler is statically initialised with the `anonymous namespace'::SpeechChallengeSucceededStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::SpeechChallengeSucceededStatHandler object.
int RegisterExitDestructor_SpeechChallengeSucceededStatHandler()
{
    return atexit_atonexit(atexit_SpeechChallengeSucceededMiscHandler);
}
}   // namespace ns_init_SpeechChallengeSucceededMiscHandler

// @f4 0x142aa4420
namespace ns_init_TerminalsHackedMiscHandler {
void atexit_TerminalsHackedMiscHandler();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object TerminalsHackedMiscHandler is statically initialised with the `anonymous namespace'::TerminalsHackedToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::TerminalsHackedToMiscStatHandler object.
int RegisterExitDestructor_TerminalsHackedToMiscStatHandler()
{
    return atexit_atonexit(atexit_TerminalsHackedMiscHandler);
}
}   // namespace ns_init_TerminalsHackedMiscHandler

// @f4 0x142aa4430
namespace ns_init_TrespassHandler {
void atexit_TrespassHandler();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object TrespassHandler is statically initialised with the `anonymous namespace'::TrespassToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::TrespassToMiscStatHandler object.
int RegisterExitDestructor_TrespassToMiscStatHandler()
{
    return atexit_atonexit(atexit_TrespassHandler);
}
}   // namespace ns_init_TrespassHandler

// @f4 0x142aa4440
namespace ns_init_bhkConvert_fBS2HkScaleSC_TESTrackedEvents {
extern float fHk2BSScaleSC_TESTrackedEvents;
extern float fBS2HkScaleSC_TESTrackedEvents;

float init_bhkConvert_fBS2HkScaleSC_TESTrackedEvents()
{
    fBS2HkScaleSC_TESTrackedEvents = 1.0f / fHk2BSScaleSC_TESTrackedEvents;
    return 1.0f / fHk2BSScaleSC_TESTrackedEvents;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_TESTrackedEvents

// @f4 0x142aa4460
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESTrackedEvents {
extern float DEG_15_TESTrackedEvents;
extern float fMaxAngleToConsiderForwardC_TESTrackedEvents;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TESTrackedEvents()
{
    fMaxAngleToConsiderForwardC_TESTrackedEvents = DEG_15_TESTrackedEvents;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESTrackedEvents

// @f4 0x142aa4480
namespace ns_init_Movement_Constants_fSmallAngleS_TESTrackedEvents {
extern float DEG_1_TESTrackedEvents;
extern float fSmallAngleS_TESTrackedEvents;

void init_Movement_Constants_fSmallAngleS_TESTrackedEvents()
{
    fSmallAngleS_TESTrackedEvents = DEG_1_TESTrackedEvents;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_TESTrackedEvents

// @f4 0x142aa44a0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESTrackedEvents {
extern float DEG_1_TESTrackedEvents;
extern float fSmallAngleSpeedS_TESTrackedEvents;

void init_Movement_Constants_fSmallAngleSpeedS_TESTrackedEvents()
{
    fSmallAngleSpeedS_TESTrackedEvents = DEG_1_TESTrackedEvents;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESTrackedEvents

// @f4 0x142aa44c0
namespace ns_init_bhkConvert_vBS2HkScaleSC_TESTrackedEvents {
extern float fBS2HkScaleSC_TESTrackedEvents;
extern float vBS2HkScaleSC_TESTrackedEvents;
extern float vBS2HkScaleSC_m128_f32_1_TESTrackedEvents;
extern float vBS2HkScaleSC_m128_f32_2_TESTrackedEvents;

void init_bhkConvert_vBS2HkScaleSC_TESTrackedEvents()
{
	vBS2HkScaleSC_TESTrackedEvents = fBS2HkScaleSC_TESTrackedEvents;
	vBS2HkScaleSC_m128_f32_1_TESTrackedEvents = fBS2HkScaleSC_TESTrackedEvents;
	vBS2HkScaleSC_m128_f32_2_TESTrackedEvents = fBS2HkScaleSC_TESTrackedEvents;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_TESTrackedEvents

// @f4 0x142aa44f0
namespace ns_init_bhkConvert_vHk2BSScaleSC_TESTrackedEvents {
extern float fHk2BSScaleSC_TESTrackedEvents;
extern float vHk2BSScaleSC_TESTrackedEvents;
extern float vHk2BSScaleSC_m128_f32_1_TESTrackedEvents;
extern float vHk2BSScaleSC_m128_f32_2_TESTrackedEvents;

void init_bhkConvert_vHk2BSScaleSC_TESTrackedEvents()
{
	vHk2BSScaleSC_TESTrackedEvents = fHk2BSScaleSC_TESTrackedEvents;
	vHk2BSScaleSC_m128_f32_1_TESTrackedEvents = fHk2BSScaleSC_TESTrackedEvents;
	vHk2BSScaleSC_m128_f32_2_TESTrackedEvents = fHk2BSScaleSC_TESTrackedEvents;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_TESTrackedEvents
