// Functions of game/script/bindings/BGSBGSLocAliasBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <utility>
#include "MemoryManager.h"
#include "TESForm.h"
#include "BaseFormComponent.h"
#include "IKeywordFormBase.h"
#include <stdint.h>

// @f4 0x1413a9700
namespace ns_GameScript_mem_LocationAlias_ForceLocationTo {
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

    const char* data;
};

class BGSLocation;

class TESQuest {
public:
    void ForceLocIntoAlias(unsigned int auiAliasID, BGSLocation* apLocation);
};

class BGSLocAlias {
public:
    virtual ~BGSLocAlias();

    void* aliasName;
    TESQuest* pOwningQuest;
    unsigned int uiAliasID;
};

extern const char str_Cannot_force_the_alias_s_location_to_a_N[]; // error text for a missing location argument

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
    virtual void Reserved01();
    virtual void Reserved02();
    virtual void Reserved03();
    virtual void Reserved04();
    virtual void Reserved05();
    virtual void Reserved06();
    virtual void Reserved07();
    virtual void Reserved08();
    virtual void Reserved09();
    virtual void Reserved10();
    virtual void Reserved11();
    virtual void Reserved12();
    virtual void Reserved13();
    virtual void Reserved14();
    virtual void Reserved15();
    virtual void Reserved16();
    virtual void Reserved17();
    virtual void Reserved18();
    virtual void Reserved19();
    virtual void Reserved20();
    virtual void Reserved21();
    virtual void Reserved22();
    virtual void Reserved23();
    virtual void Reserved24();
    virtual void Reserved25();
    virtual void Reserved26();
    virtual void Reserved27();
    virtual void Reserved28();
    virtual void Reserved29();
    virtual void Reserved30();
    virtual void Reserved31();
    virtual void Reserved32();
    virtual void Reserved33();
    virtual void Reserved34();
    virtual void Reserved35();
    virtual void Reserved36();
    virtual void Reserved37();
    virtual void Reserved38();
    virtual void Reserved39();
    virtual void Reserved40();
    virtual void Reserved41();
    virtual void Reserved42();
    virtual void Reserved43();
    virtual void Reserved44();
    virtual void Reserved45();
    virtual void Reserved46();
    virtual void Reserved47();
    virtual void Reserved48();
    virtual void Reserved49();
    virtual void Reserved50();
    virtual void Reserved51();
    virtual void Reserved52();
    virtual void Reserved53();
    virtual void Reserved54();
    virtual void Reserved55();
    virtual void Reserved56();
    virtual void Reserved57();
    virtual void Reserved58();
    virtual void Reserved59();
    virtual void PostError(const ICachedErrorMessage& arMessage, unsigned int auiStackID, int aeSeverity);
};

}

namespace GameScript {
namespace {

// src: PC_PDB_2019 0x1413a9700
void mem_LocationAlias_ForceLocationTo(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BGSLocAlias* apSelf, BGSLocation* arg1) {
    if (arg1) {
        TESQuest* pQuest = apSelf->pOwningQuest;
        if (pQuest) {
            pQuest->ForceLocIntoAlias(apSelf->uiAliasID, arg1);
        }
    } else {
        apVM->PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>(str_Cannot_force_the_alias_s_location_to_a_N), auiStackID, 2);
    }
}

}

void (*const GameScript_mem_LocationAlias_ForceLocationTo_ref)(BSScript::IVirtualMachine*, unsigned int, BGSLocAlias*, BGSLocation*) = &mem_LocationAlias_ForceLocationTo;

}
}   // namespace ns_GameScript_mem_LocationAlias_ForceLocationTo

// @f4 0x1413a9e50
namespace ns_BSScript_NativeFunction1_BGSLocAlias_void_BGSLocation_ctor {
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

// A script value type: the raw type code in the low dword of one pointer-sized word.
struct ScriptTypeInfo
{
	union
	{
		int m_rawType;
		unsigned long long m_data;
	};

