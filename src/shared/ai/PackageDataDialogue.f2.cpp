// Functions of shared/ai/PackageDataDialogue in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "shared/TESPackageData.h"
#include "types/TESTopic.h"
#include "types/PackageLocation.h"
#include "types/TESDialoguePackageData.h"

// @f4 0x140722930  shared/ai/PackageDataDialogue.cpp:102




// src: PC_PDB_2019 0x140722930
bool TESDialoguePackageData::Compare(TESPackageData* apCompare)
{
    TESDialoguePackageData* pcomp = dynamic_cast<TESDialoguePackageData*>(apCompare);
    if (!pcomp)
        return true;
    if (fFov != pcomp->fFov)
        return true;
    if (fDistanceStartTalking != pcomp->fDistanceStartTalking)
        return true;
    if (bNOHeadtracking != pcomp->bNOHeadtracking)
        return true;
    if (ptopic != pcomp->ptopic)
        return true;
    if (pTargetLocation)
    {
        if (pTargetLocation->Compare(pcomp->pTargetLocation))
            return true;
    }
    else if (pcomp->pTargetLocation)
    {
        return true;
    }
    if (bDoNotControlTarget != pcomp->bDoNotControlTarget)
        return true;
    if (bSayTo != pcomp->bSayTo)
        return true;
    if (eTriggerType != pcomp->eTriggerType)
        return true;
    return false;
}
