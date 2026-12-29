// BGSProcedureGuardExecState: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BGSTypedItem.h"
#include "shared/IProcedureTreeExecState.h"

class BGSLoadFormBuffer;
class BGSProcessContext;
class BGSSaveFormBuffer;
class CustomActorPackageData;
class IAIWorldLocation;
class PackageTarget;

class BGSProcedureGuardExecState : public BGSTypedItem<BGSProcedureGuardExecState,IProcedureTreeExecState>
{
public:
    virtual ~BGSProcedureGuardExecState();
    void ProcessHigh(BGSProcessContext &) const;
    virtual void SaveGame(BGSSaveFormBuffer *, CustomActorPackageData *);
    virtual void LoadGame(BGSLoadFormBuffer *, CustomActorPackageData *);

    const IAIWorldLocation *pWarnOnlyArea;   // 0x8
    const IAIWorldLocation *pWarnAndAttackArea;   // 0x10
    const IAIWorldLocation *pAttackImmediatelyArea;   // 0x18
    const IAIWorldLocation *pWarnFromLoc;   // 0x20
    PackageTarget *pSuspiciousOf;   // 0x28
};   // 0x30
