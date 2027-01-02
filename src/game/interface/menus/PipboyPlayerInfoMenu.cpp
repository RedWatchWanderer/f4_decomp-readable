// The player's figures in the Pip-Boy's movie, game/interface/menus/PipboyPlayerInfoMenu.cpp in the original source (src: PDB 1.10.155).
#define AUTOMEMCONTEXT_SPECIAL_MEMBERS
#define BSFIXEDSTRINGCS_SPECIAL_MEMBERS
#define BSFIXEDSTRING_COMPARE_SPECIAL_MEMBERS
#define BSREADWRITELOCK_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTEVENTSINK_SPECIAL_MEMBERS
#define SCALEFORM_GFX_VALUE_SPECIAL_MEMBERS
#define SUBGRAPHIDENTIFIER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSPointerHandleManager.h"
#include "BSQueuedResourceCollection.h"
#include "BSSubGraphDataTypes.h"
#include "MovementDefines.h"
#include "NewOverloads.h"
#include "Scaleform_GFx_Value.h"
#include "Scaleform_Render_Matrix3x4.h"
#include "bhkconvert.h"
#include "types/AutoMemContext.h"
#include "types/PipboyObject.h"
#include "types/PipboyPlayerInfoData.h"
#include "types/PipboyDataManager.h"
#include "types/PipboyPlayerInfoMenu.h"
#include "types/PipboySubMenu.inl"

// @f4 0x142a88eb0  game/interface/menus/PipboyPlayerInfoMenu.cpp:26
// @f4 0x142bcf640
const BSFixedStringCS PipboyPlayerInfoMenu::ScaleformCurrentHealthKeySC("CurrHP");

// @f4 0x142a89090  game/interface/menus/PipboyPlayerInfoMenu.cpp:27
// @f4 0x142bcf6e0
const BSFixedStringCS PipboyPlayerInfoMenu::ScaleformMaxHealthKeySC("MaxHP");

// @f4 0x142a89000  game/interface/menus/PipboyPlayerInfoMenu.cpp:28
// @f4 0x142bcf6b0
const BSFixedStringCS PipboyPlayerInfoMenu::ScaleformInventoryEncumbranceKeySC("CurrWeight");

// @f4 0x142a890c0  game/interface/menus/PipboyPlayerInfoMenu.cpp:29
// @f4 0x142bcf6f0
const BSFixedStringCS PipboyPlayerInfoMenu::ScaleformMaxInventoryEncumbranceKeySC("MaxWeight");

// @f4 0x142a88fd0  game/interface/menus/PipboyPlayerInfoMenu.cpp:30
// @f4 0x142bcf6a0
const BSFixedStringCS PipboyPlayerInfoMenu::ScaleformGoldKeySC("Caps");

// @f4 0x142a89120  game/interface/menus/PipboyPlayerInfoMenu.cpp:31
// @f4 0x142bcf710
const BSFixedStringCS PipboyPlayerInfoMenu::ScaleformPerkPointsKeySC("PerkPoints");

// @f4 0x142a891b0  game/interface/menus/PipboyPlayerInfoMenu.cpp:32
// @f4 0x142bcf740
const BSFixedStringCS PipboyPlayerInfoMenu::ScaleformStaminaKeySC("stamina");

// @f4 0x142a890f0  game/interface/menus/PipboyPlayerInfoMenu.cpp:33
// @f4 0x142bcf700
const BSFixedStringCS PipboyPlayerInfoMenu::ScaleformMaxStaminaKeySC("maxStamina");

// @f4 0x142a88e50  game/interface/menus/PipboyPlayerInfoMenu.cpp:34
// @f4 0x142bcf620
const BSFixedStringCS PipboyPlayerInfoMenu::ScaleformActionPointKeySC("CurrAP");

// @f4 0x142a89060  game/interface/menus/PipboyPlayerInfoMenu.cpp:35
// @f4 0x142bcf6d0
const BSFixedStringCS PipboyPlayerInfoMenu::ScaleformMaxActionPointKeySC("MaxAP");

// @f4 0x142a89030  game/interface/menus/PipboyPlayerInfoMenu.cpp:36
// @f4 0x142bcf6c0
const BSFixedStringCS PipboyPlayerInfoMenu::ScaleformLevelKeySC("XPLevel");

// @f4 0x142a88f70  game/interface/menus/PipboyPlayerInfoMenu.cpp:37
// @f4 0x142bcf680
const BSFixedStringCS PipboyPlayerInfoMenu::ScaleformExperienceKeySC("experience");

// @f4 0x142a88fa0  game/interface/menus/PipboyPlayerInfoMenu.cpp:38
// @f4 0x142bcf690
const BSFixedStringCS PipboyPlayerInfoMenu::ScaleformExperiencePercentKeySC("XPProgressPct");

