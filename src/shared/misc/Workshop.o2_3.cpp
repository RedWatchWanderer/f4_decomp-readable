// Functions of shared/misc/Workshop in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <stdint.h>

// @f4 0x1429b9a40
namespace ns_init_PowerUtils_RadiatesPower {
extern unsigned char PowerUtils_RadiatesPower[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PowerUtils_RadiatesPower();

void init_PowerUtils_RadiatesPower()
{
    BGSDefaultObject_ctor(PowerUtils_RadiatesPower, "RadiatesPower", 4, "Keyword to signify this object radiates power to objects in the vicinity.");
    atexit_atonexit(atexit_PowerUtils_RadiatesPower);
}
}   // namespace ns_init_PowerUtils_RadiatesPower

// @f4 0x1429b9a80
namespace ns_init_Workshop_RecalculateResourcesA {
extern unsigned char Workshop_RecalculateResourcesA[];
extern unsigned char Workshop_RecalculateResourcesA_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_Workshop_RecalculateResourcesA();

void init_Workshop_RecalculateResourcesA()
{
    BSTArrayHeapAllocator_ctor(Workshop_RecalculateResourcesA);
    BSTArrayBase_ctor(Workshop_RecalculateResourcesA_iSize);
    atexit_atonexit(atexit_Workshop_RecalculateResourcesA);
}
}   // namespace ns_init_Workshop_RecalculateResourcesA

// @f4 0x1429b9ab0
namespace ns_init_Workshop_RecalculateResourcesALock {
extern uint8_t Workshop_RecalculateResourcesALock;
void* BSReadWriteLock_ctor(void*);

void* init_Workshop_RecalculateResourcesALock(void) {
    return BSReadWriteLock_ctor(&Workshop_RecalculateResourcesALock);
}
}   // namespace ns_init_Workshop_RecalculateResourcesALock

// @f4 0x1429b9ac0
namespace ns_init_Workshop_RecalculateResourcesCurrentlyProcessing {
extern int BSUntypedPointerHandle_21_5_hNull;
extern int Workshop_RecalculateResourcesCurrentlyProcessing;

void init_Workshop_RecalculateResourcesCurrentlyProcessing()
{
	Workshop_RecalculateResourcesCurrentlyProcessing = BSUntypedPointerHandle_21_5_hNull;
}
}   // namespace ns_init_Workshop_RecalculateResourcesCurrentlyProcessing

// @f4 0x1429b9ad0
namespace ns_init_Workshop_RootNode {
extern __m128i Workshop_RootNode_pSourceFormListRecipe;
extern int Workshop_RootNode_uiRow;
extern unsigned char Workshop_RootNode_ChildA_pBuffer[];
extern unsigned char Workshop_RootNode_ChildA_iSize[];
extern unsigned char Workshop_RootNode_bSelected;
extern unsigned int Workshop_RootNode_uiUniqueID;
extern void* Workshop_RootNode_pRecipe;
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_Workshop_RootNode();

void init_Workshop_RootNode()
{
    BSTArrayHeapAllocator_ctor(Workshop_RootNode_ChildA_pBuffer);
    BSTArrayBase_ctor(Workshop_RootNode_ChildA_iSize);
    Workshop_RootNode_pRecipe = 0;
    Workshop_RootNode_uiUniqueID = 0xffffffff;
    Workshop_RootNode_uiRow = 0;
    Workshop_RootNode_pSourceFormListRecipe = _mm_setzero_si128();
    Workshop_RootNode_bSelected = 0;
    atexit_atonexit(atexit_Workshop_RootNode);
}
}   // namespace ns_init_Workshop_RootNode

// @f4 0x1429b9b30
namespace ns_init_Workshop_ScrappableItemsMap {
extern uint8_t atexit_Workshop_ScrappableItemsMap;
void* atexit_atonexit(void*);

void* init_Workshop_ScrappableItemsMap(void) {
    return atexit_atonexit(&atexit_Workshop_ScrappableItemsMap);
}
}   // namespace ns_init_Workshop_ScrappableItemsMap

// @f4 0x1429b9b40
namespace ns_init_PowerUtils_SendPoweredOffC {
class BSFixedString;

extern BSFixedString SendPoweredOffC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_PowerUtils_SendPoweredOffC();
extern int atexit_atonexit(void (*cleanup)());

void init_PowerUtils_SendPoweredOffC()
{
    BSFixedString_ctor_char(&SendPoweredOffC, "TurnOff");
    atexit_atonexit(atexit_PowerUtils_SendPoweredOffC);
}
}   // namespace ns_init_PowerUtils_SendPoweredOffC

// @f4 0x1429b9b70
namespace ns_init_PowerUtils_SendPoweredOnC {
class BSFixedString;

extern BSFixedString SendPoweredOnC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_PowerUtils_SendPoweredOnC();
extern int atexit_atonexit(void (*cleanup)());

void init_PowerUtils_SendPoweredOnC()
{
    BSFixedString_ctor_char(&SendPoweredOnC, "Powered");
    atexit_atonexit(atexit_PowerUtils_SendPoweredOnC);
}
}   // namespace ns_init_PowerUtils_SendPoweredOnC

// @f4 0x1429b9ba0
namespace ns_init_Workshop_StatusHandler {
void MainStatus_RegisterForStageEvents(void* object);
void atexit_atonexit(void (*callback)());
void atexit_Workshop_StatusHandler();
extern uint64_t Workshop_StatusHandler;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_Workshop_StatusHandler() {
    MainStatus_RegisterForStageEvents(&Workshop_StatusHandler);
    atexit_atonexit(atexit_Workshop_StatusHandler);
}
}   // namespace ns_init_Workshop_StatusHandler

// @f4 0x1429b9bc0
namespace ns_init_Workshop_UnsupportedItemsALock {
extern int Workshop_UnsupportedItemsALock_uiLockCount;

void init_Workshop_UnsupportedItemsALock()
{
    Workshop_UnsupportedItemsALock_uiLockCount = 0;
}
}   // namespace ns_init_Workshop_UnsupportedItemsALock

// @f4 0x1429b9bd0
namespace ns_init_Workshop_UpdatePositionAndMakeStaticItemsA {
extern unsigned char Workshop_UpdatePositionAndMakeStaticItemsA[];
extern unsigned char Workshop_UpdatePositionAndMakeStaticItemsA_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_Workshop_UpdatePositionAndMakeStaticItemsA();

void init_Workshop_UpdatePositionAndMakeStaticItemsA()
{
    BSTArrayHeapAllocator_ctor(Workshop_UpdatePositionAndMakeStaticItemsA);
    BSTArrayBase_ctor(Workshop_UpdatePositionAndMakeStaticItemsA_iSize);
    atexit_atonexit(atexit_Workshop_UpdatePositionAndMakeStaticItemsA);
}
}   // namespace ns_init_Workshop_UpdatePositionAndMakeStaticItemsA

// @f4 0x1429b9c00
namespace ns_init_Workshop_UpdatePositionItemsA {
extern unsigned char Workshop_UpdatePositionItemsA[];
extern unsigned char Workshop_UpdatePositionItemsA_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_Workshop_UpdatePositionItemsA();

void init_Workshop_UpdatePositionItemsA()
{
    BSTArrayHeapAllocator_ctor(Workshop_UpdatePositionItemsA);
    BSTArrayBase_ctor(Workshop_UpdatePositionItemsA_iSize);
    atexit_atonexit(atexit_Workshop_UpdatePositionItemsA);
}
}   // namespace ns_init_Workshop_UpdatePositionItemsA

// @f4 0x1429b9c30
namespace ns_init_Workshop_WireNode {
extern __m128i Workshop_WireNode_pSourceFormListRecipe;
extern int Workshop_WireNode_uiRow;
extern unsigned char Workshop_WireNode_ChildA_pBuffer[];
extern unsigned char Workshop_WireNode_ChildA_iSize[];
extern unsigned char Workshop_WireNode_bSelected;
extern unsigned int Workshop_WireNode_uiUniqueID;
extern void* Workshop_WireNode_pRecipe;
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_Workshop_WireNode();

void init_Workshop_WireNode()
{
    BSTArrayHeapAllocator_ctor(Workshop_WireNode_ChildA_pBuffer);
    BSTArrayBase_ctor(Workshop_WireNode_ChildA_iSize);
    Workshop_WireNode_pRecipe = 0;
    Workshop_WireNode_uiUniqueID = 0xffffffff;
    Workshop_WireNode_uiRow = 0;
    Workshop_WireNode_pSourceFormListRecipe = _mm_setzero_si128();
    Workshop_WireNode_bSelected = 0;
    atexit_atonexit(atexit_Workshop_WireNode);
}
}   // namespace ns_init_Workshop_WireNode

// @f4 0x1429b9c90
namespace ns_init_WorkshopAcousticSpaceAV_DO {
extern unsigned char WorkshopAcousticSpaceAV_DO_2[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_WorkshopAcousticSpaceAV_DO();

void init_WorkshopAcousticSpaceAV_DO()
{
    BGSDefaultObject_ctor(WorkshopAcousticSpaceAV_DO_2, "WorkshopAcousticSpaceAV_DO", 0x62, "Actor Value used to indicate a workshop piece should create an Acoustic Space ref when placed.");
    atexit_atonexit(atexit_WorkshopAcousticSpaceAV_DO);
}
}   // namespace ns_init_WorkshopAcousticSpaceAV_DO

// @f4 0x1429b9cd0
namespace ns_init_WorkshopAcousticSpaceKeyword_DO {
extern unsigned char WorkshopAcousticSpaceKeyword_DO_2[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_WorkshopAcousticSpaceKeyword_DO();

void init_WorkshopAcousticSpaceKeyword_DO()
{
    BGSDefaultObject_ctor(WorkshopAcousticSpaceKeyword_DO_2, "WorkshopAcousticSpaceKeyword_DO", 4, "Keyword applied to AcousticSpace linked refs.");
    atexit_atonexit(atexit_WorkshopAcousticSpaceKeyword_DO);
}
}   // namespace ns_init_WorkshopAcousticSpaceKeyword_DO

// @f4 0x1429b9d10
namespace ns_init_WorkshopAcousticSpace_DO {
extern unsigned char WorkshopAcousticSpace_DO_2[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_WorkshopAcousticSpace_DO();

void init_WorkshopAcousticSpace_DO()
{
    BGSDefaultObject_ctor(WorkshopAcousticSpace_DO_2, "WorkshopAcousticSpace_DO", 0x13, "Acoustic Space to place when workshop pieces indicate they should create one.");
    atexit_atonexit(atexit_WorkshopAcousticSpace_DO);
}
}   // namespace ns_init_WorkshopAcousticSpace_DO

// @f4 0x1429b9d50
namespace ns_init_Workshop_WorkshopAllowFreeBuild_DO {
extern unsigned char Workshop_WorkshopAllowFreeBuild_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_Workshop_WorkshopAllowFreeBuild_DO();

void init_Workshop_WorkshopAllowFreeBuild_DO()
{
    BGSDefaultObject_ctor(Workshop_WorkshopAllowFreeBuild_DO, "WorkshopAllowFreeBuild_DO", 4, "Keyword to indicate that the Workshop where this keyword is found allows for free building.");
    atexit_atonexit(atexit_Workshop_WorkshopAllowFreeBuild_DO);
}
}   // namespace ns_init_Workshop_WorkshopAllowFreeBuild_DO

// @f4 0x1429b9d90
namespace ns_init_WorkshopAlwaysShowIcon {
extern unsigned char WorkshopAlwaysShowIcon_2[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_WorkshopAlwaysShowIcon();

void init_WorkshopAlwaysShowIcon()
{
    BGSDefaultObject_ctor(WorkshopAlwaysShowIcon_2, "WorkshopAlwaysShowIcon", 4, "Icon should be shown even if it doesn't pass conditions, goes on Recipe/Constructable object");
    atexit_atonexit(atexit_WorkshopAlwaysShowIcon);
}
}   // namespace ns_init_WorkshopAlwaysShowIcon

// @f4 0x1429b9dd0
namespace ns_init_WorkshopArmorRackKeyword_DO {
extern unsigned char WorkshopArmorRackKeyword_DO_2[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_WorkshopArmorRackKeyword_DO();

void init_WorkshopArmorRackKeyword_DO()
{
    BGSDefaultObject_ctor(WorkshopArmorRackKeyword_DO_2, "WorkshopArmorRackKeyword_DO", 4, "Workshop actors with this keyword are Armor Racks/Mannequins.");
    atexit_atonexit(atexit_WorkshopArmorRackKeyword_DO);
}
}   // namespace ns_init_WorkshopArmorRackKeyword_DO

// @f4 0x1429b9e10
namespace ns_init_Workshop_WorkshopBlockInteractionKeyword {
extern unsigned char Workshop_WorkshopBlockInteractionKeyword[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_Workshop_WorkshopBlockInteractionKeyword();

void init_Workshop_WorkshopBlockInteractionKeyword()
{
    BGSDefaultObject_ctor(Workshop_WorkshopBlockInteractionKeyword, "WorkshopBlockInteractionKeyword", 4, "Keyword to indicate that player interaction with the item in Workshop is blocked.");
    atexit_atonexit(atexit_Workshop_WorkshopBlockInteractionKeyword);
}
}   // namespace ns_init_Workshop_WorkshopBlockInteractionKeyword

// @f4 0x1429b9e50
namespace ns_init_Workshop_WorkshopContainerLinkKeyword {
extern unsigned char Workshop_WorkshopContainerLinkKeyword[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_Workshop_WorkshopContainerLinkKeyword();

void init_Workshop_WorkshopContainerLinkKeyword()
{
    BGSDefaultObject_ctor(Workshop_WorkshopContainerLinkKeyword, "WorkshopContainerLink", 4, "Keyword to link a workshop to its container of components.");
    atexit_atonexit(atexit_Workshop_WorkshopContainerLinkKeyword);
}
}   // namespace ns_init_Workshop_WorkshopContainerLinkKeyword

// @f4 0x1429b9e90
namespace ns_init_WorkshopEditorPowerGridKeywordObject {
extern unsigned char WorkshopEditorPowerGridKeywordObject[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_WorkshopEditorPowerGridKeywordObject();

void init_WorkshopEditorPowerGridKeywordObject()
{
    BGSDefaultObject_ctor(WorkshopEditorPowerGridKeywordObject, "WorkshopEditorPowerGridLink", 4, "Keyword used to link Workshop Power Connectors together in the editor.");
    atexit_atonexit(atexit_WorkshopEditorPowerGridKeywordObject);
}
}   // namespace ns_init_WorkshopEditorPowerGridKeywordObject

// @f4 0x1429b9ed0
namespace ns_init_Workshop_WorkshopHideHappinessBarAVObject {
extern unsigned char Workshop_WorkshopHideHappinessBarAVObject[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_Workshop_WorkshopHideHappinessBarAVObject();

void init_Workshop_WorkshopHideHappinessBarAVObject()
{
    BGSDefaultObject_ctor(Workshop_WorkshopHideHappinessBarAVObject, "WorkshopHideHappinessBarAVObject", 0x62, "Actor Value used on Workshop references to hide the Happiness bar if nonzero.");
    atexit_atonexit(atexit_Workshop_WorkshopHideHappinessBarAVObject);
}
}   // namespace ns_init_Workshop_WorkshopHideHappinessBarAVObject

// @f4 0x1429b9f10
namespace ns_init_WorkshopIconWire {
extern unsigned char WorkshopIconWire_2[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_WorkshopIconWire();

void init_WorkshopIconWire()
{
    BGSDefaultObject_ctor(WorkshopIconWire_2, "WorkshopIconWire", 4, "Keyword for wire art object");
    atexit_atonexit(atexit_WorkshopIconWire);
}
}   // namespace ns_init_WorkshopIconWire

// @f4 0x1429b9f50
namespace ns_init_WorkshopIgnoreNonRefOccupiedSnapPoint {
extern unsigned char WorkshopIgnoreNonRefOccupiedSnapPoint_2[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_WorkshopIgnoreNonRefOccupiedSnapPoint();

void init_WorkshopIgnoreNonRefOccupiedSnapPoint()
{
    BGSDefaultObject_ctor(WorkshopIgnoreNonRefOccupiedSnapPoint_2, "WorkshopIgnoreNonRefOccupiedSnapPoint", 0x62, "If nonzero, when we check the reference for occupied snap points ignore non-reference collisions.");
    atexit_atonexit(atexit_WorkshopIgnoreNonRefOccupiedSnapPoint);
}
}   // namespace ns_init_WorkshopIgnoreNonRefOccupiedSnapPoint

// @f4 0x1429b9f90
namespace ns_init_Workshop_WorkshopItemDeleteOnlyList {
extern unsigned char Workshop_WorkshopItemDeleteOnlyList[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_Workshop_WorkshopItemDeleteOnlyList();

void init_Workshop_WorkshopItemDeleteOnlyList()
{
    BGSDefaultObject_ctor(Workshop_WorkshopItemDeleteOnlyList, "WorkshopItemDeleteOnlyList", 0x5e, "FormList of items whose refs can only be deleted in workshop edit mode.");
    atexit_atonexit(atexit_Workshop_WorkshopItemDeleteOnlyList);
}
}   // namespace ns_init_Workshop_WorkshopItemDeleteOnlyList

// @f4 0x1429b9fd0
namespace ns_init_Workshop_WorkshopItemKeyword {
extern unsigned char Workshop_WorkshopItemKeyword[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_Workshop_WorkshopItemKeyword();

void init_Workshop_WorkshopItemKeyword()
{
    BGSDefaultObject_ctor(Workshop_WorkshopItemKeyword, "WorkshopItem", 4, "Keyword to signify a placed workshop item.");
    atexit_atonexit(atexit_Workshop_WorkshopItemKeyword);
}
}   // namespace ns_init_Workshop_WorkshopItemKeyword

// @f4 0x1429ba010
namespace ns_init_Workshop_WorkshopItemPlaceFailSound {
extern unsigned char Workshop_WorkshopItemPlaceFailSound[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_Workshop_WorkshopItemPlaceFailSound();

void init_Workshop_WorkshopItemPlaceFailSound()
{
    BGSDefaultObject_ctor(Workshop_WorkshopItemPlaceFailSound, "WorkshopItemPlaceFailSound", 0x84, "Default sound played when an item can not be placed.");
    atexit_atonexit(atexit_Workshop_WorkshopItemPlaceFailSound);
}
}   // namespace ns_init_Workshop_WorkshopItemPlaceFailSound

// @f4 0x1429ba050
namespace ns_init_Workshop_WorkshopKeyword {
extern unsigned char Workshop_WorkshopKeyword[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_Workshop_WorkshopKeyword();

void init_Workshop_WorkshopKeyword()
{
    BGSDefaultObject_ctor(Workshop_WorkshopKeyword, "Workshop", 4, "Keyword to signify workshop activator.");
    atexit_atonexit(atexit_Workshop_WorkshopKeyword);
}
}   // namespace ns_init_Workshop_WorkshopKeyword

// @f4 0x1429ba090
namespace ns_init_Workshop_WorkshopLinkedBuildAreaEdgeKeyword {
extern unsigned char Workshop_WorkshopLinkedBuildAreaEdgeKeyword[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_Workshop_WorkshopLinkedBuildAreaEdgeKeyword();

void init_Workshop_WorkshopLinkedBuildAreaEdgeKeyword()
{
    BGSDefaultObject_ctor(Workshop_WorkshopLinkedBuildAreaEdgeKeyword, "WorkshopLinkedBuildAreaEdgeKeyword", 4, "Buildable area edge references are linked to a workshop using this keyword.");
    atexit_atonexit(atexit_Workshop_WorkshopLinkedBuildAreaEdgeKeyword);
}
}   // namespace ns_init_Workshop_WorkshopLinkedBuildAreaEdgeKeyword

// @f4 0x1429ba0d0
namespace ns_init_Workshop_WorkshopLinkedPrimitiveKeyword {
extern unsigned char Workshop_WorkshopLinkedPrimitiveKeyword[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_Workshop_WorkshopLinkedPrimitiveKeyword();

void init_Workshop_WorkshopLinkedPrimitiveKeyword()
{
    BGSDefaultObject_ctor(Workshop_WorkshopLinkedPrimitiveKeyword, "WorkshopLinkedPrimitiveKeyword", 4, "Link one or more Primitive references to a workshop reference using this keyword to define the extents of the workshop.");
    atexit_atonexit(atexit_Workshop_WorkshopLinkedPrimitiveKeyword);
}
}   // namespace ns_init_Workshop_WorkshopLinkedPrimitiveKeyword

// @f4 0x1429ba110
namespace ns_init_Workshop_WorkshopLocationLinkKeyword {
extern unsigned char Workshop_WorkshopLocationLinkKeyword[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_Workshop_WorkshopLocationLinkKeyword();

void init_Workshop_WorkshopLocationLinkKeyword()
{
    BGSDefaultObject_ctor(Workshop_WorkshopLocationLinkKeyword, "WorkshopLocationLink", 4, "Keyword to link a location with a workshop.");
    atexit_atonexit(atexit_Workshop_WorkshopLocationLinkKeyword);
}
}   // namespace ns_init_Workshop_WorkshopLocationLinkKeyword

// @f4 0x1429ba150
namespace ns_init_Workshop_WorkshopLocationShareResourcesKeyword {
extern unsigned char Workshop_WorkshopLocationShareResourcesKeyword[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_Workshop_WorkshopLocationShareResourcesKeyword();

void init_Workshop_WorkshopLocationShareResourcesKeyword()
{
    BGSDefaultObject_ctor(Workshop_WorkshopLocationShareResourcesKeyword, "WorkshopLocationShareResourcesKeyword", 4, "Keyword to link a location to another one so that their workshop containers share resources.");
    atexit_atonexit(atexit_Workshop_WorkshopLocationShareResourcesKeyword);
}
}   // namespace ns_init_Workshop_WorkshopLocationShareResourcesKeyword

// @f4 0x1429ba190
namespace ns_init_Workshop_WorkshopMenuRootFormList {
extern unsigned char Workshop_WorkshopMenuRootFormList[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_Workshop_WorkshopMenuRootFormList();

void init_Workshop_WorkshopMenuRootFormList()
{
    BGSDefaultObject_ctor(Workshop_WorkshopMenuRootFormList, "WorkshopMenuRootFormList_DO", 0x5e, "Formatted form list of keywords and other lists used to build the workshop menu keyword hierarchy.");
    atexit_atonexit(atexit_Workshop_WorkshopMenuRootFormList);
}
}   // namespace ns_init_Workshop_WorkshopMenuRootFormList

// @f4 0x1429ba1d0
namespace ns_init_Workshop_WorkshopMissingFoodAVObject {
extern unsigned char Workshop_WorkshopMissingFoodAVObject[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_Workshop_WorkshopMissingFoodAVObject();

void init_Workshop_WorkshopMissingFoodAVObject()
{
    BGSDefaultObject_ctor(Workshop_WorkshopMissingFoodAVObject, "WorkshopMissingFoodAVObject", 0x62, "Actor Value used to indicate a Workshop has missing food resources.");
    atexit_atonexit(atexit_Workshop_WorkshopMissingFoodAVObject);
}
}   // namespace ns_init_Workshop_WorkshopMissingFoodAVObject

// @f4 0x1429ba210
namespace ns_init_Workshop_WorkshopMissingSafetyAVObject {
extern unsigned char Workshop_WorkshopMissingSafetyAVObject[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_Workshop_WorkshopMissingSafetyAVObject();

void init_Workshop_WorkshopMissingSafetyAVObject()
{
    BGSDefaultObject_ctor(Workshop_WorkshopMissingSafetyAVObject, "WorkshopMissingSafetyAVObject", 0x62, "Actor Value used to indicate a Workshop has missing safety resources.");
    atexit_atonexit(atexit_Workshop_WorkshopMissingSafetyAVObject);
}
}   // namespace ns_init_Workshop_WorkshopMissingSafetyAVObject

// @f4 0x1429ba250
namespace ns_init_Workshop_WorkshopMissingWaterAVObject {
extern unsigned char Workshop_WorkshopMissingWaterAVObject[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_Workshop_WorkshopMissingWaterAVObject();

void init_Workshop_WorkshopMissingWaterAVObject()
{
    BGSDefaultObject_ctor(Workshop_WorkshopMissingWaterAVObject, "WorkshopMissingWaterAVObject", 0x62, "Actor Value used to indicate a Workshop has missing water resources.");
    atexit_atonexit(atexit_Workshop_WorkshopMissingWaterAVObject);
}
}   // namespace ns_init_Workshop_WorkshopMissingWaterAVObject

// @f4 0x1429ba290
namespace ns_init_WorkshopNewDLC05List {
extern unsigned char WorkshopNewDLC05List[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_WorkshopNewDLC05List();

void init_WorkshopNewDLC05List()
{
    BGSDefaultObject_ctor(WorkshopNewDLC05List, "WorkshopNewDLC05_DO", 0x5e, "Workshop category keywords that we want to indicate are new in DLC05, even if they originate in Fallout4.esm");
    atexit_atonexit(atexit_WorkshopNewDLC05List);
}
}   // namespace ns_init_WorkshopNewDLC05List

// @f4 0x1429ba2d0
namespace ns_init_WorkshopNoRepairKeyword_DO {
extern unsigned char WorkshopNoRepairKeyword_DO_2[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_WorkshopNoRepairKeyword_DO();

void init_WorkshopNoRepairKeyword_DO()
{
    BGSDefaultObject_ctor(WorkshopNoRepairKeyword_DO_2, "WorkshopNoRepairKeyword_DO", 4, "Keyword indicating that this reference cannot be repaired.");
    atexit_atonexit(atexit_WorkshopNoRepairKeyword_DO);
}
}   // namespace ns_init_WorkshopNoRepairKeyword_DO

// @f4 0x1429ba310
namespace ns_init_WorkshopNoScrapKeyword_DO {
extern unsigned char WorkshopNoScrapKeyword_DO_2[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_WorkshopNoScrapKeyword_DO();

void init_WorkshopNoScrapKeyword_DO()
{
    BGSDefaultObject_ctor(WorkshopNoScrapKeyword_DO_2, "WorkshopNoScrapKeyword_DO", 4, "Keyword indicating that this reference cannot be scrapped.");
    atexit_atonexit(atexit_WorkshopNoScrapKeyword_DO);
}
}   // namespace ns_init_WorkshopNoScrapKeyword_DO

// @f4 0x1429ba350
namespace ns_init_WorkshopOverrideXBoundMaxAV {
extern unsigned char WorkshopOverrideXBoundMaxAV_2[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_WorkshopOverrideXBoundMaxAV();

void init_WorkshopOverrideXBoundMaxAV()
{
    BGSDefaultObject_ctor(WorkshopOverrideXBoundMaxAV_2, "WorkshopOverrideXBoundMaxAV", 0x62, "Actor Value used to override ONLY the maximum X bound of an item being snapped, for use in the intersection test.");
    atexit_atonexit(atexit_WorkshopOverrideXBoundMaxAV);
}
}   // namespace ns_init_WorkshopOverrideXBoundMaxAV

// @f4 0x1429ba390
namespace ns_init_WorkshopOverrideXBoundMinAV {
extern unsigned char WorkshopOverrideXBoundMinAV_2[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_WorkshopOverrideXBoundMinAV();

void init_WorkshopOverrideXBoundMinAV()
{
    BGSDefaultObject_ctor(WorkshopOverrideXBoundMinAV_2, "WorkshopOverrideXBoundMinAV", 0x62, "Actor Value used to override ONLY the minimum X bound of an item being snapped, for use in the intersection test.");
    atexit_atonexit(atexit_WorkshopOverrideXBoundMinAV);
}
}   // namespace ns_init_WorkshopOverrideXBoundMinAV

// @f4 0x1429ba3d0
namespace ns_init_WorkshopOverrideXYBoundAV {
extern unsigned char WorkshopOverrideXYBoundAV_2[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_WorkshopOverrideXYBoundAV();

void init_WorkshopOverrideXYBoundAV()
{
    BGSDefaultObject_ctor(WorkshopOverrideXYBoundAV_2, "WorkshopOverrideXYBoundAV", 0x62, "Actor Value used to override BOTH the XY bound of an item being snapped, for use in the intersection test.");
    atexit_atonexit(atexit_WorkshopOverrideXYBoundAV);
}
}   // namespace ns_init_WorkshopOverrideXYBoundAV

// @f4 0x1429ba410
namespace ns_init_WorkshopOverrideYBoundMaxAV {
extern unsigned char WorkshopOverrideYBoundMaxAV_2[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_WorkshopOverrideYBoundMaxAV();

void init_WorkshopOverrideYBoundMaxAV()
{
    BGSDefaultObject_ctor(WorkshopOverrideYBoundMaxAV_2, "WorkshopOverrideYBoundMaxAV", 0x62, "Actor Value used to override ONLY the maximum Y bound of an item being snapped, for use in the intersection test.");
    atexit_atonexit(atexit_WorkshopOverrideYBoundMaxAV);
}
}   // namespace ns_init_WorkshopOverrideYBoundMaxAV

// @f4 0x1429ba450
namespace ns_init_WorkshopOverrideYBoundMinAV {
extern unsigned char WorkshopOverrideYBoundMinAV_2[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_WorkshopOverrideYBoundMinAV();

void init_WorkshopOverrideYBoundMinAV()
{
    BGSDefaultObject_ctor(WorkshopOverrideYBoundMinAV_2, "WorkshopOverrideYBoundMinAV", 0x62, "Actor Value used to override ONLY the minimum Y bound of an item being snapped, for use in the intersection test.");
    atexit_atonexit(atexit_WorkshopOverrideYBoundMinAV);
}
}   // namespace ns_init_WorkshopOverrideYBoundMinAV

// @f4 0x1429ba490
namespace ns_init_WorkshopOverrideZBoundMaxAV {
extern unsigned char WorkshopOverrideZBoundMaxAV_2[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_WorkshopOverrideZBoundMaxAV();

void init_WorkshopOverrideZBoundMaxAV()
{
    BGSDefaultObject_ctor(WorkshopOverrideZBoundMaxAV_2, "WorkshopOverrideZBoundMaxAV", 0x62, "Actor Value used to override ONLY the maximum Z bound of an item being snapped, for use in the intersection test.");
    atexit_atonexit(atexit_WorkshopOverrideZBoundMaxAV);
}
}   // namespace ns_init_WorkshopOverrideZBoundMaxAV

// @f4 0x1429ba4d0
namespace ns_init_WorkshopOverrideZBoundMinAV {
extern unsigned char WorkshopOverrideZBoundMinAV_2[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_WorkshopOverrideZBoundMinAV();

void init_WorkshopOverrideZBoundMinAV()
{
    BGSDefaultObject_ctor(WorkshopOverrideZBoundMinAV_2, "WorkshopOverrideZBoundMinAV", 0x62, "Actor Value used to override ONLY the minimum Z bound of an item being snapped, for use in the intersection test.");
    atexit_atonexit(atexit_WorkshopOverrideZBoundMinAV);
}
}   // namespace ns_init_WorkshopOverrideZBoundMinAV

// @f4 0x1429ba510
namespace ns_init_Workshop_WorkshopPenetrationMaterialTypes {
extern unsigned char Workshop_WorkshopPenetrationMaterialTypes[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_Workshop_WorkshopPenetrationMaterialTypes();

void init_Workshop_WorkshopPenetrationMaterialTypes()
{
    BGSDefaultObject_ctor(Workshop_WorkshopPenetrationMaterialTypes, "WorkshopPenetrationMaterialTypes", 0x5e, "List of material types that workshop items with a Sink Depth can sink into.");
    atexit_atonexit(atexit_Workshop_WorkshopPenetrationMaterialTypes);
}
}   // namespace ns_init_Workshop_WorkshopPenetrationMaterialTypes

// @f4 0x1429ba550
namespace ns_init_Workshop_WorkshopPlacementWaterAllowedAV {
extern unsigned char Workshop_WorkshopPlacementWaterAllowedAV[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_Workshop_WorkshopPlacementWaterAllowedAV();

void init_Workshop_WorkshopPlacementWaterAllowedAV()
{
    BGSDefaultObject_ctor(Workshop_WorkshopPlacementWaterAllowedAV, "WorkshopPlacementWaterAllowedAV", 0x62, "Actor Value to indicate a workshop item may be placed in water. Absence of this or WorkshopPlacementWaterOnly means it may not be placed in water.");
    atexit_atonexit(atexit_Workshop_WorkshopPlacementWaterAllowedAV);
}
}   // namespace ns_init_Workshop_WorkshopPlacementWaterAllowedAV

// @f4 0x1429ba590
namespace ns_init_Workshop_WorkshopPlacementWaterOnlyAV {
extern unsigned char Workshop_WorkshopPlacementWaterOnlyAV[]; // src: PDB 1.10.155 (WorkshopPlacementWaterOnlyAV)
extern const char string_97[];    // "WorkshopPlacementWaterOnlyAV"
extern const char string_96[];    // "Actor Value to indicate a workshop item can only be placed in water."

void BGSDefaultObject_ctor(void* obj, const char* name, unsigned char type, const char* description); // src: PDB 1.10.155 (BGSDefaultObject::BGSDefaultObject)
__int64 atexit_atonexit(__int64 func); // src: PDB 1.10.155 (atexit)
void atexit_Workshop_WorkshopPlacementWaterOnlyAV(void); // src: PDB 1.10.155 (dynamic atexit destructor for 'WorkshopPlacementWaterOnlyAV')

// dynamic initializer for 'WorkshopPlacementWaterOnlyAV'  // src: PDB 1.10.155
__int64 init_Workshop_WorkshopPlacementWaterOnlyAV()
{
    BGSDefaultObject_ctor(&Workshop_WorkshopPlacementWaterOnlyAV, string_97, 0x62, string_96);
    return atexit_atonexit((__int64)atexit_Workshop_WorkshopPlacementWaterOnlyAV);
}
}   // namespace ns_init_Workshop_WorkshopPlacementWaterOnlyAV

// @f4 0x1429ba5d0
namespace ns_init_Workshop_WorkshopPlacementWaterOnlyTerrainAV {
extern unsigned char Workshop_WorkshopPlacementWaterOnlyTerrainAV[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_Workshop_WorkshopPlacementWaterOnlyTerrainAV();

void init_Workshop_WorkshopPlacementWaterOnlyTerrainAV()
{
    BGSDefaultObject_ctor(Workshop_WorkshopPlacementWaterOnlyTerrainAV, "WorkshopPlacementTerrainOnlyAV", 0x62, "Actor Value to indicate a workshop item can only be placed on terrain.");
    atexit_atonexit(atexit_Workshop_WorkshopPlacementWaterOnlyTerrainAV);
}
}   // namespace ns_init_Workshop_WorkshopPlacementWaterOnlyTerrainAV

// @f4 0x1429ba610
namespace ns_init_Workshop_WorkshopRatingBeds {
extern unsigned char Workshop_WorkshopRatingBeds[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_Workshop_WorkshopRatingBeds();

void init_Workshop_WorkshopRatingBeds()
{
    BGSDefaultObject_ctor(Workshop_WorkshopRatingBeds, "WorkshopRatingBedsKey", 4, "Keyword to link workshop beds rating with a location.");
    atexit_atonexit(atexit_Workshop_WorkshopRatingBeds);
}
}   // namespace ns_init_Workshop_WorkshopRatingBeds

// @f4 0x1429ba650
namespace ns_init_Workshop_WorkshopRatingFood {
extern unsigned char Workshop_WorkshopRatingFood[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_Workshop_WorkshopRatingFood();

void init_Workshop_WorkshopRatingFood()
{
    BGSDefaultObject_ctor(Workshop_WorkshopRatingFood, "WorkshopRatingFoodKey", 4, "Keyword to link workshop food rating with a location.");
    atexit_atonexit(atexit_Workshop_WorkshopRatingFood);
}
}   // namespace ns_init_Workshop_WorkshopRatingFood

// @f4 0x1429ba690
namespace ns_init_Workshop_WorkshopRatingHappiness {
struct WorkshopRatingKey;
struct WorkshopRatingDefault;

extern WorkshopRatingKey Workshop_WorkshopRatingHappiness;
extern const WorkshopRatingDefault string_98;

typedef void (*CleanupCallback)();
void atexit_Workshop_WorkshopRatingHappiness();
void BGSDefaultObject_ctor(WorkshopRatingKey* setting, const char* name, uint8_t type,
                  const WorkshopRatingDefault* initialValue);
int atexit_atonexit(CleanupCallback callback);

int init_Workshop_WorkshopRatingHappiness()
{
    BGSDefaultObject_ctor(&Workshop_WorkshopRatingHappiness, "WorkshopRatingHappinessKey", 4, &string_98);
    return atexit_atonexit(atexit_Workshop_WorkshopRatingHappiness);
}
}   // namespace ns_init_Workshop_WorkshopRatingHappiness

// @f4 0x1429ba6d0
namespace ns_init_Workshop_WorkshopRatingPopulation {
extern unsigned char Workshop_WorkshopRatingPopulation[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_Workshop_WorkshopRatingPopulation();

void init_Workshop_WorkshopRatingPopulation()
{
    BGSDefaultObject_ctor(Workshop_WorkshopRatingPopulation, "WorkshopRatingPopulationKey", 4, "Keyword to link workshop population rating with a location.");
    atexit_atonexit(atexit_Workshop_WorkshopRatingPopulation);
}
}   // namespace ns_init_Workshop_WorkshopRatingPopulation

// @f4 0x1429ba710
namespace ns_init_Workshop_WorkshopRatingPower {
extern unsigned char Workshop_WorkshopRatingPower[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_Workshop_WorkshopRatingPower();

void init_Workshop_WorkshopRatingPower()
{
    BGSDefaultObject_ctor(Workshop_WorkshopRatingPower, "WorkshopRatingPowerKey", 4, "Keyword to link workshop power rating with a location.");
    atexit_atonexit(atexit_Workshop_WorkshopRatingPower);
}
}   // namespace ns_init_Workshop_WorkshopRatingPower

// @f4 0x1429ba750
namespace ns_init_Workshop_WorkshopRatingSafety {
extern unsigned char Workshop_WorkshopRatingSafety[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_Workshop_WorkshopRatingSafety();

void init_Workshop_WorkshopRatingSafety()
{
    BGSDefaultObject_ctor(Workshop_WorkshopRatingSafety, "WorkshopRatingSafetyKey", 4, "Keyword to link workshop safety rating with a location.");
    atexit_atonexit(atexit_Workshop_WorkshopRatingSafety);
}
}   // namespace ns_init_Workshop_WorkshopRatingSafety

// @f4 0x1429ba790
namespace ns_init_Workshop_WorkshopRatingWater {
extern unsigned char Workshop_WorkshopRatingWater[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_Workshop_WorkshopRatingWater();

void init_Workshop_WorkshopRatingWater()
{
    BGSDefaultObject_ctor(Workshop_WorkshopRatingWater, "WorkshopRatingWaterKey", 4, "Keyword to link workshop water rating with a location.");
    atexit_atonexit(atexit_Workshop_WorkshopRatingWater);
}
}   // namespace ns_init_Workshop_WorkshopRatingWater

// @f4 0x1429ba7d0
namespace ns_init_Workshop_WorkshopResourceObjectAV {
extern unsigned char Workshop_WorkshopResourceObjectAV[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_Workshop_WorkshopResourceObjectAV();

void init_Workshop_WorkshopResourceObjectAV()
{
    BGSDefaultObject_ctor(Workshop_WorkshopResourceObjectAV, "WorkshopResourceObjectAV", 0x62, "Actor Value used to indicate an item is a Workshop Resource Object.");
    atexit_atonexit(atexit_Workshop_WorkshopResourceObjectAV);
}
}   // namespace ns_init_Workshop_WorkshopResourceObjectAV

// @f4 0x1429ba810
namespace ns_init_Workshop_WorkshopResourceProvisionerAVObject {
extern unsigned char Workshop_WorkshopResourceProvisionerAVObject[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_Workshop_WorkshopResourceProvisionerAVObject();

void init_Workshop_WorkshopResourceProvisionerAVObject()
{
    BGSDefaultObject_ctor(Workshop_WorkshopResourceProvisionerAVObject, "WorkshopResourceProvisionerAVObject", 0x62, "Actor Value used for a provisioner in Workshop.");
    atexit_atonexit(atexit_Workshop_WorkshopResourceProvisionerAVObject);
}
}   // namespace ns_init_Workshop_WorkshopResourceProvisionerAVObject

// @f4 0x1429ba850
namespace ns_init_Workshop_WorkshopResourceScavengerAVObject {
extern unsigned char Workshop_WorkshopResourceScavengerAVObject[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_Workshop_WorkshopResourceScavengerAVObject();

void init_Workshop_WorkshopResourceScavengerAVObject()
{
    BGSDefaultObject_ctor(Workshop_WorkshopResourceScavengerAVObject, "WorkshopResourceScavengerAVObject", 0x62, "Actor Value used for a scavenger in Workshop.");
    atexit_atonexit(atexit_Workshop_WorkshopResourceScavengerAVObject);
}
}   // namespace ns_init_Workshop_WorkshopResourceScavengerAVObject

// @f4 0x1429ba890
namespace ns_init_Workshop_WorkshopResourceVendorArmorAVObject {
extern unsigned char Workshop_WorkshopResourceVendorArmorAVObject[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_Workshop_WorkshopResourceVendorArmorAVObject();

void init_Workshop_WorkshopResourceVendorArmorAVObject()
{
    BGSDefaultObject_ctor(Workshop_WorkshopResourceVendorArmorAVObject, "WorkshopResourceVendorArmorAVObject", 0x62, "Actor Value used for an armor vendor in Workshop.");
    atexit_atonexit(atexit_Workshop_WorkshopResourceVendorArmorAVObject);
}
}   // namespace ns_init_Workshop_WorkshopResourceVendorArmorAVObject

// @f4 0x1429ba8d0
namespace ns_init_Workshop_WorkshopResourceVendorBarAVObject {
struct ActorValue;
extern ActorValue Workshop_WorkshopResourceVendorBarAVObject;
extern void atexit_Workshop_WorkshopResourceVendorBarAVObject();
void BGSDefaultObject_ctor(ActorValue*, const char*, uint8_t, const char*);
int atexit_atonexit(void (*)());

int init_Workshop_WorkshopResourceVendorBarAVObject()
{
    BGSDefaultObject_ctor(&Workshop_WorkshopResourceVendorBarAVObject, "WorkshopResourceVendorBarAVObject", 0x62,
                  "Actor Value used for a bar vendor in Workshop.");
    return atexit_atonexit(atexit_Workshop_WorkshopResourceVendorBarAVObject);
}
}   // namespace ns_init_Workshop_WorkshopResourceVendorBarAVObject

// @f4 0x1429ba910
namespace ns_init_Workshop_WorkshopResourceVendorClinicAVObject {
struct NamedStatic;
struct NamedStaticInfo;
extern NamedStatic Workshop_WorkshopResourceVendorClinicAVObject;
extern const NamedStaticInfo string_99;

void BGSDefaultObject_ctor(NamedStatic* object, const char* name, uint8_t kind, const NamedStaticInfo* info);
void atexit_Workshop_WorkshopResourceVendorClinicAVObject();                   // its exit-time destructor
int  atexit_atonexit(void (*function)()); // atexit

// Start-up initialiser: constructs the static object named "WorkshopResourceVendorClinicAVObject" and registers
// its destructor to run at exit.
void init_Workshop_WorkshopResourceVendorClinicAVObject()
{
    BGSDefaultObject_ctor(&Workshop_WorkshopResourceVendorClinicAVObject, "WorkshopResourceVendorClinicAVObject", 0x62, &string_99);
    atexit_atonexit(atexit_Workshop_WorkshopResourceVendorClinicAVObject);
}
}   // namespace ns_init_Workshop_WorkshopResourceVendorClinicAVObject

// @f4 0x1429ba950
namespace ns_init_Workshop_WorkshopResourceVendorClothingAVObject {
extern unsigned char Workshop_WorkshopResourceVendorClothingAVObject[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_Workshop_WorkshopResourceVendorClothingAVObject();

void init_Workshop_WorkshopResourceVendorClothingAVObject()
{
    BGSDefaultObject_ctor(Workshop_WorkshopResourceVendorClothingAVObject, "WorkshopResourceVendorClothingAVObject", 0x62, "Actor Value used for a clothing vendor in Workshop.");
    atexit_atonexit(atexit_Workshop_WorkshopResourceVendorClothingAVObject);
}
}   // namespace ns_init_Workshop_WorkshopResourceVendorClothingAVObject

// @f4 0x1429ba990
namespace ns_init_Workshop_WorkshopResourceVendorGeneralAVObject {
extern unsigned char Workshop_WorkshopResourceVendorGeneralAVObject[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_Workshop_WorkshopResourceVendorGeneralAVObject();

void init_Workshop_WorkshopResourceVendorGeneralAVObject()
{
    BGSDefaultObject_ctor(Workshop_WorkshopResourceVendorGeneralAVObject, "WorkshopResourceVendorGeneralAVObject", 0x62, "Actor Value used for a general vendor in Workshop.");
    atexit_atonexit(atexit_Workshop_WorkshopResourceVendorGeneralAVObject);
}
}   // namespace ns_init_Workshop_WorkshopResourceVendorGeneralAVObject

// @f4 0x1429ba9d0
namespace ns_init_Workshop_WorkshopResourceVendorWeaponsAVObject {
struct ActorValue;
extern ActorValue Workshop_WorkshopResourceVendorWeaponsAVObject;

void BGSDefaultObject_ctor(ActorValue* value, const char* name, uint8_t formType, const char* description);
int atexit_atonexit(void (*cleanup)());
void atexit_Workshop_WorkshopResourceVendorWeaponsAVObject();

int init_Workshop_WorkshopResourceVendorWeaponsAVObject()
{
    BGSDefaultObject_ctor(&Workshop_WorkshopResourceVendorWeaponsAVObject, "WorkshopResourceVendorWeaponsAVObject", 0x62,
                  "Actor Value used for a weapons vendor in Workshop.");
    return atexit_atonexit(atexit_Workshop_WorkshopResourceVendorWeaponsAVObject);
}
}   // namespace ns_init_Workshop_WorkshopResourceVendorWeaponsAVObject

// @f4 0x1429baa10
namespace ns_init_WorkshopScrappableKeyword {
extern unsigned char WorkshopScrappableKeyword_2[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_WorkshopScrappableKeyword();

void init_WorkshopScrappableKeyword()
{
    BGSDefaultObject_ctor(WorkshopScrappableKeyword_2, "WorkshopScrappableKeyword", 4, "Keyword indicating a constructible object represents a scrap list.");
    atexit_atonexit(atexit_WorkshopScrappableKeyword);
}
}   // namespace ns_init_WorkshopScrappableKeyword

// @f4 0x1429baa50
namespace ns_init_Workshop_WorkshopSplineObject {
extern unsigned char Workshop_WorkshopSplineObject[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_Workshop_WorkshopSplineObject();

void init_Workshop_WorkshopSplineObject()
{
    BGSDefaultObject_ctor(Workshop_WorkshopSplineObject, "WorkshopSplineObject", 0x35, "The Bendable Spline used as wire for Workshop.");
    atexit_atonexit(atexit_Workshop_WorkshopSplineObject);
}
}   // namespace ns_init_Workshop_WorkshopSplineObject

// @f4 0x1429baa90
namespace ns_init_WorkshopStackedItemParentObject {
extern unsigned char WorkshopStackedItemParentObject_2[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_WorkshopStackedItemParentObject();

void init_WorkshopStackedItemParentObject()
{
    BGSDefaultObject_ctor(WorkshopStackedItemParentObject_2, "WorkshopStackedItemParentObject", 4, "Items that are stacked on other items are linked with this keyword.");
    atexit_atonexit(atexit_WorkshopStackedItemParentObject);
}
}   // namespace ns_init_WorkshopStackedItemParentObject

// @f4 0x1429baad0
namespace ns_init_WorkshopStacksWhenSnappedAV {
extern unsigned char WorkshopStacksWhenSnappedAV_2[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_WorkshopStacksWhenSnappedAV();

void init_WorkshopStacksWhenSnappedAV()
{
    BGSDefaultObject_ctor(WorkshopStacksWhenSnappedAV_2, "WorkshopStacksWhenSnappedAV", 0x62, "If nonzero, a workshop item with this actor value stacks onto the reference it snaps to.");
    atexit_atonexit(atexit_WorkshopStacksWhenSnappedAV);
}
}   // namespace ns_init_WorkshopStacksWhenSnappedAV

// @f4 0x1429bab10
namespace ns_init_PowerUtils_WorkshopStartPoweredOffObject {
extern unsigned char PowerUtils_WorkshopStartPoweredOffObject[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PowerUtils_WorkshopStartPoweredOffObject();

void init_PowerUtils_WorkshopStartPoweredOffObject()
{
    BGSDefaultObject_ctor(PowerUtils_WorkshopStartPoweredOffObject, "WorkshopStartPoweredOffObject", 4, "Items with this keyword on them will start in a Powered Off state when placed.");
    atexit_atonexit(atexit_PowerUtils_WorkshopStartPoweredOffObject);
}
}   // namespace ns_init_PowerUtils_WorkshopStartPoweredOffObject

// @f4 0x1429bab50
namespace ns_init_PowerUtils_WorkshopStartPoweredOnObject {
extern unsigned char PowerUtils_WorkshopStartPoweredOnObject[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PowerUtils_WorkshopStartPoweredOnObject();

void init_PowerUtils_WorkshopStartPoweredOnObject()
{
    BGSDefaultObject_ctor(PowerUtils_WorkshopStartPoweredOnObject, "WorkshopStartPoweredOnObject", 4, "Items with this keyword on them will start in a Powered On state when placed.");
    atexit_atonexit(atexit_PowerUtils_WorkshopStartPoweredOnObject);
}
}   // namespace ns_init_PowerUtils_WorkshopStartPoweredOnObject

// @f4 0x1429bab90
namespace ns_init_Workshop_WorkshopUseMinimumBuildRadiusKW {
extern unsigned char Workshop_WorkshopUseMinimumBuildRadiusKW[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_Workshop_WorkshopUseMinimumBuildRadiusKW();

void init_Workshop_WorkshopUseMinimumBuildRadiusKW()
{
    BGSDefaultObject_ctor(Workshop_WorkshopUseMinimumBuildRadiusKW, "WorkshopUseMinimumBuildRadiusKW", 4, "Items having this keyword cannot be built within a minimum distance other radius-restricted items.");
    atexit_atonexit(atexit_Workshop_WorkshopUseMinimumBuildRadiusKW);
}
}   // namespace ns_init_Workshop_WorkshopUseMinimumBuildRadiusKW

// @f4 0x1429babd0
namespace ns_init_Workshop_WorkshopWallMaterialTypes {
extern unsigned char Workshop_WorkshopWallMaterialTypes[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_Workshop_WorkshopWallMaterialTypes();

void init_Workshop_WorkshopWallMaterialTypes()
{
    BGSDefaultObject_ctor(Workshop_WorkshopWallMaterialTypes, "WorkshopWallMaterialTypes", 0x5e, "FormList of materials that are associated with walls, posts, or other vertical elements.");
    atexit_atonexit(atexit_Workshop_WorkshopWallMaterialTypes);
}
}   // namespace ns_init_Workshop_WorkshopWallMaterialTypes

// @f4 0x1429bac10
namespace ns_init_Workshop_bInfiniteItems {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting Workshop_bInfiniteItems;   // INISetting "bInfiniteItems:Workshop"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_Workshop_bInfiniteItems();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bInfiniteItems:Workshop": registers it with the INISettingCollection.
// src: STRING "bInfiniteItems:Workshop" (the key of the setting at Workshop_bInfiniteItems)
void InitINISetting_bInfiniteItems_Workshop()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&Workshop_bInfiniteItems);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_Workshop_bInfiniteItems);
}
}   // namespace ns_init_Workshop_bInfiniteItems

// @f4 0x1429bac70
namespace ns_init_Workshop_bUseAutoDrop {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting Workshop_bUseAutoDrop;   // INISetting "bUseAutoDrop:Workshop"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_Workshop_bUseAutoDrop();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseAutoDrop:Workshop": registers it with the INISettingCollection.
// src: STRING "bUseAutoDrop:Workshop" (the key of the setting at Workshop_bUseAutoDrop)
void InitINISetting_bUseAutoDrop_Workshop()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&Workshop_bUseAutoDrop);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_Workshop_bUseAutoDrop);
}
}   // namespace ns_init_Workshop_bUseAutoDrop

// @f4 0x1429bacd0
namespace ns_init_Workshop_bUseDropProxy {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting Workshop_bUseDropProxy;   // INISetting "bUseDropProxy:Workshop"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_Workshop_bUseDropProxy();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseDropProxy:Workshop": registers it with the INISettingCollection.
// src: STRING "bUseDropProxy:Workshop" (the key of the setting at Workshop_bUseDropProxy)
void InitINISetting_bUseDropProxy_Workshop()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&Workshop_bUseDropProxy);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_Workshop_bUseDropProxy);
}
}   // namespace ns_init_Workshop_bUseDropProxy

// @f4 0x1429bad90
namespace ns_init_bWorkshopForceGreenDefaultShader {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bWorkshopForceGreenDefaultShader_2;   // INISetting "bWorkshopForceGreenDefaultShader:Workshop"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bWorkshopForceGreenDefaultShader();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bWorkshopForceGreenDefaultShader:Workshop": registers it with the INISettingCollection.
// src: STRING "bWorkshopForceGreenDefaultShader:Workshop" (the key of the setting at bWorkshopForceGreenDefaultShader_2)
void InitINISetting_bWorkshopForceGreenDefaultShader_Workshop()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bWorkshopForceGreenDefaultShader_2);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_bWorkshopForceGreenDefaultShader);
}
}   // namespace ns_init_bWorkshopForceGreenDefaultShader

// @f4 0x1429bae50
namespace ns_init_bWorkshopShaderOutlineByDefault {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bWorkshopShaderOutlineByDefault_2;   // INISetting "bWorkshopShaderOutlineByDefault:Workshop"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bWorkshopShaderOutlineByDefault();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bWorkshopShaderOutlineByDefault:Workshop": registers it with the INISettingCollection.
// src: STRING "bWorkshopShaderOutlineByDefault:Workshop" (the key of the setting at bWorkshopShaderOutlineByDefault_2)
void InitINISetting_bWorkshopShaderOutlineByDefault_Workshop()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bWorkshopShaderOutlineByDefault_2);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_bWorkshopShaderOutlineByDefault);
}
}   // namespace ns_init_bWorkshopShaderOutlineByDefault

// @f4 0x1429baeb0
namespace ns_init_Workshop_bWorkshopShowItemsUsedMessage {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting Workshop_bWorkshopShowItemsUsedMessage;   // INISetting "bWorkshopShowItemsUsedMessage:Workshop"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_Workshop_bWorkshopShowItemsUsedMessage();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bWorkshopShowItemsUsedMessage:Workshop": registers it with the INISettingCollection.
// src: STRING "bWorkshopShowItemsUsedMessage:Workshop" (the key of the setting at Workshop_bWorkshopShowItemsUsedMessage)
void InitINISetting_bWorkshopShowItemsUsedMessage_Workshop()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&Workshop_bWorkshopShowItemsUsedMessage);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_Workshop_bWorkshopShowItemsUsedMessage);
}
}   // namespace ns_init_Workshop_bWorkshopShowItemsUsedMessage

// @f4 0x1429baf10
namespace ns_init_bhkConvert_fBS2HkScaleSC_Workshop {
extern float fHk2BSScaleSC_Workshop;
extern float fBS2HkScaleSC_Workshop;

void init_bhkConvert_fBS2HkScaleSC_Workshop()
{
    fBS2HkScaleSC_Workshop = 1.0f / fHk2BSScaleSC_Workshop;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_Workshop

// @f4 0x1429baf30
namespace ns_init_fCreatedScrapplePhysicsRadius {
class Setting;

extern __declspec(thread) unsigned int etMemContextS_2;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS_2 = uiSaved;
}

extern Setting fCreatedScrapplePhysicsRadius_2;
void DestroyINISetting_fCreatedScrapplePhysicsRadius_Havok();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fCreatedScrapplePhysicsRadius:Havok"
void InitINISetting_fCreatedScrapplePhysicsRadius_Havok()
{
    INISettingCollection::Register(&fCreatedScrapplePhysicsRadius_2, 64.0f);
    atexit_atonexit(DestroyINISetting_fCreatedScrapplePhysicsRadius_Havok);
}
}   // namespace ns_init_fCreatedScrapplePhysicsRadius

// @f4 0x1429bafa0
namespace ns_init_Workshop_fDropModeCastDist {
class Setting;

extern __declspec(thread) unsigned int etMemContextS_2;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS_2 = uiSaved;
}

extern Setting Workshop_fDropModeCastDist;
void DestroyINISetting_fDropModeCastDist_Workshop();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fDropModeCastDist:Workshop"
void InitINISetting_fDropModeCastDist_Workshop()
{
    INISettingCollection::Register(&Workshop_fDropModeCastDist, 1.0f);
    atexit_atonexit(DestroyINISetting_fDropModeCastDist_Workshop);
}
}   // namespace ns_init_Workshop_fDropModeCastDist

// @f4 0x1429bb010
namespace ns_init_Workshop_Budget_fEffectShaderDrawCountPerGeometry {
class Setting;

extern __declspec(thread) unsigned int etMemContextS_2;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS_2 = uiSaved;
}

extern Setting Workshop_Budget_fEffectShaderDrawCountPerGeometry;
void DestroyINISetting_fEffectShaderDrawCountPerGeometry_Workshop();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fEffectShaderDrawCountPerGeometry:Workshop"
void InitINISetting_fEffectShaderDrawCountPerGeometry_Workshop()
{
    INISettingCollection::Register(&Workshop_Budget_fEffectShaderDrawCountPerGeometry, 0.75f);
    atexit_atonexit(DestroyINISetting_fEffectShaderDrawCountPerGeometry_Workshop);
}
}   // namespace ns_init_Workshop_Budget_fEffectShaderDrawCountPerGeometry

// @f4 0x1429bb080
namespace ns_init_Workshop_fItemHoldDistantSpeed {
class Setting;

extern __declspec(thread) unsigned int etMemContextS_2;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS_2 = uiSaved;
}

extern Setting Workshop_fItemHoldDistantSpeed;
void DestroyINISetting_fItemHoldDistantSpeed_Workshop();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fItemHoldDistantSpeed:Workshop"
void InitINISetting_fItemHoldDistantSpeed_Workshop()
{
    INISettingCollection::Register(&Workshop_fItemHoldDistantSpeed, 10.0f);
    atexit_atonexit(DestroyINISetting_fItemHoldDistantSpeed_Workshop);
}
}   // namespace ns_init_Workshop_fItemHoldDistantSpeed

// @f4 0x1429bb0f0
namespace ns_init_Workshop_fItemPlacementRadius {
class Setting;

extern __declspec(thread) unsigned int etMemContextS_2;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS_2 = uiSaved;
}

extern Setting Workshop_fItemPlacementRadius;
void DestroyINISetting_fItemPlacementRadius_Workshop();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fItemPlacementRadius:Workshop"
void InitINISetting_fItemPlacementRadius_Workshop()
{
    INISettingCollection::Register(&Workshop_fItemPlacementRadius, 5000.0f);
    atexit_atonexit(DestroyINISetting_fItemPlacementRadius_Workshop);
}
}   // namespace ns_init_Workshop_fItemPlacementRadius

// @f4 0x1429bb160
namespace ns_init_Workshop_fItemRotationSpeed {
class Setting;

extern __declspec(thread) unsigned int etMemContextS_2;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS_2 = uiSaved;
}

extern Setting Workshop_fItemRotationSpeed;
void DestroyINISetting_fItemRotationSpeed_Workshop();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fItemRotationSpeed:Workshop"
void InitINISetting_fItemRotationSpeed_Workshop()
{
    INISettingCollection::Register(&Workshop_fItemRotationSpeed, 5.0f);
    atexit_atonexit(DestroyINISetting_fItemRotationSpeed_Workshop);
}
}   // namespace ns_init_Workshop_fItemRotationSpeed

// @f4 0x1429bb1d0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_Workshop {
extern float DEG_15_Workshop;
extern float fMaxAngleToConsiderForwardC_Workshop;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_Workshop()
{
    fMaxAngleToConsiderForwardC_Workshop = DEG_15_Workshop;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_Workshop

// @f4 0x1429bb1f0
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_Workshop {
extern float DEG_15_Workshop;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_Workshop;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_Workshop()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_Workshop = DEG_15_Workshop;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_Workshop

// @f4 0x1429bb210
namespace ns_init_Workshop_fMaxPushAwayDistance {
class Setting;

extern __declspec(thread) unsigned int etMemContextS_2;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS_2 = uiSaved;
}

extern Setting Workshop_fMaxPushAwayDistance;
void SettingDestructor_fMaxPushAwayDistance();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fMaxPushAwayDistance"
void InitGameSetting_fMaxPushAwayDistance()
{
    GameSettingCollection::Register(&Workshop_fMaxPushAwayDistance, 1024.0f);
    atexit_atonexit(SettingDestructor_fMaxPushAwayDistance);
}
}   // namespace ns_init_Workshop_fMaxPushAwayDistance

// @f4 0x1429bb280
namespace ns_init_Workshop_fMinIntersectToleranceMult {
class Setting;

extern __declspec(thread) unsigned int etMemContextS_2;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS_2 = uiSaved;
}

extern Setting Workshop_fMinIntersectToleranceMult;
void DestroyINISetting_fMinIntersectToleranceMult_Workshop();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fMinIntersectToleranceMult:Workshop"
void InitINISetting_fMinIntersectToleranceMult_Workshop()
{
    INISettingCollection::Register(&Workshop_fMinIntersectToleranceMult, 0.5f);
    atexit_atonexit(DestroyINISetting_fMinIntersectToleranceMult_Workshop);
}
}   // namespace ns_init_Workshop_fMinIntersectToleranceMult

// @f4 0x1429bb2f0
namespace ns_init_Workshop_fPlayerOutsideBuildAreaTimerDuration {
class Setting;

extern __declspec(thread) unsigned int etMemContextS_2;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS_2 = uiSaved;
}

extern Setting Workshop_fPlayerOutsideBuildAreaTimerDuration;
void SettingDestructor_fPlayerOutsideBuildAreaTimerDuration();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fPlayerOutsideBuildAreaTimerDuration"
void InitGameSetting_fPlayerOutsideBuildAreaTimerDuration()
{
    GameSettingCollection::Register(&Workshop_fPlayerOutsideBuildAreaTimerDuration, 5.0f);
    atexit_atonexit(SettingDestructor_fPlayerOutsideBuildAreaTimerDuration);
}
}   // namespace ns_init_Workshop_fPlayerOutsideBuildAreaTimerDuration

// @f4 0x1429bb360
namespace ns_init_Workshop_fPointInFrustumRadius {
class Setting;

extern __declspec(thread) unsigned int etMemContextS_2;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS_2 = uiSaved;
}

extern Setting Workshop_fPointInFrustumRadius;
void DestroyINISetting_fPointInFrustumRadius_Workshop();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fPointInFrustumRadius:Workshop"
void InitINISetting_fPointInFrustumRadius_Workshop()
{
    INISettingCollection::Register(&Workshop_fPointInFrustumRadius, 32.0f);
    atexit_atonexit(DestroyINISetting_fPointInFrustumRadius_Workshop);
}
}   // namespace ns_init_Workshop_fPointInFrustumRadius

// @f4 0x1429bb3d0
namespace ns_init_Workshop_fRecalculateResourcesMaxTime {
class Setting;

extern __declspec(thread) unsigned int etMemContextS_2;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS_2 = uiSaved;
}

extern Setting Workshop_fRecalculateResourcesMaxTime;
void DestroyINISetting_fRecalculateResourcesMaxTime_Workshop();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fRecalculateResourcesMaxTime:Workshop"
void InitINISetting_fRecalculateResourcesMaxTime_Workshop()
{
    INISettingCollection::Register(&Workshop_fRecalculateResourcesMaxTime, 0.5f);
    atexit_atonexit(DestroyINISetting_fRecalculateResourcesMaxTime_Workshop);
}
}   // namespace ns_init_Workshop_fRecalculateResourcesMaxTime

// @f4 0x1429bb440
namespace ns_init_Movement_Constants_fSmallAngleS_Workshop {
extern float DEG_1_Workshop;
extern float fSmallAngleS_Workshop;

void init_Movement_Constants_fSmallAngleS_Workshop()
{
    fSmallAngleS_Workshop = DEG_1_Workshop;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_Workshop

// @f4 0x1429bb460
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_Workshop {
extern float DEG_1_Workshop;
extern float fSmallAngleSpeedS_Workshop;

void init_Movement_Constants_fSmallAngleSpeedS_Workshop()
{
    fSmallAngleSpeedS_Workshop = DEG_1_Workshop;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_Workshop

// @f4 0x1429bb480
namespace ns_init_Workshop_fSnapHorizontalUnits {
class Setting;

extern __declspec(thread) unsigned int etMemContextS_2;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS_2 = uiSaved;
}

extern Setting Workshop_fSnapHorizontalUnits;
void DestroyINISetting_fSnapHorizontalUnits_Workshop();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fSnapHorizontalUnits:Workshop"
void InitINISetting_fSnapHorizontalUnits_Workshop()
{
    INISettingCollection::Register(&Workshop_fSnapHorizontalUnits, 32.0f);
    atexit_atonexit(DestroyINISetting_fSnapHorizontalUnits_Workshop);
}
}   // namespace ns_init_Workshop_fSnapHorizontalUnits

// @f4 0x1429bb4f0
namespace ns_init_Workshop_fSnapRotationDegrees {
class Setting;

extern __declspec(thread) unsigned int etMemContextS_2;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS_2 = uiSaved;
}

extern Setting Workshop_fSnapRotationDegrees;
void DestroyINISetting_fSnapRotationDegrees_Workshop();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fSnapRotationDegrees:Workshop"
void InitINISetting_fSnapRotationDegrees_Workshop()
{
    INISettingCollection::Register(&Workshop_fSnapRotationDegrees, 45.0f);
    atexit_atonexit(DestroyINISetting_fSnapRotationDegrees_Workshop);
}
}   // namespace ns_init_Workshop_fSnapRotationDegrees

// @f4 0x1429bb560
namespace ns_init_Workshop_fSnapVerticalUnits {
class Setting;

extern __declspec(thread) unsigned int etMemContextS_2;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS_2 = uiSaved;
}

extern Setting Workshop_fSnapVerticalUnits;
void DestroyINISetting_fSnapVerticalUnits_Workshop();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fSnapVerticalUnits:Workshop"
void InitINISetting_fSnapVerticalUnits_Workshop()
{
    INISettingCollection::Register(&Workshop_fSnapVerticalUnits, 32.0f);
    atexit_atonexit(DestroyINISetting_fSnapVerticalUnits_Workshop);
}
}   // namespace ns_init_Workshop_fSnapVerticalUnits

// @f4 0x1429bb5d0
namespace ns_init_fWireConnectEffectColorB {
class Setting;

extern __declspec(thread) unsigned int etMemContextS_2;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS_2 = uiSaved;
}

extern Setting fWireConnectEffectColorB_2;
void DestroyINISetting_fWireConnectEffectColorB_Workshop();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fWireConnectEffectColorB:Workshop"
void InitINISetting_fWireConnectEffectColorB_Workshop()
{
    INISettingCollection::Register(&fWireConnectEffectColorB_2, 0.9f);
    atexit_atonexit(DestroyINISetting_fWireConnectEffectColorB_Workshop);
}
}   // namespace ns_init_fWireConnectEffectColorB

// @f4 0x1429bb640
namespace ns_init_fWireConnectEffectColorG {
class Setting;

extern __declspec(thread) unsigned int etMemContextS_2;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS_2 = uiSaved;
}

extern Setting fWireConnectEffectColorG_2;
void DestroyINISetting_fWireConnectEffectColorG_Workshop();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fWireConnectEffectColorG:Workshop"
void InitINISetting_fWireConnectEffectColorG_Workshop()
{
    INISettingCollection::Register(&fWireConnectEffectColorG_2, 0.8f);
    atexit_atonexit(DestroyINISetting_fWireConnectEffectColorG_Workshop);
}
}   // namespace ns_init_fWireConnectEffectColorG

// @f4 0x1429bb6b0
namespace ns_init_fWireConnectEffectColorR {
class Setting;

extern __declspec(thread) unsigned int etMemContextS_2;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS_2 = uiSaved;
}

extern Setting fWireConnectEffectColorR_2;
void DestroyINISetting_fWireConnectEffectColorR_Workshop();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fWireConnectEffectColorR:Workshop"
void InitINISetting_fWireConnectEffectColorR_Workshop()
{
    INISettingCollection::Register(&fWireConnectEffectColorR_2, 0.8f);
    atexit_atonexit(DestroyINISetting_fWireConnectEffectColorR_Workshop);
}
}   // namespace ns_init_fWireConnectEffectColorR

// @f4 0x1429bb720
namespace ns_init_Workshop_fWorkshopBuildBaseTimer {
class Setting;

extern __declspec(thread) unsigned int etMemContextS_2;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS_2 = uiSaved;
}

extern Setting Workshop_fWorkshopBuildBaseTimer;
void SettingDestructor_fWorkshopBuildBaseTimer();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fWorkshopBuildBaseTimer"
void InitGameSetting_fWorkshopBuildBaseTimer()
{
    GameSettingCollection::Register(&Workshop_fWorkshopBuildBaseTimer, 0.1f);
    atexit_atonexit(SettingDestructor_fWorkshopBuildBaseTimer);
}
}   // namespace ns_init_Workshop_fWorkshopBuildBaseTimer

// @f4 0x1429bb790
namespace ns_init_Workshop_fWorkshopBuildResourceTimer {
class Setting;

extern __declspec(thread) unsigned int etMemContextS_2;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS_2 = uiSaved;
}

extern Setting Workshop_fWorkshopBuildResourceTimer;
void SettingDestructor_fWorkshopBuildResourceTimer();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fWorkshopBuildResourceTimer"
void InitGameSetting_fWorkshopBuildResourceTimer()
{
    GameSettingCollection::Register(&Workshop_fWorkshopBuildResourceTimer, 0.4f);
    atexit_atonexit(SettingDestructor_fWorkshopBuildResourceTimer);
}
}   // namespace ns_init_Workshop_fWorkshopBuildResourceTimer

// @f4 0x1429bb800
namespace ns_init_fWorkshopDropProxyMaxZDelta {
class Setting;

extern __declspec(thread) unsigned int etMemContextS_2;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS_2 = uiSaved;
}

extern Setting fWorkshopDropProxyMaxZDelta_2;
void DestroyINISetting_fWorkshopDropProxyMaxZDelta_Workshop();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fWorkshopDropProxyMaxZDelta:Workshop"
void InitINISetting_fWorkshopDropProxyMaxZDelta_Workshop()
{
    INISettingCollection::Register(&fWorkshopDropProxyMaxZDelta_2, 1.0f);
    atexit_atonexit(DestroyINISetting_fWorkshopDropProxyMaxZDelta_Workshop);
}
}   // namespace ns_init_fWorkshopDropProxyMaxZDelta

// @f4 0x1429bb870
namespace ns_init_fWorkshopExperienceBase {
class Setting;

extern __declspec(thread) unsigned int etMemContextS_2;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS_2 = uiSaved;
}

extern Setting fWorkshopExperienceBase_2;
void SettingDestructor_fWorkshopExperienceBase();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fWorkshopExperienceBase"
void InitGameSetting_fWorkshopExperienceBase()
{
    GameSettingCollection::Register(&fWorkshopExperienceBase_2, 0.0f);
    atexit_atonexit(SettingDestructor_fWorkshopExperienceBase);
}
}   // namespace ns_init_fWorkshopExperienceBase

// @f4 0x1429bb8e0
namespace ns_init_fWorkshopExperienceMax {
class Setting;

extern __declspec(thread) unsigned int etMemContextS_2;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS_2 = uiSaved;
}

extern Setting fWorkshopExperienceMax_2;
void SettingDestructor_fWorkshopExperienceMax();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fWorkshopExperienceMax"
void InitGameSetting_fWorkshopExperienceMax()
{
    GameSettingCollection::Register(&fWorkshopExperienceMax_2, 200.0f);
    atexit_atonexit(SettingDestructor_fWorkshopExperienceMax);
}
}   // namespace ns_init_fWorkshopExperienceMax

// @f4 0x1429bb950
namespace ns_init_fWorkshopExperienceMult {
class Setting;

extern __declspec(thread) unsigned int etMemContextS_2;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS_2 = uiSaved;
}

extern Setting fWorkshopExperienceMult_2;
void SettingDestructor_fWorkshopExperienceMult();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fWorkshopExperienceMult"
void InitGameSetting_fWorkshopExperienceMult()
{
    GameSettingCollection::Register(&fWorkshopExperienceMult_2, 0.5f);
    atexit_atonexit(SettingDestructor_fWorkshopExperienceMult);
}
}   // namespace ns_init_fWorkshopExperienceMult

// @f4 0x1429bb9c0
namespace ns_init_Workshop_fWorkshopForwardCastMaxXYBound {
class Setting;

extern __declspec(thread) unsigned int etMemContextS_2;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS_2 = uiSaved;
}

extern Setting Workshop_fWorkshopForwardCastMaxXYBound;
void DestroyINISetting_fWorkshopForwardCastMaxXYBound_Workshop();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fWorkshopForwardCastMaxXYBound:Workshop"
void InitINISetting_fWorkshopForwardCastMaxXYBound_Workshop()
{
    INISettingCollection::Register(&Workshop_fWorkshopForwardCastMaxXYBound, 0.75f);
    atexit_atonexit(DestroyINISetting_fWorkshopForwardCastMaxXYBound_Workshop);
}
}   // namespace ns_init_Workshop_fWorkshopForwardCastMaxXYBound

// @f4 0x1429bba30
namespace ns_init_Workshop_fWorkshopItemConnectPointQueryRadius {
class Setting;

extern __declspec(thread) unsigned int etMemContextS_2;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS_2 = uiSaved;
}

extern Setting Workshop_fWorkshopItemConnectPointQueryRadius;
void DestroyINISetting_fWorkshopItemConnectPointQueryRadius_Workshop();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fWorkshopItemConnectPointQueryRadius:Workshop"
void InitINISetting_fWorkshopItemConnectPointQueryRadius_Workshop()
{
    INISettingCollection::Register(&Workshop_fWorkshopItemConnectPointQueryRadius, 48.0f);
    atexit_atonexit(DestroyINISetting_fWorkshopItemConnectPointQueryRadius_Workshop);
}
}   // namespace ns_init_Workshop_fWorkshopItemConnectPointQueryRadius

// @f4 0x1429bbaa0
namespace ns_init_fWorkshopItemWouldBeSnappedDistance {
class Setting;

extern __declspec(thread) unsigned int etMemContextS_2;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS_2 = uiSaved;
}

extern Setting fWorkshopItemWouldBeSnappedDistance_2;
void DestroyINISetting_fWorkshopItemWouldBeSnappedDistance_Workshop();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fWorkshopItemWouldBeSnappedDistance:Workshop"
void InitINISetting_fWorkshopItemWouldBeSnappedDistance_Workshop()
{
    INISettingCollection::Register(&fWorkshopItemWouldBeSnappedDistance_2, 8.0f);
    atexit_atonexit(DestroyINISetting_fWorkshopItemWouldBeSnappedDistance_Workshop);
}
}   // namespace ns_init_fWorkshopItemWouldBeSnappedDistance

// @f4 0x1429bbb10
namespace ns_init_Workshop_fWorkshopRepairComponentMult {
class Setting;

extern __declspec(thread) unsigned int etMemContextS_2;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS_2 = uiSaved;
}

extern Setting Workshop_fWorkshopRepairComponentMult;
void SettingDestructor_fWorkshopRepairComponentMult();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fWorkshopRepairComponentMult"
void InitGameSetting_fWorkshopRepairComponentMult()
{
    GameSettingCollection::Register(&Workshop_fWorkshopRepairComponentMult, 0.1f);
    atexit_atonexit(SettingDestructor_fWorkshopRepairComponentMult);
}
}   // namespace ns_init_Workshop_fWorkshopRepairComponentMult

// @f4 0x1429bbb80
namespace ns_init_Workshop_fWorkshopRestrictedBuildMaxFloraRadius {
class Setting;

extern __declspec(thread) unsigned int etMemContextS_2;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS_2 = uiSaved;
}

extern Setting Workshop_fWorkshopRestrictedBuildMaxFloraRadius;
void SettingDestructor_fWorkshopRestrictedBuildMaxFloraRadius();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fWorkshopRestrictedBuildMaxFloraRadius"
void InitGameSetting_fWorkshopRestrictedBuildMaxFloraRadius()
{
    GameSettingCollection::Register(&Workshop_fWorkshopRestrictedBuildMaxFloraRadius, 50.0f);
    atexit_atonexit(SettingDestructor_fWorkshopRestrictedBuildMaxFloraRadius);
}
}   // namespace ns_init_Workshop_fWorkshopRestrictedBuildMaxFloraRadius

// @f4 0x1429bbbf0
namespace ns_init_Workshop_fWorkshopRestrictedBuildMaxKeywordRadius {
class Setting;

extern __declspec(thread) unsigned int etMemContextS_2;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS_2 = uiSaved;
}

extern Setting Workshop_fWorkshopRestrictedBuildMaxKeywordRadius;
void SettingDestructor_fWorkshopRestrictedBuildMaxKeywordRadius();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fWorkshopRestrictedBuildMaxKeywordRadius"
void InitGameSetting_fWorkshopRestrictedBuildMaxKeywordRadius()
{
    GameSettingCollection::Register(&Workshop_fWorkshopRestrictedBuildMaxKeywordRadius, 50.0f);
    atexit_atonexit(SettingDestructor_fWorkshopRestrictedBuildMaxKeywordRadius);
}
}   // namespace ns_init_Workshop_fWorkshopRestrictedBuildMaxKeywordRadius

// @f4 0x1429bbc60
namespace ns_init_Workshop_fWorkshopRestrictedBuildMaxTurretRadius {
class Setting;

extern __declspec(thread) unsigned int etMemContextS_2;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS_2 = uiSaved;
}

extern Setting Workshop_fWorkshopRestrictedBuildMaxTurretRadius;
void SettingDestructor_fWorkshopRestrictedBuildMaxTurretRadius();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fWorkshopRestrictedBuildMaxTurretRadius"
void InitGameSetting_fWorkshopRestrictedBuildMaxTurretRadius()
{
    GameSettingCollection::Register(&Workshop_fWorkshopRestrictedBuildMaxTurretRadius, 70.0f);
    atexit_atonexit(SettingDestructor_fWorkshopRestrictedBuildMaxTurretRadius);
}
}   // namespace ns_init_Workshop_fWorkshopRestrictedBuildMaxTurretRadius

// @f4 0x1429bbcd0
namespace ns_init_Workshop_fWorkshopRestrictedBuildSpacing {
class Setting;

extern __declspec(thread) unsigned int etMemContextS_2;
void SettingT_GameSettingCollection_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(apSetting);
    etMemContextS_2 = uiSaved;
}

extern Setting Workshop_fWorkshopRestrictedBuildSpacing;
void SettingDestructor_fWorkshopRestrictedBuildSpacing();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fWorkshopRestrictedBuildSpacing"
void InitGameSetting_fWorkshopRestrictedBuildSpacing()
{
    GameSettingCollection::Register(&Workshop_fWorkshopRestrictedBuildSpacing, 32.0f);
    atexit_atonexit(SettingDestructor_fWorkshopRestrictedBuildSpacing);
}
}   // namespace ns_init_Workshop_fWorkshopRestrictedBuildSpacing

// @f4 0x1429bbd40
namespace ns_init_fWorkshopShaderOutlineBurstAmount {
class Setting;

extern __declspec(thread) unsigned int etMemContextS_2;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS_2 = uiSaved;
}

extern Setting fWorkshopShaderOutlineBurstAmount_2;
void DestroyINISetting_fWorkshopShaderOutlineBurstAmount_Workshop();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fWorkshopShaderOutlineBurstAmount:Workshop"
void InitINISetting_fWorkshopShaderOutlineBurstAmount_Workshop()
{
    INISettingCollection::Register(&fWorkshopShaderOutlineBurstAmount_2, -2.0f);
    atexit_atonexit(DestroyINISetting_fWorkshopShaderOutlineBurstAmount_Workshop);
}
}   // namespace ns_init_fWorkshopShaderOutlineBurstAmount

// @f4 0x1429bbe20
namespace ns_init_Workshop_fWorkshopShapeCastMinNormal {
class Setting;

extern __declspec(thread) unsigned int etMemContextS_2;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS_2 = uiSaved;
}

extern Setting Workshop_fWorkshopShapeCastMinNormal;
void DestroyINISetting_fWorkshopShapeCastMinNormal_Workshop();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fWorkshopShapeCastMinNormal:Workshop"
void InitINISetting_fWorkshopShapeCastMinNormal_Workshop()
{
    INISettingCollection::Register(&Workshop_fWorkshopShapeCastMinNormal, 0.8f);
    atexit_atonexit(DestroyINISetting_fWorkshopShapeCastMinNormal_Workshop);
}
}   // namespace ns_init_Workshop_fWorkshopShapeCastMinNormal

// @f4 0x1429bbe90
namespace ns_init_Workshop_fWorkshopShelterCheckHeight {
class Setting;

extern __declspec(thread) unsigned int etMemContextS_2;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS_2 = uiSaved;
}

extern Setting Workshop_fWorkshopShelterCheckHeight;
void DestroyINISetting_fWorkshopShelterCheckHeight_Workshop();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fWorkshopShelterCheckHeight:Workshop"
void InitINISetting_fWorkshopShelterCheckHeight_Workshop()
{
    INISettingCollection::Register(&Workshop_fWorkshopShelterCheckHeight, 500.0f);
    atexit_atonexit(DestroyINISetting_fWorkshopShelterCheckHeight_Workshop);
}
}   // namespace ns_init_Workshop_fWorkshopShelterCheckHeight

// @f4 0x1429bbf70
namespace ns_init_Workshop_fWorkshopSnapIntersectOffset {
class Setting;

extern __declspec(thread) unsigned int etMemContextS_2;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS_2 = uiSaved;
}

extern Setting Workshop_fWorkshopSnapIntersectOffset;
void DestroyINISetting_fWorkshopSnapIntersectOffset_Workshop();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fWorkshopSnapIntersectOffset:Workshop"
void InitINISetting_fWorkshopSnapIntersectOffset_Workshop()
{
    INISettingCollection::Register(&Workshop_fWorkshopSnapIntersectOffset, 32.0f);
    atexit_atonexit(DestroyINISetting_fWorkshopSnapIntersectOffset_Workshop);
}
}   // namespace ns_init_Workshop_fWorkshopSnapIntersectOffset

// @f4 0x1429bbfe0
namespace ns_init_Workshop_fWorkshopSnapIntersectTolerance {
class Setting;

extern __declspec(thread) unsigned int etMemContextS_2;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS_2 = uiSaved;
}

extern Setting Workshop_fWorkshopSnapIntersectTolerance;
void DestroyINISetting_fWorkshopSnapIntersectTolerance_Workshop();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fWorkshopSnapIntersectTolerance:Workshop"
void InitINISetting_fWorkshopSnapIntersectTolerance_Workshop()
{
    INISettingCollection::Register(&Workshop_fWorkshopSnapIntersectTolerance, 15.0f);
    atexit_atonexit(DestroyINISetting_fWorkshopSnapIntersectTolerance_Workshop);
}
}   // namespace ns_init_Workshop_fWorkshopSnapIntersectTolerance

// @f4 0x1429bc130
namespace ns_init_Workshop_fWorkshopSupportedItemBoundsMult {
class Setting;

extern __declspec(thread) unsigned int etMemContextS_2;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS_2 = uiSaved;
}

extern Setting Workshop_fWorkshopSupportedItemBoundsMult;
void DestroyINISetting_fWorkshopSupportedItemBoundsMult_Workshop();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fWorkshopSupportedItemBoundsMult:Workshop"
void InitINISetting_fWorkshopSupportedItemBoundsMult_Workshop()
{
    INISettingCollection::Register(&Workshop_fWorkshopSupportedItemBoundsMult, 0.9f);
    atexit_atonexit(DestroyINISetting_fWorkshopSupportedItemBoundsMult_Workshop);
}
}   // namespace ns_init_Workshop_fWorkshopSupportedItemBoundsMult

// @f4 0x1429bc1a0
namespace ns_init_Workshop_fWorkshopSupportedItemRayCastLength {
class Setting;

extern __declspec(thread) unsigned int etMemContextS_2;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS_2 = uiSaved;
}

extern Setting Workshop_fWorkshopSupportedItemRayCastLength;
void DestroyINISetting_fWorkshopSupportedItemRayCastLength_Workshop();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fWorkshopSupportedItemRayCastLength:Workshop"
void InitINISetting_fWorkshopSupportedItemRayCastLength_Workshop()
{
    INISettingCollection::Register(&Workshop_fWorkshopSupportedItemRayCastLength, 64.0f);
    atexit_atonexit(DestroyINISetting_fWorkshopSupportedItemRayCastLength_Workshop);
}
}   // namespace ns_init_Workshop_fWorkshopSupportedItemRayCastLength

// @f4 0x1429bc210
namespace ns_init_Workshop_fWorkshopSupportedItemRayCastStart {
class Setting;

extern __declspec(thread) unsigned int etMemContextS_2;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS_2 = uiSaved;
}

extern Setting Workshop_fWorkshopSupportedItemRayCastStart;
void DestroyINISetting_fWorkshopSupportedItemRayCastStart_Workshop();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fWorkshopSupportedItemRayCastStart:Workshop"
void InitINISetting_fWorkshopSupportedItemRayCastStart_Workshop()
{
    INISettingCollection::Register(&Workshop_fWorkshopSupportedItemRayCastStart, 16.0f);
    atexit_atonexit(DestroyINISetting_fWorkshopSupportedItemRayCastStart_Workshop);
}
}   // namespace ns_init_Workshop_fWorkshopSupportedItemRayCastStart

// @f4 0x1429bc280
namespace ns_init_Workshop_fWorkshopThinItemCeilingCheckHeight {
class Setting;

extern __declspec(thread) unsigned int etMemContextS_2;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS_2 = uiSaved;
}

extern Setting Workshop_fWorkshopThinItemCeilingCheckHeight;
void DestroyINISetting_fWorkshopThinItemCeilingCheckHeight_Workshop();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fWorkshopThinItemCeilingCheckHeight:Workshop"
void InitINISetting_fWorkshopThinItemCeilingCheckHeight_Workshop()
{
    INISettingCollection::Register(&Workshop_fWorkshopThinItemCeilingCheckHeight, 16.0f);
    atexit_atonexit(DestroyINISetting_fWorkshopThinItemCeilingCheckHeight_Workshop);
}
}   // namespace ns_init_Workshop_fWorkshopThinItemCeilingCheckHeight

// @f4 0x1429bc360
namespace ns_init_Workshop_hCurrentPowerConnection {
extern int BSUntypedPointerHandle_21_5_hNull;
extern int Workshop_hCurrentPowerConnection;

void init_Workshop_hCurrentPowerConnection()
{
	Workshop_hCurrentPowerConnection = BSUntypedPointerHandle_21_5_hNull;
}
}   // namespace ns_init_Workshop_hCurrentPowerConnection

// @f4 0x1429bc370
namespace ns_init_Workshop_hCurrentSettledRef {
extern int BSUntypedPointerHandle_21_5_hNull;
extern int Workshop_hCurrentSettledRef;

void init_Workshop_hCurrentSettledRef()
{
	Workshop_hCurrentSettledRef = BSUntypedPointerHandle_21_5_hNull;
}
}   // namespace ns_init_Workshop_hCurrentSettledRef

// @f4 0x1429bc380
namespace ns_init_Workshop_hCurrentWorkshop {
extern int BSUntypedPointerHandle_21_5_hNull;
extern int Workshop_hCurrentWorkshop;

void init_Workshop_hCurrentWorkshop()
{
	Workshop_hCurrentWorkshop = BSUntypedPointerHandle_21_5_hNull;
}
}   // namespace ns_init_Workshop_hCurrentWorkshop

// @f4 0x1429bc390
namespace ns_init_Workshop_hEditSplineConnection {
extern int BSUntypedPointerHandle_21_5_hNull;
extern int Workshop_hEditSplineConnection;

void init_Workshop_hEditSplineConnection()
{
	Workshop_hEditSplineConnection = BSUntypedPointerHandle_21_5_hNull;
}
}   // namespace ns_init_Workshop_hEditSplineConnection

// @f4 0x1429bc3a0
namespace ns_init_Workshop_hFirstPowerConnection {
extern int BSUntypedPointerHandle_21_5_hNull;
extern int Workshop_hFirstPowerConnection;

void init_Workshop_hFirstPowerConnection()
{
	Workshop_hFirstPowerConnection = BSUntypedPointerHandle_21_5_hNull;
}
}   // namespace ns_init_Workshop_hFirstPowerConnection

// @f4 0x1429bc3b0
namespace ns_init_Workshop_hLastPlacedSplineMarker {
extern int BSUntypedPointerHandle_21_5_hNull;
extern int Workshop_hLastPlacedSplineMarker;

void init_Workshop_hLastPlacedSplineMarker()
{
	Workshop_hLastPlacedSplineMarker = BSUntypedPointerHandle_21_5_hNull;
}
}   // namespace ns_init_Workshop_hLastPlacedSplineMarker

// @f4 0x1429bc3c0
namespace ns_init_Workshop_hLastWorkshop {
extern int BSUntypedPointerHandle_21_5_hNull;
extern int Workshop_hLastWorkshop;

void init_Workshop_hLastWorkshop()
{
	Workshop_hLastWorkshop = BSUntypedPointerHandle_21_5_hNull;
}
}   // namespace ns_init_Workshop_hLastWorkshop

// @f4 0x1429bc3d0
namespace ns_init_Workshop_hPlacementItem {
extern int BSUntypedPointerHandle_21_5_hNull;
extern int Workshop_hPlacementItem;

void init_Workshop_hPlacementItem()
{
	Workshop_hPlacementItem = BSUntypedPointerHandle_21_5_hNull;
}
}   // namespace ns_init_Workshop_hPlacementItem

// @f4 0x1429bc3e0
namespace ns_init_PowerUtils_hSparksRefr {
extern int BSUntypedPointerHandle_21_5_hNull;
extern int PowerUtils_hSparksRefr;

void init_PowerUtils_hSparksRefr()
{
	PowerUtils_hSparksRefr = BSUntypedPointerHandle_21_5_hNull;
}
}   // namespace ns_init_PowerUtils_hSparksRefr

// @f4 0x1429bc3f0
namespace ns_init_Workshop_kLastGroundInfo {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apAllocator);   // BSTArrayHeapAllocator::BSTArrayHeapAllocator
void BSTArrayBase_ctor(BSTArrayBase* apBase);                 // BSTArrayBase::BSTArrayBase
void atexit_Workshop_kLastGroundInfo();                                     // atexit destructor for kLastGroundInfo
int atexit_atonexit(void (*apFunc)());                      // atexit

// Workshop's last ground info (layout from the initializer; member names are descriptive guesses).
struct WorkshopGroundInfo {
    BSTArrayHeapAllocator kHitsData;    // 0x00
    BSTArrayBase kHits;                 // 0x10
    uint32_t uiPad14;
    uint64_t uiReserved18;
    uint64_t uiReserved20;
    void* pGroundRef;                   // 0x28
    void* pGroundObject;                // 0x30
    float fMinX;                        // 0x38
    float fMinY;                        // 0x3c
    __declspec(align(16)) float fBoundMinX;   // 0x40
    float fBoundMinY;                   // 0x44
    float fBoundMinZ;                   // 0x48
    float fBoundMinW;                   // 0x4c
    uint32_t uiCellX;                   // 0x50
    uint32_t uiCellY;                   // 0x54
    uint32_t uiValid;                   // 0x58
};

extern WorkshopGroundInfo Workshop_kLastGroundInfo;   // Workshop::kLastGroundInfo

// src: PC_PDB_2019 0x1429bc3f0 (Workshop::`dynamic initializer for 'kLastGroundInfo'')
void init_Workshop_kLastGroundInfo()
{
    BSTArrayHeapAllocator_ctor(&Workshop_kLastGroundInfo.kHitsData);
    BSTArrayBase_ctor(&Workshop_kLastGroundInfo.kHits);
    Workshop_kLastGroundInfo.pGroundRef = 0;
    Workshop_kLastGroundInfo.pGroundObject = 0;
    Workshop_kLastGroundInfo.fMinX = -3.402823466e+38f;
    Workshop_kLastGroundInfo.fMinY = -3.402823466e+38f;
    Workshop_kLastGroundInfo.fBoundMinX = -3.402823466e+38f;
    Workshop_kLastGroundInfo.fBoundMinY = -3.402823466e+38f;
    Workshop_kLastGroundInfo.fBoundMinZ = 0.0f;
    Workshop_kLastGroundInfo.fBoundMinW = 0.0f;
    Workshop_kLastGroundInfo.uiCellX = 0x7fffffff;
    Workshop_kLastGroundInfo.uiCellY = 0x7fffffff;
    Workshop_kLastGroundInfo.uiValid = 1;
    atexit_atonexit(atexit_Workshop_kLastGroundInfo);
}
}   // namespace ns_init_Workshop_kLastGroundInfo

// @f4 0x1429bc470
namespace ns_init_Workshop_kReferenceEventSink {
void atexit_Workshop_kReferenceEventSink();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object kReferenceEventSink is statically initialised with the Workshop::WorkshopReferenceEventSink vtable)
// Registers the exit-time destructor of that Workshop::WorkshopReferenceEventSink object.
int RegisterExitDestructor_Workshop_WorkshopReferenceEventSink()
{
    return atexit_atonexit(atexit_Workshop_kReferenceEventSink);
}
}   // namespace ns_init_Workshop_kReferenceEventSink

// @f4 0x1429bc480
namespace ns_init_Workshop_ppAssignmentCategoryActorValueFormsA {
struct Entry { char unknown000[0x38]; };
struct Globals { char unknown000[0x358]; void* first; char unknown360[8]; void* second; };
Globals* BSTSingletonImplicit_ActorValue_QInstance();
struct Table { void* first; void* second; Entry* entries[9]; };
extern Table Workshop_ppAssignmentCategoryActorValueFormsA_1;
extern Entry Workshop_WorkshopResourceProvisionerAVObject[8];

// src: PC_PDB_2019 0x1429bc480
void init_Workshop_ppAssignmentCategoryActorValueFormsA()
{
    Workshop_ppAssignmentCategoryActorValueFormsA_1.first = BSTSingletonImplicit_ActorValue_QInstance()->first;
    Workshop_ppAssignmentCategoryActorValueFormsA_1.second = BSTSingletonImplicit_ActorValue_QInstance()->second;
    for (int32_t i = 0; i < 8; ++i)
        Workshop_ppAssignmentCategoryActorValueFormsA_1.entries[i] = &Workshop_WorkshopResourceProvisionerAVObject[i];
    memset(&Workshop_ppAssignmentCategoryActorValueFormsA_1.entries[8], 0, sizeof(Entry*));
}
}   // namespace ns_init_Workshop_ppAssignmentCategoryActorValueFormsA

// @f4 0x1429bc6b0
namespace ns_init_Workshop_sWorkshopCannotRepairItemPrompt {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS_2;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char Workshop_sWorkshopCannotRepairItemPrompt[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_Workshop_sWorkshopCannotRepairItemPrompt();
int atexit_atonexit(void (*callback)());

// src: string sWorkshopCannotRepairItemPrompt; registers the game setting and its exit handler.
int RegisterSWorkshopCannotRepairItemPrompt() {
    const uint32_t previousCategory = etMemContextS_2;
    etMemContextS_2 = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(Workshop_sWorkshopCannotRepairItemPrompt);
    etMemContextS_2 = previousCategory;
    return atexit_atonexit(atexit_Workshop_sWorkshopCannotRepairItemPrompt);
}
}   // namespace ns_init_Workshop_sWorkshopCannotRepairItemPrompt

// @f4 0x1429bc710
namespace ns_init_Workshop_sWorkshopContainerContentsTransferred {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS_2;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char Workshop_sWorkshopContainerContentsTransferred[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_Workshop_sWorkshopContainerContentsTransferred();
int atexit_atonexit(void (*callback)());

// src: string sWorkshopContainerContentsTransferred; registers the game setting and its exit handler.
int RegisterSWorkshopContainerContentsTransferred() {
    const uint32_t previousCategory = etMemContextS_2;
    etMemContextS_2 = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(Workshop_sWorkshopContainerContentsTransferred);
    etMemContextS_2 = previousCategory;
    return atexit_atonexit(atexit_Workshop_sWorkshopContainerContentsTransferred);
}
}   // namespace ns_init_Workshop_sWorkshopContainerContentsTransferred

// @f4 0x1429bc770
namespace ns_init_Workshop_sWorkshopItemStored {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS_2;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char Workshop_sWorkshopItemStored[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_Workshop_sWorkshopItemStored();
int atexit_atonexit(void (*callback)());

// src: string sWorkshopItemStored; registers the game setting and its exit handler.
int RegisterSWorkshopItemStored() {
    const uint32_t previousCategory = etMemContextS_2;
    etMemContextS_2 = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(Workshop_sWorkshopItemStored);
    etMemContextS_2 = previousCategory;
    return atexit_atonexit(atexit_Workshop_sWorkshopItemStored);
}
}   // namespace ns_init_Workshop_sWorkshopItemStored

// @f4 0x1429bc7d0
namespace ns_init_Workshop_sWorkshopItemsUsed {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS_2;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char Workshop_sWorkshopItemsUsed[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_Workshop_sWorkshopItemsUsed();
int atexit_atonexit(void (*callback)());

// src: string sWorkshopItemsUsed; registers the game setting and its exit handler.
int RegisterSWorkshopItemsUsed() {
    const uint32_t previousCategory = etMemContextS_2;
    etMemContextS_2 = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(Workshop_sWorkshopItemsUsed);
    etMemContextS_2 = previousCategory;
    return atexit_atonexit(atexit_Workshop_sWorkshopItemsUsed);
}
}   // namespace ns_init_Workshop_sWorkshopItemsUsed

// @f4 0x1429bc9b0
namespace ns_init_sWorkshopMenuScrapText {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS_2;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char sWorkshopMenuScrapText_2[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_sWorkshopMenuScrapText();
int atexit_atonexit(void (*callback)());

// src: string sWorkshopMenuScrapText; registers the game setting and its exit handler.
int RegisterSWorkshopMenuScrapText() {
    const uint32_t previousCategory = etMemContextS_2;
    etMemContextS_2 = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(sWorkshopMenuScrapText_2);
    etMemContextS_2 = previousCategory;
    return atexit_atonexit(atexit_sWorkshopMenuScrapText);
}
}   // namespace ns_init_sWorkshopMenuScrapText

// @f4 0x1429bca10
namespace ns_init_Workshop_sWorkshopRatingBeds {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS_2;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char Workshop_sWorkshopRatingBeds[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_Workshop_sWorkshopRatingBeds();
int atexit_atonexit(void (*callback)());

// src: string sWorkshopRatingBeds; registers the game setting and its exit handler.
int RegisterSWorkshopRatingBeds() {
    const uint32_t previousCategory = etMemContextS_2;
    etMemContextS_2 = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(Workshop_sWorkshopRatingBeds);
    etMemContextS_2 = previousCategory;
    return atexit_atonexit(atexit_Workshop_sWorkshopRatingBeds);
}
}   // namespace ns_init_Workshop_sWorkshopRatingBeds

// @f4 0x1429bca70
namespace ns_init_Workshop_sWorkshopRatingFood {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS_2;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char Workshop_sWorkshopRatingFood[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_Workshop_sWorkshopRatingFood();
int atexit_atonexit(void (*callback)());

// src: string sWorkshopRatingFood; registers the game setting and its exit handler.
int RegisterSWorkshopRatingFood() {
    const uint32_t previousCategory = etMemContextS_2;
    etMemContextS_2 = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(Workshop_sWorkshopRatingFood);
    etMemContextS_2 = previousCategory;
    return atexit_atonexit(atexit_Workshop_sWorkshopRatingFood);
}
}   // namespace ns_init_Workshop_sWorkshopRatingFood

// @f4 0x1429bcad0
namespace ns_init_Workshop_sWorkshopRatingHappiness {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS_2;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char Workshop_sWorkshopRatingHappiness[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_Workshop_sWorkshopRatingHappiness();
int atexit_atonexit(void (*callback)());

// src: string sWorkshopRatingHappiness; registers the game setting and its exit handler.
int RegisterSWorkshopRatingHappiness() {
    const uint32_t previousCategory = etMemContextS_2;
    etMemContextS_2 = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(Workshop_sWorkshopRatingHappiness);
    etMemContextS_2 = previousCategory;
    return atexit_atonexit(atexit_Workshop_sWorkshopRatingHappiness);
}
}   // namespace ns_init_Workshop_sWorkshopRatingHappiness

// @f4 0x1429bcb30
namespace ns_init_Workshop_sWorkshopRatingPopulation {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS_2;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char Workshop_sWorkshopRatingPopulation[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_Workshop_sWorkshopRatingPopulation();
int atexit_atonexit(void (*callback)());

// src: string sWorkshopRatingPopulation; registers the game setting and its exit handler.
int RegisterSWorkshopRatingPopulation() {
    const uint32_t previousCategory = etMemContextS_2;
    etMemContextS_2 = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(Workshop_sWorkshopRatingPopulation);
    etMemContextS_2 = previousCategory;
    return atexit_atonexit(atexit_Workshop_sWorkshopRatingPopulation);
}
}   // namespace ns_init_Workshop_sWorkshopRatingPopulation

// @f4 0x1429bcb90
namespace ns_init_Workshop_sWorkshopRatingPower {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS_2;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char Workshop_sWorkshopRatingPower[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_Workshop_sWorkshopRatingPower();
int atexit_atonexit(void (*callback)());

// src: string sWorkshopRatingPower; registers the game setting and its exit handler.
int RegisterSWorkshopRatingPower() {
    const uint32_t previousCategory = etMemContextS_2;
    etMemContextS_2 = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(Workshop_sWorkshopRatingPower);
    etMemContextS_2 = previousCategory;
    return atexit_atonexit(atexit_Workshop_sWorkshopRatingPower);
}
}   // namespace ns_init_Workshop_sWorkshopRatingPower

// @f4 0x1429bcbf0
namespace ns_init_Workshop_sWorkshopRatingSafety {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS_2;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char Workshop_sWorkshopRatingSafety[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_Workshop_sWorkshopRatingSafety();
int atexit_atonexit(void (*callback)());

// src: string sWorkshopRatingSafety; registers the game setting and its exit handler.
int RegisterSWorkshopRatingSafety() {
    const uint32_t previousCategory = etMemContextS_2;
    etMemContextS_2 = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(Workshop_sWorkshopRatingSafety);
    etMemContextS_2 = previousCategory;
    return atexit_atonexit(atexit_Workshop_sWorkshopRatingSafety);
}
}   // namespace ns_init_Workshop_sWorkshopRatingSafety

// @f4 0x1429bcc50
namespace ns_init_Workshop_sWorkshopRatingWater {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS_2;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char Workshop_sWorkshopRatingWater[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_Workshop_sWorkshopRatingWater();
int atexit_atonexit(void (*callback)());

// src: string sWorkshopRatingWater; registers the game setting and its exit handler.
int RegisterSWorkshopRatingWater() {
    const uint32_t previousCategory = etMemContextS_2;
    etMemContextS_2 = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(Workshop_sWorkshopRatingWater);
    etMemContextS_2 = previousCategory;
    return atexit_atonexit(atexit_Workshop_sWorkshopRatingWater);
}
}   // namespace ns_init_Workshop_sWorkshopRatingWater

// @f4 0x1429bccb0
namespace ns_init_Workshop_sWorkshopRedundantWiresRemoved {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS_2;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char Workshop_sWorkshopRedundantWiresRemoved[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_Workshop_sWorkshopRedundantWiresRemoved();
int atexit_atonexit(void (*callback)());

// src: string sWorkshopRedundantWiresRemoved; registers the game setting and its exit handler.
int RegisterSWorkshopRedundantWiresRemoved() {
    const uint32_t previousCategory = etMemContextS_2;
    etMemContextS_2 = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(Workshop_sWorkshopRedundantWiresRemoved);
    etMemContextS_2 = previousCategory;
    return atexit_atonexit(atexit_Workshop_sWorkshopRedundantWiresRemoved);
}
}   // namespace ns_init_Workshop_sWorkshopRedundantWiresRemoved

// @f4 0x1429bcd10
namespace ns_init_Workshop_sWorkshopRepairItemPrompt {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS_2;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char Workshop_sWorkshopRepairItemPrompt[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_Workshop_sWorkshopRepairItemPrompt();
int atexit_atonexit(void (*callback)());

// src: string sWorkshopRepairItemPrompt; registers the game setting and its exit handler.
int RegisterSWorkshopRepairItemPrompt() {
    const uint32_t previousCategory = etMemContextS_2;
    etMemContextS_2 = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(Workshop_sWorkshopRepairItemPrompt);
    etMemContextS_2 = previousCategory;
    return atexit_atonexit(atexit_Workshop_sWorkshopRepairItemPrompt);
}
}   // namespace ns_init_Workshop_sWorkshopRepairItemPrompt

// @f4 0x1429bcd70
namespace ns_init_Workshop_sWorkshopScrapItemPrompt {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS_2;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char Workshop_sWorkshopScrapItemPrompt[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_Workshop_sWorkshopScrapItemPrompt();
int atexit_atonexit(void (*callback)());

// src: string sWorkshopScrapItemPrompt; registers the game setting and its exit handler.
int RegisterSWorkshopScrapItemPrompt() {
    const uint32_t previousCategory = etMemContextS_2;
    etMemContextS_2 = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(Workshop_sWorkshopScrapItemPrompt);
    etMemContextS_2 = previousCategory;
    return atexit_atonexit(atexit_Workshop_sWorkshopScrapItemPrompt);
}
}   // namespace ns_init_Workshop_sWorkshopScrapItemPrompt

// @f4 0x1429bcdd0
namespace ns_init_Workshop_sWorkshopScrapPrompt {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS_2;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char Workshop_sWorkshopScrapPrompt[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_Workshop_sWorkshopScrapPrompt();
int atexit_atonexit(void (*callback)());

// src: string sWorkshopScrapPrompt; registers the game setting and its exit handler.
int RegisterSWorkshopScrapPrompt() {
    const uint32_t previousCategory = etMemContextS_2;
    etMemContextS_2 = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(Workshop_sWorkshopScrapPrompt);
    etMemContextS_2 = previousCategory;
    return atexit_atonexit(atexit_Workshop_sWorkshopScrapPrompt);
}
}   // namespace ns_init_Workshop_sWorkshopScrapPrompt

// @f4 0x1429bce30
namespace ns_init_Workshop_sWorkshopStoreItemPrompt {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS_2;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char Workshop_sWorkshopStoreItemPrompt[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_Workshop_sWorkshopStoreItemPrompt();
int atexit_atonexit(void (*callback)());

// src: string sWorkshopStoreItemPrompt; registers the game setting and its exit handler.
int RegisterSWorkshopStoreItemPrompt() {
    const uint32_t previousCategory = etMemContextS_2;
    etMemContextS_2 = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(Workshop_sWorkshopStoreItemPrompt);
    etMemContextS_2 = previousCategory;
    return atexit_atonexit(atexit_Workshop_sWorkshopStoreItemPrompt);
}
}   // namespace ns_init_Workshop_sWorkshopStoreItemPrompt

// @f4 0x1429bce90
namespace ns_init_Workshop_sWorkshopWallItemsStored {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS_2;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char Workshop_sWorkshopWallItemsStored[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_Workshop_sWorkshopWallItemsStored();
int atexit_atonexit(void (*callback)());

// src: string sWorkshopWallItemsStored; registers the game setting and its exit handler.
int RegisterSWorkshopWallItemsStored() {
    const uint32_t previousCategory = etMemContextS_2;
    etMemContextS_2 = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(Workshop_sWorkshopWallItemsStored);
    etMemContextS_2 = previousCategory;
    return atexit_atonexit(atexit_Workshop_sWorkshopWallItemsStored);
}
}   // namespace ns_init_Workshop_sWorkshopWallItemsStored

// @f4 0x1429bcef0
namespace ns_init_Workshop_sWorkshopWire {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS_2;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char Workshop_sWorkshopWire[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_Workshop_sWorkshopWire();
int atexit_atonexit(void (*callback)());

// src: string sWorkshopWire; registers the game setting and its exit handler.
int RegisterSWorkshopWire() {
    const uint32_t previousCategory = etMemContextS_2;
    etMemContextS_2 = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(Workshop_sWorkshopWire);
    etMemContextS_2 = previousCategory;
    return atexit_atonexit(atexit_Workshop_sWorkshopWire);
}
}   // namespace ns_init_Workshop_sWorkshopWire

// @f4 0x1429bcf50
namespace ns_init_Workshop_spInputLayer {
void atexit_Workshop_spInputLayer();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Workshop_spInputLayer()
{
    atexit_atonexit(atexit_Workshop_spInputLayer);
}
}   // namespace ns_init_Workshop_spInputLayer

// @f4 0x1429bcf60
namespace ns_init_Workshop_spSharedScrappableNPSystemData {
void atexit_Workshop_spSharedScrappableNPSystemData();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Workshop_spSharedScrappableNPSystemData()
{
    atexit_atonexit(atexit_Workshop_spSharedScrappableNPSystemData);
}
}   // namespace ns_init_Workshop_spSharedScrappableNPSystemData

// @f4 0x1429bcf70
namespace ns_init_Workshop_uWorkshopBudgetDrawCount {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting Workshop_uWorkshopBudgetDrawCount;   // INISetting "uWorkshopBudgetDrawCount:Workshop"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_Workshop_uWorkshopBudgetDrawCount();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "uWorkshopBudgetDrawCount:Workshop": registers it with the INISettingCollection.
// src: STRING "uWorkshopBudgetDrawCount:Workshop" (the key of the setting at Workshop_uWorkshopBudgetDrawCount)
void InitINISetting_uWorkshopBudgetDrawCount_Workshop()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&Workshop_uWorkshopBudgetDrawCount);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_Workshop_uWorkshopBudgetDrawCount);
}
}   // namespace ns_init_Workshop_uWorkshopBudgetDrawCount

// @f4 0x1429bcfd0
namespace ns_init_Workshop_uWorkshopBudgetTriangleCount {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting Workshop_uWorkshopBudgetTriangleCount;   // INISetting "uWorkshopBudgetTriangleCount:Workshop"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_Workshop_uWorkshopBudgetTriangleCount();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "uWorkshopBudgetTriangleCount:Workshop": registers it with the INISettingCollection.
// src: STRING "uWorkshopBudgetTriangleCount:Workshop" (the key of the setting at Workshop_uWorkshopBudgetTriangleCount)
void InitINISetting_uWorkshopBudgetTriangleCount_Workshop()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&Workshop_uWorkshopBudgetTriangleCount);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_Workshop_uWorkshopBudgetTriangleCount);
}
}   // namespace ns_init_Workshop_uWorkshopBudgetTriangleCount

// @f4 0x1429bd0f0
namespace ns_init_bhkConvert_vBS2HkScaleSC_Workshop {
extern "C" float fBS2HkScaleSC_Workshop;
extern "C" float vBS2HkScaleSC_Workshop;
extern "C" float vBS2HkScaleSC_m128_f32_1_Workshop;
extern "C" float vBS2HkScaleSC_m128_f32_2_Workshop;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_Workshop()
{
    float v = fBS2HkScaleSC_Workshop;
    vBS2HkScaleSC_Workshop = v;
    vBS2HkScaleSC_m128_f32_1_Workshop = v;
    vBS2HkScaleSC_m128_f32_2_Workshop = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_Workshop

// @f4 0x1429bd120
namespace ns_init_bhkConvert_vHk2BSScaleSC_Workshop {
extern "C" float fHk2BSScaleSC_Workshop;
extern "C" float vHk2BSScaleSC_Workshop;
extern "C" float vHk2BSScaleSC_m128_f32_1_Workshop;
extern "C" float vHk2BSScaleSC_m128_f32_2_Workshop;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_Workshop()
{
    float v = fHk2BSScaleSC_Workshop;
    vHk2BSScaleSC_Workshop = v;
    vHk2BSScaleSC_m128_f32_1_Workshop = v;
    vHk2BSScaleSC_m128_f32_2_Workshop = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_Workshop

// @f4 0x142b5e910
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Workshop {
// src: RTTI (BSHandleRefObject); the low 10 bits of the reference count are the strong references
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
            DeleteThis();
    }

    volatile long refCount;
};

// one slot of a table of 0x200000 handle entries (16 bytes each)
struct HandleTableEntry {
    BSHandleRefObject* object;
    uint64_t bits;
};

extern HandleTableEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// drops the reference of every slot in the handle table, last slot first
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Workshop()
{
    int count = 0x200000 - 1;
    HandleTableEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    do {
        --entry;
        if (entry->object)
            entry->object->DecRefCount();
    } while (--count >= 0);
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Workshop

// @f4 0x142b5e9f0
namespace ns_atexit_Workshop_AllWorkshopsA {
extern int AllWorkshopsA_iSize;
extern void* AllWorkshopsA;
void BSTArray_DestructItems_BGSProcedureStayAway(void*, int, int);
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayHeapAllocator_dtor(void*);

void atexit_Workshop_AllWorkshopsA()
{
    if (AllWorkshopsA != 0)
    {
        BSTArray_DestructItems_BGSProcedureStayAway(&AllWorkshopsA, 0, AllWorkshopsA_iSize);
        BSTArrayHeapAllocator_Deallocate(&AllWorkshopsA);
        AllWorkshopsA_iSize = 0;
    }
    BSTArrayBase_dtor(&AllWorkshopsA_iSize);
    BSTArrayHeapAllocator_dtor(&AllWorkshopsA);
}
}   // namespace ns_atexit_Workshop_AllWorkshopsA

// @f4 0x142b5ea50
namespace ns_atexit_Workshop_BuildableItemsMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_BuildableItemsMap_at_8;
void BSTScatterTableBase_dtor_BGSAnimationSubGraphDataSingleton(void *object);

void atexit_Workshop_BuildableItemsMap() { BSTScatterTableBase_dtor_BGSAnimationSubGraphDataSingleton(&Workshop_BuildableItemsMap_at_8); }
}   // namespace ns_atexit_Workshop_BuildableItemsMap

// @f4 0x142b5ea60
namespace ns_atexit_CanBePowered {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CanBePowered_2;
void BGSDefaultObject_dtor(void *object);

void atexit_CanBePowered() { BGSDefaultObject_dtor(&CanBePowered_2); }
}   // namespace ns_atexit_CanBePowered

// @f4 0x142b5ea70
namespace ns_atexit_CanBePoweredAV {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CanBePoweredAV_2;
void BGSDefaultObject_dtor(void *object);

void atexit_CanBePoweredAV() { BGSDefaultObject_dtor(&CanBePoweredAV_2); }
}   // namespace ns_atexit_CanBePoweredAV

// @f4 0x142b5ea80
namespace ns_atexit_Workshop_ConnectPointArt {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_ConnectPointArt;
void BGSDefaultObject_dtor(void *object);

void atexit_Workshop_ConnectPointArt() { BGSDefaultObject_dtor(&Workshop_ConnectPointArt); }
}   // namespace ns_atexit_Workshop_ConnectPointArt

// @f4 0x142b5ea90
namespace ns_atexit_Workshop_CreatedPhysicsA {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int Workshop_CreatedPhysicsA_part;
extern void* Workshop_CreatedPhysicsA;
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayHeapAllocator_dtor(void*);

void atexit_Workshop_CreatedPhysicsA()
{
    Object* value7 = (Object*)Workshop_CreatedPhysicsA;
    if (Workshop_CreatedPhysicsA != 0)
    {
        Object* value6 = (Object*)Workshop_CreatedPhysicsA;
        if (Workshop_CreatedPhysicsA_part != 0)
        {
            void* value = Workshop_CreatedPhysicsA;
            int value2 = Workshop_CreatedPhysicsA_part;
            Object* cur = (Object*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                if (cur->m0 != 0)
                {
                    Object2* value5 = cur->m0;
                    long count0 = _InterlockedDecrement((long*)&cur->m0->m8);
                    if (count0 == 0)
                    {
                        value5->vf1();
                    }
                }
                cur = (Object*)((uint8_t*)cur + 0x8);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value6 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(&Workshop_CreatedPhysicsA);
        Workshop_CreatedPhysicsA_part = 0;
        value7 = value6;
    }
    BSTArrayBase_dtor(&Workshop_CreatedPhysicsA_part);
    BSTArrayHeapAllocator_dtor(&Workshop_CreatedPhysicsA);
}
}   // namespace ns_atexit_Workshop_CreatedPhysicsA

// @f4 0x142b5eb10
namespace ns_atexit_Workshop_CurrentPlacementItemData {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_CurrentPlacementItemData;
void Workshop_PlacementItemData_dtor(void *object);

void atexit_Workshop_CurrentPlacementItemData() { Workshop_PlacementItemData_dtor(&Workshop_CurrentPlacementItemData); }
}   // namespace ns_atexit_Workshop_CurrentPlacementItemData

// @f4 0x142b5eb20
namespace ns_atexit_Workshop_DropUnsupportedItemsA {
// The array's element cleanup (a no-op in this build).  src: reasoned name
extern "C" void BSTArray_DestructItems_BGSProcedureStayAway(void* pArray, uint32_t uiFirst, uint32_t uiCount);
// The size and base destructors (also no-ops).  src: reasoned name
extern "C" void BSTArrayBase_dtor(void* pSize);
extern "C" void BSTArrayHeapAllocator_dtor(void* pArray);

// The global array: the heap allocator at +0x00, the element count at +0x10.  src: reasoned name
extern "C" uint8_t Workshop_DropUnsupportedItemsA[];
extern "C" uint32_t Workshop_DropUnsupportedItemsA_iSize;

// Releases the global array's block and clears its count.  src: reasoned name
void DestroyGlobalArray()
{
    if (((BSTArrayHeapAllocator*)Workshop_DropUnsupportedItemsA)->data != NULL)
    {
        BSTArray_DestructItems_BGSProcedureStayAway(Workshop_DropUnsupportedItemsA, 0, Workshop_DropUnsupportedItemsA_iSize);
        ((BSTArrayHeapAllocator*)Workshop_DropUnsupportedItemsA)->Deallocate();
        Workshop_DropUnsupportedItemsA_iSize = 0;
    }
    BSTArrayBase_dtor(&Workshop_DropUnsupportedItemsA_iSize);
    BSTArrayHeapAllocator_dtor(Workshop_DropUnsupportedItemsA);
}
}   // namespace ns_atexit_Workshop_DropUnsupportedItemsA

// @f4 0x142b5eb80
namespace ns_atexit_PowerUtils_GeneratesPower {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerUtils_GeneratesPower;
void BGSDefaultObject_dtor(void *object);

void atexit_PowerUtils_GeneratesPower() { BGSDefaultObject_dtor(&PowerUtils_GeneratesPower); }
}   // namespace ns_atexit_PowerUtils_GeneratesPower

// @f4 0x142b5eb90
namespace ns_atexit_Workshop_MaterialTypeTerrain {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_MaterialTypeTerrain;
void BGSDefaultObject_dtor(void *object);

void atexit_Workshop_MaterialTypeTerrain() { BGSDefaultObject_dtor(&Workshop_MaterialTypeTerrain); }
}   // namespace ns_atexit_Workshop_MaterialTypeTerrain

// @f4 0x142b5eba0
namespace ns_atexit_Workshop_MovingStackedItemsA {
void BSTArray_Workshop_MovingStackedItem_BSTArrayHeapAllocator_DestructItems(BSTArrayHeapAllocator* array, uint32_t first, uint32_t count); // destroys elements
void BSTArrayBase_dtor(BSTArrayBase* base);                                          // BSTArrayBase destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);                            // BSTArrayHeapAllocator destructor

extern BSTArrayHeapAllocator Workshop_MovingStackedItemsA; // the global array's block
extern BSTArrayBase          Workshop_MovingStackedItemsA_iSize; // its size

// Destroys the global array at exit.
void atexit_Workshop_MovingStackedItemsA()
{
    if (Workshop_MovingStackedItemsA.data)
    {
        BSTArray_Workshop_MovingStackedItem_BSTArrayHeapAllocator_DestructItems(&Workshop_MovingStackedItemsA, 0, Workshop_MovingStackedItemsA_iSize.size);
        Workshop_MovingStackedItemsA.Deallocate();
        Workshop_MovingStackedItemsA_iSize.size = 0;
    }
    BSTArrayBase_dtor(&Workshop_MovingStackedItemsA_iSize);
    BSTArrayHeapAllocator_dtor(&Workshop_MovingStackedItemsA);
}
}   // namespace ns_atexit_Workshop_MovingStackedItemsA

// @f4 0x142b5ec00
namespace ns_atexit_Workshop_MovingStackedWiresA {
extern int Workshop_MovingStackedWiresA_iSize;
extern void* Workshop_MovingStackedWiresA;
void BSTArray_DestructItems_BGSProcedureStayAway(void*, int, int);
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayHeapAllocator_dtor(void*);

void atexit_Workshop_MovingStackedWiresA()
{
    if (Workshop_MovingStackedWiresA != 0)
    {
        BSTArray_DestructItems_BGSProcedureStayAway(&Workshop_MovingStackedWiresA, 0, Workshop_MovingStackedWiresA_iSize);
        BSTArrayHeapAllocator_Deallocate(&Workshop_MovingStackedWiresA);
        Workshop_MovingStackedWiresA_iSize = 0;
    }
    BSTArrayBase_dtor(&Workshop_MovingStackedWiresA_iSize);
    BSTArrayHeapAllocator_dtor(&Workshop_MovingStackedWiresA);
}
}   // namespace ns_atexit_Workshop_MovingStackedWiresA

// @f4 0x142b5ec60
namespace ns_atexit_MustSnapAVObject {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MustSnapAVObject;
void BGSDefaultObject_dtor(void *object);

void atexit_MustSnapAVObject() { BGSDefaultObject_dtor(&MustSnapAVObject); }
}   // namespace ns_atexit_MustSnapAVObject

// @f4 0x142b5ec70
namespace ns_atexit_MustSnapObject {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MustSnapObject;
void BGSDefaultObject_dtor(void *object);

void atexit_MustSnapObject() { BGSDefaultObject_dtor(&MustSnapObject); }
}   // namespace ns_atexit_MustSnapObject

// @f4 0x142b5ec80
namespace ns_atexit_Workshop_ObjectTypeWaterKeyword_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_ObjectTypeWaterKeyword_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_Workshop_ObjectTypeWaterKeyword_DO() { BGSDefaultObject_dtor(&Workshop_ObjectTypeWaterKeyword_DO); }
}   // namespace ns_atexit_Workshop_ObjectTypeWaterKeyword_DO

// @f4 0x142b5ec90
namespace ns_atexit_PowerUtils_PowerConnectionKeyword {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerUtils_PowerConnectionKeyword;
void BGSDefaultObject_dtor(void *object);

void atexit_PowerUtils_PowerConnectionKeyword() { BGSDefaultObject_dtor(&PowerUtils_PowerConnectionKeyword); }
}   // namespace ns_atexit_PowerUtils_PowerConnectionKeyword

// @f4 0x142b5eca0
namespace ns_atexit_PowerUtils_PowerLineCableStartSound {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerUtils_PowerLineCableStartSound;
void BGSDefaultObject_dtor(void *object);

void atexit_PowerUtils_PowerLineCableStartSound() { BGSDefaultObject_dtor(&PowerUtils_PowerLineCableStartSound); }
}   // namespace ns_atexit_PowerUtils_PowerLineCableStartSound

// @f4 0x142b5ecb0
namespace ns_atexit_PowerUtils_PowerLineCableStopSound {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerUtils_PowerLineCableStopSound;
void BGSDefaultObject_dtor(void *object);

void atexit_PowerUtils_PowerLineCableStopSound() { BGSDefaultObject_dtor(&PowerUtils_PowerLineCableStopSound); }
}   // namespace ns_atexit_PowerUtils_PowerLineCableStopSound

// @f4 0x142b5ecc0
namespace ns_atexit_PowerUtils_PowerSparks {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerUtils_PowerSparks;
void BGSDefaultObject_dtor(void *object);

void atexit_PowerUtils_PowerSparks() { BGSDefaultObject_dtor(&PowerUtils_PowerSparks); }
}   // namespace ns_atexit_PowerUtils_PowerSparks

// @f4 0x142b5ecd0
namespace ns_atexit_PowerUtils_RadiatesPower {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerUtils_RadiatesPower;
void BGSDefaultObject_dtor(void *object);

void atexit_PowerUtils_RadiatesPower() { BGSDefaultObject_dtor(&PowerUtils_RadiatesPower); }
}   // namespace ns_atexit_PowerUtils_RadiatesPower

// @f4 0x142b5ece0
namespace ns_atexit_Workshop_RecalculateResourcesA {
// src: reasoned name. A global BSTArray of objects whose elements need destroying.
struct GlobalArray {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};
extern GlobalArray Workshop_RecalculateResourcesA;
void BSTArray_DestructItems_BGSProcedureStayAway(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);  // destroys the elements
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the global array at 0x1458e0778 at exit: its elements, its block, then the base and the allocator.
void atexit_Workshop_RecalculateResourcesA()
{
    if (Workshop_RecalculateResourcesA.allocator.data) {
        BSTArray_DestructItems_BGSProcedureStayAway(&Workshop_RecalculateResourcesA.allocator, 0, Workshop_RecalculateResourcesA.base.size);
        Workshop_RecalculateResourcesA.allocator.Deallocate();
        Workshop_RecalculateResourcesA.base.size = 0;
    }
    BSTArrayBase_dtor(&Workshop_RecalculateResourcesA.base);
    BSTArrayHeapAllocator_dtor(&Workshop_RecalculateResourcesA.allocator);
}
}   // namespace ns_atexit_Workshop_RecalculateResourcesA

// @f4 0x142b5edd0
namespace ns_atexit_Workshop_ScrappableItemsMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_ScrappableItemsMap_at_8;
void BSTScatterTableBase_dtor_BGSAnimationSubGraphDataSingleton(void *object);

void atexit_Workshop_ScrappableItemsMap() { BSTScatterTableBase_dtor_BGSAnimationSubGraphDataSingleton(&Workshop_ScrappableItemsMap_at_8); }
}   // namespace ns_atexit_Workshop_ScrappableItemsMap

// @f4 0x142b5ede0
namespace ns_atexit_PowerUtils_SendPoweredOffC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SendPoweredOffC;
void BSFixedString_dtor(void *object);

void atexit_PowerUtils_SendPoweredOffC() { BSFixedString_dtor(&SendPoweredOffC); }
}   // namespace ns_atexit_PowerUtils_SendPoweredOffC

// @f4 0x142b5edf0
namespace ns_atexit_PowerUtils_SendPoweredOnC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SendPoweredOnC;
void BSFixedString_dtor(void *object);

void atexit_PowerUtils_SendPoweredOnC() { BSFixedString_dtor(&SendPoweredOnC); }
}   // namespace ns_atexit_PowerUtils_SendPoweredOnC

// @f4 0x142b5ee00
namespace ns_atexit_Workshop_StatusHandler {
extern void* Workshop_StatusHandler;
extern void* Workshop_MainStatusHandler_vftable[];
extern void* BSTEventSink_MainStatus_StageEvent_vftable[];
void MainStatus_UnregisterForStageEvents(void* apThis);

void atexit_Workshop_StatusHandler()
{
	Workshop_StatusHandler = Workshop_MainStatusHandler_vftable;
	MainStatus_UnregisterForStageEvents(&Workshop_StatusHandler);
	Workshop_StatusHandler = BSTEventSink_MainStatus_StageEvent_vftable;
}
}   // namespace ns_atexit_Workshop_StatusHandler

// @f4 0x142b5ee40
namespace ns_atexit_Workshop_UpdatePositionAndMakeStaticItemsA {
// src: reasoned name. A global BSTArray of objects whose elements need destroying.
struct GlobalArray {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};
extern GlobalArray Workshop_UpdatePositionAndMakeStaticItemsA;
void BSTArray_DestructItems_BGSProcedureStayAway(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);  // destroys the elements
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the global array at 0x1458df758 at exit: its elements, its block, then the base and the allocator.
void atexit_Workshop_UpdatePositionAndMakeStaticItemsA()
{
    if (Workshop_UpdatePositionAndMakeStaticItemsA.allocator.data) {
        BSTArray_DestructItems_BGSProcedureStayAway(&Workshop_UpdatePositionAndMakeStaticItemsA.allocator, 0, Workshop_UpdatePositionAndMakeStaticItemsA.base.size);
        Workshop_UpdatePositionAndMakeStaticItemsA.allocator.Deallocate();
        Workshop_UpdatePositionAndMakeStaticItemsA.base.size = 0;
    }
    BSTArrayBase_dtor(&Workshop_UpdatePositionAndMakeStaticItemsA.base);
    BSTArrayHeapAllocator_dtor(&Workshop_UpdatePositionAndMakeStaticItemsA.allocator);
}
}   // namespace ns_atexit_Workshop_UpdatePositionAndMakeStaticItemsA

// @f4 0x142b5eea0
namespace ns_atexit_Workshop_UpdatePositionItemsA {
// Teardown of the global array at Workshop_UpdatePositionItemsA: releases its heap block and
// runs the two component destructors.  The array's element count lives at
// Workshop_UpdatePositionItemsA_iSize, immediately after the allocator sub-object.

extern BSTArrayHeapAllocator Workshop_UpdatePositionItemsA;
extern uint32_t Workshop_UpdatePositionItemsA_iSize;

void BSTArray_DestructItems_BGSProcedureStayAway(BSTArrayHeapAllocator* allocator, uint32_t flags, uint32_t count);
void BSTArrayBase_dtor(uint32_t* size);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

void atexit_Workshop_UpdatePositionItemsA()
{
    if (Workshop_UpdatePositionItemsA.data) {
        BSTArray_DestructItems_BGSProcedureStayAway(&Workshop_UpdatePositionItemsA, 0, Workshop_UpdatePositionItemsA_iSize);
        Workshop_UpdatePositionItemsA.Deallocate();
        Workshop_UpdatePositionItemsA_iSize = 0;
    }
    BSTArrayBase_dtor(&Workshop_UpdatePositionItemsA_iSize);
    BSTArrayHeapAllocator_dtor(&Workshop_UpdatePositionItemsA);
}
}   // namespace ns_atexit_Workshop_UpdatePositionItemsA

// @f4 0x142b5ef90
namespace ns_atexit_WorkshopAcousticSpaceAV_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorkshopAcousticSpaceAV_DO_2;
void BGSDefaultObject_dtor(void *object);

void atexit_WorkshopAcousticSpaceAV_DO() { BGSDefaultObject_dtor(&WorkshopAcousticSpaceAV_DO_2); }
}   // namespace ns_atexit_WorkshopAcousticSpaceAV_DO

// @f4 0x142b5efa0
namespace ns_atexit_WorkshopAcousticSpaceKeyword_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorkshopAcousticSpaceKeyword_DO_2;
void BGSDefaultObject_dtor(void *object);

void atexit_WorkshopAcousticSpaceKeyword_DO() { BGSDefaultObject_dtor(&WorkshopAcousticSpaceKeyword_DO_2); }
}   // namespace ns_atexit_WorkshopAcousticSpaceKeyword_DO

// @f4 0x142b5efb0
namespace ns_atexit_WorkshopAcousticSpace_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorkshopAcousticSpace_DO_2;
void BGSDefaultObject_dtor(void *object);

void atexit_WorkshopAcousticSpace_DO() { BGSDefaultObject_dtor(&WorkshopAcousticSpace_DO_2); }
}   // namespace ns_atexit_WorkshopAcousticSpace_DO

// @f4 0x142b5efc0
namespace ns_atexit_Workshop_WorkshopAllowFreeBuild_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_WorkshopAllowFreeBuild_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_Workshop_WorkshopAllowFreeBuild_DO() { BGSDefaultObject_dtor(&Workshop_WorkshopAllowFreeBuild_DO); }
}   // namespace ns_atexit_Workshop_WorkshopAllowFreeBuild_DO

// @f4 0x142b5efd0
namespace ns_atexit_WorkshopAlwaysShowIcon {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorkshopAlwaysShowIcon_2;
void BGSDefaultObject_dtor(void *object);

void atexit_WorkshopAlwaysShowIcon() { BGSDefaultObject_dtor(&WorkshopAlwaysShowIcon_2); }
}   // namespace ns_atexit_WorkshopAlwaysShowIcon

// @f4 0x142b5efe0
namespace ns_atexit_WorkshopArmorRackKeyword_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorkshopArmorRackKeyword_DO_2;
void BGSDefaultObject_dtor(void *object);

void atexit_WorkshopArmorRackKeyword_DO() { BGSDefaultObject_dtor(&WorkshopArmorRackKeyword_DO_2); }
}   // namespace ns_atexit_WorkshopArmorRackKeyword_DO

// @f4 0x142b5eff0
namespace ns_atexit_Workshop_WorkshopBlockInteractionKeyword {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_WorkshopBlockInteractionKeyword;
void BGSDefaultObject_dtor(void *object);

void atexit_Workshop_WorkshopBlockInteractionKeyword() { BGSDefaultObject_dtor(&Workshop_WorkshopBlockInteractionKeyword); }
}   // namespace ns_atexit_Workshop_WorkshopBlockInteractionKeyword

// @f4 0x142b5f000
namespace ns_atexit_Workshop_WorkshopContainerLinkKeyword {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_WorkshopContainerLinkKeyword;
void BGSDefaultObject_dtor(void *object);

void atexit_Workshop_WorkshopContainerLinkKeyword() { BGSDefaultObject_dtor(&Workshop_WorkshopContainerLinkKeyword); }
}   // namespace ns_atexit_Workshop_WorkshopContainerLinkKeyword

// @f4 0x142b5f010
namespace ns_atexit_WorkshopEditorPowerGridKeywordObject {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorkshopEditorPowerGridKeywordObject;
void BGSDefaultObject_dtor(void *object);

void atexit_WorkshopEditorPowerGridKeywordObject() { BGSDefaultObject_dtor(&WorkshopEditorPowerGridKeywordObject); }
}   // namespace ns_atexit_WorkshopEditorPowerGridKeywordObject

// @f4 0x142b5f020
namespace ns_atexit_Workshop_WorkshopHideHappinessBarAVObject {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_WorkshopHideHappinessBarAVObject;
void BGSDefaultObject_dtor(void *object);

void atexit_Workshop_WorkshopHideHappinessBarAVObject() { BGSDefaultObject_dtor(&Workshop_WorkshopHideHappinessBarAVObject); }
}   // namespace ns_atexit_Workshop_WorkshopHideHappinessBarAVObject

// @f4 0x142b5f030
namespace ns_atexit_WorkshopIconWire {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorkshopIconWire_2;
void BGSDefaultObject_dtor(void *object);

void atexit_WorkshopIconWire() { BGSDefaultObject_dtor(&WorkshopIconWire_2); }
}   // namespace ns_atexit_WorkshopIconWire

// @f4 0x142b5f040
namespace ns_atexit_WorkshopIgnoreNonRefOccupiedSnapPoint {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorkshopIgnoreNonRefOccupiedSnapPoint_2;
void BGSDefaultObject_dtor(void *object);

void atexit_WorkshopIgnoreNonRefOccupiedSnapPoint() { BGSDefaultObject_dtor(&WorkshopIgnoreNonRefOccupiedSnapPoint_2); }
}   // namespace ns_atexit_WorkshopIgnoreNonRefOccupiedSnapPoint

// @f4 0x142b5f050
namespace ns_atexit_Workshop_WorkshopItemDeleteOnlyList {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_WorkshopItemDeleteOnlyList;
void BGSDefaultObject_dtor(void *object);

void atexit_Workshop_WorkshopItemDeleteOnlyList() { BGSDefaultObject_dtor(&Workshop_WorkshopItemDeleteOnlyList); }
}   // namespace ns_atexit_Workshop_WorkshopItemDeleteOnlyList

// @f4 0x142b5f060
namespace ns_atexit_Workshop_WorkshopItemKeyword {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_WorkshopItemKeyword;
void BGSDefaultObject_dtor(void *object);

void atexit_Workshop_WorkshopItemKeyword() { BGSDefaultObject_dtor(&Workshop_WorkshopItemKeyword); }
}   // namespace ns_atexit_Workshop_WorkshopItemKeyword

// @f4 0x142b5f070
namespace ns_atexit_Workshop_WorkshopItemPlaceFailSound {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_WorkshopItemPlaceFailSound;
void BGSDefaultObject_dtor(void *object);

void atexit_Workshop_WorkshopItemPlaceFailSound() { BGSDefaultObject_dtor(&Workshop_WorkshopItemPlaceFailSound); }
}   // namespace ns_atexit_Workshop_WorkshopItemPlaceFailSound

// @f4 0x142b5f080
namespace ns_atexit_Workshop_WorkshopKeyword {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_WorkshopKeyword;
void BGSDefaultObject_dtor(void *object);

void atexit_Workshop_WorkshopKeyword() { BGSDefaultObject_dtor(&Workshop_WorkshopKeyword); }
}   // namespace ns_atexit_Workshop_WorkshopKeyword

// @f4 0x142b5f090
namespace ns_atexit_Workshop_WorkshopLinkedBuildAreaEdgeKeyword {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_WorkshopLinkedBuildAreaEdgeKeyword;
void BGSDefaultObject_dtor(void *object);

void atexit_Workshop_WorkshopLinkedBuildAreaEdgeKeyword() { BGSDefaultObject_dtor(&Workshop_WorkshopLinkedBuildAreaEdgeKeyword); }
}   // namespace ns_atexit_Workshop_WorkshopLinkedBuildAreaEdgeKeyword

// @f4 0x142b5f0a0
namespace ns_atexit_Workshop_WorkshopLinkedPrimitiveKeyword {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_WorkshopLinkedPrimitiveKeyword;
void BGSDefaultObject_dtor(void *object);

void atexit_Workshop_WorkshopLinkedPrimitiveKeyword() { BGSDefaultObject_dtor(&Workshop_WorkshopLinkedPrimitiveKeyword); }
}   // namespace ns_atexit_Workshop_WorkshopLinkedPrimitiveKeyword

// @f4 0x142b5f0b0
namespace ns_atexit_Workshop_WorkshopLocationLinkKeyword {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_WorkshopLocationLinkKeyword;
void BGSDefaultObject_dtor(void *object);

void atexit_Workshop_WorkshopLocationLinkKeyword() { BGSDefaultObject_dtor(&Workshop_WorkshopLocationLinkKeyword); }
}   // namespace ns_atexit_Workshop_WorkshopLocationLinkKeyword

// @f4 0x142b5f0c0
namespace ns_atexit_Workshop_WorkshopLocationShareResourcesKeyword {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_WorkshopLocationShareResourcesKeyword;
void BGSDefaultObject_dtor(void *object);

void atexit_Workshop_WorkshopLocationShareResourcesKeyword() { BGSDefaultObject_dtor(&Workshop_WorkshopLocationShareResourcesKeyword); }
}   // namespace ns_atexit_Workshop_WorkshopLocationShareResourcesKeyword

// @f4 0x142b5f0d0
namespace ns_atexit_Workshop_WorkshopMenuRootFormList {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_WorkshopMenuRootFormList;
void BGSDefaultObject_dtor(void *object);

void atexit_Workshop_WorkshopMenuRootFormList() { BGSDefaultObject_dtor(&Workshop_WorkshopMenuRootFormList); }
}   // namespace ns_atexit_Workshop_WorkshopMenuRootFormList

// @f4 0x142b5f0e0
namespace ns_atexit_Workshop_WorkshopMissingFoodAVObject {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_WorkshopMissingFoodAVObject;
void BGSDefaultObject_dtor(void *object);

void atexit_Workshop_WorkshopMissingFoodAVObject() { BGSDefaultObject_dtor(&Workshop_WorkshopMissingFoodAVObject); }
}   // namespace ns_atexit_Workshop_WorkshopMissingFoodAVObject

// @f4 0x142b5f0f0
namespace ns_atexit_Workshop_WorkshopMissingSafetyAVObject {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_WorkshopMissingSafetyAVObject;
void BGSDefaultObject_dtor(void *object);

void atexit_Workshop_WorkshopMissingSafetyAVObject() { BGSDefaultObject_dtor(&Workshop_WorkshopMissingSafetyAVObject); }
}   // namespace ns_atexit_Workshop_WorkshopMissingSafetyAVObject

// @f4 0x142b5f100
namespace ns_atexit_Workshop_WorkshopMissingWaterAVObject {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_WorkshopMissingWaterAVObject;
void BGSDefaultObject_dtor(void *object);

void atexit_Workshop_WorkshopMissingWaterAVObject() { BGSDefaultObject_dtor(&Workshop_WorkshopMissingWaterAVObject); }
}   // namespace ns_atexit_Workshop_WorkshopMissingWaterAVObject

// @f4 0x142b5f110
namespace ns_atexit_WorkshopNewDLC05List {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorkshopNewDLC05List;
void BGSDefaultObject_dtor(void *object);

void atexit_WorkshopNewDLC05List() { BGSDefaultObject_dtor(&WorkshopNewDLC05List); }
}   // namespace ns_atexit_WorkshopNewDLC05List

// @f4 0x142b5f120
namespace ns_atexit_WorkshopNoRepairKeyword_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorkshopNoRepairKeyword_DO_2;
void BGSDefaultObject_dtor(void *object);

void atexit_WorkshopNoRepairKeyword_DO() { BGSDefaultObject_dtor(&WorkshopNoRepairKeyword_DO_2); }
}   // namespace ns_atexit_WorkshopNoRepairKeyword_DO

// @f4 0x142b5f130
namespace ns_atexit_WorkshopNoScrapKeyword_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorkshopNoScrapKeyword_DO_2;
void BGSDefaultObject_dtor(void *object);

void atexit_WorkshopNoScrapKeyword_DO() { BGSDefaultObject_dtor(&WorkshopNoScrapKeyword_DO_2); }
}   // namespace ns_atexit_WorkshopNoScrapKeyword_DO

// @f4 0x142b5f140
namespace ns_atexit_WorkshopOverrideXBoundMaxAV {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorkshopOverrideXBoundMaxAV_2;
void BGSDefaultObject_dtor(void *object);

void atexit_WorkshopOverrideXBoundMaxAV() { BGSDefaultObject_dtor(&WorkshopOverrideXBoundMaxAV_2); }
}   // namespace ns_atexit_WorkshopOverrideXBoundMaxAV

// @f4 0x142b5f150
namespace ns_atexit_WorkshopOverrideXBoundMinAV {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorkshopOverrideXBoundMinAV_2;
void BGSDefaultObject_dtor(void *object);

void atexit_WorkshopOverrideXBoundMinAV() { BGSDefaultObject_dtor(&WorkshopOverrideXBoundMinAV_2); }
}   // namespace ns_atexit_WorkshopOverrideXBoundMinAV

// @f4 0x142b5f160
namespace ns_atexit_WorkshopOverrideXYBoundAV {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorkshopOverrideXYBoundAV_2;
void BGSDefaultObject_dtor(void *object);

void atexit_WorkshopOverrideXYBoundAV() { BGSDefaultObject_dtor(&WorkshopOverrideXYBoundAV_2); }
}   // namespace ns_atexit_WorkshopOverrideXYBoundAV

// @f4 0x142b5f170
namespace ns_atexit_WorkshopOverrideYBoundMaxAV {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorkshopOverrideYBoundMaxAV_2;
void BGSDefaultObject_dtor(void *object);

void atexit_WorkshopOverrideYBoundMaxAV() { BGSDefaultObject_dtor(&WorkshopOverrideYBoundMaxAV_2); }
}   // namespace ns_atexit_WorkshopOverrideYBoundMaxAV

// @f4 0x142b5f180
namespace ns_atexit_WorkshopOverrideYBoundMinAV {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorkshopOverrideYBoundMinAV_2;
void BGSDefaultObject_dtor(void *object);

void atexit_WorkshopOverrideYBoundMinAV() { BGSDefaultObject_dtor(&WorkshopOverrideYBoundMinAV_2); }
}   // namespace ns_atexit_WorkshopOverrideYBoundMinAV

// @f4 0x142b5f190
namespace ns_atexit_WorkshopOverrideZBoundMaxAV {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorkshopOverrideZBoundMaxAV_2;
void BGSDefaultObject_dtor(void *object);

void atexit_WorkshopOverrideZBoundMaxAV() { BGSDefaultObject_dtor(&WorkshopOverrideZBoundMaxAV_2); }
}   // namespace ns_atexit_WorkshopOverrideZBoundMaxAV

// @f4 0x142b5f1a0
namespace ns_atexit_WorkshopOverrideZBoundMinAV {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorkshopOverrideZBoundMinAV_2;
void BGSDefaultObject_dtor(void *object);

void atexit_WorkshopOverrideZBoundMinAV() { BGSDefaultObject_dtor(&WorkshopOverrideZBoundMinAV_2); }
}   // namespace ns_atexit_WorkshopOverrideZBoundMinAV

// @f4 0x142b5f1b0
namespace ns_atexit_Workshop_WorkshopPenetrationMaterialTypes {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_WorkshopPenetrationMaterialTypes;
void BGSDefaultObject_dtor(void *object);

void atexit_Workshop_WorkshopPenetrationMaterialTypes() { BGSDefaultObject_dtor(&Workshop_WorkshopPenetrationMaterialTypes); }
}   // namespace ns_atexit_Workshop_WorkshopPenetrationMaterialTypes

// @f4 0x142b5f1c0
namespace ns_atexit_Workshop_WorkshopPlacementWaterAllowedAV {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_WorkshopPlacementWaterAllowedAV;
void BGSDefaultObject_dtor(void *object);

void atexit_Workshop_WorkshopPlacementWaterAllowedAV() { BGSDefaultObject_dtor(&Workshop_WorkshopPlacementWaterAllowedAV); }
}   // namespace ns_atexit_Workshop_WorkshopPlacementWaterAllowedAV

// @f4 0x142b5f1d0
namespace ns_atexit_Workshop_WorkshopPlacementWaterOnlyAV {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_WorkshopPlacementWaterOnlyAV;
void BGSDefaultObject_dtor(void *object);

void atexit_Workshop_WorkshopPlacementWaterOnlyAV() { BGSDefaultObject_dtor(&Workshop_WorkshopPlacementWaterOnlyAV); }
}   // namespace ns_atexit_Workshop_WorkshopPlacementWaterOnlyAV

// @f4 0x142b5f1e0
namespace ns_atexit_Workshop_WorkshopPlacementWaterOnlyTerrainAV {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_WorkshopPlacementWaterOnlyTerrainAV;
void BGSDefaultObject_dtor(void *object);

void atexit_Workshop_WorkshopPlacementWaterOnlyTerrainAV() { BGSDefaultObject_dtor(&Workshop_WorkshopPlacementWaterOnlyTerrainAV); }
}   // namespace ns_atexit_Workshop_WorkshopPlacementWaterOnlyTerrainAV

// @f4 0x142b5f1f0
namespace ns_atexit_Workshop_WorkshopRatingBeds {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_WorkshopRatingBeds;
void BGSDefaultObject_dtor(void *object);

void atexit_Workshop_WorkshopRatingBeds() { BGSDefaultObject_dtor(&Workshop_WorkshopRatingBeds); }
}   // namespace ns_atexit_Workshop_WorkshopRatingBeds

// @f4 0x142b5f200
namespace ns_atexit_Workshop_WorkshopRatingFood {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_WorkshopRatingFood;
void BGSDefaultObject_dtor(void *object);

void atexit_Workshop_WorkshopRatingFood() { BGSDefaultObject_dtor(&Workshop_WorkshopRatingFood); }
}   // namespace ns_atexit_Workshop_WorkshopRatingFood

// @f4 0x142b5f210
namespace ns_atexit_Workshop_WorkshopRatingHappiness {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_WorkshopRatingHappiness;
void BGSDefaultObject_dtor(void *object);

void atexit_Workshop_WorkshopRatingHappiness() { BGSDefaultObject_dtor(&Workshop_WorkshopRatingHappiness); }
}   // namespace ns_atexit_Workshop_WorkshopRatingHappiness

// @f4 0x142b5f220
namespace ns_atexit_Workshop_WorkshopRatingPopulation {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_WorkshopRatingPopulation;
void BGSDefaultObject_dtor(void *object);

void atexit_Workshop_WorkshopRatingPopulation() { BGSDefaultObject_dtor(&Workshop_WorkshopRatingPopulation); }
}   // namespace ns_atexit_Workshop_WorkshopRatingPopulation

// @f4 0x142b5f230
namespace ns_atexit_Workshop_WorkshopRatingPower {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_WorkshopRatingPower;
void BGSDefaultObject_dtor(void *object);

void atexit_Workshop_WorkshopRatingPower() { BGSDefaultObject_dtor(&Workshop_WorkshopRatingPower); }
}   // namespace ns_atexit_Workshop_WorkshopRatingPower

// @f4 0x142b5f240
namespace ns_atexit_Workshop_WorkshopRatingSafety {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_WorkshopRatingSafety;
void BGSDefaultObject_dtor(void *object);

void atexit_Workshop_WorkshopRatingSafety() { BGSDefaultObject_dtor(&Workshop_WorkshopRatingSafety); }
}   // namespace ns_atexit_Workshop_WorkshopRatingSafety

// @f4 0x142b5f250
namespace ns_atexit_Workshop_WorkshopRatingWater {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_WorkshopRatingWater;
void BGSDefaultObject_dtor(void *object);

void atexit_Workshop_WorkshopRatingWater() { BGSDefaultObject_dtor(&Workshop_WorkshopRatingWater); }
}   // namespace ns_atexit_Workshop_WorkshopRatingWater

// @f4 0x142b5f260
namespace ns_atexit_Workshop_WorkshopResourceObjectAV {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_WorkshopResourceObjectAV;
void BGSDefaultObject_dtor(void *object);

void atexit_Workshop_WorkshopResourceObjectAV() { BGSDefaultObject_dtor(&Workshop_WorkshopResourceObjectAV); }
}   // namespace ns_atexit_Workshop_WorkshopResourceObjectAV

// @f4 0x142b5f270
namespace ns_atexit_Workshop_WorkshopResourceProvisionerAVObject {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_WorkshopResourceProvisionerAVObject;
void BGSDefaultObject_dtor(void *object);

void atexit_Workshop_WorkshopResourceProvisionerAVObject() { BGSDefaultObject_dtor(&Workshop_WorkshopResourceProvisionerAVObject); }
}   // namespace ns_atexit_Workshop_WorkshopResourceProvisionerAVObject

// @f4 0x142b5f280
namespace ns_atexit_Workshop_WorkshopResourceScavengerAVObject {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_WorkshopResourceScavengerAVObject;
void BGSDefaultObject_dtor(void *object);

void atexit_Workshop_WorkshopResourceScavengerAVObject() { BGSDefaultObject_dtor(&Workshop_WorkshopResourceScavengerAVObject); }
}   // namespace ns_atexit_Workshop_WorkshopResourceScavengerAVObject

// @f4 0x142b5f290
namespace ns_atexit_Workshop_WorkshopResourceVendorArmorAVObject {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_WorkshopResourceVendorArmorAVObject;
void BGSDefaultObject_dtor(void *object);

void atexit_Workshop_WorkshopResourceVendorArmorAVObject() { BGSDefaultObject_dtor(&Workshop_WorkshopResourceVendorArmorAVObject); }
}   // namespace ns_atexit_Workshop_WorkshopResourceVendorArmorAVObject

// @f4 0x142b5f2a0
namespace ns_atexit_Workshop_WorkshopResourceVendorBarAVObject {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_WorkshopResourceVendorBarAVObject;
void BGSDefaultObject_dtor(void *object);

void atexit_Workshop_WorkshopResourceVendorBarAVObject() { BGSDefaultObject_dtor(&Workshop_WorkshopResourceVendorBarAVObject); }
}   // namespace ns_atexit_Workshop_WorkshopResourceVendorBarAVObject

// @f4 0x142b5f2b0
namespace ns_atexit_Workshop_WorkshopResourceVendorClinicAVObject {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_WorkshopResourceVendorClinicAVObject;
void BGSDefaultObject_dtor(void *object);

void atexit_Workshop_WorkshopResourceVendorClinicAVObject() { BGSDefaultObject_dtor(&Workshop_WorkshopResourceVendorClinicAVObject); }
}   // namespace ns_atexit_Workshop_WorkshopResourceVendorClinicAVObject

// @f4 0x142b5f2c0
namespace ns_atexit_Workshop_WorkshopResourceVendorClothingAVObject {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_WorkshopResourceVendorClothingAVObject;
void BGSDefaultObject_dtor(void *object);

void atexit_Workshop_WorkshopResourceVendorClothingAVObject() { BGSDefaultObject_dtor(&Workshop_WorkshopResourceVendorClothingAVObject); }
}   // namespace ns_atexit_Workshop_WorkshopResourceVendorClothingAVObject

// @f4 0x142b5f2d0
namespace ns_atexit_Workshop_WorkshopResourceVendorGeneralAVObject {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_WorkshopResourceVendorGeneralAVObject;
void BGSDefaultObject_dtor(void *object);

void atexit_Workshop_WorkshopResourceVendorGeneralAVObject() { BGSDefaultObject_dtor(&Workshop_WorkshopResourceVendorGeneralAVObject); }
}   // namespace ns_atexit_Workshop_WorkshopResourceVendorGeneralAVObject

// @f4 0x142b5f2e0
namespace ns_atexit_Workshop_WorkshopResourceVendorWeaponsAVObject {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_WorkshopResourceVendorWeaponsAVObject;
void BGSDefaultObject_dtor(void *object);

void atexit_Workshop_WorkshopResourceVendorWeaponsAVObject() { BGSDefaultObject_dtor(&Workshop_WorkshopResourceVendorWeaponsAVObject); }
}   // namespace ns_atexit_Workshop_WorkshopResourceVendorWeaponsAVObject

// @f4 0x142b5f2f0
namespace ns_atexit_WorkshopScrappableKeyword {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorkshopScrappableKeyword_2;
void BGSDefaultObject_dtor(void *object);

void atexit_WorkshopScrappableKeyword() { BGSDefaultObject_dtor(&WorkshopScrappableKeyword_2); }
}   // namespace ns_atexit_WorkshopScrappableKeyword

// @f4 0x142b5f300
namespace ns_atexit_Workshop_WorkshopSplineObject {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_WorkshopSplineObject;
void BGSDefaultObject_dtor(void *object);

void atexit_Workshop_WorkshopSplineObject() { BGSDefaultObject_dtor(&Workshop_WorkshopSplineObject); }
}   // namespace ns_atexit_Workshop_WorkshopSplineObject

// @f4 0x142b5f310
namespace ns_atexit_WorkshopStackedItemParentObject {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorkshopStackedItemParentObject_2;
void BGSDefaultObject_dtor(void *object);

void atexit_WorkshopStackedItemParentObject() { BGSDefaultObject_dtor(&WorkshopStackedItemParentObject_2); }
}   // namespace ns_atexit_WorkshopStackedItemParentObject

// @f4 0x142b5f320
namespace ns_atexit_WorkshopStacksWhenSnappedAV {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorkshopStacksWhenSnappedAV_2;
void BGSDefaultObject_dtor(void *object);

void atexit_WorkshopStacksWhenSnappedAV() { BGSDefaultObject_dtor(&WorkshopStacksWhenSnappedAV_2); }
}   // namespace ns_atexit_WorkshopStacksWhenSnappedAV

// @f4 0x142b5f330
namespace ns_atexit_PowerUtils_WorkshopStartPoweredOffObject {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerUtils_WorkshopStartPoweredOffObject;
void BGSDefaultObject_dtor(void *object);

void atexit_PowerUtils_WorkshopStartPoweredOffObject() { BGSDefaultObject_dtor(&PowerUtils_WorkshopStartPoweredOffObject); }
}   // namespace ns_atexit_PowerUtils_WorkshopStartPoweredOffObject

// @f4 0x142b5f340
namespace ns_atexit_PowerUtils_WorkshopStartPoweredOnObject {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerUtils_WorkshopStartPoweredOnObject;
void BGSDefaultObject_dtor(void *object);

void atexit_PowerUtils_WorkshopStartPoweredOnObject() { BGSDefaultObject_dtor(&PowerUtils_WorkshopStartPoweredOnObject); }
}   // namespace ns_atexit_PowerUtils_WorkshopStartPoweredOnObject

// @f4 0x142b5f350
namespace ns_atexit_Workshop_WorkshopUseMinimumBuildRadiusKW {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_WorkshopUseMinimumBuildRadiusKW;
void BGSDefaultObject_dtor(void *object);

void atexit_Workshop_WorkshopUseMinimumBuildRadiusKW() { BGSDefaultObject_dtor(&Workshop_WorkshopUseMinimumBuildRadiusKW); }
}   // namespace ns_atexit_Workshop_WorkshopUseMinimumBuildRadiusKW

// @f4 0x142b5f360
namespace ns_atexit_Workshop_WorkshopWallMaterialTypes {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_WorkshopWallMaterialTypes;
void BGSDefaultObject_dtor(void *object);

void atexit_Workshop_WorkshopWallMaterialTypes() { BGSDefaultObject_dtor(&Workshop_WorkshopWallMaterialTypes); }
}   // namespace ns_atexit_Workshop_WorkshopWallMaterialTypes

// @f4 0x142b5f370
namespace ns_atexit_Workshop_bInfiniteItems {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bInfiniteItems:Workshop".
extern SettingT<INISettingCollection> Workshop_bInfiniteItems;

// Exit-time destructor of the INI setting "bInfiniteItems:Workshop".  src: STRING "bInfiniteItems:Workshop" (the setting's key)
void DestroyINISetting_bInfiniteItems_Workshop()
{
    Workshop_bInfiniteItems.~SettingT();
}
}   // namespace ns_atexit_Workshop_bInfiniteItems

// @f4 0x142b5f3b0
namespace ns_atexit_Workshop_bUseAutoDrop {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bUseAutoDrop:Workshop".
extern SettingT<INISettingCollection> Workshop_bUseAutoDrop;

// Exit-time destructor of the INI setting "bUseAutoDrop:Workshop".  src: STRING "bUseAutoDrop:Workshop" (the setting's key)
void DestroyINISetting_bUseAutoDrop_Workshop()
{
    Workshop_bUseAutoDrop.~SettingT();
}
}   // namespace ns_atexit_Workshop_bUseAutoDrop

// @f4 0x142b5f3f0
namespace ns_atexit_Workshop_bUseDropProxy {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bUseDropProxy:Workshop".
extern SettingT<INISettingCollection> Workshop_bUseDropProxy;

// Exit-time destructor of the INI setting "bUseDropProxy:Workshop".  src: STRING "bUseDropProxy:Workshop" (the setting's key)
void DestroyINISetting_bUseDropProxy_Workshop()
{
    Workshop_bUseDropProxy.~SettingT();
}
}   // namespace ns_atexit_Workshop_bUseDropProxy

// @f4 0x142b5f470
namespace ns_atexit_bWorkshopForceGreenDefaultShader {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bWorkshopForceGreenDefaultShader:Workshop".
extern SettingT<INISettingCollection> bWorkshopForceGreenDefaultShader_2;

// Exit-time destructor of the INI setting "bWorkshopForceGreenDefaultShader:Workshop".  src: STRING "bWorkshopForceGreenDefaultShader:Workshop" (the setting's key)
void DestroyINISetting_bWorkshopForceGreenDefaultShader_Workshop()
{
    bWorkshopForceGreenDefaultShader_2.~SettingT();
}
}   // namespace ns_atexit_bWorkshopForceGreenDefaultShader

// @f4 0x142b5f4f0
namespace ns_atexit_bWorkshopShaderOutlineByDefault {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bWorkshopShaderOutlineByDefault:Workshop".
extern SettingT<INISettingCollection> bWorkshopShaderOutlineByDefault_2;

// Exit-time destructor of the INI setting "bWorkshopShaderOutlineByDefault:Workshop".  src: STRING "bWorkshopShaderOutlineByDefault:Workshop" (the setting's key)
void DestroyINISetting_bWorkshopShaderOutlineByDefault_Workshop()
{
    bWorkshopShaderOutlineByDefault_2.~SettingT();
}
}   // namespace ns_atexit_bWorkshopShaderOutlineByDefault

// @f4 0x142b5f530
namespace ns_atexit_Workshop_bWorkshopShowItemsUsedMessage {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bWorkshopShowItemsUsedMessage:Workshop".
extern SettingT<INISettingCollection> Workshop_bWorkshopShowItemsUsedMessage;

// Exit-time destructor of the INI setting "bWorkshopShowItemsUsedMessage:Workshop".  src: STRING "bWorkshopShowItemsUsedMessage:Workshop" (the setting's key)
void DestroyINISetting_bWorkshopShowItemsUsedMessage_Workshop()
{
    Workshop_bWorkshopShowItemsUsedMessage.~SettingT();
}
}   // namespace ns_atexit_Workshop_bWorkshopShowItemsUsedMessage

// @f4 0x142b5f570
namespace ns_atexit_Workshop_QSource_eventSource_Workshop {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_QSource_Workshop_BuildableAreaEvent_eventSource;
void BSTEventSource_Workshop_BuildableAreaEvent_dtor(void *object);

void atexit_Workshop_QSource_eventSource_Workshop() { BSTEventSource_Workshop_BuildableAreaEvent_dtor(&Workshop_QSource_Workshop_BuildableAreaEvent_eventSource); }
}   // namespace ns_atexit_Workshop_QSource_eventSource_Workshop

// @f4 0x142b5f580
namespace ns_atexit_Workshop_QSource_eventSource_Workshop_2 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_QSource_Workshop_ItemDestroyedEvent_eventSource;
void BSTEventSource_Workshop_ItemDestroyedEvent_dtor(void *object);

void atexit_Workshop_QSource_eventSource_Workshop_2() { BSTEventSource_Workshop_ItemDestroyedEvent_dtor(&Workshop_QSource_Workshop_ItemDestroyedEvent_eventSource); }
}   // namespace ns_atexit_Workshop_QSource_eventSource_Workshop_2

// @f4 0x142b5f590
namespace ns_atexit_Workshop_QSource_eventSource_Workshop_3 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_QSource_Workshop_ItemGrabbedEvent_eventSource;
void BSTEventSource_Workshop_ItemGrabbedEvent_dtor(void *object);

void atexit_Workshop_QSource_eventSource_Workshop_3() { BSTEventSource_Workshop_ItemGrabbedEvent_dtor(&Workshop_QSource_Workshop_ItemGrabbedEvent_eventSource); }
}   // namespace ns_atexit_Workshop_QSource_eventSource_Workshop_3

// @f4 0x142b5f5a0
namespace ns_atexit_Workshop_QSource_eventSource_Workshop_4 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_QSource_Workshop_ItemMovedEvent_eventSource;
void BSTEventSource_Workshop_ItemMovedEvent_dtor(void *object);

void atexit_Workshop_QSource_eventSource_Workshop_4() { BSTEventSource_Workshop_ItemMovedEvent_dtor(&Workshop_QSource_Workshop_ItemMovedEvent_eventSource); }
}   // namespace ns_atexit_Workshop_QSource_eventSource_Workshop_4

// @f4 0x142b5f5b0
namespace ns_atexit_Workshop_QSource_eventSource_Workshop_5 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_QSource_Workshop_ItemPlacedEvent_eventSource;
void BSTEventSource_Workshop_ItemPlacedEvent_dtor(void *object);

void atexit_Workshop_QSource_eventSource_Workshop_5() { BSTEventSource_Workshop_ItemPlacedEvent_dtor(&Workshop_QSource_Workshop_ItemPlacedEvent_eventSource); }
}   // namespace ns_atexit_Workshop_QSource_eventSource_Workshop_5

// @f4 0x142b5f5c0
namespace ns_atexit_Workshop_QSource_eventSource_Workshop_6 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_QSource_Workshop_ItemRepairedEvent_eventSource;
void BSTEventSource_Workshop_ItemRepairedEvent_dtor(void *object);

void atexit_Workshop_QSource_eventSource_Workshop_6() { BSTEventSource_Workshop_ItemRepairedEvent_dtor(&Workshop_QSource_Workshop_ItemRepairedEvent_eventSource); }
}   // namespace ns_atexit_Workshop_QSource_eventSource_Workshop_6

// @f4 0x142b5f5d0
namespace ns_atexit_Workshop_QSource_eventSource_Workshop_7 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_QSource_Workshop_ItemScrappedEvent_eventSource;
void BSTEventSource_Workshop_ItemScrappedEvent_dtor(void *object);

void atexit_Workshop_QSource_eventSource_Workshop_7() { BSTEventSource_Workshop_ItemScrappedEvent_dtor(&Workshop_QSource_Workshop_ItemScrappedEvent_eventSource); }
}   // namespace ns_atexit_Workshop_QSource_eventSource_Workshop_7

// @f4 0x142b5f5e0
namespace ns_atexit_Workshop_QSource_eventSource_Workshop_8 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_QSource_PickRefUpdateEvent_eventSource;
void BSTEventSource_PickRefUpdateEvent_dtor(void *object);

void atexit_Workshop_QSource_eventSource_Workshop_8() { BSTEventSource_PickRefUpdateEvent_dtor(&Workshop_QSource_PickRefUpdateEvent_eventSource); }
}   // namespace ns_atexit_Workshop_QSource_eventSource_Workshop_8

// @f4 0x142b5f5f0
namespace ns_atexit_Workshop_QSource_eventSource_Workshop_9 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_QSource_Workshop_PlacementStatusEvent_eventSource;
void BSTEventSource_Workshop_PlacementStatusEvent_dtor(void *object);

void atexit_Workshop_QSource_eventSource_Workshop_9() { BSTEventSource_Workshop_PlacementStatusEvent_dtor(&Workshop_QSource_Workshop_PlacementStatusEvent_eventSource); }
}   // namespace ns_atexit_Workshop_QSource_eventSource_Workshop_9

// @f4 0x142b5f600
namespace ns_atexit_Workshop_QSource_eventSource_Workshop_10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_QSource_Workshop_PowerOffEvent_eventSource;
void BSTEventSource_Workshop_PowerOffEvent_dtor(void *object);

void atexit_Workshop_QSource_eventSource_Workshop_10() { BSTEventSource_Workshop_PowerOffEvent_dtor(&Workshop_QSource_Workshop_PowerOffEvent_eventSource); }
}   // namespace ns_atexit_Workshop_QSource_eventSource_Workshop_10

// @f4 0x142b5f610
namespace ns_atexit_Workshop_QSource_eventSource_Workshop_11 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_QSource_Workshop_PowerOnEvent_eventSource;
void BSTEventSource_Workshop_PowerOnEvent_dtor(void *object);

void atexit_Workshop_QSource_eventSource_Workshop_11() { BSTEventSource_Workshop_PowerOnEvent_dtor(&Workshop_QSource_Workshop_PowerOnEvent_eventSource); }
}   // namespace ns_atexit_Workshop_QSource_eventSource_Workshop_11

// @f4 0x142b5f620
namespace ns_atexit_Workshop_QSource_eventSource_Workshop_12 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Workshop_QSource_Workshop_WorkshopModeEvent_eventSource;
void BSTEventSource_Workshop_WorkshopModeEvent_dtor(void *object);

void atexit_Workshop_QSource_eventSource_Workshop_12() { BSTEventSource_Workshop_WorkshopModeEvent_dtor(&Workshop_QSource_Workshop_WorkshopModeEvent_eventSource); }
}   // namespace ns_atexit_Workshop_QSource_eventSource_Workshop_12

// @f4 0x142b5f630
namespace ns_atexit_fCreatedScrapplePhysicsRadius {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fCreatedScrapplePhysicsRadius:Havok".
extern SettingT<INISettingCollection> fCreatedScrapplePhysicsRadius_2;

// Exit-time destructor of the INI setting "fCreatedScrapplePhysicsRadius:Havok".  src: STRING "fCreatedScrapplePhysicsRadius:Havok" (the setting's key)
void DestroyINISetting_fCreatedScrapplePhysicsRadius_Havok()
{
    fCreatedScrapplePhysicsRadius_2.~SettingT();
}
}   // namespace ns_atexit_fCreatedScrapplePhysicsRadius

// @f4 0x142b5f670
namespace ns_atexit_Workshop_fDropModeCastDist {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fDropModeCastDist:Workshop".
extern SettingT<INISettingCollection> Workshop_fDropModeCastDist;

// Exit-time destructor of the INI setting "fDropModeCastDist:Workshop".  src: STRING "fDropModeCastDist:Workshop" (the setting's key)
void DestroyINISetting_fDropModeCastDist_Workshop()
{
    Workshop_fDropModeCastDist.~SettingT();
}
}   // namespace ns_atexit_Workshop_fDropModeCastDist

// @f4 0x142b5f6b0
namespace ns_atexit_Workshop_Budget_fEffectShaderDrawCountPerGeometry {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fEffectShaderDrawCountPerGeometry:Workshop".
extern SettingT<INISettingCollection> Workshop_Budget_fEffectShaderDrawCountPerGeometry;

// Exit-time destructor of the INI setting "fEffectShaderDrawCountPerGeometry:Workshop".  src: STRING "fEffectShaderDrawCountPerGeometry:Workshop" (the setting's key)
void DestroyINISetting_fEffectShaderDrawCountPerGeometry_Workshop()
{
    Workshop_Budget_fEffectShaderDrawCountPerGeometry.~SettingT();
}
}   // namespace ns_atexit_Workshop_Budget_fEffectShaderDrawCountPerGeometry

// @f4 0x142b5f6f0
namespace ns_atexit_Workshop_fItemHoldDistantSpeed {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fItemHoldDistantSpeed:Workshop".
extern SettingT<INISettingCollection> Workshop_fItemHoldDistantSpeed;

// Exit-time destructor of the INI setting "fItemHoldDistantSpeed:Workshop".  src: STRING "fItemHoldDistantSpeed:Workshop" (the setting's key)
void DestroyINISetting_fItemHoldDistantSpeed_Workshop()
{
    Workshop_fItemHoldDistantSpeed.~SettingT();
}
}   // namespace ns_atexit_Workshop_fItemHoldDistantSpeed

// @f4 0x142b5f730
namespace ns_atexit_Workshop_fItemPlacementRadius {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fItemPlacementRadius:Workshop".
extern SettingT<INISettingCollection> Workshop_fItemPlacementRadius;

// Exit-time destructor of the INI setting "fItemPlacementRadius:Workshop".  src: STRING "fItemPlacementRadius:Workshop" (the setting's key)
void DestroyINISetting_fItemPlacementRadius_Workshop()
{
    Workshop_fItemPlacementRadius.~SettingT();
}
}   // namespace ns_atexit_Workshop_fItemPlacementRadius

// @f4 0x142b5f770
namespace ns_atexit_Workshop_fItemRotationSpeed {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fItemRotationSpeed:Workshop".
extern SettingT<INISettingCollection> Workshop_fItemRotationSpeed;

// Exit-time destructor of the INI setting "fItemRotationSpeed:Workshop".  src: STRING "fItemRotationSpeed:Workshop" (the setting's key)
void DestroyINISetting_fItemRotationSpeed_Workshop()
{
    Workshop_fItemRotationSpeed.~SettingT();
}
}   // namespace ns_atexit_Workshop_fItemRotationSpeed

// @f4 0x142b5f7b0
namespace ns_atexit_Workshop_fMaxPushAwayDistance {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fMaxPushAwayDistance" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *Workshop_fMaxPushAwayDistance;

void SettingDestructor_fMaxPushAwayDistance()
{
    Workshop_fMaxPushAwayDistance = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&Workshop_fMaxPushAwayDistance);

