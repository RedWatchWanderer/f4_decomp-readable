// Functions of game/script/bindings/BGSScriptObjectBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "TESObjectREFR.h"
#include "BSFixedString.h"
#include <new>
#include <utility>
#include <intrin.h>
#include <stdint.h>
#include <functional>
#include <cstdlib>
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x1413d6600
namespace ns_BGSScriptObjectBindings_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool BGSScriptObjectBindings_lambda_3917b636_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_BGSScriptObjectBindings_lambda_3917b636_operator_call

// @f4 0x1413d6650
namespace ns_BGSScriptObjectBindings_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSScriptObjectBindings_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_BGSScriptObjectBindings_lambda_4b841932_operator_call

// @f4 0x1413d6830
namespace ns_GameScript_latentMem_ScriptObject_CallFunction {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4(unsigned char);
};

extern unsigned char std_Func_impl_vftable_lambda_0b964dbe[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned char MemoryManager_Instance_uiinitFence[];
extern unsigned char BSTSingletonSDMBase_pinstanceS_GameVM[];
extern "C" void GameVM_CallMemberFunctionLatent(__int64, __int64, __int64, __int64, int);
__int64 MemoryManager_GetThreadScrapHeap(__int64);
void MemoryManager_Deallocate(__int64, __int64, int);
void MemoryManager_UpdateInitState(__int64, __int64);
__int64 ScrapHeap_Allocate(__int64, int, int);
void BSFixedString_ctor_2(__int64, __int64);
void BSFixedString_dtor(__int64);
void BSScript_Object_dtor(__int64);
void BSScript_Object_IncRef(__int64);
int BSScript_Object_DecRef(__int64);
unsigned char BSScript_Variable_Cleanup(__int64);

static inline void Help_1(__int64& v1069, __int64& v1060, __int64& v1023, __int64& v1005)
{
    v1069 = (__int64)((__int64)std_Func_impl_vftable_lambda_0b964dbe);
    *(__int64*)((char*)(v1060)) = (__int64)(v1069);
    *(__int64*)((char*)(v1060) + 8) = (__int64)(v1023);
    *(__int64*)((char*)(v1060) + 16) = (__int64)(v1005);
}

unsigned char GameScript_latentMem_ScriptObject_CallFunction(__int64 a0, int a1, __int64 a2, __int64 a3, __int64 a4)
{
    __int64 v1009;
    struct { __int64 q[4]; } lframe;
    __int64 v1005;
    unsigned int v1006;
    __int64 v1007;
    __int64 v1008;

    __declspec(align(16)) int v_lh0;
    __int64 v1023;
    __int64 v1024;
    __int64 v1025;
    __int64 v1039;
    __int64 v1044;
    unsigned int v1053;
    unsigned int v1054;
    __int64 v1055;
    __int64 v1060;
    __int64 v1069;
    __int64 v1070;
    __int64 v1084;
    __int64 v1085;
    __int64 v1086;
    __int64 v1087;
    __int64 v1101;
    __int64 v1102;
    unsigned int v1107;
    __int64 v1116;
    __int64 v1130;
    __int64 v1131;
    __int64 v1145;
    unsigned int v1146;
    __int64 v1147;
    __int64 v1161;
    __int64 v1162;
    __int64 v1163;
    unsigned char v1164;
    __int64 v1178;
    __int64 v1192;
    unsigned char v1197;
    unsigned char v1209;
    v1005 = (__int64)((__int64)(a0));
    v1006 = (unsigned int)((unsigned int)(a1));
    v1007 = (__int64)((__int64)&v_lh0);
    v1008 = (__int64)((__int64)(a3));
    v1009 = (__int64)((__int64)(a2));
    v_lh0 = (int)((int)0);
    BSFixedString_ctor_2((__int64)(v1007), (__int64)(v1008));
    v1023 = (__int64)((__int64)(a4));
    if ((int)(*(int*)MemoryManager_Instance_uiinitFence) != (int)2) {
        v1024 = (__int64)((__int64)MemoryManager_Instance_uiinitFence);
        v1025 = (__int64)((__int64)MemoryManager_Instance_cbuffer);
        MemoryManager_UpdateInitState((__int64)(v1025), (__int64)(v1024));
    }
    v1039 = (__int64)((__int64)MemoryManager_Instance_cbuffer);
    v1044 = (__int64)MemoryManager_GetThreadScrapHeap((__int64)(v1039));
    v1053 = (unsigned int)((int)32);
    v1054 = (unsigned int)(v1053 + (unsigned int)(-24));
    v1055 = (__int64)(v1044);
    v1060 = (__int64)ScrapHeap_Allocate((__int64)(v1055), (int)((int)(v1053)), (int)((int)(v1054)));
    if (v1060 != (__int64)0) {
        Help_1(v1069, v1060, v1023, v1005);
    }
    *(__int64*)((char*)((__int64)&lframe) + 24) = (__int64)(v1060);
    a4 = (__int64)(v1009);
    if (v1009 != (__int64)0) {
        v1070 = (__int64)(v1009);
        BSScript_Object_IncRef((__int64)(v1070));
    }
    v1084 = (__int64)((__int64)(*(__int64*)BSTSingletonSDMBase_pinstanceS_GameVM));
    v1085 = (__int64)((__int64)&lframe);
    v1086 = (__int64)((__int64)&v_lh0);
    v1087 = (__int64)((__int64)&a4);
    GameVM_CallMemberFunctionLatent((__int64)(v1084), (__int64)(v1087), (__int64)(v1086), (__int64)(v1085), (int)((int)(v1006)));
    v1101 = (__int64)((__int64)(a4));
    if (v1101 != (__int64)0) {
        v1102 = (__int64)(v1101);
        v1107 = (int)BSScript_Object_DecRef((__int64)(v1102));
        if (v1107 == (unsigned int)0) {
            v1116 = (__int64)(v1101);
            BSScript_Object_dtor((__int64)(v1116));
            if ((int)(*(int*)MemoryManager_Instance_uiinitFence) != (int)2) {
                v1130 = (__int64)((__int64)MemoryManager_Instance_uiinitFence);
                v1131 = (__int64)((__int64)MemoryManager_Instance_cbuffer);
                MemoryManager_UpdateInitState((__int64)(v1131), (__int64)(v1130));
            }
            v1145 = (__int64)((__int64)MemoryManager_Instance_cbuffer);
            v1146 = (unsigned int)((unsigned int)0);
            v1147 = (__int64)(v1101);
            MemoryManager_Deallocate((__int64)(v1145), (__int64)(v1147), (int)((int)(v1146)));
        }
    }
    v1161 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 24));
    if (v1161 != (__int64)0) {
        v1162 = (__int64)(*(__int64*)((char*)(v1161)));
        v1163 = (__int64)((__int64)&lframe);
        v1164 = (unsigned char)(v1161 != v1163);
        ((vc0*)(v1161))->s4((unsigned char)(v1164));
    }
    v1178 = (__int64)((__int64)&v_lh0);
    BSFixedString_dtor((__int64)(v1178));
    v1192 = (__int64)(v1023);
    v1197 = (unsigned char)BSScript_Variable_Cleanup((__int64)(v1192));
    v1209 = (unsigned char)((unsigned char)1);
    return (unsigned char)(v1209);
}
}   // namespace ns_GameScript_latentMem_ScriptObject_CallFunction

// @f4 0x1413d69b0
namespace ns_BGSScriptObjectBindings_lambda_0b964dbe_operator_call {
struct Holder
{
    void* unknown000;
    void* unknown008;
};

void BSScript_ArrayWrapper_GetArrayCopy(void* first, void* second, void* third);

bool BGSScriptObjectBindings_lambda_0b964dbe_operator_call(Holder* holder, void* value)
{
    BSScript_ArrayWrapper_GetArrayCopy(holder->unknown000, value, holder->unknown008);
    return true;
}
}   // namespace ns_BGSScriptObjectBindings_lambda_0b964dbe_operator_call

// @f4 0x1413d6bf0
namespace ns_BGSScriptObjectBindings_lambda_6b0764d4_operator_call {
struct Holder
{
    void* unknown000;
    void* unknown008;
};

void BSScript_ArrayWrapper_GetArrayCopy(void* first, void* second, void* third);

bool BGSScriptObjectBindings_lambda_6b0764d4_operator_call(Holder* holder, void* value)
{
    BSScript_ArrayWrapper_GetArrayCopy(holder->unknown000, value, holder->unknown008);
    return true;
}
}   // namespace ns_BGSScriptObjectBindings_lambda_6b0764d4_operator_call

// @f4 0x1413d6c30
namespace ns_BGSScriptObjectBindings_lambda_9581e4b0_operator_call {
struct BSFixedString {
    const char* data;
};

struct Object {
    void* first;
    void* second;
};

struct Frame {
    char message[0x400];
    const char* volatile data;
    volatile uint32_t len;
    uint32_t reserved;
    char name[0x400];
};

void BSScript_Object_CastToString(void* a, void* buf, int size, int flag);
const char* BSFixedString_QString(void* a);
void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(void* out, const char* fmt, const char* name, void* extra);
BSFixedString* BSFixedString_operator_shl(BSFixedString* self, const char* str);

extern const char str_Failed_to_call_member_function_s_on_s_fu[];
extern const char str_empty[];

void BGSScriptObjectBindings_lambda_9581e4b0_operator_call(Object* obj, BSFixedString* out)
{
    Frame f;
    BSScript_Object_CastToString(obj->first, f.name, 0x400, 0);
    f.data = 0;
    f.len = 0;
    const char* fn = BSFixedString_QString(obj->second);
    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(f.message, str_Failed_to_call_member_function_s_on_s_fu, fn, f.name);
    const char* value = f.data;
    BSFixedString_operator_shl(out, value ? value : str_empty);
}
}   // namespace ns_BGSScriptObjectBindings_lambda_9581e4b0_operator_call

// @f4 0x1413d6cd0
namespace ns_GameScript_mem_ScriptObject_CancelTimer {
extern void* BSTSingletonSDMBase_pinstanceS_TimerEventHandler;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void BSScript_Object_IncRef(void* object);
int BSScript_Object_DecRef(void* object);
void BSScript_Object_dtor(void* object);
void GameScript_TimerEventHandler_CancelTimer(void* handler, unsigned int timerID, void** object);
void MemoryManager_UpdateInitState(char* manager, int* state);
void MemoryManager_Deallocate(char* manager, void* memory, bool release);

// Papyrus native body: cancels a timer through the timer handler and drops the object references it took.
void GameScript_mem_ScriptObject_CancelTimer(void* virtualMachine, unsigned int stackId, void* self, int timerID)
{
    void* object = self;
    if (object != nullptr) {
        BSScript_Object_IncRef(object);
    }
    GameScript_TimerEventHandler_CancelTimer(BSTSingletonSDMBase_pinstanceS_TimerEventHandler, timerID, &object);
    void* heldObject = object;
    if (heldObject != nullptr) {
        if (BSScript_Object_DecRef(heldObject) == 0) {
            BSScript_Object_dtor(heldObject);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, heldObject, false);
        }
    }
}
}   // namespace ns_GameScript_mem_ScriptObject_CancelTimer

// @f4 0x1413d6d60
namespace ns_GameScript_mem_ScriptObject_CancelTimerGameTime {
extern void* BSTSingletonSDMBase_pinstanceS_TimerEventHandler;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void BSScript_Object_IncRef(void* object);
int BSScript_Object_DecRef(void* object);
void BSScript_Object_dtor(void* object);
void GameScript_TimerEventHandler_CancelGameTimeTimer(void* handler, unsigned int timerID, void** object);
void MemoryManager_UpdateInitState(char* manager, int* state);
void MemoryManager_Deallocate(char* manager, void* memory, bool release);

// Papyrus native body: cancels a timer through the timer handler and drops the object references it took.
void GameScript_mem_ScriptObject_CancelTimerGameTime(void* virtualMachine, unsigned int stackId, void* self, int timerID)
{
    void* object = self;
    if (object != nullptr) {
        BSScript_Object_IncRef(object);
    }
    GameScript_TimerEventHandler_CancelGameTimeTimer(BSTSingletonSDMBase_pinstanceS_TimerEventHandler, timerID, &object);
    void* heldObject = object;
    if (heldObject != nullptr) {
        if (BSScript_Object_DecRef(heldObject) == 0) {
            BSScript_Object_dtor(heldObject);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, heldObject, false);
        }
    }
}
}   // namespace ns_GameScript_mem_ScriptObject_CancelTimerGameTime

// @f4 0x1413d6f80
namespace ns_GameScript_latentMem_ScriptObject_GetPropertyValue {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState) throw();

// The engine's heap, set up on first use.
inline MemoryManager* GetMemoryManager() throw()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

// A pooled, shared string.  src: modding community
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other) throw();
    ~BSFixedString() throw();

    void* data;
};

class ScriptObject;
void BSScript_Object_IncRef(ScriptObject* object) throw();
uint32_t BSScript_Object_DecRef(ScriptObject* object) throw();
void BSScript_Object_dtor(ScriptObject* object) throw();

// A script object that is counted and freed through the engine's heap.
class ScriptObject {
public:
    ~ScriptObject() throw() { BSScript_Object_dtor(this); }

    void IncRef() throw() { BSScript_Object_IncRef(this); }
    uint32_t DecRef() throw() { return BSScript_Object_DecRef(this); }

    void operator delete(void* memory) throw() { GetMemoryManager()->Deallocate(memory, false); }
};

// Holds one reference to a script object.
struct ScriptObjectPointer {
    ScriptObjectPointer(ScriptObject* object) throw() : object(object)
    {
        if (this->object) {
            this->object->IncRef();
        }
    }
    ~ScriptObjectPointer() throw()
    {
        ScriptObject* current = object;
        if (current && current->DecRef() == 0) {
            delete current;
        }
    }

    ScriptObject* object;
};

struct ScriptHandler;
struct VirtualMachine;
void GameVM_GetPropertyValueLatent(ScriptHandler* handler, ScriptObjectPointer* object, const BSFixedString* name, uint32_t stackId) throw();

extern ScriptHandler* BSTSingletonSDMBase_pinstanceS_GameVM;

// Hands the object and the name to the script handler for the given stack; always succeeds.
bool GameScript_latentMem_ScriptObject_GetPropertyValue(VirtualMachine* machine, uint32_t stackId, ScriptObject* object, const BSFixedString& name)
{
    BSFixedString nameCopy(name);
    ScriptObjectPointer pointer(object);
    GameVM_GetPropertyValueLatent(BSTSingletonSDMBase_pinstanceS_GameVM, &pointer, &nameCopy, stackId);
    return true;
}
}   // namespace ns_GameScript_latentMem_ScriptObject_GetPropertyValue

// @f4 0x1413d7030
namespace ns_GameScript_mem_ScriptObject_IsBoundGameObjectAvailable {
struct Sink {
    virtual void Vfunc0();
    virtual void Vfunc1();
    virtual void Vfunc2();
    virtual void Vfunc3();
    virtual void* Accept(void* value);
};

struct Provider {
    virtual void Vfunc0();
    virtual void Vfunc1();
    virtual void Vfunc2();
    virtual void Vfunc3();
    virtual void Vfunc4();
    virtual void Vfunc5();
    virtual void Vfunc6();
    virtual void Vfunc7();
    virtual void Vfunc8();
    virtual void Vfunc9();
    virtual void Vfunc10();
    virtual void Vfunc11();
    virtual void Vfunc12();
    virtual void Vfunc13();
    virtual void Vfunc14();
    virtual void Vfunc15();
    virtual void Vfunc16();
    virtual void Vfunc17();
    virtual void Vfunc18();
    virtual void Vfunc19();
    virtual void Vfunc20();
    virtual void Vfunc21();
    virtual void Vfunc22();
    virtual void Vfunc23();
    virtual void Vfunc24();
    virtual void Vfunc25();
    virtual void Vfunc26();
    virtual void Vfunc27();
    virtual void Vfunc28();
    virtual void Vfunc29();
    virtual void Vfunc30();
    virtual void Vfunc31();
    virtual void Vfunc32();
    virtual void Vfunc33();
    virtual void Vfunc34();
    virtual void Vfunc35();
    virtual void Vfunc36();
    virtual void Vfunc37();
    virtual void Vfunc38();
    virtual void Vfunc39();
    virtual void Vfunc40();
    virtual void Vfunc41();
    virtual void Vfunc42();
    virtual void Vfunc43();
    virtual void Vfunc44();
    virtual void Vfunc45();
    virtual void Vfunc46();
    virtual void Vfunc47();
    virtual void Vfunc48();
    virtual void Vfunc49();
    virtual void Vfunc50();
    virtual Sink* GetSink();
};

void* BSScript_Object_GetHandle(void* key);

void* GameScript_mem_ScriptObject_IsBoundGameObjectAvailable(Provider* self, void* unused, void* key)
{
    Sink* sink = self->GetSink();
    return sink->Accept(BSScript_Object_GetHandle(key));
}
}   // namespace ns_GameScript_mem_ScriptObject_IsBoundGameObjectAvailable

// @f4 0x1413d8440
namespace ns_GameScript_mem_ScriptObject_RegisterForMagicEffectApplyEvent {
extern const unsigned char BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
extern const char str_is_not_a_valid_magic_effect_apply_effect[];
extern const char str_is_not_a_valid_magic_effect_apply_caster[];
extern const char str_is_not_a_valid_magic_effect_apply_target[];
extern const char str_Cannot_register_unbound_script_to_receiv_6[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_CombatEventHandler;
extern unsigned __int64 BSScript_Object_pHandlePolicy;

// Vtable layout of the script object handle policy: EmptyHandle is slot 6.
struct IObjectHandlePolicy
{
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual unsigned __int64 EmptyHandle() = 0;
};

struct CachedErrorMessage
{
    void *vftable;
    const char *text;
};

struct ErrorLocals
{
    CachedErrorMessage msg;
    __int64 fixedString;
};

struct IVirtualMachine
{
    virtual void a0() = 0;
    virtual void a1() = 0;
    virtual void a2() = 0;
    virtual void a3() = 0;
    virtual void a4() = 0;
    virtual void a5() = 0;
    virtual void a6() = 0;
    virtual void a7() = 0;
    virtual void a8() = 0;
    virtual void a9() = 0;
    virtual void a10() = 0;
    virtual void a11() = 0;
    virtual void a12() = 0;
    virtual void a13() = 0;
    virtual void a14() = 0;
    virtual void a15() = 0;
    virtual void a16() = 0;
    virtual void a17() = 0;
    virtual void a18() = 0;
    virtual void a19() = 0;
    virtual void a20() = 0;
    virtual void a21() = 0;
    virtual void a22() = 0;
    virtual void a23() = 0;
    virtual void a24() = 0;
    virtual void a25() = 0;
    virtual void a26() = 0;
    virtual void a27() = 0;
    virtual void a28() = 0;
    virtual void a29() = 0;
    virtual void a30() = 0;
    virtual void a31() = 0;
    virtual void a32() = 0;
    virtual void a33() = 0;
    virtual void a34() = 0;
    virtual void a35() = 0;
    virtual void a36() = 0;
    virtual void a37() = 0;
    virtual void a38() = 0;
    virtual void a39() = 0;
    virtual void a40() = 0;
    virtual void a41() = 0;
    virtual void a42() = 0;
    virtual void a43() = 0;
    virtual void a44() = 0;
    virtual void a45() = 0;
    virtual void a46() = 0;
    virtual void a47() = 0;
    virtual void a48() = 0;
    virtual void a49() = 0;
    virtual void a50() = 0;
    virtual IObjectHandlePolicy *GetObjectHandlePolicy() = 0;
    virtual void b52() = 0;
    virtual void b53() = 0;
    virtual void b54() = 0;
    virtual void b55() = 0;
    virtual void b56() = 0;
    virtual void b57() = 0;
    virtual void b58() = 0;
    virtual void b59() = 0;
    virtual void PostCachedErrorToLogger(CachedErrorMessage *msg, unsigned int auiStackID, int severity) = 0;
};

struct SmartObjectPtr
{
    void *pPtr;
};

struct BSScriptObject;
struct TESForm;
struct CombatEventHandler;

unsigned __int64 BSScript_Object_GetHandle(BSScriptObject *);
void BSScript_Object_IncRef(BSScriptObject *);
int BSScript_Object_DecRef(BSScriptObject *);
void BSScript_Object_dtor(BSScriptObject *);
void GameScript_CombatEventHandler_RegisterForMagicEffectApplyEvent(CombatEventHandler *, SmartObjectPtr *, unsigned __int64, unsigned __int64, TESForm *, bool);
bool GameScript_CombatEventHandler_ValidMagicEffectApplyTarget(CombatEventHandler *, unsigned __int64);
bool GameScript_CombatEventHandler_ValidMagicEffectApplyCasterFilter(CombatEventHandler *, unsigned __int64);
bool GameScript_CombatEventHandler_ValidMagicEffectApplyEffectFilter(CombatEventHandler *, TESForm *);
void GameScript_LogFormError_TESForm(TESForm *, const char *, IVirtualMachine *, unsigned int, int);
void GameScript_LogHandleError(unsigned __int64, const char *, IVirtualMachine *, unsigned int, int);
void MemoryManager_Deallocate(void *, BSScriptObject *, int);
void MemoryManager_UpdateInitState(void *, void *);
void BSFixedString_ctor(void *);
void BSFixedString_dtor(void *);
void BSScript_ICachedErrorMessage_ctor(void *);
void BSScript_ICachedErrorMessage_dtor(void *);

// GameScript_mem_ScriptObject_RegisterForMagicEffectApplyEvent  // src: PDB 1.10.155 GameScript::`anonymous namespace'::mem_ScriptObject_RegisterForMagicEffectApplyEvent
void GameScript_mem_ScriptObject_RegisterForMagicEffectApplyEvent(IVirtualMachine *apVM, unsigned int auiStackID, BSScriptObject *apSelf,
                   BSScriptObject *arg1, BSScriptObject *arg2, TESForm *arg3, bool arg4)
{
    BSScriptObject *pPtr;
    unsigned __int64 casterHandle;
    IObjectHandlePolicy *vmPolicy;
    ErrorLocals errorLocals;
    unsigned __int64 emptyHandle;
    SmartObjectPtr apObject;
    int stackID = auiStackID;
    CombatEventHandler *instance;
    unsigned __int64 targetHandle;

    emptyHandle = ((IObjectHandlePolicy *)BSScript_Object_pHandlePolicy)->EmptyHandle();
    if (BSScript_Object_GetHandle(apSelf) != emptyHandle)
    {
        vmPolicy = apVM->GetObjectHandlePolicy();
        unsigned __int64 baseHandle = vmPolicy->EmptyHandle();
        targetHandle = arg1 ? BSScript_Object_GetHandle(arg1) : baseHandle;
        casterHandle = baseHandle;
        if (arg2)
            casterHandle = BSScript_Object_GetHandle(arg2);

        instance = (CombatEventHandler *)BSTSingletonSDMBase_pinstanceS_CombatEventHandler;
        if (GameScript_CombatEventHandler_ValidMagicEffectApplyTarget(instance, targetHandle))
        {
            if (GameScript_CombatEventHandler_ValidMagicEffectApplyCasterFilter(instance, casterHandle))
            {
                if (GameScript_CombatEventHandler_ValidMagicEffectApplyEffectFilter(instance, arg3))
                {
                    apObject.pPtr = apSelf;
                    if (apSelf)
                        BSScript_Object_IncRef(apSelf);
                    GameScript_CombatEventHandler_RegisterForMagicEffectApplyEvent(instance, &apObject, targetHandle, casterHandle, arg3, arg4);
                    pPtr = (BSScriptObject *)apObject.pPtr;
                    if (pPtr && BSScript_Object_DecRef(pPtr) == 0)
                    {
                        BSScript_Object_dtor(pPtr);
                        if (MemoryManager_Instance_uiinitFence != 2)
                            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, pPtr, 0);
                    }
                }
                else
                {
                    GameScript_LogFormError_TESForm(arg3, str_is_not_a_valid_magic_effect_apply_effect, apVM, stackID, 2);
                }
            }
            else
            {
                GameScript_LogHandleError(casterHandle, str_is_not_a_valid_magic_effect_apply_caster, apVM, stackID, 2);
            }
        }
        else
        {
            GameScript_LogHandleError(targetHandle, str_is_not_a_valid_magic_effect_apply_target, apVM, stackID, 2);
        }
    }
    else
    {
        BSScript_ICachedErrorMessage_ctor(&errorLocals.msg);
        errorLocals.msg.vftable = (void *)&BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        errorLocals.msg.text = str_Cannot_register_unbound_script_to_receiv_6;
        BSFixedString_ctor(&errorLocals.fixedString);
        apVM->PostCachedErrorToLogger(&errorLocals.msg, stackID, 2);
        BSFixedString_dtor(&errorLocals.fixedString);
        BSScript_ICachedErrorMessage_dtor(&errorLocals.msg);
    }
}
}   // namespace ns_GameScript_mem_ScriptObject_RegisterForMagicEffectApplyEvent

// @f4 0x1413d8bb0
namespace ns_GameScript_mem_ScriptObject_RegisterForRadiationDamageEvent {
struct Object
{
    virtual void* vf0();
    virtual void* vf1();
    virtual void* vf2();
    virtual void* vf3();
    virtual void* vf4();
    virtual void* vf5();
    virtual void* vf6();
    virtual void* vf7();
    virtual void* vf8();
    virtual void* vf9();
    virtual void* vf10();
    virtual void* vf11();
    virtual void* vf12();
    virtual void* vf13();
    virtual void* vf14();
    virtual void* vf15();
    virtual void* vf16();
    virtual void* vf17();
    virtual void* vf18();
    virtual void* vf19();
    virtual void* vf20();
    virtual void* vf21();
    virtual void* vf22();
    virtual void* vf23();
    virtual void* vf24();
    virtual void* vf25();
    virtual void* vf26();
    virtual void* vf27();
    virtual void* vf28();
    virtual void* vf29();
    virtual void* vf30();
    virtual void* vf31();
    virtual void* vf32();
    virtual void* vf33();
    virtual void* vf34();
    virtual void* vf35();
    virtual void* vf36();
    virtual void* vf37();
    virtual void* vf38();
    virtual void* vf39();
    virtual void* vf40();
    virtual void* vf41();
    virtual void* vf42();
    virtual void* vf43();
    virtual void* vf44();
    virtual void* vf45();
    virtual void* vf46();
    virtual void* vf47();
    virtual void* vf48();
    virtual void* vf49();
    virtual void* vf50();
    virtual void* vf51();
    virtual void* vf52();
    virtual void* vf53();
    virtual void* vf54();
    virtual void* vf55();
    virtual void* vf56();
    virtual void* vf57();
    virtual void* vf58();
    virtual void* vf59();
    virtual void* vf60(void*, uint32_t, uint32_t);
    virtual void* vf61();
    virtual void* vf62();
    virtual void* vf63();
    virtual void* vf64();
    virtual void* vf65();
    virtual void* vf66();
    virtual void* vf67();
    virtual void* vf68();
    virtual void* vf69();
    virtual void* vf70();
    virtual void* vf71();
    virtual void* vf72();
    virtual void* vf73();
    virtual void* vf74();
    virtual void* vf75();
    virtual void* vf76();
    virtual void* vf77();
    virtual void* vf78();
    virtual void* vf79();
    virtual void* vf80();
    virtual void* vf81();
    virtual void* vf82();
    virtual void* vf83();
    virtual void* vf84();
    virtual void* vf85();
    virtual void* vf86();
    virtual void* vf87();
    virtual void* vf88();
    virtual void* vf89();
    virtual void* vf90();
    virtual void* vf91();
    virtual void* vf92();
    virtual void* vf93();
    virtual void* vf94();
    virtual void* vf95();
    virtual void* vf96();
    virtual void* vf97();
    virtual void* vf98();
    virtual void* vf99();
    virtual void* vf100();
    virtual void* vf101();
    virtual void* vf102();
    virtual void* vf103();
    virtual void* vf104();
    virtual void* vf105();
    virtual void* vf106();
    virtual void* vf107();
    virtual void* vf108();
    virtual void* vf109();
    virtual void* vf110();
    virtual void* vf111();
    virtual void* vf112();
    virtual void* vf113();
    virtual void* vf114();
    virtual void* vf115();
    virtual void* vf116();
    virtual void* vf117();
    virtual void* vf118();
    virtual void* vf119();
    virtual void* vf120();
};

struct CachedErrorMessage
{
    void* vtable;
    const char* message;
    void* fixedString;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned char BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_CombatEventHandler;
extern void* BSScript_Object_pHandlePolicy;
void GameScript_CombatEventHandler_RegisterForRadiationDamageEvent(void*, void**, void*);
bool GameScript_CombatEventHandler_ValidRadiationDamageTarget(void*, uint64_t);
void GameScript_LogHandleError(uint64_t, const char*, Object*, uint32_t, uint32_t);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_ctor(void*);
void BSFixedString_dtor(void*);
void BSScript_Object_dtor(void*);
uint64_t BSScript_Object_GetHandle(Object*);
void BSScript_Object_IncRef(Object*);
uint32_t BSScript_Object_DecRef(Object*);
void BSScript_ICachedErrorMessage_ctor(void*) throw();
void BSScript_ICachedErrorMessage_dtor(void*);

static inline void FreeObject(Object* object)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
}

void GameScript_mem_ScriptObject_RegisterForRadiationDamageEvent(Object* apVM, uint32_t auiStackID, Object* apSelf, Object* arg1)
{
    Object* vm = (Object*)BSScript_Object_pHandlePolicy;
    uint64_t handle = (uint64_t)vm->vf6();
    uint64_t selfHandle = BSScript_Object_GetHandle(apSelf);
    if (selfHandle != handle)
    {
        Object* target = (Object*)apVM->vf51();
        handle = (uint64_t)target->vf6();
        if (arg1 != 0)
        {
            handle = BSScript_Object_GetHandle(arg1);
        }
        void* logger = BSTSingletonSDMBase_pinstanceS_CombatEventHandler;
        if (GameScript_CombatEventHandler_ValidRadiationDamageTarget(logger, handle) != false)
        {
            Object* updateTarget = apSelf;
            if (apSelf != 0)
            {
                BSScript_Object_IncRef(apSelf);
            }
            GameScript_CombatEventHandler_RegisterForRadiationDamageEvent(logger, (void**)&updateTarget, (void*)handle);
            Object* old = updateTarget;
            if (old != 0)
            {
                if (BSScript_Object_DecRef(old) == 0)
                {
                    BSScript_Object_dtor(old);
                    FreeObject(old);
                }
            }
        }
        else
        {
            GameScript_LogHandleError(handle, "is not a valid radiation damage target", apVM, auiStackID, 2);
        }
    }
    else
    {
        CachedErrorMessage message;
        BSScript_ICachedErrorMessage_ctor(&message);
        message.vtable = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        message.message = "Cannot register unbound script to receive radiation damage events";
        BSFixedString_ctor(&message.fixedString);
        apVM->vf60(&message, auiStackID, 2);
        BSFixedString_dtor(&message.fixedString);
        BSScript_ICachedErrorMessage_dtor(&message);
    }
}
}   // namespace ns_GameScript_mem_ScriptObject_RegisterForRadiationDamageEvent

// @f4 0x1413d9140
namespace ns_BGSScriptObjectBindings_lambda_87513c01_operator_call {
// Returns the printable name of the object.  src: reasoned name
extern "C" const char* BSFixedString_QString(void* object);
// printf-style formatter for the stack string type.  src: reasoned name
extern "C" int BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(void* string, const char* format, ...);

// Empty string used when the formatted value has no buffer.  src: reasoned name
extern "C" const char str_empty[];

// Fixed-capacity string with a 0x400-byte inline buffer.  src: reasoned name
struct FixedString {
    char data[0x400];       // +0
    const char* ptr;        // +0x400
    uint16_t len;           // +0x408
    uint16_t capacity;      // +0x40a
};

// Engine fixed string.  src: reasoned name
class BSFixedString {
public:
    BSFixedString& operator=(const char* text);
};

// Logs an invalid stat registration and forwards the message.  src: reasoned name
BSFixedString& BGSScriptObjectBindings_lambda_87513c01_operator_call(void** arg1, BSFixedString* out)
{
    void* object = *arg1;

    FixedString text;
    text.ptr = 0;
    text.len = 0;
    text.capacity = 0;

    const char* name = BSFixedString_QString(object);
    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&text, "\"%s\" is not a valid stat, registration ignored", name);

    const char* message = text.ptr ? text.ptr : str_empty;
    return *out = message;
}
}   // namespace ns_BGSScriptObjectBindings_lambda_87513c01_operator_call

