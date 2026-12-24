// Functions of game/script/bindings/BGSScrollItemBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1413e5ea0
namespace ns_GameScript_BindScrollItemToScript {
extern "C" {
extern __declspec(thread) uint32_t etMemContextS_2;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
void GameScript_latentMem_Scroll_Cast();
void* BSScript_NativeFunction2_ctor_BGSScrollItemBindings(void* obj, const char* fnName, const char* clsName, void (*cb)(), void* vmHolder);
extern void* BSScript_NativeLatentFunction2_vftable_3[];
}

struct AutoTag {
    uint32_t prev;
    AutoTag(uint32_t v) : prev(etMemContextS_2) { etMemContextS_2 = v; }
    ~AutoTag() { etMemContextS_2 = prev; }
};

struct TypeInfo {
    union {
        uint64_t raw;
        uint32_t lo;
    };
    explicit TypeInfo(uint32_t kind) : raw(0) { lo = kind; }
};

struct ParamEntry {
    uint64_t name;
    TypeInfo type;
};

struct NativeFn {
    void* vtbl;
    uint8_t pad08[0x20];
    TypeInfo retType;
    ParamEntry* params;
    uint8_t pad38[0x0a];
    uint8_t isLatent;
    uint8_t pad43[0x0d];
    void (*callback)();
};

struct IVirtualMachine {
    virtual void Pad0() = 0; virtual void Pad1() = 0; virtual void Pad2() = 0; virtual void Pad3() = 0;
    virtual void Pad4() = 0; virtual void Pad5() = 0; virtual void Pad6() = 0; virtual void Pad7() = 0;
    virtual void Pad8() = 0; virtual void Pad9() = 0; virtual void Pad10() = 0; virtual void Pad11() = 0;
    virtual void Pad12() = 0; virtual void Pad13() = 0; virtual void Pad14() = 0; virtual void Pad15() = 0;
    virtual void Pad16() = 0; virtual void Pad17() = 0; virtual void Pad18() = 0; virtual void Pad19() = 0;
    virtual void Pad20() = 0; virtual void Pad21() = 0; virtual void Pad22() = 0; virtual void Pad23() = 0;
    virtual void Pad24() = 0; virtual void Pad25() = 0; virtual void Pad26() = 0;
    virtual void RegisterFunction(NativeFn* fn) = 0;
    virtual void Pad28() = 0;
    virtual void SetFunctionFlag(const char* clsName, const char* fnName, bool flag) = 0;
};

struct VMHolder {
    IVirtualMachine* vm;
};

// Registers ScrollItem native functions with the Papyrus virtual machine.
// src: PC_PDB_2019 0x1413e5ea0
void BindScrollItemToScript(VMHolder* holder) {
    AutoTag guard(0x17);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    NativeFn* obj0 = reinterpret_cast<NativeFn*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x58, 0, false));
    if (obj0) {
        BSScript_NativeFunction2_ctor_BGSScrollItemBindings(obj0, "Cast", "Scroll", &GameScript_latentMem_Scroll_Cast, holder);
        obj0->vtbl = BSScript_NativeLatentFunction2_vftable_3;
        obj0->retType = TypeInfo(0);
        obj0->isLatent = 1;
    } else {
        obj0 = 0;
    }
    holder->vm->RegisterFunction(obj0);
    holder->vm->SetFunctionFlag("Scroll", "Cast", true);
}
}   // namespace ns_GameScript_BindScrollItemToScript

// @f4 0x1413e6370
namespace ns_BSScript_NativeFunction2_ctor_BGSScrollItemBindings {
// Thread-local state word saved, set to 0x12 while the parameter types are filled in, and restored.
extern __declspec(thread) int etMemContextS_2;

struct ScriptStateScope
{
	int m_savedState;

	ScriptStateScope()
	{
		m_savedState = etMemContextS_2;
		etMemContextS_2 = 0x12;
	}
	void Restore() { etMemContextS_2 = m_savedState; }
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

ScriptTypeInfo BSScript_TypeInfo_ctor_BSScriptTypeInfo(void* a_objectType, bool a_isArray);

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

	ScriptNativeFunctionBase* BSScript_NF_util_NativeFunctionBase_ctor_char_char_bool_u_int(const char* a_name, const char* a_objectName, bool a_isStatic, unsigned int a_parameterCount);
};

extern const void* BSScript_NativeFunction2_vftable_13;

static ScriptTypeInfo RawParameterType(int a_rawType, bool a_isArray)
{
	return a_isArray ? ScriptTypeInfo(a_rawType + 10) : ScriptTypeInfo(a_rawType);
}

static ScriptTypeInfo ObjectParameterType(ScriptVirtualMachine* a_vm, unsigned int a_formType)
{
	ScriptObjectTypePtr objectType;
	return a_vm->GetScriptObjectType(a_formType, objectType) ? BSScript_TypeInfo_ctor_BSScriptTypeInfo(&objectType, false) : ScriptTypeInfo(1);
}

// A native function of two parameters on a scroll item returning bool (TESObjectREFR*, TESObjectREFR*).
struct ScriptNativeFunction2 : ScriptNativeFunctionBase
{
	void* m_callback;

	ScriptNativeFunction2* BSScript_NativeFunction2_ctor_BGSScrollItemBindings(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine** a_vm);
};

ScriptNativeFunction2* ScriptNativeFunction2::BSScript_NativeFunction2_ctor_BGSScrollItemBindings(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine** a_vm)
{
	BSScript_NF_util_NativeFunctionBase_ctor_char_char_bool_u_int(a_name, a_objectName, false, 2);
	m_callback = a_callback;
	m_vtable = &BSScript_NativeFunction2_vftable_13;
	ScriptStateScope stateScope;
	m_returnType = RawParameterType(5, false);
	m_parameters[0].m_type = ObjectParameterType(*a_vm, 0x40);
	m_parameters[1].m_type = ObjectParameterType(*a_vm, 0x40);
	stateScope.Restore();
	return this;
}
}   // namespace ns_BSScript_NativeFunction2_ctor_BGSScrollItemBindings