    Setting_dtor(&Workshop_fMaxPushAwayDistance);
}
}   // namespace ns_atexit_Workshop_fMaxPushAwayDistance

// @f4 0x142b5f7f0
namespace ns_atexit_Workshop_fMinIntersectToleranceMult {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fMinIntersectToleranceMult:Workshop".
extern SettingT<INISettingCollection> Workshop_fMinIntersectToleranceMult;

// Exit-time destructor of the INI setting "fMinIntersectToleranceMult:Workshop".  src: STRING "fMinIntersectToleranceMult:Workshop" (the setting's key)
void DestroyINISetting_fMinIntersectToleranceMult_Workshop()
{
    Workshop_fMinIntersectToleranceMult.~SettingT();
}
}   // namespace ns_atexit_Workshop_fMinIntersectToleranceMult

// @f4 0x142b5f830
namespace ns_atexit_Workshop_fPlayerOutsideBuildAreaTimerDuration {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fPlayerOutsideBuildAreaTimerDuration" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *Workshop_fPlayerOutsideBuildAreaTimerDuration;

void SettingDestructor_fPlayerOutsideBuildAreaTimerDuration()
{
    Workshop_fPlayerOutsideBuildAreaTimerDuration = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&Workshop_fPlayerOutsideBuildAreaTimerDuration);

