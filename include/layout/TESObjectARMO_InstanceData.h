// TESObjectARMO::InstanceData: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct BSTArray_BSTTuple_TESForm;

struct TESObjectARMO_InstanceData
{
    char pad00[0x38];
    BSTArray_BSTTuple_TESForm* pActorValuesA;   // 0x38
    char pad40[0x14];
    unsigned short usRating;   // 0x54
    unsigned short usIndex;   // 0x56
};   // 0x58
}
