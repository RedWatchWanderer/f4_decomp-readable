#include "f4_common.h"
#include "AIProcess.h"
#include "Actor.h"
#include "types/BGSIdleCollection.h"
#include "types/PACKAGE_DATA.h"
#include "types/PackageEventAction.h"
#include "types/PackageLocation.h"
#include "types/PackageTarget.h"

class TESCombatStyle;
class TESIdleForm;
class TESPackageData;
class TESQuest;
class TESTopic;
class TESWorldSpace;
struct ConditionItem;


// src: reasoned names from package scheduling and event action types.
struct PackageSchedule
{
    signed char month;
    signed char dayOfWeek;
    signed char dayOfMonth;
    signed char hour;
    int duration;
};


// src: PDB 1.10.155 for the destination fields.
class TESPackage : public TESForm
{
public:
    PACKAGE_DATA PackData;
    TESPackageData* pPackData;
    PackageLocation* pPackLoc;
    PackageTarget* pPackTarget;
    BGSIdleCollection* pIdleCollection;
    PackageSchedule schedule;
    ConditionItem* conditions;
    TESQuest* pOwnerQuest;
    TESCombatStyle* pCombatStyle;
    PackageEventAction onBegin;
    PackageEventAction onEnd;
    PackageEventAction onChange;
    PackageLocation* pPackSecondLoc;
    int ePROCEDURE_TYPE;

    TESWorldSpace* GetLocationWorld(Actor* apActor) throw();  // Q14: No unwind path for the target pointer.  // src: PC_PDB_2019 0x14071a150
};

static_assert(offsetof(TESPackage, pPackLoc) == 0x38, "Package location");
static_assert(offsetof(TESPackage, ePROCEDURE_TYPE) == 0xc0, "Package procedure type");

// src: PC_PDB_2019
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& handle,
                   TESObjectREFR*& result) throw();  // Q14: No unwind path for the target pointer.
TESWorldSpace* TESObjectREFR_GetWorldSpace(TESObjectREFR* reference) throw();  // Q14: No unwind path for the target pointer.
TESPackage* AIProcess_GetRunOncePackage_AIProcess_MiddleHigh(AIProcess* process) throw();  // Q14: No unwind path for the target pointer.
int AIProcess_GetRunOnceProcedureIndex(const AIProcess* process) throw();  // Q14: No unwind path for the target pointer.

// src: reasoned from the lookup by package procedure type and index.
extern const int* const Procedure_Action[];

// src: reasoned from the acquired reference returned by the handle manager.
class ScopedTargetReference
{
public:
    explicit ScopedTargetReference(TESObjectREFR* reference) throw() : reference(reference) {}
    ~ScopedTargetReference() throw()
    {
        if (reference)
            reference->DecRefCount();
    }

private:
    TESObjectREFR* reference;
};

// src: PC_PDB_2019 0x140e29cb0
TESWorldSpace* GetCurrentDestinationWorldSpace(AIProcess* process, Actor* apActor)
{
    TESWorldSpace* pWorld = nullptr;
    TESObjectREFR* sptarget = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(process->hTarget, sptarget);

    TESPackage* ppack = process->CurrentPackage.pPackage;
    TESObjectREFR* target = sptarget;
    const ScopedTargetReference targetReference(target);
    if (!ppack || !apActor)
        return nullptr;

    pWorld = TESObjectREFR_GetWorldSpace(apActor);
    const int procedureType = ppack->ePROCEDURE_TYPE;
    const int procedureIndex = AIProcess_GetRunOncePackage_AIProcess_MiddleHigh(process) ? AIProcess_GetRunOnceProcedureIndex(process) :
                                                       process->CurrentPackage.iCurrentProcedureIndex;
    switch (Procedure_Action[procedureType][procedureIndex])
    {
    case 0:
    case 0x31:
        if (ppack->pPackLoc)
            pWorld = ppack->GetLocationWorld(apActor);
        break;
    case 0x2e:
    {
        // Q14: Keep the package's flag byte through the flag extraction.
        unsigned char useLocation = static_cast<unsigned char>(ppack->PackData.iPackageSpecificFlags);
        useLocation >>= 2;
        useLocation = static_cast<unsigned char>(~useLocation);
        if ((useLocation & 1) && ppack->pPackLoc)
            pWorld = ppack->GetLocationWorld(apActor);
        else if (target)
            pWorld = TESObjectREFR_GetWorldSpace(target);
        else
            pWorld = TESObjectREFR_GetWorldSpace(apActor);
        break;
    }
    case 1:
    case 2:
    case 3:
    case 6:
    case 8:
    case 0xc:
    case 0xd:
    case 0xe:
    case 0x1d:
        if (target)
            pWorld = TESObjectREFR_GetWorldSpace(target);
        else
            pWorld = TESObjectREFR_GetWorldSpace(apActor);
        break;
    case 4:
    case 5:
    case 7:
        if (ppack->pPackLoc)
            pWorld = ppack->GetLocationWorld(apActor);
        else
            pWorld = TESObjectREFR_GetWorldSpace(apActor);
        break;
    case 0x1a:
    case 0x37:
        pWorld = TESObjectREFR_GetWorldSpace(apActor);
        break;
    }
    return pWorld;
}