    Setting_dtor(&Workshop_fPlayerOutsideBuildAreaTimerDuration);
}
}   // namespace ns_atexit_Workshop_fPlayerOutsideBuildAreaTimerDuration

// @f4 0x142b5f870
namespace ns_atexit_Workshop_fPointInFrustumRadius {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fPointInFrustumRadius:Workshop".
extern SettingT<INISettingCollection> Workshop_fPointInFrustumRadius;

// Exit-time destructor of the INI setting "fPointInFrustumRadius:Workshop".  src: STRING "fPointInFrustumRadius:Workshop" (the setting's key)
void DestroyINISetting_fPointInFrustumRadius_Workshop()
{
    Workshop_fPointInFrustumRadius.~SettingT();
}
}   // namespace ns_atexit_Workshop_fPointInFrustumRadius

// @f4 0x142b5f8b0
namespace ns_atexit_Workshop_fRecalculateResourcesMaxTime {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fRecalculateResourcesMaxTime:Workshop".
extern SettingT<INISettingCollection> Workshop_fRecalculateResourcesMaxTime;

// Exit-time destructor of the INI setting "fRecalculateResourcesMaxTime:Workshop".  src: STRING "fRecalculateResourcesMaxTime:Workshop" (the setting's key)
void DestroyINISetting_fRecalculateResourcesMaxTime_Workshop()
{
    Workshop_fRecalculateResourcesMaxTime.~SettingT();
}
}   // namespace ns_atexit_Workshop_fRecalculateResourcesMaxTime

