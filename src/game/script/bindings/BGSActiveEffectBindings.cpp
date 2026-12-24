// Functions of game/script/bindings/BGSActiveEffectBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <utility>
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"

// @f4 0x141384750
namespace ns_BGSActiveEffectBindings_lambda_3917b636_operator_call {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool BGSActiveEffectBindings_lambda_3917b636_operator_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_NiNode((char*)BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_BGSActiveEffectBindings_lambda_3917b636_operator_call

// @f4 0x1413847a0
namespace ns_BGSActiveEffectBindings_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool BGSActiveEffectBindings_lambda_4b841932_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_BGSActiveEffectBindings_lambda_4b841932_operator_call

// @f4 0x1413847f0
namespace ns_GameScript_mem_ActiveMagicEffect_GetCasterActor {
struct Payload {
    uint8_t unk00[0x20];
    uint8_t unk20[0x08];
};

struct RefSubObject {
    virtual void unk00();
    virtual void unk08();

    long refCount;
};

void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(uint32_t* key, Payload** out);

Payload* GameScript_mem_ActiveMagicEffect_GetCasterActor(void* unused, void* unused2, uint8_t* source)
{
    uint32_t key = *(uint32_t*)(source + 0x38);
    Payload* payload = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(&key, &payload);

    if (payload != 0) {
        RefSubObject* sub = (RefSubObject*)((uint8_t*)payload + 0x20);
        if ((_InterlockedDecrement(&sub->refCount) & 0x3ff) == 0) {
            sub->unk08();
        }
    }
    return payload;
}
}   // namespace ns_GameScript_mem_ActiveMagicEffect_GetCasterActor

// @f4 0x141384850
namespace ns_GameScript_mem_ActiveMagicEffect_GetTargetActor {
namespace BSScript {
class IVirtualMachine;
}

class Actor;
class MagicTarget
{
public:
    Actor* GetTargetAsActor();
};
class ActiveEffect
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50;
    MagicTarget* pTarget;   // 0x58
};

namespace GameScript {

// src: STRING "GetTargetActor" (native function of the script class ActiveMagicEffect)
Actor* GetTargetActor(BSScript::IVirtualMachine*, unsigned int, ActiveEffect* apEffect)
{
    return apEffect->pTarget ? apEffect->pTarget->GetTargetAsActor() : 0;
}

}
}   // namespace ns_GameScript_mem_ActiveMagicEffect_GetTargetActor

// @f4 0x141384870
namespace ns_GameScript_mem_ActiveMagicEffect_StartObjectProfiling {
// BSScript::Internal::CachedErrorMessageImpl<const char*> as it lies in memory: its constructor, the base's
// constructor and destructor and the cached string's routines are out of line, so they are called by address.
struct CachedErrorMessage
{
	void* m_vtable;
	const char* m_message;
	void* m_converted;
};

struct ProfileTarget
{
	virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
	virtual void v04(); virtual void v05(); virtual void v06();
	virtual void* Query(unsigned int a_kind, void* a_name);
};

struct ProfileSource
{
	virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
	virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
	virtual void v08(); virtual void v09(); virtual void v0A(); virtual void v0B();
	virtual void v0C(); virtual void v0D(); virtual void v0E(); virtual void v0F();
	virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
	virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
	virtual void v18(); virtual void v19(); virtual void v1A(); virtual void v1B();
	virtual void v1C(); virtual void v1D(); virtual void v1E(); virtual void v1F();
	virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
	virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
	virtual void v28(); virtual void v29(); virtual void v2A(); virtual void v2B();
	virtual void v2C(); virtual void v2D(); virtual void v2E(); virtual void v2F();
	virtual void v30(); virtual void v31(); virtual void v32();
	virtual ProfileTarget* GetTarget();
	virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37();
	virtual void v38(); virtual void v39(); virtual void v3A(); virtual void v3B();
	virtual void TraceError(const CachedErrorMessage& a_message, unsigned int a_stack, int a_severity);

	void GameScript_mem_ActiveMagicEffect_StartObjectProfiling(unsigned int a_stack, void* a_name);
};

extern void* BSTSingletonSDMBase_pinstanceS_GameVM;
void* GameVM_GetProfiler(void* a_profiler);
void GameScript_Profiler_RegisterObjectForProfile(void* a_entry, void* a_target);
void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* a_message);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* a_message);
void BSFixedString_ctor(void** a_string);
void BSFixedString_dtor(void** a_string);
extern void* BSScript_Internal_CachedErrorMessageImpl_char_vftable[];

void ProfileSource::GameScript_mem_ActiveMagicEffect_StartObjectProfiling(unsigned int a_stack, void* a_name)
{
	void* entry = GameVM_GetProfiler(BSTSingletonSDMBase_pinstanceS_GameVM);
	if (entry) {
		GameScript_Profiler_RegisterObjectForProfile(entry, GetTarget()->Query(0xA3, a_name));
	} else {
		CachedErrorMessage message;
		BSScript_ICachedErrorMessage_ctor(&message);
		message.m_vtable = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
		message.m_message = "Script profiling is disabled - profiling request ignored";
		BSFixedString_ctor(&message.m_converted);
		TraceError(message, a_stack, 1);
		BSFixedString_dtor(&message.m_converted);
		BSScript_ICachedErrorMessage_dtor(&message);
	}
}
}   // namespace ns_GameScript_mem_ActiveMagicEffect_StartObjectProfiling

// @f4 0x141384940
namespace ns_GameScript_mem_ActiveMagicEffect_StopObjectProfiling {
// The object the virtual machine asks for the value.  src: reasoned name
struct ScriptValueHost;

struct ScriptValueHostVtable {
    unsigned char unused[0x38];
    void* (*GetValue)(ScriptValueHost* self, uint32_t kind, void* arg);   // 0x38
};

struct ScriptValueHost {
    ScriptValueHostVtable* vtable;   // 0x00
};

// The virtual machine object whose two virtual functions this call uses.
// src: reasoned name (BSScript::Internal::VirtualMachine)
struct VirtualMachine;

struct VirtualMachineVtable {
    unsigned char unused0[0x198];
    ScriptValueHost* (*GetValueHost)(VirtualMachine* self);               // 0x198
    unsigned char unused1[0x1e0 - 0x1a0];
    void (*ReportError)(VirtualMachine* self, void* error, uint32_t arg, uint32_t mode);  // 0x1e0
};

struct VirtualMachine {
    VirtualMachineVtable* vtable;    // 0x00
};

// The local error value handed to ReportError.  src: RTTI
// (BSScript::Internal::CachedErrorMessageImpl<const char*>)
struct CachedErrorMessage {
    void* vtable;                    // 0x00
    const char* message;             // 0x08
    void* text;                      // 0x10 (BSFixedString)
};

extern "C" void* BSTSingletonSDMBase_pinstanceS_GameVM;      // the script system singleton
extern "C" void* BSScript_Internal_CachedErrorMessageImpl_char_vftable[];    // CachedErrorMessageImpl<const char*> vtable

extern "C" void* GameVM_GetProfiler(void* apSystem);
extern "C" void GameScript_Profiler_UnregisterObjectForProfile(void* apTarget, void* apValue);
extern "C" void BSScript_ICachedErrorMessage_ctor(void* apError);
extern "C" void BSScript_ICachedErrorMessage_dtor(void* apError);
extern "C" void BSFixedString_ctor(void* apString);
extern "C" void BSFixedString_dtor(void* apString);

// Profiles the script request when profiling is enabled, otherwise reports
// that it is disabled.  src: reasoned name
void GameScript_mem_ActiveMagicEffect_StopObjectProfiling(VirtualMachine* self, uint32_t arg, void* value)
{
    void* profiler = GameVM_GetProfiler(BSTSingletonSDMBase_pinstanceS_GameVM);

    if (profiler) {
        ScriptValueHost* host = self->vtable->GetValueHost(self);
        GameScript_Profiler_UnregisterObjectForProfile(profiler, host->vtable->GetValue(host, 0xa3, value));
    } else {
        CachedErrorMessage error;
        BSScript_ICachedErrorMessage_ctor(&error);
        error.vtable = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        error.message = "Script profiling is disabled - profiling request ignored";
        BSFixedString_ctor(&error.text);

        self->vtable->ReportError(self, &error, arg, 1);

        BSFixedString_dtor(&error.text);
        BSScript_ICachedErrorMessage_dtor(&error);
    }
}
}   // namespace ns_GameScript_mem_ActiveMagicEffect_StopObjectProfiling

