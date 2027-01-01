// VATSMenuPrivate::PartInfo: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BSTSmartPointer_VatsEffectTarget.h"
#include "layout/NiPointer_NiAVObject.h"

namespace layout {
struct VATSMenuPrivate_PartInfo
{
    char pad00[0x8];
    NiPointer_NiAVObject spPartObj;   // 0x08
    BSTSmartPointer_VatsEffectTarget spVatsEffectTarget;   // 0x10
    char pad18[0x20];
};   // 0x38
}
