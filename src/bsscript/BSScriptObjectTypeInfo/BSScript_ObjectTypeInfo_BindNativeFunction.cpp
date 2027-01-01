#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "BSFixedString.h"
#include "BSScript_ErrorLogger.h"
#include "BSScript_ICachedErrorMessage.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"

extern int FormatTextBuffer(char*, size_t, const char*, ...);

extern BSFixedString sEmptyStateNameC_BSScriptObjectTypeInfo; // the empty state name

extern __declspec(thread) unsigned etMemContextS;
struct MemoryContextScope
{
    unsigned previous;
    MemoryContextScope(unsigned current) : previous(etMemContextS) { etMemContextS = current; }
    ~MemoryContextScope() { etMemContextS = previous; }
};

namespace BSScript
{

// The four unused slots precede the native and static queries.
class IFunction : public BSIntrusiveRefCounted
{
  public:
    virtual ~IFunction();
    virtual const BSFixedString& GetName() const = 0;
    virtual const BSFixedString& GetObjectName() const = 0;
    virtual const BSFixedString& GetStateName() const = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual bool IsNative() const = 0;
    virtual bool GetIsStatic() const = 0;
};
struct IFunctionPtr
{
    IFunction* pPtr;
    explicit IFunctionPtr(IFunction* function) : pPtr(function)
    {
        if (function)
            _InterlockedIncrement(reinterpret_cast<long*>(&function->uiRefCount));
    }
};

namespace Internal
{
template <> class CachedErrorMessageImpl<char*> : public ICachedErrorMessage
{
    char* Message;
    BSFixedString sCachedValue;

  public:
    explicit CachedErrorMessageImpl(char* text) : Message(text) {}
    virtual void GetErrorMsg(BSFixedString&) const;
};
} // namespace Internal

// A linked-list node of the unlinked native function table: next at 0, the function at 8, allocated 16 bytes
// at a time.
struct FunctionNode
{
    FunctionNode* pNext;
    IFunctionPtr spFunction;
    FunctionNode(FunctionNode* apNext, IFunction* apFunction) : pNext(apNext), spFunction(apFunction) {}
    static void* operator new(size_t auiSize)
    {
        return MemoryManager::Instance().Allocate(auiSize, 0, false);
    }
};

class IComplexType : public BSIntrusiveRefCounted
{
  public:
    virtual ~IComplexType();
};
struct PropertyGroupArray : BSTArrayHeapAllocator, BSTArrayBase
{
};
class ObjectTypeInfo : public IComplexType
{
  public:
    struct NamedStateInfo
    {
        BSFixedString name;
        unsigned int uiMemberFunctionCount : 9,
            uiMemberFunctionOffset : 23; // offset and count of the state's function array
    };

    BSFixedString sName;
    // The parent handle occupies one pointer between the two string fields.
    ObjectTypeInfo* pParentTypeInfo;
    BSFixedString sDocString;
    PropertyGroupArray kPropertyGroups;
    unsigned int eLinkedValid : 2;
    unsigned int bConst : 1;
    unsigned int uiUserFlagCount : 5;
    unsigned int uiVariableCount : 10;
    unsigned int uiVariableUserFlagCount : 6;
    unsigned int uiInitialValueCount : 10;
    unsigned int uiPropertyCount : 10;
    unsigned int uiStaticFunctionCount : 9;
    unsigned int uiEmptyStateMemberFunctionCount : 11;
    unsigned int uiNamedStateCount : 7;
    unsigned int uiInitialState : 7;
    // While unlinked, the data pointer heads the list of pending functions.
    FunctionNode* pData; // 0x50 (the unlinked native functions)

  private:
    bool BindNativeFunction(IFunction* apFunction, ErrorLogger& arErrorLogger);
};
} // namespace BSScript

// Callees by address (private methods and file-local functions).
extern void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(BSScript::ErrorLogger* self, const BSScript::ICachedErrorMessage& aErrorFunctor,
                          BSScript::ErrorLogger::Severity aeSeverity); // ErrorLogger::PostCachedError
extern BSScript::IFunctionPtr* BSScript_ObjectTypeInfo_FindLinkedStaticFunction(BSScript::ObjectTypeInfo* self,
                                             const char* aspName); // FindLinkedStaticFunction
extern BSScript::IFunctionPtr* BSScript_ObjectTypeInfo_FindLinkedEmptyStateMemberFunction_BSScriptObjectTypeInfo(BSScript::ObjectTypeInfo* self,
                                             const char* aspName); // FindLinkedEmptyStateMemberFunction
extern const BSScript::ObjectTypeInfo::NamedStateInfo* BSScript_ObjectTypeInfo_FindLinkedState(BSScript::ObjectTypeInfo* self,
                                                                     const char* aspName); // FindLinkedState