// @f4 0x141384a10
namespace ns_GameScript_BindActiveEffectTypeToScript {
// src: STRING "ActiveMagicEffect" (the script object type name it passes); reasoned name. It forwards the type id 0xA3 and
// that name to virtual slot 7 of the object held at offset 0 (a script type registration shape).
void GameScript_BindActiveEffectTypeToScript(void** owner)
{
    void* vm = *owner;
    typedef void (*Fn)(void*, uint32_t, const char*);
    (*reinterpret_cast<Fn**>(vm))[7](vm, 0xA3, "ActiveMagicEffect");
}
}   // namespace ns_GameScript_BindActiveEffectTypeToScript

// @f4 0x141384a30
namespace ns_GameScript_BindActiveEffectToScript {
class ActiveEffect;
class Actor;
class EffectSetting;
struct NativeFunctionBase;
struct NativeDispatch;
extern const NativeDispatch BSScript_NativeFunction0_ActiveEffect_void_vftable;
extern void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(NativeFunctionBase*, const char*, const char*, bool, unsigned) throw();
struct PapyrusVM;
struct VMDispatch {
    void (*precedingMethods[27])();
    void (*bindNativeMethod)(PapyrusVM*, NativeFunctionBase*);
    void (*nextMethod)();
    void (*setCallableFromTasklets)(PapyrusVM*, const char*, const char*, bool);
};
struct PapyrusVM {
    const VMDispatch* methods;
};

struct ParameterType {
    union TypeData {
        uintptr_t value;
        unsigned rawType;
    } data;

    ParameterType& operator=(const ParameterType& other) {
        data = other.data;
        return *this;
    }
    ParameterType() {}
    ParameterType(unsigned type) {
        data.value = 0;
        data.rawType = type;
    }
};
struct NativeParameter {
    const char* name;
    ParameterType type;
};

struct ParameterList {
    NativeParameter* entries;
    unsigned short parameterCount;
    unsigned short totalCount;
};

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern __declspec(thread) int etMemContextS;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*) throw();
extern void* MemoryManager_Allocate(MemoryManager*, size_t, size_t, bool) throw();

typedef Actor* (*ActorGetter)(PapyrusVM*, unsigned, ActiveEffect*);
typedef EffectSetting* (*EffectGetter)(PapyrusVM*, unsigned, ActiveEffect*);
extern void GameScript_BindActiveEffectToScript_mem_ActiveMagicEffect_Dispel_ActiveMagicEffect_Dispel(PapyrusVM*, unsigned, ActiveEffect*);
extern void GameScript_mem_ActiveMagicEffect_StartObjectProfiling(PapyrusVM*, unsigned, ActiveEffect*);
extern void GameScript_mem_ActiveMagicEffect_StopObjectProfiling(PapyrusVM*, unsigned, ActiveEffect*);
extern EffectSetting* GameScript_BindActiveEffectToScript_mem_ActiveMagicEffect_GetBaseObject_ActiveMagicEffect_GetBaseObject(PapyrusVM*, unsigned, ActiveEffect*);
extern Actor* GameScript_mem_ActiveMagicEffect_GetCasterActor(PapyrusVM*, unsigned, ActiveEffect*);
extern Actor* GameScript_mem_ActiveMagicEffect_GetTargetActor(PapyrusVM*, unsigned, ActiveEffect*);
extern NativeFunctionBase* BSScript_NativeFunction0_ActiveEffect_EffectSetting_ctor(void*, const char*, const char*, EffectGetter, PapyrusVM**);
extern NativeFunctionBase* BSScript_NativeFunction0_ActiveEffect_Actor_ctor(void*, const char*, const char*, ActorGetter, PapyrusVM**);

template <class T> struct ScriptType;
template <> struct ScriptType<void> { enum { id = 0 }; };

enum MemoryCategory { ScriptTypes = 18, NativeRegistration = 23 };

class MemoryContext {
    int previous;
public:
    MemoryContext(int category) : previous(etMemContextS) {
        etMemContextS = category;
    }
    void restore() const { etMemContextS = previous; }
};

struct NativeFunctionBase {
    const NativeDispatch* dispatch;
    unsigned references;
    const char* functionName;
    const char* objectName;
    const char* stateName;
    ParameterType result;
    ParameterList parameters;
    bool isStatic;
    unsigned char executionFlags[2];
    unsigned userFlags;
    const char* documentation;
    static void* operator new(size_t size) throw() {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void*);
    NativeFunctionBase(const char* name, const char* object, bool isStatic, unsigned arity) throw() {
        BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(this, name, object, isStatic, arity);
    }
};
namespace BSScript {
template <class Base, class Result>
class NativeFunction0 : public NativeFunctionBase {
    typedef Result (*Callback)(PapyrusVM*, unsigned, Base*);
    Callback callback;
public:
    NativeFunction0(const char* name, const char* object, Callback cb, const NativeDispatch& table) throw()
        : NativeFunctionBase(name, object, false, 0) {
        dispatch = &table;
        callback = cb;
        MemoryContext context(ScriptTypes);
        result = ParameterType(ScriptType<Result>::id);
        context.restore();
    }
};
}