// @f4 0x142b5f8f0
namespace ns_atexit_Workshop_fSnapHorizontalUnits {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fSnapHorizontalUnits:Workshop".
extern SettingT<INISettingCollection> Workshop_fSnapHorizontalUnits;

// Exit-time destructor of the INI setting "fSnapHorizontalUnits:Workshop".  src: STRING "fSnapHorizontalUnits:Workshop" (the setting's key)
void DestroyINISetting_fSnapHorizontalUnits_Workshop()
{
    Workshop_fSnapHorizontalUnits.~SettingT();
}
}   // namespace ns_atexit_Workshop_fSnapHorizontalUnits

// @f4 0x142b5f930
namespace ns_atexit_Workshop_fSnapRotationDegrees {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fSnapRotationDegrees:Workshop".
extern SettingT<INISettingCollection> Workshop_fSnapRotationDegrees;

// Exit-time destructor of the INI setting "fSnapRotationDegrees:Workshop".  src: STRING "fSnapRotationDegrees:Workshop" (the setting's key)
void DestroyINISetting_fSnapRotationDegrees_Workshop()
{
    Workshop_fSnapRotationDegrees.~SettingT();
}
}   // namespace ns_atexit_Workshop_fSnapRotationDegrees

// @f4 0x142b5f970
namespace ns_atexit_Workshop_fSnapVerticalUnits {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fSnapVerticalUnits:Workshop".
extern SettingT<INISettingCollection> Workshop_fSnapVerticalUnits;

// Exit-time destructor of the INI setting "fSnapVerticalUnits:Workshop".  src: STRING "fSnapVerticalUnits:Workshop" (the setting's key)
void DestroyINISetting_fSnapVerticalUnits_Workshop()
{
    Workshop_fSnapVerticalUnits.~SettingT();
}
}   // namespace ns_atexit_Workshop_fSnapVerticalUnits