extern const BSScript::IFunctionPtr* BSScript_ObjectTypeInfo_BinarySearch_BSTSmartPointer(
    BSScript::ObjectTypeInfo* self, const BSScript::IFunctionPtr* apBase, unsigned int auiCount,
    const char* asName); // BinarySearch<BSTSmartPointer<IFunction>>
extern bool BSScript_SignaturesMatch(BSScript::IFunction* apFunction1,
                          BSScript::IFunction* apFunction2); // SignaturesMatch
// The assignment code is shared with the object type pointer. This call passes the function slot and
// function.
extern const BSScript::IFunctionPtr& BSTSmartPointer_operator_assign_BSScript_IFunction_BSScriptObjectTypeInfo(BSScript::IFunctionPtr* self, BSScript::IFunction* apRhs);

static __forceinline void PostMessage(BSScript::ErrorLogger& logger, char* buffer,
                                      BSScript::ErrorLogger::Severity severity)
{
    BSScript::Internal::CachedErrorMessageImpl<char*> message(buffer);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(&logger, message, severity);
}
namespace BSScript
{
// src: PC_PDB_2019 0x1426f6ab0
bool ObjectTypeInfo::BindNativeFunction(IFunction* apFunction, ErrorLogger& arErrorLogger)
{
    bool bsuccess = true;
    char serrorText[0x400];
    if (!apFunction)
    {
        FormatTextBuffer(serrorText, sizeof(serrorText), "error: Cannot bind a nullptr function to type %s.",
                         sName.QString());
        PostMessage(arErrorLogger, serrorText, ErrorLogger::ERR_ERROR);
        bsuccess = false;
    }
    else
    {
        MemoryContextScope kScope(0x15);
        const BSFixedString& sobjName = apFunction->GetObjectName();
        const BSFixedString& sstateName = apFunction->GetStateName();
        const BSFixedString& sfuncName = apFunction->GetName();
        bool bisEmptyState = sstateName.pData == sEmptyStateNameC_BSScriptObjectTypeInfo.pData;
        bool bStatic = apFunction->GetIsStatic();
        if (!(sobjName.pData == sName.pData))
        {
            FormatTextBuffer(serrorText, sizeof(serrorText),
                             "error: Attempting to bind function %s of type %s to mismatched type %s. "
                             "Function will not be bound.",
                             sfuncName.QString(), sobjName.QString(), sName.QString());
            PostMessage(arErrorLogger, serrorText, ErrorLogger::ERR_ERROR);
            bsuccess = false;
        }
        else if (!apFunction->IsNative())
        {
            FormatTextBuffer(
                serrorText, sizeof(serrorText),
                "error: Attempting to bind a non-native function %s to type %s. Function will not be bound.",
                sfuncName.QString(), sName.QString());
            PostMessage(arErrorLogger, serrorText, ErrorLogger::ERR_ERROR);
            bsuccess = false;
        }
        if (eLinkedValid >= 2 && eLinkedValid <= 3)
        {
            if (bStatic)
            {
                IFunctionPtr* pFound = BSScript_ObjectTypeInfo_FindLinkedStaticFunction(this, sfuncName.QString());
                if (bsuccess)
                {
                    if (!pFound)
                    {
                        FormatTextBuffer(serrorText, sizeof(serrorText),
                                         "error: Native static function %s could find no matching static "
                                         "function on linked type %s. Function will not be bound.",
                                         sfuncName.QString(), sName.QString());
                        PostMessage(arErrorLogger, serrorText, ErrorLogger::ERR_ERROR);
                        bsuccess = false;
                    }
                    else if (!BSScript_SignaturesMatch(apFunction, pFound->pPtr))
                    {
                        FormatTextBuffer(serrorText, sizeof(serrorText),
                                         "error: Native static function %s does not match existing signature "
                                         "on linked type %s. Function will not be bound.",
                                         sfuncName.QString(), sName.QString());
                        PostMessage(arErrorLogger, serrorText, ErrorLogger::ERR_ERROR);
                        bsuccess = false;
                    }
                    else
                    {
                        BSTSmartPointer_operator_assign_BSScript_IFunction_BSScriptObjectTypeInfo(pFound, apFunction);
                    }
                }
            }
            else if (bisEmptyState)
            {
                IFunctionPtr* pFound = BSScript_ObjectTypeInfo_FindLinkedEmptyStateMemberFunction_BSScriptObjectTypeInfo(this, sfuncName.QString());
                if (bsuccess)
                {
                    if (!pFound)
                    {
                        FormatTextBuffer(serrorText, sizeof(serrorText),
                                         "error: Native function %s in empty state could find no matching "
                                         "function on linked type %s. Function will not be bound.",
                                         sfuncName.QString(), sName.QString());
                        PostMessage(arErrorLogger, serrorText, ErrorLogger::ERR_ERROR);
                        bsuccess = false;
                    }
                    else if (!BSScript_SignaturesMatch(apFunction, pFound->pPtr))
                    {
                        FormatTextBuffer(serrorText, sizeof(serrorText),
                                         "error: Native function %s in empty state does not match existing "
                                         "signature on linked type %s. Function will not be bound.",
                                         sfuncName.QString(), sName.QString());
                        PostMessage(arErrorLogger, serrorText, ErrorLogger::ERR_ERROR);
                        bsuccess = false;
                    }
                    else
                    {
                        BSTSmartPointer_operator_assign_BSScript_IFunction_BSScriptObjectTypeInfo(pFound, apFunction);
                    }
                }
            }
            else
            {
                const NamedStateInfo* pstate = BSScript_ObjectTypeInfo_FindLinkedState(this, sstateName.QString());
                if (pstate)
                {
                    const char* name = sfuncName.QString();
                    const IFunctionPtr* base = reinterpret_cast<const IFunctionPtr*>(
                        reinterpret_cast<const char*>(pstate) + pstate->uiMemberFunctionOffset);
                    unsigned count = pstate->uiMemberFunctionCount;
                    const IFunctionPtr* pFound = BSScript_ObjectTypeInfo_BinarySearch_BSTSmartPointer(this, base, count, name);
                    if (bsuccess)
                    {
                        if (!pFound)
                        {
                            FormatTextBuffer(serrorText, sizeof(serrorText),
                                             "error: Native function %s in state %s could find no matching "
                                             "function in linked type %s. Function will not be bound.",
                                             sfuncName.QString(), sstateName.QString(), sName.QString());
                            PostMessage(arErrorLogger, serrorText, ErrorLogger::ERR_ERROR);
                            bsuccess = false;
                        }
                        else if (!BSScript_SignaturesMatch(apFunction, pFound->pPtr))
                        {
                            FormatTextBuffer(serrorText, sizeof(serrorText),
                                             "error: Native function %s in state %s does not match existing "
                                             "signature on linked type %s. Function will not be bound.",
                                             sfuncName.QString(), sstateName.QString(), sName.QString());
                            PostMessage(arErrorLogger, serrorText, ErrorLogger::ERR_ERROR);
                            bsuccess = false;
                        }
                        else
                        {
                            BSTSmartPointer_operator_assign_BSScript_IFunction_BSScriptObjectTypeInfo(const_cast<IFunctionPtr*>(pFound), apFunction);
                        }
                    }
                }
                else if (bsuccess)
                {
                    FormatTextBuffer(serrorText, sizeof(serrorText),
                                     "error: Native function %s could find no state %s on linked type %s. "
                                     "Function will not be bound.",
                                     sfuncName.QString(), sstateName.QString(), sName.QString());
                    PostMessage(arErrorLogger, serrorText, ErrorLogger::ERR_ERROR);
                    bsuccess = false;
                }
            }
        }
        else if (eLinkedValid == 0)
        {
            bool bFound = false;
            for (FunctionNode* pfunc = pData; pfunc && bsuccess && !bFound; pfunc = pfunc->pNext)
            {
                if (pfunc->spFunction.pPtr->GetName().pData != sfuncName.pData)
                    continue;
                IFunction* existing = pfunc->spFunction.pPtr;
                bool isStatic = apFunction->GetIsStatic();
                if (existing->GetIsStatic() == isStatic &&
                    (apFunction->GetIsStatic() ||
                     pfunc->spFunction.pPtr->GetStateName().pData == sstateName.pData))
                {
                    if (BSScript_SignaturesMatch(pfunc->spFunction.pPtr, apFunction))
                    {
                        char swarningText[0x400];
                        FormatTextBuffer(swarningText, sizeof(swarningText),
                                         "warning: Replacing native function %s on unlinked object %s.",
                                         sfuncName.QString(), sName.QString());
                        PostMessage(arErrorLogger, swarningText, ErrorLogger::ERR_WARNING);
                    }
                    else
                    {
                        char swarningText[0x400];
                        FormatTextBuffer(swarningText, sizeof(swarningText),
                                         "warning: Replacing native function %s on unlinked object %s, and "
                                         "the signature is changing.",
                                         sfuncName.QString(), sName.QString());
                        PostMessage(arErrorLogger, swarningText, ErrorLogger::ERR_WARNING);
                    }
                    BSTSmartPointer_operator_assign_BSScript_IFunction_BSScriptObjectTypeInfo(&pfunc->spFunction, apFunction);
                    bFound = true;
                }
            }
            if (bsuccess && !bFound)
                pData = new FunctionNode(pData, apFunction);
        }
        else
        {
            bsuccess = false;
        }
    }
    return bsuccess;
}
} // namespace BSScript