// @f4 0x1413d91b0
namespace ns_GameScript_mem_ScriptObject_RegisterForTutorialEvent {
// src: PC_PDB_2019 0x1413d91b0

struct Unknown;
struct Manager;
struct Name;
struct ScriptObject;
struct ResultHolder;

extern "C" void BSScript_ICachedErrorMessage_ctor(void* message);
extern "C" void BSScript_ICachedErrorMessage_dtor(void* message);
extern "C" void BSFixedString_ctor(void* name);
extern "C" void BSFixedString_dtor(void* name);
extern "C" void BSFixedString_ctor_char(void* name, const char* text);
extern "C" void atexit_atonexit(void* registry);
extern "C" void MemoryManager_UpdateInitState(void* heap, int* state);
extern "C" void MemoryManager_Deallocate(void* heap, void* object, int mode);
extern "C" void* BSScript_Object_GetHandle(Unknown* source);
extern "C" void BSScript_Object_IncRef(Unknown* source);
extern "C" int BSScript_Object_DecRef(Unknown* object);
extern "C" void BSScript_Object_dtor(Unknown* object);
extern "C" void GameScript_MenuEventHandler_RegisterForTutorialEvent(void* manager, ResultHolder* result, Name* name);
extern "C" void BSScript_IVirtualMachine_PostErrorToLogger_char_69(ScriptObject* object, const char* text, int index, int mode);

struct Manager {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void* unk30() = 0;
};

struct Name {
    const char* text;
};

struct ScriptObject {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual void unk80() = 0;
    virtual void unk88() = 0;
    virtual void unk90() = 0;
    virtual void unk98() = 0;
    virtual void unka0() = 0;
    virtual void unka8() = 0;
    virtual void unkb0() = 0;
    virtual void unkb8() = 0;
    virtual void unkc0() = 0;
    virtual void unkc8() = 0;
    virtual void unkd0() = 0;
    virtual void unkd8() = 0;
    virtual void unke0() = 0;
    virtual void unke8() = 0;
    virtual void unkf0() = 0;
    virtual void unkf8() = 0;
    virtual void unk100() = 0;
    virtual void unk108() = 0;
    virtual void unk110() = 0;
    virtual void unk118() = 0;
    virtual void unk120() = 0;
    virtual void unk128() = 0;
    virtual void unk130() = 0;
    virtual void unk138() = 0;
    virtual void unk140() = 0;
    virtual void unk148() = 0;
    virtual void unk150() = 0;
    virtual void unk158() = 0;
    virtual void unk160() = 0;
    virtual void unk168() = 0;
    virtual void unk170() = 0;
    virtual void unk178() = 0;
    virtual void unk180() = 0;
    virtual void unk188() = 0;
    virtual void unk190() = 0;
    virtual void unk198() = 0;
    virtual void unk1a0() = 0;
    virtual void unk1a8() = 0;
    virtual void unk1b0() = 0;
    virtual void unk1b8() = 0;
    virtual void unk1c0() = 0;
    virtual void unk1c8() = 0;
    virtual void unk1d0() = 0;
    virtual void unk1d8() = 0;
    virtual void unk1e0(void* message, int index, int mode) = 0;
};

struct ErrorPath {
    void* vtable;
    const char* text;
    const char* labelText;
};
struct ErrorMessage {
    void* vtable;
    const char* text;

    ErrorMessage() { BSScript_ICachedErrorMessage_ctor(this); }
    ~ErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }
};

struct LocalName {
    const char* text;

    LocalName() { BSFixedString_ctor(this); }
    ~LocalName() { BSFixedString_dtor(this); }
};

struct ResultHolder {
    Unknown* object;

    ResultHolder(Unknown* value) : object(value) {}
};

extern Manager* BSScript_Object_pHandlePolicy;
extern Name BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern char str_empty;
extern char str_Cannot_register_unbound_script_to_receiv_12;
extern char str_Cannot_register_script_to_receive_tutori;
extern uint8_t atexit_BSFixedString_QEmptyString_empty;
extern void* BSTSingletonSDMBase_pinstanceS_MenuEventHandler;
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_char_vftable[];

void GameScript_mem_ScriptObject_RegisterForTutorialEvent(ScriptObject* object, int index, Unknown* source, Name* name)
{
    void* expected = BSScript_Object_pHandlePolicy->unk30();
    void* actual = BSScript_Object_GetHandle(source);

    if (actual == expected)
    {
        ErrorPath path;
        BSScript_ICachedErrorMessage_ctor(&path);
        path.vtable = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        path.text = &str_Cannot_register_unbound_script_to_receiv_12;
        BSFixedString_ctor(&path.labelText);

        object->unk1e0(&path, index, 2);
        BSFixedString_dtor(&path.labelText);
        BSScript_ICachedErrorMessage_dtor(&path);
        return;
    }

    uint32_t flags = BSFixedString_QEmptyString_local_static_guard;
    if (!(flags & 1))
    {
        BSFixedString_QEmptyString_local_static_guard = flags | 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(&atexit_BSFixedString_QEmptyString_empty);
    }

    if (name->text == BSFixedString_QEmptyString_empty.text)
    {
        BSScript_IVirtualMachine_PostErrorToLogger_char_69(object, &str_Cannot_register_script_to_receive_tutori, index, 2);
        return;
    }

    ResultHolder result(source);
    if (source)
        BSScript_Object_IncRef(source);

    GameScript_MenuEventHandler_RegisterForTutorialEvent(BSTSingletonSDMBase_pinstanceS_MenuEventHandler, &result, name);

    Unknown* created = result.object;
    if (created && !BSScript_Object_DecRef(created))
    {
        BSScript_Object_dtor(created);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, created, 0);
    }
}
}   // namespace ns_GameScript_mem_ScriptObject_RegisterForTutorialEvent

// @f4 0x1413d93d0
namespace ns_GameScript_mem_ScriptObject_RemoveInventoryEventFilter {
// Global lookup table and diagnostic-report state.
extern void* BSTSingletonSDMBase_pinstanceS_InventoryEventHandler;
extern int   MemoryManager_Instance_uiinitFence;
extern char  MemoryManager_Instance_cbuffer;

// Object lifetime helpers, table lookup, and diagnostic reporting.
void BSScript_Object_IncRef(void* object);
int  BSScript_Object_DecRef(void* object);
void BSScript_Object_dtor(void* object);
void GameScript_InventoryEventHandler_RemoveInventoryEventFilter(void* table, void** out, void* arg);
void MemoryManager_UpdateInitState(void* report, void* state);
void MemoryManager_Deallocate(void* report, void* object, int flags);

// Resolve an object through the global table; release it and report a
// diagnostic when the resolved object is no longer valid.
void GameScript_mem_ScriptObject_RemoveInventoryEventFilter(void* arg1, void* arg2, void* object, void* arg4)
{
    void* found = object;
    void** slot = &found;
    if (found) BSScript_Object_IncRef(found);
    GameScript_InventoryEventHandler_RemoveInventoryEventFilter(BSTSingletonSDMBase_pinstanceS_InventoryEventHandler, slot, arg4);
    void* result = *slot;
    if (result) {
        if (!BSScript_Object_DecRef(result)) {
            BSScript_Object_dtor(result);
            if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, result, 0);
        }
    }
}
}   // namespace ns_GameScript_mem_ScriptObject_RemoveInventoryEventFilter

// @f4 0x1413d9590
namespace ns_GameScript_latentMem_ScriptObject_SetPropertyValue {
// A reference-counted handle that pins an engine object for the duration of the operation.  src: reasoned name
struct SmartHandle {
    void* object;
};

class Resource;
class HandleSource;

void BSFixedString_ctor_2(SmartHandle* dest, HandleSource* src);
void BSFixedString_dtor(SmartHandle* handle);
void GameVM_SetPropertyValueLatent(void* manager, Resource** resource, SmartHandle* handle, void* owner, uint32_t flags);
void BSScript_Object_IncRef(Resource* resource);
int32_t BSScript_Object_DecRef(Resource* resource);
void BSScript_Object_dtor(Resource* resource);
void BSScript_Variable_Cleanup(void* object);
void MemoryManager_Deallocate(void* heap, void* block, uint32_t flags);
void MemoryManager_UpdateInitState(void* heap, const void* level);

extern void* BSTSingletonSDMBase_pinstanceS_GameVM;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern int32_t MemoryManager_Instance_uiinitFence;

// Returns a block to the engine heap (the debug check reports an unexpected heap state first).  src: reasoned name
inline void FreeBlock(void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, block, 0);
}

// Loads a resource through the manager and tears it down when it cannot be unlocked.  src: reasoned name
bool ReleaseResource(void* self, uint32_t flags, Resource* resource, HandleSource* source, void* owner)
{
    {
        SmartHandle handle;
        BSFixedString_ctor_2(&handle, source);
        Resource* found = resource;
        if (found)
            BSScript_Object_IncRef(found);
        GameVM_SetPropertyValueLatent(BSTSingletonSDMBase_pinstanceS_GameVM, &found, &handle, owner, flags);
        Resource* check = found;
        if (check && !BSScript_Object_DecRef(check)) {
            BSScript_Object_dtor(check);
            FreeBlock(check);
        }
        BSFixedString_dtor(&handle);
    }
    BSScript_Variable_Cleanup(owner);
    return true;
}
}   // namespace ns_GameScript_latentMem_ScriptObject_SetPropertyValue

// @f4 0x1413d9800
namespace ns_BGSScriptObjectBindings_lambda_ef55d7a0_operator_call {
class BSFixedString;

class BSScriptObjectBindingsLambda
{
public:
    void operator()(void* arError);
};

struct LambdaContext
{
    void* object;
    BSFixedString* objectName;
};

struct BSStringBuffer
{
    char text[1024];
    const char* result;
    int pad428;
};

extern char str_Failed_to_set_property_s_on_s_the_name_m[];
extern char str_empty[];

void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(void* buffer, const char* format, const char* value, const char* fallback);
const char* BSFixedString_QString(BSFixedString* setting);
void BSFixedString_operator_shl(void* error, const char* value);
void BSScript_Object_CastToString(void* object, char* buffer, unsigned int length, bool flag);

// src: PC_PDB_2019 0x1413d9800
void BSScriptObjectBindingsLambda::operator()(void* arError)
{
    LambdaContext* context = (LambdaContext*)this;
    char objectBuffer[1024];
    BSStringBuffer buffer;

    BSScript_Object_CastToString(context->object, objectBuffer, 0x400, false);
    buffer.result = nullptr;
    buffer.pad428 = 0;
    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&buffer, str_Failed_to_set_property_s_on_s_the_name_m, BSFixedString_QString(context->objectName), objectBuffer);
    BSFixedString_operator_shl(arError, buffer.result != nullptr ? buffer.result : str_empty);
}
}   // namespace ns_BGSScriptObjectBindings_lambda_ef55d7a0_operator_call

// @f4 0x1413d99f0
namespace ns_GameScript_mem_ScriptObject_StartTimerGameTime {
// src: PDB 1.10.155 (function purpose/layout)
struct BSScript_IVirtualMachine;
struct BSScript_Object;

// src: PDB 1.10.155
struct BSScript_ICachedErrorMessage {
    void** vtable;
    const char* stringData;
};

// src: PDB 1.10.155
struct BSFixedString {
    unsigned __int64 data;
};

// src: PDB 1.10.155
struct BSTSmartPointer_BSScript_Object {
    BSScript_Object* pPtr;
};

extern const unsigned char BSScript_Internal_CachedErrorMessageImpl_char_vftable[];  // vtable
extern const char str_Unbound_scripts_cannot_start_timers[];           // "Unbound scripts cannot start timers"
extern unsigned char MemoryManager_Instance_cbuffer[];        // MemoryManager singleton buffer
extern unsigned MemoryManager_Instance_uiinitFence;               // MemoryManager init fence
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_TimerEventHandler;       // TimerEventHandler singleton
extern unsigned __int64 BSScript_Object_pHandlePolicy;       // BSScript::Object::pHandlePolicy

extern "C" unsigned __int64 BSScript_Object_GetHandle(BSScript_Object* apSelf); // src: PDB 1.10.155 BSScript::Object::GetHandle
extern "C" void BSScript_Object_IncRef(BSScript_Object* apSelf);             // src: PDB 1.10.155 BSScript::Object::IncRef
extern "C" int BSScript_Object_DecRef(BSScript_Object* apSelf);              // src: PDB 1.10.155 BSScript::Object::DecRef
extern "C" void BSScript_Object_dtor(BSScript_Object* apSelf);             // src: PDB 1.10.155 BSScript::Object::~Object
extern "C" void BSScript_ICachedErrorMessage_ctor(BSScript_ICachedErrorMessage* apThis); // src: PDB 1.10.155 BSScript::ICachedErrorMessage::ICachedErrorMessage
extern "C" void BSScript_ICachedErrorMessage_dtor(BSScript_ICachedErrorMessage* apThis); // src: PDB 1.10.155 BSScript::ICachedErrorMessage::~ICachedErrorMessage
extern "C" void BSFixedString_ctor(BSFixedString* apThis);                 // src: PDB 1.10.155 BSFixedString::BSFixedString
extern "C" void BSFixedString_dtor(BSFixedString* apThis);                 // src: PDB 1.10.155 BSFixedString::~BSFixedString
extern "C" void GameScript_TimerEventHandler_StartGameTimeTimer(void* apSingleton, float afDuration, unsigned int auiFlags, BSTSmartPointer_BSScript_Object* apObject); // src: PDB 1.10.155 GameScript::TimerEventHandler::StartGameTimeTimer
extern "C" void MemoryManager_UpdateInitState(char* apInitialized, unsigned* apInitFence); // src: PDB 1.10.155 MemoryManager::UpdateInitState
extern "C" void MemoryManager_Deallocate(void* apBuffer, void* apPtr, unsigned int abFlag); // src: PDB 1.10.155 MemoryManager::Deallocate

struct Locals {
    BSTSmartPointer_BSScript_Object apObject; // +0x20
    BSScript_ICachedErrorMessage v12;         // +0x28
    BSFixedString v14;                        // +0x38
};

// src: PDB 1.10.155 GameScript::`anonymous namespace'::mem_ScriptObject_StartTimerGameTime
extern "C" void GameScript_mem_ScriptObject_StartTimerGameTime(
    BSScript_IVirtualMachine* apVM,
    unsigned int auiStackID,
    BSScript_Object* apSelf,
    float afDuration,
    unsigned int auiFlags)
{
    Locals locals;
    unsigned __int64 emptyHandle;
    void** handlePolicyVtable;

    handlePolicyVtable = *(void***)(unsigned __int64)BSScript_Object_pHandlePolicy;
    emptyHandle = ((unsigned __int64 (*)(void*))handlePolicyVtable[6])((void*)(unsigned __int64)BSScript_Object_pHandlePolicy);

    if (BSScript_Object_GetHandle(apSelf) != emptyHandle) {
        locals.apObject.pPtr = apSelf;
        if (apSelf != 0) {
            BSScript_Object_IncRef(apSelf);
        }
        GameScript_TimerEventHandler_StartGameTimeTimer((void*)(unsigned __int64)BSTSingletonSDMBase_pinstanceS_TimerEventHandler, afDuration, auiFlags, &locals.apObject);
        if (locals.apObject.pPtr != 0) {
            BSScript_Object* pPtr = locals.apObject.pPtr;
            if (BSScript_Object_DecRef(pPtr) == 0) {
                BSScript_Object_dtor(pPtr);
                if (MemoryManager_Instance_uiinitFence != 2) {
                    MemoryManager_UpdateInitState((char*)MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pPtr, 0);
            }
        }
    } else {
        BSScript_ICachedErrorMessage_ctor(&locals.v12);
        locals.v12.vtable = (void**)BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        locals.v12.stringData = str_Unbound_scripts_cannot_start_timers;
        BSFixedString_ctor(&locals.v14);
        (*(void (**)(BSScript_IVirtualMachine*, BSScript_ICachedErrorMessage*, unsigned int, unsigned int))(*(void***)apVM + 0x3C))(apVM, &locals.v12, auiStackID, 2);
        BSFixedString_dtor(&locals.v14);
        BSScript_ICachedErrorMessage_dtor(&locals.v12);
    }
}
}   // namespace ns_GameScript_mem_ScriptObject_StartTimerGameTime

// @f4 0x1413d9b40
namespace ns_GameScript_mem_ScriptObject_UnregisterForAllEvents {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_GameVM;

struct BSScriptObject;

void BSScript_Object_IncRef(BSScriptObject *);
void GameVM_UnregisterForAllEvents_BSTSmartPointer(unsigned __int64, BSScriptObject **);
int BSScript_Object_DecRef(BSScriptObject *);
void BSScript_Object_dtor(BSScriptObject *);
void MemoryManager_UpdateInitState(void *, void *);
void MemoryManager_Deallocate(void *, BSScriptObject *, int);

// GameScript::`anonymous namespace'::mem_ScriptObject_UnregisterForAllEvents  // src: PDB 1.10.155
void mem_ScriptObject_UnregisterForAllEvents(void *apVM, unsigned int auiStackID, BSScriptObject *apSelf)
{
    BSScriptObject *apSelfa = apSelf;
    if (apSelf != nullptr)
        BSScript_Object_IncRef(apSelf);
    GameVM_UnregisterForAllEvents_BSTSmartPointer(BSTSingletonSDMBase_pinstanceS_GameVM, &apSelfa);
    BSScriptObject *held = apSelfa;
    if (held != nullptr && BSScript_Object_DecRef(held) == 0)
    {
        BSScript_Object_dtor(held);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, held, 0);
    }
}
}   // namespace ns_GameScript_mem_ScriptObject_UnregisterForAllEvents

// @f4 0x1413d9c60
namespace ns_GameScript_mem_ScriptObject_UnregisterForAllHitEvents {
struct ScriptVirtualMachine {
    void** vtable;
};

struct ScriptObject {
    void** vtable;
};

struct CombatEventHandler;

extern ScriptVirtualMachine* BSTSingletonSDMBase_pinstanceS_GameVM;
extern CombatEventHandler* BSTSingletonSDMBase_pinstanceS_CombatEventHandler;
extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void* BSScript_Object_GetHandle(ScriptObject* object);
void BSScript_Object_IncRef(ScriptObject* object);
int BSScript_Object_DecRef(ScriptObject* object);
void BSScript_Object_dtor(ScriptObject* object);
void GameScript_CombatEventHandler_UnregisterForAllHitEvents(CombatEventHandler* handler, ScriptObject** slot, void* handle);
void MemoryManager_UpdateInitState(MemoryManager* manager, int* flags);

// Papyrus native: removes this object's hit-event registrations for the target.
void GameScript_mem_ScriptObject_UnregisterForAllHitEvents(ScriptVirtualMachine* machine, uint32_t stackId, ScriptObject* self, ScriptObject* target)
{
    void* handle;
    if (target != 0) {
        handle = BSScript_Object_GetHandle(target);
    } else {
        ScriptObject* noneTarget = reinterpret_cast<ScriptObject* (*)(ScriptVirtualMachine*)>(machine->vtable[51])(machine);
        handle = reinterpret_cast<void* (*)(ScriptObject*)>(noneTarget->vtable[6])(noneTarget);
    }
    ScriptObject* previous = self;
    if (self != 0) {
        BSScript_Object_IncRef(self);
    }
    GameScript_CombatEventHandler_UnregisterForAllHitEvents(BSTSingletonSDMBase_pinstanceS_CombatEventHandler, &previous, handle);
    ScriptObject* released = previous;
    if (released != 0) {
        if (BSScript_Object_DecRef(released) == 0) {
            BSScript_Object_dtor(released);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(released, false);
        }
    }
}
}   // namespace ns_GameScript_mem_ScriptObject_UnregisterForAllHitEvents

// @f4 0x1413d9d20
namespace ns_GameScript_mem_ScriptObject_UnregisterForAllMagicEffectApplyEvents {
struct ScriptVirtualMachine {
    void** vtable;
};

struct ScriptObject {
    void** vtable;
};

struct CombatEventHandler;

extern ScriptVirtualMachine* BSTSingletonSDMBase_pinstanceS_GameVM;
extern CombatEventHandler* BSTSingletonSDMBase_pinstanceS_CombatEventHandler;
extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void* BSScript_Object_GetHandle(ScriptObject* object);
void BSScript_Object_IncRef(ScriptObject* object);
int BSScript_Object_DecRef(ScriptObject* object);
void BSScript_Object_dtor(ScriptObject* object);
void GameScript_CombatEventHandler_UnregisterForAllMagicEffectApplyEvents(CombatEventHandler* handler, ScriptObject** slot, void* handle);
void MemoryManager_UpdateInitState(MemoryManager* manager, int* flags);

// Papyrus native: removes this object's hit-event registrations for the target.
void GameScript_mem_ScriptObject_UnregisterForAllMagicEffectApplyEvents(ScriptVirtualMachine* machine, uint32_t stackId, ScriptObject* self, ScriptObject* target)
{
    void* handle;
    if (target != 0) {
        handle = BSScript_Object_GetHandle(target);
    } else {
        ScriptObject* noneTarget = reinterpret_cast<ScriptObject* (*)(ScriptVirtualMachine*)>(machine->vtable[51])(machine);
        handle = reinterpret_cast<void* (*)(ScriptObject*)>(noneTarget->vtable[6])(noneTarget);
    }
    ScriptObject* previous = self;
    if (self != 0) {
        BSScript_Object_IncRef(self);
    }
    GameScript_CombatEventHandler_UnregisterForAllMagicEffectApplyEvents(BSTSingletonSDMBase_pinstanceS_CombatEventHandler, &previous, handle);
    ScriptObject* released = previous;
    if (released != 0) {
        if (BSScript_Object_DecRef(released) == 0) {
            BSScript_Object_dtor(released);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(released, false);
        }
    }
}
}   // namespace ns_GameScript_mem_ScriptObject_UnregisterForAllMagicEffectApplyEvents

// @f4 0x1413d9f00
namespace ns_GameScript_mem_ScriptObject_UnregisterForAllRemoteEvents {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();

struct Shared_GameScript_mem_ScriptObject_UnregisterForAllRemoteEvents;
void BSScript_Object_IncRef(Shared_GameScript_mem_ScriptObject_UnregisterForAllRemoteEvents* obj) throw();
int32_t BSScript_Object_DecRef(Shared_GameScript_mem_ScriptObject_UnregisterForAllRemoteEvents* obj) throw();
void BSScript_Object_dtor(Shared_GameScript_mem_ScriptObject_UnregisterForAllRemoteEvents* obj) throw();

class Handler_GameScript_mem_ScriptObject_UnregisterForAllRemoteEvents {
public:
    void GameScript_mem_ScriptObject_UnregisterForAllRemoteEvents(void* unused, Shared_GameScript_mem_ScriptObject_UnregisterForAllRemoteEvents* arg);
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42(Shared_GameScript_mem_ScriptObject_UnregisterForAllRemoteEvents** held);
};

void Handler_GameScript_mem_ScriptObject_UnregisterForAllRemoteEvents::GameScript_mem_ScriptObject_UnregisterForAllRemoteEvents(void* unused, Shared_GameScript_mem_ScriptObject_UnregisterForAllRemoteEvents* arg)
{
    Shared_GameScript_mem_ScriptObject_UnregisterForAllRemoteEvents* held = arg;
    if (held)
        BSScript_Object_IncRef(held);
    Slot42(&held);
    Shared_GameScript_mem_ScriptObject_UnregisterForAllRemoteEvents* obj = held;
    if (obj) {
        if (BSScript_Object_DecRef(obj) == 0) {
            BSScript_Object_dtor(obj);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.Deallocate(obj, false);
        }
    }
}
}   // namespace ns_GameScript_mem_ScriptObject_UnregisterForAllRemoteEvents

// @f4 0x1413da2e0
namespace ns_GameScript_mem_ScriptObject_UnregisterForDistanceEvents {
extern const unsigned char BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
extern const char str_Cannot_unregister_for_distance_events_fo[];  // "Cannot unregister for distance events for a None target"
extern const char str_Cannot_unregister_for_distance_events_fr[];  // "Cannot unregister for distance events from a None source"
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_DistanceEventHandler;

struct BSScriptObject;
struct DistanceEventHandler;
struct CachedErrorMessage;

// Virtual machine interface; only the cached-error report at slot 0x1E0 is used.
struct IVirtualMachine
{
    virtual void a0() = 0;
    virtual void a1() = 0;
    virtual void a2() = 0;
    virtual void a3() = 0;
    virtual void a4() = 0;
    virtual void a5() = 0;
    virtual void a6() = 0;
    virtual void a7() = 0;
    virtual void a8() = 0;
    virtual void a9() = 0;
    virtual void a10() = 0;
    virtual void a11() = 0;
    virtual void a12() = 0;
    virtual void a13() = 0;
    virtual void a14() = 0;
    virtual void a15() = 0;
    virtual void a16() = 0;
    virtual void a17() = 0;
    virtual void a18() = 0;
    virtual void a19() = 0;
    virtual void a20() = 0;
    virtual void a21() = 0;
    virtual void a22() = 0;
    virtual void a23() = 0;
    virtual void a24() = 0;
    virtual void a25() = 0;
    virtual void a26() = 0;
    virtual void a27() = 0;
    virtual void a28() = 0;
    virtual void a29() = 0;
    virtual void a30() = 0;
    virtual void a31() = 0;
    virtual void a32() = 0;
    virtual void a33() = 0;
    virtual void a34() = 0;
    virtual void a35() = 0;
    virtual void a36() = 0;
    virtual void a37() = 0;
    virtual void a38() = 0;
    virtual void a39() = 0;
    virtual void a40() = 0;
    virtual void a41() = 0;
    virtual void a42() = 0;
    virtual void a43() = 0;
    virtual void a44() = 0;
    virtual void a45() = 0;
    virtual void a46() = 0;
    virtual void a47() = 0;
    virtual void a48() = 0;
    virtual void a49() = 0;
    virtual void a50() = 0;
    virtual void b51() = 0;
    virtual void b52() = 0;
    virtual void b53() = 0;
    virtual void b54() = 0;
    virtual void b55() = 0;
    virtual void b56() = 0;
    virtual void b57() = 0;
    virtual void b58() = 0;
    virtual void b59() = 0;
    virtual void PostCachedErrorToLogger(CachedErrorMessage *msg, unsigned int auiStackID, int severity) = 0;
};

// A cached error message: its vtable, the plain-text message and a fixed string used to format it.
struct CachedErrorMessage
{
    void *vftable;
    const char *text;
    __int64 fixedString;
};

// Intrusive smart pointer to a script object.
struct SmartObjectPtr
{
    BSScriptObject *pPtr;
};

unsigned __int64 BSScript_Object_GetHandle(BSScriptObject *);
void BSScript_Object_IncRef(BSScriptObject *);
int BSScript_Object_DecRef(BSScriptObject *);
void BSScript_Object_dtor(BSScriptObject *);
void GameScript_DistanceEventHandler_UnregisterForDistanceEvents(DistanceEventHandler *, SmartObjectPtr *, unsigned __int64, unsigned __int64);
void BSScript_IVirtualMachine_PostErrorToLogger_char_56_uint(IVirtualMachine *, const char *, unsigned int, int);
void MemoryManager_Deallocate(void *, BSScriptObject *, int);
void MemoryManager_UpdateInitState(void *, void *);
void BSFixedString_ctor(void *);
void BSFixedString_dtor(void *);
void BSScript_ICachedErrorMessage_ctor(void *);
void BSScript_ICachedErrorMessage_dtor(void *);

namespace GameScript
{
namespace
{
// src: PDB 1.10.155
void mem_ScriptObject_UnregisterForDistanceEvents(IVirtualMachine *apVM, unsigned int auiStackID,
                                                  BSScriptObject *apSelf, BSScriptObject *arg1,
                                                  BSScriptObject *arg2)
{
    BSScriptObject *pPtr;
    DistanceEventHandler *instance;
    CachedErrorMessage errorMessage;
    SmartObjectPtr apObject;
    int stackID = auiStackID;

    if (arg1 != nullptr)
    {
        if (arg2 != nullptr)
        {
            apObject.pPtr = apSelf;
            if (apSelf)
                BSScript_Object_IncRef(apSelf);
            instance = (DistanceEventHandler *)BSTSingletonSDMBase_pinstanceS_DistanceEventHandler;
            // The distance-event handler takes the source handle before the target handle.
            GameScript_DistanceEventHandler_UnregisterForDistanceEvents(instance, &apObject, BSScript_Object_GetHandle(arg1), BSScript_Object_GetHandle(arg2));
            pPtr = apObject.pPtr;
            if (pPtr && BSScript_Object_DecRef(pPtr) == 0)
            {
                BSScript_Object_dtor(pPtr);
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, pPtr, 0);
            }
        }
        else
        {
            BSScript_IVirtualMachine_PostErrorToLogger_char_56_uint(apVM, str_Cannot_unregister_for_distance_events_fo, stackID, 2);
        }
    }
    else
    {
        BSScript_ICachedErrorMessage_ctor(&errorMessage);
        errorMessage.vftable = (void *)&BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        errorMessage.text = str_Cannot_unregister_for_distance_events_fr;
        BSFixedString_ctor(&errorMessage.fixedString);
        apVM->PostCachedErrorToLogger(&errorMessage, stackID, 2);
        BSFixedString_dtor(&errorMessage.fixedString);
        BSScript_ICachedErrorMessage_dtor(&errorMessage);
    }
}
}  // namespace
}  // namespace GameScript
}   // namespace ns_GameScript_mem_ScriptObject_UnregisterForDistanceEvents

// @f4 0x1413da660
namespace ns_GameScript_mem_ScriptObject_UnregisterForLooksMenuEvent {
struct ListenerRegistry;

struct Listener {
    uint64_t unk00;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern ListenerRegistry* BSTSingletonSDMBase_pinstanceS_MenuEventHandler;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();
void BSScript_Object_IncRef(Listener* listener) throw();
int32_t BSScript_Object_DecRef(Listener* listener) throw();
void BSScript_Object_dtor(Listener* listener) throw();
void RemoveRegisteredListener(ListenerRegistry* registry, void** listener) throw();

void GameScript_mem_ScriptObject_UnregisterForLooksMenuEvent(void* unused1, void* unused2, Listener* listener)
{
    Listener* slot = listener;
    if (slot)
        BSScript_Object_IncRef(slot);
    RemoveRegisteredListener(BSTSingletonSDMBase_pinstanceS_MenuEventHandler, (void**)&slot);
    Listener* held = slot;
    if (held) {
        if (BSScript_Object_DecRef(held) == 0) {
            BSScript_Object_dtor(held);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.Deallocate(held, false);
        }
    }
}
}   // namespace ns_GameScript_mem_ScriptObject_UnregisterForLooksMenuEvent

// @f4 0x1413da6f0
namespace ns_GameScript_mem_ScriptObject_UnregisterForLOS {
extern "C" {
extern const unsigned char BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
extern const char str_Cannot_unregister_for_a_LOS_event_for_a[];  // "Cannot unregister for a LOS event for a None target"
extern const char str_Cannot_unregister_for_a_LOS_event_from_a[];  // "Cannot unregister for a LOS event from a None actor"
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_LOSEventHandler;
}

struct BSScriptObject;
struct LOSEventHandler;
struct CachedErrorMessage;

// Virtual machine interface; the object-handle policy and cached-error report are used.
struct IVirtualMachine
{
    virtual void a0() = 0;
    virtual void a1() = 0;
    virtual void a2() = 0;
    virtual void a3() = 0;
    virtual void a4() = 0;
    virtual void a5() = 0;
    virtual void a6() = 0;
    virtual void a7() = 0;
    virtual void a8() = 0;
    virtual void a9() = 0;
    virtual void a10() = 0;
    virtual void a11() = 0;
    virtual void a12() = 0;
    virtual void a13() = 0;
    virtual void a14() = 0;
    virtual void a15() = 0;
    virtual void a16() = 0;
    virtual void a17() = 0;
    virtual void a18() = 0;
    virtual void a19() = 0;
    virtual void a20() = 0;
    virtual void a21() = 0;
    virtual void a22() = 0;
    virtual void a23() = 0;
    virtual void a24() = 0;
    virtual void a25() = 0;
    virtual void a26() = 0;
    virtual void a27() = 0;
    virtual void a28() = 0;
    virtual void a29() = 0;
    virtual void a30() = 0;
    virtual void a31() = 0;
    virtual void a32() = 0;
    virtual void a33() = 0;
    virtual void a34() = 0;
    virtual void a35() = 0;
    virtual void a36() = 0;
    virtual void a37() = 0;
    virtual void a38() = 0;
    virtual void a39() = 0;
    virtual void a40() = 0;
    virtual void a41() = 0;
    virtual void a42() = 0;
    virtual void a43() = 0;
    virtual void a44() = 0;
    virtual void a45() = 0;
    virtual void a46() = 0;
    virtual void a47() = 0;
    virtual void a48() = 0;
    virtual void a49() = 0;
    virtual void a50() = 0;
    virtual void *GetObjectHandlePolicy() = 0;
    virtual void b52() = 0;
    virtual void b53() = 0;
    virtual void b54() = 0;
    virtual void b55() = 0;
    virtual void b56() = 0;
    virtual void b57() = 0;
    virtual void b58() = 0;
    virtual void b59() = 0;
    virtual void PostCachedErrorToLogger(CachedErrorMessage *msg, unsigned int auiStackID, int severity) = 0;
};

// The object-handle policy builds handles from a reference's form type.
struct IObjectHandlePolicy
{
    virtual void h0() = 0;
    virtual void h1() = 0;
    virtual void h2() = 0;
    virtual void h3() = 0;
    virtual void h4() = 0;
    virtual void h5() = 0;
    virtual void h6() = 0;
    virtual unsigned __int64 GetHandleForObject(unsigned char auiFormType, BSScriptObject *apObject) = 0;
};

// A cached error message: its vtable, the plain-text message and a fixed string used to format it.
struct CachedErrorMessage
{
    void *vftable;
    const char *text;
    __int64 fixedString;
};

// Intrusive smart pointer to a script object.
struct SmartObjectPtr
{
    BSScriptObject *pPtr;
};

extern "C" {
void BSScript_Object_IncRef(BSScriptObject *);
int BSScript_Object_DecRef(BSScriptObject *);
void BSScript_Object_dtor(BSScriptObject *);
void GameScript_LOSEventHandler_UnregisterForLOSEvents(LOSEventHandler *, SmartObjectPtr *, unsigned __int64, unsigned __int64);
void BSScript_IVirtualMachine_PostErrorToLogger_char_52(IVirtualMachine *, const char *, unsigned int, int);
void MemoryManager_Deallocate(void *, BSScriptObject *, int);
void MemoryManager_UpdateInitState(void *, void *);
void BSFixedString_ctor(void *);
void BSFixedString_dtor(void *);
void BSScript_ICachedErrorMessage_ctor(void *);
void BSScript_ICachedErrorMessage_dtor(void *);
}

namespace GameScript
{
namespace
{
// src: PDB 1.10.155
void mem_ScriptObject_UnregisterForLOS(IVirtualMachine *apVM, unsigned int auiStackID,
                                       BSScriptObject *apSelf, TESObjectREFR *arg1,
                                       TESObjectREFR *arg2)
{
    SmartObjectPtr apObject;
    int sourceForm;
    int targetForm;
    unsigned int stackID = auiStackID;
    LOSEventHandler *instance;
    unsigned __int64 handle2;
    __int64 handle1;
    IObjectHandlePolicy *policy;
    BSScriptObject *pPtr;
    CachedErrorMessage errorMessage;

    if (arg1 != nullptr)
    {
        if (arg2 != nullptr)
        {
            policy = (IObjectHandlePolicy *)apVM->GetObjectHandlePolicy();
            sourceForm = arg1->cFormType;
            handle1 = policy->GetHandleForObject(sourceForm, (BSScriptObject *)arg1);
            targetForm = arg2->cFormType;
            handle2 = policy->GetHandleForObject(targetForm, (BSScriptObject *)arg2);
            apObject.pPtr = apSelf;
            if (apSelf)
                BSScript_Object_IncRef(apSelf);
            instance = (LOSEventHandler *)BSTSingletonSDMBase_pinstanceS_LOSEventHandler;
            GameScript_LOSEventHandler_UnregisterForLOSEvents(instance, &apObject, handle1, handle2);
            pPtr = apObject.pPtr;
            if (pPtr && BSScript_Object_DecRef(pPtr) == 0)
            {
                BSScript_Object_dtor(pPtr);
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, pPtr, 0);
            }
        }
        else
        {
            BSScript_IVirtualMachine_PostErrorToLogger_char_52(apVM, str_Cannot_unregister_for_a_LOS_event_for_a, stackID, 2);
        }
    }
    else
    {
        BSScript_ICachedErrorMessage_ctor(&errorMessage);
        errorMessage.vftable = (void *)&BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        errorMessage.text = str_Cannot_unregister_for_a_LOS_event_from_a;
        BSFixedString_ctor(&errorMessage.fixedString);
        apVM->PostCachedErrorToLogger(&errorMessage, stackID, 2);
        BSFixedString_dtor(&errorMessage.fixedString);
        BSScript_ICachedErrorMessage_dtor(&errorMessage);
    }
}
}  // namespace
}  // namespace GameScript
}   // namespace ns_GameScript_mem_ScriptObject_UnregisterForLOS