// @f4 0x142b5f9b0
namespace ns_atexit_fWireConnectEffectColorB {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fWireConnectEffectColorB:Workshop".
extern SettingT<INISettingCollection> fWireConnectEffectColorB_2;

// Exit-time destructor of the INI setting "fWireConnectEffectColorB:Workshop".  src: STRING "fWireConnectEffectColorB:Workshop" (the setting's key)
void DestroyINISetting_fWireConnectEffectColorB_Workshop()
{
    fWireConnectEffectColorB_2.~SettingT();
}
}   // namespace ns_atexit_fWireConnectEffectColorB

// @f4 0x142b5f9f0
namespace ns_atexit_fWireConnectEffectColorG {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fWireConnectEffectColorG:Workshop".
extern SettingT<INISettingCollection> fWireConnectEffectColorG_2;

// Exit-time destructor of the INI setting "fWireConnectEffectColorG:Workshop".  src: STRING "fWireConnectEffectColorG:Workshop" (the setting's key)
void DestroyINISetting_fWireConnectEffectColorG_Workshop()
{
    fWireConnectEffectColorG_2.~SettingT();
}
}   // namespace ns_atexit_fWireConnectEffectColorG

// @f4 0x142b5fa30
namespace ns_atexit_fWireConnectEffectColorR {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fWireConnectEffectColorR:Workshop".
extern SettingT<INISettingCollection> fWireConnectEffectColorR_2;

// Exit-time destructor of the INI setting "fWireConnectEffectColorR:Workshop".  src: STRING "fWireConnectEffectColorR:Workshop" (the setting's key)
void DestroyINISetting_fWireConnectEffectColorR_Workshop()
{
    fWireConnectEffectColorR_2.~SettingT();
}
}   // namespace ns_atexit_fWireConnectEffectColorR