void GameScript_BindActiveEffectToScript(PapyrusVM** machine)
{
    typedef BSScript::NativeFunction0<ActiveEffect, void> Command;
    const char* object = "ActiveMagicEffect";
    MemoryContext registration(NativeRegistration);
    (*machine)->methods->bindNativeMethod(*machine, new Command("Dispel", object, GameScript_BindActiveEffectToScript_mem_ActiveMagicEffect_Dispel_ActiveMagicEffect_Dispel, BSScript_NativeFunction0_ActiveEffect_void_vftable));
    {
        void* storage = NativeFunctionBase::operator new(sizeof(Command));
        NativeFunctionBase* method = storage ? BSScript_NativeFunction0_ActiveEffect_EffectSetting_ctor(storage, "GetBaseObject", object, GameScript_BindActiveEffectToScript_mem_ActiveMagicEffect_GetBaseObject_ActiveMagicEffect_GetBaseObject, machine) : 0;
        (*machine)->methods->bindNativeMethod(*machine, method);
    }
    {
        void* storage = NativeFunctionBase::operator new(sizeof(Command));
        NativeFunctionBase* method = storage ? BSScript_NativeFunction0_ActiveEffect_Actor_ctor(storage, "GetCasterActor", object, GameScript_mem_ActiveMagicEffect_GetCasterActor, machine) : 0;
        (*machine)->methods->bindNativeMethod(*machine, method);
    }
    {
        void* storage = NativeFunctionBase::operator new(sizeof(Command));
        NativeFunctionBase* method = storage ? BSScript_NativeFunction0_ActiveEffect_Actor_ctor(storage, "GetTargetActor", object, GameScript_mem_ActiveMagicEffect_GetTargetActor, machine) : 0;
        (*machine)->methods->bindNativeMethod(*machine, method);
    }
    (*machine)->methods->bindNativeMethod(*machine, new Command("StartObjectProfiling", object, GameScript_mem_ActiveMagicEffect_StartObjectProfiling, BSScript_NativeFunction0_ActiveEffect_void_vftable));
    (*machine)->methods->setCallableFromTasklets(*machine, object, "StartObjectProfiling", true);
    (*machine)->methods->bindNativeMethod(*machine, new Command("StopObjectProfiling", object, GameScript_mem_ActiveMagicEffect_StopObjectProfiling, BSScript_NativeFunction0_ActiveEffect_void_vftable));
    (*machine)->methods->setCallableFromTasklets(*machine, object, "StopObjectProfiling", true);
    registration.restore();
}
}   // namespace ns_GameScript_BindActiveEffectToScript

// @f4 0x141384dd0
namespace ns_GameScript_BindActiveEffectToScript_mem_ActiveMagicEffect_Dispel_ActiveMagicEffect_Dispel {
class ActiveEffect { public: void Dispel(bool); };

void GameScript_BindActiveEffectToScript_mem_ActiveMagicEffect_Dispel_ActiveMagicEffect_Dispel(void*, void*, ActiveEffect* effect)
{
    effect->Dispel(false);
}
}   // namespace ns_GameScript_BindActiveEffectToScript_mem_ActiveMagicEffect_Dispel_ActiveMagicEffect_Dispel

// @f4 0x141384de0
namespace ns_GameScript_BindActiveEffectToScript_mem_ActiveMagicEffect_GetBaseObject_ActiveMagicEffect_GetBaseObject {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void ActiveEffect_QEffectSetting(void*, void*, void*);

void GameScript_BindActiveEffectToScript_mem_ActiveMagicEffect_GetBaseObject_ActiveMagicEffect_GetBaseObject(void* apArg1, void* apArg2, void* apArg3)
{
    ActiveEffect_QEffectSetting(apArg3, apArg2, apArg3);
}
}   // namespace ns_GameScript_BindActiveEffectToScript_mem_ActiveMagicEffect_GetBaseObject_ActiveMagicEffect_GetBaseObject

// @f4 0x141384e00
namespace ns_BGSActiveEffectBindings_lambda_b34020f8_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool BGSActiveEffectBindings_lambda_b34020f8_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_BGSActiveEffectBindings_lambda_b34020f8_operator_call

// @f4 0x141384e80
namespace ns_BGSActiveEffectBindings_lambda_20fd8912_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool BGSActiveEffectBindings_lambda_20fd8912_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_BGSActiveEffectBindings_lambda_20fd8912_operator_call

// @f4 0x141384f00
namespace ns_BGSActiveEffectBindings_lambda_d4100f57_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool BGSActiveEffectBindings_lambda_d4100f57_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_BGSActiveEffectBindings_lambda_d4100f57_operator_call

// @f4 0x141384f90
namespace ns_BGSActiveEffectBindings_lambda_577769ef_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSActiveEffectBindings_lambda_577769ef_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_BGSActiveEffectBindings_lambda_577769ef_operator_call

// @f4 0x141384fb0
namespace ns_BGSActiveEffectBindings_lambda_577769ef_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool BGSActiveEffectBindings_lambda_577769ef_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_BGSActiveEffectBindings_lambda_577769ef_helper_func_cdecl

// @f4 0x141385000
namespace ns_BGSActiveEffectBindings_lambda_eaedf737_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSActiveEffectBindings_lambda_eaedf737_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSActiveEffectBindings_lambda_eaedf737_operator_call

// @f4 0x141385050
namespace ns_BGSActiveEffectBindings_lambda_eaedf737_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSActiveEffectBindings_lambda_eaedf737_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSActiveEffectBindings_lambda_eaedf737_helper_func_cdecl

// @f4 0x1413850b0
namespace ns_BGSActiveEffectBindings_lambda_1271dd50_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool BGSActiveEffectBindings_lambda_1271dd50_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_BGSActiveEffectBindings_lambda_1271dd50_operator_call

// @f4 0x141385100
namespace ns_BGSActiveEffectBindings_lambda_1271dd50_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSActiveEffectBindings_lambda_1271dd50_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSActiveEffectBindings_lambda_1271dd50_helper_func_cdecl

// @f4 0x141385160
namespace ns_BSScript_Internal_CreateVarFromValue_EffectSetting_BGSActiveEffectBindings {
// A pooled string handle.
struct BSFixedString
{
    const char* data;                // 0x00
};

// Returns the handle's text.
const char* BSFixedString_QString(const BSFixedString* string);

// A script class description, shared by reference count.
struct ObjectTypeInfo
{
    virtual ~ObjectTypeInfo();

    long refCount;                   // 0x08
    BSFixedString name;              // 0x10
};

// Holds a reference to a script class description.
struct ObjectTypeInfoPointer
{
    void Release()
    {
        ObjectTypeInfo* typeInfo = pointer;
        if (typeInfo && _InterlockedDecrement(&typeInfo->refCount) == 0)
            delete typeInfo;
    }

    ObjectTypeInfo* pointer;
};

// A script variable's type: a raw type code, or a class pointer tagged in bit 0
// when it is an array.
struct TypeInfo
{
    enum RawType
    {
        kNone = 0,
        kObject = 1
    };

    void Reset()
    {
        data = 0;
        rawType = kNone;
    }