// @f4 0x1413daf50
namespace ns_GameScript_mem_ScriptObject_UnregisterForTrackedStatsEvent {
struct ScriptReceiver;
struct ScriptContext;
struct ScriptObject;
struct ScriptEvent;
struct ScriptVM;
struct MemoryManager;

extern ScriptVM* BSTSingletonSDMBase_pinstanceS_TrackedStatsEventHandler;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSScript_Object_IncRef(ScriptObject* object);
uint32_t BSScript_Object_DecRef(ScriptObject* object);
void BSScript_Object_dtor(ScriptObject* object);
void GameScript_TrackedStatsEventHandler_UnregisterObjForEvent(ScriptVM* vm, ScriptObject* const& object, const ScriptEvent* event);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

struct ScriptObjectReference
{
    ScriptObject* object;

    explicit ScriptObjectReference(ScriptObject* source) : object(source)
    {
        if (source)
            BSScript_Object_IncRef(source);
    }

    void Release()
    {
        ScriptObject* current = object;
        if (current && BSScript_Object_DecRef(current) == 0)
        {
            BSScript_Object_dtor(current);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, current, false);
        }
    }
};

void GameScript_mem_ScriptObject_UnregisterForTrackedStatsEvent(ScriptReceiver*, ScriptContext*, ScriptObject* object, const ScriptEvent* event)
{
    ScriptObjectReference reference(object);
    GameScript_TrackedStatsEventHandler_UnregisterObjForEvent(BSTSingletonSDMBase_pinstanceS_TrackedStatsEventHandler, reference.object, event);
    reference.Release();
}
}   // namespace ns_GameScript_mem_ScriptObject_UnregisterForTrackedStatsEvent

// @f4 0x1413dafe0
namespace ns_GameScript_mem_ScriptObject_UnregisterForTutorialEvent {
struct HeapManager;
extern HeapManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(HeapManager* heap, int* state);
void MemoryManager_Deallocate(HeapManager* heap, void* block, bool aligned);

struct ScriptObject
{
    void BSScript_Object_IncRef();
    uint32_t BSScript_Object_DecRef();
    void BSScript_Object_dtor();
};

// Counted reference to a script object.
struct ScriptObjectPtr
{
    ScriptObject* object;

    ScriptObjectPtr(ScriptObject* target) : object(target)
    {
        if (object)
            object->BSScript_Object_IncRef();
    }
    void Release()
    {
        ScriptObject* current = object;
        if (current && current->BSScript_Object_DecRef() == 0) {
            current->BSScript_Object_dtor();
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, current, false);
        }
    }
};

struct ScriptEventManager
{
    void GameScript_MenuEventHandler_UnregisterForTutorialEvent(const ScriptObjectPtr& object, void* argument);
};

extern ScriptEventManager* BSTSingletonSDMBase_pinstanceS_MenuEventHandler;

// Hands the script object and argument on to the manager.
void GameScript_mem_ScriptObject_UnregisterForTutorialEvent(void* owner, uint32_t stackId, ScriptObject* object, void* argument)
{
    ScriptObjectPtr ptr(object);
    BSTSingletonSDMBase_pinstanceS_MenuEventHandler->GameScript_MenuEventHandler_UnregisterForTutorialEvent(ptr, argument);
    ptr.Release();
}
}   // namespace ns_GameScript_mem_ScriptObject_UnregisterForTutorialEvent

// @f4 0x1413db070
namespace ns_GameScript_BindScriptObjectToScript {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised
extern __declspec(thread) int32_t etMemContextS; // allocation context of the current thread

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateScriptMemory(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

// Saves the thread's allocation context on entry and puts it back on exit.
struct AllocationContext
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() { etMemContextS = previous; }
};

// Type descriptor of a script value: a primitive kind, or a pointer to a complex type.
struct ScriptType
{
    enum Kind
    {
        kNone = 0,
        kString = 2,
        kInteger = 3,
        kFloat = 4,
        kBoolean = 5,
        kVariable = 6,
        kVariableArray = 16
    };

    struct Primitive
    {
        uint32_t kind;
        uint32_t detail;
    };

    union
    {
        uint64_t encoding;
        Primitive primitive;
    };

    explicit ScriptType(Kind kind) : encoding(0) { primitive.kind = kind; }
    static ScriptType ForParameter(Kind kind)
    {
        if (kind == kVariableArray) {
            ScriptType element(kVariable);
            return element.AsArray();
        }
        return ScriptType(kind);
    }
    ScriptType AsArray() const
    {
        ScriptType array(*this);
        array.primitive.kind += 10;
        return array;
    }
    ScriptType& operator=(const ScriptType& other)
    {
        encoding = other.encoding;
        return *this;
    }
};

struct ScriptParameter
{
    const char* name;
    ScriptType type;
};

typedef void (*NativeCallback)();

// Layout of BSScript::NF_util::NativeFunctionBase followed by the callback of the NativeFunction classes.
struct NativeFunction
{
    const void* dispatch;
    uint32_t references;
    const char* name;
    const char* scriptClass;
    const char* stateName;
    ScriptType returnType;
    ScriptParameter* parameters;
    uint16_t parameterCount;
    uint16_t parameterCapacity;
    uint32_t parameterFlags;
    bool isStatic;
    bool isCallableFromTasklets;
    bool isLatent;
    uint32_t userFlags;
    const char* documentation;
    NativeCallback callback;
};

struct VirtualMachine
{
    virtual void Method00();
    virtual void Method01();
    virtual void Method02();
    virtual void Method03();
    virtual void Method04();
    virtual void Method05();
    virtual void Method06();
    virtual void Method07();
    virtual void Method08();
    virtual void Method09();
    virtual void Method10();
    virtual void Method11();
    virtual void Method12();
    virtual void Method13();
    virtual void Method14();
    virtual void Method15();
    virtual void Method16();
    virtual void Method17();
    virtual void Method18();
    virtual void Method19();
    virtual void Method20();
    virtual void Method21();
    virtual void Method22();
    virtual void Method23();
    virtual void Method24();
    virtual void Method25();
    virtual void Method26();
    virtual void BindNativeMethod(NativeFunction* function);
    virtual void Method28();
    virtual void SetCallableFromTasklets(const char* scriptClass, const char* name, bool callable);
};

NativeFunction* BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(NativeFunction* function, const char* name, const char* scriptClass, bool isStatic,
                              uint32_t parameterCount);

void GameScript_mem_ScriptObject_AddInventoryEventFilter();
NativeFunction* BSScript_NativeFunction1_BSScript_Object_void_TESForm_ctor(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void GameScript_latentMem_ScriptObject_CallFunction();
extern const void* const BSScript_NativeFunction2_vftable_Object_bool_ArrayWrapper_Variable[];
extern const void* const BSScript_NativeLatentFunction2_vftable_ArrayWrapper[];
void GameScript_mem_ScriptObject_CallFunctionNoWait();
extern const void* const BSScript_NativeFunction2_vftable_Object_BSFixedString_ArrayWrapper_Variable[];
void GameScript_mem_ScriptObject_CancelTimer();
extern const void* const BSScript_NativeFunction1_BSScript_Object_void_unsigned_int_vftable[];
void GameScript_mem_ScriptObject_CancelTimerGameTime();
void GameScript_mem_ScriptObject_CastAs();
NativeFunction* BSScript_NativeFunction1_ctor_Object_BSFixedString(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void GameScript_latentMem_ScriptObject_GetPropertyValue();
extern const void* const BSScript_NativeFunction1_BSScript_Object_bool_BSFixedString_vftable[];
extern const void* const BSScript_NativeLatentFunction1_vftable_Object[];
void GameScript_mem_ScriptObject_IsBoundGameObjectAvailable();
extern const void* const BSScript_NativeFunction0_BSScript_Object_bool_vftable[];
void GameScript_mem_ScriptObject_RegisterForAnimationEvent();
NativeFunction* BSScript_NativeFunction2_ctor_Object_bool_TESObjectREFR_BSFixedString(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void GameScript_mem_ScriptObject_RegisterForCustomEvent();
NativeFunction* BSScript_NativeFunction2_ctor_Object_BSFixedString(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void GameScript_mem_ScriptObject_RegisterForDetectionLOSGain();
NativeFunction* BSScript_NativeFunction2_BSScript_Object_void_Actor_TESObjectREFR_ctor(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void GameScript_mem_ScriptObject_RegisterForDetectionLOSLost();
void GameScript_mem_ScriptObject_RegisterForDirectLOSGain();
NativeFunction* BSScript_NativeFunction4_ctor_BSFixedString(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void GameScript_mem_ScriptObject_RegisterForDirectLOSLost();
void GameScript_mem_ScriptObject_RegisterForDistanceLessThanEvent();
NativeFunction* BSScript_NativeFunction3_ctor_Object(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void GameScript_mem_ScriptObject_RegisterForDistanceGreaterThanEvent();
void GameScript_mem_ScriptObject_RegisterForHitEvent();
NativeFunction* BSScript_NativeFunction9_ctor_Object(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void GameScript_mem_ScriptObject_RegisterForLooksMenuEvent();
extern const void* const BSScript_NativeFunction0_BSScript_Object_void_vftable[];
void GameScript_mem_ScriptObject_RegisterForMagicEffectApplyEvent();
NativeFunction* BSScript_NativeFunction4_ctor_Object_TESForm(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void GameScript_mem_ScriptObject_RegisterForMenuOpenCloseEvent();
extern const void* const BSScript_NativeFunction1_BSScript_Object_void_BSFixedString_vftable[];
void GameScript_mem_ScriptObject_RegisterForPlayerSleep();
void GameScript_mem_ScriptObject_RegisterForPlayerTeleport();
void GameScript_mem_ScriptObject_RegisterForPlayerWait();
void GameScript_mem_ScriptObject_RegisterForRadiationDamageEvent();
NativeFunction* BSScript_NativeFunction1_BSScript_Object_void_BSScript_Object_ctor(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void GameScript_mem_ScriptObject_RegisterForRemoteEvent();
NativeFunction* BSScript_NativeFunction2_ctor_Object_bool(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void GameScript_mem_ScriptObject_RegisterForTrackedStatsEvent();
extern const void* const BSScript_NativeFunction2_BSScript_Object_void_BSFixedString_int_vftable[];
void GameScript_mem_ScriptObject_RegisterForTutorialEvent();
void GameScript_mem_ScriptObject_RemoveAllInventoryEventFilters();
void GameScript_mem_ScriptObject_RemoveInventoryEventFilter();
void GameScript_mem_ScriptObject_SendCustomEvent();
void GameScript_latentMem_ScriptObject_SetPropertyValue();
extern const void* const BSScript_NativeFunction2_vftable_Object_bool_Variable[];
extern const void* const BSScript_NativeLatentFunction2_vftable_Object_Variable[];
void GameScript_mem_ScriptObject_SetPropertyValueNoWait();
extern const void* const BSScript_NativeFunction2_vftable_Object_BSFixedString_Variable[];
void GameScript_mem_ScriptObject_StartTimer();
extern const void* const BSScript_NativeFunction2_BSScript_Object_void_float_unsigned_int_vftable[];
void GameScript_mem_ScriptObject_StartTimerGameTime();
void GameScript_mem_ScriptObject_UnregisterForAllEvents();
void GameScript_mem_ScriptObject_UnregisterForAllCustomEvents();
void GameScript_mem_ScriptObject_UnregisterForAllHitEvents();
void GameScript_mem_ScriptObject_UnregisterForAllMagicEffectApplyEvents();
void GameScript_mem_ScriptObject_UnregisterForAllMenuOpenCloseEvents();
void GameScript_mem_ScriptObject_UnregisterForAllRadiationDamageEvents();
void GameScript_mem_ScriptObject_UnregisterForAllRemoteEvents();
void GameScript_mem_ScriptObject_UnregisterForAllTrackedStatsEvents();
void GameScript_mem_ScriptObject_UnregisterForAnimationEvent();
NativeFunction* BSScript_NativeFunction2_ctor_Object_TESObjectREFR_BSFixedString(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void GameScript_mem_ScriptObject_UnregisterForCustomEvent();
void GameScript_mem_ScriptObject_UnregisterForDistanceEvents();
NativeFunction* BSScript_NativeFunction2_ctor_BGSScriptObjectBindings(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void GameScript_mem_ScriptObject_UnregisterForHitEvent();
void GameScript_mem_ScriptObject_UnregisterForLooksMenuEvent();
void GameScript_mem_ScriptObject_UnregisterForLOS();
NativeFunction* BSScript_NativeFunction2_ctor_Object_TESObjectREFR(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void GameScript_mem_ScriptObject_UnregisterForMagicEffectApplyEvent();
void GameScript_mem_ScriptObject_UnregisterForMenuOpenCloseEvent();
NativeFunction* BSScript_NativeFunction1_BSScript_Object_void_BSFixedString_ctor(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void GameScript_mem_ScriptObject_UnregisterForPlayerSleep();
void GameScript_mem_ScriptObject_UnregisterForPlayerTeleport();
void GameScript_mem_ScriptObject_UnregisterForPlayerWait();
void GameScript_mem_ScriptObject_UnregisterForRadiationDamageEvent();
void GameScript_mem_ScriptObject_UnregisterForRemoteEvent();
void GameScript_mem_ScriptObject_UnregisterForTrackedStatsEvent();
void GameScript_mem_ScriptObject_UnregisterForTutorialEvent();

inline NativeFunction* ConstructFunction0(NativeFunction* function, const char* name, const char* scriptClass,
                                          NativeCallback callback, const void* dispatch, ScriptType::Kind result)
{
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(function, name, scriptClass, false, 0);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    context.Leave();
    return function;
}

inline NativeFunction* ConstructFunction1(NativeFunction* function, const char* name, const char* scriptClass,
                                          NativeCallback callback, const void* dispatch, ScriptType::Kind result,
                                          ScriptType::Kind first)
{
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(function, name, scriptClass, false, 1);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    function->parameters[0].type = ScriptType::ForParameter(first);
    context.Leave();
    return function;
}

inline NativeFunction* ConstructLatentFunction1(NativeFunction* function, const char* name, const char* scriptClass,
                                                NativeCallback callback, const void* baseDispatch,
                                                const void* dispatch, ScriptType::Kind result, ScriptType::Kind first)
{
    ConstructFunction1(function, name, scriptClass, callback, baseDispatch, ScriptType::kBoolean, first);
    function->dispatch = dispatch;
    function->returnType = ScriptType(result);
    function->isLatent = true;
    return function;
}

inline NativeFunction* ConstructFunction2(NativeFunction* function, const char* name, const char* scriptClass,
                                          NativeCallback callback, const void* dispatch, ScriptType::Kind result,
                                          ScriptType::Kind first, ScriptType::Kind second)
{
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(function, name, scriptClass, false, 2);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    function->parameters[0].type = ScriptType::ForParameter(first);
    function->parameters[1].type = ScriptType::ForParameter(second);
    context.Leave();
    return function;
}

inline NativeFunction* NewFunction0(const char* name, const char* scriptClass, NativeCallback callback,
                                    const void* dispatch, ScriptType::Kind result)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? ConstructFunction0(function, name, scriptClass, callback, dispatch, result) : 0;
}

inline NativeFunction* NewFunction1(const char* name, const char* scriptClass, NativeCallback callback,
                                    const void* dispatch, ScriptType::Kind result, ScriptType::Kind first)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? ConstructFunction1(function, name, scriptClass, callback, dispatch, result, first) : 0;
}

inline NativeFunction* NewLatentFunction1(const char* name, const char* scriptClass, NativeCallback callback,
                                          const void* baseDispatch, const void* dispatch, ScriptType::Kind result,
                                          ScriptType::Kind first)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function
        ? ConstructLatentFunction1(function, name, scriptClass, callback, baseDispatch, dispatch, result, first)
        : 0;
}

inline NativeFunction* NewFunction2(const char* name, const char* scriptClass, NativeCallback callback,
                                    const void* dispatch, ScriptType::Kind result, ScriptType::Kind first,
                                    ScriptType::Kind second)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? ConstructFunction2(function, name, scriptClass, callback, dispatch, result, first, second) : 0;
}

typedef NativeFunction* (*ObjectFunctionConstructor)(NativeFunction* function, const char* name,
                                                     const char* scriptClass, NativeCallback callback,
                                                     VirtualMachine*& machine);

inline NativeFunction* NewObjectFunction(ObjectFunctionConstructor construct, const char* name,
                                         const char* scriptClass, NativeCallback callback, VirtualMachine*& machine)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? construct(function, name, scriptClass, callback, machine) : 0;
}

inline NativeFunction* ConstructLatentFunction2(NativeFunction* function, const char* name, const char* scriptClass,
                                                NativeCallback callback, const void* baseDispatch,
                                                const void* dispatch, ScriptType::Kind result, ScriptType::Kind first, ScriptType::Kind second)
{
    ConstructFunction2(function, name, scriptClass, callback, baseDispatch, ScriptType::kBoolean, first, second);
    function->dispatch = dispatch;
    function->returnType = ScriptType(result);
    function->isLatent = true;
    return function;
}

inline NativeFunction* NewLatentFunction2(const char* name, const char* scriptClass, NativeCallback callback,
                                          const void* baseDispatch, const void* dispatch, ScriptType::Kind result,
                                          ScriptType::Kind first, ScriptType::Kind second)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function
        ? ConstructLatentFunction2(function, name, scriptClass, callback, baseDispatch, dispatch, result, first, second)
        : 0;
}


void GameScript_BindScriptObjectToScript(VirtualMachine*& machine)
{
    AllocationContext context;
    context.Enter(0x17);
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction1_BSScript_Object_void_TESForm_ctor, "AddInventoryEventFilter", "ScriptObject", GameScript_mem_ScriptObject_AddInventoryEventFilter, machine));
    machine->SetCallableFromTasklets("ScriptObject", "AddInventoryEventFilter", true);
    machine->BindNativeMethod(NewLatentFunction2("CallFunction", "ScriptObject", GameScript_latentMem_ScriptObject_CallFunction, BSScript_NativeFunction2_vftable_Object_bool_ArrayWrapper_Variable, BSScript_NativeLatentFunction2_vftable_ArrayWrapper, ScriptType::kVariable, ScriptType::kString, ScriptType::kVariableArray));
    machine->SetCallableFromTasklets("ScriptObject", "CallFunction", true);
    machine->BindNativeMethod(NewFunction2("CallFunctionNoWait", "ScriptObject", GameScript_mem_ScriptObject_CallFunctionNoWait, BSScript_NativeFunction2_vftable_Object_BSFixedString_ArrayWrapper_Variable, ScriptType::kNone, ScriptType::kString, ScriptType::kVariableArray));
    machine->SetCallableFromTasklets("ScriptObject", "CallFunctionNoWait", true);
    machine->BindNativeMethod(NewFunction1("CancelTimer", "ScriptObject", GameScript_mem_ScriptObject_CancelTimer, BSScript_NativeFunction1_BSScript_Object_void_unsigned_int_vftable, ScriptType::kNone, ScriptType::kInteger));
    machine->SetCallableFromTasklets("ScriptObject", "CancelTimer", true);
    machine->BindNativeMethod(NewFunction1("CancelTimerGameTime", "ScriptObject", GameScript_mem_ScriptObject_CancelTimerGameTime, BSScript_NativeFunction1_BSScript_Object_void_unsigned_int_vftable, ScriptType::kNone, ScriptType::kInteger));
    machine->SetCallableFromTasklets("ScriptObject", "CancelTimerGameTime", true);
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction1_ctor_Object_BSFixedString, "CastAs", "ScriptObject", GameScript_mem_ScriptObject_CastAs, machine));
    machine->SetCallableFromTasklets("ScriptObject", "CastAs", true);
    machine->BindNativeMethod(NewLatentFunction1("GetPropertyValue", "ScriptObject", GameScript_latentMem_ScriptObject_GetPropertyValue, BSScript_NativeFunction1_BSScript_Object_bool_BSFixedString_vftable, BSScript_NativeLatentFunction1_vftable_Object, ScriptType::kVariable, ScriptType::kString));
    machine->SetCallableFromTasklets("ScriptObject", "GetPropertyValue", true);
    machine->BindNativeMethod(NewFunction0("IsBoundGameObjectAvailable", "ScriptObject", GameScript_mem_ScriptObject_IsBoundGameObjectAvailable, BSScript_NativeFunction0_BSScript_Object_bool_vftable, ScriptType::kBoolean));
    machine->SetCallableFromTasklets("ScriptObject", "IsBoundGameObjectAvailable", true);
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction2_ctor_Object_bool_TESObjectREFR_BSFixedString, "RegisterForAnimationEvent", "ScriptObject", GameScript_mem_ScriptObject_RegisterForAnimationEvent, machine));
    machine->SetCallableFromTasklets("ScriptObject", "RegisterForAnimationEvent", true);
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction2_ctor_Object_BSFixedString, "RegisterForCustomEvent", "ScriptObject", GameScript_mem_ScriptObject_RegisterForCustomEvent, machine));
    machine->SetCallableFromTasklets("ScriptObject", "RegisterForCustomEvent", true);
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction2_BSScript_Object_void_Actor_TESObjectREFR_ctor, "RegisterForDetectionLOSGain", "ScriptObject", GameScript_mem_ScriptObject_RegisterForDetectionLOSGain, machine));
    machine->SetCallableFromTasklets("ScriptObject", "RegisterForDetectionLOSGain", true);
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction2_BSScript_Object_void_Actor_TESObjectREFR_ctor, "RegisterForDetectionLOSLost", "ScriptObject", GameScript_mem_ScriptObject_RegisterForDetectionLOSLost, machine));
    machine->SetCallableFromTasklets("ScriptObject", "RegisterForDetectionLOSLost", true);
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction4_ctor_BSFixedString, "RegisterForDirectLOSGain", "ScriptObject", GameScript_mem_ScriptObject_RegisterForDirectLOSGain, machine));
    machine->SetCallableFromTasklets("ScriptObject", "RegisterForDirectLOSGain", true);
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction4_ctor_BSFixedString, "RegisterForDirectLOSLost", "ScriptObject", GameScript_mem_ScriptObject_RegisterForDirectLOSLost, machine));
    machine->SetCallableFromTasklets("ScriptObject", "RegisterForDirectLOSLost", true);
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction3_ctor_Object, "RegisterForDistanceLessThanEvent", "ScriptObject", GameScript_mem_ScriptObject_RegisterForDistanceLessThanEvent, machine));
    machine->SetCallableFromTasklets("ScriptObject", "RegisterForDistanceLessThanEvent", true);
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction3_ctor_Object, "RegisterForDistanceGreaterThanEvent", "ScriptObject", GameScript_mem_ScriptObject_RegisterForDistanceGreaterThanEvent, machine));
    machine->SetCallableFromTasklets("ScriptObject", "RegisterForDistanceGreaterThanEvent", true);
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction9_ctor_Object, "RegisterForHitEvent", "ScriptObject", GameScript_mem_ScriptObject_RegisterForHitEvent, machine));
    machine->SetCallableFromTasklets("ScriptObject", "RegisterForHitEvent", true);
    machine->BindNativeMethod(NewFunction0("RegisterForLooksMenuEvent", "ScriptObject", GameScript_mem_ScriptObject_RegisterForLooksMenuEvent, BSScript_NativeFunction0_BSScript_Object_void_vftable, ScriptType::kNone));
    machine->SetCallableFromTasklets("ScriptObject", "RegisterForLooksMenuEvent", true);
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction4_ctor_Object_TESForm, "RegisterForMagicEffectApplyEvent", "ScriptObject", GameScript_mem_ScriptObject_RegisterForMagicEffectApplyEvent, machine));
    machine->SetCallableFromTasklets("ScriptObject", "RegisterForMagicEffectApplyEvent", true);
    machine->BindNativeMethod(NewFunction1("RegisterForMenuOpenCloseEvent", "ScriptObject", GameScript_mem_ScriptObject_RegisterForMenuOpenCloseEvent, BSScript_NativeFunction1_BSScript_Object_void_BSFixedString_vftable, ScriptType::kNone, ScriptType::kString));
    machine->SetCallableFromTasklets("ScriptObject", "RegisterForMenuOpenCloseEvent", true);
    machine->BindNativeMethod(NewFunction0("RegisterForPlayerSleep", "ScriptObject", GameScript_mem_ScriptObject_RegisterForPlayerSleep, BSScript_NativeFunction0_BSScript_Object_void_vftable, ScriptType::kNone));
    machine->SetCallableFromTasklets("ScriptObject", "RegisterForPlayerSleep", true);
    machine->BindNativeMethod(NewFunction0("RegisterForPlayerTeleport", "ScriptObject", GameScript_mem_ScriptObject_RegisterForPlayerTeleport, BSScript_NativeFunction0_BSScript_Object_void_vftable, ScriptType::kNone));
    machine->SetCallableFromTasklets("ScriptObject", "RegisterForPlayerTeleport", true);
    machine->BindNativeMethod(NewFunction0("RegisterForPlayerWait", "ScriptObject", GameScript_mem_ScriptObject_RegisterForPlayerWait, BSScript_NativeFunction0_BSScript_Object_void_vftable, ScriptType::kNone));
    machine->SetCallableFromTasklets("ScriptObject", "RegisterForPlayerWait", true);
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction1_BSScript_Object_void_BSScript_Object_ctor, "RegisterForRadiationDamageEvent", "ScriptObject", GameScript_mem_ScriptObject_RegisterForRadiationDamageEvent, machine));
    machine->SetCallableFromTasklets("ScriptObject", "RegisterForRadiationDamageEvent", true);
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction2_ctor_Object_bool, "RegisterForRemoteEvent", "ScriptObject", GameScript_mem_ScriptObject_RegisterForRemoteEvent, machine));
    machine->SetCallableFromTasklets("ScriptObject", "RegisterForRemoteEvent", true);
    machine->BindNativeMethod(NewFunction2("RegisterForTrackedStatsEvent", "ScriptObject", GameScript_mem_ScriptObject_RegisterForTrackedStatsEvent, BSScript_NativeFunction2_BSScript_Object_void_BSFixedString_int_vftable, ScriptType::kNone, ScriptType::kString, ScriptType::kInteger));
    machine->SetCallableFromTasklets("ScriptObject", "RegisterForTrackedStatsEvent", true);
    machine->BindNativeMethod(NewFunction1("RegisterForTutorialEvent", "ScriptObject", GameScript_mem_ScriptObject_RegisterForTutorialEvent, BSScript_NativeFunction1_BSScript_Object_void_BSFixedString_vftable, ScriptType::kNone, ScriptType::kString));
    machine->SetCallableFromTasklets("ScriptObject", "RegisterForTutorialEvent", true);
    machine->BindNativeMethod(NewFunction0("RemoveAllInventoryEventFilters", "ScriptObject", GameScript_mem_ScriptObject_RemoveAllInventoryEventFilters, BSScript_NativeFunction0_BSScript_Object_void_vftable, ScriptType::kNone));
    machine->SetCallableFromTasklets("ScriptObject", "RemoveAllInventoryEventFilters", true);
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction1_BSScript_Object_void_TESForm_ctor, "RemoveInventoryEventFilter", "ScriptObject", GameScript_mem_ScriptObject_RemoveInventoryEventFilter, machine));
    machine->SetCallableFromTasklets("ScriptObject", "RemoveInventoryEventFilter", true);
    machine->BindNativeMethod(NewFunction2("SendCustomEvent", "ScriptObject", GameScript_mem_ScriptObject_SendCustomEvent, BSScript_NativeFunction2_vftable_Object_BSFixedString_ArrayWrapper_Variable, ScriptType::kNone, ScriptType::kString, ScriptType::kVariableArray));
    machine->SetCallableFromTasklets("ScriptObject", "SendCustomEvent", true);
    machine->BindNativeMethod(NewLatentFunction2("SetPropertyValue", "ScriptObject", GameScript_latentMem_ScriptObject_SetPropertyValue, BSScript_NativeFunction2_vftable_Object_bool_Variable, BSScript_NativeLatentFunction2_vftable_Object_Variable, ScriptType::kNone, ScriptType::kString, ScriptType::kVariable));
    machine->SetCallableFromTasklets("ScriptObject", "SetPropertyValue", true);
    machine->BindNativeMethod(NewFunction2("SetPropertyValueNoWait", "ScriptObject", GameScript_mem_ScriptObject_SetPropertyValueNoWait, BSScript_NativeFunction2_vftable_Object_BSFixedString_Variable, ScriptType::kNone, ScriptType::kString, ScriptType::kVariable));
    machine->SetCallableFromTasklets("ScriptObject", "SetPropertyValueNoWait", true);
    machine->BindNativeMethod(NewFunction2("StartTimer", "ScriptObject", GameScript_mem_ScriptObject_StartTimer, BSScript_NativeFunction2_BSScript_Object_void_float_unsigned_int_vftable, ScriptType::kNone, ScriptType::kFloat, ScriptType::kInteger));
    machine->SetCallableFromTasklets("ScriptObject", "StartTimer", true);
    machine->BindNativeMethod(NewFunction2("StartTimerGameTime", "ScriptObject", GameScript_mem_ScriptObject_StartTimerGameTime, BSScript_NativeFunction2_BSScript_Object_void_float_unsigned_int_vftable, ScriptType::kNone, ScriptType::kFloat, ScriptType::kInteger));
    machine->SetCallableFromTasklets("ScriptObject", "StartTimerGameTime", true);
    machine->BindNativeMethod(NewFunction0("UnregisterForAllEvents", "ScriptObject", GameScript_mem_ScriptObject_UnregisterForAllEvents, BSScript_NativeFunction0_BSScript_Object_void_vftable, ScriptType::kNone));
    machine->SetCallableFromTasklets("ScriptObject", "UnregisterForAllEvents", true);
    machine->BindNativeMethod(NewFunction0("UnregisterForAllCustomEvents", "ScriptObject", GameScript_mem_ScriptObject_UnregisterForAllCustomEvents, BSScript_NativeFunction0_BSScript_Object_void_vftable, ScriptType::kNone));
    machine->SetCallableFromTasklets("ScriptObject", "UnregisterForAllCustomEvents", true);
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction1_BSScript_Object_void_BSScript_Object_ctor, "UnregisterForAllHitEvents", "ScriptObject", GameScript_mem_ScriptObject_UnregisterForAllHitEvents, machine));
    machine->SetCallableFromTasklets("ScriptObject", "UnregisterForAllHitEvents", true);
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction1_BSScript_Object_void_BSScript_Object_ctor, "UnregisterForAllMagicEffectApplyEvents", "ScriptObject", GameScript_mem_ScriptObject_UnregisterForAllMagicEffectApplyEvents, machine));
    machine->SetCallableFromTasklets("ScriptObject", "UnregisterForAllMagicEffectApplyEvents", true);
    machine->BindNativeMethod(NewFunction0("UnregisterForAllMenuOpenCloseEvents", "ScriptObject", GameScript_mem_ScriptObject_UnregisterForAllMenuOpenCloseEvents, BSScript_NativeFunction0_BSScript_Object_void_vftable, ScriptType::kNone));
    machine->SetCallableFromTasklets("ScriptObject", "UnregisterForAllMenuOpenCloseEvents", true);
    machine->BindNativeMethod(NewFunction0("UnregisterForAllRadiationDamageEvents", "ScriptObject", GameScript_mem_ScriptObject_UnregisterForAllRadiationDamageEvents, BSScript_NativeFunction0_BSScript_Object_void_vftable, ScriptType::kNone));
    machine->SetCallableFromTasklets("ScriptObject", "UnregisterForAllRadiationDamageEvents", true);
    machine->BindNativeMethod(NewFunction0("UnregisterForAllRemoteEvents", "ScriptObject", GameScript_mem_ScriptObject_UnregisterForAllRemoteEvents, BSScript_NativeFunction0_BSScript_Object_void_vftable, ScriptType::kNone));
    machine->SetCallableFromTasklets("ScriptObject", "UnregisterForAllRemoteEvents", true);
    machine->BindNativeMethod(NewFunction0("UnregisterForAllTrackedStatsEvents", "ScriptObject", GameScript_mem_ScriptObject_UnregisterForAllTrackedStatsEvents, BSScript_NativeFunction0_BSScript_Object_void_vftable, ScriptType::kNone));
    machine->SetCallableFromTasklets("ScriptObject", "UnregisterForAllTrackedStatsEvents", true);
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction2_ctor_Object_TESObjectREFR_BSFixedString, "UnregisterForAnimationEvent", "ScriptObject", GameScript_mem_ScriptObject_UnregisterForAnimationEvent, machine));
    machine->SetCallableFromTasklets("ScriptObject", "UnregisterForAnimationEvent", true);
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction2_ctor_Object_BSFixedString, "UnregisterForCustomEvent", "ScriptObject", GameScript_mem_ScriptObject_UnregisterForCustomEvent, machine));
    machine->SetCallableFromTasklets("ScriptObject", "UnregisterForCustomEvent", true);
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction2_ctor_BGSScriptObjectBindings, "UnregisterForDistanceEvents", "ScriptObject", GameScript_mem_ScriptObject_UnregisterForDistanceEvents, machine));
    machine->SetCallableFromTasklets("ScriptObject", "UnregisterForDistanceEvents", true);
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction9_ctor_Object, "UnregisterForHitEvent", "ScriptObject", GameScript_mem_ScriptObject_UnregisterForHitEvent, machine));
    machine->SetCallableFromTasklets("ScriptObject", "UnregisterForHitEvent", true);
    machine->BindNativeMethod(NewFunction0("UnregisterForLooksMenuEvent", "ScriptObject", GameScript_mem_ScriptObject_UnregisterForLooksMenuEvent, BSScript_NativeFunction0_BSScript_Object_void_vftable, ScriptType::kNone));
    machine->SetCallableFromTasklets("ScriptObject", "UnregisterForLooksMenuEvent", true);
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction2_ctor_Object_TESObjectREFR, "UnregisterForLOS", "ScriptObject", GameScript_mem_ScriptObject_UnregisterForLOS, machine));
    machine->SetCallableFromTasklets("ScriptObject", "UnregisterForLOS", true);
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction4_ctor_Object_TESForm, "UnregisterForMagicEffectApplyEvent", "ScriptObject", GameScript_mem_ScriptObject_UnregisterForMagicEffectApplyEvent, machine));
    machine->SetCallableFromTasklets("ScriptObject", "UnregisterForMagicEffectApplyEvent", true);
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction1_BSScript_Object_void_BSFixedString_ctor, "UnregisterForMenuOpenCloseEvent", "ScriptObject", GameScript_mem_ScriptObject_UnregisterForMenuOpenCloseEvent, machine));
    machine->SetCallableFromTasklets("ScriptObject", "UnregisterForMenuOpenCloseEvent", true);
    machine->BindNativeMethod(NewFunction0("UnregisterForPlayerSleep", "ScriptObject", GameScript_mem_ScriptObject_UnregisterForPlayerSleep, BSScript_NativeFunction0_BSScript_Object_void_vftable, ScriptType::kNone));
    machine->SetCallableFromTasklets("ScriptObject", "UnregisterForPlayerSleep", true);
    machine->BindNativeMethod(NewFunction0("UnregisterForPlayerTeleport", "ScriptObject", GameScript_mem_ScriptObject_UnregisterForPlayerTeleport, BSScript_NativeFunction0_BSScript_Object_void_vftable, ScriptType::kNone));
    machine->SetCallableFromTasklets("ScriptObject", "UnregisterForPlayerTeleport", true);
    machine->BindNativeMethod(NewFunction0("UnregisterForPlayerWait", "ScriptObject", GameScript_mem_ScriptObject_UnregisterForPlayerWait, BSScript_NativeFunction0_BSScript_Object_void_vftable, ScriptType::kNone));
    machine->SetCallableFromTasklets("ScriptObject", "UnregisterForPlayerWait", true);
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction1_BSScript_Object_void_BSScript_Object_ctor, "UnregisterForRadiationDamageEvent", "ScriptObject", GameScript_mem_ScriptObject_UnregisterForRadiationDamageEvent, machine));
    machine->SetCallableFromTasklets("ScriptObject", "UnregisterForRadiationDamageEvent", true);
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction2_ctor_Object_BSFixedString, "UnregisterForRemoteEvent", "ScriptObject", GameScript_mem_ScriptObject_UnregisterForRemoteEvent, machine));
    machine->SetCallableFromTasklets("ScriptObject", "UnregisterForRemoteEvent", true);
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction1_BSScript_Object_void_BSFixedString_ctor, "UnregisterForTrackedStatsEvent", "ScriptObject", GameScript_mem_ScriptObject_UnregisterForTrackedStatsEvent, machine));
    machine->SetCallableFromTasklets("ScriptObject", "UnregisterForTrackedStatsEvent", true);
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction1_BSScript_Object_void_BSFixedString_ctor, "UnregisterForTutorialEvent", "ScriptObject", GameScript_mem_ScriptObject_UnregisterForTutorialEvent, machine));
    machine->SetCallableFromTasklets("ScriptObject", "UnregisterForTutorialEvent", true);
    context.Leave();
}
}   // namespace ns_GameScript_BindScriptObjectToScript

