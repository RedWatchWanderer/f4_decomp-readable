// ExamineMenu: class
// src: PC_PDB_2019 (the first base and the new virtual functions; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "types/WorkbenchMenuBase.h"

class BGSInventoryItem;
class BGSKeyword;
class BGSObjectInstanceExtra;
class ExtraDataList;
class InventoryUserUIInterfaceEntry;
class NiAVObject;
class TESBoundObject;
namespace BGSMod { namespace Attachment { class Mod; }}
namespace Scaleform { namespace GFx { class Value; }}

class ExamineMenu : public WorkbenchMenuBase
{
public:
    // src: PC_PDB_2019
    enum INSPECT_MODE_STATE
    {
        IMS_MOD_SLOT_SELECT,
        IMS_SELECT_NEW_MOD,
        IMS_INV_COMPONENT_SELECT,
        IMS_ITEM_SELECT,
        IMS_CONFIRM,
    };

    virtual ~ExamineMenu();
    virtual int GetInventoryEntryEquipState(const InventoryUserUIInterfaceEntry &) const;
    virtual void ShowCurrent3D();
    virtual TESBoundObject *GetCurrentObj();
    virtual void FindWeaponMods(TESBoundObject *, Scaleform::GFx::Value &);
    virtual void BuildPossibleModList(TESBoundObject *);
    virtual void SwitchMod(int, Scaleform::GFx::Value &);
    virtual void NextItemPart();
    virtual void PreviousItemPart();
    virtual void AttachModToPreview(bool);
    virtual BGSObjectInstanceExtra *GetInitialObjectInstanceExtra();
    virtual BGSObjectInstanceExtra *GetObjectInstanceExtra();
    virtual const ExtraDataList *GetItemExtraDataList();
    virtual void HighlightWeaponPart();
    virtual void ResetHighlight();
    virtual void CreateModdedInventoryItem();
    virtual void RevertToInventoryItem();
    virtual const char *GetCurrentName();
    virtual void RenameCurrent(const char *);
    virtual void UpdateItemCard(bool);
    virtual void UpdateItemList(int);
    virtual const char *GetBuildConfirmButtonLabel() const;
    virtual void GetBuildConfirmQuestion(char *, unsigned int) const;
    virtual bool GetCanRepairSelectedItem();
    virtual NiAVObject *GetCurrent3D() const;
    virtual bool GetCurrent3DLoaded() const;
    virtual bool GetIsValidInventoryItem(const BGSInventoryItem &, unsigned int) const;
    virtual const char *GetMenuName() const;
    virtual void OnSwitchBaseItem();
    virtual void PopulateInventoryItemObj(void *, const InventoryUserUIInterfaceEntry &, Scaleform::GFx::Value &);   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > by value
    virtual void RegisterMenuComponents(void *);   // const Scaleform::GFx::FunctionHandler::Params &
    virtual void RepairSelectedItem();
    virtual void SetFilter();
    virtual void SetMouseRotation(bool);
    virtual void ToggleItemEquipped();
    virtual void UpdateModSlotList();
    virtual void UpdateModChoiceList();
    virtual const char *GetRankSuffix(unsigned int);
    virtual bool QIgnoreRank();
    virtual bool ShouldInitToFirstMod();
    virtual void SetDataForConditionCheck();
    virtual bool AddLooseModToModChoiceArray(BGSMod::Attachment::Mod *, unsigned char);
    virtual bool ShouldShowModSlot(const BGSKeyword *);
};