// @f4 0x142b5fa70
namespace ns_atexit_Workshop_fWorkshopBuildBaseTimer {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fWorkshopBuildBaseTimer" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *Workshop_fWorkshopBuildBaseTimer;

void SettingDestructor_fWorkshopBuildBaseTimer()
{
    Workshop_fWorkshopBuildBaseTimer = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&Workshop_fWorkshopBuildBaseTimer);

    Setting_dtor(&Workshop_fWorkshopBuildBaseTimer);
}
}   // namespace ns_atexit_Workshop_fWorkshopBuildBaseTimer

// @f4 0x142b5fab0
namespace ns_atexit_Workshop_fWorkshopBuildResourceTimer {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fWorkshopBuildResourceTimer" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *Workshop_fWorkshopBuildResourceTimer;

void SettingDestructor_fWorkshopBuildResourceTimer()
{
    Workshop_fWorkshopBuildResourceTimer = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&Workshop_fWorkshopBuildResourceTimer);

    Setting_dtor(&Workshop_fWorkshopBuildResourceTimer);
}
}   // namespace ns_atexit_Workshop_fWorkshopBuildResourceTimer

// @f4 0x142b5faf0
namespace ns_atexit_fWorkshopDropProxyMaxZDelta {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fWorkshopDropProxyMaxZDelta:Workshop".
extern SettingT<INISettingCollection> fWorkshopDropProxyMaxZDelta_2;

// Exit-time destructor of the INI setting "fWorkshopDropProxyMaxZDelta:Workshop".  src: STRING "fWorkshopDropProxyMaxZDelta:Workshop" (the setting's key)
void DestroyINISetting_fWorkshopDropProxyMaxZDelta_Workshop()
{
    fWorkshopDropProxyMaxZDelta_2.~SettingT();
}
}   // namespace ns_atexit_fWorkshopDropProxyMaxZDelta

