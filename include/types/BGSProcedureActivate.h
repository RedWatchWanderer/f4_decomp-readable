// BGSProcedureActivate: class
// src: PC_PDB_2019 (the virtual functions in the order of the table; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"

class BGSListForm;
class BGSPackageDataList;
class BGSPackageFlagOverrides;
class BGSProcessContext;
class BGSVisitProceduresInitActorLocation;
class BSFixedString;
class IPackageDataTypeCheck;
class IProcedure;
class IProcedureTreeExecState;
class TESFile;
class TESForm;

class BGSProcedureActivate
{
public:
    BGSProcedureActivate();
    virtual ~BGSProcedureActivate();
    virtual void Copy(IProcedure *);
    virtual bool Compare(IProcedure *);
    virtual void Save();
    virtual void Load(TESFile *);
    virtual void InitItem(TESForm *);
    virtual bool Validate(BGSProcessContext &) const;
    virtual bool ValidateExecState(const IProcedureTreeExecState &) const;
    virtual IProcedureTreeExecState *CreateExecState() const;
    virtual void InitExecState(BGSProcessContext &) const;
    virtual void InitActorLocation(BGSProcessContext &, BGSVisitProceduresInitActorLocation &) const;
    virtual void InitActorAnimPose(BGSProcessContext &) const;
    virtual void Process(BGSProcessContext &) const;
    virtual void *GetFollowTarget(void *, BGSProcessContext &) const;   // returns BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >
    virtual void *GetEscortTargets(BGSProcessContext &) const;   // returns const BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator> *
    virtual bool CheckGuardWarnTargets(BGSProcessContext &, BGSListForm &) const;
    virtual bool GetWarningToLeave(BGSProcessContext &) const;
    virtual unsigned int GetNumParamsExpected() const;
    virtual const IPackageDataTypeCheck &QExpectedParamType(unsigned int) const;
    virtual const char *QExpectedParamName(unsigned int) const;
    virtual bool GetParamRequired(unsigned int) const;
    virtual bool GetCanSucceed() const;
    virtual bool GetSuccessCompletesPackage() const;
    virtual bool GetContinueWhenDone() const;
    virtual bool GetSandbox() const;
    virtual bool GetCombatProcedure() const;
    virtual bool IsForceGreet() const;
    virtual bool GetAllowPreferredSpeed() const;
    virtual const BGSPackageFlagOverrides *GetFlagOverrides() const;
    virtual void SetFlagOverrides(BGSPackageFlagOverrides *);
    virtual void SetParameterListToPointerMode(const BGSPackageDataList &, bool);
    virtual const BSFixedString &QType() const;
    virtual bool GetMentalOnly() const;
    virtual bool CanHaveFlagOverrides() const;
    virtual void SetSuccessCompletesPackage(bool);
    virtual const BSFixedString &QExpectedParamTypeName(unsigned int) const;
};