// @f4 0x1413dd6f0
namespace ns_BGSScriptObjectBindings_lambda_6d93e951_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool BGSScriptObjectBindings_lambda_6d93e951_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_BGSScriptObjectBindings_lambda_6d93e951_operator_call

// @f4 0x1413dd770
namespace ns_BGSScriptObjectBindings_lambda_2ceb816e_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool BGSScriptObjectBindings_lambda_2ceb816e_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_BGSScriptObjectBindings_lambda_2ceb816e_operator_call

// @f4 0x1413dd800
namespace ns_BGSScriptObjectBindings_lambda_d3372feb_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSScriptObjectBindings_lambda_d3372feb_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_BGSScriptObjectBindings_lambda_d3372feb_operator_call

// @f4 0x1413dd820
namespace ns_BGSScriptObjectBindings_lambda_d3372feb_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool BGSScriptObjectBindings_lambda_d3372feb_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, apArg);
	return true;
}
}   // namespace ns_BGSScriptObjectBindings_lambda_d3372feb_helper_func_cdecl

// @f4 0x1413dd870
namespace ns_BGSScriptObjectBindings_lambda_fa73e77b_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSScriptObjectBindings_lambda_fa73e77b_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_BGSScriptObjectBindings_lambda_fa73e77b_operator_call

// @f4 0x1413dd8c0
namespace ns_BGSScriptObjectBindings_lambda_fa73e77b_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSScriptObjectBindings_lambda_fa73e77b_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_BGSScriptObjectBindings_lambda_fa73e77b_helper_func_cdecl

