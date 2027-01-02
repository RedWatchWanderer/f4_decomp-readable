// BGSProcedureTyped.h: BGSProcedureTyped<Base, ParamTypes>, a procedure with a fixed table of parameters; the 37 procedures of packages
// (types/BGSProcedureEat.h, types/BGSProcedureTravel.h ...) derive from it. One definition for all of them.
// src: PC_PDB_2019 (the type records: base, methods and their parameters, the static member; the original file: shared/ai/BGSProcedure.h);
// the bodies are those of the game's kept copies. The names of the template's parameters are names of this project.
#pragma once
#include "f4_common.h"
#include "shared/BGSProcedureParamInfo.h"
#include "types/BGSProcedureBase.h"
#include "types/IPackageDataTypeCheck.h"
#include "BSFixedString.h"

template<class Base, const BGSProcedureParamInfo* ParamTypes> class BGSProcedureTyped : public Base
{
public:
    virtual const BSFixedString& QType() const { return ProcedureTypeName; }
    static const BSFixedString& QTypeS() { return ProcedureTypeName; }
    virtual unsigned int GetNumParamsExpected() const = 0;

private:
    virtual const IPackageDataTypeCheck& QExpectedParamType(unsigned int iparamIndex) const { return *ParamTypes[iparamIndex].pTypeCheck; }
    virtual const char* QExpectedParamName(unsigned int iparamIndex) const { return ParamTypes[iparamIndex].pParamName; }
    virtual const BSFixedString& QExpectedParamTypeName(unsigned int iparamIndex) const { return ParamTypes[iparamIndex].pTypeCheck->GetTypeName(); }
    virtual bool GetParamRequired(unsigned int iparamIndex) const { return ParamTypes[iparamIndex].bRequired; }

protected:
    static BSFixedString ProcedureTypeName;
};

template<class Base, const BGSProcedureParamInfo* ParamTypes> BSFixedString BGSProcedureTyped<Base, ParamTypes>::ProcedureTypeName;
