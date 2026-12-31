#pragma once
#include "f4_common.h"

class BGSPackageDataList;
class BGSPackageFlagOverrides;
class BGSProcessContext;
class BSFixedString;
class IProcedureTreeExecState;
class IProcedureTreeVisitor;
class TESFile;
class TESForm;
// src: symbol map (IProcedureTreeItem)
class IProcedureTreeItem
{
public:
    virtual ~IProcedureTreeItem();
    virtual void Copy(const IProcedureTreeItem *, TESForm *);
    virtual void InitItem(TESForm *);
    virtual void Load(TESFile *);
    virtual void Process(BGSProcessContext &) const;
    virtual void SetParameterListToPointerMode(const BGSPackageDataList &, bool);
    virtual const BSFixedString &QType() const;
    virtual IProcedureTreeExecState *CreateExecState() const;
    virtual bool GetSuccessCompletesPackage() const;
    virtual bool GetCombatProcedure() const;
    virtual bool Validate(BGSProcessContext &) const;
    virtual bool GetCanSucceed() const;
    virtual bool GetAllowPreferredSpeed() const;
    virtual void ReceiveVisitor(IProcedureTreeVisitor &) const;
    virtual const BGSPackageFlagOverrides *GetFlagOverrides() const;
    virtual void SetFlagOverrides(BGSPackageFlagOverrides *);
    virtual bool CanHaveFlagOverrides() const;
    virtual bool ValidateExecState(const IProcedureTreeExecState &) const;
};