// @f4 0x142a89150  game/interface/menus/PipboyPlayerInfoMenu.cpp:39
// @f4 0x142bcf720
const BSFixedStringCS PipboyPlayerInfoMenu::ScaleformPlayerNameKeySC("PlayerName");

// @f4 0x142a88f10  game/interface/menus/PipboyPlayerInfoMenu.cpp:40
// @f4 0x142bcf660
const BSFixedStringCS PipboyPlayerInfoMenu::ScaleformDateMonthKeySC("DateMonth");

// @f4 0x142a88ee0  game/interface/menus/PipboyPlayerInfoMenu.cpp:41
// @f4 0x142bcf650
const BSFixedStringCS PipboyPlayerInfoMenu::ScaleformDateDayKeySC("DateDay");

// @f4 0x142a88f40  game/interface/menus/PipboyPlayerInfoMenu.cpp:42
// @f4 0x142bcf670
const BSFixedStringCS PipboyPlayerInfoMenu::ScaleformDateYearKeySC("DateYear");

// @f4 0x142a891e0  game/interface/menus/PipboyPlayerInfoMenu.cpp:43
// @f4 0x142bcf750
const BSFixedStringCS PipboyPlayerInfoMenu::ScaleformTimeHourKeySC("TimeHour");

// @f4 0x142a89210  game/interface/menus/PipboyPlayerInfoMenu.cpp:44
// @f4 0x142bcf760
const BSFixedStringCS PipboyPlayerInfoMenu::ScaleformTotalDamageKeySC("TotalDamages");

// @f4 0x142a89240  game/interface/menus/PipboyPlayerInfoMenu.cpp:45
// @f4 0x142bcf770
const BSFixedStringCS PipboyPlayerInfoMenu::ScaleformTotalResistKeySC("TotalResists");

// @f4 0x142a89180  game/interface/menus/PipboyPlayerInfoMenu.cpp:46
// @f4 0x142bcf730
const BSFixedStringCS PipboyPlayerInfoMenu::ScaleformSlotResistKeySC("SlotResists");

// @f4 0x142a89270  game/interface/menus/PipboyPlayerInfoMenu.cpp:47
// @f4 0x142bcf780
const BSFixedStringCS PipboyPlayerInfoMenu::ScaleformTypeKeySC("type");

// @f4 0x142a892a0  game/interface/menus/PipboyPlayerInfoMenu.cpp:48
// @f4 0x142bcf790
const BSFixedStringCS PipboyPlayerInfoMenu::ScaleformValueKeySC("value");

// @f4 0x142a88e80  game/interface/menus/PipboyPlayerInfoMenu.cpp:49
// @f4 0x142bcf630
const BSFixedStringCS PipboyPlayerInfoMenu::ScaleformCurrentHPGainKeySC("CurrentHPGain");

// @f4 0x140b9c180  game/interface/menus/PipboyPlayerInfoMenu.cpp:53
PipboyPlayerInfoMenu::PipboyPlayerInfoMenu(Scaleform::GFx::Value& arDataObj, Scaleform::GFx::Value& arMenuObj) : PipboySubMenu(arDataObj, arMenuObj)
{
}

// The scalar deleting destructor, which the compiler makes
// @f4 0x140b9da20

