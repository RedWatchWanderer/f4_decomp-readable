// WorkbenchMenuBase::ModChoiceData: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

class BGSConstructibleObject;

namespace layout {
struct BSTArray_BSTTuple_TESForm;

struct WorkbenchMenuBase_ModChoiceData
{
    char pad00[0x8];
    const ::BGSConstructibleObject* pRecipe;   // 0x08
    BSTArray_BSTTuple_TESForm* pRequiredItems;   // 0x10
    char pad18[0x20];
};   // 0x38
}
