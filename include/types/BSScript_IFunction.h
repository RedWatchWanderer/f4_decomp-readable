// BSScript::IFunction: class
// src: PC_PDB_2019 (the virtual functions in the order of the table; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"

class BSFixedString;
namespace BSScript { class ErrorLogger; class StackFrame; class TypeInfo; }
namespace BSScript { namespace Internal { class VirtualMachine; }}

namespace BSScript {
class IFunction
{
public:
    // src: PC_PDB_2019
    enum CallResult
    {
        CR_COMPLETED,
        CR_SETUPFORVM,
        CR_INPROGRESS,
        CR_FAILED_RETRY,
        CR_FAILED_ABORT,
    };

    virtual ~IFunction();
    virtual const BSFixedString &GetName() const;
    virtual const BSFixedString &GetObjectTypeName() const;
    virtual const BSFixedString &GetStateName() const;
    virtual void *GetReturnType(void *) const;   // returns BSScript::TypeInfo
    virtual unsigned int GetParamCount() const;
    virtual void GetParam(unsigned int, BSFixedString &, BSScript::TypeInfo &) const;
    virtual unsigned int GetStackFrameSize() const;
    virtual bool GetIsNative() const;
    virtual bool GetIsStatic() const;
    virtual bool GetIsEmpty() const;
    virtual int GetFunctionType() const;
    virtual unsigned int GetUserFlags() const;
    virtual const BSFixedString &GetDocString() const;
    virtual void InsertLocals(BSScript::StackFrame &) const;
    virtual int Call(void *, BSScript::ErrorLogger &, BSScript::Internal::VirtualMachine &, bool) const;   // const BSTSmartPointer<BSScript::Stack,BSTSmartPointerIntrusiveRefCount> &
    virtual const BSFixedString &GetSourceFilename() const;
    virtual bool TranslateIPToLineNumber(unsigned int, unsigned int &) const;
    virtual bool GetVarNameForStackIndex(unsigned int, BSFixedString &) const;
    virtual bool CanBeCalledFromTasklets() const;
    virtual void SetCallableFromTasklets(bool);
};
}   // namespace BSScript