// @f4 0x140b9c1b0  game/interface/menus/PipboyPlayerInfoMenu.cpp:59
void PipboyPlayerInfoMenu::UpdateData()
{
    AutoMemContext context(MC_UI_SCALEFORM, false, __FILE__, __LINE__);

    const PipboyObject& rplayerInfo = PipboyDataManager::QInstance().QPlayerInfoData().QDataObject();
    UpdateCSStringDataEntry(&rplayerInfo, PipboyPlayerInfoData::PlayerNameKeySC, ScaleformPlayerNameKeySC, rDataObj);
    UpdateSimpleDataEntry<double, float>(&rplayerInfo, PipboyPlayerInfoData::CurrentHealthKeySC, ScaleformCurrentHealthKeySC, rDataObj);
    UpdateSimpleDataEntry<double, float>(&rplayerInfo, PipboyPlayerInfoData::MaxHealthKeySC, ScaleformMaxHealthKeySC, rDataObj);
    UpdateSimpleDataEntry<double, float>(&rplayerInfo, PipboyPlayerInfoData::ActionPointKeySC, ScaleformActionPointKeySC, rDataObj);
    UpdateSimpleDataEntry<double, float>(&rplayerInfo, PipboyPlayerInfoData::MaxActionPointKeySC, ScaleformMaxActionPointKeySC, rDataObj);
    UpdateSimpleDataEntry<double, float>(&rplayerInfo, PipboyPlayerInfoData::InventoryEncumbranceKeySC, ScaleformInventoryEncumbranceKeySC, rDataObj);
    UpdateSimpleDataEntry<double, float>(&rplayerInfo, PipboyPlayerInfoData::MaxInventoryEncumbranceKeySC, ScaleformMaxInventoryEncumbranceKeySC, rDataObj);
    UpdateSimpleDataEntry<unsigned long, int>(&rplayerInfo, PipboyPlayerInfoData::GoldKeySC, ScaleformGoldKeySC, rDataObj);
    UpdateSimpleDataEntry<unsigned long, unsigned int>(&rplayerInfo, PipboyPlayerInfoData::PerkPointsKeySC, ScaleformPerkPointsKeySC, rDataObj);
    UpdateSimpleDataEntry<unsigned long, int>(&rplayerInfo, PipboyPlayerInfoData::LevelKeySC, ScaleformLevelKeySC, rDataObj);
    UpdateSimpleDataEntry<double, float>(&rplayerInfo, PipboyPlayerInfoData::ExperiencePercentKeySC, ScaleformExperiencePercentKeySC, rDataObj);
    UpdateSimpleDataEntry<unsigned long, unsigned int>(&rplayerInfo, PipboyPlayerInfoData::DateMonthKeySC, ScaleformDateMonthKeySC, rDataObj);
    UpdateSimpleDataEntry<unsigned long, char>(&rplayerInfo, PipboyPlayerInfoData::DateDayKeySC, ScaleformDateDayKeySC, rDataObj);
    UpdateSimpleDataEntry<unsigned long, unsigned int>(&rplayerInfo, PipboyPlayerInfoData::DateYearKeySC, ScaleformDateYearKeySC, rDataObj);
    UpdateSimpleDataEntry<double, float>(&rplayerInfo, PipboyPlayerInfoData::TimeHourKeySC, ScaleformTimeHourKeySC, rDataObj);
    UpdateSimpleDataEntry<double, float>(&rplayerInfo, PipboyPlayerInfoData::CurrentHPGainKeySC, ScaleformCurrentHPGainKeySC, rDataObj);

    Scaleform::GFx::Value rScaleformTotalDamageData;
    rDataObj.GetMember(PipboyPlayerInfoData::TotalDamageKeySC.QString(), &rScaleformTotalDamageData);
    rScaleformTotalDamageData.ClearElements();
    const PipboyArray* ptotalDamage = rplayerInfo.GetMember<PipboyArray>(PipboyPlayerInfoData::TotalDamageKeySC);
    for (unsigned int i = 0; i < ptotalDamage->GetSize(); ++i)
    {
        Scaleform::GFx::Value scaleformEntry;
        const PipboyObject* pdamage = ptotalDamage->GetElement<PipboyObject>(i);
        rScaleformTotalDamageData.GetMovie()->CreateObject(&scaleformEntry, nullptr, nullptr, 0);
        UpdateSimpleDataEntry<unsigned long, unsigned int>(pdamage, PipboyPlayerInfoData::TypeKeySC, ScaleformTypeKeySC, scaleformEntry);
        UpdateSimpleDataEntry<double, float>(pdamage, PipboyPlayerInfoData::ValueKeySC, ScaleformValueKeySC, scaleformEntry);
        rScaleformTotalDamageData.PushBack(scaleformEntry);
    }

    Scaleform::GFx::Value rScaleformTotalResistData;
    Scaleform::GFx::Value rScaleformTotalSlotData;
    rDataObj.GetMember(PipboyPlayerInfoData::TotalResistKeySC.QString(), &rScaleformTotalResistData);
    rDataObj.GetMember(PipboyPlayerInfoData::SlotResistKeySC.QString(), &rScaleformTotalSlotData);
    rScaleformTotalResistData.ClearElements();
    rScaleformTotalSlotData.ClearElements();
    const PipboyArray* ptotalResist = rplayerInfo.GetMember<PipboyArray>(PipboyPlayerInfoData::TotalResistKeySC);
    const PipboyArray* pslotResist = rplayerInfo.GetMember<PipboyArray>(PipboyPlayerInfoData::SlotResistKeySC);
    for (unsigned int i = 0; i < ptotalResist->GetSize(); ++i)
    {
        const PipboyObject* presist = ptotalResist->GetElement<PipboyObject>(i);
        Scaleform::GFx::Value scaleformEntry;
        rScaleformTotalResistData.GetMovie()->CreateObject(&scaleformEntry, nullptr, nullptr, 0);
        UpdateSimpleDataEntry<unsigned long, unsigned int>(presist, PipboyPlayerInfoData::TypeKeySC, ScaleformTypeKeySC, scaleformEntry);
        UpdateSimpleDataEntry<double, float>(presist, PipboyPlayerInfoData::ValueKeySC, ScaleformValueKeySC, scaleformEntry);
        rScaleformTotalResistData.PushBack(scaleformEntry);
    }

    Scaleform::GFx::Value scaleformArray;
    Scaleform::GFx::Value scaleformEntry;
    for (unsigned int i = 0; i < pslotResist->GetSize(); ++i)
    {
        const PipboyArray* pslot = pslotResist->GetElement<PipboyArray>(i);
        rScaleformTotalSlotData.GetMovie()->CreateArray(&scaleformArray);
        for (unsigned int j = 0; j < pslot->GetSize(); ++j)
        {
            const PipboyObject* presist = pslot->GetElement<PipboyObject>(j);
            rScaleformTotalSlotData.GetMovie()->CreateObject(&scaleformEntry, nullptr, nullptr, 0);
            UpdateSimpleDataEntry<unsigned long, unsigned int>(presist, PipboyPlayerInfoData::TypeKeySC, ScaleformTypeKeySC, scaleformEntry);
            UpdateSimpleDataEntry<double, float>(presist, PipboyPlayerInfoData::ValueKeySC, ScaleformValueKeySC, scaleformEntry);
            scaleformArray.PushBack(scaleformEntry);
        }
        rScaleformTotalSlotData.PushBack(scaleformArray);
    }
}

