// BGSObjectInstance: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BSTSmartPointer_TBO_InstanceData.h"

class TESForm;

namespace layout {
struct BGSObjectInstance
{
    ::TESForm* pObject;   // 0x00
    BSTSmartPointer_TBO_InstanceData spInstanceData;   // 0x08
};   // 0x10
}