    union
    {
        RawType rawType;
        uint64_t data;
    };
};

TypeInfo* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(TypeInfo* type, const ObjectTypeInfoPointer* typeInfo, bool isArray);
TypeInfo* BSScript_TypeInfo_ctor_ObjectTypeInfo(TypeInfo* type, ObjectTypeInfo* typeInfo, bool isArray);
// Returns the class a type names, or null.
ObjectTypeInfo* BSScript_TypeInfo_GetObjectTypeInfo(const TypeInfo* type);

// A bound script object.
struct Object;

// Drops one reference and returns how many are left.
uint32_t BSScript_Object_DecRef(Object* object);
// Destroys the object's contents.
void BSScript_Object_dtor(Object* object);

// The pool script objects live in.
struct ObjectPool;
extern ObjectPool MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(ObjectPool* pool, int32_t* initState);
void MemoryManager_Deallocate(ObjectPool* pool, void* block, uint32_t flags);

// Holds a reference to a bound script object.
struct ObjectPointer
{
    void Release()
    {
        Object* object = pointer;
        if (object && BSScript_Object_DecRef(object) == 0)
        {
            BSScript_Object_dtor(object);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
        }
    }

    Object* pointer;
};

// A script value: its type and its data.
struct Variable
{
    void Clear()
    {
        type.Reset();
        value = 0;
    }

    TypeInfo type;                   // 0x00
    uint64_t value;                  // 0x08
};

// Releases what a variable holds.
void BSScript_Variable_Cleanup(Variable* variable);
// Stores an object in the variable.
void BSScript_Variable_FromObject_BSScriptVariable(Variable* variable, const ObjectPointer* object);

// Maps game objects to script handles.
struct IObjectHandlePolicy
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* object);
};

// The script virtual machine.
struct IVirtualMachine
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual bool GetScriptObjectType(uint32_t formType, ObjectTypeInfoPointer& typeInfo);
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void Unk90();
    virtual void Unk98();
    virtual void UnkA0();
    virtual void UnkA8();
    virtual void UnkB0();
    virtual bool CreateObject(const BSFixedString& className, ObjectPointer& object);
    virtual void UnkC0();
    virtual void UnkC8();
    virtual void UnkD0();
    virtual void UnkD8();
    virtual void UnkE0();
    virtual void UnkE8();
    virtual void UnkF0();
    virtual bool FindBoundObject(uint64_t handle, const char* className, bool allowConstructed, ObjectPointer& object, bool exactMatch);
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual IObjectHandlePolicy* GetObjectHandlePolicy();
};

// Attaches a newly created script object to the game object.
void BSScript_Internal_BindCObject_EffectSetting_BGSActiveEffectBindings(ObjectPointer* object, const void* form, IObjectHandlePolicy* policy, IVirtualMachine* vm);

// Builds the script variable for a game object of form type 0x15: finds the
// script object bound to it, or creates and binds one, and returns it.
Variable BSScript_Internal_CreateVarFromValue_EffectSetting_BGSActiveEffectBindings(const void* form, IVirtualMachine* vm)
{
    Variable result;
    result.Clear();
    if (form)
    {
        TypeInfo type;
        {
            ObjectTypeInfoPointer typeInfo;
            typeInfo.pointer = NULL;
            TypeInfo found;
            TypeInfo fallback;
            const TypeInfo* source;
            if (vm->GetScriptObjectType(0x15, typeInfo))
                source = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&found, &typeInfo, false);
            else
            {
                fallback.data = 0;
                fallback.rawType = TypeInfo::kObject;
                source = &fallback;
            }
            type = *source;
            typeInfo.Release();
        }

        ObjectTypeInfo* typeInfo = BSScript_TypeInfo_GetObjectTypeInfo(&type);
        ObjectPointer object;
        object.pointer = NULL;
        uint64_t handle = vm->GetObjectHandlePolicy()->GetHandleForObject(0x15, form);
        const char* className = BSFixedString_QString(&typeInfo->name);
        if (!vm->FindBoundObject(handle, className, false, object, false)
            && vm->CreateObject(typeInfo->name, object) && object.pointer)
        {
            BSScript_Internal_BindCObject_EffectSetting_BGSActiveEffectBindings(&object, form, vm->GetObjectHandlePolicy(), vm);
        }

        if (object.pointer)
        {
            TypeInfo objectType;
            const TypeInfo* newType = BSScript_TypeInfo_ctor_ObjectTypeInfo(&objectType, typeInfo, false);
            Variable previous;
            TypeInfo oldType = result.type;
            result.type = *newType;
            previous.type = oldType;
            previous.value = result.value;
            result.value = 0;
            BSScript_Variable_Cleanup(&previous);
            BSScript_Variable_FromObject_BSScriptVariable(&result, &object);
        }
        object.Release();
    }
    return result;
}
}   // namespace ns_BSScript_Internal_CreateVarFromValue_EffectSetting_BGSActiveEffectBindings

// @f4 0x1413855c0
namespace ns_BSScript_Internal_BindCObject_EffectSetting_BGSActiveEffectBindings {
extern "C" void __fastcall BSScript_ObjectBindPolicy_BindObject(void* target, void* src, void* val);

struct Ref {
    virtual void Destroy(uint32_t flags);
    volatile long refCount;
    uint32_t pad0c;
    char data[1];
};

struct Holder {
    void* f00;
    Ref* ref;
};

struct Ctx {
    virtual void v0();
    virtual bool v1(uint32_t id, void* val);
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void* v6();
    virtual void* v7(uint32_t tag, void* key);
};

struct Target {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual bool Resolve(const char* name, uint32_t* outId);
    void* GetTarget() {
        typedef void* (__fastcall *Fn)(Target*);
        return (*(Fn**)this)[0x1a8 / 8](this);
    }
};

struct Self {
    Holder* holder;

    // Resolves target slot by name and applies context value if compatible.
    // src: reasoned name
    void __fastcall ApplyValue(void* key, Ctx* ctx, Target* tgt);
};

void __fastcall Self::ApplyValue(void* key, Ctx* ctx, Target* tgt) {
    Ref* sp = 0;
    uint32_t id = 0;
    if (holder->ref) {
        sp = holder->ref;
        _InterlockedIncrement(&sp->refCount);
    }
    if (tgt->Resolve(sp->data, &id)) {
        void* val = ctx->v7(0x15, key);
        if (ctx->v1(id, val) || val == ctx->v6()) {
            BSScript_ObjectBindPolicy_BindObject(tgt->GetTarget(), this, val);
        }
    }
    if (sp && _InterlockedDecrement(&sp->refCount) == 0) {
        sp->Destroy(1);
    }
}
}   // namespace ns_BSScript_Internal_BindCObject_EffectSetting_BGSActiveEffectBindings

