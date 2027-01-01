// ConditionCheckParams: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

class Actor;
class BGSPackageDataList;
class BGSStoryEvent;
class TESForm;
class TESObjectREFR;
class TESQuest;

namespace layout {
struct Template_Item;

struct ConditionCheckParams
{
    ::TESObjectREFR* pActionRef;   // 0x00
    ::TESObjectREFR* pTargetRef;   // 0x08
    const ::TESQuest* pScopeQuest;   // 0x10
    const ::BGSStoryEvent* pScopeEvent;   // 0x18
    ::Actor* pScopeActor;   // 0x20
    const ::BGSPackageDataList* pRunningPackageData;   // 0x28
    Template_Item* pObjectTemplateItem;   // 0x30
    const ::TESForm* pExtraForms[5];   // 0x38
    unsigned int uiExtraFormCount;   // 0x60
    bool bOutDispFailure;   // 0x64
    char pad65[0x3];
};   // 0x68
}
