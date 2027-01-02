// BGSProcedureBase: what all procedures of packages share: their parameters and the flags that they change
// src: PC_PDB_2019 (the complete type records: bases, members, methods). The constructor is inline, as in the original; a source that
// calls it defines BSTARRAY_SPECIAL_MEMBERS, which gives the array its own constructor.
#pragma once
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "shared/IProcedure.h"

class IAIWorldLocation;
class IPackageData;
class IPackageDataAIWorldLocationHandle;

class BGSProcedureBase : public IProcedure
{
public:
    // The parameters: pointers to the data of the package, or their numbers in it.
    class ParameterArray
    {
    public:
        union Parameter
        {
            unsigned char ucUID;
            IPackageData* pPointer;
        };

        ParameterArray() : bPointerMode(false) {}
        void Copy(const ParameterArray&);
        bool Compare(const ParameterArray&) const;
        unsigned int QNumParams() const;
        IPackageData* GetParam(unsigned int, BGSPackageDataList&) const;
        const IPackageData* GetParam(unsigned int, const BGSPackageDataList&) const;
        void Load(TESFile*, unsigned int);
        void SetPointerMode(const BGSPackageDataList&);
        void SetIndexMode(const BGSPackageDataList&);
        void PresizeAndNull(unsigned int);
        void SetParam(unsigned int, IPackageData*);
        void SetParamByUID(unsigned int, unsigned char);

        BSTArray<Parameter, BSTArrayHeapAllocator> ParametersA;   // 0x0
        bool bPointerMode;                                        // 0x18
    };   // 0x20

    BGSProcedureBase() : uiFlags(0), pFlagOverrides(nullptr) {}
    virtual ~BGSProcedureBase();
    virtual void Load(TESFile*);
    virtual void InitItem(TESForm*);
    virtual void SetParameterListToPointerMode(const BGSPackageDataList&, bool);
    virtual bool Validate(BGSProcessContext&) const;
    virtual bool ValidateExecState(const IProcedureTreeExecState&) const;
    virtual IProcedureTreeExecState* CreateExecState() const;
    virtual void InitExecState(BGSProcessContext&) const;
    virtual void InitActorLocation(BGSProcessContext&, BGSVisitProceduresInitActorLocation&) const;
    virtual void InitActorAnimPose(BGSProcessContext&) const;
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> GetFollowTarget(BGSProcessContext&) const;
    virtual const BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>* GetEscortTargets(BGSProcessContext&) const;
    virtual bool CheckGuardWarnTargets(BGSProcessContext&, BGSListForm&) const;
    virtual bool GetWarningToLeave(BGSProcessContext&) const;
    virtual void Process(BGSProcessContext&) const = 0;
    virtual bool GetCanSucceed() const;
    virtual bool GetSuccessCompletesPackage() const;
    virtual bool GetMentalOnly() const;
    virtual bool GetContinueWhenDone() const;
    virtual bool GetSandbox() const;
    virtual bool GetCombatProcedure() const;
    virtual bool IsForceGreet() const;
    virtual bool GetAllowPreferredSpeed() const;
    IPackageDataAIWorldLocationHandle* AllocateLocation(BGSProcessContext&, unsigned int, const IAIWorldLocation*&) const;
    virtual const BGSPackageFlagOverrides* GetFlagOverrides() const;
    virtual bool CanHaveFlagOverrides() const;
    virtual void SetFlagOverrides(BGSPackageFlagOverrides*);
    virtual void SetSuccessCompletesPackage(bool);
    ParameterArray& QParameters();
    unsigned int QNumParamsProvided() const;
    static bool MountOrDismountHorse(BGSProcessContext&, bool);

    ParameterArray Parameters;                 // 0x8
    unsigned int uiFlags;                      // 0x28
    BGSPackageFlagOverrides* pFlagOverrides;   // 0x30
};   // 0x38