	ScriptTypeInfo() {}
	explicit ScriptTypeInfo(int a_rawType)
	{
		m_data = 0;
		m_rawType = a_rawType;
	}


};

ScriptTypeInfo BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(void* a_objectType, bool a_isArray);

// Reference-counted script object type information.
struct ScriptObjectTypeInfo
{
	virtual ~ScriptObjectTypeInfo();
	volatile long m_refCount;
};

// Smart pointer to an object type, released by hand.
struct ScriptObjectTypePtr
{
	ScriptObjectTypeInfo* m_object;

	ScriptObjectTypePtr() : m_object(0) {}
	~ScriptObjectTypePtr()
	{
		ScriptObjectTypeInfo* object = m_object;
		if (object && _InterlockedDecrement(&object->m_refCount) == 0) {
			delete object;
		}
	}
};

// The script virtual machine: looks up the object type bound to a form type.
struct ScriptVirtualMachine
{
	virtual void FUN_Unknown00();
	virtual void FUN_Unknown08();
	virtual void FUN_Unknown10();
	virtual void FUN_Unknown18();
	virtual void FUN_Unknown20();
	virtual void FUN_Unknown28();
	virtual void FUN_Unknown30();
	virtual void FUN_Unknown38();
	virtual void FUN_Unknown40();
	virtual bool GetScriptObjectType(unsigned int a_formType, ScriptObjectTypePtr& a_type);
};

// One parameter of a native function: its name and its type.
struct ScriptParameter
{
	void* m_name;
	ScriptTypeInfo m_type;
};

// The common part of a native script function.
struct ScriptNativeFunctionBase
{
	void* m_vtable;
	int m_refCount;
	void* m_name;
	void* m_objectName;
	void* m_stateName;
	ScriptTypeInfo m_returnType;
	ScriptParameter* m_parameters;
	void* m_parameterCount;
	bool m_isStatic;
	void* m_docString;

	ScriptNativeFunctionBase* BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(const char* a_name, const char* a_objectName, bool a_isStatic, unsigned int a_parameterCount);
};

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
	void* m_callback;

	ScriptNativeFunction1* BSScript_NativeFunction1_BGSLocAlias_void_BGSLocation_ctor(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine** a_vm);
};

ScriptNativeFunction1* ScriptNativeFunction1::BSScript_NativeFunction1_BGSLocAlias_void_BGSLocation_ctor(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine** a_vm)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(a_name, a_objectName, false, 1);
	m_callback = a_callback;
	m_vtable = &BSScript_NativeFunction1_BGSLocAlias_void_BGSLocation_vftable;
	ScriptStateScope stateScope;
	m_returnType = RawParameterType(0, false);
	m_parameters[0].m_type = ObjectParameterType(*a_vm, 0x6b);
	stateScope.Restore();
	return this;
}
}   // namespace ns_BSScript_NativeFunction1_BGSLocAlias_void_BGSLocation_ctor

// @f4 0x1413aa0a0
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
struct LocalVariable
{
	~LocalVariable() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Takes over the other variable's contents by exchanging them with its own.
	LocalVariable& operator=(LocalVariable&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
void* BSScript_TypeTraits_BGSLocAlias_ExtractFromVariable(const void* apVariable, void* apVM);

// Wraps a native object pointer in a script variable bound through the virtual machine.
void* BSScript_Internal_CreateVarFromValue_BGSLocation_BGSBGSLocAliasBindings(void* apResult, void* apValue, void* apVM);

// Resolves the bound object, calls the native stub on it and stores the result in arRetValue.
// Returns false when the object cannot be resolved.
bool BSScript_NativeFunction0_StubHandler_CallStub_BGSLocAlias_BGSLocation(LocalVariable& arSelf,
	Return* (*apStub)(IVirtualMachine*, unsigned int, Self*), VirtualMachine* apVM,
	unsigned int auiStackID, LocalVariable& arRetValue)
{
	Self* pSelf = static_cast<Self*>(BSScript_TypeTraits_BGSLocAlias_ExtractFromVariable(&arSelf, apVM));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		LocalVariable kResult;
		BSScript_Internal_CreateVarFromValue_BGSLocation_BGSBGSLocAliasBindings(&kResult, apStub(reinterpret_cast<IVirtualMachine*>(apVM), auiStackID, pSelf), apVM);
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_BGSLocAlias_BGSLocation