// @f4 0x142b5fb30
namespace ns_atexit_fWorkshopExperienceBase {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fWorkshopExperienceBase" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *fWorkshopExperienceBase_2;

void SettingDestructor_fWorkshopExperienceBase()
{
    fWorkshopExperienceBase_2 = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&fWorkshopExperienceBase_2);

    Setting_dtor(&fWorkshopExperienceBase_2);
}
}   // namespace ns_atexit_fWorkshopExperienceBase

// @f4 0x142b5fb70
namespace ns_atexit_fWorkshopExperienceMax {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fWorkshopExperienceMax" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *fWorkshopExperienceMax_2;

void SettingDestructor_fWorkshopExperienceMax()
{
    fWorkshopExperienceMax_2 = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&fWorkshopExperienceMax_2);

    Setting_dtor(&fWorkshopExperienceMax_2);
}
}   // namespace ns_atexit_fWorkshopExperienceMax

// @f4 0x142b5fbb0
namespace ns_atexit_fWorkshopExperienceMult {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fWorkshopExperienceMult" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *fWorkshopExperienceMult_2;

void SettingDestructor_fWorkshopExperienceMult()
{
    fWorkshopExperienceMult_2 = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&fWorkshopExperienceMult_2);

    Setting_dtor(&fWorkshopExperienceMult_2);
}
}   // namespace ns_atexit_fWorkshopExperienceMult

// @f4 0x142b5fbf0
namespace ns_atexit_Workshop_fWorkshopForwardCastMaxXYBound {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fWorkshopForwardCastMaxXYBound:Workshop".
extern SettingT<INISettingCollection> Workshop_fWorkshopForwardCastMaxXYBound;

// Exit-time destructor of the INI setting "fWorkshopForwardCastMaxXYBound:Workshop".  src: STRING "fWorkshopForwardCastMaxXYBound:Workshop" (the setting's key)
void DestroyINISetting_fWorkshopForwardCastMaxXYBound_Workshop()
{
    Workshop_fWorkshopForwardCastMaxXYBound.~SettingT();
}
}   // namespace ns_atexit_Workshop_fWorkshopForwardCastMaxXYBound

// @f4 0x142b5fc30
namespace ns_atexit_Workshop_fWorkshopItemConnectPointQueryRadius {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fWorkshopItemConnectPointQueryRadius:Workshop".
extern SettingT<INISettingCollection> Workshop_fWorkshopItemConnectPointQueryRadius;

// Exit-time destructor of the INI setting "fWorkshopItemConnectPointQueryRadius:Workshop".  src: STRING "fWorkshopItemConnectPointQueryRadius:Workshop" (the setting's key)
void DestroyINISetting_fWorkshopItemConnectPointQueryRadius_Workshop()
{
    Workshop_fWorkshopItemConnectPointQueryRadius.~SettingT();
}
}   // namespace ns_atexit_Workshop_fWorkshopItemConnectPointQueryRadius

// @f4 0x142b5fc70
namespace ns_atexit_fWorkshopItemWouldBeSnappedDistance {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fWorkshopItemWouldBeSnappedDistance:Workshop".
extern SettingT<INISettingCollection> fWorkshopItemWouldBeSnappedDistance_2;

// Exit-time destructor of the INI setting "fWorkshopItemWouldBeSnappedDistance:Workshop".  src: STRING "fWorkshopItemWouldBeSnappedDistance:Workshop" (the setting's key)
void DestroyINISetting_fWorkshopItemWouldBeSnappedDistance_Workshop()
{
    fWorkshopItemWouldBeSnappedDistance_2.~SettingT();
}
}   // namespace ns_atexit_fWorkshopItemWouldBeSnappedDistance

// @f4 0x142b5fcb0
namespace ns_atexit_Workshop_fWorkshopRepairComponentMult {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fWorkshopRepairComponentMult" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *Workshop_fWorkshopRepairComponentMult;

void SettingDestructor_fWorkshopRepairComponentMult()
{
    Workshop_fWorkshopRepairComponentMult = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&Workshop_fWorkshopRepairComponentMult);

    Setting_dtor(&Workshop_fWorkshopRepairComponentMult);
}
}   // namespace ns_atexit_Workshop_fWorkshopRepairComponentMult

// @f4 0x142b5fcf0
namespace ns_atexit_Workshop_fWorkshopRestrictedBuildMaxFloraRadius {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fWorkshopRestrictedBuildMaxFloraRadius" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *Workshop_fWorkshopRestrictedBuildMaxFloraRadius;

void SettingDestructor_fWorkshopRestrictedBuildMaxFloraRadius()
{
    Workshop_fWorkshopRestrictedBuildMaxFloraRadius = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&Workshop_fWorkshopRestrictedBuildMaxFloraRadius);

    Setting_dtor(&Workshop_fWorkshopRestrictedBuildMaxFloraRadius);
}
}   // namespace ns_atexit_Workshop_fWorkshopRestrictedBuildMaxFloraRadius

// @f4 0x142b5fd30
namespace ns_atexit_Workshop_fWorkshopRestrictedBuildMaxKeywordRadius {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fWorkshopRestrictedBuildMaxKeywordRadius" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *Workshop_fWorkshopRestrictedBuildMaxKeywordRadius;

void SettingDestructor_fWorkshopRestrictedBuildMaxKeywordRadius()
{
    Workshop_fWorkshopRestrictedBuildMaxKeywordRadius = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&Workshop_fWorkshopRestrictedBuildMaxKeywordRadius);

    Setting_dtor(&Workshop_fWorkshopRestrictedBuildMaxKeywordRadius);
}
}   // namespace ns_atexit_Workshop_fWorkshopRestrictedBuildMaxKeywordRadius

// @f4 0x142b5fd70
namespace ns_atexit_Workshop_fWorkshopRestrictedBuildMaxTurretRadius {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fWorkshopRestrictedBuildMaxTurretRadius" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *Workshop_fWorkshopRestrictedBuildMaxTurretRadius;

void SettingDestructor_fWorkshopRestrictedBuildMaxTurretRadius()
{
    Workshop_fWorkshopRestrictedBuildMaxTurretRadius = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&Workshop_fWorkshopRestrictedBuildMaxTurretRadius);

    Setting_dtor(&Workshop_fWorkshopRestrictedBuildMaxTurretRadius);
}
}   // namespace ns_atexit_Workshop_fWorkshopRestrictedBuildMaxTurretRadius

// @f4 0x142b5fdb0
namespace ns_atexit_Workshop_fWorkshopRestrictedBuildSpacing {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "fWorkshopRestrictedBuildSpacing" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *Workshop_fWorkshopRestrictedBuildSpacing;

void SettingDestructor_fWorkshopRestrictedBuildSpacing()
{
    Workshop_fWorkshopRestrictedBuildSpacing = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&Workshop_fWorkshopRestrictedBuildSpacing);

    Setting_dtor(&Workshop_fWorkshopRestrictedBuildSpacing);
}
}   // namespace ns_atexit_Workshop_fWorkshopRestrictedBuildSpacing

// @f4 0x142b5fdf0
namespace ns_atexit_fWorkshopShaderOutlineBurstAmount {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fWorkshopShaderOutlineBurstAmount:Workshop".
extern SettingT<INISettingCollection> fWorkshopShaderOutlineBurstAmount_2;

// Exit-time destructor of the INI setting "fWorkshopShaderOutlineBurstAmount:Workshop".  src: STRING "fWorkshopShaderOutlineBurstAmount:Workshop" (the setting's key)
void DestroyINISetting_fWorkshopShaderOutlineBurstAmount_Workshop()
{
    fWorkshopShaderOutlineBurstAmount_2.~SettingT();
}
}   // namespace ns_atexit_fWorkshopShaderOutlineBurstAmount

// @f4 0x142b5fe30
namespace ns_atexit_fWorkshopShaderSolidBurstAmount {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fWorkshopShaderSolidBurstAmount:Workshop".
extern SettingT<INISettingCollection> fWorkshopShaderSolidBurstAmount_2;

// Exit-time destructor of the INI setting "fWorkshopShaderSolidBurstAmount:Workshop".  src: STRING "fWorkshopShaderSolidBurstAmount:Workshop" (the setting's key)
void DestroyINISetting_fWorkshopShaderSolidBurstAmount_Workshop()
{
    fWorkshopShaderSolidBurstAmount_2.~SettingT();
}
}   // namespace ns_atexit_fWorkshopShaderSolidBurstAmount

// @f4 0x142b5fe70
namespace ns_atexit_Workshop_fWorkshopShapeCastMinNormal {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fWorkshopShapeCastMinNormal:Workshop".
extern SettingT<INISettingCollection> Workshop_fWorkshopShapeCastMinNormal;

// Exit-time destructor of the INI setting "fWorkshopShapeCastMinNormal:Workshop".  src: STRING "fWorkshopShapeCastMinNormal:Workshop" (the setting's key)
void DestroyINISetting_fWorkshopShapeCastMinNormal_Workshop()
{
    Workshop_fWorkshopShapeCastMinNormal.~SettingT();
}
}   // namespace ns_atexit_Workshop_fWorkshopShapeCastMinNormal

// @f4 0x142b5feb0
namespace ns_atexit_Workshop_fWorkshopShelterCheckHeight {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fWorkshopShelterCheckHeight:Workshop".
extern SettingT<INISettingCollection> Workshop_fWorkshopShelterCheckHeight;

// Exit-time destructor of the INI setting "fWorkshopShelterCheckHeight:Workshop".  src: STRING "fWorkshopShelterCheckHeight:Workshop" (the setting's key)
void DestroyINISetting_fWorkshopShelterCheckHeight_Workshop()
{
    Workshop_fWorkshopShelterCheckHeight.~SettingT();
}
}   // namespace ns_atexit_Workshop_fWorkshopShelterCheckHeight

// @f4 0x142b5ff30
namespace ns_atexit_Workshop_fWorkshopSnapIntersectOffset {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fWorkshopSnapIntersectOffset:Workshop".
extern SettingT<INISettingCollection> Workshop_fWorkshopSnapIntersectOffset;

// Exit-time destructor of the INI setting "fWorkshopSnapIntersectOffset:Workshop".  src: STRING "fWorkshopSnapIntersectOffset:Workshop" (the setting's key)
void DestroyINISetting_fWorkshopSnapIntersectOffset_Workshop()
{
    Workshop_fWorkshopSnapIntersectOffset.~SettingT();
}
}   // namespace ns_atexit_Workshop_fWorkshopSnapIntersectOffset

// @f4 0x142b5ff70
namespace ns_atexit_Workshop_fWorkshopSnapIntersectTolerance {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fWorkshopSnapIntersectTolerance:Workshop".
extern SettingT<INISettingCollection> Workshop_fWorkshopSnapIntersectTolerance;

// Exit-time destructor of the INI setting "fWorkshopSnapIntersectTolerance:Workshop".  src: STRING "fWorkshopSnapIntersectTolerance:Workshop" (the setting's key)
void DestroyINISetting_fWorkshopSnapIntersectTolerance_Workshop()
{
    Workshop_fWorkshopSnapIntersectTolerance.~SettingT();
}
}   // namespace ns_atexit_Workshop_fWorkshopSnapIntersectTolerance

