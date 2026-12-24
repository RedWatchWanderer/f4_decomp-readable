// Functions of game/script/bindings/BGSTESImageSpaceModifierBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1413f1890
namespace ns_BSScript_NativeFunction2_ctor_TESImageSpaceModifier {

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

extern const void* BSScript_NativeFunction2_vftable_TESImageSpaceModifier;

static ScriptTypeInfo RawParameterType(int a_rawType, bool a_isArray)
{
	return a_isArray ? ScriptTypeInfo(a_rawType + 10) : ScriptTypeInfo(a_rawType);
}

static ScriptTypeInfo ObjectParameterType(ScriptVirtualMachine* a_vm, unsigned int a_formType)
{
	ScriptObjectTypePtr objectType;
	return a_vm->GetScriptObjectType(a_formType, objectType) ? BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&objectType, false) : ScriptTypeInfo(1);
}

// A native function of two parameters on an image-space modifier returning nothing.
struct ScriptNativeFunction2 : ScriptNativeFunctionBase
{
	void* m_callback;

	ScriptNativeFunction2* BSScript_NativeFunction2_ctor_TESImageSpaceModifier(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine** a_vm);
};

ScriptNativeFunction2* ScriptNativeFunction2::BSScript_NativeFunction2_ctor_TESImageSpaceModifier(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine** a_vm)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(a_name, a_objectName, false, 2);
	m_callback = a_callback;
	m_vtable = &BSScript_NativeFunction2_vftable_TESImageSpaceModifier;
	ScriptStateScope stateScope;
	m_returnType = RawParameterType(0, false);
	m_parameters[0].m_type = ObjectParameterType(*a_vm, 0x5d);
	m_parameters[1].m_type = RawParameterType(4, false);
	stateScope.Restore();
	return this;
}
}   // namespace ns_BSScript_NativeFunction2_ctor_TESImageSpaceModifier