// @f4 0x1413de080
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_56_uint {
// Forward declarations for types not in shared headers

struct BSScript_ICachedErrorMessage_vtbl;  // src: PDB 1.10.155

struct BSScript_ICachedErrorMessage  // src: PDB 1.10.155
{
    BSScript_ICachedErrorMessage_vtbl *__vftable;
};

struct CachedErrorMessageImpl_char : BSScript_ICachedErrorMessage  // src: reasoned
{
    const char *m_data;
};

// Extern declarations for callees

extern void __fastcall BSScript_ICachedErrorMessage_ctor(BSScript_ICachedErrorMessage *thisPtr);  // ICachedErrorMessage ctor
extern void __fastcall BSScript_ICachedErrorMessage_dtor(BSScript_ICachedErrorMessage *thisPtr);  // ICachedErrorMessage dtor
extern void __fastcall BSFixedString_ctor(BSFixedString *thisPtr);  // BSFixedString ctor
extern void __fastcall BSFixedString_dtor(BSFixedString *thisPtr);  // BSFixedString dtor

extern const void *BSScript_Internal_CachedErrorMessageImpl_char_vftable;  // CachedErrorMessageImpl<const char*> vtable

enum BSScript_ErrorLogger_Severity : unsigned int {};  // src: PDB 1.10.155

struct BSScript_IVirtualMachine;  // src: PDB 1.10.155

struct BSScript_IVirtualMachine_vtbl  // src: PDB 1.10.155
{
    char _pad[0x1e0];
    void (__fastcall *PostCachedErrorToLogger)(BSScript_IVirtualMachine *thisPtr, const BSScript_ICachedErrorMessage *msg, unsigned int stackID, BSScript_ErrorLogger_Severity severity);
};

struct BSScript_IVirtualMachine  // src: PDB 1.10.155
{
    BSScript_IVirtualMachine_vtbl *__vftable;
    void BSScript_IVirtualMachine_PostErrorToLogger_char_56_uint(const void *aFunctorOrString, unsigned int aStackID, BSScript_ErrorLogger_Severity aSeverity);
};

struct PostErrorLocals  // src: reasoned
{
    CachedErrorMessageImpl_char cachedMsg;
    BSFixedString fixedStr;
};

// PostErrorToLogger<char const [56]>  // src: PDB 1.10.155
void BSScript_IVirtualMachine::BSScript_IVirtualMachine_PostErrorToLogger_char_56_uint(
    const void *aFunctorOrString,
    unsigned int aStackID,
    BSScript_ErrorLogger_Severity aSeverity)
{
    PostErrorLocals locals;

    BSScript_ICachedErrorMessage_ctor(&locals.cachedMsg);
    locals.cachedMsg.__vftable = (BSScript_ICachedErrorMessage_vtbl *)&BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    locals.cachedMsg.m_data = (const char *)aFunctorOrString;
    BSFixedString_ctor(&locals.fixedStr);
    this->__vftable->PostCachedErrorToLogger(this, &locals.cachedMsg, aStackID, aSeverity);
    BSFixedString_dtor(&locals.fixedStr);
    BSScript_ICachedErrorMessage_dtor(&locals.cachedMsg);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_56_uint

// @f4 0x1413de350
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_69 {
namespace BSScript
{
    class ICachedErrorMessage;
}

void BSScript_ICachedErrorMessage_ctor(BSScript::ICachedErrorMessage* message);
void BSScript_ICachedErrorMessage_dtor(BSScript::ICachedErrorMessage* message);

struct ErrorText
{
    void* buffer;
    void* unknown08;
};
void BSFixedString_ctor(ErrorText* text);
void BSFixedString_dtor(ErrorText* text);

namespace BSScript
{
    // Base of the cached error messages; the external routines set up and tear down its state.
    class __declspec(novtable) ICachedErrorMessage
    {
    public:
        __forceinline ICachedErrorMessage() { BSScript_ICachedErrorMessage_ctor(this); }
        __forceinline void Release() { BSScript_ICachedErrorMessage_dtor(this); }
        virtual void GetMessageText() = 0;
    };

    namespace Internal
    {
        template <class Source>
        class CachedErrorMessageImpl : public ICachedErrorMessage
        {
        public:
            __forceinline CachedErrorMessageImpl(Source newSource) : source(newSource) { BSFixedString_ctor(&text); }
            __forceinline void Release()
            {
                BSFixedString_dtor(&text);
                ICachedErrorMessage::Release();
            }
            virtual void GetMessageText() {}

            Source source;
            ErrorText text;
        };
    }
}

struct ScriptMachine;
typedef void (*ReportErrorFunction)(ScriptMachine* machine, void* message, uint32_t stackId, uint32_t severity);

struct ScriptMachine
{
    ReportErrorFunction* vtable;
};

// Wraps the text in a cached error message and reports it through the machine's error slot.
void BSScript_IVirtualMachine_PostErrorToLogger_char_69(ScriptMachine* machine, const char* text, uint32_t stackId, uint32_t severity)
{
    BSScript::Internal::CachedErrorMessageImpl<const char*> error(text);
    machine->vtable[60](machine, &error, stackId, severity);
    error.Release();
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_69

// @f4 0x1413de470
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_87513c01 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_87513c01_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger_lambda_87513c01(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_87513c01_vftable;
    message.text = text;
    BSFixedString_ctor(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_87513c01

// @f4 0x1413de610
namespace ns_std_Callable_obj_ApplyX_lambda_0b964dbe {
struct Holder
{
    void* unknown000;
    void* unknown008;
};

void BSScript_ArrayWrapper_GetArrayCopy(void* first, void* second, void* third);

bool std_Callable_obj_ApplyX_lambda_0b964dbe(Holder* holder, void* value)
{
    BSScript_ArrayWrapper_GetArrayCopy(holder->unknown000, value, holder->unknown008);
    return true;
}
}   // namespace ns_std_Callable_obj_ApplyX_lambda_0b964dbe

// @f4 0x1413de630
namespace ns_std_Callable_obj_ApplyX_lambda_6b0764d4 {
struct Holder
{
    void* unknown000;
    void* unknown008;
};

void BSScript_ArrayWrapper_GetArrayCopy(void* first, void* second, void* third);

bool std_Callable_obj_ApplyX_lambda_6b0764d4(Holder* holder, void* value)
{
    BSScript_ArrayWrapper_GetArrayCopy(holder->unknown000, value, holder->unknown008);
    return true;
}
}   // namespace ns_std_Callable_obj_ApplyX_lambda_6b0764d4

// @f4 0x1413de790
namespace ns_std_Func_class_Reset_alloc_lambda_0b964dbe {
// The stored callback target for a std::function<void(BSScript::Variable&)>
// keeps its lambda and allocator in a heap block taken from the engine's per-thread
// scrap memory.  src: RTTI (the target's vtable is std::_Func_impl of a lambda with
// BSTThreadScrapSTLAllocator and a BSScript::Variable& argument).

extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;
extern "C" char std_Func_impl_vftable_lambda_0b964dbe;

extern "C" void MemoryManager_UpdateInitState(void* memory, uint32_t* state);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* memory);
extern "C" void* ScrapHeap_Allocate(void* memory, uint64_t size, uint64_t align);

// Returns this thread's scrap memory, creating the shared one on first use.
inline void* GetScrapHeap()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
}

// Allocator for the stored callback target: the block comes from the scrap heap.
template <class T>
class ScrapFunctionAllocator {
public:
    ScrapFunctionAllocator() {}
    ~ScrapFunctionAllocator() {}
    template <class U>
    ScrapFunctionAllocator(const ScrapFunctionAllocator<U>&)
    {
    }
    T* allocate(uint64_t count)
    {
        return static_cast<T*>(ScrapHeap_Allocate(GetScrapHeap(), count * sizeof(T), 8));
    }
    void deallocate(T*, uint64_t) {}
};

// The two words a callback captures.
struct ScrapFunctionTarget {
    void* first;
    void* second;
};

// One allocated callback target: its vtable, the captured words and its allocator.
struct ScrapFunctionImpl {
    ScrapFunctionImpl(const ScrapFunctionTarget& value, const ScrapFunctionAllocator<ScrapFunctionImpl>& alloc)
        : vtable(&std_Func_impl_vftable_lambda_0b964dbe), target(value), allocator(alloc)
    {
    }
    void* vtable;
    ScrapFunctionTarget target;
    ScrapFunctionAllocator<ScrapFunctionImpl> allocator;
};

// The function object: inline storage first, the allocated target at 0x18.
struct ScrapFunctionHolder {
    void* inlineStorage[3];
    ScrapFunctionImpl* impl;
};

void std_Func_class_Reset_alloc_lambda_0b964dbe(ScrapFunctionHolder* holder, const ScrapFunctionTarget* target, ScrapFunctionAllocator<void> given)
{
    void* memory = 0;
    ScrapFunctionImpl* impl = 0;
    if (sizeof(ScrapFunctionImpl) <= sizeof(holder->inlineStorage)) {
        memory = holder->inlineStorage;
        impl = ::new (memory) ScrapFunctionImpl(*target, given);
    } else {
        ScrapFunctionAllocator<ScrapFunctionImpl> allocator = given;
        memory = allocator.allocate(1);
        impl = ::new (memory) ScrapFunctionImpl(*target, allocator);
    }
    holder->impl = impl;
}
}   // namespace ns_std_Func_class_Reset_alloc_lambda_0b964dbe

// @f4 0x1413de970
namespace ns_BSScript_ArrayWrapper_BSScript_Variable_ctor_IVirtualMachine_BGSScriptObjectBindings {
void BSScript_Variable_Cleanup(void* variable) throw();

namespace BSScript
{
class IVirtualMachine;

// src: PC_PDB_2019 (BSScript::TypeInfo)
class TypeInfo
{
public:
    enum RawType
    {
        kNoType = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5,
        kVar = 6,
        kArrayStart = 10
    };

    void SetArray() { eRawType += kArrayStart; }

    union
    {
        uint32_t eRawType;
        uintptr_t uiData;
    };
};

// src: PC_PDB_2019 (BSScript::Variable)
class Variable
{
public:
    void ChangeType(const TypeInfo& arType)
    {
        Variable kOld;
        kOld.varType = varType;
        varType = arType;
        void* oldValue = value.p;
        value.p = 0;
        kOld.value.p = oldValue;
        BSScript_Variable_Cleanup(&kOld);
    }

    TypeInfo varType;
    union
    {
        int i;
        void* volatile p;
    } value;
};

struct InitializedVariable : Variable
{
    InitializedVariable()
    {
        varType.uiData = 0;
        varType.eRawType = 0;
    }
};

// src: PC_PDB_2019 (BSScript::ArrayWrapper)
template <class T> class ArrayWrapper
{
public:
    ArrayWrapper(IVirtualMachine& arVM);

    InitializedVariable kWrappedVar;
};

// src: PC_PDB_2019 0x1413de970
template <> ArrayWrapper<Variable>::ArrayWrapper(IVirtualMachine&)
{
    TypeInfo kElementType;
    kElementType.uiData = 0;
    kWrappedVar.value.p = 0;
    kElementType.eRawType = TypeInfo::kVar;
    TypeInfo kType = kElementType;
    kType.SetArray();
    kWrappedVar.ChangeType(kType);
}
}
}   // namespace ns_BSScript_ArrayWrapper_BSScript_Variable_ctor_IVirtualMachine_BGSScriptObjectBindings

// @f4 0x1413de9d0
namespace ns_BSScript_ArrayWrapper_BSScript_Variable_ctor_BGSScriptObjectBindings {
void BSScript_Variable_Assign(void*);

void* BSScript_ArrayWrapper_BSScript_Variable_ctor_BGSScriptObjectBindings(void* apArg1)
{
    *(uintptr_t*)apArg1 = 0;
    *(int*)apArg1 = 0;
    *(uintptr_t*)((uint8_t*)apArg1 + 8) = 0;
    BSScript_Variable_Assign(apArg1);
    return apArg1;
}
}   // namespace ns_BSScript_ArrayWrapper_BSScript_Variable_ctor_BGSScriptObjectBindings

// @f4 0x1413dea00
namespace ns_BSScript_ArrayWrapper_BSScript_Variable_ctor_IVirtualMachine_BGSScriptObjectBindings_2 {
namespace BSScript {

class TypeInfo
{
public:
    enum RawType
    {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5,
        kVar = 6,
        kStruct = 7
    };

    TypeInfo() { uData.raw = 0; }
    TypeInfo(RawType t) { uData.raw = 0; uData.type = t; }

    bool IsArray() const { return uData.type - 11 <= 6; }
    bool IsObject() const { return uData.type >= 0x12; }

    TypeInfo GetArray() const
    {
        TypeInfo r = *this;
        if (!r.IsArray())
        {
            if (!r.IsObject())
            {
                if (!r.IsArray())
                    r.uData.type += 10;
            }
            else if (!(r.uData.raw & 1))
                r.uData.raw |= 1;
        }
        return r;
    }

    bool operator==(const TypeInfo& r) const { return uData.raw == r.uData.raw; }

    union
    {
        uint64_t raw;
        uint32_t type;
    } uData;
};

class IVirtualMachine;

class Variable
{
public:
    Variable() : VarType(TypeInfo::kNone), uiValue(0) {}
    explicit Variable(const TypeInfo& t) : VarType(t), uiValue(0) {}
    ~Variable() throw() { Cleanup(); }

    Variable& operator=(const Variable& r) { Assign(r); return *this; }

    const TypeInfo& GetType() const { return VarType; }

    void Swap(Variable& r)
    {
        std::swap(VarType, r.VarType);
        std::swap(uiValue, r.uiValue);
    }

    TypeInfo VarType;       // 0x00
    uint64_t uiValue;       // 0x08

private:
    void Assign(const Variable& other) throw();
    void Cleanup() throw();
};

template <class T>
class ArrayWrapper
{
public:
    ArrayWrapper(const Variable& akVarToWrap, IVirtualMachine& arVM);

    static TypeInfo QTypeInfo(IVirtualMachine& arVM) { return TypeInfo(TypeInfo::kVar).GetArray(); }

    Variable kWrappedVar;
};

// src: PC_PDB_2019 0x1413dea00
template <>
ArrayWrapper<Variable>::ArrayWrapper(const Variable& akVarToWrap, IVirtualMachine& arVM)
{
    if (QTypeInfo(arVM) == akVarToWrap.GetType())
    {
        kWrappedVar = akVarToWrap;
    }
    else
    {
        Variable tmp(QTypeInfo(arVM));
        tmp.Swap(kWrappedVar);
    }
}

}
}   // namespace ns_BSScript_ArrayWrapper_BSScript_Variable_ctor_IVirtualMachine_BGSScriptObjectBindings_2

// @f4 0x1413deaa0
namespace ns_BSAutoLock_BSScript_Array_BSAutoLockDefaultPolicy_ctor {
void BSSpinLock_Lock(char*, uint32_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* BSAutoLock_BSScript_Array_BSAutoLockDefaultPolicy_ctor(char* p0, char* p1)
{
    *reinterpret_cast<char**>(p0) = p1;
    BSSpinLock_Lock((p1 + 0x10), 0);
    return p0;
}
}   // namespace ns_BSAutoLock_BSScript_Array_BSAutoLockDefaultPolicy_ctor

// @f4 0x1413deb50
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_87513c01_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_87513c01_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_87513c01_ctor(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_87513c01_vftable;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_87513c01_ctor

// @f4 0x1413deb90
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_9581e4b0_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_9581e4b0_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_9581e4b0_ctor(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_9581e4b0_vftable;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_9581e4b0_ctor

// @f4 0x1413debd0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ef55d7a0_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_ef55d7a0_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_ef55d7a0_ctor(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_ef55d7a0_vftable;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ef55d7a0_ctor

// @f4 0x1413dec10
namespace ns_BSScript_NativeFunction0_BSScript_Object_void_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction0_BSScript_Object_void_vftable[];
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

NativeFunction* BSScript_NativeFunction0_BSScript_Object_void_ctor(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, apName, apObject, false, 0);
	apThis->pCallback = apCallback;
	apThis->vptr = BSScript_NativeFunction0_BSScript_Object_void_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction0_BSScript_Object_void_ctor

// @f4 0x1413dec90
namespace ns_BSScript_NativeFunction0_BSScript_Object_bool_ctor {
extern char BSScript_NativeFunction0_BSScript_Object_bool_vftable;
extern __declspec(thread) int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* object, void* first, void* second, int third, int fourth);

struct TypeCode {
    struct Fields {
        uint32_t type;
        uint32_t field_04;
    };
    TypeCode() { raw = 0; }
    union {
        uint64_t raw;
        Fields fields;
    };
};

struct ScopedTag {
    int previous;
    ScopedTag(int tag) {
        previous = etMemContextS;
        etMemContextS = tag;
    }
    ~ScopedTag() { etMemContextS = previous; }
};

struct Function {
    void* vtable;
    char field_08[0x20];
    TypeCode returnType;
    char field_30[0x20];
    void* callback;
};

// Constructs a function object: base setup, vtable, callback and return type.
Function* BSScript_NativeFunction0_BSScript_Object_bool_ctor(Function* object, void* first, void* second, void* callback) {
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(object, first, second, 0, 0);
    object->callback = callback;
    object->vtable = &BSScript_NativeFunction0_BSScript_Object_bool_vftable;
    TypeCode code;
    code.fields.type = 5;
    ScopedTag scope(5);
    object->returnType = code;
    return object;
}
}   // namespace ns_BSScript_NativeFunction0_BSScript_Object_bool_ctor

// @f4 0x1413dee20
namespace ns_BSScript_NativeFunction1_BSScript_Object_void_BSFixedString_ctor {
// The engine's thread-local guard word used while script values are built.
extern "C" __declspec(thread) uint32_t etMemContextS;

// An eight-byte Papyrus value; the low word carries the type tag.  src: reasoned name
union TypeValue {
    uint64_t raw;    // +0x00
    uint32_t type;   // +0x00
};

// Storage block behind a parameter list: a count followed by type entries.
// src: reasoned name
struct TypeBlock {
    uint32_t  count;      // +0x00
    uint32_t  pad;        // +0x04
    TypeValue entries[1]; // +0x08
};

// Inline array of parameter type entries.  src: reasoned name
struct TypeArray {
    TypeBlock* block;      // +0x00
    uint16_t   count;      // +0x08
    uint16_t   capacity;   // +0x0a
};

// A native script function object.  src: reasoned name (BSScript::NativeFunction1)
struct NativeFunction {
    void*     vtbl;        // +0x00
    char      pad08[0x20];
    TypeValue returnType;  // +0x28
    TypeArray params;      // +0x30
    char      pad40[0x10];
    void*     fn;          // +0x50
};

// Saves the thread-local word and restores it when it goes out of scope.
// src: reasoned name
struct TlsGuard {
    uint32_t saved;

    explicit TlsGuard(uint32_t value) : saved(etMemContextS) { etMemContextS = value; }
    ~TlsGuard() { etMemContextS = saved; }
};

void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(NativeFunction*, const char*, const char*, bool, uint32_t);

// The vtable of BSScript::NativeFunction1<Object, void, const BSFixedString&>.
extern "C" char BSScript_NativeFunction1_BSScript_Object_void_BSFixedString_vftable[];

// Builds a native script function taking one string parameter.  src: reasoned name
NativeFunction* BSScript_NativeFunction1_BSScript_Object_void_BSFixedString_ctor(NativeFunction* self, const char* name, const char* desc,
                              void* fn)
{
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(self, name, desc, false, 1);
    self->fn = fn;
    self->vtbl = BSScript_NativeFunction1_BSScript_Object_void_BSFixedString_vftable;

    TlsGuard guard(0x12);

    // The function returns nothing.
    TypeValue ret;
    ret.raw = 0;
    ret.type = 0;
    TypeValue& retType = self->returnType;
    retType = ret;

    // Its single parameter is a string.
    TypeValue param;
    param.raw = 0;
    param.type = 2;
    self->params.block->entries[0] = param;

    return self;
}
}   // namespace ns_BSScript_NativeFunction1_BSScript_Object_void_BSFixedString_ctor

// @f4 0x1413deec0
namespace ns_BSScript_NativeFunction1_BSScript_Object_void_unsigned_int_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction1_BSScript_Object_void_unsigned_int_vftable[];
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

NativeFunction* BSScript_NativeFunction1_BSScript_Object_void_unsigned_int_ctor(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, apName, apObject, false, 1);
	apThis->pCallback = apCallback;
	apThis->vptr = BSScript_NativeFunction1_BSScript_Object_void_unsigned_int_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(3);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction1_BSScript_Object_void_unsigned_int_ctor

// @f4 0x1413df160
namespace ns_BSScript_NativeFunction1_BSScript_Object_bool_BSFixedString_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction1_BSScript_Object_bool_BSFixedString_vftable[];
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

NativeFunction* BSScript_NativeFunction1_BSScript_Object_bool_BSFixedString_ctor(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, apName, apObject, false, 1);
	apThis->pCallback = apCallback;
	apThis->vptr = BSScript_NativeFunction1_BSScript_Object_bool_BSFixedString_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(5);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(2);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction1_BSScript_Object_bool_BSFixedString_ctor

// @f4 0x1413df200
namespace ns_BSScript_NativeFunction2_BSScript_Object_void_BSFixedString_int_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction2_BSScript_Object_void_BSFixedString_int_vftable[];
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

NativeFunction* BSScript_NativeFunction2_BSScript_Object_void_BSFixedString_int_ctor(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, apName, apObject, false, 2);
	apThis->pCallback = apCallback;
	apThis->vptr = BSScript_NativeFunction2_BSScript_Object_void_BSFixedString_int_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(2);
		kArray[1].kType = TypeInfo(3);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction2_BSScript_Object_void_BSFixedString_int_ctor

// @f4 0x1413df2b0
namespace ns_BSScript_NativeFunction2_ctor_Object_BSFixedString_ArrayWrapper_Variable {
// The thread's memory context.
extern __declspec(thread) uint32_t etMemContextS;

struct BSTSmartPointerIntrusiveRefCount;

// Holds a counted reference to an intrusively reference-counted object.
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer()
    {
        T* held = ptr;
        if (held && _InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }

    T* ptr;
};

namespace BSScript
{
    class Variable;
    struct StackFrame;
    class Object;

    // A script array argument or result holding elements of the given type.
    template <class T>
    class ArrayWrapper
    {
    public:
        void* array;
    };

    // Switches the thread's memory context for the lifetime of the scope.
    struct MemoryContextScope
    {
        uint32_t previous;
        explicit MemoryContextScope(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
        ~MemoryContextScope() { etMemContextS = previous; }
    };

    // src: RTTI (ObjectTypeInfo), reference counted
    class ObjectTypeInfo
    {
    public:
        virtual ~ObjectTypeInfo();

        long refCount;
    };

    // A Papyrus type id; the low word holds the raw type.
    class TypeInfo
    {
    public:
        TypeInfo() {}
        // src: PC_PDB_2019 0x1426fcb40
        TypeInfo(const BSTSmartPointer<ObjectTypeInfo>& objectType, bool isArray);

        union
        {
            uint64_t raw;
            uint32_t type;
        };
    };

    inline TypeInfo MakeType(uint32_t type)
    {
        TypeInfo info;
        info.raw = 0;
        info.type = type;
        return info;
    }

    // The array type whose elements have the given raw type.
    inline TypeInfo MakeArrayType(TypeInfo element)
    {
        TypeInfo info;
        info.raw = element.raw;
        info.type = element.type + 10;
        return info;
    }

    struct ParameterInfo
    {
        const char* name;
        TypeInfo type;
    };

    class IVirtualMachine
    {
    public:
        virtual void Unk00();
        virtual void Unk01();
        virtual void Unk02();
        virtual void Unk03();
        virtual void Unk04();
        virtual void Unk05();
        virtual void Unk06();
        virtual void Unk07();
        virtual void Unk08();
        virtual bool GetScriptObjectType(uint32_t formType, BSTSmartPointer<ObjectTypeInfo>& objectType);

        long refCount;
    };

    // Papyrus type of a parameter holding a form of the given form type.
    inline TypeInfo FormParameterType(IVirtualMachine* vm, uint32_t formType)
    {
        BSTSmartPointer<ObjectTypeInfo> objectType;
        return vm->GetScriptObjectType(formType, objectType) ? TypeInfo(objectType, false) : MakeType(1);
    }

    namespace NF_util
    {
        // src: RTTI (??_7NativeFunctionBase@NF_util@BSScript@@6B@)
        class NativeFunctionBase
        {
        public:
            virtual ~NativeFunctionBase();

        protected:
            NativeFunctionBase(const char* name, const char* className, bool isStatic, uint32_t numParams);

        public:
            uint32_t unk08;
            const char* name;
            const char* objectName;
            const char* stateName;
            TypeInfo returnType;
            ParameterInfo* params;
            uint16_t numParams;
            uint16_t unk3A;
            uint32_t unk3C;
            bool isStatic;
            bool unk41;
            bool unk42;
            uint32_t unk44;
            const char* docString;
        };
    }

    template <class Base, class Result, class Arg1, class Arg2>
    class NativeFunction2 : public NF_util::NativeFunctionBase
    {
    public:
        typedef Result (*Callback)(IVirtualMachine*, uint32_t, Base*, Arg1, Arg2);

        NativeFunction2(const char* name, const char* className, Callback function,
                        const BSTSmartPointer<IVirtualMachine>& vm);
        virtual bool MarshallAndDispatch(Variable& self, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                                         const StackFrame& frame) const;

        Callback callback;
    };

    // src: PC_PDB_2019 0x1413df2b0
    template <>
    NativeFunction2<Object, void, const BSFixedString&, ArrayWrapper<Variable>>::NativeFunction2(const char* name, const char* className, Callback function,
                                                         const BSTSmartPointer<IVirtualMachine>& vm)
        : NativeFunctionBase(name, className, false, 2)
    {
        callback = function;
        MemoryContextScope scope(18);
        TypeInfo* result = &returnType;
        *result = MakeType(0);
        TypeInfo* paramType = &params[0].type;
        *paramType = MakeType(2);
        paramType = &params[1].type;
        *paramType = MakeArrayType(MakeType(6));
    }
}
}   // namespace ns_BSScript_NativeFunction2_ctor_Object_BSFixedString_ArrayWrapper_Variable

// @f4 0x1413df370
namespace ns_BSScript_NativeFunction2_ctor_Object_BSFixedString_Variable {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction2_vftable_Object_BSFixedString_Variable[];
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

NativeFunction* BSScript_NativeFunction2_ctor_Object_BSFixedString_Variable(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, apName, apObject, false, 2);
	apThis->pCallback = apCallback;
	apThis->vptr = BSScript_NativeFunction2_vftable_Object_BSFixedString_Variable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(2);
		kArray[1].kType = TypeInfo(6);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction2_ctor_Object_BSFixedString_Variable

// @f4 0x1413df420
namespace ns_BSScript_NativeFunction2_BSScript_Object_void_float_unsigned_int_ctor {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context


struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() { etMemContextS = saved; }

    uint32_t saved;
};

namespace BSScript
{
    // Script type descriptor: raw type id in the low dword (0 = none, 3 = int, 4 = float, 5 = bool).
    struct TypeInfo
    {
        explicit TypeInfo(uint32_t rawType) : raw(0) { type = rawType; }

        union
        {
            uint64_t raw;
            uint32_t type;
        };
    };

    struct ParameterInfo
    {
        void* name;      // 0x00
        TypeInfo type;   // 0x08
    };

    // Stand-in for BSScript::NF_util::NativeFunctionBase (src: RTTI); its constructor is BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2.
    class BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2_
    {
    public:
        BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2_(const char* name, const char* className, bool isStatic, uint32_t parameterCount);
        virtual ~BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2_();

        char pad08[0x20];
        TypeInfo returnType;         // 0x28
        ParameterInfo* parameters;   // 0x30
        char pad38[0x18];
    };

    class Object;

    // src: RTTI (vtable ??_7?$NativeFunction2@VObject@BSScript@@XMI@BSScript@@6B@)
    template <class Base, class R, class A1, class A2>
    class NativeFunction2 : public BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2_
    {
    public:
        NativeFunction2(const char* name, const char* className, void* function);
        virtual ~NativeFunction2();

        void* callback;              // 0x50
    };
}

// Registers the parameter and return types (void (float, unsigned int)) under memory context 0x12.
template <>
BSScript::NativeFunction2<BSScript::Object, void, float, uint32_t>::NativeFunction2(const char* name, const char* className, void* function)
    : BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2_(name, className, false, 2), callback(function)
{
    ScopedMemoryContext context(0x12);
    returnType = TypeInfo(0);
    const uint32_t types[2] = { 4, 3 };   // float, unsigned int
    for (uint32_t i = 0; i < 2; ++i)
        parameters[i].type = TypeInfo(types[i]);
}
}   // namespace ns_BSScript_NativeFunction2_BSScript_Object_void_float_unsigned_int_ctor

// @f4 0x1413dfbd0
namespace ns_BSScript_NativeFunction2_ctor_Object_bool_ArrayWrapper_Variable {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context


struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() { etMemContextS = saved; }

    uint32_t saved;
};

class BSFixedString;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager> class BSTSmartPointer { public: T* pPtr; };

namespace BSScript
{
    // Script type descriptor: raw type id in the low dword (0 = none, 3 = int, 4 = float, 5 = bool).
    struct TypeInfo
    {
        explicit TypeInfo(uint32_t rawType) : raw(0) { type = rawType; }
        TypeInfo MakeArray() const { TypeInfo t(*this); t.type = 0x10; return t; }

        union
        {
            uint64_t raw;
            uint32_t type;
        };
    };

    struct ParameterInfo
    {
        void* name;      // 0x00
        TypeInfo type;   // 0x08
    };

    // Stand-in for BSScript::NF_util::NativeFunctionBase (src: RTTI); its constructor is BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2.
    class BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2_
    {
    public:
        BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2_(const char* name, const char* className, bool isStatic, uint32_t parameterCount);
        virtual ~BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2_();

        char pad08[0x20];
        TypeInfo returnType;         // 0x28
        ParameterInfo* parameters;   // 0x30
        char pad38[0x18];
    };

    class Object;
    class Variable;
    class IVirtualMachine;
    template <class T> class ArrayWrapper {};

    // src: RTTI (vtable ??_7?$NativeFunction2@VObject@BSScript@@_NAEBVBSFixedString@@V?$ArrayWrapper@VVariable@BSScript@@@2@@BSScript@@6B@)
    template <class Base, class R, class A1, class A2>
    class NativeFunction2 : public BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2_
    {
    public:
        typedef R (*StubFunction)(IVirtualMachine*, uint32_t, Base*, A1, A2);

        NativeFunction2(const char* asName, const char* asObjName, StubFunction apStub, const BSTSmartPointer<IVirtualMachine, BSTSmartPointerIntrusiveRefCount>& apVM);
        virtual ~NativeFunction2();

        StubFunction pStub;          // 0x50
    };
}

// src: PC_PDB_2019 0x1413dfbd0
// Registers the parameter and return types (bool (const BSFixedString&, ArrayWrapper<Variable>)) under memory context 0x12.
template <>
BSScript::NativeFunction2<BSScript::Object, bool, const BSFixedString&, BSScript::ArrayWrapper<BSScript::Variable> >::NativeFunction2(const char* asName, const char* asObjName, StubFunction apStub, const BSTSmartPointer<IVirtualMachine, BSTSmartPointerIntrusiveRefCount>& apVM)
    : BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2_(asName, asObjName, false, 2), pStub(apStub)
{
    ScopedMemoryContext context(0x12);
    returnType = TypeInfo(5);
    const uint32_t types[2] = { 2, 6 };
    const bool isArray[2] = { false, true };
    for (uint32_t i = 0; i < 2; ++i)
    {
        TypeInfo t(types[i]);
        if (isArray[i])
            t = t.MakeArray();
        parameters[i].type = t;
    }
}
}   // namespace ns_BSScript_NativeFunction2_ctor_Object_bool_ArrayWrapper_Variable

// @f4 0x1413dfca0
namespace ns_BSScript_NativeFunction2_ctor_Object_bool_Variable {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction2_vftable_Object_bool_Variable[];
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

NativeFunction* BSScript_NativeFunction2_ctor_Object_bool_Variable(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, apName, apObject, false, 2);
	apThis->pCallback = apCallback;
	apThis->vptr = BSScript_NativeFunction2_vftable_Object_bool_Variable;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(5);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(2);
		kArray[1].kType = TypeInfo(6);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction2_ctor_Object_bool_Variable

// @f4 0x1413e04c0
namespace ns_BSScript_NativeFunction9_ctor_Object {
namespace BSScript {
class Object;
}
class TESForm;
struct BSFixedString;
extern const BSFixedString sBaseObjectNameC_BGSScriptObjectBindings;
struct VirtualMachine;
struct ObjectTypeInfo {
  virtual ~ObjectTypeInfo();
  volatile long references;
};
struct TypeInfo {
  union Data {
    uintptr_t value;
    unsigned raw;
    ObjectTypeInfo *object;
  } data;
  TypeInfo() {}
  TypeInfo(unsigned type) {
    data.value = 0;
    data.raw = type;
  }
  TypeInfo &operator=(const TypeInfo &type) {
    data = type.data;
    return *this;
  }
};
struct ObjectTypePtr {
  ObjectTypeInfo *ptr;
  ObjectTypePtr() : ptr(0) {}
  void release() {
    ObjectTypeInfo *object = ptr;
    if (object && !_InterlockedDecrement(&object->references))
      delete object;
  }
};
extern TypeInfo BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(const ObjectTypePtr &, bool) throw();
struct VMMethods {
  void (*precedingMethods[8])();
  bool (*getNamedType)(VirtualMachine *, const BSFixedString &,
                       ObjectTypePtr &);
  bool (*getType)(VirtualMachine *, unsigned, ObjectTypePtr &);
};
struct VirtualMachine {
  VMMethods *methods;
};
enum FormType { GenericForm = 0 };
enum ScriptType { None = 0, Object = 1, Integer = 3, Boolean = 5 };

template <FormType Form> inline TypeInfo formType(VirtualMachine *vm) {
  TypeInfo resolved;
  ObjectTypePtr handle;
  resolved.data =
      (vm->methods->getType(vm, Form, handle) ? BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(handle, false)
                                              : TypeInfo(Object))
          .data;
  handle.release();
  return resolved;
}
inline TypeInfo scriptObjectType(VirtualMachine *vm) {
  TypeInfo resolved;
  ObjectTypePtr handle;
  resolved.data = (vm->methods->getNamedType(vm, sBaseObjectNameC_BGSScriptObjectBindings, handle)
                       ? BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(handle, false)
                       : TypeInfo(Object))
                      .data;
  handle.release();
  return resolved;
}
struct Parameter {
  const char *name;
  TypeInfo type;
};
struct NativeFunction {
  const struct NativeDispatch *dispatch;
  unsigned references;
  const char *name;
  const char *objectName;
  const char *stateName;
  TypeInfo result;
  struct ParameterTable {
    Parameter *entries;
    unsigned short count, total;
  } parameters;
  bool isStatic;
  unsigned char flags[2];
  unsigned userFlags;
  const char *documentation;
  typedef void (*Callback)(VirtualMachine *, unsigned, BSScript::Object *,
                           BSScript::Object *, BSScript::Object *, TESForm *,
                           TESForm *, int, int, int, int, bool);
  Callback callback;
};
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned category) : previous(etMemContextS) {
    etMemContextS = category;
  }
  void restore() const { etMemContextS = previous; }
};
extern const NativeDispatch BSScript_NativeFunction9_vftable;
extern void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(NativeFunction *, const char *, const char *, bool,
                          unsigned) throw();

NativeFunction *BSScript_NativeFunction9_ctor_Object(NativeFunction *function, const char *name,
                              const char *object,
                              NativeFunction::Callback callback,
                              VirtualMachine **vm) {
  BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(function, name, object, false, 9);
  function->dispatch = &BSScript_NativeFunction9_vftable;
  function->callback = callback;
  MemoryContext context(18);
  function->result = TypeInfo(None);
  function->parameters.entries[0].type = scriptObjectType(*vm);
  function->parameters.entries[1].type = scriptObjectType(*vm);
  function->parameters.entries[2].type = formType<GenericForm>(*vm);
  function->parameters.entries[3].type = formType<GenericForm>(*vm);
  function->parameters.entries[4].type = TypeInfo(Integer);
  function->parameters.entries[5].type = TypeInfo(Integer);
  function->parameters.entries[6].type = TypeInfo(Integer);
  function->parameters.entries[7].type = TypeInfo(Integer);
  function->parameters.entries[8].type = TypeInfo(Boolean);
  context.restore();
  return function;
}
}   // namespace ns_BSScript_NativeFunction9_ctor_Object

// @f4 0x1413e0750
namespace ns_BSScript_NativeLatentFunction1_ctor_Object {
extern const void* const BSScript_NativeLatentFunction1_vftable_Object; // ??_7?$NativeLatentFunction1@VObject@BSScript@@VVariable@2@AEBVBSFixedString@@@BSScript@@6B@

namespace BSScript {

// A script variable type; the raw value holds either a basic type id or a class pointer.
struct TypeInfo {
    TypeInfo() {}
    explicit TypeInfo(uint32_t type)
    {
        raw = 0;
        basicType = type;
    }
    TypeInfo& operator=(const TypeInfo& other)
    {
        raw = other.raw;
        return *this;
    }
    union {
        uint64_t raw;
        uint32_t basicType;
    };
};

// NativeLatentFunction1<BSScript::Object, Variable, ...> (vtable ??_7?$NativeLatentFunction1@VObject@BSScript@@VVariable@2@AEBVBSFixedString@@@BSScript@@6B@): a latent native member function of BSScript::Object.
class ObjectLatentNativeFunction1
{
public:
    typedef void* Callback;

    ObjectLatentNativeFunction1(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo latentReturnType;
    char unk30[0x12];
    bool isLatent;
};
}

void BSScript_NativeFunction1_BSScript_Object_bool_BSFixedString_ctor(BSScript::ObjectLatentNativeFunction1* function, const char* name, const char* className,
                   BSScript::ObjectLatentNativeFunction1::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction1<BSScript::Object, Variable, ...> vtable); Variable is script type 6
ObjectLatentNativeFunction1::ObjectLatentNativeFunction1(const char* name, const char* className, Callback callback, TypeInfo extra)
{
    BSScript_NativeFunction1_BSScript_Object_bool_BSFixedString_ctor(this, name, className, callback, extra);
    vtable = &BSScript_NativeLatentFunction1_vftable_Object;
    extra = TypeInfo(6); // the forwarded argument is dead here and holds the latent return type
    latentReturnType = extra;
    isLatent = true;
}
}
}   // namespace ns_BSScript_NativeLatentFunction1_ctor_Object

// @f4 0x1413e07a0
namespace ns_BSScript_NativeLatentFunction2_ctor_ArrayWrapper {
extern const void* const BSScript_NativeLatentFunction2_vftable_ArrayWrapper; // ??_7?$NativeLatentFunction2@VObject@BSScript@@VVariable@2@AEBVBSFixedString@@V?$ArrayWrapper@VVariable@BSScript@@@2@@BSScript@@6B@

namespace BSScript {

// A script variable type; the raw value holds either a basic type id or a class pointer.
struct TypeInfo {
    TypeInfo() {}
    explicit TypeInfo(uint32_t type)
    {
        raw = 0;
        basicType = type;
    }
    TypeInfo& operator=(const TypeInfo& other)
    {
        raw = other.raw;
        return *this;
    }
    union {
        uint64_t raw;
        uint32_t basicType;
    };
};

// NativeLatentFunction2<BSScript::Object, Variable, ...> (vtable ??_7?$NativeLatentFunction2@VObject@BSScript@@VVariable@2@AEBVBSFixedString@@V?$ArrayWrapper@VVariable@BSScript@@@2@@BSScript@@6B@): a latent native member function of BSScript::Object.
class ObjectLatentNativeFunction2
{
public:
    typedef void* Callback;

    ObjectLatentNativeFunction2(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo latentReturnType;
    char unk30[0x12];
    bool isLatent;
};
}

void BSScript_NativeFunction2_ctor_ArrayWrapper_Variable(BSScript::ObjectLatentNativeFunction2* function, const char* name, const char* className,
                   BSScript::ObjectLatentNativeFunction2::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction2<BSScript::Object, Variable, ...> vtable); Variable is script type 6
ObjectLatentNativeFunction2::ObjectLatentNativeFunction2(const char* name, const char* className, Callback callback, TypeInfo extra)
{
    BSScript_NativeFunction2_ctor_ArrayWrapper_Variable(this, name, className, callback, extra);
    vtable = &BSScript_NativeLatentFunction2_vftable_ArrayWrapper;
    extra = TypeInfo(6); // the forwarded argument is dead here and holds the latent return type
    latentReturnType = extra;
    isLatent = true;
}
}
}   // namespace ns_BSScript_NativeLatentFunction2_ctor_ArrayWrapper

// @f4 0x1413e07f0
namespace ns_BSScript_NativeLatentFunction2_ctor_Object_Variable {
extern const void* const BSScript_NativeLatentFunction2_vftable_Object_Variable; // ??_7?$NativeLatentFunction2@VObject@BSScript@@XAEBVBSFixedString@@VVariable@2@@BSScript@@6B@

namespace BSScript {

// A script variable type; the raw value holds either a basic type id or a class pointer.
struct TypeInfo {
    TypeInfo() {}
    explicit TypeInfo(uint32_t type)
    {
        raw = 0;
        basicType = type;
    }
    TypeInfo& operator=(const TypeInfo& other)
    {
        raw = other.raw;
        return *this;
    }
    union {
        uint64_t raw;
        uint32_t basicType;
    };
};

// NativeLatentFunction2<BSScript::Object, void, ...> (vtable ??_7?$NativeLatentFunction2@VObject@BSScript@@XAEBVBSFixedString@@VVariable@2@@BSScript@@6B@): a latent native member function of BSScript::Object.
class ObjectLatentNativeFunction2
{
public:
    typedef void* Callback;

    ObjectLatentNativeFunction2(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo latentReturnType;
    char unk30[0x12];
    bool isLatent;
};
}

void BSScript_NativeFunction2_ctor_Object_bool_Variable(BSScript::ObjectLatentNativeFunction2* function, const char* name, const char* className,
                   BSScript::ObjectLatentNativeFunction2::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction2<BSScript::Object, void, ...> vtable); void is script type 0
ObjectLatentNativeFunction2::ObjectLatentNativeFunction2(const char* name, const char* className, Callback callback, TypeInfo extra)
{
    BSScript_NativeFunction2_ctor_Object_bool_Variable(this, name, className, callback, extra);
    vtable = &BSScript_NativeLatentFunction2_vftable_Object_Variable;
    extra = TypeInfo(0); // the forwarded argument is dead here and holds the latent return type
    latentReturnType = extra;
    isLatent = true;
}
}
}   // namespace ns_BSScript_NativeLatentFunction2_ctor_Object_Variable

// @f4 0x1413e08c0
namespace ns_GameScript_AnimCallbackMgr_AnimEvent_ctor_uint {
void BSFixedString_ctor_2(char*, void*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* GameScript_AnimCallbackMgr_AnimEvent_ctor_uint(char* p0, uint32_t p1, void* p2)
{
    *reinterpret_cast<uint32_t*>(p0) = p1;
    BSFixedString_ctor_2((p0 + 0x8), p2);
    return p0;
}
}   // namespace ns_GameScript_AnimCallbackMgr_AnimEvent_ctor_uint

// @f4 0x1413e0940
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_9581e4b0_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_9581e4b0_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_9581e4b0_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_9581e4b0_dtor

// @f4 0x1413e0960
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_87513c01_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_87513c01_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_87513c01_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_87513c01_dtor

// @f4 0x1413e0980
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ef55d7a0_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_ef55d7a0_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_ef55d7a0_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ef55d7a0_dtor

// @f4 0x1413e0ba0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_87513c01 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_87513c01 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_87513c01* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_87513c01* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_87513c01* CachedErrorMessageImpl_87513c01::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_87513c01

// @f4 0x1413e0c10
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_9581e4b0 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_9581e4b0 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_9581e4b0* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_9581e4b0* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_9581e4b0* CachedErrorMessageImpl_9581e4b0::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_9581e4b0

// @f4 0x1413e0c80
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_ef55d7a0 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_ef55d7a0 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_ef55d7a0* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_ef55d7a0* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_ef55d7a0* CachedErrorMessageImpl_ef55d7a0::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_ef55d7a0

// @f4 0x1413e0cf0
namespace ns_BSScript_NativeFunction0_BSScript_Object_void_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_BSScript_Object_void_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction0_BSScript_Object_void_scalar_deleting_dtor

// @f4 0x1413e0d50
namespace ns_BSScript_NativeFunction0_BSScript_Object_bool_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_BSScript_Object_bool_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction0_BSScript_Object_bool_scalar_deleting_dtor

// @f4 0x1413e0db0
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_BSTSmartPointer {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_dtor_BSTSmartPointer(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_BSTSmartPointer

// @f4 0x1413e0e10
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_Object_BSFixedString {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_dtor_Object_BSFixedString(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_Object_BSFixedString

// @f4 0x1413e0e70
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_Object_BGSScriptObjectBindings {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_dtor_Object_BGSScriptObjectBindings(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_Object_BGSScriptObjectBindings

// @f4 0x1413e0ed0
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_Object_BGSScriptObjectBindings_2 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_dtor_Object_BGSScriptObjectBindings_2(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_Object_BGSScriptObjectBindings_2

// @f4 0x1413e0f30
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_Object_TESForm {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_dtor_Object_TESForm(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_Object_TESForm

// @f4 0x1413e0f90
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_Object_bool_BSFixedString {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_dtor_Object_bool_BSFixedString(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_Object_bool_BSFixedString

// @f4 0x1413e0ff0
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_Object_int {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_dtor_Object_int(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_Object_int

// @f4 0x1413e1050
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_Object_BSFixedString_ArrayWrapper {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_dtor_Object_BSFixedString_ArrayWrapper(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_Object_BSFixedString_ArrayWrapper

// @f4 0x1413e10b0
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_Object_BSFixedString_Variable {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_dtor_Object_BSFixedString_Variable(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_Object_BSFixedString_Variable

// @f4 0x1413e1110
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_Object_float {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_dtor_Object_float(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_Object_float

// @f4 0x1413e1170
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_Object_BSFixedString_BGSScriptObjectBindings {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_dtor_Object_BSFixedString_BGSScriptObjectBindings(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_Object_BSFixedString_BGSScriptObjectBindings

// @f4 0x1413e11d0
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_Object_BGSScriptObjectBindings {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_dtor_Object_BGSScriptObjectBindings(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_Object_BGSScriptObjectBindings

// @f4 0x1413e1230
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_Object_Actor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_dtor_Object_Actor(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_Object_Actor

// @f4 0x1413e1290
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_Object_TESObjectREFR_BSFixedString {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_dtor_Object_TESObjectREFR_BSFixedString(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_Object_TESObjectREFR_BSFixedString

// @f4 0x1413e12f0
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_Object_TESObjectREFR {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_dtor_Object_TESObjectREFR(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_Object_TESObjectREFR

// @f4 0x1413e1350
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_Object_bool_BSFixedString_ArrayWrapper {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_dtor_Object_bool_BSFixedString_ArrayWrapper(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_Object_bool_BSFixedString_ArrayWrapper

// @f4 0x1413e13b0
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_Object_bool_BSFixedString_Variable {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_dtor_Object_bool_BSFixedString_Variable(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_Object_bool_BSFixedString_Variable

// @f4 0x1413e1410
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_Object_bool_BGSScriptObjectBindings {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_dtor_Object_bool_BGSScriptObjectBindings(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_Object_bool_BGSScriptObjectBindings

// @f4 0x1413e1470
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_Object_bool_TESObjectREFR_BSFixedString {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_dtor_Object_bool_TESObjectREFR_BSFixedString(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_Object_bool_TESObjectREFR_BSFixedString

// @f4 0x1413e14d0
namespace ns_BSScript_NativeFunction3_scalar_deleting_dtor_Object {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction3_scalar_deleting_dtor_Object(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction3_scalar_deleting_dtor_Object

// @f4 0x1413e1530
namespace ns_BSScript_NativeFunction4_scalar_deleting_dtor_Object_TESForm {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction4_scalar_deleting_dtor_Object_TESForm(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction4_scalar_deleting_dtor_Object_TESForm

// @f4 0x1413e1590
namespace ns_BSScript_NativeFunction4_scalar_deleting_dtor_Object_BSFixedString {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction4_scalar_deleting_dtor_Object_BSFixedString(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction4_scalar_deleting_dtor_Object_BSFixedString

// @f4 0x1413e15f0
namespace ns_BSScript_NativeFunction9_scalar_deleting_dtor_Object {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction9_scalar_deleting_dtor_Object(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeFunction9_scalar_deleting_dtor_Object

// @f4 0x1413e1650
namespace ns_BSScript_NativeLatentFunction1_scalar_deleting_dtor_Object {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeLatentFunction1_scalar_deleting_dtor_Object(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeLatentFunction1_scalar_deleting_dtor_Object

// @f4 0x1413e16b0
namespace ns_BSScript_NativeLatentFunction2_scalar_deleting_dtor_ArrayWrapper {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeLatentFunction2_scalar_deleting_dtor_ArrayWrapper(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeLatentFunction2_scalar_deleting_dtor_ArrayWrapper

// @f4 0x1413e1710
namespace ns_BSScript_NativeLatentFunction2_scalar_deleting_dtor_Object_Variable {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeLatentFunction2_scalar_deleting_dtor_Object_Variable(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NativeLatentFunction2_scalar_deleting_dtor_Object_Variable

// @f4 0x1413e1770
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_0b964dbe {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

namespace BSScript
{
class Variable;
}

template <class T>
class BSScrapArray;

// The stored callable of a std::function<bool(BSScrapArray<BSScript::Variable>&)> that lives on the game heap.
class ArgumentsCallback : public std::_Func_base<bool, BSScrapArray<BSScript::Variable>&>
{
public:
    ArgumentsCallback* std_Func_impl_scalar_deleting_dtor_lambda_0b964dbe(uint32_t flags);
};

// Deleting destructor: tears down to the std::function base and frees the object when asked to.
ArgumentsCallback* ArgumentsCallback::std_Func_impl_scalar_deleting_dtor_lambda_0b964dbe(uint32_t flags)
{
    this->std::_Func_base<bool, BSScrapArray<BSScript::Variable>&>::~_Func_base();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_0b964dbe

// @f4 0x1413e17c0
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_6b0764d4 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSScrapArray[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_lambda_6b0764d4(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSScrapArray;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_6b0764d4

// @f4 0x1413e1990
namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_Object_0 {
struct PapyrusVariable
{
    union
    {
        uint64_t rawType;
        uint32_t type;
    };
    uint64_t value;

    PapyrusVariable()
    {
        rawType = 0;
        type = 0;
        value = 0;
    }
};

extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern PapyrusVariable BSScript_Variable_QNoneValue_noneVar;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();
extern "C" int atexit_atonexit(void (*func)());
extern "C" void** BSScript_Variable_AsObjectReference(void* stack);
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction)(void* vm, uint32_t stackID, void* argument);

// src: reasoned name (unpacks one argument, calls the static native function pointer, then resets the result to none)
bool CallNativeFunction(void* stack, NativeFunction function, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    bool succeeded = true;
    void* argument = *BSScript_Variable_AsObjectReference(stack);
    if (argument)
        function(vm, stackID, argument);
    else
        succeeded = false;
    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1)) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.rawType = 0;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        BSScript_Variable_QNoneValue_noneVar.value = 0;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    PapyrusVariable none;
    BSScript_Variable_Assign(&none, &BSScript_Variable_QNoneValue_noneVar);
    uint64_t swapped = result->rawType;
    result->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = result->value;
    result->value = swapped;
    BSScript_Variable_Cleanup(&none);
    return succeeded;
}
}   // namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_Object_0

// @f4 0x1413e1a70
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_Object_BSFixedString_0 {
struct PapyrusVariable
{
    union
    {
        uint64_t rawType;
        uint32_t type;
    };
    uint64_t value;

    PapyrusVariable()
    {
        rawType = 0;
        type = 0;
        value = 0;
    }
};

extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern PapyrusVariable BSScript_Variable_QNoneValue_noneVar;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();
extern "C" int atexit_atonexit(void (*func)());
extern "C" void** BSScript_Variable_AsObjectReference(void* stack);
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction)(void* vm, uint32_t stackID, void* argument, void* object);

// src: reasoned name (unpacks one argument, calls the native function pointer, then resets the result to none)
bool CallNativeFunction(void* stack, NativeFunction function, void* object, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    bool succeeded = true;
    void* argument = *BSScript_Variable_AsObjectReference(stack);
    if (argument)
        function(vm, stackID, argument, object);
    else
        succeeded = false;
    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1)) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.rawType = 0;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        BSScript_Variable_QNoneValue_noneVar.value = 0;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    PapyrusVariable none;
    BSScript_Variable_Assign(&none, &BSScript_Variable_QNoneValue_noneVar);
    uint64_t swapped = result->rawType;
    result->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = result->value;
    result->value = swapped;
    BSScript_Variable_Cleanup(&none);
    return succeeded;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_Object_BSFixedString_0

// @f4 0x1413e1b50
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_Object_int {
struct PapyrusVariable
{
    union
    {
        uint64_t rawType;
        uint32_t type;
    };
    uint64_t value;

    PapyrusVariable()
    {
        rawType = 0;
        type = 0;
        value = 0;
    }
};

extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern PapyrusVariable BSScript_Variable_QNoneValue_noneVar;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();
extern "C" int atexit_atonexit(void (*func)());
extern "C" void** BSScript_Variable_AsObjectReference(void* stack);
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction)(void* vm, uint32_t stackID, void* object, void* first, uint32_t second);

// src: reasoned name (unpacks the object, calls the native function pointer with 2 more arguments, then resets the result to none)
bool CallNativeFunction(void* stack, NativeFunction function, void* first, uint32_t second, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    bool succeeded = true;
    void* object = *BSScript_Variable_AsObjectReference(stack);
    if (object)
        function(vm, stackID, object, first, second);
    else
        succeeded = false;
    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1)) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.rawType = 0;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        BSScript_Variable_QNoneValue_noneVar.value = 0;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    PapyrusVariable none;
    BSScript_Variable_Assign(&none, &BSScript_Variable_QNoneValue_noneVar);
    uint64_t swapped = result->rawType;
    result->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = result->value;
    result->value = swapped;
    BSScript_Variable_Cleanup(&none);
    return succeeded;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_Object_int

// @f4 0x1413e1c40
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_Object_BSFixedString_ArrayWrapper_0 {
struct PapyrusVariable;
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

struct PapyrusVariable
{
    union
    {
        uint64_t rawType;
        uint32_t type;
    };
    uint64_t value;

    PapyrusVariable()
    {
        rawType = 0;
        type = 0;
        value = 0;
    }
    PapyrusVariable(const PapyrusVariable& other)
    {
        rawType = 0;
        type = 0;
        value = 0;
        BSScript_Variable_Assign(this, &other);
    }
};

extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern PapyrusVariable BSScript_Variable_QNoneValue_noneVar;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();
extern "C" int atexit_atonexit(void (*func)());
extern "C" void** BSScript_Variable_AsObjectReference(void* stack);

typedef void (*NativeFunction)(void* vm, uint32_t stackID, void* object, void* first, PapyrusVariable second);

// src: reasoned name (unpacks the object, calls the native function pointer with an argument and a variable, then resets the result to none)
bool CallNativeFunction(void* stack, NativeFunction function, void* first, PapyrusVariable second, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    bool succeeded = true;
    void* object = *BSScript_Variable_AsObjectReference(stack);
    if (object)
        function(vm, stackID, object, first, second);
    else
        succeeded = false;
    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1)) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.rawType = 0;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        BSScript_Variable_QNoneValue_noneVar.value = 0;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    {
        PapyrusVariable none;
        BSScript_Variable_Assign(&none, &BSScript_Variable_QNoneValue_noneVar);
        uint64_t swapped = result->rawType;
        result->rawType = none.rawType;
        none.rawType = swapped;
        swapped = none.value;
        none.value = result->value;
        result->value = swapped;
        BSScript_Variable_Cleanup(&none);
    }
    BSScript_Variable_Cleanup(&second);
    return succeeded;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_Object_BSFixedString_ArrayWrapper_0

// @f4 0x1413e1d70
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_Object_BSFixedString_0_BGSScriptObjectBindings {
struct PapyrusVariable;
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

struct PapyrusVariable
{
    union
    {
        uint64_t rawType;
        uint32_t type;
    };
    uint64_t value;

    PapyrusVariable()
    {
        rawType = 0;
        type = 0;
        value = 0;
    }
    PapyrusVariable(const PapyrusVariable& other)
    {
        rawType = 0;
        type = 0;
        value = 0;
        BSScript_Variable_Assign(this, &other);
    }
};

extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern PapyrusVariable BSScript_Variable_QNoneValue_noneVar;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();
extern "C" int atexit_atonexit(void (*func)());
extern "C" void** BSScript_Variable_AsObjectReference(void* stack);

typedef void (*NativeFunction)(void* vm, uint32_t stackID, void* object, void* first, PapyrusVariable second);

// src: reasoned name (unpacks the object, calls the native function pointer with an argument and a variable, then resets the result to none)
bool CallNativeFunction(void* stack, NativeFunction function, void* first, PapyrusVariable second, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    bool succeeded = true;
    void* object = *BSScript_Variable_AsObjectReference(stack);
    if (object)
        function(vm, stackID, object, first, second);
    else
        succeeded = false;
    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1)) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.rawType = 0;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        BSScript_Variable_QNoneValue_noneVar.value = 0;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    {
        PapyrusVariable none;
        BSScript_Variable_Assign(&none, &BSScript_Variable_QNoneValue_noneVar);
        uint64_t swapped = result->rawType;
        result->rawType = none.rawType;
        none.rawType = swapped;
        swapped = none.value;
        none.value = result->value;
        result->value = swapped;
        BSScript_Variable_Cleanup(&none);
    }
    BSScript_Variable_Cleanup(&second);
    return succeeded;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_Object_BSFixedString_0_BGSScriptObjectBindings

// @f4 0x1413e1ea0
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_Object_0_BGSScriptObjectBindings {
struct PapyrusVariable
{
    union
    {
        uint64_t rawType;
        uint32_t type;
    };
    uint64_t value;

    PapyrusVariable()
    {
        rawType = 0;
        type = 0;
        value = 0;
    }
};

extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern PapyrusVariable BSScript_Variable_QNoneValue_noneVar;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();
extern "C" int atexit_atonexit(void (*func)());
extern "C" void** BSScript_Variable_AsObjectReference(void* stack);
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction)(void* vm, uint32_t stackID, void* object, uint32_t first);

// src: reasoned name (unpacks the object, calls the native function pointer with 1 more argument, then resets the result to none)
bool CallNativeFunction(void* stack, NativeFunction function, uint32_t first, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    bool succeeded = true;
    void* object = *BSScript_Variable_AsObjectReference(stack);
    if (object)
        function(vm, stackID, object, first);
    else
        succeeded = false;
    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1)) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.rawType = 0;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        BSScript_Variable_QNoneValue_noneVar.value = 0;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    PapyrusVariable none;
    BSScript_Variable_Assign(&none, &BSScript_Variable_QNoneValue_noneVar);
    uint64_t swapped = result->rawType;
    result->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = result->value;
    result->value = swapped;
    BSScript_Variable_Cleanup(&none);
    return succeeded;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_Object_0_BGSScriptObjectBindings

// @f4 0x1413e1f80
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_Object_float {
struct PapyrusVariable
{
    union
    {
        uint64_t rawType;
        uint32_t type;
    };
    uint64_t value;

    PapyrusVariable()
    {
        rawType = 0;
        type = 0;
        value = 0;
    }
};

extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern PapyrusVariable BSScript_Variable_QNoneValue_noneVar;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();
extern "C" int atexit_atonexit(void (*func)());
extern "C" void** BSScript_Variable_AsObjectReference(void* stack);
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction)(void* vm, uint32_t stackID, void* object, float first, uint32_t second);

// src: reasoned name (unpacks the object, calls the native function pointer with 2 more arguments, then resets the result to none)
bool CallNativeFunction(void* stack, NativeFunction function, float first, uint32_t second, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    bool succeeded = true;
    void* object = *BSScript_Variable_AsObjectReference(stack);
    if (object)
        function(vm, stackID, object, first, second);
    else
        succeeded = false;
    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1)) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.rawType = 0;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        BSScript_Variable_QNoneValue_noneVar.value = 0;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    PapyrusVariable none;
    BSScript_Variable_Assign(&none, &BSScript_Variable_QNoneValue_noneVar);
    uint64_t swapped = result->rawType;
    result->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = result->value;
    result->value = swapped;
    BSScript_Variable_Cleanup(&none);
    return succeeded;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_Object_float

// @f4 0x1413e2070
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_Object_Actor {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_NativeFunction2_StubHandler_CallStub_Object_Actor: reads the item through BSScript_Variable_AsObjectReference and hands it to a callback with two extra values; then the
// script result is reset to a copy of the empty value (a static built on first use). Returns false when there is no
// item.
// Variable and TypeInfo are private stand-ins after CommonLibF4 (BSScript.h); the item and its source are opaque.

class Item;
class ItemSource;

class TypeInfo
{
public:
    TypeInfo(uint32_t type) { data.rawType = type; }

    union D
    {
        D() : complexTypeInfo(0) {}

        uint32_t rawType;
        void* complexTypeInfo;
    } data;
};

class Variable;
void BSScript_Variable_Assign(Variable* variable, const Variable* source);   // VMValue::Set (src: F4SE 0.6.23 PapyrusValue.h)
void BSScript_Variable_Cleanup(Variable* variable);                          // VMValue::Destroy (src: F4SE 0.6.23 PapyrusValue.h)

class Variable
{
public:
    Variable() : varType(0) { value.p = 0; }
    Variable(const Variable& source) : varType(0) { value.p = 0; BSScript_Variable_Assign(this, &source); }
    ~Variable() { BSScript_Variable_Cleanup(this); }

    void Swap(Variable& other)
    {
        TypeInfo type = varType;
        varType = other.varType;
        other.varType = type;
        void* p = value.p;
        value.p = other.value.p;
        other.value.p = p;
    }

    TypeInfo varType;
    union
    {
        void* p;
    } value;
};

extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;   // guard bit of the empty value
extern Variable BSScript_Variable_QNoneValue_noneVar;   // the empty value
void atexit_BSScript_Variable_QNoneValue_noneVar();            // its destructor, run at exit
int atexit_atonexit(void (*function)());   // atexit

static inline const Variable& EmptyVariable()
{
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0)
    {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        new (&BSScript_Variable_QNoneValue_noneVar) Variable;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    return BSScript_Variable_QNoneValue_noneVar;
}

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, void* extra, void* secondExtra);

Item** BSScript_Variable_AsObjectReference(ItemSource* source);

bool BSScript_NativeFunction2_StubHandler_CallStub_Object_Actor(ItemSource* source, ItemCallback callback, void* extra, void* secondExtra, void* context, uint32_t argument,
                   Variable* result)
{
    bool found = true;
    Item* item = *BSScript_Variable_AsObjectReference(source);
    if (item)
        callback(context, argument, item, extra, secondExtra);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*result);
    return found;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_Object_Actor

// @f4 0x1413e2160
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_Object_0_BGSScriptObjectBindings_2 {
struct PapyrusVariable
{
    union
    {
        uint64_t rawType;
        uint32_t type;
    };
    uint64_t value;

    PapyrusVariable()
    {
        rawType = 0;
        type = 0;
        value = 0;
    }
};

extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern PapyrusVariable BSScript_Variable_QNoneValue_noneVar;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();
extern "C" int atexit_atonexit(void (*func)());
extern "C" void** BSScript_Variable_AsObjectReference(void* stack);
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction)(void* vm, uint32_t stackID, void* argument, void* object);

// src: reasoned name (unpacks one argument, calls the native function pointer, then resets the result to none)
bool CallNativeFunction(void* stack, NativeFunction function, void* object, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    bool succeeded = true;
    void* argument = *BSScript_Variable_AsObjectReference(stack);
    if (argument)
        function(vm, stackID, argument, object);
    else
        succeeded = false;
    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1)) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.rawType = 0;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        BSScript_Variable_QNoneValue_noneVar.value = 0;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    PapyrusVariable none;
    BSScript_Variable_Assign(&none, &BSScript_Variable_QNoneValue_noneVar);
    uint64_t swapped = result->rawType;
    result->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = result->value;
    result->value = swapped;
    BSScript_Variable_Cleanup(&none);
    return succeeded;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_Object_0_BGSScriptObjectBindings_2

// @f4 0x1413e2240
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_Object_BSFixedString_0_BGSScriptObjectBindings_2 {
struct VirtualMachine;
struct VMObject;
struct VMValue;

// The type of a script variable; the low 32 bits hold the raw type code.
struct VMTypeInfo
{
    union
    {
        uint64_t rawType;
        uint32_t typeCode;
    };

    VMTypeInfo() : rawType(0) { typeCode = 0; }
};

struct VMVariable;

void BSScript_Variable_Assign(VMVariable* variable, const VMVariable* source) throw();
void BSScript_Variable_Cleanup(VMVariable* variable) throw();

// A script variable: its type and value.
struct VMVariable
{
    VMTypeInfo type;
    uint64_t value;

    VMVariable() : value(0) {}
    ~VMVariable() { BSScript_Variable_Cleanup(this); }
    VMVariable& operator=(const VMVariable& source)
    {
        BSScript_Variable_Assign(this, &source);
        return *this;
    }

    void Swap(VMVariable& other)
    {
        VMTypeInfo otherType = other.type;
        other.type = type;
        type = otherType;
        uint64_t otherValue = other.value;
        other.value = value;
        value = otherValue;
    }
};

extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
extern VMVariable BSScript_Variable_QNoneValue_noneVar;
int atexit_atonexit(void (*function)());
void atexit_BSScript_Variable_QNoneValue_noneVar_address();

VMObject** BSScript_Variable_AsObjectReference(VMValue* value);

typedef void (*NativeCallback)(void* baseValue, uint32_t argument, VMObject* object, VirtualMachine* vm, uint64_t stackID);

// Calls a native callback that returns nothing on the bound object; the script result is set to none.
bool BSScript_NativeFunction2_StubHandler_CallStub_Object_BSFixedString_0(VMValue* self, NativeCallback callback, VirtualMachine* vm, uint64_t stackID, void* baseValue,
                   uint32_t argument, VMVariable* result)
{
    bool called = true;
    VMObject* object = *BSScript_Variable_AsObjectReference(self);
    if (object)
        callback(baseValue, argument, object, vm, stackID);
    else
        called = false;

    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1))
    {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        new (&BSScript_Variable_QNoneValue_noneVar) VMVariable();
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar_address);
    }
    VMVariable none;
    none = BSScript_Variable_QNoneValue_noneVar;
    result->Swap(none);
    return called;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_Object_BSFixedString_0_BGSScriptObjectBindings_2

// @f4 0x1413e2330
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_Object_0 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_NativeFunction2_StubHandler_CallStub_Object_0: reads the item through BSScript_Variable_AsObjectReference and hands it to a callback with two extra values; then the
// script result is reset to a copy of the empty value (a static built on first use). Returns false when there is no
// item.
// Variable and TypeInfo are private stand-ins after CommonLibF4 (BSScript.h); the item and its source are opaque.

class Item;
class ItemSource;

class TypeInfo
{
public:
    TypeInfo(uint32_t type) { data.rawType = type; }

    union D
    {
        D() : complexTypeInfo(0) {}

        uint32_t rawType;
        void* complexTypeInfo;
    } data;
};

class Variable;
void BSScript_Variable_Assign(Variable* variable, const Variable* source);   // VMValue::Set (src: F4SE 0.6.23 PapyrusValue.h)
void BSScript_Variable_Cleanup(Variable* variable);                          // VMValue::Destroy (src: F4SE 0.6.23 PapyrusValue.h)

class Variable
{
public:
    Variable() : varType(0) { value.p = 0; }
    Variable(const Variable& source) : varType(0) { value.p = 0; BSScript_Variable_Assign(this, &source); }
    ~Variable() { BSScript_Variable_Cleanup(this); }

    void Swap(Variable& other)
    {
        TypeInfo type = varType;
        varType = other.varType;
        other.varType = type;
        void* p = value.p;
        value.p = other.value.p;
        other.value.p = p;
    }

    TypeInfo varType;
    union
    {
        void* p;
    } value;
};

extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;   // guard bit of the empty value
extern Variable BSScript_Variable_QNoneValue_noneVar;   // the empty value
void atexit_BSScript_Variable_QNoneValue_noneVar();            // its destructor, run at exit
int atexit_atonexit(void (*function)());   // atexit

static inline const Variable& EmptyVariable()
{
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0)
    {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        new (&BSScript_Variable_QNoneValue_noneVar) Variable;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    return BSScript_Variable_QNoneValue_noneVar;
}

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, void* extra, void* secondExtra);

Item** BSScript_Variable_AsObjectReference(ItemSource* source);

bool BSScript_NativeFunction2_StubHandler_CallStub_Object_0(ItemSource* source, ItemCallback callback, void* extra, void* secondExtra, void* context, uint32_t argument,
                   Variable* result)
{
    bool found = true;
    Item* item = *BSScript_Variable_AsObjectReference(source);
    if (item)
        callback(context, argument, item, extra, secondExtra);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*result);
    return found;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_Object_0

// @f4 0x1413e2420
namespace ns_BSScript_NativeFunction3_StubHandler_CallStub_Object {
// src: PDB 1.10.155
namespace BSScript {
    class IVirtualMachine;
    class Object;
    namespace Internal { class VirtualMachine; }
    union TypeData {
        void *pComplexTypeInfo;
        unsigned int eRawType;
    };
    struct TypeInfo {
        TypeData uData;
    };
    struct Variable {
        TypeInfo VarType;
        unsigned __int64 uiValue;
    };
    struct ObjectRefHolder {
        Object *pPtr;
    };
}

extern "C" {
    extern unsigned __int64 BSScript_Variable_QNoneValue_noneVar; // QNoneValue.VarType.uData.pComplexTypeInfo
    extern unsigned __int64 noneVar_uiValue; // QNoneValue.uiValue
    extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;     // QNoneValue init guard

    // BSScript::Variable::AsObjectReference  // src: PDB 1.10.155
    BSScript::ObjectRefHolder * __fastcall BSScript_Variable_AsObjectReference(BSScript::Variable *arSelf);
    // BSScript::Variable::Cleanup  // src: PDB 1.10.155
    void __fastcall BSScript_Variable_Cleanup(BSScript::Variable *a_this);
    // BSScript::Variable::Assign  // src: PDB 1.10.155
    void __fastcall BSScript_Variable_Assign(BSScript::Variable *a_this, BSScript::Variable *a_rhs);
    // atexit destructor thunk  // src: PDB 1.10.155
    void __cdecl atexit_BSScript_Variable_QNoneValue_noneVar(void);
    // atexit  // src: PDB 1.10.155
    int __cdecl atexit_atonexit(void (__cdecl *)(void));
}

// BSScript::NativeFunction3<BSScript::Object,void,BSScript::Object *,BSScript::Object *,float>::StubHandler<void,BSScript::Object *,BSScript::Object *,float,0,BSScript::NativeFunction3<BSScript::Object,void,BSScript::Object *,BSScript::Object *,float>::DummyStruct>::CallStub  // src: PDB 1.10.155
bool __fastcall BSScript_NativeFunction3_StubHandler_CallStub_Object(
    BSScript::Variable *arSelf,
    void (__fastcall *apStub)(BSScript::Internal::VirtualMachine *, unsigned int, BSScript::Object *, BSScript::Object *, BSScript::Object *, float),
    BSScript::Object *p1,
    BSScript::Object *p2,
    float p3,
    BSScript::Internal::VirtualMachine *apVM,
    unsigned int auiStackID,
    BSScript::Variable *arRetValue)
{
    bool result = true;
    BSScript::Object *pPtr = BSScript_Variable_AsObjectReference(arSelf)->pPtr;
    if (pPtr) {
        apStub(apVM, auiStackID, pPtr, p1, p2, p3);
    } else {
        result = false;
    }

    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar = 0;
        *(unsigned int *)&BSScript_Variable_QNoneValue_noneVar = 0;
        noneVar_uiValue = 0;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }

    BSScript::Variable tempVar;
    tempVar.VarType.uData.pComplexTypeInfo = 0;
    tempVar.VarType.uData.eRawType = 0;
    tempVar.uiValue = 0;
    BSScript_Variable_Assign(&tempVar, (BSScript::Variable *)&BSScript_Variable_QNoneValue_noneVar);

    std::swap(tempVar.VarType.uData, arRetValue->VarType.uData);
    std::swap(tempVar.uiValue, arRetValue->uiValue);

    BSScript_Variable_Cleanup(&tempVar);
    return result;
}
}   // namespace ns_BSScript_NativeFunction3_StubHandler_CallStub_Object

// @f4 0x1413e2520
namespace ns_BSScript_NativeFunction9_StubHandler_CallStub_Object {
struct Variable {
    uint64_t type;
    uint64_t raw;
};

extern "C" {
    void** BSScript_Variable_AsObjectReference(const Variable* var);
    extern Variable BSScript_Variable_QNoneValue_noneVar;
    extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
    extern void (*atexit_BSScript_Variable_QNoneValue_noneVar_address)();
    int atexit_atonexit(void (*fn)());
    void BSScript_Variable_Assign(Variable* dst, const Variable* src);
    void BSScript_Variable_Cleanup(Variable* var);
}

static __forceinline void ResetToEmpty(Variable& outResult) {
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        *reinterpret_cast<uint32_t*>(&BSScript_Variable_QNoneValue_noneVar.type) = 0;
        BSScript_Variable_QNoneValue_noneVar.raw = 0;
        atexit_atonexit(reinterpret_cast<void (*)()>(&atexit_BSScript_Variable_QNoneValue_noneVar_address));
    }
    Variable temp;
    temp.type = 0;
    *reinterpret_cast<uint32_t*>(&temp.type) = 0;
    temp.raw = 0;
    BSScript_Variable_Assign(&temp, &BSScript_Variable_QNoneValue_noneVar);
    uint64_t t0 = outResult.type;
    outResult.type = temp.type;
    temp.type = t0;
    uint64_t t1 = temp.raw;
    temp.raw = outResult.raw;
    outResult.raw = t1;
    BSScript_Variable_Cleanup(&temp);
}

// Unpacks self, invokes the 9-arg native member function, and resets outResult to empty.
// src: PC_PDB_2019 0x1413e2520
bool CallStub(
    Variable& self,
    void (*fn)(void*, uint32_t, void*, void*, void*, void*, void*, int32_t, int32_t, int32_t, int32_t, bool),
    void* a1,
    void* a2,
    void* a3,
    void* a4,
    int32_t a5,
    int32_t a6,
    int32_t a7,
    int32_t a8,
    bool a9,
    void* vm,
    uint32_t stackId,
    Variable& outResult)
{
    bool ok = true;
    void* obj = *BSScript_Variable_AsObjectReference(&self);
    if (obj) {
        fn(vm, stackId, obj, a1, a2, a3, a4, a5, a6, a7, a8, a9);
    } else {
        ok = false;
    }
    ResetToEmpty(outResult);
    return ok;
}
}   // namespace ns_BSScript_NativeFunction9_StubHandler_CallStub_Object

// @f4 0x1413e2660
namespace ns_BSScript_NativeFunction4_StubHandler_CallStub_Object_TESForm {
struct PapyrusVariable
{
    union
    {
        uint64_t rawType;
        uint32_t type;
    };
    uint64_t value;

    PapyrusVariable()
    {
        rawType = 0;
        type = 0;
        value = 0;
    }
};

extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern PapyrusVariable BSScript_Variable_QNoneValue_noneVar;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();
extern "C" int atexit_atonexit(void (*func)());
extern "C" void** BSScript_Variable_AsObjectReference(void* stack);
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction)(void* vm, uint32_t stackID, void* object, void* first, void* second, void* third, bool fourth);

// src: reasoned name (unpacks the object, calls the native function pointer with 4 more arguments, then resets the result to none)
bool CallNativeFunction(void* stack, NativeFunction function, void* first, void* second, void* third, bool fourth, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    bool succeeded = true;
    void* object = *BSScript_Variable_AsObjectReference(stack);
    if (object)
        function(vm, stackID, object, first, second, third, fourth);
    else
        succeeded = false;
    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1)) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.rawType = 0;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        BSScript_Variable_QNoneValue_noneVar.value = 0;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    PapyrusVariable none;
    BSScript_Variable_Assign(&none, &BSScript_Variable_QNoneValue_noneVar);
    uint64_t swapped = result->rawType;
    result->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = result->value;
    result->value = swapped;
    BSScript_Variable_Cleanup(&none);
    return succeeded;
}
}   // namespace ns_BSScript_NativeFunction4_StubHandler_CallStub_Object_TESForm

// @f4 0x1413e2770
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_Object_TESForm {
struct PapyrusVariable
{
    union
    {
        uint64_t rawType;
        uint32_t type;
    };
    uint64_t value;

    PapyrusVariable()
    {
        rawType = 0;
        type = 0;
        value = 0;
    }
};

extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern PapyrusVariable BSScript_Variable_QNoneValue_noneVar;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();
extern "C" int atexit_atonexit(void (*func)());
extern "C" void** BSScript_Variable_AsObjectReference(void* stack);
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction)(void* vm, uint32_t stackID, void* argument, void* object);

// src: reasoned name (unpacks one argument, calls the native function pointer, then resets the result to none)
bool CallNativeFunction(void* stack, NativeFunction function, void* object, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    bool succeeded = true;
    void* argument = *BSScript_Variable_AsObjectReference(stack);
    if (argument)
        function(vm, stackID, argument, object);
    else
        succeeded = false;
    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1)) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.rawType = 0;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        BSScript_Variable_QNoneValue_noneVar.value = 0;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    PapyrusVariable none;
    BSScript_Variable_Assign(&none, &BSScript_Variable_QNoneValue_noneVar);
    uint64_t swapped = result->rawType;
    result->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = result->value;
    result->value = swapped;
    BSScript_Variable_Cleanup(&none);
    return succeeded;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_Object_TESForm

// @f4 0x1413e2850
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_Object_TESObjectREFR_BSFixedString {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_NativeFunction2_StubHandler_CallStub_Object_TESObjectREFR_BSFixedString: reads the item through BSScript_Variable_AsObjectReference and hands it to a callback with two extra values; then the
// script result is reset to a copy of the empty value (a static built on first use). Returns false when there is no
// item.
// Variable and TypeInfo are private stand-ins after CommonLibF4 (BSScript.h); the item and its source are opaque.

class Item;
class ItemSource;

class TypeInfo
{
public:
    TypeInfo(uint32_t type) { data.rawType = type; }

    union D
    {
        D() : complexTypeInfo(0) {}

        uint32_t rawType;
        void* complexTypeInfo;
    } data;
};

class Variable;
void BSScript_Variable_Assign(Variable* variable, const Variable* source);   // VMValue::Set (src: F4SE 0.6.23 PapyrusValue.h)
void BSScript_Variable_Cleanup(Variable* variable);                          // VMValue::Destroy (src: F4SE 0.6.23 PapyrusValue.h)

class Variable
{
public:
    Variable() : varType(0) { value.p = 0; }
    Variable(const Variable& source) : varType(0) { value.p = 0; BSScript_Variable_Assign(this, &source); }
    ~Variable() { BSScript_Variable_Cleanup(this); }

    void Swap(Variable& other)
    {
        TypeInfo type = varType;
        varType = other.varType;
        other.varType = type;
        void* p = value.p;
        value.p = other.value.p;
        other.value.p = p;
    }

    TypeInfo varType;
    union
    {
        void* p;
    } value;
};

extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;   // guard bit of the empty value
extern Variable BSScript_Variable_QNoneValue_noneVar;   // the empty value
void atexit_BSScript_Variable_QNoneValue_noneVar();            // its destructor, run at exit
int atexit_atonexit(void (*function)());   // atexit

static inline const Variable& EmptyVariable()
{
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0)
    {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        new (&BSScript_Variable_QNoneValue_noneVar) Variable;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    return BSScript_Variable_QNoneValue_noneVar;
}

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, void* extra, void* secondExtra);

Item** BSScript_Variable_AsObjectReference(ItemSource* source);

bool BSScript_NativeFunction2_StubHandler_CallStub_Object_TESObjectREFR_BSFixedString(ItemSource* source, ItemCallback callback, void* extra, void* secondExtra, void* context, uint32_t argument,
                   Variable* result)
{
    bool found = true;
    Item* item = *BSScript_Variable_AsObjectReference(source);
    if (item)
        callback(context, argument, item, extra, secondExtra);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*result);
    return found;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_Object_TESObjectREFR_BSFixedString

// @f4 0x1413e2940
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_Object_TESObjectREFR {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_NativeFunction2_StubHandler_CallStub_Object_TESObjectREFR: reads the item through BSScript_Variable_AsObjectReference and hands it to a callback with two extra values; then the
// script result is reset to a copy of the empty value (a static built on first use). Returns false when there is no
// item.
// Variable and TypeInfo are private stand-ins after CommonLibF4 (BSScript.h); the item and its source are opaque.

class Item;
class ItemSource;

class TypeInfo
{
public:
    TypeInfo(uint32_t type) { data.rawType = type; }

    union D
    {
        D() : complexTypeInfo(0) {}

        uint32_t rawType;
        void* complexTypeInfo;
    } data;
};

class Variable;
void BSScript_Variable_Assign(Variable* variable, const Variable* source);   // VMValue::Set (src: F4SE 0.6.23 PapyrusValue.h)
void BSScript_Variable_Cleanup(Variable* variable);                          // VMValue::Destroy (src: F4SE 0.6.23 PapyrusValue.h)

class Variable
{
public:
    Variable() : varType(0) { value.p = 0; }
    Variable(const Variable& source) : varType(0) { value.p = 0; BSScript_Variable_Assign(this, &source); }
    ~Variable() { BSScript_Variable_Cleanup(this); }

    void Swap(Variable& other)
    {
        TypeInfo type = varType;
        varType = other.varType;
        other.varType = type;
        void* p = value.p;
        value.p = other.value.p;
        other.value.p = p;
    }

    TypeInfo varType;
    union
    {
        void* p;
    } value;
};

extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;   // guard bit of the empty value
extern Variable BSScript_Variable_QNoneValue_noneVar;   // the empty value
void atexit_BSScript_Variable_QNoneValue_noneVar();            // its destructor, run at exit
int atexit_atonexit(void (*function)());   // atexit

static inline const Variable& EmptyVariable()
{
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0)
    {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        new (&BSScript_Variable_QNoneValue_noneVar) Variable;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    return BSScript_Variable_QNoneValue_noneVar;
}

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, void* extra, void* secondExtra);

Item** BSScript_Variable_AsObjectReference(ItemSource* source);

bool BSScript_NativeFunction2_StubHandler_CallStub_Object_TESObjectREFR(ItemSource* source, ItemCallback callback, void* extra, void* secondExtra, void* context, uint32_t argument,
                   Variable* result)
{
    bool found = true;
    Item* item = *BSScript_Variable_AsObjectReference(source);
    if (item)
        callback(context, argument, item, extra, secondExtra);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*result);
    return found;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_Object_TESObjectREFR

// @f4 0x1413e2a30
namespace ns_BSScript_NativeFunction4_StubHandler_CallStub_Object_BSFixedString {
struct PapyrusVariable
{
    union
    {
        uint64_t rawType;
        uint32_t type;
    };
    uint64_t value;

    PapyrusVariable()
    {
        rawType = 0;
        type = 0;
        value = 0;
    }
};

extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern PapyrusVariable BSScript_Variable_QNoneValue_noneVar;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();
extern "C" int atexit_atonexit(void (*func)());
extern "C" void** BSScript_Variable_AsObjectReference(void* stack);
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction)(void* vm, uint32_t stackID, void* object, void* first, void* second, void* third, void* fourth);

// src: reasoned name (unpacks the object, calls the native function pointer with 4 more arguments, then resets the result to none)
bool CallNativeFunction(void* stack, NativeFunction function, void* first, void* second, void* third, void* fourth, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    bool succeeded = true;
    void* object = *BSScript_Variable_AsObjectReference(stack);
    if (object)
        function(vm, stackID, object, first, second, third, fourth);
    else
        succeeded = false;
    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1)) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.rawType = 0;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        BSScript_Variable_QNoneValue_noneVar.value = 0;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    PapyrusVariable none;
    BSScript_Variable_Assign(&none, &BSScript_Variable_QNoneValue_noneVar);
    uint64_t swapped = result->rawType;
    result->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = result->value;
    result->value = swapped;
    BSScript_Variable_Cleanup(&none);
    return succeeded;
}
}   // namespace ns_BSScript_NativeFunction4_StubHandler_CallStub_Object_BSFixedString

// @f4 0x1413e30c0
namespace ns_BSScript_TypeTraits_CreateVarFromValue_Object {
extern uint8_t sBaseObjectNameC_BGSScriptObjectBindings;

// Reference-counted description of a script object type.
struct ObjectType
{
    virtual ~ObjectType();
    long references;
};

inline void ReleaseObjectType(ObjectType* type)
{
    if (type && _InterlockedDecrement(&type->references) == 0)
        delete type;
}

// Type descriptor of a script value: a primitive kind, or a pointer to a complex type.
struct ScriptType
{
    enum Kind
    {
        kNone = 0,
        kObject = 1
    };

    struct Primitive
    {
        uint32_t kind;
        uint32_t detail;
    };

    union
    {
        uint64_t encoding;
        Primitive primitive;
    };

    ScriptType() : encoding(0) {}
    ScriptType(Kind kind) : encoding(0) { primitive.kind = kind; }
    ScriptType& operator=(const ScriptType& other) { encoding = other.encoding; return *this; }
};

struct VirtualMachine
{
    virtual void Method00();
    virtual void Method01();
    virtual void Method02();
    virtual void Method03();
    virtual void Method04();
    virtual void Method05();
    virtual void Method06();
    virtual void Method07();
    virtual bool FindObjectType(const void* name, ObjectType*& type);
};

struct TypeInfo
{
    ScriptType type;
    uint64_t extra;
};

ScriptType BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(ObjectType*& type, bool constant);
void BSScript_Variable_FromObject_BSScriptVariable(TypeInfo* info, const void* source);

TypeInfo* BSScript_TypeTraits_CreateVarFromValue_BSTSmartPointer(TypeInfo* out, const void* source, VirtualMachine* machine)
{
    ObjectType* type = 0;
    ScriptType result = machine->FindObjectType(&sBaseObjectNameC_BGSScriptObjectBindings, type) ? BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(type, false) : ScriptType(ScriptType::kObject);
    ReleaseObjectType(type);
    out->type = result;
    out->extra = 0;
    BSScript_Variable_FromObject_BSScriptVariable(out, source);
    return out;
}
}   // namespace ns_BSScript_TypeTraits_CreateVarFromValue_Object

// @f4 0x1413e3160
namespace ns_BSScript_TypeTraits_ExtractFromVariable_ArrayWrapper {
void BSScript_ArrayWrapper_BSScript_Variable_ctor_IVirtualMachine(void* apThis);

void* BSScript_TypeTraits_ExtractFromVariable_ArrayWrapper(void* apThis)
{
	BSScript_ArrayWrapper_BSScript_Variable_ctor_IVirtualMachine(apThis);
	return apThis;
}
}   // namespace ns_BSScript_TypeTraits_ExtractFromVariable_ArrayWrapper

// @f4 0x1413e3180
namespace ns_BSScript_TypeTraits_BSScript_Variable_ExtractFromVariable {
void BSScript_Variable_AsVar(void*, void*);

void* BSScript_TypeTraits_BSScript_Variable_ExtractFromVariable(void* apArg1, void* apArg2)
{
    BSScript_Variable_AsVar(apArg2, apArg1);
    return apArg1;
}
}   // namespace ns_BSScript_TypeTraits_BSScript_Variable_ExtractFromVariable

// @f4 0x1413e31a0
namespace ns_BSScript_Object_GetBoundToCObject {
char* BSScript_Object_GetHandle(char*);
extern char* BSScript_Object_pHandlePolicy;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool BSScript_Object_GetBoundToCObject(char* arg0)
{
    char* value1 = BSScript_Object_pHandlePolicy;
    char* value2 = *reinterpret_cast<char**>(value1);
    char* result3 = (*reinterpret_cast<char* (***)(char*)>(value1))[6](value1);
    char* result4 = BSScript_Object_GetHandle(arg0);
    bool value5 = result4 != result3;
    return value5;
}
}   // namespace ns_BSScript_Object_GetBoundToCObject

// @f4 0x1413e31e0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_87513c01_GetErrorMsg {
struct BSStringPool {
    struct Entry; // src: PDB 1.10.155
};

struct BSStringT_char_1024 { // src: PDB 1.10.155
    char buffer[1024];
    char* pString;
    unsigned int sLen;
    unsigned int sMaxLen;
};

struct CachedErrorMessageImpl_lambda_65ce { // src: PDB 1.10.155
    void* vtable;
    BSStringPool::Entry** Functor; // src: PDB 1.10.155 (offset 0x8, double pointer)
    BSFixedString sCachedValue; // src: PDB 1.10.155 (offset 0x10)
};

// Callee declarations
extern "C" void BSFixedString_ctor_char(BSFixedString* dest, const void* src);
extern "C" void BSFixedString_operator_shl(BSFixedString* dest, const char* src);
extern "C" void BSFixedString_operator_assign(BSFixedString* dest, const BSFixedString* src);
extern "C" BSStringPool::Entry* BSFixedString_QString(BSStringPool::Entry* str);
extern "C" void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(BSStringT_char_1024* dest, const char* format, BSStringPool::Entry* arg);
extern "C" __int64 atexit_atonexit(void (*func)(void));
extern "C" void atexit_BSFixedString_QEmptyString_empty(void);

// Globals (from DECLS.txt)
extern const unsigned char str_empty[];
extern unsigned __int64 BSFixedString_QEmptyString_empty;
extern unsigned int BSFixedString_QEmptyString_local_static_guard;

// BSScript_Internal_CachedErrorMessageImpl_lambda_87513c01_GetErrorMsg: GetErrorMsg // src: PDB 1.10.155
void BSScript_Internal_CachedErrorMessageImpl_lambda_87513c01_GetErrorMsg(CachedErrorMessageImpl_lambda_65ce* self, BSFixedString* arMessage) {
    const char* pString = (char*)&str_empty;

    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1u;
        BSFixedString_ctor_char((BSFixedString*)&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }

    if (self->sCachedValue.pData == (void*)BSFixedString_QEmptyString_empty) {
        BSStringT_char_1024 v6;
        v6.pString = nullptr;
        v6.sLen = 0u;

        BSStringPool::Entry* pTypeName = *self->Functor;
        BSStringPool::Entry* v5 = BSFixedString_QString(pTypeName);
        BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&v6, "\"%s\" is not a valid stat, registration ignored", v5);

        if (v6.pString != nullptr)
            pString = v6.pString;

        BSFixedString_operator_shl(&self->sCachedValue, pString);
    }

    BSFixedString_operator_assign(arMessage, &self->sCachedValue);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_87513c01_GetErrorMsg

// @f4 0x1413e32b0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_9581e4b0_GetErrorMsg {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BGSScriptObjectBindings_lambda_9581e4b0_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_9581e4b0_GetErrorMsg(MessageObject* object, void* destination)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BGSScriptObjectBindings_lambda_9581e4b0_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(destination, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_9581e4b0_GetErrorMsg

// @f4 0x1413e3330
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ef55d7a0_GetErrorMsg {
struct FixedString
{
    const void* entry;
};

struct ErrorSource;
struct CachedErrorMessage
{
    const void* dispatch;
    ErrorSource* source;
    FixedString message;
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern FixedString BSFixedString_QEmptyString_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(FixedString* destination, const char* text);
int atexit_atonexit(void (*cleanup)());
void BGSScriptObjectBindings_lambda_ef55d7a0_operator_call(ErrorSource* source, FixedString* message);
FixedString* BSFixedString_operator_assign(FixedString* destination, const FixedString* source);

FixedString* BSScript_Internal_CachedErrorMessageImpl_lambda_ef55d7a0_GetErrorMsg(CachedErrorMessage* error, FixedString* result)
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1))
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }

    if (error->message.entry == BSFixedString_QEmptyString_empty.entry)
        BGSScriptObjectBindings_lambda_ef55d7a0_operator_call(error->source, &error->message);
    return BSFixedString_operator_assign(result, &error->message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ef55d7a0_GetErrorMsg

// @f4 0x1413e35a0
namespace ns_BSScript_NativeFunction0_BSScript_Object_void_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_BSScript_Object_void_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction0_BSScript_Object_void_HasStub

// @f4 0x1413e35b0
namespace ns_BSScript_NativeFunction0_BSScript_Object_bool_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_BSScript_Object_bool_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction0_BSScript_Object_bool_HasStub

// @f4 0x1413e35c0
namespace ns_BSScript_NativeFunction1_HasStub_BSTSmartPointer {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_HasStub_BSTSmartPointer(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_HasStub_BSTSmartPointer

// @f4 0x1413e35d0
namespace ns_BSScript_NativeFunction1_BSScript_Object_void_BSFixedString_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_BSScript_Object_void_BSFixedString_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_BSScript_Object_void_BSFixedString_HasStub

// @f4 0x1413e35e0
namespace ns_BSScript_NativeFunction1_BSScript_Object_void_unsigned_int_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_BSScript_Object_void_unsigned_int_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_BSScript_Object_void_unsigned_int_HasStub

// @f4 0x1413e35f0
namespace ns_BSScript_NativeFunction1_BSScript_Object_void_BSScript_Object_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_BSScript_Object_void_BSScript_Object_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_BSScript_Object_void_BSScript_Object_HasStub

// @f4 0x1413e3600
namespace ns_BSScript_NativeFunction1_BSScript_Object_void_TESForm_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_BSScript_Object_void_TESForm_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_BSScript_Object_void_TESForm_HasStub

// @f4 0x1413e3610
namespace ns_BSScript_NativeFunction1_BSScript_Object_bool_BSFixedString_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_BSScript_Object_bool_BSFixedString_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_BSScript_Object_bool_BSFixedString_HasStub

// @f4 0x1413e3620
namespace ns_BSScript_NativeFunction2_BSScript_Object_void_BSFixedString_int_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_BSScript_Object_void_BSFixedString_int_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_BSScript_Object_void_BSFixedString_int_HasStub

// @f4 0x1413e3630
namespace ns_BSScript_NativeFunction2_HasStub_Object_BSFixedString_ArrayWrapper_Variable {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_HasStub_Object_BSFixedString_ArrayWrapper_Variable(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_HasStub_Object_BSFixedString_ArrayWrapper_Variable

// @f4 0x1413e3640
namespace ns_BSScript_NativeFunction2_HasStub_Object_BSFixedString_Variable {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_HasStub_Object_BSFixedString_Variable(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_HasStub_Object_BSFixedString_Variable

// @f4 0x1413e3650
namespace ns_BSScript_NativeFunction2_BSScript_Object_void_float_unsigned_int_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_BSScript_Object_void_float_unsigned_int_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_BSScript_Object_void_float_unsigned_int_HasStub

// @f4 0x1413e3660
namespace ns_BSScript_NativeFunction2_HasStub_Object_BSFixedString {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_HasStub_Object_BSFixedString(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_HasStub_Object_BSFixedString

// @f4 0x1413e3670
namespace ns_BSScript_NativeFunction2_HasStub_BGSScriptObjectBindings {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_HasStub_BGSScriptObjectBindings(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_HasStub_BGSScriptObjectBindings

// @f4 0x1413e3680
namespace ns_BSScript_NativeFunction2_HasStub_Object_Actor {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_HasStub_Object_Actor(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_HasStub_Object_Actor

// @f4 0x1413e3690
namespace ns_BSScript_NativeFunction2_HasStub_Object_TESObjectREFR_BSFixedString {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_HasStub_Object_TESObjectREFR_BSFixedString(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_HasStub_Object_TESObjectREFR_BSFixedString

// @f4 0x1413e36a0
namespace ns_BSScript_NativeFunction2_HasStub_Object_TESObjectREFR {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_HasStub_Object_TESObjectREFR(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_HasStub_Object_TESObjectREFR

// @f4 0x1413e36b0
namespace ns_BSScript_NativeFunction2_HasStub_Object_bool_ArrayWrapper_Variable {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_HasStub_Object_bool_ArrayWrapper_Variable(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_HasStub_Object_bool_ArrayWrapper_Variable

// @f4 0x1413e36c0
namespace ns_BSScript_NativeFunction2_HasStub_Object_bool_Variable {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_HasStub_Object_bool_Variable(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_HasStub_Object_bool_Variable

// @f4 0x1413e36d0
namespace ns_BSScript_NativeFunction2_HasStub_Object_bool {
bool BSScript_NativeFunction2_HasStub_Object_bool(const void *object) {
  const char *bytes = static_cast<const char *>(object);
  return *reinterpret_cast<void *const *>(bytes + 0x50) != nullptr;
}
}   // namespace ns_BSScript_NativeFunction2_HasStub_Object_bool

// @f4 0x1413e36e0
namespace ns_BSScript_NativeFunction2_HasStub_Object_bool_TESObjectREFR_BSFixedString {
class TESFile {
public:
    bool BSScript_NativeFunction2_HasStub_Object_bool_TESObjectREFR_BSFixedString();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::BSScript_NativeFunction2_HasStub_Object_bool_TESObjectREFR_BSFixedString()
{
    return handle != 0;
}
}   // namespace ns_BSScript_NativeFunction2_HasStub_Object_bool_TESObjectREFR_BSFixedString

// @f4 0x1413e36f0
namespace ns_BSScript_NativeFunction3_HasStub_Object {
class TESFile {
public:
    bool BSScript_NativeFunction3_HasStub_Object();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::BSScript_NativeFunction3_HasStub_Object()
{
    return handle != 0;
}
}   // namespace ns_BSScript_NativeFunction3_HasStub_Object

// @f4 0x1413e3700
namespace ns_BSScript_NativeFunction4_HasStub_Object_TESForm {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction4_HasStub_Object_TESForm(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction4_HasStub_Object_TESForm

// @f4 0x1413e3710
namespace ns_BSScript_NativeFunction4_HasStub_BSFixedString {
class TESFile {
public:
    bool BSScript_NativeFunction4_HasStub_BSFixedString();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::BSScript_NativeFunction4_HasStub_BSFixedString()
{
    return handle != 0;
}
}   // namespace ns_BSScript_NativeFunction4_HasStub_BSFixedString

// @f4 0x1413e3720
namespace ns_BSScript_NativeFunction9_HasStub_Object {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction9_HasStub_Object(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction9_HasStub_Object

// @f4 0x1413e3730
namespace ns_BSScript_Variable_IsNone {
namespace BSScript
{
class IComplexType;
class Object;
class Struct;
class Array;

class TypeInfo
{
public:
    enum RawType : unsigned int {
        kNone, kObject, kString, kInt, kFloat, kBool, kVar, kStruct,
        kObjectArray = 11, kStructArray = 17, kArrayEnd
    };

    RawType GetRawType() const;
    bool IsArray() const
    {
        return (rawType >= kObjectArray && rawType <= kStructArray) ||
               (rawType >= kArrayEnd && (bits & 1) != 0);
    }

private:
    union {
        RawType rawType;
        uintptr_t bits;
        IComplexType* complexType;
    };
};

class Variable
{
public:
    bool IsNone() const;

private:
    TypeInfo type;
    union {
        void* pointer;
        Object* object;
        Struct* structure;
        Variable* variable;
        Array* array;
    } value;
};

// src: PC_PDB_2019 0x1413e3730
bool Variable::IsNone() const
{
    const TypeInfo::RawType rawType = type.GetRawType();
    return rawType == TypeInfo::kNone ||
           ((type.IsArray() || rawType == TypeInfo::kObject ||
             rawType == TypeInfo::kVar || rawType == TypeInfo::kStruct) && !value.pointer);
}
}
}   // namespace ns_BSScript_Variable_IsNone

// @f4 0x1413e37b0
namespace ns_BSScript_NativeFunction0_BSScript_Object_void_MarshallAndDispatch {
namespace BSScript {
class Object;
}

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
bool BSScript_NativeFunction0_StubHandler_CallStub_Object_0(BSScript::Variable& baseValue, BSScript::NativeFunction0<BSScript::Object, void>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    return BSScript_NativeFunction0_StubHandler_CallStub_Object_0(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<BSScript::Object, void>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_BSScript_Object_void_MarshallAndDispatch

// @f4 0x1413e3810
namespace ns_BSScript_NativeFunction0_BSScript_Object_bool_MarshallAndDispatch {
namespace BSScript {
class Object;
}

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
bool BSScript_NativeFunction0_StubHandler_CallStub_Object_bool(BSScript::Variable& baseValue, BSScript::NativeFunction0<BSScript::Object, bool>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    return BSScript_NativeFunction0_StubHandler_CallStub_Object_bool(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<BSScript::Object, bool>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_BSScript_Object_bool_MarshallAndDispatch

// @f4 0x1413e3870
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_BSTSmartPointer {
struct BSFixedString {
    uint64_t field_00;
};

struct NativeFunctionOwner {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
    uint64_t field_40;
    uint64_t field_48;
    void* handler;
};

struct ArgumentBlock {
    void* object;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint32_t count;
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(BSFixedString* name, const char* text);
void atexit_atonexit(void (*function)());
int32_t BSScript_Stack_GetPageForFrame(void* object, ArgumentBlock* block);
void* BSScript_Stack_GetStackFrameVariable(void* object, ArgumentBlock* block, int32_t zero, int32_t value);
void* BSScript_Variable_AsStringReference(void* object);
uint64_t BSScript_NativeFunction1_StubHandler_CallStub_BSTSmartPointer(void* first, void* handler, void* name, void* second, int32_t flag, void* last);

uint64_t BSScript_NativeFunction1_MarshallAndDispatch_BSTSmartPointer(NativeFunctionOwner* owner, void* first, void* second, int32_t flag, void* last, ArgumentBlock* block)
{
    int32_t value = BSScript_Stack_GetPageForFrame(block->object, block);
    BSFixedString* name;
    if (block->count > 0) {
        name = static_cast<BSFixedString*>(BSScript_Variable_AsStringReference(BSScript_Stack_GetStackFrameVariable(block->object, block, 0, value)));
    } else {
        if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
            atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
        }
        name = &BSFixedString_QEmptyString_empty;
    }
    return BSScript_NativeFunction1_StubHandler_CallStub_BSTSmartPointer(first, owner->handler, name, second, flag, last);
}
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_BSTSmartPointer

// @f4 0x1413e3940
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_Object_BSFixedString {
struct BSFixedString {
    uint64_t field_00;
};

struct NativeFunctionOwner {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
    uint64_t field_40;
    uint64_t field_48;
    void* handler;
};

struct ArgumentBlock {
    void* object;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint32_t count;
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(BSFixedString* name, const char* text);
void atexit_atonexit(void (*function)());
int32_t BSScript_Stack_GetPageForFrame(void* object, ArgumentBlock* block);
void* BSScript_Stack_GetStackFrameVariable(void* object, ArgumentBlock* block, int32_t zero, int32_t value);
void* BSScript_Variable_AsStringReference(void* object);
uint64_t BSScript_NativeFunction1_StubHandler_CallStub_Object_BSFixedString_0(void* first, void* handler, void* name, void* second, int32_t flag, void* last);

uint64_t BSScript_NativeFunction1_MarshallAndDispatch_Object_BSFixedString(NativeFunctionOwner* owner, void* first, void* second, int32_t flag, void* last, ArgumentBlock* block)
{
    int32_t value = BSScript_Stack_GetPageForFrame(block->object, block);
    BSFixedString* name;
    if (block->count > 0) {
        name = static_cast<BSFixedString*>(BSScript_Variable_AsStringReference(BSScript_Stack_GetStackFrameVariable(block->object, block, 0, value)));
    } else {
        if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
            atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
        }
        name = &BSFixedString_QEmptyString_empty;
    }
    return BSScript_NativeFunction1_StubHandler_CallStub_Object_BSFixedString_0(first, owner->handler, name, second, flag, last);
}
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_Object_BSFixedString

// @f4 0x1413e3a10
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_Object_BGSScriptObjectBindings {
namespace BSScript {

class Object;
class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack* parent;
    void* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t extra;
    uint32_t size;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
int32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* var);
bool BSScript_NativeFunction1_StubHandler_CallStub_Object_0_BGSScriptObjectBindings(BSScript::Variable& baseValue, void* callback, unsigned int arg1, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline uint32_t UnpackUInt(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == 3 ? (v->value.i < 0 ? 0 : v->value.i) : 0;
}

namespace BSScript {

template <class Base, class R, class A1>
class NativeFunction1 {
public:
    virtual ~NativeFunction1() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction1<BSScript::Object, void, unsigned int>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    uint32_t arg1 = 0 < frame.size ? UnpackUInt(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page)) : 0u;
    return BSScript_NativeFunction1_StubHandler_CallStub_Object_0_BGSScriptObjectBindings(baseValue, callback, arg1, vm, stackID, result);
}
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_Object_BGSScriptObjectBindings

// @f4 0x1413e3ac0
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_Object_BGSScriptObjectBindings_2 {
namespace BSScript {

class Object;
class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack* parent;
    void* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t extra;
    uint32_t size;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
BSScript::Object** BSScript_Variable_AsObjectReference(const BSScript::Variable* var);
bool BSScript_NativeFunction1_StubHandler_CallStub_Object_0_BGSScriptObjectBindings_2(BSScript::Variable& baseValue, void* callback, BSScript::Object* arg1, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

namespace BSScript {

template <class Base, class R, class A1>
class NativeFunction1 {
public:
    virtual ~NativeFunction1() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction1<BSScript::Object, void, BSScript::Object*>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    BSScript::Object* arg1 = 0 < frame.size ? *BSScript_Variable_AsObjectReference(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page)) : nullptr;
    return BSScript_NativeFunction1_StubHandler_CallStub_Object_0_BGSScriptObjectBindings_2(baseValue, callback, arg1, vm, stackID, result);
}
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_Object_BGSScriptObjectBindings_2

// @f4 0x1413e3b60
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_Object_TESForm {
namespace BSScript {
class Object;
}
class TESForm;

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

// A native Papyrus function with one argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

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
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
TESForm* BSScript_TypeTraits_TESForm_ExtractFromVariable_BGSActorBindings(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction1_StubHandler_CallStub_Object_TESForm(BSScript::Variable& baseValue, BSScript::NativeFunction1<BSScript::Object, void, TESForm*>::Callback callback, TESForm* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? BSScript_TypeTraits_TESForm_ExtractFromVariable_BGSActorBindings(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page), vm) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_Object_TESForm(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<BSScript::Object, void, TESForm*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_Object_TESForm

// @f4 0x1413e3c00
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_Object_bool_BSFixedString {
struct BSFixedString {
    uint64_t field_00;
};

struct NativeFunctionOwner {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
    uint64_t field_40;
    uint64_t field_48;
    void* handler;
};

struct ArgumentBlock {
    void* object;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint32_t count;
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(BSFixedString* name, const char* text);
void atexit_atonexit(void (*function)());
int32_t BSScript_Stack_GetPageForFrame(void* object, ArgumentBlock* block);
void* BSScript_Stack_GetStackFrameVariable(void* object, ArgumentBlock* block, int32_t zero, int32_t value);
void* BSScript_Variable_AsStringReference(void* object);
uint64_t BSScript_NativeFunction1_StubHandler_CallStub_Object_bool_BSFixedString(void* first, void* handler, void* name, void* second, int32_t flag, void* last);

uint64_t BSScript_NativeFunction1_MarshallAndDispatch_Object_bool(NativeFunctionOwner* owner, void* first, void* second, int32_t flag, void* last, ArgumentBlock* block)
{
    int32_t value = BSScript_Stack_GetPageForFrame(block->object, block);
    BSFixedString* name;
    if (block->count > 0) {
        name = static_cast<BSFixedString*>(BSScript_Variable_AsStringReference(BSScript_Stack_GetStackFrameVariable(block->object, block, 0, value)));
    } else {
        if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
            atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
        }
        name = &BSFixedString_QEmptyString_empty;
    }
    return BSScript_NativeFunction1_StubHandler_CallStub_Object_bool_BSFixedString(first, owner->handler, name, second, flag, last);
}
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_Object_bool_BSFixedString

// @f4 0x1413e3cd0
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_Object_int {
struct LocalContext;
struct TextValue;

struct Object {
    uint64_t unk00;
};

struct Result {
    uint64_t unk00;
    uint32_t value;
};

struct Context {
    void* target;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t count;
};

struct Source {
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
    void* value;
};

struct Global {
    uint64_t unk00;
};

extern TextValue BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern char str_empty;
extern uint8_t atexit_BSFixedString_QEmptyString_empty_address;
extern "C" uint32_t BSScript_Stack_GetPageForFrame(void*, LocalContext*);
extern "C" void* BSScript_Stack_GetStackFrameVariable(void*, LocalContext*, uint32_t, uint32_t);
extern "C" void* BSScript_Variable_AsStringReference(void*);
uint32_t BSScript_TypeInfo_GetRawType(Result* result);
extern "C" void atexit_atonexit(void*);
extern "C" void BSFixedString_ctor_char(TextValue*, const char*);
uint64_t BSScript_NativeFunction2_StubHandler_CallStub_Object_int(void* arg2, void* value, Object* name, uint32_t extra, uint64_t arg3, uint32_t arg4, uint64_t arg5);

uint64_t BSScript_NativeFunction2_MarshallAndDispatch_Object_int(Source* source, void* arg2, uint64_t arg3, uint32_t arg4, uint64_t arg5, Context* context)
{
    uint32_t index = BSScript_Stack_GetPageForFrame(context->target, reinterpret_cast<LocalContext*>(context));
    Object* name;

    if (context->count > 0) {
        Result* result = reinterpret_cast<Result*>(BSScript_Stack_GetStackFrameVariable(context->target, reinterpret_cast<LocalContext*>(context), 0, index));
        name = reinterpret_cast<Object*>(BSScript_Variable_AsStringReference(result));
    } else {
        name = reinterpret_cast<Object*>(&BSFixedString_QEmptyString_empty);
        if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            BSFixedString_ctor_char(reinterpret_cast<TextValue*>(name), reinterpret_cast<const char*>(&str_empty));
            atexit_atonexit(reinterpret_cast<Global*>(&atexit_BSFixedString_QEmptyString_empty_address));
        }
    }

    uint32_t extra;
    if (context->count > 1) {
        Result* result = reinterpret_cast<Result*>(BSScript_Stack_GetStackFrameVariable(context->target, reinterpret_cast<LocalContext*>(context), 1, index));
        if (BSScript_TypeInfo_GetRawType(result) == 3) {
            extra = result->value;
        } else {
            extra = 0;
        }
    } else {
        extra = 0;
    }

    return BSScript_NativeFunction2_StubHandler_CallStub_Object_int(arg2, source->value, name, extra, arg3, arg4, arg5);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_Object_int

// @f4 0x1413e3de0
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_Object_BSFixedString_ArrayWrapper {
// src: PC_PDB_2019 0x1413e3de0

class BSFixedString
{
public:
    BSFixedString(char const* text);
    ~BSFixedString();

private:
    char const* pData;
};

// Real fixed image locations from the disassembly (pack data_names: BSFixedString_QEmptyString_empty = "BSFixedString empty").
extern "C" BSFixedString BSFixedString_QEmptyString_empty;   // the function-local static BSFixedString empty("")
extern "C" unsigned int BSFixedString_QEmptyString_local_static_guard;    // its lazy-init guard
extern "C" char str_empty[];          // the "" literal
extern "C" void atexit_BSFixedString_QEmptyString_empty_address();          // its atexit teardown

namespace BSScript
{

class TypeInfo
{
public:
    enum RawType
    {
        kNone = 0,
        kObject,
        kString,
        kInt,
        kFloat,
        kBool
    };

    union
    {
        void* m_complexType;
        unsigned int m_rawType;
    };

    TypeInfo()
    {
        m_complexType = 0;
        m_rawType = kNone;
    }

    RawType GetRawType() const;
};

class Variable
{
public:
    Variable() : VarType(), uiValue(0) {}
    Variable(Variable const& arOther) : VarType(), uiValue(0) { Assign(arOther); }
    ~Variable() { Cleanup(); }

    BSFixedString const& AsStringReference() const;

private:
    void Assign(Variable const& arOther);
    void Cleanup();

    TypeInfo VarType;
    unsigned __int64 uiValue;
};

class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();
};

class StackFrame;

class Stack
{
public:
    unsigned int GetPageForFrame(StackFrame const* apFrame) const;
    Variable& GetStackFrameVariable(StackFrame const* apFrame, unsigned int auiIndex, unsigned int auiPage);
};

class StackFrame
{
public:
    Stack& rkParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    unsigned int uiIP;
    Variable kSelf;
    unsigned int uiSize;
    bool bInstructionsValid;
};

class Object;

template <class T>
class ArrayWrapper : public Variable
{
};

template <class T>
struct TypeTraits;

template <>
struct TypeTraits<ArrayWrapper<Variable> >
{
    static ArrayWrapper<Variable> GetFromStackFrame(StackFrame const& arFrame, unsigned int auiIndex,
                                                    unsigned int auiPage, IVirtualMachine& arVM);
};

namespace Internal
{
class VirtualMachine : public IVirtualMachine
{
};
}

} // namespace BSScript

typedef void (*ScriptStub)(BSScript::IVirtualMachine*, unsigned int, BSScript::Object*,
                           BSFixedString const&, BSScript::ArrayWrapper<BSScript::Variable>);

namespace BSScript
{

template <class T1, class T2, class T3, class T4>
class NativeFunction2
{
public:
    struct DummyStruct
    {
    };

    template <class Ret, class A1, class A2, int N, class Dummy>
    struct StubHandler
    {
        static bool CallStub(Variable& arSelf, ScriptStub apStub, A1 a1, A2 a2, Internal::VirtualMachine* apVM,
                             unsigned int auiStackID, Variable& arRetVal);
    };

    unsigned char aucBase[0x50];
    ScriptStub pStub;
};

typedef NativeFunction2<Object, void, BSFixedString const&, ArrayWrapper<Variable> > Function;

} // namespace BSScript

// src: PC_PDB_2019 0x1413e3de0
extern "C" bool BSScript_NativeFunction2_MarshallAndDispatch_Object_BSFixedString_ArrayWrapper(BSScript::Function const* pThis, BSScript::Variable& arSelf,
                              BSScript::Internal::VirtualMachine& arVM, unsigned int auiStackID,
                              BSScript::Variable& arRetVal, BSScript::StackFrame const& arStackFrame)
{
    using namespace BSScript;

    unsigned int uiPage = arStackFrame.rkParent.GetPageForFrame(&arStackFrame);

    BSFixedString const* p1;
    if (arStackFrame.uiSize > 0)
        p1 = &arStackFrame.rkParent.GetStackFrameVariable(&arStackFrame, 0, uiPage).AsStringReference();
    else
    {
        if (!(BSFixedString_QEmptyString_local_static_guard & 1))
        {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            new (&BSFixedString_QEmptyString_empty) BSFixedString(str_empty);
            atexit(&atexit_BSFixedString_QEmptyString_empty_address);
        }
        p1 = &BSFixedString_QEmptyString_empty;
    }

    ArrayWrapper<Variable> p2 = TypeTraits<ArrayWrapper<Variable> >::GetFromStackFrame(arStackFrame, 1, uiPage, arVM);

    return Function::StubHandler<void, BSFixedString const&, ArrayWrapper<Variable>, 0, Function::DummyStruct>::CallStub(
        arSelf, pThis->pStub, *p1, p2, &arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_Object_BSFixedString_ArrayWrapper

// @f4 0x1413e40c0
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_Object_float {
// src: PC_PDB_2019 0x1413e40c0

namespace BSScript
{
    class StackFrame;
    class Variable;

    class Object
    {
    };

    class TypeInfo
    {
    public:
        enum RawType
        {
            kNone = 0,
            kString = 1,
            kObject = 2,
            kInt = 3,
            kFloat = 4,
            kBool = 5
        };

        RawType GetRawType() const;
    };

    class Variable
    {
    public:
        TypeInfo VarType;   // 0x00
        union
        {
            unsigned __int64 uiValue;
            float fValue;
            int iValue;
        };                  // 0x08
    };

    class Stack
    {
    public:
        unsigned int GetPageForFrame(const StackFrame* pFrame) const;
        Variable& GetStackFrameVariable(const StackFrame* pFrame, unsigned int uiIndex, unsigned int uiPage);
    };

    class StackFrame
    {
    public:
        Stack& rkParent;              // 0x00
        StackFrame* pPreviousFrame;   // 0x08
        void* pOwningFunction;        // 0x10
        void* pOwningObjectType;      // 0x18
        unsigned int uiIP;            // 0x20
        Variable kSelf;               // 0x28
        unsigned int uiSize;          // 0x38
        bool bInstructionsValid;      // 0x3c
    };

    namespace Internal
    {
        class VirtualMachine;
    }

    namespace NF_util
    {
        class NativeFunctionBase
        {
        public:
            virtual ~NativeFunctionBase();

        private:
            unsigned __int64 m_impl[9];
        };
    }

    template <class T, class R, class A1, class I>
    class NativeFunction2 : public NF_util::NativeFunctionBase
    {
    protected:
        void* pStub;    // 0x50

        virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, unsigned int auiStackID,
                                         Variable& arRetVal, const StackFrame& arStackFrame) const;
    };
}

bool BSScript_NativeFunction2_StubHandler_CallStub_Object_float(BSScript::Variable* pSelf, void* pStub, float fArg, unsigned int uiArg,
                   BSScript::Internal::VirtualMachine* pVM, unsigned int uiStackID, BSScript::Variable* pRetVal);

template <>
bool BSScript::NativeFunction2<BSScript::Object, void, float, unsigned int>::MarshallAndDispatch(
    BSScript::Variable& arSelf, BSScript::Internal::VirtualMachine& arVM, unsigned int auiStackID,
    BSScript::Variable& arRetVal, const BSScript::StackFrame& arStackFrame) const
{
    unsigned int uiPage = arStackFrame.rkParent.GetPageForFrame(&arStackFrame);

    float fArg;
    if (arStackFrame.uiSize > 0)
    {
        BSScript::Variable& rkVar = arStackFrame.rkParent.GetStackFrameVariable(&arStackFrame, 0, uiPage);
        const bool bIsFloat = rkVar.VarType.GetRawType() == BSScript::TypeInfo::kFloat;
        const float fValue = bIsFloat ? rkVar.fValue : 0.0f;
        fArg = fValue;
    }
    else
    {
        fArg = 0.0f;
    }

    unsigned int uiArg;
    if (arStackFrame.uiSize > 1)
    {
        BSScript::Variable& rkVar = arStackFrame.rkParent.GetStackFrameVariable(&arStackFrame, 1, uiPage);
        if (rkVar.VarType.GetRawType() == BSScript::TypeInfo::kInt)
        {
            int iValue = rkVar.iValue;
            if (iValue < 0)
                iValue = 0;
            uiArg = (unsigned int)iValue;
        }
        else
        {
            uiArg = 0;
        }
    }
    else
    {
        uiArg = 0;
    }

    return BSScript_NativeFunction2_StubHandler_CallStub_Object_float(&arSelf, this->pStub, fArg, uiArg, &arVM, auiStackID, &arRetVal);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_Object_float

// @f4 0x1413e41d0
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_Object_BSFixedString_BGSScriptObjectBindings_2 {
struct Context
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
};

struct Data
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    uint32_t unk38;
};

struct Wrapper
{
    void* unk00;
};

struct BSFixedString
{
    void* unk00;
};

extern "C" {
extern BSFixedString BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern char str_empty[];
extern char atexit_BSFixedString_QEmptyString_empty;

uint32_t BSScript_Stack_GetPageForFrame(void* owner, Data* data);
void* BSScript_Stack_GetStackFrameVariable(void* owner, Data* data, int slot, uint32_t index);
Wrapper* BSScript_Variable_AsObjectReference(void* value);
BSFixedString* BSScript_Variable_AsStringReference(void* value);
void BSFixedString_ctor_char(BSFixedString* str, const char* text);
void atexit_atonexit(char* target);
int BSScript_NativeFunction2_StubHandler_CallStub_Object_BSFixedString_0(void* a1, void* a2, void* a3, BSFixedString* a4, void* a5, uint32_t a6, void* a7);
}

int BSScript_NativeFunction2_MarshallAndDispatch_Object_BSFixedString(Context* ctx, void* arg2, void* arg3, uint32_t arg4, void* arg5, Data* data)
{
    uint32_t index = BSScript_Stack_GetPageForFrame(data->unk00, data);

    void* first;
    if (data->unk38 > 0)
        first = BSScript_Variable_AsObjectReference(BSScript_Stack_GetStackFrameVariable(data->unk00, data, 0, index))->unk00;
    else
        first = 0;

    BSFixedString* second;
    if (data->unk38 > 1)
    {
        second = BSScript_Variable_AsStringReference(BSScript_Stack_GetStackFrameVariable(data->unk00, data, 1, index));
    }
    else
    {
        second = &BSFixedString_QEmptyString_empty;
        uint32_t flags = BSFixedString_QEmptyString_local_static_guard;
        if ((flags & 1) == 0)
        {
            BSFixedString_QEmptyString_local_static_guard = flags | 1;
            BSFixedString_ctor_char(second, str_empty);
            atexit_atonexit(&atexit_BSFixedString_QEmptyString_empty);
        }
    }

    return BSScript_NativeFunction2_StubHandler_CallStub_Object_BSFixedString_0(arg2, ctx->unk50, first, second, arg3, arg4, arg5);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_Object_BSFixedString_BGSScriptObjectBindings_2

// @f4 0x1413e42e0
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_Object_BGSScriptObjectBindings {
namespace BSScript {

class Object;
class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack* parent;
    void* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t extra;
    uint32_t size;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
BSScript::Object** BSScript_Variable_AsObjectReference(const BSScript::Variable* var);
bool BSScript_NativeFunction2_StubHandler_CallStub_Object_0(BSScript::Variable& baseValue, void* callback, BSScript::Object* arg1, BSScript::Object* arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

namespace BSScript {

template <class Base, class R, class A1, class A2>
class NativeFunction2 {
public:
    virtual ~NativeFunction2() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction2<BSScript::Object, void, BSScript::Object*, BSScript::Object*>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    BSScript::Object* arg1 = 0 < frame.size ? *BSScript_Variable_AsObjectReference(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page)) : nullptr;
    BSScript::Object* arg2 = 1 < frame.size ? *BSScript_Variable_AsObjectReference(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 1, page)) : nullptr;
    return BSScript_NativeFunction2_StubHandler_CallStub_Object_0(baseValue, callback, arg1, arg2, vm, stackID, result);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_Object_BGSScriptObjectBindings

// @f4 0x1413e43c0
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_Object_Actor {
class Actor;
class TESObjectREFR;

namespace BSScript {

class Object;
class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack* parent;
    void* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t extra;
    uint32_t size;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
Actor* BSScript_TypeTraits_Actor_ExtractFromVariable(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
TESObjectREFR* BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction2_StubHandler_CallStub_Object_Actor(BSScript::Variable& baseValue, void* callback, Actor* arg1, TESObjectREFR* arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

namespace BSScript {

template <class Base, class R, class A1, class A2>
class NativeFunction2 {
public:
    virtual ~NativeFunction2() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction2<BSScript::Object, void, Actor*, TESObjectREFR*>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    Actor* arg1 = 0 < frame.size ? BSScript_TypeTraits_Actor_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page), vm) : nullptr;
    TESObjectREFR* arg2 = 1 < frame.size ? BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 1, page), vm) : nullptr;
    return BSScript_NativeFunction2_StubHandler_CallStub_Object_Actor(baseValue, callback, arg1, arg2, vm, stackID, result);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_Object_Actor

// @f4 0x1413e44a0
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_Object_TESObjectREFR_BSFixedString {
struct Container
{
    uint8_t unk00[0x50];
    void* unk50;
};

struct ProviderState
{
    void* unk00;
    uint8_t unk08[0x30];
    uint32_t unk38;
};

struct BSFixedString
{
    void* unk00;
};

extern "C" uint32_t BSFixedString_QEmptyString_local_static_guard;
extern "C" BSFixedString BSFixedString_QEmptyString_empty;
extern "C" BSFixedString atexit_BSFixedString_QEmptyString_empty;
extern "C" const char str_empty[];

extern "C" uint32_t BSScript_Stack_GetPageForFrame(void* provider, ProviderState* state);
extern "C" void* BSScript_Stack_GetStackFrameVariable(void* provider, ProviderState* state, uint32_t mode, uint32_t index);
extern "C" void* BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(void* object, void* value);
extern "C" void* BSScript_Variable_AsStringReference(void* object);
extern "C" void BSFixedString_ctor_char(BSFixedString* self, const char* text);
extern "C" void atexit_atonexit(BSFixedString* name);
extern "C" void BSScript_NativeFunction2_StubHandler_CallStub_Object_TESObjectREFR_BSFixedString(void* self, void* parent, void* first, void* second, void* value, uint32_t number, uint64_t size);

extern "C" void BSScript_NativeFunction2_MarshallAndDispatch_Object_TESObjectREFR(Container* container, void* self, void* value, uint32_t number, uint64_t size, ProviderState* state)
{
    const uint32_t count = BSScript_Stack_GetPageForFrame(state->unk00, state);

    void* first;
    if (state->unk38 > 0)
        first = BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(state->unk00, state, 0, count), value);
    else
        first = 0;

    void* second;
    if (state->unk38 > 1)
    {
        second = BSScript_Variable_AsStringReference(BSScript_Stack_GetStackFrameVariable(state->unk00, state, 1, count));
    }
    else
    {
        const uint32_t flags = BSFixedString_QEmptyString_local_static_guard;
        BSFixedString* defaultName = &BSFixedString_QEmptyString_empty;
        if ((flags & 1) == 0)
        {
            BSFixedString_QEmptyString_local_static_guard = flags | 1;
            BSFixedString_ctor_char(defaultName, str_empty);
            atexit_atonexit(&atexit_BSFixedString_QEmptyString_empty);
        }
        second = defaultName;
    }

    BSScript_NativeFunction2_StubHandler_CallStub_Object_TESObjectREFR_BSFixedString(self, container->unk50, first, second, value, number, size);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_Object_TESObjectREFR_BSFixedString

// @f4 0x1413e45b0
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_Object_TESObjectREFR {
class TESObjectREFR;

namespace BSScript {

class Object;
class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack* parent;
    void* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t extra;
    uint32_t size;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
TESObjectREFR* BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction2_StubHandler_CallStub_Object_TESObjectREFR(BSScript::Variable& baseValue, void* callback, TESObjectREFR* arg1, TESObjectREFR* arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

namespace BSScript {

template <class Base, class R, class A1, class A2>
class NativeFunction2 {
public:
    virtual ~NativeFunction2() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction2<BSScript::Object, void, TESObjectREFR*, TESObjectREFR*>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    TESObjectREFR* arg1 = 0 < frame.size ? BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page), vm) : nullptr;
    TESObjectREFR* arg2 = 1 < frame.size ? BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 1, page), vm) : nullptr;
    return BSScript_NativeFunction2_StubHandler_CallStub_Object_TESObjectREFR(baseValue, callback, arg1, arg2, vm, stackID, result);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_Object_TESObjectREFR

// @f4 0x1413e4690
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_Object_bool_BSFixedString_ArrayWrapper {
struct BSFixedString {
    const char* text;
    uint32_t flags;
};

struct Builder {
    uint64_t unk00;
    uint64_t unk08;
};

struct Result {
    union {
        uint64_t all;
        struct {
            uint32_t lo;
            uint32_t hi;
        } halves;
    } unk00;
    uint64_t unk08;
};

struct Owner {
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
    void* unk50;
};

struct ParseState {
    void* context;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t count;
};

extern "C" {
extern BSFixedString BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern char str_empty;
extern char atexit_BSFixedString_QEmptyString_empty;

void BSFixedString_ctor_char(BSFixedString* str, const char* text);
void atexit_atonexit(void* global);
uint32_t BSScript_Stack_GetPageForFrame(void* context, ParseState* state);
void* BSScript_Stack_GetStackFrameVariable(void* context, ParseState* state, int zero, uint32_t length);
BSFixedString* BSScript_Variable_AsStringReference(void* ptr);
void BSScript_TypeTraits_GetFromStackFrame(Builder* builder, ParseState* state, int flag, uint32_t length, void* context);
void BSScript_Variable_Assign(Result* result, Builder* builder);
bool BSScript_NativeFunction2_StubHandler_CallStub_Object_ArrayWrapper(void* target, void* source, BSFixedString* name, Result* result, void* context, int flags, void* extra);
void BSScript_Variable_Cleanup(Builder* builder);
}

bool BSScript_NativeFunction2_MarshallAndDispatch_Object_bool_ArrayWrapper(Owner* owner, void* target, void* context, int flags, void* extra, ParseState* state)
{
    uint32_t length = BSScript_Stack_GetPageForFrame(state->context, state);
    BSFixedString* name;

    if (state->count > 0)
    {
        void* raw = BSScript_Stack_GetStackFrameVariable(state->context, state, 0, length);
        name = BSScript_Variable_AsStringReference(raw);
    }
    else
    {
        name = &BSFixedString_QEmptyString_empty;
        uint32_t value = BSFixedString_QEmptyString_local_static_guard;
        if ((value & 1) == 0)
        {
            BSFixedString_QEmptyString_local_static_guard = value | 1;
            BSFixedString_ctor_char(name, &str_empty);
            atexit_atonexit(&atexit_BSFixedString_QEmptyString_empty);
        }
    }

    Builder builder;
    BSScript_TypeTraits_GetFromStackFrame(&builder, state, 1, length, context);

    Result result;
    result.unk00.all = 0;
    result.unk08 = 0;
    result.unk00.halves.lo = 0;
    BSScript_Variable_Assign(&result, &builder);

    bool succeeded = BSScript_NativeFunction2_StubHandler_CallStub_Object_ArrayWrapper(target, owner->unk50, name, &result, context, flags, extra);
    BSScript_Variable_Cleanup(&builder);
    return succeeded;
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_Object_bool_BSFixedString_ArrayWrapper

// @f4 0x1413e4970
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_Object_bool_BSFixedString_BGSScriptObjectBindings_2 {
struct Context
{
    void* unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t unk38;
};

struct Owner
{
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
    void* unk50;
};

struct TextValue
{
    uint64_t unk00;
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern TextValue BSFixedString_QEmptyString_empty;
extern char str_empty;
extern uint8_t atexit_BSFixedString_QEmptyString_empty;

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(void* object, Context* context);
void* BSScript_Stack_GetStackFrameVariable(void* object, Context* context, uint32_t index, uint32_t count);
void** BSScript_Variable_AsObjectReference(void* item);
void* BSScript_Variable_AsStringReference(void* item);
void atexit_atonexit(void* registry);
void BSFixedString_ctor_char(TextValue* text, const char* value);
void BSScript_NativeFunction2_StubHandler_CallStub_Object_bool_BSFixedString_0(void* receiver, void* field, void* first, void* second, void* payload, uint32_t flags, void* reserved);
}

void BSScript_NativeFunction2_MarshallAndDispatch_Object_bool(Owner* owner, void* receiver, void* payload, uint32_t flags, void* reserved, Context* context)
{
    uint32_t count = BSScript_Stack_GetPageForFrame(context->unk00, context);

    void* first;
    if (context->unk38 > 0)
    {
        void* item = BSScript_Stack_GetStackFrameVariable(context->unk00, context, 0, count);
        first = *BSScript_Variable_AsObjectReference(item);
    }
    else
    {
        first = 0;
    }

    void* second;
    if (context->unk38 > 1)
    {
        void* item = BSScript_Stack_GetStackFrameVariable(context->unk00, context, 1, count);
        second = BSScript_Variable_AsStringReference(item);
    }
    else
    {
        second = &BSFixedString_QEmptyString_empty;
        uint32_t state = BSFixedString_QEmptyString_local_static_guard;
        if ((state & 1) == 0)
        {
            BSFixedString_QEmptyString_local_static_guard = state | 1;
            BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
            atexit_atonexit(&atexit_BSFixedString_QEmptyString_empty);
        }
    }

    BSScript_NativeFunction2_StubHandler_CallStub_Object_bool_BSFixedString_0(receiver, owner->unk50, first, second, payload, flags, reserved);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_Object_bool_BSFixedString_BGSScriptObjectBindings_2

// @f4 0x1413e4a80
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_Object_bool_TESObjectREFR_BSFixedString {
struct BSFixedString { const char* data; };

struct Variable {
    uint64_t type;
    union {
        int32_t intVal;
        float floatVal;
        uint8_t boolVal;
        uint64_t raw;
    };
};

struct StackFrame {
    void* parent;
    uint8_t pad8[0x30];
    uint32_t size;
};

struct NativeFunction {
    uint8_t pad0[0x50];
    void* callback;

    bool MarshallAndDispatch(
        Variable& self,
        void* vm,
        uint32_t stackId,
        Variable& outResult,
        const StackFrame& frame) const;
};

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(void* parent, const StackFrame* frame);
const Variable* BSScript_Stack_GetStackFrameVariable(void* parent, const StackFrame* frame, uint32_t idx, uint32_t baseIdx);
extern BSFixedString BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern const char str_empty;
extern void (*atexit_BSFixedString_QEmptyString_empty)();
const BSFixedString* BSScript_Variable_AsStringReference(const Variable* var);
void BSFixedString_ctor_char(BSFixedString* dst, const char* src);
int atexit_atonexit(void (*fn)());
void* BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(const Variable* var, void* vm);
bool BSScript_NativeFunction2_StubHandler_CallStub_Object_bool_TESObjectREFR_BSFixedString(Variable* self, void* callback, void* a0, const BSFixedString* a1, void* vm, uint32_t stackId, Variable* outResult);
}

static inline const BSFixedString* UnpackString(const StackFrame& frame, uint32_t idx, uint32_t baseIdx) {
    if (idx < frame.size) {
        return BSScript_Variable_AsStringReference(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, idx, baseIdx));
    }
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(reinterpret_cast<void (*)()>(&atexit_BSFixedString_QEmptyString_empty));
    }
    return &BSFixedString_QEmptyString_empty;
}

static inline void* UnpackObj_BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(const StackFrame& frame, uint32_t idx, uint32_t baseIdx, void* vm) {
    if (idx < frame.size) {
        return BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, idx, baseIdx), vm);
    }
    return 0;
}

// Marshals script arguments from the stack frame and dispatches to the native function stub.
// src: PC_PDB_2019 0x1413e4a80
bool NativeFunction::MarshallAndDispatch(
    Variable& self,
    void* vm,
    uint32_t stackId,
    Variable& outResult,
    const StackFrame& frame) const
{
    uint32_t baseIdx = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    void* a0 = UnpackObj_BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(frame, 0, baseIdx, vm);
    const BSFixedString* a1 = UnpackString(frame, 1, baseIdx);
    return BSScript_NativeFunction2_StubHandler_CallStub_Object_bool_TESObjectREFR_BSFixedString(&self, this->callback, a0, a1, vm, stackId, &outResult);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_Object_bool_TESObjectREFR_BSFixedString

// @f4 0x1413e4b90
namespace ns_BSScript_NativeFunction3_MarshallAndDispatch_Object {
namespace BSScript {

class Object;
class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack* parent;
    void* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t extra;
    uint32_t size;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
int32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* var);
BSScript::Object** BSScript_Variable_AsObjectReference(const BSScript::Variable* var);
bool BSScript_NativeFunction3_StubHandler_CallStub_Object(BSScript::Variable& baseValue, void* callback, BSScript::Object* arg1, BSScript::Object* arg2, float arg3, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline float UnpackFloat(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == 4 ? v->value.f : 0.0f;
}

namespace BSScript {

template <class Base, class R, class A1, class A2, class A3>
class NativeFunction3 {
public:
    virtual ~NativeFunction3() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction3<BSScript::Object, void, BSScript::Object*, BSScript::Object*, float>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    BSScript::Object* arg1 = 0 < frame.size ? *BSScript_Variable_AsObjectReference(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page)) : nullptr;
    BSScript::Object* arg2 = 1 < frame.size ? *BSScript_Variable_AsObjectReference(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 1, page)) : nullptr;
    float arg3 = 2 < frame.size ? UnpackFloat(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 2, page)) : 0.0f;
    return BSScript_NativeFunction3_StubHandler_CallStub_Object(baseValue, callback, arg1, arg2, arg3, vm, stackID, result);
}
}   // namespace ns_BSScript_NativeFunction3_MarshallAndDispatch_Object

// @f4 0x1413e4ca0
namespace ns_BSScript_NativeFunction4_MarshallAndDispatch_Object_TESForm {
class TESForm;

namespace BSScript {

class Object;
class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack* parent;
    void* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t extra;
    uint32_t size;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
int32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* var);
TESForm* BSScript_TypeTraits_TESForm_ExtractFromVariable_BGSActorBindings(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
BSScript::Object** BSScript_Variable_AsObjectReference(const BSScript::Variable* var);
bool BSScript_NativeFunction4_StubHandler_CallStub_Object_TESForm(BSScript::Variable& baseValue, void* callback, BSScript::Object* arg1, BSScript::Object* arg2, TESForm* arg3, bool arg4, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline bool UnpackBool(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == 5 ? (v->value.raw != 0) : false;
}

namespace BSScript {

template <class Base, class R, class A1, class A2, class A3, class A4>
class NativeFunction4 {
public:
    virtual ~NativeFunction4() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction4<BSScript::Object, void, BSScript::Object*, BSScript::Object*, TESForm*, bool>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    BSScript::Object* arg1 = 0 < frame.size ? *BSScript_Variable_AsObjectReference(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page)) : nullptr;
    BSScript::Object* arg2 = 1 < frame.size ? *BSScript_Variable_AsObjectReference(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 1, page)) : nullptr;
    TESForm* arg3 = 2 < frame.size ? BSScript_TypeTraits_TESForm_ExtractFromVariable_BGSActorBindings(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 2, page), vm) : nullptr;
    bool arg4 = 3 < frame.size ? UnpackBool(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 3, page)) : false;
    return BSScript_NativeFunction4_StubHandler_CallStub_Object_TESForm(baseValue, callback, arg1, arg2, arg3, arg4, vm, stackID, result);
}
}   // namespace ns_BSScript_NativeFunction4_MarshallAndDispatch_Object_TESForm

// @f4 0x1413e4df0
namespace ns_BSScript_NativeFunction4_MarshallAndDispatch_Object_BSFixedString {
struct BSFixedString { const char* data; };

struct Variable {
    uint64_t type;
    union {
        int32_t intVal;
        float floatVal;
        uint8_t boolVal;
        uint64_t raw;
    };
};

struct StackFrame {
    void* parent;
    uint8_t pad8[0x30];
    uint32_t size;
};

struct NativeFunction {
    uint8_t pad0[0x50];
    void* callback;

    bool MarshallAndDispatch(
        Variable& self,
        void* vm,
        uint32_t stackId,
        Variable& outResult,
        const StackFrame& frame) const;
};

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(void* parent, const StackFrame* frame);
const Variable* BSScript_Stack_GetStackFrameVariable(void* parent, const StackFrame* frame, uint32_t idx, uint32_t baseIdx);
extern BSFixedString BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern const char str_empty;
extern void (*atexit_BSFixedString_QEmptyString_empty)();
const BSFixedString* BSScript_Variable_AsStringReference(const Variable* var);
void BSFixedString_ctor_char(BSFixedString* dst, const char* src);
int atexit_atonexit(void (*fn)());
void* BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(const Variable* var, void* vm);
bool BSScript_NativeFunction4_StubHandler_CallStub_Object_BSFixedString(Variable* self, void* callback, void* a0, void* a1, const BSFixedString* a2, const BSFixedString* a3, void* vm, uint32_t stackId, Variable* outResult);
}

static inline const BSFixedString* UnpackString(const StackFrame& frame, uint32_t idx, uint32_t baseIdx) {
    if (idx < frame.size) {
        return BSScript_Variable_AsStringReference(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, idx, baseIdx));
    }
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(reinterpret_cast<void (*)()>(&atexit_BSFixedString_QEmptyString_empty));
    }
    return &BSFixedString_QEmptyString_empty;
}

static inline void* UnpackObj_BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(const StackFrame& frame, uint32_t idx, uint32_t baseIdx, void* vm) {
    if (idx < frame.size) {
        return BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, idx, baseIdx), vm);
    }
    return 0;
}

// Marshals script arguments from the stack frame and dispatches to the native function stub.
// src: PC_PDB_2019 0x1413e4df0
bool NativeFunction::MarshallAndDispatch(
    Variable& self,
    void* vm,
    uint32_t stackId,
    Variable& outResult,
    const StackFrame& frame) const
{
    uint32_t baseIdx = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    void* a0 = UnpackObj_BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(frame, 0, baseIdx, vm);
    void* a1 = UnpackObj_BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(frame, 1, baseIdx, vm);
    const BSFixedString* a2 = UnpackString(frame, 2, baseIdx);
    const BSFixedString* a3 = UnpackString(frame, 3, baseIdx);
    return BSScript_NativeFunction4_StubHandler_CallStub_Object_BSFixedString(&self, this->callback, a0, a1, a2, a3, vm, stackId, &outResult);
}
}   // namespace ns_BSScript_NativeFunction4_MarshallAndDispatch_Object_BSFixedString

// @f4 0x1413e4f90
namespace ns_BSScript_NativeFunction9_MarshallAndDispatch_Object {
class TESForm;
namespace BSScript {
class Object;
}
namespace BSScript {
struct Variable {
  unsigned __int64 type;
  union {
    unsigned __int64 raw;
    int integer;
  } value;
};
struct IVirtualMachine;
struct Stack;
struct StackFrame {
  Stack *parent;
  char invocationState[0x30];
  unsigned size;
};
} // namespace BSScript
using BSScript::IVirtualMachine;
using BSScript::Stack;
using BSScript::StackFrame;
using BSScript::Variable;
extern unsigned BSScript_Stack_GetPageForFrame(Stack *, const StackFrame *);
extern Variable *BSScript_Stack_GetStackFrameVariable(Stack *, const StackFrame *, unsigned, unsigned);
extern unsigned BSScript_TypeInfo_GetRawType(const Variable *);
namespace BSScript {
template <class Base, class Result, class A0, class A1, class A2, class A3,
          class A4, class A5, class A6, class A7, class A8>
struct NativeFunction9 {
  typedef Result (*Callback)(IVirtualMachine *, unsigned, Base *, A0, A1, A2,
                             A3, A4, A5, A6, A7, A8);
  char functionState[0x50];
  Callback callback;
  bool MarshallAndDispatch(Variable &, IVirtualMachine &, unsigned, Variable &,
                           const StackFrame &) const;
};
} // namespace BSScript
using BSScript::Object;
typedef BSScript::NativeFunction9<Object, void, Object *, Object *, TESForm *,
                                  TESForm *, int, int, int, int, bool>
    DispatchFunction;
extern Object *const &BSScript_Variable_AsObjectReference(const Variable *);
extern TESForm *BSScript_TypeTraits_TESForm_ExtractFromVariable_BGSActorBindings(const Variable *, IVirtualMachine &);
extern bool BSScript_NativeFunction9_StubHandler_CallStub_Object(Variable &, DispatchFunction::Callback, Object *,
                          Object *, TESForm *, TESForm *, int, int, int, int,
                          bool, IVirtualMachine &, unsigned, Variable &);

static inline Object *extractObject(Variable *arg) {
  return BSScript_Variable_AsObjectReference(arg);
}
static inline Object *readObject(const StackFrame &frame, unsigned index,
                                 unsigned page) {
  if (index < frame.size)
    return extractObject(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, index, page));
  return 0;
}
static inline TESForm *extractForm(Variable *arg, IVirtualMachine &vm) {
  return BSScript_TypeTraits_TESForm_ExtractFromVariable_BGSActorBindings(arg, vm);
}
static inline TESForm *readForm(const StackFrame &frame, unsigned index,
                                unsigned page, IVirtualMachine &vm) {
  if (index < frame.size)
    return extractForm(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, index, page), vm);
  return 0;
}
static inline int extractInteger(Variable *arg) {
  if (BSScript_TypeInfo_GetRawType(arg) == 3)
    return arg->value.integer;
  return 0;
}
static inline int readInteger(const StackFrame &frame, unsigned index,
                              unsigned page) {
  if (index < frame.size)
    return extractInteger(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, index, page));
  return 0;
}
static inline bool extractBoolean(Variable *arg) {
  if (BSScript_TypeInfo_GetRawType(arg) == 5)
    return arg->value.raw != 0;
  return false;
}
static inline bool readBoolean(const StackFrame &frame, unsigned index,
                               unsigned page) {
  if (index < frame.size)
    return extractBoolean(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, index, page));
  return false;
}
// src: RTTI, native dispatch slot 22 of the Object specialization.
template <>
bool DispatchFunction::MarshallAndDispatch(Variable &base, IVirtualMachine &vm,
                                           unsigned stackID, Variable &result,
                                           const StackFrame &frame) const {
  unsigned page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
  Object *first = readObject(frame, 0, page);
  Object *second = readObject(frame, 1, page);
  TESForm *third = readForm(frame, 2, page, vm);
  TESForm *fourth = readForm(frame, 3, page, vm);
  int fifth = readInteger(frame, 4, page);
  int sixth = readInteger(frame, 5, page);
  int seventh = readInteger(frame, 6, page);
  int eighth = readInteger(frame, 7, page);
  bool ninth = readBoolean(frame, 8, page);
  return BSScript_NativeFunction9_StubHandler_CallStub_Object(base, callback, first, second, third, fourth, fifth,
                       sixth, seventh, eighth, ninth, vm, stackID, result);
}
}   // namespace ns_BSScript_NativeFunction9_MarshallAndDispatch_Object

// @f4 0x1413e5360
namespace ns_std_Func_impl_Copy_lambda_0b964dbe {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_0b964dbe;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_0b964dbed50845a5b080c9e8b152e95b>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_0b964dbe_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_0b964dbe;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_lambda_0b964dbe

// @f4 0x1413e53e0
namespace ns_std_Func_impl_Copy_lambda_6b0764d4 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_6b0764d4;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_6b0764d404d008b173edce8b25a702d1>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_6b0764d4_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_6b0764d4;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_lambda_6b0764d4

// @f4 0x1413e5460
namespace ns_std_Func_impl_Delete_this_lambda_0b964dbe {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_0b964dbe...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda0b964dbeFuncImpl
{
    virtual Lambda0b964dbeFuncImpl* _Copy(void* where) = 0;
    virtual Lambda0b964dbeFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda0b964dbeFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda0b964dbeFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_0b964dbe

// @f4 0x1413e54c0
namespace ns_std_Func_impl_Delete_this_lambda_6b0764d4 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_6b0764d4...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda6b0764d4FuncImpl
{
    virtual Lambda6b0764d4FuncImpl* _Copy(void* where) = 0;
    virtual Lambda6b0764d4FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda6b0764d4FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda6b0764d4FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_6b0764d4

// @f4 0x1413e5520
namespace ns_std_Func_impl_Do_call_lambda_0b964dbe {
void BSScript_ArrayWrapper_GetArrayCopy(char*, void*, char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint8_t std_Func_impl_Do_call_lambda_0b964dbe(char* p0, void* p1)
{
    char* v1 = *reinterpret_cast<char**>((p0 + 0x10));
    char* v2 = *reinterpret_cast<char**>((p0 + 0x8));
    BSScript_ArrayWrapper_GetArrayCopy(v2, p1, v1);
    return 1;
}
}   // namespace ns_std_Func_impl_Do_call_lambda_0b964dbe

// @f4 0x1413e5540
namespace ns_std_Func_impl_Do_call_lambda_6b0764d4 {
void BSScript_ArrayWrapper_GetArrayCopy(char*, void*, char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint8_t std_Func_impl_Do_call_lambda_6b0764d4(char* p0, void* p1)
{
    char* v1 = *reinterpret_cast<char**>((p0 + 0x10));
    char* v2 = *reinterpret_cast<char**>((p0 + 0x8));
    BSScript_ArrayWrapper_GetArrayCopy(v2, p1, v1);
    return 1;
}
}   // namespace ns_std_Func_impl_Do_call_lambda_6b0764d4

// @f4 0x1413e55a0
namespace ns_std_Func_impl_Get_lambda_0b964dbe {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_0b964dbe(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_0b964dbe

// @f4 0x1413e55b0
namespace ns_std_Func_impl_Get_lambda_6b0764d4 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_6b0764d4(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_6b0764d4

// @f4 0x1413e55c0
namespace ns_std_Func_impl_Move_lambda_0b964dbe {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_0b964dbe;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_0b964dbed50845a5b080c9e8b152e95b>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_0b964dbe_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_0b964dbe;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_lambda_0b964dbe

// @f4 0x1413e5640
namespace ns_std_Func_impl_Move_lambda_6b0764d4 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_6b0764d4;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_6b0764d404d008b173edce8b25a702d1>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_6b0764d4_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_6b0764d4;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_lambda_6b0764d4

// @f4 0x1413e56c0
namespace ns_std_Func_impl_Target_type_lambda_0b964dbe {
// src: reasoned name

extern unsigned char lambda_0b964dbe_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_0b964dbe()
{
    return lambda_0b964dbe_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_lambda_0b964dbe

// @f4 0x1413e56d0
namespace ns_std_Func_impl_Target_type_lambda_6b0764d4 {
// src: reasoned name

extern unsigned char lambda_6b0764d4_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_6b0764d4()
{
    return lambda_6b0764d4_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_lambda_6b0764d4

// @f4 0x1413e56e0
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_0b964dbe {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_0b964dbe(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 32;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_0b964dbe

// @f4 0x1413e5730
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_6b0764d4 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_6b0764d4(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 32;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_6b0764d4

// @f4 0x1413e5780
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_0b964dbe {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_0b964dbe(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_0b964dbe

// @f4 0x1413e57d0
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_6b0764d4 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_6b0764d4(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_6b0764d4

// @f4 0x142ad9680
namespace ns_init_DEG_15_BGSScriptObjectBindings {
extern float DEG_1_BGSScriptObjectBindings;
extern float DEG_15_BGSScriptObjectBindings;

// Derives one global setting from another at startup.
void init_DEG_15_BGSScriptObjectBindings()
{
    DEG_15_BGSScriptObjectBindings = DEG_1_BGSScriptObjectBindings * 15.0f;
}
}   // namespace ns_init_DEG_15_BGSScriptObjectBindings

// @f4 0x142ad96a0
namespace ns_init_DEG_1_BGSScriptObjectBindings {
extern float DEG_TO_RAD_BGSScriptObjectBindings;
extern float DEG_1_BGSScriptObjectBindings;

void init_DEG_1_BGSScriptObjectBindings()
{
    DEG_1_BGSScriptObjectBindings = DEG_TO_RAD_BGSScriptObjectBindings;
}
}   // namespace ns_init_DEG_1_BGSScriptObjectBindings

// @f4 0x142ad96c0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSScriptObjectBindings {
extern unsigned char EmptyIdentifierSC_BGSScriptObjectBindings[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSScriptObjectBindings()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSScriptObjectBindings, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSScriptObjectBindings

// @f4 0x142ad96d0
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSScriptObjectBindings {
extern float fHk2BSScaleSC_BGSScriptObjectBindings;
extern float fBS2HkScaleSC_BGSScriptObjectBindings;

// Initializes the reciprocal of the global scale at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSScriptObjectBindings()
{
    fBS2HkScaleSC_BGSScriptObjectBindings = 1.0f / fHk2BSScaleSC_BGSScriptObjectBindings;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSScriptObjectBindings

// @f4 0x142ad96f0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSScriptObjectBindings {
extern float DEG_15_BGSScriptObjectBindings;
extern float fMaxAngleToConsiderForwardC_BGSScriptObjectBindings;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSScriptObjectBindings()
{
    fMaxAngleToConsiderForwardC_BGSScriptObjectBindings = DEG_15_BGSScriptObjectBindings;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSScriptObjectBindings

// @f4 0x142ad9710
namespace ns_init_Movement_Constants_fSmallAngleS_BGSScriptObjectBindings {
extern float DEG_1_BGSScriptObjectBindings;
extern float fSmallAngleS_BGSScriptObjectBindings;

void init_Movement_Constants_fSmallAngleS_BGSScriptObjectBindings()
{
    fSmallAngleS_BGSScriptObjectBindings = DEG_1_BGSScriptObjectBindings;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSScriptObjectBindings

// @f4 0x142ad9730
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSScriptObjectBindings {
extern float DEG_1_BGSScriptObjectBindings;
extern float fSmallAngleSpeedS_BGSScriptObjectBindings;

void init_Movement_Constants_fSmallAngleSpeedS_BGSScriptObjectBindings()
{
    fSmallAngleSpeedS_BGSScriptObjectBindings = DEG_1_BGSScriptObjectBindings;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSScriptObjectBindings

// @f4 0x142ad9750
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSScriptObjectBindings {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSScriptObjectBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSScriptObjectBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSScriptObjectBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSScriptObjectBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSScriptObjectBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSScriptObjectBindings

// @f4 0x142ad9780
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSScriptObjectBindings {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSScriptObjectBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSScriptObjectBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSScriptObjectBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSScriptObjectBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSScriptObjectBindings);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSScriptObjectBindings

// @f4 0x142ad97b0
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSScriptObjectBindings {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSScriptObjectBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sSelfVarNameC_BGSScriptObjectBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSScriptObjectBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSScriptObjectBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSScriptObjectBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSScriptObjectBindings

// @f4 0x142ad97e0
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSScriptObjectBindings {
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSScriptObjectBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sStateVarNameC_BGSScriptObjectBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSScriptObjectBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSScriptObjectBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSScriptObjectBindings);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSScriptObjectBindings

// @f4 0x142ad9810
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSScriptObjectBindings {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSScriptObjectBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSScriptObjectBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSScriptObjectBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSScriptObjectBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSScriptObjectBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSScriptObjectBindings

// @f4 0x142ad9840
namespace ns_init_ScriptShared_sUserFlagConditional_BGSScriptObjectBindings {
class BSFixedString;
extern BSFixedString sUserFlagConditional_BGSScriptObjectBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_ScriptShared_sUserFlagConditional_BGSScriptObjectBindings();
int atexit_atonexit(void (*cleanup)());

void init_ScriptShared_sUserFlagConditional_BGSScriptObjectBindings()
{
    BSFixedString_ctor_char(&sUserFlagConditional_BGSScriptObjectBindings, "conditional");
    atexit_atonexit(atexit_ScriptShared_sUserFlagConditional_BGSScriptObjectBindings);
}
}   // namespace ns_init_ScriptShared_sUserFlagConditional_BGSScriptObjectBindings

// @f4 0x142ad9870
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSScriptObjectBindings {
extern "C" float fBS2HkScaleSC_BGSScriptObjectBindings;
extern "C" float vBS2HkScaleSC_BGSScriptObjectBindings;
extern "C" float vBS2HkScaleSC_m128_f32_1_BGSScriptObjectBindings;
extern "C" float vBS2HkScaleSC_m128_f32_2_BGSScriptObjectBindings;

// src: reasoned name - copies the source float into the three component globals.
void CopyFloatToComponents()
{
    float v = fBS2HkScaleSC_BGSScriptObjectBindings;
    vBS2HkScaleSC_BGSScriptObjectBindings = v;
    vBS2HkScaleSC_m128_f32_1_BGSScriptObjectBindings = v;
    vBS2HkScaleSC_m128_f32_2_BGSScriptObjectBindings = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSScriptObjectBindings

// @f4 0x142ad98a0
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSScriptObjectBindings {
extern float fHk2BSScaleSC_BGSScriptObjectBindings;
extern float vHk2BSScaleSC_BGSScriptObjectBindings;
extern float vHk2BSScaleSC_m128_f32_1_BGSScriptObjectBindings;
extern float vHk2BSScaleSC_m128_f32_2_BGSScriptObjectBindings;

void init_bhkConvert_vHk2BSScaleSC_BGSScriptObjectBindings()
{
	vHk2BSScaleSC_BGSScriptObjectBindings = fHk2BSScaleSC_BGSScriptObjectBindings;
	vHk2BSScaleSC_m128_f32_1_BGSScriptObjectBindings = fHk2BSScaleSC_BGSScriptObjectBindings;
	vHk2BSScaleSC_m128_f32_2_BGSScriptObjectBindings = fHk2BSScaleSC_BGSScriptObjectBindings;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSScriptObjectBindings

// @f4 0x142bf9950
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSScriptObjectBindings {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSScriptObjectBindings

// @f4 0x142bf99e0
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSScriptObjectBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSScriptObjectBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSScriptObjectBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSScriptObjectBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSScriptObjectBindings

// @f4 0x142bf99f0
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSScriptObjectBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSScriptObjectBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSScriptObjectBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSScriptObjectBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSScriptObjectBindings

// @f4 0x142bf9a00
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSScriptObjectBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSScriptObjectBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSScriptObjectBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSScriptObjectBindings); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSScriptObjectBindings

// @f4 0x142bf9a10
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSScriptObjectBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSScriptObjectBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSScriptObjectBindings() { BSFixedString_dtor(&sStateVarNameC_BGSScriptObjectBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSScriptObjectBindings

// @f4 0x142bf9a20
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSScriptObjectBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSScriptObjectBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSScriptObjectBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSScriptObjectBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSScriptObjectBindings

// @f4 0x142bf9a30
namespace ns_atexit_ScriptShared_sUserFlagConditional_BGSScriptObjectBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUserFlagConditional_BGSScriptObjectBindings;
void BSFixedString_dtor(void *object);

void atexit_ScriptShared_sUserFlagConditional_BGSScriptObjectBindings() { BSFixedString_dtor(&sUserFlagConditional_BGSScriptObjectBindings); }
}   // namespace ns_atexit_ScriptShared_sUserFlagConditional_BGSScriptObjectBindings