// @f4 0x142b60030
namespace ns_atexit_Workshop_fWorkshopSupportedItemBoundsMult {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fWorkshopSupportedItemBoundsMult:Workshop".
extern SettingT<INISettingCollection> Workshop_fWorkshopSupportedItemBoundsMult;

// Exit-time destructor of the INI setting "fWorkshopSupportedItemBoundsMult:Workshop".  src: STRING "fWorkshopSupportedItemBoundsMult:Workshop" (the setting's key)
void DestroyINISetting_fWorkshopSupportedItemBoundsMult_Workshop()
{
    Workshop_fWorkshopSupportedItemBoundsMult.~SettingT();
}
}   // namespace ns_atexit_Workshop_fWorkshopSupportedItemBoundsMult

// @f4 0x142b60070
namespace ns_atexit_Workshop_fWorkshopSupportedItemRayCastLength {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fWorkshopSupportedItemRayCastLength:Workshop".
extern SettingT<INISettingCollection> Workshop_fWorkshopSupportedItemRayCastLength;

// Exit-time destructor of the INI setting "fWorkshopSupportedItemRayCastLength:Workshop".  src: STRING "fWorkshopSupportedItemRayCastLength:Workshop" (the setting's key)
void DestroyINISetting_fWorkshopSupportedItemRayCastLength_Workshop()
{
    Workshop_fWorkshopSupportedItemRayCastLength.~SettingT();
}
}   // namespace ns_atexit_Workshop_fWorkshopSupportedItemRayCastLength

// @f4 0x142b600b0
namespace ns_atexit_Workshop_fWorkshopSupportedItemRayCastStart {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fWorkshopSupportedItemRayCastStart:Workshop".
extern SettingT<INISettingCollection> Workshop_fWorkshopSupportedItemRayCastStart;

// Exit-time destructor of the INI setting "fWorkshopSupportedItemRayCastStart:Workshop".  src: STRING "fWorkshopSupportedItemRayCastStart:Workshop" (the setting's key)
void DestroyINISetting_fWorkshopSupportedItemRayCastStart_Workshop()
{
    Workshop_fWorkshopSupportedItemRayCastStart.~SettingT();
}
}   // namespace ns_atexit_Workshop_fWorkshopSupportedItemRayCastStart

// @f4 0x142b600f0
namespace ns_atexit_Workshop_fWorkshopThinItemCeilingCheckHeight {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fWorkshopThinItemCeilingCheckHeight:Workshop".
extern SettingT<INISettingCollection> Workshop_fWorkshopThinItemCeilingCheckHeight;

// Exit-time destructor of the INI setting "fWorkshopThinItemCeilingCheckHeight:Workshop".  src: STRING "fWorkshopThinItemCeilingCheckHeight:Workshop" (the setting's key)
void DestroyINISetting_fWorkshopThinItemCeilingCheckHeight_Workshop()
{
    Workshop_fWorkshopThinItemCeilingCheckHeight.~SettingT();
}
}   // namespace ns_atexit_Workshop_fWorkshopThinItemCeilingCheckHeight

// @f4 0x142b60170
namespace ns_atexit_PowerUtils_PowerGrid_GatherPowered_inputIsFalse {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerUtils_PowerGrid_GatherPowered_inputIsFalse;
void BSFixedString_dtor(void *object);

void atexit_PowerUtils_PowerGrid_GatherPowered_inputIsFalse() { BSFixedString_dtor(&PowerUtils_PowerGrid_GatherPowered_inputIsFalse); }
}   // namespace ns_atexit_PowerUtils_PowerGrid_GatherPowered_inputIsFalse

// @f4 0x142b60180
namespace ns_atexit_PowerUtils_PowerGrid_GatherPowered_inputIsTrue {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerUtils_PowerGrid_GatherPowered_inputIsTrue;
void BSFixedString_dtor(void *object);

void atexit_PowerUtils_PowerGrid_GatherPowered_inputIsTrue() { BSFixedString_dtor(&PowerUtils_PowerGrid_GatherPowered_inputIsTrue); }
}   // namespace ns_atexit_PowerUtils_PowerGrid_GatherPowered_inputIsTrue

// @f4 0x142b60190
namespace ns_atexit_Workshop_kLastGroundInfo {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray Workshop_kLastGroundInfo;
void BSTArray_TESObjectREFR_BSTArrayHeapAllocator_DestructItems(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_Workshop_kLastGroundInfo()
{
    if (Workshop_kLastGroundInfo.heap.data) {
        BSTArray_TESObjectREFR_BSTArrayHeapAllocator_DestructItems(&Workshop_kLastGroundInfo, 0, Workshop_kLastGroundInfo.base.size);
        Workshop_kLastGroundInfo.heap.Deallocate();
        Workshop_kLastGroundInfo.base.size = 0;
    }
    BSTArrayBase_dtor(&Workshop_kLastGroundInfo.base);
    BSTArrayHeapAllocator_dtor(&Workshop_kLastGroundInfo.heap);
}
}   // namespace ns_atexit_Workshop_kLastGroundInfo

// @f4 0x142b601f0
namespace ns_atexit_Workshop_kReferenceEventSink {
struct TESOpenCloseEvent;
struct TESDestructionStageChangedEvent;
namespace TESHarvestEvent { struct ItemHarvested; }
namespace LocationLinked { struct Event; }
namespace Bleedout { struct Event; }

// Receiver of one kind of game event.
template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
};

class WorkshopReferenceEventSink :
    public BSTEventSink<TESOpenCloseEvent>,
    public BSTEventSink<TESDestructionStageChangedEvent>,
    public BSTEventSink<TESHarvestEvent::ItemHarvested>,
    public BSTEventSink<LocationLinked::Event>,
    public BSTEventSink<Bleedout::Event>
{
};
extern WorkshopReferenceEventSink kReferenceEventSink;

// Exit-time destructor of the global object: every base class is destroyed, the last one first.
void atexit_Workshop_kReferenceEventSink()
{
    kReferenceEventSink.WorkshopReferenceEventSink::~WorkshopReferenceEventSink();
}
}   // namespace ns_atexit_Workshop_kReferenceEventSink

// @f4 0x142b60240
namespace ns_atexit_PowerUtils_PowerGrid_GatherPowered_outputIsFalse {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerUtils_PowerGrid_GatherPowered_outputIsFalse;
void BSFixedString_dtor(void *object);

void atexit_PowerUtils_PowerGrid_GatherPowered_outputIsFalse() { BSFixedString_dtor(&PowerUtils_PowerGrid_GatherPowered_outputIsFalse); }
}   // namespace ns_atexit_PowerUtils_PowerGrid_GatherPowered_outputIsFalse

// @f4 0x142b60250
namespace ns_atexit_PowerUtils_PowerGrid_GatherPowered_outputIsTrue {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerUtils_PowerGrid_GatherPowered_outputIsTrue;
void BSFixedString_dtor(void *object);

void atexit_PowerUtils_PowerGrid_GatherPowered_outputIsTrue() { BSFixedString_dtor(&PowerUtils_PowerGrid_GatherPowered_outputIsTrue); }
}   // namespace ns_atexit_PowerUtils_PowerGrid_GatherPowered_outputIsTrue

// @f4 0x142b60260
namespace ns_atexit_PowerUtils_PowerGrid_GatherPowered_outputIsUndetermined {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerUtils_PowerGrid_GatherPowered_outputIsUndetermined;
void BSFixedString_dtor(void *object);

void atexit_PowerUtils_PowerGrid_GatherPowered_outputIsUndetermined() { BSFixedString_dtor(&PowerUtils_PowerGrid_GatherPowered_outputIsUndetermined); }
}   // namespace ns_atexit_PowerUtils_PowerGrid_GatherPowered_outputIsUndetermined

// @f4 0x142b60270
namespace ns_atexit_anonymous_namespace_IsValidSnapPoint_parentNameStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char parentNameStr_Workshop;
void BSFixedString_dtor(void *object);

void atexit_anonymous_namespace_IsValidSnapPoint_parentNameStr() { BSFixedString_dtor(&parentNameStr_Workshop); }
}   // namespace ns_atexit_anonymous_namespace_IsValidSnapPoint_parentNameStr

// @f4 0x142b60280
namespace ns_atexit_anonymous_namespace_ForEachConnectPoint_parentNameStr_Workshop {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char anonymous_namespace_ForEachConnectPoint_lambda_09033b36_parentNameStr;
void BSFixedString_dtor(void *object);

void atexit_anonymous_namespace_ForEachConnectPoint_parentNameStr_Workshop() { BSFixedString_dtor(&anonymous_namespace_ForEachConnectPoint_lambda_09033b36_parentNameStr); }
}   // namespace ns_atexit_anonymous_namespace_ForEachConnectPoint_parentNameStr_Workshop

// @f4 0x142b60290
namespace ns_atexit_anonymous_namespace_ForEachConnectPoint_parentNameStr_Workshop_2 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char anonymous_namespace_ForEachConnectPoint_lambda_4b299c8a_parentNameStr;
void BSFixedString_dtor(void *object);

void atexit_anonymous_namespace_ForEachConnectPoint_parentNameStr_Workshop_2() { BSFixedString_dtor(&anonymous_namespace_ForEachConnectPoint_lambda_4b299c8a_parentNameStr); }
}   // namespace ns_atexit_anonymous_namespace_ForEachConnectPoint_parentNameStr_Workshop_2

// @f4 0x142b602a0
namespace ns_atexit_anonymous_namespace_ForEachConnectPoint_parentNameStr_Workshop_3 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char anonymous_namespace_ForEachConnectPoint_lambda_9dace970_parentNameStr;
void BSFixedString_dtor(void *object);

void atexit_anonymous_namespace_ForEachConnectPoint_parentNameStr_Workshop_3() { BSFixedString_dtor(&anonymous_namespace_ForEachConnectPoint_lambda_9dace970_parentNameStr); }
}   // namespace ns_atexit_anonymous_namespace_ForEachConnectPoint_parentNameStr_Workshop_3

// @f4 0x142b602b0
namespace ns_atexit_anonymous_namespace_ForEachConnectPoint_parentNameStr_Workshop_4 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char anonymous_namespace_ForEachConnectPoint_lambda_711f7a2c_parentNameStr;
void BSFixedString_dtor(void *object);

void atexit_anonymous_namespace_ForEachConnectPoint_parentNameStr_Workshop_4() { BSFixedString_dtor(&anonymous_namespace_ForEachConnectPoint_lambda_711f7a2c_parentNameStr); }
}   // namespace ns_atexit_anonymous_namespace_ForEachConnectPoint_parentNameStr_Workshop_4

// @f4 0x142b602c0
namespace ns_atexit_anonymous_namespace_ForEachConnectPoint_parentNameStr_Workshop_5 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char anonymous_namespace_ForEachConnectPoint_lambda_7cb17451_parentNameStr;
void BSFixedString_dtor(void *object);

void atexit_anonymous_namespace_ForEachConnectPoint_parentNameStr_Workshop_5() { BSFixedString_dtor(&anonymous_namespace_ForEachConnectPoint_lambda_7cb17451_parentNameStr); }
}   // namespace ns_atexit_anonymous_namespace_ForEachConnectPoint_parentNameStr_Workshop_5

// @f4 0x142b602d0
namespace ns_atexit_anonymous_namespace_ForEachConnectPoint_parentNameStr_Workshop_6 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char anonymous_namespace_ForEachConnectPoint_lambda_251b328c_parentNameStr;
void BSFixedString_dtor(void *object);

void atexit_anonymous_namespace_ForEachConnectPoint_parentNameStr_Workshop_6() { BSFixedString_dtor(&anonymous_namespace_ForEachConnectPoint_lambda_251b328c_parentNameStr); }
}   // namespace ns_atexit_anonymous_namespace_ForEachConnectPoint_parentNameStr_Workshop_6

// @f4 0x142b602e0
namespace ns_atexit_anonymous_namespace_ForEachConnectPoint_parentNameStr_Workshop_7 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char anonymous_namespace_ForEachConnectPoint_lambda_5a6045c1_parentNameStr;
void BSFixedString_dtor(void *object);

void atexit_anonymous_namespace_ForEachConnectPoint_parentNameStr_Workshop_7() { BSFixedString_dtor(&anonymous_namespace_ForEachConnectPoint_lambda_5a6045c1_parentNameStr); }
}   // namespace ns_atexit_anonymous_namespace_ForEachConnectPoint_parentNameStr_Workshop_7

// @f4 0x142b602f0
namespace ns_atexit_anonymous_namespace_ForEachConnectPoint_parentNameStr_Workshop_8 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char anonymous_namespace_ForEachConnectPoint_lambda_e75324c6_parentNameStr;
void BSFixedString_dtor(void *object);

void atexit_anonymous_namespace_ForEachConnectPoint_parentNameStr_Workshop_8() { BSFixedString_dtor(&anonymous_namespace_ForEachConnectPoint_lambda_e75324c6_parentNameStr); }
}   // namespace ns_atexit_anonymous_namespace_ForEachConnectPoint_parentNameStr_Workshop_8

// @f4 0x142b60400
namespace ns_atexit_Workshop_sWorkshopCannotRepairItemPrompt {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sWorkshopCannotRepairItemPrompt" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *Workshop_sWorkshopCannotRepairItemPrompt;

void SettingDestructor_sWorkshopCannotRepairItemPrompt()
{
    Workshop_sWorkshopCannotRepairItemPrompt = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&Workshop_sWorkshopCannotRepairItemPrompt);

    Setting_dtor(&Workshop_sWorkshopCannotRepairItemPrompt);
}
}   // namespace ns_atexit_Workshop_sWorkshopCannotRepairItemPrompt

// @f4 0x142b60440
namespace ns_atexit_Workshop_sWorkshopContainerContentsTransferred {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sWorkshopContainerContentsTransferred" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *Workshop_sWorkshopContainerContentsTransferred;

void SettingDestructor_sWorkshopContainerContentsTransferred()
{
    Workshop_sWorkshopContainerContentsTransferred = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&Workshop_sWorkshopContainerContentsTransferred);

    Setting_dtor(&Workshop_sWorkshopContainerContentsTransferred);
}
}   // namespace ns_atexit_Workshop_sWorkshopContainerContentsTransferred

// @f4 0x142b60480
namespace ns_atexit_Workshop_sWorkshopItemStored {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sWorkshopItemStored" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *Workshop_sWorkshopItemStored;

void SettingDestructor_sWorkshopItemStored()
{
    Workshop_sWorkshopItemStored = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&Workshop_sWorkshopItemStored);

    Setting_dtor(&Workshop_sWorkshopItemStored);
}
}   // namespace ns_atexit_Workshop_sWorkshopItemStored

// @f4 0x142b604c0
namespace ns_atexit_Workshop_sWorkshopItemsUsed {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sWorkshopItemsUsed" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *Workshop_sWorkshopItemsUsed;

void SettingDestructor_sWorkshopItemsUsed()
{
    Workshop_sWorkshopItemsUsed = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&Workshop_sWorkshopItemsUsed);

    Setting_dtor(&Workshop_sWorkshopItemsUsed);
}
}   // namespace ns_atexit_Workshop_sWorkshopItemsUsed

// @f4 0x142b60600
namespace ns_atexit_sWorkshopMenuScrapText {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sWorkshopMenuScrapText" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *sWorkshopMenuScrapText_2;

void SettingDestructor_sWorkshopMenuScrapText()
{
    sWorkshopMenuScrapText_2 = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&sWorkshopMenuScrapText_2);

    Setting_dtor(&sWorkshopMenuScrapText_2);
}
}   // namespace ns_atexit_sWorkshopMenuScrapText

// @f4 0x142b60640
namespace ns_atexit_Workshop_sWorkshopRatingBeds {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char SettingT_GameSettingCollection_vftable[];  // the setting type's vtable
extern Setting Workshop_sWorkshopRatingBeds;
extern SettingCollection* SettingT_GameSettingCollection_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void atexit_Workshop_sWorkshopRatingBeds()
{
    Workshop_sWorkshopRatingBeds.vtable = SettingT_GameSettingCollection_vftable;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&Workshop_sWorkshopRatingBeds);
    Setting_dtor(&Workshop_sWorkshopRatingBeds);
}
}   // namespace ns_atexit_Workshop_sWorkshopRatingBeds

// @f4 0x142b60680
namespace ns_atexit_Workshop_sWorkshopRatingFood {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sWorkshopRatingFood" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *Workshop_sWorkshopRatingFood;

void SettingDestructor_sWorkshopRatingFood()
{
    Workshop_sWorkshopRatingFood = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&Workshop_sWorkshopRatingFood);

    Setting_dtor(&Workshop_sWorkshopRatingFood);
}
}   // namespace ns_atexit_Workshop_sWorkshopRatingFood

// @f4 0x142b606c0
namespace ns_atexit_Workshop_sWorkshopRatingHappiness {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sWorkshopRatingHappiness" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *Workshop_sWorkshopRatingHappiness;

void SettingDestructor_sWorkshopRatingHappiness()
{
    Workshop_sWorkshopRatingHappiness = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&Workshop_sWorkshopRatingHappiness);

    Setting_dtor(&Workshop_sWorkshopRatingHappiness);
}
}   // namespace ns_atexit_Workshop_sWorkshopRatingHappiness

// @f4 0x142b60700
namespace ns_atexit_Workshop_sWorkshopRatingPopulation {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sWorkshopRatingPopulation" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *Workshop_sWorkshopRatingPopulation;

void SettingDestructor_sWorkshopRatingPopulation()
{
    Workshop_sWorkshopRatingPopulation = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&Workshop_sWorkshopRatingPopulation);

    Setting_dtor(&Workshop_sWorkshopRatingPopulation);
}
}   // namespace ns_atexit_Workshop_sWorkshopRatingPopulation

// @f4 0x142b60740
namespace ns_atexit_Workshop_sWorkshopRatingPower {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sWorkshopRatingPower" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *Workshop_sWorkshopRatingPower;

void SettingDestructor_sWorkshopRatingPower()
{
    Workshop_sWorkshopRatingPower = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&Workshop_sWorkshopRatingPower);

    Setting_dtor(&Workshop_sWorkshopRatingPower);
}
}   // namespace ns_atexit_Workshop_sWorkshopRatingPower

// @f4 0x142b60780
namespace ns_atexit_Workshop_sWorkshopRatingSafety {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sWorkshopRatingSafety" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *Workshop_sWorkshopRatingSafety;

void SettingDestructor_sWorkshopRatingSafety()
{
    Workshop_sWorkshopRatingSafety = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&Workshop_sWorkshopRatingSafety);

    Setting_dtor(&Workshop_sWorkshopRatingSafety);
}
}   // namespace ns_atexit_Workshop_sWorkshopRatingSafety

// @f4 0x142b607c0
namespace ns_atexit_Workshop_sWorkshopRatingWater {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sWorkshopRatingWater" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *Workshop_sWorkshopRatingWater;

void SettingDestructor_sWorkshopRatingWater()
{
    Workshop_sWorkshopRatingWater = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&Workshop_sWorkshopRatingWater);

    Setting_dtor(&Workshop_sWorkshopRatingWater);
}
}   // namespace ns_atexit_Workshop_sWorkshopRatingWater

// @f4 0x142b60800
namespace ns_atexit_Workshop_sWorkshopRedundantWiresRemoved {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sWorkshopRedundantWiresRemoved" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *Workshop_sWorkshopRedundantWiresRemoved;

void SettingDestructor_sWorkshopRedundantWiresRemoved()
{
    Workshop_sWorkshopRedundantWiresRemoved = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&Workshop_sWorkshopRedundantWiresRemoved);

    Setting_dtor(&Workshop_sWorkshopRedundantWiresRemoved);
}
}   // namespace ns_atexit_Workshop_sWorkshopRedundantWiresRemoved

// @f4 0x142b60840
namespace ns_atexit_Workshop_sWorkshopRepairItemPrompt {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sWorkshopRepairItemPrompt" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *Workshop_sWorkshopRepairItemPrompt;

void SettingDestructor_sWorkshopRepairItemPrompt()
{
    Workshop_sWorkshopRepairItemPrompt = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&Workshop_sWorkshopRepairItemPrompt);

    Setting_dtor(&Workshop_sWorkshopRepairItemPrompt);
}
}   // namespace ns_atexit_Workshop_sWorkshopRepairItemPrompt

// @f4 0x142b60880
namespace ns_atexit_Workshop_sWorkshopScrapItemPrompt {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sWorkshopScrapItemPrompt" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *Workshop_sWorkshopScrapItemPrompt;

void SettingDestructor_sWorkshopScrapItemPrompt()
{
    Workshop_sWorkshopScrapItemPrompt = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&Workshop_sWorkshopScrapItemPrompt);

    Setting_dtor(&Workshop_sWorkshopScrapItemPrompt);
}
}   // namespace ns_atexit_Workshop_sWorkshopScrapItemPrompt

// @f4 0x142b608c0
namespace ns_atexit_Workshop_sWorkshopScrapPrompt {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sWorkshopScrapPrompt" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *Workshop_sWorkshopScrapPrompt;

void SettingDestructor_sWorkshopScrapPrompt()
{
    Workshop_sWorkshopScrapPrompt = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&Workshop_sWorkshopScrapPrompt);

    Setting_dtor(&Workshop_sWorkshopScrapPrompt);
}
}   // namespace ns_atexit_Workshop_sWorkshopScrapPrompt

// @f4 0x142b60900
namespace ns_atexit_Workshop_sWorkshopStoreItemPrompt {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sWorkshopStoreItemPrompt" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *Workshop_sWorkshopStoreItemPrompt;

void SettingDestructor_sWorkshopStoreItemPrompt()
{
    Workshop_sWorkshopStoreItemPrompt = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&Workshop_sWorkshopStoreItemPrompt);

    Setting_dtor(&Workshop_sWorkshopStoreItemPrompt);
}
}   // namespace ns_atexit_Workshop_sWorkshopStoreItemPrompt

// @f4 0x142b60940
namespace ns_atexit_Workshop_sWorkshopWallItemsStored {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sWorkshopWallItemsStored" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *Workshop_sWorkshopWallItemsStored;

void SettingDestructor_sWorkshopWallItemsStored()
{
    Workshop_sWorkshopWallItemsStored = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&Workshop_sWorkshopWallItemsStored);

    Setting_dtor(&Workshop_sWorkshopWallItemsStored);
}
}   // namespace ns_atexit_Workshop_sWorkshopWallItemsStored

// @f4 0x142b60980
namespace ns_atexit_Workshop_sWorkshopWire {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sWorkshopWire" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *Workshop_sWorkshopWire;

void SettingDestructor_sWorkshopWire()
{
    Workshop_sWorkshopWire = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&Workshop_sWorkshopWire);

    Setting_dtor(&Workshop_sWorkshopWire);
}
}   // namespace ns_atexit_Workshop_sWorkshopWire

// @f4 0x142b609c0
namespace ns_atexit_Workshop_spInputLayer {
struct Object;
struct MemoryManager;

extern Object* Workshop_spInputLayer;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

int BSInputEnableLayer_DecRef(Object* object);
void MemoryManager_UpdateInitState(MemoryManager* pool, int* state);
void MemoryManager_Deallocate(MemoryManager* pool, void* object, int flags);

void atexit_Workshop_spInputLayer()
{
    Object* object = Workshop_spInputLayer;
    if (object == NULL)
        return;
    if (BSInputEnableLayer_DecRef(object) != 0)
        return;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
}
}   // namespace ns_atexit_Workshop_spInputLayer

// @f4 0x142b60a20
namespace ns_atexit_Workshop_spSharedScrappableNPSystemData {
class RefObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void DeleteThis();  // slot 3

    // Drops one reference (the low 16 bits at +8), deleting the object on the last one; nothing when its size is 0.
    void RemoveReference()
    {
        if (size != 0) {
            long* word = reinterpret_cast<long*>(&references);
            uint32_t old;
            uint32_t next;
            do {
                old = *word;
                next = (((old - 1) ^ old) & 0xFFFF) ^ old;
            } while (static_cast<uint32_t>(_InterlockedCompareExchange(word, next, old)) != old);
            if (!static_cast<uint16_t>(next)) {
                DeleteThis();
            }
        }
    }

    uint16_t references;  // 08
    uint16_t size;        // 0A
};
extern RefObject* Workshop_spSharedScrappableNPSystemData;

// Releases the reference held at 0x1458e09a0 and clears it.
void atexit_Workshop_spSharedScrappableNPSystemData()
{
    if (Workshop_spSharedScrappableNPSystemData) {
        Workshop_spSharedScrappableNPSystemData->RemoveReference();
    }
    Workshop_spSharedScrappableNPSystemData = 0;
}
}   // namespace ns_atexit_Workshop_spSharedScrappableNPSystemData

// @f4 0x142b60a80
namespace ns_atexit_Workshop_uWorkshopBudgetDrawCount {
// src: CommonLibF4 (RE::Setting / RE::SettingCollection)
class Setting
{
public:
    virtual ~Setting();
};

// src: CommonLibF4 (RE::SettingCollection: destructor, Add, Remove)
class SettingCollection
{
public:
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

// src: PDB 1.10.155 (Setting: vtable, data, name)
struct SettingStorage
{
    const void* __vftable;  // 00
    uint64_t data;          // 08
    const char* name;       // 10
};

// src: PDB 1.10.155 (Workshop::uWorkshopBudgetDrawCount, a SettingT<INISettingCollection>)
extern SettingStorage Workshop_uWorkshopBudgetDrawCount;
// src: PDB 1.10.155 (SettingT<INISettingCollection>::`vftable')
extern const unsigned char SettingT_INISettingCollection_vftable[];
// src: PDB 1.10.155 (SettingT<INISettingCollection>::pCollection)
extern SettingCollection* SettingT_INISettingCollection_pCollection;

extern void SettingT_INISettingCollection_InitCollection();            // SettingT<INISettingCollection>::InitCollection
extern void Setting_dtor(Setting* setting);  // Setting::~Setting

// src: PDB 1.10.155
// Workshop::`dynamic atexit destructor for 'uWorkshopBudgetDrawCount''
void atexit_Workshop_uWorkshopBudgetDrawCount()
{
    Workshop_uWorkshopBudgetDrawCount.__vftable = SettingT_INISettingCollection_vftable;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&Workshop_uWorkshopBudgetDrawCount));
    Setting_dtor(reinterpret_cast<Setting*>(&Workshop_uWorkshopBudgetDrawCount));
}
}   // namespace ns_atexit_Workshop_uWorkshopBudgetDrawCount

// @f4 0x142b60ac0
namespace ns_atexit_Workshop_uWorkshopBudgetTriangleCount {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "uWorkshopBudgetTriangleCount:Workshop".
extern SettingT<INISettingCollection> Workshop_uWorkshopBudgetTriangleCount;

// Exit-time destructor of the INI setting "uWorkshopBudgetTriangleCount:Workshop".  src: STRING "uWorkshopBudgetTriangleCount:Workshop" (the setting's key)
void DestroyINISetting_uWorkshopBudgetTriangleCount_Workshop()
{
    Workshop_uWorkshopBudgetTriangleCount.~SettingT();
}
}   // namespace ns_atexit_Workshop_uWorkshopBudgetTriangleCount
