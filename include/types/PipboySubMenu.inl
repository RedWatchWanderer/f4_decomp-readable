// PipboySubMenu.inl: the member templates of PipboySubMenu (src: PDB 1.10.155; the bodies are equal to the game's copies, 0x140b9d860,
// 0x140b9d8f0, 0x140b9d980). #define SCALEFORM_GFX_VALUE_SPECIAL_MEMBERS before the first #include.
#pragma once
#include "Scaleform_GFx_Value.h"
#include "types/BSFixedStringCS.h"
#include "types/PipboyObject.h"
#include "types/PipboySubMenu.h"

// Copies a number or a truth value from the Pip-Boy's data to a member of an object in the movie
template <class ScaleformType, class PipboyType>
void PipboySubMenu::UpdateSimpleDataEntry(const PipboyObject* apDataSource, const BSFixedString& aKeyToUse, const BSFixedStringCS& aScaleformKeyToUse, Scaleform::GFx::Value& rValueToModify)
{
    const PipboyPrimitiveValue<PipboyType>* pmember = apDataSource->GetPrimitiveMember<PipboyType>(aKeyToUse);
    rValueToModify.SetMember(aScaleformKeyToUse.QString(), Scaleform::GFx::Value(static_cast<ScaleformType>(*pmember)));
}