// @f4 0x140b9d7d0  game/interface/PipboyObject.h:138
template const PipboyPrimitiveValue<char>* PipboyObject::GetPrimitiveMember<char>(const BSFixedString&) const;

// @f4 0x142a88dd0  bsresource/BSResourceEntryDB.h:534
template class Scaleform::Render::Matrix3x4<float>;

// This file's own copies of functions that the compiler makes from the shared headers

// @f4 0x140b9c0e0  bsmain/BSQueuedResourceCollection.h:216
// @f4 0x140b9c130  bsmain/BSQueuedResourceCollection.h:251
template class BSQueuedResourceCollection<BSResource::EntryDB<BSModelDB::DBTraits>, 2>;

// @f4 0x140b9d580  bsmain/BSQueuedResourceCollection.h:216
// @f4 0x140b9d690  bsmain/BSQueuedResourceCollection.h:251
// @f4 0x140b9d6b0  bsmain/BSQueuedResourceCollection.h:251
template class BSQueuedResourceCollection<BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>, 2>;

// @f4 0x140b9d600  bsmain/BSQueuedResourceCollection.h:216
// @f4 0x140b9d700  bsmain/BSQueuedResourceCollection.h:251
// @f4 0x140b9d750  bsmain/BSQueuedResourceCollection.h:251
template class BSQueuedResourceCollection<BSResource::EntryDB<BShkbHkxDB::DBTraits>, 2>;

// @f4 0x142a88d90  bsmain/bspointerhandlemanager.h:615
// @f4 0x142a88dc0  bsmain/bspointerhandlemanager.h:614
// @f4 0x142bcf590
template class BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >;

// @f4 0x142a88e20  bsresource/bsresourcestreamer.h:162
// @f4 0x142bcf5f0
template struct BSResource::StreamerTraits<BSResource::EntryDB<BSStaticTriShapeDB::DBTraits>::HandleType, 16384>;

// @f4 0x142a88e30  bsresource/bsresourcestreamer.h:162
// @f4 0x142bcf600
template struct BSResource::StreamerTraits<BSResource::EntryDB<BShkbHkxDB::DBTraits>::HandleType, 1024>;

// @f4 0x142a88e40  bsresource/bsresourcestreamer.h:162
// @f4 0x142bcf610
template struct BSResource::StreamerTraits<BSResource::EntryDB<BSModelDB::DBTraits>::HandleType, 4096>;

// Start-up functions of the constants in the shared headers
// @f4 0x142a892d0  bscore/bscoremath.h:47
// @f4 0x142a892f0  bscore/bscoremath.h:44
// @f4 0x142a89310  bsanimation/BSSubGraphDataTypes.h:71
// @f4 0x142a89320  bshavok/bhkconvert.h:58
// @f4 0x142a89340  bspathfinding/MovementDefines.h:247
// @f4 0x142a89360  bspathfinding/MovementDefines.h:205
// @f4 0x142a89380  bspathfinding/MovementDefines.h:208
// @f4 0x142a893a0  bshavok/bhkconvert.h:61
// @f4 0x142a893d0  bshavok/bhkconvert.h:55
