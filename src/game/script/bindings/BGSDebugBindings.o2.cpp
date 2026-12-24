// Functions of game/script/bindings/BGSDebugBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <windows.h>
#include <cstdlib>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x1413be040
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_BGSDebugBindings_2 {
class TESObjectREFR;
namespace BSScript {
struct StaticFunctionTag;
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
TESObjectREFR* BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction1_StubHandler_CallStub_BGSDebugBindings_2(BSScript::Variable& baseValue, BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, TESObjectREFR*>::Callback callback, TESObjectREFR* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page), vm) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_BGSDebugBindings_2(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<BSScript::StaticFunctionTag, void, TESObjectREFR*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_BGSDebugBindings_2

// @f4 0x1413be0e0
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_BGSDebugBindings_3 {
class TESQuest;
namespace BSScript {
struct StaticFunctionTag;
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
TESQuest* BSScript_TypeTraits_TESQuest_ExtractFromVariable(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction1_StubHandler_CallStub_BGSDebugBindings_3(BSScript::Variable& baseValue, BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, TESQuest*>::Callback callback, TESQuest* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? BSScript_TypeTraits_TESQuest_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page), vm) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_BGSDebugBindings_3(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<BSScript::StaticFunctionTag, void, TESQuest*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_BGSDebugBindings_3

// @f4 0x1413be180
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_BGSDebugBindings_4 {
namespace BSScript {
struct StaticFunctionTag;
}

namespace BSScript {

// A script value: its raw type, then the value.  src: modding community (CommonLibF4 BSScript::Variable layout)
class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        uint64_t raw;
    } value;
};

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

// A native Papyrus function with 1 argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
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
uint32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* variable);

inline bool UnpackBool(BSScript::Variable* variable)
{
    return BSScript_TypeInfo_GetRawType(variable) == 5 ? variable->value.raw != 0 : false;
}

bool BSScript_NativeFunction1_StubHandler_CallStub_BGSDebugBindings_4(BSScript::Variable& baseValue, BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, bool>::Callback callback, bool arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the arguments from the caller's stack frame and calls the native function with them.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? UnpackBool(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, 0, page)) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_BGSDebugBindings_4(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<BSScript::StaticFunctionTag, void, bool>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_BGSDebugBindings_4

// @f4 0x1413be230
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_BGSDebugBindings_5 {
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
uint64_t BSScript_NativeFunction1_StubHandler_CallStub_BGSDebugBindings_5(void* first, void* handler, void* name, void* second, int32_t flag, void* last);

uint64_t BSScript_NativeFunction1_MarshallAndDispatch_BGSDebugBindings(NativeFunctionOwner* owner, void* first, void* second, int32_t flag, void* last, ArgumentBlock* block)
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
    return BSScript_NativeFunction1_StubHandler_CallStub_BGSDebugBindings_5(first, owner->handler, name, second, flag, last);
}
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_BGSDebugBindings_5

// @f4 0x1413be300
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_BGSDebugBindings {
struct Record {
    void* manager;
    uint8_t unk08[0x30];
    uint32_t count;
};

struct Item {
    uint64_t unk00;
    int32_t value;
};

struct Context {
    uint8_t unk00[0x50];
    void* unk50;
};

struct Object {
    void* data;
};

extern "C" uint32_t BSFixedString_QEmptyString_local_static_guard;
extern "C" Object BSFixedString_QEmptyString_empty;
extern "C" const char string_2[];
extern "C" uint8_t atexit_BSFixedString_QEmptyString_empty_address;

uint32_t BSScript_Stack_GetPageForFrame(void* manager, Record* record);
void* BSScript_Stack_GetStackFrameVariable(void* manager, Record* record, int kind, uint32_t index);
void* BSScript_Variable_AsStringReference(void* item);
void atexit_atonexit(uint8_t*);
int BSScript_TypeInfo_GetRawType(void*);
uint32_t BSScript_NativeFunction2_StubHandler_CallStub_BGSDebugBindings(void* target, void* field, Object* name, int32_t value, void* arg3, uint32_t arg4, void* arg5);
void BSFixedString_ctor_char(Object* str, const char* text);

uint32_t BSScript_NativeFunction2_MarshallAndDispatch_BGSDebugBindings(Context* context, void* target, void* arg3, uint32_t arg4, void* arg5, Record* record)
{
    uint32_t index = BSScript_Stack_GetPageForFrame(record->manager, record);

    Object* name;
    if (record->count > 0) {
        void* item = BSScript_Stack_GetStackFrameVariable(record->manager, record, 0, index);
        name = (Object*)BSScript_Variable_AsStringReference(item);
    } else {
        name = &BSFixedString_QEmptyString_empty;
        if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            BSFixedString_ctor_char(name, string_2);
            atexit_atonexit((uint8_t*)&atexit_BSFixedString_QEmptyString_empty_address);
        }
    }

    int32_t value;
    if (record->count > 1) {
        Item* item = (Item*)BSScript_Stack_GetStackFrameVariable(record->manager, record, 1, index);
        if (BSScript_TypeInfo_GetRawType((void*)item) == 3) {
            int32_t raw = item->value;
            value = raw < 0 ? 0 : raw;
        } else {
            value = 0;
        }
    } else {
        value = 0;
    }

    return BSScript_NativeFunction2_StubHandler_CallStub_BGSDebugBindings(target, context->unk50, name, value, arg3, arg4, arg5);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_BGSDebugBindings

// @f4 0x1413be420
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_BGSDebugBindings_2 {
extern unsigned int BSScript_Stack_GetPageForFrame(void* context, void* arguments);
extern void* BSScript_Stack_GetStackFrameVariable(void* context, void* arguments, unsigned int index, unsigned int type);
extern void* BSScript_Variable_AsStringReference(void* argument);
extern void** BSScript_Variable_AsObjectReference(void* argument);
extern unsigned int BSFixedString_QEmptyString_local_static_guard;
extern void* BSFixedString_QEmptyString_empty;
extern const char string_2[];
extern void BSFixedString_ctor_char(void* string, const char* text);
extern void atexit_BSFixedString_QEmptyString_empty();
extern int atexit_atonexit(void (*callback)());
extern bool BSScript_NativeFunction2_StubHandler_CallStub_BGSDebugBindings_2(void* target, void* owner, void* name, void* object, void* context, unsigned int flags, void* result);
// src: reasoned name; unwraps optional string and object arguments for a native call.
bool InvokeNativeWithOptionalNameAndObject(void* self, void* target, void* context,
    unsigned int flags, void* result, void* arguments)
{
    char* values = static_cast<char*>(arguments);
    unsigned int type = BSScript_Stack_GetPageForFrame(*static_cast<void**>(arguments), arguments);
    void* name;
    if (*reinterpret_cast<unsigned int*>(values + 0x38) > 0) {
        void* argument = BSScript_Stack_GetStackFrameVariable(*static_cast<void**>(arguments), arguments, 0, type);
        name = BSScript_Variable_AsStringReference(argument);
    } else {
        name = &BSFixedString_QEmptyString_empty;
        if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, string_2);
            atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
        }
    }
    void* object;
    if (*reinterpret_cast<unsigned int*>(values + 0x38) > 1) {
        void* argument = BSScript_Stack_GetStackFrameVariable(*static_cast<void**>(arguments), arguments, 1, type);
        object = *BSScript_Variable_AsObjectReference(argument);
    } else {
        object = 0;
    }
    return BSScript_NativeFunction2_StubHandler_CallStub_BGSDebugBindings_2(target, *reinterpret_cast<void**>(static_cast<char*>(self) + 0x50),
        name, object, context, flags, result);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_BGSDebugBindings_2

// @f4 0x1413be530
namespace ns_BSScript_NativeFunction3_MarshallAndDispatch_BGSDebugBindings {
struct BSFixedString { const char* data; };

struct Variable {
    uint64_t type;
    union {
        int32_t intVal;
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
extern const char string_2;
extern void (*atexit_BSFixedString_QEmptyString_empty_address)();
const BSFixedString* BSScript_Variable_AsStringReference(const Variable* var);
void BSFixedString_ctor_char(BSFixedString* dst, const char* src);
int atexit_atonexit(void (*fn)());
uint32_t BSScript_TypeInfo_GetRawType(const Variable* var);
bool BSScript_NativeFunction3_StubHandler_CallStub_BGSDebugBindings(Variable* self, void* callback, const BSFixedString* a0, const BSFixedString* a1, uint32_t a2, void* vm, uint32_t stackId, Variable* outResult);
}

static inline const BSFixedString* UnpackString(const StackFrame& frame, uint32_t idx, uint32_t baseIdx) {
    if (idx < frame.size) {
        return BSScript_Variable_AsStringReference(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, idx, baseIdx));
    }
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &string_2);
        atexit_atonexit(reinterpret_cast<void (*)()>(&atexit_BSFixedString_QEmptyString_empty_address));
    }
    return &BSFixedString_QEmptyString_empty;
}

static inline uint32_t UnpackUInt(const StackFrame& frame, uint32_t idx, uint32_t baseIdx) {
    if (idx < frame.size) {
        const Variable* v = BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, idx, baseIdx);
        if (BSScript_TypeInfo_GetRawType(v) == 3) {
            int32_t raw = v->intVal;
            return raw < 0 ? 0 : static_cast<uint32_t>(raw);
        }
    }
    return 0;
}

// Marshals script arguments from the stack frame and dispatches to the native function stub.
// src: PC_PDB_2019 0x1413be530
bool NativeFunction::MarshallAndDispatch(
    Variable& self,
    void* vm,
    uint32_t stackId,
    Variable& outResult,
    const StackFrame& frame) const
{
    uint32_t baseIdx = BSScript_Stack_GetPageForFrame(frame.parent, &frame);
    const BSFixedString* a0 = UnpackString(frame, 0, baseIdx);
    const BSFixedString* a1 = UnpackString(frame, 1, baseIdx);
    uint32_t a2 = UnpackUInt(frame, 2, baseIdx);
    return BSScript_NativeFunction3_StubHandler_CallStub_BGSDebugBindings(&self, this->callback, a0, a1, a2, vm, stackId, &outResult);
}
}   // namespace ns_BSScript_NativeFunction3_MarshallAndDispatch_BGSDebugBindings

// @f4 0x1413bea10
namespace ns_BSTSingletonImplicit_GameScript_LatentPlayerMover_QInstance {
extern long BSTSingletonImplicit_GameScript_LatentPlayerMover_QInstance_initBarrier;
extern unsigned int BSTSingletonImplicit_local_static_guard_48;
extern const void* GameScript_LatentPlayerMover_vftable;
void atexit_BSTSingletonImplicit_instance_BGSDebugBindings();

class BSPrecisionTimer
{
public:
    static void Initialize() throw();
};

namespace GameScript
{
namespace
{
    class LatentPlayerMover : public BSPrecisionTimer
    {
    public:
        LatentPlayerMover()
            : m_vftable(&GameScript_LatentPlayerMover_vftable)
            , m_pUnk08(0)
            , m_pUnk10(0)
            , m_pUnk18(0)
            , m_iUnk20(0)
            , m_bUnk24(false)
        {
            Initialize();
        }

    private:
        const void* m_vftable;  // 0x00
        void* m_pUnk08;         // 0x08
        void* m_pUnk10;         // 0x10
        void* m_pUnk18;         // 0x18
        int m_iUnk20;           // 0x20
        bool m_bUnk24;          // 0x24
    };
}
}

extern GameScript::LatentPlayerMover BSTSingletonImplicit_GameScript_LatentPlayerMover_QInstance_instance;

// src: PC_PDB_2019 0x1413bea10
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance()
    {
        long& initBarrier = BSTSingletonImplicit_GameScript_LatentPlayerMover_QInstance_initBarrier;

        long state = initBarrier;
        if (state != 2)
        {
            state = _InterlockedCompareExchange(&initBarrier, 1, 0);
            if (state == 1)
            {
                unsigned int spin = 0;
                for (;;)
                {
                    if (spin < 10000)
                    {
                        ++spin;
                        Sleep(0);
                    }
                    else
                        Sleep(1);
                    const long newState = initBarrier;
                    state = newState;
                    if (newState != 1)
                        break;
                }
            }
        }

        if ((BSTSingletonImplicit_local_static_guard_48 & 1) == 0)
        {
            BSTSingletonImplicit_local_static_guard_48 |= 1;
            new (&BSTSingletonImplicit_GameScript_LatentPlayerMover_QInstance_instance) T();
            atexit(atexit_BSTSingletonImplicit_instance_BGSDebugBindings);
        }

        if (state == 0)
        {
            _mm_mfence();
            initBarrier = 2;
        }
        return BSTSingletonImplicit_GameScript_LatentPlayerMover_QInstance_instance;
    }
};

template class BSTSingletonImplicit<GameScript::LatentPlayerMover>;
}   // namespace ns_BSTSingletonImplicit_GameScript_LatentPlayerMover_QInstance

// @f4 0x1413beb00
namespace ns_BSScript_TypeTraits_BSScript_Object_QTypeInfo {
struct RefCountedEntry
{
	void** vtable;
	long refCount;
};

struct ObjectTypeInfo;

struct SmartPointer
{
	RefCountedEntry* ptr;
};

struct TypeInfo
{
	uint64_t data;
};

struct VirtualMachineVTable
{
	void (*pad00[8])();
	bool (*GetObjectTypeInfo)(void* vm, void* type, SmartPointer* out);
};

struct VirtualMachine
{
	VirtualMachineVTable* vtable;
};

extern uint8_t sBaseObjectNameC_BGSDebugBindings;

extern "C" TypeInfo* BSScript_TypeInfo_ctor_BSScriptTypeInfo(TypeInfo* out, SmartPointer* ptr, bool flag);

TypeInfo* BSScript_TypeTraits_BSScript_Object_QTypeInfo(TypeInfo* out, VirtualMachine* vm)
{
	SmartPointer pobjType;
	pobjType.ptr = nullptr;
	TypeInfo converted;
	TypeInfo constant;
	TypeInfo* value;

	if (vm->vtable->GetObjectTypeInfo(vm, &sBaseObjectNameC_BGSDebugBindings, &pobjType))
		value = BSScript_TypeInfo_ctor_BSScriptTypeInfo(&converted, &pobjType, false);
	else
	{
		constant.data = 0;
		*reinterpret_cast<uint32_t*>(&constant) = 1;
		value = &constant;
	}

	*reinterpret_cast<uint64_t*>(out) = *reinterpret_cast<uint64_t*>(value);

	RefCountedEntry* held = pobjType.ptr;
	if (held != nullptr && _InterlockedDecrement(&held->refCount) == 0)
		reinterpret_cast<void (*)(RefCountedEntry*, int)>(held->vtable[0])(held, 1);

	return out;
}
}   // namespace ns_BSScript_TypeTraits_BSScript_Object_QTypeInfo

// @f4 0x1413bec80
namespace ns_BSScript_TypeTraits_TESQuest_TypeMatches {
extern "C" {
    int __fastcall BSScript_TypeInfo_GetRawType(void* obj);
    void** __fastcall BSScript_Variable_AsObjectReference(void* obj);
    void* __fastcall BSScript_Object_GetHandle(void* sub);
}

struct _1413bec80_Mgr {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" _1413bec80_Mgr* BSScript_Object_pHandlePolicy;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot(void* obj) {
    bool ok = (BSScript_TypeInfo_GetRawType(obj) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *BSScript_Variable_AsObjectReference(obj);
        if (sub && BSScript_Object_pHandlePolicy->Check(0x50, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSScript_TypeTraits_TESQuest_TypeMatches