// @f4 0x141385690
namespace ns_BSScript_Internal_BindCObject_Actor_BGSActiveEffectBindings {
struct SharedCounted;
struct SharedCountedVTable {
    void (*destroy)(SharedCounted* self, uint32_t flags);
};
struct SharedCounted {
    SharedCountedVTable* vtable;
    uint32_t refCount;
    uint32_t field_0c;
    void* payload;
};

struct Pair {
    void* field_00;
    SharedCounted* shared;
};

struct Holder {
    Pair* pair;
};

struct Sink;
struct SinkVTable {
    void* slot_00;
    bool (*accept)(Sink* self, uint32_t value, void* item);
    void* slot_10;
    void* slot_18;
    void* slot_20;
    void* slot_28;
    void* (*current)(Sink* self);
    void* (*open)(Sink* self, uint32_t kind, void* context);
};
struct Sink {
    SinkVTable* vtable;
};

struct Source;
struct SourceVTable {
    void* slot_00;
    void* slot_08;
    void* slot_10;
    void* slot_18;
    void* slot_20;
    void* slot_28;
    void* slot_30;
    void* slot_38;
    void* slot_40;
    void* slot_48;
    void* slot_50;
    void* slot_58;
    bool (*probe)(Source* self, void* payload, uint32_t* result);
    void* slot_0x68;
    void* slot_70;
    void* slot_78;
    void* slot_80;
    void* slot_88;
    void* slot_90;
    void* slot_98;
    void* slot_a0;
    void* slot_a8;
    void* slot_b0;
    void* slot_b8;
    void* slot_c0;
    void* slot_c8;
    void* slot_d0;
    void* slot_d8;
    void* slot_e0;
    void* slot_e8;
    void* slot_f0;
    void* slot_f8;
    void* slot_100;
    void* slot_108;
    void* slot_110;
    void* slot_118;
    void* slot_120;
    void* slot_128;
    void* slot_130;
    void* slot_138;
    void* slot_140;
    void* slot_148;
    void* slot_150;
    void* slot_158;
    void* slot_160;
    void* slot_168;
    void* slot_170;
    void* slot_178;
    void* slot_180;
    void* slot_188;
    void* slot_190;
    void* slot_198;
    void* slot_1a0;
    void* (*target)(Source* self);
};
struct Source {
    SourceVTable* vtable;
};

void BSScript_ObjectBindPolicy_BindObject(void* object, Holder* holder, void* item);

// Generic: forwards a shared item through a sink when the probe accepts it.
void BSScript_Internal_BindCObject_Actor_BGSActiveEffectBindings(Holder* holder, void* context, Sink* sink, Source* source)
{
    SharedCounted* held = 0;
    uint32_t value = 0;
    if (holder->pair->shared) {
        held = holder->pair->shared;
        _InterlockedIncrement(reinterpret_cast<long*>(&held->refCount));
    }
    if (source->vtable->probe(source, &held->payload, &value)) {
        void* item = sink->vtable->open(sink, 0x41, context);
        if (sink->vtable->accept(sink, value, item) || item == sink->vtable->current(sink)) {
            BSScript_ObjectBindPolicy_BindObject(source->vtable->target(source), holder, item);
        }
    }
    if (held) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&held->refCount)) == 0) {
            held->vtable->destroy(held, 1);
        }
    }
}
}   // namespace ns_BSScript_Internal_BindCObject_Actor_BGSActiveEffectBindings

