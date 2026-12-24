// Functions of shared/ai/PackageDataDialogue in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x140722930
namespace ns_TESDialoguePackageData_Compare {
class TESTopic;

class PackageLocation
{
public:
    bool Compare(PackageLocation* apOther);
};

class TESPackageData
{
public:
    virtual ~TESPackageData();
    virtual void Unk_01();
    virtual bool Compare(TESPackageData* apCompare);
};

class TESDialoguePackageData : public TESPackageData
{
public:
    enum PDIAL_TRIGGER_TYPE
    {
        PDIAL_TRIGGER_DEFAULT = 0
    };

    virtual bool Compare(TESPackageData* apCompare);

    float fFov;                         // 08
    TESTopic* ptopic;                   // 10
    PackageLocation* pTargetLocation;   // 18
    bool bNOHeadtracking;               // 20
    bool bDoNotControlTarget;           // 21
    bool bSpeakerMoveTalk;              // 22
    float fDistanceStartTalking;        // 24
    bool bSayTo;                        // 28
    PDIAL_TRIGGER_TYPE eTriggerType;    // 2C
};

// src: PC_PDB_2019 0x140722930
bool TESDialoguePackageData::Compare(TESPackageData* apCompare)
{
    TESDialoguePackageData* pOther = dynamic_cast<TESDialoguePackageData*>(apCompare);
    if (!pOther)
        return true;
    if (fFov != pOther->fFov)
        return true;
    if (fDistanceStartTalking != pOther->fDistanceStartTalking)
        return true;
    if (bNOHeadtracking != pOther->bNOHeadtracking)
        return true;
    if (ptopic != pOther->ptopic)
        return true;
    if (pTargetLocation)
    {
        if (pTargetLocation->Compare(pOther->pTargetLocation))
            return true;
    }
    else if (pOther->pTargetLocation)
    {
        return true;
    }
    if (bDoNotControlTarget != pOther->bDoNotControlTarget)
        return true;
    if (bSayTo != pOther->bSayTo)
        return true;
    if (eTriggerType != pOther->eTriggerType)
        return true;
    return false;
}
}   // namespace ns_TESDialoguePackageData_Compare
