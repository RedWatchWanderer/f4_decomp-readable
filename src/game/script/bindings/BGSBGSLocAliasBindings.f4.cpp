// Functions of game/script/bindings/BGSBGSLocAliasBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <utility>
#include "MemoryManager.h"
#include "TESForm.h"
#include "BaseFormComponent.h"
#include "IKeywordFormBase.h"
#include <stdint.h>
#include "shared/ScriptNativeFunctionBase.h"
#include "shared/ScriptObjectTypeInfo.h"
#include "shared/ScriptObjectTypePtr.h"
#include "shared/ScriptParameter.h"
#include "shared/ScriptTypeInfo.h"
#include "shared/ScriptVirtualMachine.h"
#include "types/BGSLocation.h"

// @f4 0x1413a9700  game/script/bindings/BGSBGSLocAliasBindings.cpp:60
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

    const char* data;
};


class TESQuest {
public:
    void ForceLocIntoAlias(unsigned int auiAliasID, BGSLocation* apLocation);
};

class BGSLocAlias {
public:
    virtual ~BGSLocAlias();

    void* AliasName;
    TESQuest* pOwningQuest;
    unsigned int uiAliasID;
};


namespace BSScript {

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& arMessage) const = 0;
};

namespace Internal {
template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    CachedErrorMessageImpl(T aMessage) : message(aMessage) {}
    virtual void GetErrorMsg(BSFixedString& arMessage) const;

    T message;
    BSFixedString cachedMessage;
};
}

class IVirtualMachine {
public:
    virtual void Reserved00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Reserved08();
    virtual void Reserved09();
    virtual void Reserved10();
    virtual void Reserved11();
    virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void Reserved22();
    virtual void Reserved23();
    virtual void CreateStruct();
    virtual void Reserved25();
    virtual void Reserved26();
    virtual void BindNativeMethod();
    virtual void Reserved28();
    virtual void Reserved29();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void Reserved37();
    virtual void Reserved38();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void Reserved45();
    virtual void Reserved46();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual void Reserved51();
    virtual void Reserved52();
    virtual void Reserved53();
    virtual void Reserved54();
    virtual void GetSavePatcherInterface();
    virtual void RegisterForLogEvent();
    virtual void UnregisterForLogEvent();
    virtual void RegisterForStatsEvent();
    virtual void UnregisterForStatsEvent();
    virtual void PostCachedErrorToLogger(const ICachedErrorMessage& arMessage, unsigned int auiStackID, int aeSeverity);
};

}

namespace GameScript {
namespace {

// src: PC_PDB_2019 0x1413a9700
void mem_LocationAlias_ForceLocationTo(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BGSLocAlias* apSelf, BGSLocation* arg1) {
    if (arg1) {
        TESQuest* pquest = apSelf->pOwningQuest;
        if (pquest) {
            pquest->ForceLocIntoAlias(apSelf->uiAliasID, arg1);
        }
    } else {
        apVM->PostCachedErrorToLogger(BSScript::Internal::CachedErrorMessageImpl<const char*>("Cannot force the alias's location to a None location"), auiStackID, 2);
    }
}

}

void (*const GameScript_mem_LocationAlias_ForceLocationTo_ref)(BSScript::IVirtualMachine*, unsigned int, BGSLocAlias*, BGSLocation*) = &mem_LocationAlias_ForceLocationTo;

}

// @f4 0x1413a9e50  bsscript/bsscriptnativefunctionimpl.inl:56
// Thread-local state word saved, set to 0x12 while the parameter types are filled in, and restored.
extern __declspec(thread) int etMemContextS;

struct ScriptStateScope
{
	int m_savedState;

	ScriptStateScope()
	{
		m_savedState = etMemContextS;
		etMemContextS = 0x12;
	}
	void Restore() { etMemContextS = m_savedState; }
};

ScriptTypeInfo BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(void* a_objectType, bool a_isArray);

extern const void* BSScript_NativeFunction1_BGSLocAlias_void_BGSLocation_vftable;

static ScriptTypeInfo RawParameterType(int a_rawType, bool a_isArray)
{
	return a_isArray ? ScriptTypeInfo(a_rawType + 10) : ScriptTypeInfo(a_rawType);
}

static ScriptTypeInfo ObjectParameterType(ScriptVirtualMachine* a_vm, unsigned int a_formType)
{
	ScriptObjectTypePtr objectType;
	return a_vm->GetScriptObjectType(a_formType, objectType) ? BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&objectType, false) : ScriptTypeInfo(1);
}

// A native function of one parameter of BGSLocAlias returning nothing (BGSLocation*).
struct ScriptNativeFunction1 : ScriptNativeFunctionBase
{
	void* pStub;

	ScriptNativeFunction1* BSScript_NativeFunction1_BGSLocAlias_void_BGSLocation_ctor(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine** a_vm);
};

ScriptNativeFunction1* ScriptNativeFunction1::BSScript_NativeFunction1_BGSLocAlias_void_BGSLocation_ctor(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine** a_vm)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(a_name, a_objectName, false, 1);
	pStub = a_callback;
	m_vtable = &BSScript_NativeFunction1_BGSLocAlias_void_BGSLocation_vftable;
	ScriptStateScope stateScope;
	m_returnType = RawParameterType(0, false);
	m_parameters[0].m_type = ObjectParameterType(*a_vm, 0x6b);
	stateScope.Restore();
	return this;
}

// @f4 0x1413aa0a0  bsscript/bsscriptnativefunctionimpl.inl:83
namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_BGSLocAlias_BGSLocation {
// The object the native function is bound to.
struct Self;
// The object the native function returns.
struct Return;
// The virtual machine as the native stubs see it; only passed on here.
struct IVirtualMachine;
struct VirtualMachine;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// A script variable's type word.
struct TypeInfo
{
	uint64_t uData;  // 00
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct BSScript_Variable
{
	~BSScript_Variable() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Takes over the other variable's contents by exchanging them with its own.
	BSScript_Variable& operator=(BSScript_Variable&& arOther)
	{
		std::swap(arOther.VarType, VarType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo VarType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
void* BSScript_TypeTraits_BGSLocAlias_ExtractFromVariable(const void* apVariable, void* apVM);

// Wraps a native object pointer in a script variable bound through the virtual machine.
void* BSScript_Internal_CreateVarFromValue_BGSLocation_BGSBGSLocAliasBindings(void* apResult, void* apValue, void* apVM);

// Resolves the bound object, calls the native stub on it and stores the result in arRetValue.
// Returns false when the object cannot be resolved.
bool BSScript_NativeFunction0_StubHandler_CallStub_BGSLocAlias_BGSLocation(BSScript_Variable& arSelf,
	Return* (*apStub)(IVirtualMachine*, unsigned int, Self*), VirtualMachine* apVM,
	unsigned int auiStackID, BSScript_Variable& arRetValue)
{
	Self* self = static_cast<Self*>(BSScript_TypeTraits_BGSLocAlias_ExtractFromVariable(&arSelf, apVM));
	bool bSuccess = false;
	if (self) {
		bSuccess = true;
		BSScript_Variable kResult;
		BSScript_Internal_CreateVarFromValue_BGSLocation_BGSBGSLocAliasBindings(&kResult, apStub(reinterpret_cast<IVirtualMachine*>(apVM), auiStackID, self), apVM);
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_BGSLocAlias_BGSLocation
