// BSScript::IFunction: class
// src: PDB 1.10.155 type record (bases, members, virtual functions, member functions). Declarations only.
#pragma once
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"

template<class T0, template<class> class T1> class BSTSmartPointer;
template<class T0> struct BSTSmartPointerIntrusiveRefCount;
class BSFixedString;
namespace BSScript { class ErrorLogger; class Stack; class StackFrame; class TypeInfo; }
namespace BSScript { namespace Internal { class VirtualMachine; }}

namespace BSScript {
class IFunction : public BSIntrusiveRefCounted
{
public:
    enum CallResult
    {
        CR_COMPLETED = 0,
        CR_SETUPFORVM = 1,
        CR_INPROGRESS = 2,
        CR_FAILED_RETRY = 3,
        CR_FAILED_ABORT = 4,
    };
    enum FunctionType
    {
        FT_NORMAL = 0,
        FT_PROPERTY_GETTER = 1,
        FT_PROPERTY_SETTER = 2,
        FT_COUNT = 3,
    };
    // virtual functions of this class in vftable order
    virtual ~IFunction();
    virtual const BSFixedString & GetName() const = 0;
    virtual const BSFixedString & GetObjectTypeName() const = 0;
    virtual const BSFixedString & GetStateName() const = 0;
    virtual BSScript::TypeInfo GetReturnType() const = 0;
    virtual unsigned int GetParamCount() const = 0;
    virtual void GetParam(unsigned int, BSFixedString &, BSScript::TypeInfo &) const = 0;
    virtual unsigned int GetStackFrameSize() const = 0;
    virtual bool GetIsNative() const = 0;
    virtual bool GetIsStatic() const = 0;
    virtual bool GetIsEmpty() const = 0;
    virtual BSScript::IFunction::FunctionType GetFunctionType() const = 0;
    virtual unsigned int GetUserFlags() const = 0;
    virtual const BSFixedString & GetDocString() const = 0;
    virtual void InsertLocals(BSScript::StackFrame &) const = 0;
    virtual BSScript::IFunction::CallResult Call(const BSTSmartPointer<BSScript::Stack,BSTSmartPointerIntrusiveRefCount> &, BSScript::ErrorLogger &, BSScript::Internal::VirtualMachine &, bool) const = 0;
    virtual const BSFixedString & GetSourceFilename() const = 0;
    virtual bool TranslateIPToLineNumber(unsigned int, unsigned int &) const = 0;
    virtual bool GetVarNameForStackIndex(unsigned int, BSFixedString &) const = 0;
    virtual bool CanBeCalledFromTasklets() const = 0;
    virtual void SetCallableFromTasklets(bool) = 0;
};   // size 0x10
}

static_assert(sizeof(BSScript::IFunction) == 0x10, "sizeof(BSScript::IFunction)");