// @f4 0x1413859b0
namespace ns_BSScript_NativeFunction0_ActiveEffect_void_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction0_ActiveEffect_void_vftable[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct ParamArray
{
	Param* pData;
	Param& operator[](unsigned int i) { return pData[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	ParamArray kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction0_ActiveEffect_void_ctor(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, apName, apObject, false, 0);
	apThis->pCallback = apCallback;
	apThis->vptr = BSScript_NativeFunction0_ActiveEffect_void_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction0_ActiveEffect_void_ctor

// @f4 0x141385a60
namespace ns_BSScript_NativeFunction0_ActiveEffect_Actor_scalar_deleting_dtor {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void BSScript_NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction0_ActiveEffect_Actor_scalar_deleting_dtor(Obj* self, int flag)
{
    BSScript_NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSScript_NativeFunction0_ActiveEffect_Actor_scalar_deleting_dtor

// @f4 0x141385ac0
namespace ns_BSScript_NativeFunction0_ActiveEffect_EffectSetting_scalar_deleting_dtor {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void BSScript_NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction0_ActiveEffect_EffectSetting_scalar_deleting_dtor(Obj* self, int flag)
{
    BSScript_NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSScript_NativeFunction0_ActiveEffect_EffectSetting_scalar_deleting_dtor

// @f4 0x141385b20
namespace ns_BSScript_NativeFunction0_ActiveEffect_void_scalar_deleting_dtor {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
void BSScript_NF_util_NativeFunctionBase_dtor(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* BSScript_NativeFunction0_ActiveEffect_void_scalar_deleting_dtor(Obj* self, int flag)
{
    BSScript_NF_util_NativeFunctionBase_dtor(self);
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSScript_NativeFunction0_ActiveEffect_void_scalar_deleting_dtor

// @f4 0x141385b80
namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_ActiveEffect_Actor {
// src: RTTI
class Actor;
// src: RTTI
class ActiveEffect;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// The script virtual machine's interface as the native stubs see it; only passed on here.
struct IVirtualMachine;

namespace BSScript
{
	namespace Internal
	{
		class VirtualMachine;
	}
}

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
		std::swap(arOther.VarType, VarType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	// src: PC_PDB_2019 BSScript::Variable
	TypeInfo VarType;  // 00
	// src: PC_PDB_2019 BSScript::Variable
	uint64_t uiValue;            // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
ActiveEffect* BSScript_TypeTraits_ActiveEffect_ExtractFromVariable(const LocalVariable& arVariable, IVirtualMachine& arVM);

// Wraps a native object pointer in a script variable bound through the virtual machine.
LocalVariable BSScript_Internal_CreateVarFromValue_Actor_BGSActiveEffectBindings(Actor* apValue, BSScript::Internal::VirtualMachine* apVM);

namespace BSScript
{
	// src: PC_PDB_2019 0x141385b80
	template <class SelfType, class ReturnType>
	class NativeFunction0
	{
	public:
		struct DummyStruct;

		// src: PC_PDB_2019 0x141385b80
		template <class StubReturnType, int Unused, class Dummy>
		class StubHandler
		{
		public:
			static bool CallStub(LocalVariable& arSelf,
				StubReturnType (*apStub)(IVirtualMachine*, unsigned int, SelfType*),
				Internal::VirtualMachine* apVM, unsigned int auiStackID, LocalVariable& arRetValue);
		};
	};

	// Resolves the bound object, calls the native stub on it and stores the result in arRetValue.
	// Returns false when the object cannot be resolved.
	// src: PC_PDB_2019 0x141385b80
	template <>
	template <>
	bool NativeFunction0<ActiveEffect, Actor*>::StubHandler<Actor*, 0,
		NativeFunction0<ActiveEffect, Actor*>::DummyStruct>::CallStub(LocalVariable& arSelf,
		Actor* (*apStub)(IVirtualMachine*, unsigned int, ActiveEffect*), Internal::VirtualMachine* apVM,
		unsigned int auiStackID, LocalVariable& arRetValue)
	{
		ActiveEffect* pSelf = BSScript_TypeTraits_ActiveEffect_ExtractFromVariable(arSelf, *reinterpret_cast<IVirtualMachine*>(apVM));
		bool bSuccess = false;
		if (pSelf) {
			bSuccess = true;
			LocalVariable kResult(BSScript_Internal_CreateVarFromValue_Actor_BGSActiveEffectBindings(apStub(reinterpret_cast<IVirtualMachine*>(apVM), auiStackID, pSelf), apVM));
			arRetValue = std::move(kResult);
		}
		return bSuccess;
	}
}
}   // namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_ActiveEffect_Actor

// @f4 0x141385cc0
namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_ActiveEffect_0 {
union ScriptType
{
    uint64_t encoding;
    uint32_t tag;

    ScriptType() : encoding(0) { tag = 0; }
};

struct ScriptValue
{
    ScriptType type;
    uint64_t payload;

    ScriptValue() : type(), payload(0) {}
};

struct ScriptObject;
struct ScriptVm;

typedef void (*NativeCallback)(ScriptVm* vm, uint32_t stackId, ScriptObject* target);

extern ScriptValue BSScript_Variable_QNoneValue_noneVar;
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;

ScriptObject* BSScript_TypeTraits_ActiveEffect_ExtractFromVariable(const ScriptValue* receiver, ScriptVm* vm);
void atexit_BSScript_Variable_QNoneValue_noneVar();
int atexit_atonexit(void (*cleanup)());
void BSScript_Variable_Assign(ScriptValue* destination, const ScriptValue* source);
void BSScript_Variable_Cleanup(ScriptValue* value);

bool BSScript_NativeFunction0_StubHandler_CallStub_ActiveEffect_0(const ScriptValue* receiver, NativeCallback callback,
    ScriptVm* vm, uint32_t stackId, ScriptValue* result)
{
    bool invoked = true;
    ScriptObject* target = BSScript_TypeTraits_ActiveEffect_ExtractFromVariable(receiver, vm);
    if (target)
        callback(vm, stackId, target);
    else
        invoked = false;

    const uint32_t flags = BSScript_Variable_QNoneValue_local_static_guard;
    if (!(static_cast<uint8_t>(flags) & 1))
    {
        BSScript_Variable_QNoneValue_noneVar.type.encoding = 0;
        BSScript_Variable_QNoneValue_noneVar.type.tag = 0;
        BSScript_Variable_QNoneValue_noneVar.payload = 0;
        BSScript_Variable_QNoneValue_local_static_guard = flags | 1;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }

    ScriptValue temporary;
    BSScript_Variable_Assign(&temporary, &BSScript_Variable_QNoneValue_noneVar);
    std::swap(result->type.encoding, temporary.type.encoding);
    std::swap(temporary.payload, result->payload);
    BSScript_Variable_Cleanup(&temporary);
    return invoked;
}
}   // namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_ActiveEffect_0

// @f4 0x141385da0
namespace ns_BSScript_TypeTraits_Actor_CreateVarFromValue_BGSActiveEffectBindings {
void BSScript_Internal_CreateVarFromValue_Actor_BGSActiveEffectBindings(void* apThis);

void* BSScript_TypeTraits_Actor_CreateVarFromValue_BGSActiveEffectBindings(void* apThis)
{
	BSScript_Internal_CreateVarFromValue_Actor_BGSActiveEffectBindings(apThis);
	return apThis;
}
}   // namespace ns_BSScript_TypeTraits_Actor_CreateVarFromValue_BGSActiveEffectBindings

// @f4 0x141385dc0
namespace ns_BSScript_TypeTraits_EffectSetting_CreateVarFromValue_BGSActiveEffectBindings {
void BSScript_Internal_CreateVarFromValue_EffectSetting_BGSActiveEffectBindings(void* apThis);

void* BSScript_TypeTraits_EffectSetting_CreateVarFromValue_BGSActiveEffectBindings(void* apThis)
{
	BSScript_Internal_CreateVarFromValue_EffectSetting_BGSActiveEffectBindings(apThis);
	return apThis;
}
}   // namespace ns_BSScript_TypeTraits_EffectSetting_CreateVarFromValue_BGSActiveEffectBindings

// @f4 0x141385de0
namespace ns_BSScript_TypeTraits_ActiveEffect_ExtractFromVariable {
struct ScriptObjectRef {
    void* obj;
};

struct HandlePolicy {
    virtual void Slot0();
    virtual bool IsHandleObjectAvailable(uint32_t typeId, uint64_t handle);
    virtual void Slot2();
    virtual bool HandleIsType(uint64_t handle);
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void* GetObjectForHandle(uint32_t typeId, uint64_t handle);
};

extern HandlePolicy* BSScript_Object_pHandlePolicy;
extern uint32_t BSScript_TypeInfo_GetRawType(const void* var);
extern ScriptObjectRef* BSScript_Variable_AsObjectReference(const void* var);
extern uint64_t BSScript_Object_GetHandle(void* obj);

static inline bool IsObjectType(const void* var) {
    return BSScript_TypeInfo_GetRawType(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x93)
void* BSScript_TypeTraits_ActiveEffect_ExtractFromVariable(const void* var) {
    void* result = 0;
    bool valid = IsObjectType(var);
    if (valid) {
        void* obj = BSScript_Variable_AsObjectReference(var)->obj;
        if (obj) {
            valid = BSScript_Object_pHandlePolicy->IsHandleObjectAvailable(0xa3u, BSScript_Object_GetHandle(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = BSScript_Variable_AsObjectReference(var)->obj;
        if (obj2) {
            uint64_t handle = BSScript_Object_GetHandle(obj2);
            if (BSScript_Object_pHandlePolicy->HandleIsType(handle)) {
                result = BSScript_Object_pHandlePolicy->GetObjectForHandle(0xa3u, handle);
            }
        }
    }
    return result;
}
}   // namespace ns_BSScript_TypeTraits_ActiveEffect_ExtractFromVariable

// @f4 0x141385ea0
namespace ns_BSScript_NativeFunction0_ActiveEffect_Actor_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_ActiveEffect_Actor_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction0_ActiveEffect_Actor_HasStub

// @f4 0x141385eb0
namespace ns_BSScript_NativeFunction0_ActiveEffect_EffectSetting_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_ActiveEffect_EffectSetting_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction0_ActiveEffect_EffectSetting_HasStub

// @f4 0x141385ec0
namespace ns_BSScript_NativeFunction0_ActiveEffect_void_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_ActiveEffect_void_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction0_ActiveEffect_void_HasStub

// @f4 0x141385ed0
namespace ns_BSScript_SelfTraits_ActiveEffect_IsValid {
class NiObject {
public:
    bool BSScript_SelfTraits_ActiveEffect_IsValid();

    void* vtable;
};

bool NiObject::BSScript_SelfTraits_ActiveEffect_IsValid()
{
    return vtable != 0;
}
}   // namespace ns_BSScript_SelfTraits_ActiveEffect_IsValid

// @f4 0x141385ee0
namespace ns_BSScript_NativeFunction0_ActiveEffect_Actor_MarshallAndDispatch {
class ActiveEffect;
class Actor;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool BSScript_NativeFunction0_StubHandler_CallStub_ActiveEffect_Actor(BSScript::Variable& baseValue, BSScript::NativeFunction0<ActiveEffect, Actor*>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    return BSScript_NativeFunction0_StubHandler_CallStub_ActiveEffect_Actor(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<ActiveEffect, Actor*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_ActiveEffect_Actor_MarshallAndDispatch

// @f4 0x141385f40
namespace ns_BSScript_NativeFunction0_ActiveEffect_EffectSetting_MarshallAndDispatch {
class ActiveEffect;
class EffectSetting;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool BSScript_NativeFunction0_StubHandler_CallStub_ActiveEffect_EffectSetting(BSScript::Variable& baseValue, BSScript::NativeFunction0<ActiveEffect, EffectSetting*>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    return BSScript_NativeFunction0_StubHandler_CallStub_ActiveEffect_EffectSetting(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<ActiveEffect, EffectSetting*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_ActiveEffect_EffectSetting_MarshallAndDispatch

// @f4 0x141385fa0
namespace ns_BSScript_NativeFunction0_ActiveEffect_void_MarshallAndDispatch {
class ActiveEffect;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool BSScript_NativeFunction0_StubHandler_CallStub_ActiveEffect_0(BSScript::Variable& baseValue, BSScript::NativeFunction0<ActiveEffect, void>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    return BSScript_NativeFunction0_StubHandler_CallStub_ActiveEffect_0(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<ActiveEffect, void>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_ActiveEffect_void_MarshallAndDispatch

// @f4 0x141386000
namespace ns_BSScript_TypeTraits_Actor_QTypeInfo_BGSActiveEffectBindings {
extern "C" void* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(void* dst, void* src, int flag);

// One tagged script value, stored as a 64-bit word.  src: reasoned name
struct Variable {
    uint32_t type;   // +0x00
    uint32_t pad;    // +0x04
};

// A reference-counted object; releases itself through slot 0.  src: reasoned name
struct RefCounted {
    virtual void DeleteThis(uint32_t flag);
    volatile long refCount;   // +0x08
};

// The interface used to read a value out of a source object.  src: reasoned name
struct SourceVtbl {
    void* unused[9];
    bool (*getValue)(void* self, uint32_t type, RefCounted** value);
};

// Drops one reference and releases the object when it was the last one.  src: reasoned name
static inline void ReleaseRef(RefCounted* p)
{
    if (p != NULL && _InterlockedDecrement(&p->refCount) == 0)
        p->DeleteThis(1);
}

// Converts a source value into a tagged script value.  src: reasoned name
Variable* BSScript_TypeTraits_Actor_QTypeInfo(Variable* out, void* source)
{
    RefCounted* tmp = NULL;
    Variable* value;

    if ((*(SourceVtbl**)source)->getValue(source, 0x41, &tmp)) {
        Variable storage;
        value = (Variable*)BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&storage, &tmp, 0);
    } else {
        uint64_t none = 0;
        Variable* empty = (Variable*)&none;
        empty->type = 1;
        value = empty;
    }

    *out = *value;
    ReleaseRef(tmp);
    return out;
}
}   // namespace ns_BSScript_TypeTraits_Actor_QTypeInfo_BGSActiveEffectBindings

// @f4 0x141386100
namespace ns_BSScript_TypeTraits_ActiveEffect_TypeMatches {
struct ScriptVariable;
struct ScriptObject;

struct ObjectHandlePolicy
{
    virtual ~ObjectHandlePolicy();
    virtual bool IsType(uint32_t formType, uint64_t handle);
};

extern ObjectHandlePolicy* BSScript_Object_pHandlePolicy;

uint32_t BSScript_TypeInfo_GetRawType(const ScriptVariable* value);
ScriptObject* const* BSScript_Variable_AsObjectReference(const ScriptVariable* value);
uint64_t BSScript_Object_GetHandle(const ScriptObject* object);

inline bool IsObject(const ScriptVariable* value)
{
    return BSScript_TypeInfo_GetRawType(value) == 1 ? true : false;
}

bool BSScript_TypeTraits_ActiveEffect_TypeMatches(const ScriptVariable* value)
{
    const bool isObject = IsObject(value);
    if (isObject)
    {
        ScriptObject* object = *BSScript_Variable_AsObjectReference(value);
        if (object && BSScript_Object_pHandlePolicy->IsType(0xa3, BSScript_Object_GetHandle(object)))
            return true;
        return false;
    }
    return isObject;
}
}   // namespace ns_BSScript_TypeTraits_ActiveEffect_TypeMatches

// @f4 0x142ad5ae0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSActiveEffectBindings {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSActiveEffectBindings();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSActiveEffectBindings() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSActiveEffectBindings);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSActiveEffectBindings

// @f4 0x142ad5b10
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSActiveEffectBindings {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSActiveEffectBindings()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSActiveEffectBindings

// @f4 0x142ad5b20
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSActiveEffectBindings {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSActiveEffectBindings();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSActiveEffectBindings()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSActiveEffectBindings);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSActiveEffectBindings

// @f4 0x142ad5b30
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSActiveEffectBindings {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSActiveEffectBindings();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSActiveEffectBindings()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSActiveEffectBindings);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSActiveEffectBindings

// @f4 0x142ad5b40
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSActiveEffectBindings {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSActiveEffectBindings();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSActiveEffectBindings()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSActiveEffectBindings);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSActiveEffectBindings

// @f4 0x142ad5b50
namespace ns_init_DEG_15_BGSActiveEffectBindings {
extern float DEG_1_BGSActiveEffectBindings;
extern float DEG_15_BGSActiveEffectBindings;

// Derives one global setting from another at startup.
void init_DEG_15_BGSActiveEffectBindings()
{
    DEG_15_BGSActiveEffectBindings = DEG_1_BGSActiveEffectBindings * 15.0f;
}
}   // namespace ns_init_DEG_15_BGSActiveEffectBindings

// @f4 0x142ad5b70
namespace ns_init_DEG_1_BGSActiveEffectBindings {
extern float DEG_TO_RAD_BGSActiveEffectBindings;
extern float DEG_1_BGSActiveEffectBindings;

void init_DEG_1_BGSActiveEffectBindings()
{
    DEG_1_BGSActiveEffectBindings = DEG_TO_RAD_BGSActiveEffectBindings;
}
}   // namespace ns_init_DEG_1_BGSActiveEffectBindings

// @f4 0x142ad5b90
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSActiveEffectBindings {
extern unsigned char EmptyIdentifierSC_BGSActiveEffectBindings[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSActiveEffectBindings()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSActiveEffectBindings, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSActiveEffectBindings

// @f4 0x142ad5ba0
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSActiveEffectBindings {
extern float fHk2BSScaleSC_BGSActiveEffectBindings;
extern float fBS2HkScaleSC_BGSActiveEffectBindings;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSActiveEffectBindings()
{
    fBS2HkScaleSC_BGSActiveEffectBindings = 1.0f / fHk2BSScaleSC_BGSActiveEffectBindings;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSActiveEffectBindings

// @f4 0x142ad5bc0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSActiveEffectBindings {
extern float DEG_15_BGSActiveEffectBindings;
extern float fMaxAngleToConsiderForwardC_BGSActiveEffectBindings;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSActiveEffectBindings()
{
    fMaxAngleToConsiderForwardC_BGSActiveEffectBindings = DEG_15_BGSActiveEffectBindings;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSActiveEffectBindings

// @f4 0x142ad5be0
namespace ns_init_Movement_Constants_fSmallAngleS_BGSActiveEffectBindings {
extern float DEG_1_BGSActiveEffectBindings;
extern float fSmallAngleS_BGSActiveEffectBindings;

void init_Movement_Constants_fSmallAngleS_BGSActiveEffectBindings()
{
    fSmallAngleS_BGSActiveEffectBindings = DEG_1_BGSActiveEffectBindings;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSActiveEffectBindings

// @f4 0x142ad5c00
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSActiveEffectBindings {
extern float DEG_1_BGSActiveEffectBindings;
extern float fSmallAngleSpeedS_BGSActiveEffectBindings;

void init_Movement_Constants_fSmallAngleSpeedS_BGSActiveEffectBindings()
{
    fSmallAngleSpeedS_BGSActiveEffectBindings = DEG_1_BGSActiveEffectBindings;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSActiveEffectBindings

// @f4 0x142ad5c20
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSActiveEffectBindings {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSActiveEffectBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSActiveEffectBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSActiveEffectBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSActiveEffectBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSActiveEffectBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSActiveEffectBindings

// @f4 0x142ad5c50
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSActiveEffectBindings {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSActiveEffectBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSActiveEffectBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSActiveEffectBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSActiveEffectBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSActiveEffectBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSActiveEffectBindings

// @f4 0x142ad5c80
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSActiveEffectBindings {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSActiveEffectBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sSelfVarNameC_BGSActiveEffectBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSActiveEffectBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSActiveEffectBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSActiveEffectBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSActiveEffectBindings

// @f4 0x142ad5cb0
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSActiveEffectBindings {
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSActiveEffectBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sStateVarNameC_BGSActiveEffectBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSActiveEffectBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSActiveEffectBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSActiveEffectBindings);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSActiveEffectBindings

// @f4 0x142ad5ce0
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSActiveEffectBindings {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSActiveEffectBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSActiveEffectBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSActiveEffectBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSActiveEffectBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSActiveEffectBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSActiveEffectBindings

// @f4 0x142ad5d10
namespace ns_init_ScriptShared_sUserFlagConditional_BGSActiveEffectBindings {
class BSFixedString;
extern BSFixedString sUserFlagConditional_BGSActiveEffectBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_ScriptShared_sUserFlagConditional_BGSActiveEffectBindings();
int atexit_atonexit(void (*cleanup)());

void init_ScriptShared_sUserFlagConditional_BGSActiveEffectBindings()
{
    BSFixedString_ctor_char(&sUserFlagConditional_BGSActiveEffectBindings, "conditional");
    atexit_atonexit(atexit_ScriptShared_sUserFlagConditional_BGSActiveEffectBindings);
}
}   // namespace ns_init_ScriptShared_sUserFlagConditional_BGSActiveEffectBindings

// @f4 0x142ad5d40
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSActiveEffectBindings {
extern float fBS2HkScaleSC_BGSActiveEffectBindings;
extern float vBS2HkScaleSC_BGSActiveEffectBindings;
extern float vBS2HkScaleSC_m128_f32_1_BGSActiveEffectBindings;
extern float vBS2HkScaleSC_m128_f32_2_BGSActiveEffectBindings;

void init_bhkConvert_vBS2HkScaleSC_BGSActiveEffectBindings()
{
	vBS2HkScaleSC_BGSActiveEffectBindings = fBS2HkScaleSC_BGSActiveEffectBindings;
	vBS2HkScaleSC_m128_f32_1_BGSActiveEffectBindings = fBS2HkScaleSC_BGSActiveEffectBindings;
	vBS2HkScaleSC_m128_f32_2_BGSActiveEffectBindings = fBS2HkScaleSC_BGSActiveEffectBindings;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSActiveEffectBindings

// @f4 0x142ad5d70
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSActiveEffectBindings {
extern float fHk2BSScaleSC_BGSActiveEffectBindings;
extern float vHk2BSScaleSC_BGSActiveEffectBindings;
extern float vHk2BSScaleSC_m128_f32_1_BGSActiveEffectBindings;
extern float vHk2BSScaleSC_m128_f32_2_BGSActiveEffectBindings;

void init_bhkConvert_vHk2BSScaleSC_BGSActiveEffectBindings()
{
	vHk2BSScaleSC_BGSActiveEffectBindings = fHk2BSScaleSC_BGSActiveEffectBindings;
	vHk2BSScaleSC_m128_f32_1_BGSActiveEffectBindings = fHk2BSScaleSC_BGSActiveEffectBindings;
	vHk2BSScaleSC_m128_f32_2_BGSActiveEffectBindings = fHk2BSScaleSC_BGSActiveEffectBindings;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSActiveEffectBindings

// @f4 0x142bf82b0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSActiveEffectBindings {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSActiveEffectBindings()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSActiveEffectBindings

// @f4 0x142bf8310
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSActiveEffectBindings {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSActiveEffectBindings()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSActiveEffectBindings

// @f4 0x142bf8320
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSActiveEffectBindings {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSActiveEffectBindings()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSActiveEffectBindings

// @f4 0x142bf8330
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSActiveEffectBindings {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSActiveEffectBindings()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSActiveEffectBindings

// @f4 0x142bf8340
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSActiveEffectBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSActiveEffectBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSActiveEffectBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSActiveEffectBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSActiveEffectBindings

// @f4 0x142bf8350
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSActiveEffectBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSActiveEffectBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSActiveEffectBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSActiveEffectBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSActiveEffectBindings

// @f4 0x142bf8360
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSActiveEffectBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSActiveEffectBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSActiveEffectBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSActiveEffectBindings); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSActiveEffectBindings

// @f4 0x142bf8370
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSActiveEffectBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSActiveEffectBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSActiveEffectBindings() { BSFixedString_dtor(&sStateVarNameC_BGSActiveEffectBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSActiveEffectBindings

// @f4 0x142bf8380
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSActiveEffectBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSActiveEffectBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSActiveEffectBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSActiveEffectBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSActiveEffectBindings

// @f4 0x142bf8390
namespace ns_atexit_ScriptShared_sUserFlagConditional_BGSActiveEffectBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUserFlagConditional_BGSActiveEffectBindings;
void BSFixedString_dtor(void *object);

void atexit_ScriptShared_sUserFlagConditional_BGSActiveEffectBindings() { BSFixedString_dtor(&sUserFlagConditional_BGSActiveEffectBindings); }
}   // namespace ns_atexit_ScriptShared_sUserFlagConditional_BGSActiveEffectBindings
