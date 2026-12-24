// Functions of Scaleform/gfx/as3/obj/text/as3_obj_text_textfield in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include <atomic>
#include <string.h>
#include <new>

// @f4 0x1423a2080
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Text_All {
// src: PC_PDB_2019 0x1423a2080
// Scaleform AS3 thunk for TextField method 82 (int and int arguments, returns a value): unboxes the arguments (defaults
// when missing), calls the method through the thunk's member-function pointer unless the VM is handling an
// exception, then boxes the returned number into the result value.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl_text
{
class __multiple_inheritance TextField;
}
}

class Value;

typedef void (Instances::fl_text::TextField::*TextFieldMethod)(Value& result, long a0, long a1);
extern TextFieldMethod Scaleform_GFx_AS3_ThunkFunc2_Method_181;   // the thunk's method pointer (code, this adjustment)

class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

class Object;

class CheckResult
{
public:
    CheckResult() {}

    bool Result;
};

class Value
{
public:
    enum
    {
        kNumber = 4,
        kKindMask = 0x1f
    };

    struct VU
    {
        double V1;
        void* V2;
    };

    Object* GetObject() const { return static_cast<Object*>(value.V2Obj); }
    CheckResult Convert2Int32(long& result) const;

    void SetKind(unsigned k) { Flags = (Flags & ~kKindMask) | k; }
    void AssignUnsafe(double v)
    {
        SetKind(kNumber);
        VU u;
        u.V1 = v;
        value.vu = u;
    }

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    union
    {
        VU vu;
        void* V2Obj;
    } value;
};


template <class R>
struct UnboxArgV0;

template <>
struct UnboxArgV0<const Value>
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), r(aresult) {}

    VM& vm;
    Value& r;
};

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& d) : d0(d) {}

    A0 d0;
};

template <class A0, class A1>
struct DefArgs2 : public DefArgs1<A0>
{
    DefArgs2(const A0& ad0, const A1& ad1) : DefArgs1<A0>(ad0), d1(ad1) {}

    A1 d1;
};

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    UnboxArgV1(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(avm, aresult), a0(da.d0)
    {
        if (argc > 0)
            argv[0].Convert2Int32(a0);
    }

    A0 a0;
};

template <class R, class A0, class A1>
struct UnboxArgV2 : public UnboxArgV1<R, A0>
{
    UnboxArgV2(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs2<A0, A1>& da)
        : UnboxArgV1<R, A0>(avm, aresult, argc, argv, da), a1(da.d1)
    {
        if (!avm.IsException() && argc > 1)
            argv[1].Convert2Int32(a1);
    }

    A1 a1;
};

struct ThunkInfo;

template <class T, int N, class R, class A0, class A1>
struct ThunkFunc2
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc2<Instances::fl_text::TextField, 82, const Value, long, long>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                    Value& result, unsigned int argc,
                                                                    const Value* argv)
{
    Instances::fl_text::TextField* self = reinterpret_cast<Instances::fl_text::TextField*>(obj.GetObject());
    UnboxArgV2<const Value, long, long> args(
        vm, result, argc, argv,
        DefArgs2<long, long>(0, 0));
    if (!vm.IsException())
        (self->*Scaleform_GFx_AS3_ThunkFunc2_Method_181)(args.r, args.a0, args.a1);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Text_All

// @f4 0x1423a2130
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Text_All_2 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// The result of a value conversion.  src: modding community (Buffout 4 PDB)
class CheckResult {
public:
    CheckResult(bool ok) : result(ok) {}  // src: reasoned (returned through a hidden pointer, so it has a constructor)

    bool result;
};

// An ActionScript 3 value.  src: modding community (Buffout 4 PDB)
class Value {
public:
    // Scaleform::GFx::AS3::Value::Convert2Int32  // src: modding community (Buffout 4 PDB)
    CheckResult Convert2Int32(long& result) const;

    void* GetObject() const { return object; }

    uint32_t flags;    // src: reasoned (the object pointer is at +0x10)
    void* bonus;
    void* object;
};

// The ActionScript 3 virtual machine.  src: RTTI
class VM {
public:
    bool IsException() const { return exceptionPending; }

    uint8_t pad000[0xA8];
    bool exceptionPending;  // src: reasoned (tested before the call)
};

// src: modding community (Buffout 4 PDB)
class ThunkInfo;

namespace Instances {
namespace fl_text {
// class key unknown (no RTTI)
class __multiple_inheritance TextField;
}
}

// The arguments of a one-argument method, read from the script values.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 {
    UnboxArgV1(VM& vm, R& result, uint32_t argc, Value* argv) : vm(vm), result(result), a0(0)
    {
        if (argc > 0) {
            argv[0].Convert2Int32(a0);
        }
    }

    VM& vm;
    R& result;
    A0 a0;
};

// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Instances::fl_text::TextField::*Scaleform_GFx_AS3_ThunkFunc1_Method_365)(Value& result, long a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_text::TextField, 42, Value, long>::Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv)
{
    Instances::fl_text::TextField* object = static_cast<Instances::fl_text::TextField*>(thisValue.GetObject());
    UnboxArgV1<Value, long> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*Scaleform_GFx_AS3_ThunkFunc1_Method_365)(args.result, args.a0);
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Text_All_2

// @f4 0x1423a21a0
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Text_All_3 {
struct Condition
{
    uint8_t unknown000[0xa8];
    uint8_t unknown0a8;
};

struct Holder
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern bool Scaleform_GFx_AS3_Value_Convert2Boolean(void* buffer);
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_part_68;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_348)(uint64_t target, void* context, uint32_t flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Text_All(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(buffer);
    if (condition->unknown0a8 == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_348(target + Scaleform_GFx_AS3_ThunkFunc1_Method_part_68, context, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Text_All_3

// @f4 0x1423a2200
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_TextFormat_MakeClassTraits {
namespace Scaleform { namespace GFx { namespace AS3 {

class MemoryHeap
{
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
    virtual void* Alloc(size_t size, const void* info);
};

struct VM
{
    char pad00[0x30];
    MemoryHeap* MHeap;
};

struct ClassInfo;

template <class T>
struct Pickable
{
    T* pV;
    explicit Pickable(T* p) : pV(p) {}
};

}}}

using namespace Scaleform::GFx::AS3;

extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void Scaleform_GFx_AS3_Class_ctor(void* cls, void* classTraits);
extern const ClassInfo Scaleform_GFx_AS3_fl_text_TextFormatCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_text_TextFormat_vftable[];
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_text_TextFormat_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_text {
class TextFormat
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    TextFormat(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_text_TextFormat_vftable;
    }
    static Pickable<TextFormat> MakeClassTraits(VM& vm);
};
}}
namespace InstanceTraits { namespace fl_text {
class TextFormat
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    TextFormat(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_InstanceTraits_fl_text_TextFormat_vftable;
    }
};
}}
}}}

// src: Scaleform AS3 ClassInfo at 0x142f010f0 (TypeInfo "TextFormat", package "flash.text"; its factory slot is this function)
Pickable<ClassTraits::fl_text::TextFormat> ClassTraits::fl_text::TextFormat::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<TextFormat> ctr(new (mh) TextFormat(vm, Scaleform_GFx_AS3_fl_text_TextFormatCI));
    Pickable<InstanceTraits::fl_text::TextFormat> itr(new (mh) InstanceTraits::fl_text::TextFormat(vm, Scaleform_GFx_AS3_fl_text_TextFormatCI));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        Scaleform_GFx_AS3_Class_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_TextFormat_MakeClassTraits

// @f4 0x1423a22e0
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All {
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_part_141;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_599)(void*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All(void* apA, void* apB, char* apC, void* apD)
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_599(*reinterpret_cast<char**>(apC + 0x10) + Scaleform_GFx_AS3_ThunkFunc0_Method_part_141, apD);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All

// @f4 0x1423a2300
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_2 {
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_part_125;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_576)(long long, unsigned int*);

struct Context {
    unsigned char field_00[0xa8];
    unsigned char disabled;
};

struct Source {
    long long field_00;
    long long field_08;
    long long offset;
};

struct Value16 {
    unsigned int code;
    unsigned int field_04;
    long long field_08;
};

struct Record {
    unsigned int flags;
    unsigned int field_04;
    long long field_08;
    Value16 value;
};

struct Lookup {
    Context* context;
    Record* record;
    unsigned int code;
};

// Looks up a value through the global callback and stores it in the record unless the context is disabled.
void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_2(void* unused, Context* context, Source* source, Record* record)
{
    Lookup lookup;
    lookup.context = context;
    lookup.record = record;
    lookup.code = 0;
    Scaleform_GFx_AS3_ThunkFunc0_Method_576(static_cast<long long>(Scaleform_GFx_AS3_ThunkFunc0_Method_part_125) + source->offset, &lookup.code);
    if (lookup.context->disabled == 0) {
        Record* target = lookup.record;
        unsigned int code = lookup.code;
        unsigned int flags = target->flags;
        target->flags = (flags & 0xffffffe2) | 2;
        Value16 result;
        result.code = code;
        target->value = result;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_2

// @f4 0x1423a24b0
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_3 {
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_552)(void* target, void* slot);
extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_part_109;

void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_ASString(void* target, void* slot);
void Scaleform_GFx_ASStringNode_ReleaseNode(void* object);

struct RefObject {
    uint8_t pad0[0x18];
    int32_t refCount;

    void Release() {
        if (--refCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(this);
    }
};

struct Attachment {
    uint8_t pad0[0x40];
    RefObject object;
};

struct Node {
    uint8_t pad0[0x208];
    Attachment* attachment;
};

struct SceneObject {
    uint8_t pad0[0x10];
    Node* node;
    uint8_t pad1[0x90];
    bool visible;
};

struct AnimationContext {
    uint8_t pad0[0x10];
    char* anchor;
};

struct Frame {
    SceneObject* object;
    void* target;
    RefObject* ref;
};

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_3(void* owner, SceneObject* object, AnimationContext* context, void* target) {
    char* anchor = context->anchor;
    Frame frame;
    frame.object = object;
    frame.target = target;
    frame.ref = &frame.object->node->attachment->object;
    ++frame.ref->refCount;
    Scaleform_GFx_AS3_ThunkFunc0_Method_552(anchor + Scaleform_GFx_AS3_ThunkFunc0_Method_part_109, &frame.ref);
    if (!frame.object->visible)
        Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_ASString(frame.target, &frame.ref);
    frame.ref->Release();
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_3

// @f4 0x1423a2660
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Text_All_5 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// The result of a value conversion.  src: modding community (Buffout 4 PDB)
class CheckResult {
public:
    CheckResult(bool ok) : result(ok) {}  // src: reasoned (returned through a hidden pointer, so it has a constructor)

    bool result;
};

// An ActionScript 3 value.  src: modding community (Buffout 4 PDB)
class Value {
public:
    // Scaleform::GFx::AS3::Value::Convert2Int32  // src: modding community (Buffout 4 PDB)
    CheckResult Convert2Int32(long& result) const;

    void* GetObject() const { return object; }

    uint32_t flags;    // src: reasoned (the object pointer is at +0x10)
    void* bonus;
    void* object;
};

// The ActionScript 3 virtual machine.  src: RTTI
class VM {
public:
    bool IsException() const { return exceptionPending; }

    uint8_t pad000[0xA8];
    bool exceptionPending;  // src: reasoned (tested before the call)
};

// src: modding community (Buffout 4 PDB)
class ThunkInfo;

namespace Instances {
namespace fl_text {
// class key unknown (no RTTI)
class __multiple_inheritance TextField;
}
}

// The arguments of a one-argument method, read from the script values.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 {
    UnboxArgV1(VM& vm, R& result, uint32_t argc, Value* argv) : vm(vm), result(result), a0(0)
    {
        if (argc > 0) {
            argv[0].Convert2Int32(a0);
        }
    }

    VM& vm;
    R& result;
    A0 a0;
};

// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Instances::fl_text::TextField::*Scaleform_GFx_AS3_ThunkFunc1_Method_366)(Value& result, long a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_text::TextField, 44, Value, long>::Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv)
{
    Instances::fl_text::TextField* object = static_cast<Instances::fl_text::TextField*>(thisValue.GetObject());
    UnboxArgV1<Value, long> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*Scaleform_GFx_AS3_ThunkFunc1_Method_366)(args.result, args.a0);
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Text_All_5

// @f4 0x1423a27d0
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_4 {
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_part_142;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_600)(void*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_4(void* apA, void* apB, char* apC, void* apD)
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_600(*reinterpret_cast<char**>(apC + 0x10) + Scaleform_GFx_AS3_ThunkFunc0_Method_part_142, apD);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_4

// @f4 0x1423a27f0
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_5 {
// Bound native method: the target object derives from two bases, so the stored member pointer carries a this adjustment.
struct NativeBaseA
{
    virtual ~NativeBaseA();
};

struct NativeBaseB
{
    virtual ~NativeBaseB();
};

struct NativeTarget : NativeBaseA, NativeBaseB
{
};

extern void (NativeTarget::*Scaleform_GFx_AS3_ThunkFunc0_Method_577)(bool& result);

struct CallState
{
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    uint64_t unknown48;
    uint64_t unknown50;
    uint64_t unknown58;
    uint64_t unknown60;
    uint64_t unknown68;
    uint64_t unknown70;
    uint64_t unknown78;
    uint64_t unknown80;
    uint64_t unknown88;
    uint64_t unknown90;
    uint64_t unknown98;
    uint64_t unknownA0;
    bool failed;  // 0xA8
};

struct CallArgs
{
    uint64_t unknown00;
    uint64_t unknown08;
    NativeTarget* target;  // 0x10
};

struct ResultValue
{
    bool flag;
    uint64_t extra;

    explicit ResultValue(bool newFlag) : flag(newFlag) {}
};

struct ResultSlot
{
    uint32_t flags;  // bit 0: holds a value; bits 1-4: value kind
    uint32_t unknown04;
    uint64_t unknown08;
    ResultValue value;  // 0x10
};

// The call keeps its inputs and the returned flag together; the method writes the flag through a reference.
struct CallContext
{
    CallState* state;
    ResultSlot* out;
    bool result;
};

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_5(void* self, CallState* state, CallArgs* args, ResultSlot* out)
{
    CallContext context = { state, out, false };
    (args->target->*Scaleform_GFx_AS3_ThunkFunc0_Method_577)(context.result);
    if (!context.state->failed)
    {
        ResultSlot* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue(flag);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_5

// @f4 0x1423a2860
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_6 {
struct ScriptObject;
struct ScriptNode
{
    void* interface;
    ScriptObject* owner;
    ScriptNode* parent;
    uint32_t references;
};

struct ScriptObject
{
    uint8_t objectState[0x40];
    ScriptNode root;
};

struct MovieState
{
    uint8_t movieState[0x208];
    ScriptObject* scriptObject;
};

struct Movie
{
    uint64_t movieHeader[2];
    MovieState* state;
    uint8_t scriptState[0x90];
    bool suppressResult;
};

struct CallbackTarget
{
    uint64_t targetState[2];
    char* receiver;
};

struct ScriptResult;
struct CallbackBinding;

struct ScriptNodePtr
{
    ScriptNode* node;

    void Acquire(ScriptNode& root)
    {
        node = &root;
        ++node->references;
    }
};

void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_ASString(ScriptResult* result, const ScriptNodePtr& node);
void Scaleform_GFx_ASStringNode_ReleaseNode(ScriptNode* node);
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_553)(void* receiver, ScriptNodePtr& node, CallbackTarget* target, ScriptResult* result);
extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_part_110;

struct CallbackInvocation
{
    Movie* movie;
    ScriptResult* result;
    ScriptNodePtr node;

    void Invoke(char* receiver, CallbackTarget* target, ScriptResult* output)
    {

        node.Acquire(movie->state->scriptObject->root);
        Scaleform_GFx_AS3_ThunkFunc0_Method_553(receiver + Scaleform_GFx_AS3_ThunkFunc0_Method_part_110, node, target, output);
        if (!movie->suppressResult)
            Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_ASString(result, node);
        ScriptNode* acquired = node.node;
        if (--acquired->references == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(acquired);
    }
};

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_6(CallbackBinding* binding, Movie* movie, CallbackTarget* target, ScriptResult* result)
{
    char* receiver = target->receiver;
    CallbackInvocation invocation;
    invocation.movie = movie;
    invocation.result = result;
    invocation.Invoke(receiver, target, result);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_6

// @f4 0x1423a2a10
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Text_All_8 {
struct Entry {
    char pad[0x10];
    char* data;
};

struct Source {
    char pad[0xa8];
    bool locked;
};

struct Unknown;

bool Scaleform_GFx_AS3_Value_Convert2Boolean(Unknown* arg);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_part_81;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_367)(char* destination, char* text, bool flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Text_All_4(void* unused, Source* source, Entry* entry, char* text, unsigned int count, Unknown* arg) {
    char* data = entry->data;
    bool flag = false;
    if (count > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(arg);
    if (!source->locked)
        Scaleform_GFx_AS3_ThunkFunc1_Method_367(data + Scaleform_GFx_AS3_ThunkFunc1_Method_part_81, text, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Text_All_8

// @f4 0x1423a2b70
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_StaticText_MakeClassTraits {
namespace Scaleform { namespace GFx { namespace AS3 {

class MemoryHeap
{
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
    virtual void* Alloc(size_t size, const void* info);
};

struct VM
{
    char pad00[0x30];
    MemoryHeap* MHeap;
};

struct ClassInfo;

template <class T>
struct Pickable
{
    T* pV;
    explicit Pickable(T* p) : pV(p) {}
};

}}}

using namespace Scaleform::GFx::AS3;

extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_display_DisplayObject_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void Scaleform_GFx_AS3_InstanceTraits_fl_display_DisplayObject_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void Scaleform_GFx_AS3_Class_ctor(void* cls, void* classTraits);
extern const ClassInfo Scaleform_GFx_AS3_fl_text_StaticTextCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_text_StaticText_vftable[];
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_text_StaticText_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_text {
class StaticText
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    StaticText(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_display_DisplayObject_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_text_StaticText_vftable;
    }
    static Pickable<StaticText> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_text {
class StaticText
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    StaticText(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_InstanceTraits_fl_display_DisplayObject_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_InstanceTraits_fl_text_StaticText_vftable;
    }
};
}}

namespace Classes { namespace fl_text {
class StaticText;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f03180 (TypeInfo "StaticText", package "flash.text"; its factory slot is this function)
Pickable<ClassTraits::fl_text::StaticText> ClassTraits::fl_text::StaticText::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<StaticText> ctr(new (mh) StaticText(vm, Scaleform_GFx_AS3_fl_text_StaticTextCI));
    Pickable<InstanceTraits::fl_text::StaticText> itr(new (mh) InstanceTraits::fl_text::StaticText(vm, Scaleform_GFx_AS3_fl_text_StaticTextCI));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        Scaleform_GFx_AS3_Class_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_StaticText_MakeClassTraits

// @f4 0x1423a2c50
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_7 {
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_part_143;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_601)(void*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_7(void* apA, void* apB, char* apC, void* apD)
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_601(*reinterpret_cast<char**>(apC + 0x10) + Scaleform_GFx_AS3_ThunkFunc0_Method_part_143, apD);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_7

// @f4 0x1423a2c70
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_8 {
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_part_126;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_578)(long long, unsigned int*);

struct Context {
    unsigned char field_00[0xa8];
    unsigned char disabled;
};

struct Source {
    long long field_00;
    long long field_08;
    long long offset;
};

struct Value16 {
    unsigned int code;
    unsigned int field_04;
    long long field_08;
};

struct Record {
    unsigned int flags;
    unsigned int field_04;
    long long field_08;
    Value16 value;
};

struct Lookup {
    Context* context;
    Record* record;
    unsigned int code;
};

// Looks up a value through the global callback and stores it in the record unless the context is disabled.
void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_8(void* unused, Context* context, Source* source, Record* record)
{
    Lookup lookup;
    lookup.context = context;
    lookup.record = record;
    lookup.code = 0;
    Scaleform_GFx_AS3_ThunkFunc0_Method_578(static_cast<long long>(Scaleform_GFx_AS3_ThunkFunc0_Method_part_126) + source->offset, &lookup.code);
    if (lookup.context->disabled == 0) {
        Record* target = lookup.record;
        unsigned int code = lookup.code;
        unsigned int flags = target->flags;
        target->flags = (flags & 0xffffffe2) | 2;
        Value16 result;
        result.code = code;
        target->value = result;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_8

// @f4 0x1423a2ce0
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_9 {
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_part_103;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_545)(void*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_9(void* apA, void* apB, char* apC, void* apD)
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_545(*reinterpret_cast<char**>(apC + 0x10) + Scaleform_GFx_AS3_ThunkFunc0_Method_part_103, apD);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_9

// @f4 0x1423a2d00
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_10 {
// Bound native method: the target object derives from two bases, so the stored member pointer carries a this adjustment.
struct NativeBaseA
{
    virtual ~NativeBaseA();
};

struct NativeBaseB
{
    virtual ~NativeBaseB();
};

struct NativeTarget : NativeBaseA, NativeBaseB
{
};

extern void (NativeTarget::*Scaleform_GFx_AS3_ThunkFunc0_Method_554)(bool& result);

struct CallState
{
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    uint64_t unknown48;
    uint64_t unknown50;
    uint64_t unknown58;
    uint64_t unknown60;
    uint64_t unknown68;
    uint64_t unknown70;
    uint64_t unknown78;
    uint64_t unknown80;
    uint64_t unknown88;
    uint64_t unknown90;
    uint64_t unknown98;
    uint64_t unknownA0;
    bool failed;  // 0xA8
};

struct CallArgs
{
    uint64_t unknown00;
    uint64_t unknown08;
    NativeTarget* target;  // 0x10
};

struct ResultValue
{
    bool flag;
    uint64_t extra;

    explicit ResultValue(bool newFlag) : flag(newFlag) {}
};

struct ResultSlot
{
    uint32_t flags;  // bit 0: holds a value; bits 1-4: value kind
    uint32_t unknown04;
    uint64_t unknown08;
    ResultValue value;  // 0x10
};

// The call keeps its inputs and the returned flag together; the method writes the flag through a reference.
struct CallContext
{
    CallState* state;
    ResultSlot* out;
    bool result;
};

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_10(void* self, CallState* state, CallArgs* args, ResultSlot* out)
{
    CallContext context = { state, out, false };
    (args->target->*Scaleform_GFx_AS3_ThunkFunc0_Method_554)(context.result);
    if (!context.state->failed)
    {
        ResultSlot* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue(flag);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_10

// @f4 0x1423a2d70
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_11 {
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_548)(void* target, void* slot);
extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_part_106;

void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_ASString(void* target, void* slot);
void Scaleform_GFx_ASStringNode_ReleaseNode(void* object);

struct RefObject {
    uint8_t pad0[0x18];
    int32_t refCount;

    void Release() {
        if (--refCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(this);
    }
};

struct Attachment {
    uint8_t pad0[0x40];
    RefObject object;
};

struct Node {
    uint8_t pad0[0x208];
    Attachment* attachment;
};

struct SceneObject {
    uint8_t pad0[0x10];
    Node* node;
    uint8_t pad1[0x90];
    bool visible;
};

struct AnimationContext {
    uint8_t pad0[0x10];
    char* anchor;
};

struct Frame {
    SceneObject* object;
    void* target;
    RefObject* ref;
};

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_11(void* owner, SceneObject* object, AnimationContext* context, void* target) {
    char* anchor = context->anchor;
    Frame frame;
    frame.object = object;
    frame.target = target;
    frame.ref = &frame.object->node->attachment->object;
    ++frame.ref->refCount;
    Scaleform_GFx_AS3_ThunkFunc0_Method_548(anchor + Scaleform_GFx_AS3_ThunkFunc0_Method_part_106, &frame.ref);
    if (!frame.object->visible)
        Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_ASString(frame.target, &frame.ref);
    frame.ref->Release();
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_11

// @f4 0x1423a2f20
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_12 {
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_part_127;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_579)(long long, unsigned int*);

struct Context {
    unsigned char field_00[0xa8];
    unsigned char disabled;
};

struct Source {
    long long field_00;
    long long field_08;
    long long offset;
};

struct Value16 {
    unsigned int code;
    unsigned int field_04;
    long long field_08;
};

struct Record {
    unsigned int flags;
    unsigned int field_04;
    long long field_08;
    Value16 value;
};

struct Lookup {
    Context* context;
    Record* record;
    unsigned int code;
};

// Looks up a value through the global callback and stores it in the record unless the context is disabled.
void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_12(void* unused, Context* context, Source* source, Record* record)
{
    Lookup lookup;
    lookup.context = context;
    lookup.record = record;
    lookup.code = 0;
    Scaleform_GFx_AS3_ThunkFunc0_Method_579(static_cast<long long>(Scaleform_GFx_AS3_ThunkFunc0_Method_part_127) + source->offset, &lookup.code);
    if (lookup.context->disabled == 0) {
        Record* target = lookup.record;
        unsigned int code = lookup.code;
        unsigned int flags = target->flags;
        target->flags = (flags & 0xffffffe2) | 2;
        Value16 result;
        result.code = code;
        target->value = result;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_12

// @f4 0x1423a2f90
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Text_All_11 {
struct Entry {
    char pad[0x10];
    char* data;
};

struct Source {
    char pad[0xa8];
    bool locked;
};

struct Unknown;

bool Scaleform_GFx_AS3_Value_Convert2Boolean(Unknown* arg);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_part_70;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_351)(char* destination, char* text, bool flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Text_All_7(void* unused, Source* source, Entry* entry, char* text, unsigned int count, Unknown* arg) {
    char* data = entry->data;
    bool flag = false;
    if (count > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(arg);
    if (!source->locked)
        Scaleform_GFx_AS3_ThunkFunc1_Method_351(data + Scaleform_GFx_AS3_ThunkFunc1_Method_part_70, text, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Text_All_11

// @f4 0x1423a2ff0
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_13 {
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_part_144;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_602)(void*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_13(void* apA, void* apB, char* apC, void* apD)
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_602(*reinterpret_cast<char**>(apC + 0x10) + Scaleform_GFx_AS3_ThunkFunc0_Method_part_144, apD);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_13

// @f4 0x1423a3010
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_14 {
struct ScaleformVMState
{
    char unk00[0xa8];
    bool exceptionRaised;
};

union ScaleformValueData
{
    double number;
    struct
    {
        void* first;
        void* second;
    };
};

struct ScaleformValue
{
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    ScaleformValueData data;

    void SetNumber(double value)
    {
        ScaleformValueData temp;
        temp.number = value;
        flags = (flags & ~0x1bu) | 4;
        data = temp;
    }
};

class __multiple_inheritance ScaleformNumberSetter;
typedef void (ScaleformNumberSetter::*NumberSetterMethod)(double* value);

extern NumberSetterMethod Scaleform_GFx_AS3_ThunkFunc0_Method_580;
double Scaleform_GFx_NumberUtil_NaN(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = Scaleform_GFx_NumberUtil_NaN(context);
    (object->*Scaleform_GFx_AS3_ThunkFunc0_Method_580)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_14

// @f4 0x1423a3080
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_15 {
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_part_104;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_546)(void*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_14(void* apA, void* apB, char* apC, void* apD)
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_546(*reinterpret_cast<char**>(apC + 0x10) + Scaleform_GFx_AS3_ThunkFunc0_Method_part_104, apD);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_15

// @f4 0x1423a30a0
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_16 {
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_part_111;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_555)(long long, unsigned int*);

struct Context {
    unsigned char field_00[0xa8];
    unsigned char disabled;
};

struct Source {
    long long field_00;
    long long field_08;
    long long offset;
};

struct Value16 {
    unsigned int code;
    unsigned int field_04;
    long long field_08;
};

struct Record {
    unsigned int flags;
    unsigned int field_04;
    long long field_08;
    Value16 value;
};

struct Lookup {
    Context* context;
    Record* record;
    unsigned int code;
};

// Looks up a value through the global callback and stores it in the record unless the context is disabled.
void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_15(void* unused, Context* context, Source* source, Record* record)
{
    Lookup lookup;
    lookup.context = context;
    lookup.record = record;
    lookup.code = 0;
    Scaleform_GFx_AS3_ThunkFunc0_Method_555(static_cast<long long>(Scaleform_GFx_AS3_ThunkFunc0_Method_part_111) + source->offset, &lookup.code);
    if (lookup.context->disabled == 0) {
        Record* target = lookup.record;
        unsigned int code = lookup.code;
        unsigned int flags = target->flags;
        target->flags = (flags & 0xffffffe3) | 3;
        Value16 result;
        result.code = code;
        target->value = result;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_16

// @f4 0x1423a3110
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_TextRenderer_MakeClassTraits {
namespace Scaleform { namespace GFx { namespace AS3 {

class MemoryHeap
{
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
    virtual void* Alloc(size_t size, const void* info);
};

struct VM
{
    char pad00[0x30];
    MemoryHeap* MHeap;
};

struct ClassInfo;

template <class T>
struct Pickable
{
    T* pV;
    explicit Pickable(T* p) : pV(p) {}
};

}}}

using namespace Scaleform::GFx::AS3;

extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void* Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void* traits, VM& vm, const ClassInfo& ci);
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void Scaleform_GFx_AS3_Class_ctor(void* cls, void* classTraits) throw();
extern const ClassInfo Scaleform_GFx_AS3_fl_text_TextRendererCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_text_TextRenderer_vftable[];
extern const void* const Scaleform_GFx_AS3_Classes_fl_text_TextRenderer_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_text {
class TextRenderer
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    TextRenderer(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_text_TextRenderer_vftable;
    }
    static Pickable<TextRenderer> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_text {
class TextRenderer;
}}

namespace Classes { namespace fl_text {
class TextRenderer
{
public:
    const void* const* vtable;
    char body[0x48];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    TextRenderer(ClassTraits::fl_text::TextRenderer& traits)
    {
        Scaleform_GFx_AS3_Class_ctor(this, &traits);
        vtable = Scaleform_GFx_AS3_Classes_fl_text_TextRenderer_vftable;
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f00df0 (TypeInfo "TextRenderer", package "flash.text"; its factory slot is this function)
Pickable<ClassTraits::fl_text::TextRenderer> ClassTraits::fl_text::TextRenderer::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<TextRenderer> ctr(new (mh) TextRenderer(vm, Scaleform_GFx_AS3_fl_text_TextRendererCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_text::TextRenderer> itr(static_cast<InstanceTraits::fl_text::TextRenderer*>(itrMemory ? Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(itrMemory, vm, Scaleform_GFx_AS3_fl_text_TextRendererCI) : 0));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    Pickable<Classes::fl_text::TextRenderer> cl(new (mh) Classes::fl_text::TextRenderer(*ctr.pV));
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_TextRenderer_MakeClassTraits

// @f4 0x1423a3340
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Text_All_13 {
// Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Text_All_8: the script-side entry of a native method that takes one number: reads the first argument as a
// number (Scaleform_GFx_NumberUtil_NaN's value when there is none), and unless the call has raised an exception calls the method
// held in Scaleform_GFx_AS3_ThunkFunc1_Method_368 on the target object. Written after the Scaleform GFx source (private reference); every
// type is a private stand-in with names of our own.

class __multiple_inheritance ScriptObject;

struct ConversionResult
{
    ConversionResult() {}
    bool succeeded;
};

struct ScriptValue
{
    ConversionResult Scaleform_GFx_AS3_Value_Convert2Number(double& number) const;

    uint8_t unknown000[0x10];
    ScriptObject* object;
};

struct ScriptMachine
{
    uint8_t unknown000[0xa8];
    bool exceptionPending;
};

struct CallInfo;

extern void (ScriptObject::*Scaleform_GFx_AS3_ThunkFunc1_Method_368)(ScriptValue& result, double argument);

double Scaleform_GFx_NumberUtil_NaN();

struct NumberArgument
{
    NumberArgument(ScriptMachine& machine, ScriptValue& result, double value)
        : machine(machine), result(result), value(value)
    {
    }

    ScriptMachine& machine;
    ScriptValue& result;
    double value;
};

void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Text_All_8(const CallInfo& info, ScriptMachine& machine, const ScriptValue& self, ScriptValue& result,
                   uint32_t count, const ScriptValue* arguments)
{
    ScriptObject* object = self.object;
    NumberArgument argument(machine, result, Scaleform_GFx_NumberUtil_NaN());
    if (count > 0)
        arguments[0].Scaleform_GFx_AS3_Value_Convert2Number(argument.value);
    if (!machine.exceptionPending)
        (object->*Scaleform_GFx_AS3_ThunkFunc1_Method_368)(argument.result, argument.value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Text_All_13

// @f4 0x1423a33d0
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_17 {
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_part_105;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_547)(void*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_16(void* apA, void* apB, char* apC, void* apD)
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_547(*reinterpret_cast<char**>(apC + 0x10) + Scaleform_GFx_AS3_ThunkFunc0_Method_part_105, apD);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_17

// @f4 0x1423a33f0
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Text_All_14 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// The result of a value conversion.  src: modding community (Buffout 4 PDB)
class CheckResult {
public:
    CheckResult(bool ok) : result(ok) {}  // src: reasoned (returned through a hidden pointer, so it has a constructor)

    bool result;
};

// An ActionScript 3 value.  src: modding community (Buffout 4 PDB)
class Value {
public:
    // Scaleform::GFx::AS3::Value::Convert2UInt32  // src: modding community (Buffout 4 PDB)
    CheckResult Scaleform_GFx_AS3_Value_Convert2UInt32(unsigned long& result) const;

    void* GetObject() const { return object; }

    uint32_t flags;    // src: reasoned (the object pointer is at +0x10)
    void* bonus;
    void* object;
};

// The ActionScript 3 virtual machine.  src: RTTI
class VM {
public:
    bool IsException() const { return exceptionPending; }

    uint8_t pad000[0xA8];
    bool exceptionPending;  // src: reasoned (tested before the call)
};

// src: modding community (Buffout 4 PDB)
class ThunkInfo;

namespace Instances {
namespace fl_text {
// class key unknown (no RTTI)
class __multiple_inheritance TextField;
}
}

// The arguments of a one-argument method, read from the script values.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 {
    UnboxArgV1(VM& vm, R& result, uint32_t argc, Value* argv) : vm(vm), result(result), a0(0)
    {
        if (argc > 0) {
            argv[0].Scaleform_GFx_AS3_Value_Convert2UInt32(a0);
        }
    }

    VM& vm;
    R& result;
    A0 a0;
};

// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Instances::fl_text::TextField::*Scaleform_GFx_AS3_ThunkFunc1_Method_352)(Value& result, unsigned long a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_text::TextField, 9, Value, unsigned long>::Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv)
{
    Instances::fl_text::TextField* object = static_cast<Instances::fl_text::TextField*>(thisValue.GetObject());
    UnboxArgV1<Value, unsigned long> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*Scaleform_GFx_AS3_ThunkFunc1_Method_352)(args.result, args.a0);
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Text_All_14

// @f4 0x1423a3460
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_TextFieldAutoSize_MakeClassTraits {
namespace Scaleform { namespace GFx { namespace AS3 {

class MemoryHeap
{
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
    virtual void* Alloc(size_t size, const void* info);
};

struct VM
{
    char pad00[0x30];
    MemoryHeap* MHeap;
};

struct ClassInfo;

template <class T>
struct Pickable
{
    T* pV;
    explicit Pickable(T* p) : pV(p) {}
};

}}}

using namespace Scaleform::GFx::AS3;

extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void* Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void* traits, VM& vm, const ClassInfo& ci);
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void Scaleform_GFx_AS3_Class_ctor(void* cls, void* classTraits) throw();
extern const ClassInfo Scaleform_GFx_AS3_fl_text_TextFieldAutoSizeCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_text_TextFieldAutoSize_vftable[];
extern const void* const Scaleform_GFx_AS3_Classes_fl_text_TextFieldAutoSize_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_text {
class TextFieldAutoSize
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    TextFieldAutoSize(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_text_TextFieldAutoSize_vftable;
    }
    static Pickable<TextFieldAutoSize> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_text {
class TextFieldAutoSize;
}}

namespace Classes { namespace fl_text {
class TextFieldAutoSize
{
public:
    const void* const* vtable;
    char pad08[0x48];
    const char* CENTER;
    const char* LEFT;
    const char* NONE;
    const char* RIGHT;

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    TextFieldAutoSize(ClassTraits::fl_text::TextFieldAutoSize& traits)
    {
        Scaleform_GFx_AS3_Class_ctor(this, &traits);
        vtable = Scaleform_GFx_AS3_Classes_fl_text_TextFieldAutoSize_vftable;
        CENTER = "center";
        LEFT = "left";
        NONE = "none";
        RIGHT = "right";
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f00e50 (TypeInfo "TextFieldAutoSize", package "flash.text"; its factory slot is this function)
Pickable<ClassTraits::fl_text::TextFieldAutoSize> ClassTraits::fl_text::TextFieldAutoSize::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<TextFieldAutoSize> ctr(new (mh) TextFieldAutoSize(vm, Scaleform_GFx_AS3_fl_text_TextFieldAutoSizeCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_text::TextFieldAutoSize> itr(static_cast<InstanceTraits::fl_text::TextFieldAutoSize*>(itrMemory ? Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(itrMemory, vm, Scaleform_GFx_AS3_fl_text_TextFieldAutoSizeCI) : 0));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    Pickable<Classes::fl_text::TextFieldAutoSize> cl(new (mh) Classes::fl_text::TextFieldAutoSize(*ctr.pV));
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_TextFieldAutoSize_MakeClassTraits

// @f4 0x1423a3570
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_18 {
// Scaleform AS3 thunk for a method that writes its result: calls the bound member-function pointer on the object
// held by the `this` value, passing the result value through.

class Value;

// Two bases, as the script object classes have, so its member-function pointers carry an adjustor.
class FirstBase {
public:
    void* unk00;
};

class SecondBase {
public:
    void* unk00;
};

class Instance : public FirstBase, public SecondBase {
};

// A script value: kind flags, bonus pointer, payload.
class Value {
public:
    uint32_t flags;
    void* bonus;       // 08
    Instance* object;  // 10
};

class ThunkInfo;
class VM;

extern void (Instance::*Scaleform_GFx_AS3_ThunkFunc0_Method_603)(Value& result);

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_17(const ThunkInfo& info, VM& vm, const Value& self, Value& result, unsigned argc, const Value* argv)
{
    (self.object->*Scaleform_GFx_AS3_ThunkFunc0_Method_603)(result);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_18

// @f4 0x1423a3790
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_20 {
// Bound native method: the target object derives from two bases, so the stored member pointer carries a this adjustment.
struct NativeBaseA
{
    virtual ~NativeBaseA();
};

struct NativeBaseB
{
    virtual ~NativeBaseB();
};

struct NativeTarget : NativeBaseA, NativeBaseB
{
};

extern void (NativeTarget::*Scaleform_GFx_AS3_ThunkFunc0_Method_556)(bool& result);

struct CallState
{
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    uint64_t unknown48;
    uint64_t unknown50;
    uint64_t unknown58;
    uint64_t unknown60;
    uint64_t unknown68;
    uint64_t unknown70;
    uint64_t unknown78;
    uint64_t unknown80;
    uint64_t unknown88;
    uint64_t unknown90;
    uint64_t unknown98;
    uint64_t unknownA0;
    bool failed;  // 0xA8
};

struct CallArgs
{
    uint64_t unknown00;
    uint64_t unknown08;
    NativeTarget* target;  // 0x10
};

struct ResultValue
{
    bool flag;
    uint64_t extra;

    explicit ResultValue(bool newFlag) : flag(newFlag) {}
};

struct ResultSlot
{
    uint32_t flags;  // bit 0: holds a value; bits 1-4: value kind
    uint32_t unknown04;
    uint64_t unknown08;
    ResultValue value;  // 0x10
};

// The call keeps its inputs and the returned flag together; the method writes the flag through a reference.
struct CallContext
{
    CallState* state;
    ResultSlot* out;
    bool result;
};

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_19(void* self, CallState* state, CallArgs* args, ResultSlot* out)
{
    CallContext context = { state, out, false };
    (args->target->*Scaleform_GFx_AS3_ThunkFunc0_Method_556)(context.result);
    if (!context.state->failed)
    {
        ResultSlot* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue(flag);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_20

// @f4 0x1423a3800
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_21 {
struct RefObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;  // 20
};

struct Holder
{
    uint64_t unk00;
    uint64_t unk08;
    char* unk10;
};

struct Context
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
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    bool unkA8;
};

typedef void (*LookupFn)(char* base, RefObject** out);

extern LookupFn Scaleform_GFx_AS3_ThunkFunc0_Method_549;
extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_part_107;

void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(void* target, RefObject* obj);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
    }
}

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_20(void* unused, Context* ctx, Holder* holder, void* target)
{
    struct Locals
    {
        Context* ctx;
        void* target;
        RefObject* obj;
    } l;
    l.ctx = ctx;
    l.target = target;
    l.obj = nullptr;
    Scaleform_GFx_AS3_ThunkFunc0_Method_549(holder->unk10 + Scaleform_GFx_AS3_ThunkFunc0_Method_part_107, &l.obj);
    if (!l.ctx->unkA8) {
        void* t = l.target;
        RefObject* arg = l.obj;
        if (arg) {
            arg->refCount++;
            arg->refCount &= 0x8FBFFFFF;
        }
        Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(t, arg);
        ReleaseRef(arg);
    }
    ReleaseRef(l.obj);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_21

// @f4 0x1423a3aa0
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Text_All_18 {
struct Entry {
    char pad[0x10];
    char* data;
};

struct Source {
    char pad[0xa8];
    bool locked;
};

struct Unknown;

bool Scaleform_GFx_AS3_Value_Convert2Boolean(Unknown* arg);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_part_71;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_353)(char* destination, char* text, bool flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Text_All_10(void* unused, Source* source, Entry* entry, char* text, unsigned int count, Unknown* arg) {
    char* data = entry->data;
    bool flag = false;
    if (count > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(arg);
    if (!source->locked)
        Scaleform_GFx_AS3_ThunkFunc1_Method_353(data + Scaleform_GFx_AS3_ThunkFunc1_Method_part_71, text, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Text_All_18

// @f4 0x1423a3b00
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_22 {
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_part_108;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_550)(void*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_21(void* apA, void* apB, char* apC, void* apD)
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_550(*reinterpret_cast<char**>(apC + 0x10) + Scaleform_GFx_AS3_ThunkFunc0_Method_part_108, apD);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_22

// @f4 0x1423a3b20
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_23 {
struct RefObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;  // 20
};

struct Holder
{
    uint64_t unk00;
    uint64_t unk08;
    char* unk10;
};

struct Context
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
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    bool unkA8;
};

typedef void (*LookupFn)(char* base, RefObject** out);

extern LookupFn Scaleform_GFx_AS3_ThunkFunc0_Method_604;
extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_part_145;

void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(void* target, RefObject* obj);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
    }
}

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_22(void* unused, Context* ctx, Holder* holder, void* target)
{
    struct Locals
    {
        Context* ctx;
        void* target;
        RefObject* obj;
    } l;
    l.ctx = ctx;
    l.target = target;
    l.obj = nullptr;
    Scaleform_GFx_AS3_ThunkFunc0_Method_604(holder->unk10 + Scaleform_GFx_AS3_ThunkFunc0_Method_part_145, &l.obj);
    if (!l.ctx->unkA8) {
        void* t = l.target;
        RefObject* arg = l.obj;
        if (arg) {
            arg->refCount++;
            arg->refCount &= 0x8FBFFFFF;
        }
        Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(t, arg);
        ReleaseRef(arg);
    }
    ReleaseRef(l.obj);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_23

// @f4 0x1423a3bd0
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_24 {
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_582)(void* target, void* slot);
extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_part_128;

void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_ASString(void* target, void* slot);
void Scaleform_GFx_ASStringNode_ReleaseNode(void* object);

struct RefObject {
    uint8_t pad0[0x18];
    int32_t refCount;

    void Release() {
        if (--refCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(this);
    }
};

struct Attachment {
    uint8_t pad0[0x40];
    RefObject object;
};

struct Node {
    uint8_t pad0[0x208];
    Attachment* attachment;
};

struct SceneObject {
    uint8_t pad0[0x10];
    Node* node;
    uint8_t pad1[0x90];
    bool visible;
};

struct AnimationContext {
    uint8_t pad0[0x10];
    char* anchor;
};

struct Frame {
    SceneObject* object;
    void* target;
    RefObject* ref;
};

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_23(void* owner, SceneObject* object, AnimationContext* context, void* target) {
    char* anchor = context->anchor;
    Frame frame;
    frame.object = object;
    frame.target = target;
    frame.ref = &frame.object->node->attachment->object;
    ++frame.ref->refCount;
    Scaleform_GFx_AS3_ThunkFunc0_Method_582(anchor + Scaleform_GFx_AS3_ThunkFunc0_Method_part_128, &frame.ref);
    if (!frame.object->visible)
        Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_ASString(frame.target, &frame.ref);
    frame.ref->Release();
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_24

// @f4 0x1423a3c40
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_25 {
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_part_112;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_557)(long long, unsigned int*);

struct Context {
    unsigned char field_00[0xa8];
    unsigned char disabled;
};

struct Source {
    long long field_00;
    long long field_08;
    long long offset;
};

struct Value16 {
    unsigned int code;
    unsigned int field_04;
    long long field_08;
};

struct Record {
    unsigned int flags;
    unsigned int field_04;
    long long field_08;
    Value16 value;
};

struct Lookup {
    Context* context;
    Record* record;
    unsigned int code;
};

// Looks up a value through the global callback and stores it in the record unless the context is disabled.
void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_24(void* unused, Context* context, Source* source, Record* record)
{
    Lookup lookup;
    lookup.context = context;
    lookup.record = record;
    lookup.code = 0;
    Scaleform_GFx_AS3_ThunkFunc0_Method_557(static_cast<long long>(Scaleform_GFx_AS3_ThunkFunc0_Method_part_112) + source->offset, &lookup.code);
    if (lookup.context->disabled == 0) {
        Record* target = lookup.record;
        unsigned int code = lookup.code;
        unsigned int flags = target->flags;
        target->flags = (flags & 0xffffffe3) | 3;
        Value16 result;
        result.code = code;
        target->value = result;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_25

// @f4 0x1423a3f70
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Text_All_22 {
struct ConvertResult
{
    bool ok;
    ConvertResult() {}
};

struct GFxValue
{
    ConvertResult Scaleform_GFx_AS3_Value_Convert2UInt32(uint32_t* out) const;
};

struct HandlerBaseA
{
    virtual ~HandlerBaseA();
};

struct HandlerBaseB
{
    virtual ~HandlerBaseB();
};

struct Handler : public HandlerBaseA, public HandlerBaseB
{
};

typedef void (Handler::*HandlerMethod)(void* data, uint32_t value);

extern HandlerMethod Scaleform_GFx_AS3_ThunkFunc1_Method_354;

struct Owner
{
    uint64_t unk00;
    uint64_t unk08;
    Handler* handler;
};

struct Caller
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
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    bool disabled;
};

struct CallArgs
{
    Caller* caller;
    void* data;
    uint32_t value;
};

void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Text_All_13(void* self, Caller* caller, Owner* owner, void* data, uint32_t argCount, const GFxValue* args)
{
    Handler* handler = owner->handler;
    CallArgs call = { caller, data, 0 };
    if (argCount > 0)
    {
        args->Scaleform_GFx_AS3_Value_Convert2UInt32(&call.value);
    }
    if (!caller->disabled)
    {
        (handler->*Scaleform_GFx_AS3_ThunkFunc1_Method_354)(call.data, call.value);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Text_All_22

// @f4 0x1423a40e0
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_26 {
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_605)(void* target, void* slot);
extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_part_146;

void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_ASString(void* target, void* slot);
void Scaleform_GFx_ASStringNode_ReleaseNode(void* object);

struct RefObject {
    uint8_t pad0[0x18];
    int32_t refCount;

    void Release() {
        if (--refCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(this);
    }
};

struct Attachment {
    uint8_t pad0[0x40];
    RefObject object;
};

struct Node {
    uint8_t pad0[0x208];
    Attachment* attachment;
};

struct SceneObject {
    uint8_t pad0[0x10];
    Node* node;
    uint8_t pad1[0x90];
    bool visible;
};

struct AnimationContext {
    uint8_t pad0[0x10];
    char* anchor;
};

struct Frame {
    SceneObject* object;
    void* target;
    RefObject* ref;
};

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_25(void* owner, SceneObject* object, AnimationContext* context, void* target) {
    char* anchor = context->anchor;
    Frame frame;
    frame.object = object;
    frame.target = target;
    frame.ref = &frame.object->node->attachment->object;
    ++frame.ref->refCount;
    Scaleform_GFx_AS3_ThunkFunc0_Method_605(anchor + Scaleform_GFx_AS3_ThunkFunc0_Method_part_146, &frame.ref);
    if (!frame.object->visible)
        Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_ASString(frame.target, &frame.ref);
    frame.ref->Release();
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_26

// @f4 0x1423a4150
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_27 {
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_part_129;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_583)(long long, unsigned int*);

struct Context {
    unsigned char field_00[0xa8];
    unsigned char disabled;
};

struct Source {
    long long field_00;
    long long field_08;
    long long offset;
};

struct Value16 {
    unsigned int code;
    unsigned int field_04;
    long long field_08;
};

struct Record {
    unsigned int flags;
    unsigned int field_04;
    long long field_08;
    Value16 value;
};

struct Lookup {
    Context* context;
    Record* record;
    unsigned int code;
};

// Looks up a value through the global callback and stores it in the record unless the context is disabled.
void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_26(void* unused, Context* context, Source* source, Record* record)
{
    Lookup lookup;
    lookup.context = context;
    lookup.record = record;
    lookup.code = 0;
    Scaleform_GFx_AS3_ThunkFunc0_Method_583(static_cast<long long>(Scaleform_GFx_AS3_ThunkFunc0_Method_part_129) + source->offset, &lookup.code);
    if (lookup.context->disabled == 0) {
        Record* target = lookup.record;
        unsigned int code = lookup.code;
        unsigned int flags = target->flags;
        target->flags = (flags & 0xffffffe3) | 3;
        Value16 result;
        result.code = code;
        target->value = result;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_27

// @f4 0x1423a41c0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_TextFieldType_MakeClassTraits {
namespace Scaleform { namespace GFx { namespace AS3 {

class MemoryHeap
{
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
    virtual void* Alloc(size_t size, const void* info);
};

struct VM
{
    char pad00[0x30];
    MemoryHeap* MHeap;
};

struct ClassInfo;

template <class T>
struct Pickable
{
    T* pV;
    explicit Pickable(T* p) : pV(p) {}
};

}}}

using namespace Scaleform::GFx::AS3;

extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void* Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void* traits, VM& vm, const ClassInfo& ci);
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void Scaleform_GFx_AS3_Class_ctor(void* cls, void* classTraits) throw();
extern const ClassInfo Scaleform_GFx_AS3_fl_text_TextFieldTypeCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_text_TextFieldType_vftable[];
extern const void* const Scaleform_GFx_AS3_Classes_fl_text_TextFieldType_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_text {
class TextFieldType
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    TextFieldType(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_text_TextFieldType_vftable;
    }
    static Pickable<TextFieldType> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_text {
class TextFieldType;
}}

namespace Classes { namespace fl_text {
class TextFieldType
{
public:
    const void* const* vtable;
    char pad08[0x48];
    const char* DYNAMIC;
    const char* INPUT;

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    TextFieldType(ClassTraits::fl_text::TextFieldType& traits)
    {
        Scaleform_GFx_AS3_Class_ctor(this, &traits);
        vtable = Scaleform_GFx_AS3_Classes_fl_text_TextFieldType_vftable;
        DYNAMIC = "dynamic";
        INPUT = "input";
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f01000 (TypeInfo "TextFieldType", package "flash.text"; its factory slot is this function)
Pickable<ClassTraits::fl_text::TextFieldType> ClassTraits::fl_text::TextFieldType::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<TextFieldType> ctr(new (mh) TextFieldType(vm, Scaleform_GFx_AS3_fl_text_TextFieldTypeCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_text::TextFieldType> itr(static_cast<InstanceTraits::fl_text::TextFieldType*>(itrMemory ? Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(itrMemory, vm, Scaleform_GFx_AS3_fl_text_TextFieldTypeCI) : 0));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    Pickable<Classes::fl_text::TextFieldType> cl(new (mh) Classes::fl_text::TextFieldType(*ctr.pV));
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_TextFieldType_MakeClassTraits

// @f4 0x1423a42c0
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_28 {
struct MovieVM
{
    uint8_t runtimeState[0xa8];
    bool hasException;
};

struct NativeCallTarget
{
    void* dispatchTable;
    void* method;
    uint8_t* receiver;
};

union ValuePayload
{
    int32_t integer;
    uintptr_t storage[2];
};

struct MovieValue
{
    uint32_t flags;
    void* traits;
    ValuePayload payload;

};

inline void SetInteger(int32_t integer, MovieValue* result)
{
    ValuePayload value;

    result->flags = (result->flags & ~0x1du) | 2u;
    value.integer = integer;
    result->payload = value;
}

struct NativeCallState
{
    MovieVM* vm;
    MovieValue* result;
    int32_t integer;
};

extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_558)(void* receiver, int32_t* result);
extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_part_113;

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_27(const void* binding, MovieVM* vm, NativeCallTarget* target, MovieValue* result)
{
    NativeCallState state = { vm, result, 0 };
    Scaleform_GFx_AS3_ThunkFunc0_Method_558(target->receiver + Scaleform_GFx_AS3_ThunkFunc0_Method_part_113, &state.integer);
    if (!state.vm->hasException)
        SetInteger(state.integer, state.result);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_28

// @f4 0x1423a4620
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Text_All_25 {

struct ConvertResult
{
    bool ok;
    ConvertResult() {}
};

struct GFxValue
{
    ConvertResult Scaleform_GFx_AS3_Value_Convert2UInt32(uint32_t* out) const;
};

struct HandlerBaseA
{
    virtual ~HandlerBaseA();
};

struct HandlerBaseB
{
    virtual ~HandlerBaseB();
};

struct Handler : public HandlerBaseA, public HandlerBaseB
{
};

typedef void (Handler::*HandlerMethod)(void* data, uint32_t value);

extern HandlerMethod Scaleform_GFx_AS3_ThunkFunc1_Method_371;

struct Owner
{
    uint64_t unk00;
    uint64_t unk08;
    Handler* handler;
};

struct Caller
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
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    bool disabled;
};

struct CallArgs
{
    Caller* caller;
    void* data;
    uint32_t value;
};

void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Text_All_16(void* self, Caller* caller, Owner* owner, void* data, uint32_t argCount, const GFxValue* args)
{
    Handler* handler = owner->handler;
    CallArgs call = { caller, data, 0 };
    if (argCount > 0)
    {
        args->Scaleform_GFx_AS3_Value_Convert2UInt32(&call.value);
    }
    if (!caller->disabled)
    {
        (handler->*Scaleform_GFx_AS3_ThunkFunc1_Method_371)(call.data, call.value);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Text_All_25

// @f4 0x1423a4690
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_29 {
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_part_114;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_559)(long long, unsigned int*);

struct Context {
    unsigned char field_00[0xa8];
    unsigned char disabled;
};

struct Source {
    long long field_00;
    long long field_08;
    long long offset;
};

struct Value16 {
    unsigned int code;
    unsigned int field_04;
    long long field_08;
};

struct Record {
    unsigned int flags;
    unsigned int field_04;
    long long field_08;
    Value16 value;
};

struct Lookup {
    Context* context;
    Record* record;
    unsigned int code;
};

// Looks up a value through the global callback and stores it in the record unless the context is disabled.
void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_28(void* unused, Context* context, Source* source, Record* record)
{
    Lookup lookup;
    lookup.context = context;
    lookup.record = record;
    lookup.code = 0;
    Scaleform_GFx_AS3_ThunkFunc0_Method_559(static_cast<long long>(Scaleform_GFx_AS3_ThunkFunc0_Method_part_114) + source->offset, &lookup.code);
    if (lookup.context->disabled == 0) {
        Record* target = lookup.record;
        unsigned int code = lookup.code;
        unsigned int flags = target->flags;
        target->flags = (flags & 0xffffffe2) | 2;
        Value16 result;
        result.code = code;
        target->value = result;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_29

// @f4 0x1423a48e0
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_30 {
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_part_147;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_606)(void*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_29(void* apA, void* apB, char* apC, void* apD)
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_606(*reinterpret_cast<char**>(apC + 0x10) + Scaleform_GFx_AS3_ThunkFunc0_Method_part_147, apD);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_30

// @f4 0x1423a4900
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_31 {
struct ScaleformVMState
{
    char unk00[0xa8];
    bool exceptionRaised;
};

union ScaleformValueData
{
    double number;
    struct
    {
        void* first;
        void* second;
    };
};

struct ScaleformValue
{
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    ScaleformValueData data;

    void SetNumber(double value)
    {
        ScaleformValueData temp;
        temp.number = value;
        flags = (flags & ~0x1bu) | 4;
        data = temp;
    }
};

class __multiple_inheritance ScaleformNumberSetter;
typedef void (ScaleformNumberSetter::*NumberSetterMethod)(double* value);

extern NumberSetterMethod Scaleform_GFx_AS3_ThunkFunc0_Method_584;
double Scaleform_GFx_NumberUtil_NaN(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = Scaleform_GFx_NumberUtil_NaN(context);
    (object->*Scaleform_GFx_AS3_ThunkFunc0_Method_584)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_31

// @f4 0x1423a4970
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_32 {
// Bound native method: the target object derives from two bases, so the stored member pointer carries a this adjustment.
struct NativeBaseA
{
    virtual ~NativeBaseA();
};

struct NativeBaseB
{
    virtual ~NativeBaseB();
};

struct NativeTarget : NativeBaseA, NativeBaseB
{
};

extern void (NativeTarget::*Scaleform_GFx_AS3_ThunkFunc0_Method_560)(bool& result);

struct CallState
{
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    uint64_t unknown48;
    uint64_t unknown50;
    uint64_t unknown58;
    uint64_t unknown60;
    uint64_t unknown68;
    uint64_t unknown70;
    uint64_t unknown78;
    uint64_t unknown80;
    uint64_t unknown88;
    uint64_t unknown90;
    uint64_t unknown98;
    uint64_t unknownA0;
    bool failed;  // 0xA8
};

struct CallArgs
{
    uint64_t unknown00;
    uint64_t unknown08;
    NativeTarget* target;  // 0x10
};

struct ResultValue
{
    bool flag;
    uint64_t extra;

    explicit ResultValue(bool newFlag) : flag(newFlag) {}
};

struct ResultSlot
{
    uint32_t flags;  // bit 0: holds a value; bits 1-4: value kind
    uint32_t unknown04;
    uint64_t unknown08;
    ResultValue value;  // 0x10
};

// The call keeps its inputs and the returned flag together; the method writes the flag through a reference.
struct CallContext
{
    CallState* state;
    ResultSlot* out;
    bool result;
};

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_30(void* self, CallState* state, CallArgs* args, ResultSlot* out)
{
    CallContext context = { state, out, false };
    (args->target->*Scaleform_GFx_AS3_ThunkFunc0_Method_560)(context.result);
    if (!context.state->failed)
    {
        ResultSlot* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue(flag);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_32

// @f4 0x1423a49e0
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_33 {
struct ScaleformVMState
{
    char unk00[0xa8];
    bool exceptionRaised;
};

union ScaleformValueData
{
    double number;
    struct
    {
        void* first;
        void* second;
    };
};

struct ScaleformValue
{
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    ScaleformValueData data;

    void SetNumber(double value)
    {
        ScaleformValueData temp;
        temp.number = value;
        flags = (flags & ~0x1bu) | 4;
        data = temp;
    }
};

class __multiple_inheritance ScaleformNumberSetter;
typedef void (ScaleformNumberSetter::*NumberSetterMethod)(double* value);

extern NumberSetterMethod Scaleform_GFx_AS3_ThunkFunc0_Method_585;
double Scaleform_GFx_NumberUtil_NaN(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = Scaleform_GFx_NumberUtil_NaN(context);
    (object->*Scaleform_GFx_AS3_ThunkFunc0_Method_585)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_33

// @f4 0x1423a4b90
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Text_All_28 {
struct Entry {
    char pad[0x10];
    char* data;
};

struct Source {
    char pad[0xa8];
    bool locked;
};

struct Unknown;

bool Scaleform_GFx_AS3_Value_Convert2Boolean(Unknown* arg);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_part_72;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_355)(char* destination, char* text, bool flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Text_All_17(void* unused, Source* source, Entry* entry, char* text, unsigned int count, Unknown* arg) {
    char* data = entry->data;
    bool flag = false;
    if (count > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(arg);
    if (!source->locked)
        Scaleform_GFx_AS3_ThunkFunc1_Method_355(data + Scaleform_GFx_AS3_ThunkFunc1_Method_part_72, text, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Text_All_28

// @f4 0x1423a4bf0
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_34 {
struct ScaleformVMState
{
    char unk00[0xa8];
    bool exceptionRaised;
};

union ScaleformValueData
{
    double number;
    struct
    {
        void* first;
        void* second;
    };
};

struct ScaleformValue
{
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    ScaleformValueData data;

    void SetNumber(double value)
    {
        ScaleformValueData temp;
        temp.number = value;
        flags = (flags & ~0x1bu) | 4;
        data = temp;
    }
};

class __multiple_inheritance ScaleformNumberSetter;
typedef void (ScaleformNumberSetter::*NumberSetterMethod)(double* value);

extern NumberSetterMethod Scaleform_GFx_AS3_ThunkFunc0_Method_586;
double Scaleform_GFx_NumberUtil_NaN(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = Scaleform_GFx_NumberUtil_NaN(context);
    (object->*Scaleform_GFx_AS3_ThunkFunc0_Method_586)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_34

// @f4 0x1423a4c60
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_35 {
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_607)(void* target, void* slot);
extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_part_148;

void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_ASString(void* target, void* slot);
void Scaleform_GFx_ASStringNode_ReleaseNode(void* object);

struct RefObject {
    uint8_t pad0[0x18];
    int32_t refCount;

    void Release() {
        if (--refCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(this);
    }
};

struct Attachment {
    uint8_t pad0[0x40];
    RefObject object;
};

struct Node {
    uint8_t pad0[0x208];
    Attachment* attachment;
};

struct SceneObject {
    uint8_t pad0[0x10];
    Node* node;
    uint8_t pad1[0x90];
    bool visible;
};

struct AnimationContext {
    uint8_t pad0[0x10];
    char* anchor;
};

struct Frame {
    SceneObject* object;
    void* target;
    RefObject* ref;
};

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_31(void* owner, SceneObject* object, AnimationContext* context, void* target) {
    char* anchor = context->anchor;
    Frame frame;
    frame.object = object;
    frame.target = target;
    frame.ref = &frame.object->node->attachment->object;
    ++frame.ref->refCount;
    Scaleform_GFx_AS3_ThunkFunc0_Method_607(anchor + Scaleform_GFx_AS3_ThunkFunc0_Method_part_148, &frame.ref);
    if (!frame.object->visible)
        Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_ASString(frame.target, &frame.ref);
    frame.ref->Release();
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_35

// @f4 0x1423a4cd0
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Text_All_29 {
struct Object {
    char pad[0xa8];
    uint8_t disabled;
};

struct Source {
    char pad[0x10];
    int64_t base;
};

struct Request {
    Object* object;
    void* target;
    double amount;
};

double Scaleform_GFx_NumberUtil_NaN(void* first, Object* object, Source* source);
void Scaleform_GFx_AS3_Value_Convert2Number(void* context, uint32_t* count, double* amount);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_part_83;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_372)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Text_All_18(void* first, Object* object, Source* source, void* target, uint32_t count, void* context)
{
    int64_t base = source->base;
    Request request;

    request.amount = Scaleform_GFx_NumberUtil_NaN(first, object, source);
    request.object = object;
    request.target = target;
    if (count > 0) {
        Scaleform_GFx_AS3_Value_Convert2Number(context, &count, &request.amount);
    }
    if (object->disabled == 0) {
        Scaleform_GFx_AS3_ThunkFunc1_Method_372(Scaleform_GFx_AS3_ThunkFunc1_Method_part_83 + base, request.target, request.amount);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Text_All_29

// @f4 0x1423a4e60
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_36 {
struct RefObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;  // 20
};

struct Holder
{
    uint64_t unk00;
    uint64_t unk08;
    char* unk10;
};

struct Context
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
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    bool unkA8;
};

typedef void (*LookupFn)(char* base, RefObject** out);

extern LookupFn Scaleform_GFx_AS3_ThunkFunc0_Method_562;
extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_part_115;

void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(void* target, RefObject* obj);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
    }
}

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_32(void* unused, Context* ctx, Holder* holder, void* target)
{
    struct Locals
    {
        Context* ctx;
        void* target;
        RefObject* obj;
    } l;
    l.ctx = ctx;
    l.target = target;
    l.obj = nullptr;
    Scaleform_GFx_AS3_ThunkFunc0_Method_562(holder->unk10 + Scaleform_GFx_AS3_ThunkFunc0_Method_part_115, &l.obj);
    if (!l.ctx->unkA8) {
        void* t = l.target;
        RefObject* arg = l.obj;
        if (arg) {
            arg->refCount++;
            arg->refCount &= 0x8FBFFFFF;
        }
        Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(t, arg);
        ReleaseRef(arg);
    }
    ReleaseRef(l.obj);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_36

// @f4 0x1423a4f10
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_37 {
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_587)(void* target, void* slot);
extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_part_130;

void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_ASString(void* target, void* slot);
void Scaleform_GFx_ASStringNode_ReleaseNode(void* object);

struct RefObject {
    uint8_t pad0[0x18];
    int32_t refCount;

    void Release() {
        if (--refCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(this);
    }
};

struct Attachment {
    uint8_t pad0[0x40];
    RefObject object;
};

struct Node {
    uint8_t pad0[0x208];
    Attachment* attachment;
};

struct SceneObject {
    uint8_t pad0[0x10];
    Node* node;
    uint8_t pad1[0x90];
    bool visible;
};

struct AnimationContext {
    uint8_t pad0[0x10];
    char* anchor;
};

struct Frame {
    SceneObject* object;
    void* target;
    RefObject* ref;
};

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_33(void* owner, SceneObject* object, AnimationContext* context, void* target) {
    char* anchor = context->anchor;
    Frame frame;
    frame.object = object;
    frame.target = target;
    frame.ref = &frame.object->node->attachment->object;
    ++frame.ref->refCount;
    Scaleform_GFx_AS3_ThunkFunc0_Method_587(anchor + Scaleform_GFx_AS3_ThunkFunc0_Method_part_130, &frame.ref);
    if (!frame.object->visible)
        Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_ASString(frame.target, &frame.ref);
    frame.ref->Release();
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_37

// @f4 0x1423a5130
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_38 {
// Bound native method: the target object derives from two bases, so the stored member pointer carries a this adjustment.
struct NativeBaseA
{
    virtual ~NativeBaseA();
};

struct NativeBaseB
{
    virtual ~NativeBaseB();
};

struct NativeTarget : NativeBaseA, NativeBaseB
{
};

extern void (NativeTarget::*Scaleform_GFx_AS3_ThunkFunc0_Method_563)(bool& result);

struct CallState
{
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    uint64_t unknown48;
    uint64_t unknown50;
    uint64_t unknown58;
    uint64_t unknown60;
    uint64_t unknown68;
    uint64_t unknown70;
    uint64_t unknown78;
    uint64_t unknown80;
    uint64_t unknown88;
    uint64_t unknown90;
    uint64_t unknown98;
    uint64_t unknownA0;
    bool failed;  // 0xA8
};

struct CallArgs
{
    uint64_t unknown00;
    uint64_t unknown08;
    NativeTarget* target;  // 0x10
};

struct ResultValue
{
    bool flag;
    uint64_t extra;

    explicit ResultValue(bool newFlag) : flag(newFlag) {}
};

struct ResultSlot
{
    uint32_t flags;  // bit 0: holds a value; bits 1-4: value kind
    uint32_t unknown04;
    uint64_t unknown08;
    ResultValue value;  // 0x10
};

// The call keeps its inputs and the returned flag together; the method writes the flag through a reference.
struct CallContext
{
    CallState* state;
    ResultSlot* out;
    bool result;
};

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_34(void* self, CallState* state, CallArgs* args, ResultSlot* out)
{
    CallContext context = { state, out, false };
    (args->target->*Scaleform_GFx_AS3_ThunkFunc0_Method_563)(context.result);
    if (!context.state->failed)
    {
        ResultSlot* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue(flag);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_38

// @f4 0x1423a51a0
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_39 {
// Bound native method: the target object derives from two bases, so the stored member pointer carries a this adjustment.
struct NativeBaseA
{
    virtual ~NativeBaseA();
};

struct NativeBaseB
{
    virtual ~NativeBaseB();
};

struct NativeTarget : NativeBaseA, NativeBaseB
{
};

extern void (NativeTarget::*Scaleform_GFx_AS3_ThunkFunc0_Method_588)(bool& result);

struct CallState
{
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    uint64_t unknown48;
    uint64_t unknown50;
    uint64_t unknown58;
    uint64_t unknown60;
    uint64_t unknown68;
    uint64_t unknown70;
    uint64_t unknown78;
    uint64_t unknown80;
    uint64_t unknown88;
    uint64_t unknown90;
    uint64_t unknown98;
    uint64_t unknownA0;
    bool failed;  // 0xA8
};

struct CallArgs
{
    uint64_t unknown00;
    uint64_t unknown08;
    NativeTarget* target;  // 0x10
};

struct ResultValue
{
    bool flag;
    uint64_t extra;

    explicit ResultValue(bool newFlag) : flag(newFlag) {}
};

struct ResultSlot
{
    uint32_t flags;  // bit 0: holds a value; bits 1-4: value kind
    uint32_t unknown04;
    uint64_t unknown08;
    ResultValue value;  // 0x10
};

// The call keeps its inputs and the returned flag together; the method writes the flag through a reference.
struct CallContext
{
    CallState* state;
    ResultSlot* out;
    bool result;
};

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_35(void* self, CallState* state, CallArgs* args, ResultSlot* out)
{
    CallContext context = { state, out, false };
    (args->target->*Scaleform_GFx_AS3_ThunkFunc0_Method_588)(context.result);
    if (!context.state->failed)
    {
        ResultSlot* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue(flag);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_39

// @f4 0x1423a5210
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Text_All_33 {
struct Entry {
    char pad[0x10];
    char* data;
};

struct Source {
    char pad[0xa8];
    bool locked;
};

struct Unknown;

bool Scaleform_GFx_AS3_Value_Convert2Boolean(Unknown* arg);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_part_74;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_357)(char* destination, char* text, bool flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Text_All_22(void* unused, Source* source, Entry* entry, char* text, unsigned int count, Unknown* arg) {
    char* data = entry->data;
    bool flag = false;
    if (count > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(arg);
    if (!source->locked)
        Scaleform_GFx_AS3_ThunkFunc1_Method_357(data + Scaleform_GFx_AS3_ThunkFunc1_Method_part_74, text, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Text_All_33

// @f4 0x1423a5270
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Text_All_34 {
struct CheckResult { bool ok; };
struct RefCount { uint8_t pad00[0x20]; uint32_t refCount; };
struct Value { uint32_t flags; uint32_t pad04; void* bonus; uint64_t val0; uint64_t val1; };
struct VM_1423a5270 { uint8_t pad00[0xa8]; bool exception; };
struct BaseA { void* a; };
struct BaseB { void* b; };
struct Obj : BaseA, BaseB {};

extern "C" bool Scaleform_GFx_AS3_Value_Convert2Boolean(const Value* self);
extern "C" void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(Value* dst, RefCount* obj);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefCount* obj);

struct SPtr {
    RefCount* pObject;
    SPtr() : pObject(nullptr) {}
    void Release() {
        RefCount* p = pObject;
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1u)) {
            uint32_t rc = p->refCount;
            if (rc & 0x3fffffu) {
                p->refCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
            }
        }
    }
};

typedef void (Obj::*Method)(SPtr&, bool);
extern "C" Method Scaleform_GFx_AS3_ThunkFunc1_Method_344;

struct CallState {
    VM_1423a5270& vm;
    Value& result;
    SPtr resVal;
    bool a1;
    CallState(VM_1423a5270& v, Value& r) : vm(v), result(r), resVal(), a1(false) {}
};

// Dispatches a 1-argument Scaleform AS3 method returning a smart pointer.
// src: PC_PDB_2019 0x1423a5270
void Func(
    const void* ti,
    VM_1423a5270& vm,
    const Value& selfVal,
    Value& result,
    uint32_t argc,
    const Value* argv)
{
    (void)ti;
    Obj* obj = reinterpret_cast<Obj*>(selfVal.val0);
    CallState st(vm, result);
    if (argc > 0) {
        st.a1 = Scaleform_GFx_AS3_Value_Convert2Boolean(&argv[0]);
    }
    if (!vm.exception) {
        (obj->*Scaleform_GFx_AS3_ThunkFunc1_Method_344)(st.resVal, st.a1);
    }
    if (!st.vm.exception) {
        Value* r = &st.result;
        RefCount* p = st.resVal.pObject;
        if (p) {
            p->refCount++;
            p->refCount &= 0x8fbfffffu;
        }
        Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(r, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1u)) {
            uint32_t rc = p->refCount;
            if (rc & 0x3fffffu) {
                p->refCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
            }
        }
    }
    st.resVal.Release();
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Text_All_34

// @f4 0x1423a5360
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_TextSnapshot_MakeClassTraits {
namespace Scaleform { namespace GFx { namespace AS3 {

class MemoryHeap
{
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
    virtual void* Alloc(size_t size, const void* info);
};

struct VM
{
    char pad00[0x30];
    MemoryHeap* MHeap;
};

struct ClassInfo;

template <class T>
struct Pickable
{
    T* pV;
    explicit Pickable(T* p) : pV(p) {}
};

}}}

using namespace Scaleform::GFx::AS3;

extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void Scaleform_GFx_AS3_Class_ctor(void* cls, void* classTraits);
extern const ClassInfo Scaleform_GFx_AS3_fl_text_TextSnapshotCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_text_TextSnapshot_vftable[];
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_text_TextSnapshot_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_text {
class TextSnapshot
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    TextSnapshot(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_text_TextSnapshot_vftable;
    }
    static Pickable<TextSnapshot> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_text {
class TextSnapshot
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    TextSnapshot(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_InstanceTraits_fl_text_TextSnapshot_vftable;
    }
};
}}

namespace Classes { namespace fl_text {
class TextSnapshot;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f00fa0 (TypeInfo "TextSnapshot", package "flash.text"; its factory slot is this function)
Pickable<ClassTraits::fl_text::TextSnapshot> ClassTraits::fl_text::TextSnapshot::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<TextSnapshot> ctr(new (mh) TextSnapshot(vm, Scaleform_GFx_AS3_fl_text_TextSnapshotCI));
    Pickable<InstanceTraits::fl_text::TextSnapshot> itr(new (mh) InstanceTraits::fl_text::TextSnapshot(vm, Scaleform_GFx_AS3_fl_text_TextSnapshotCI));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        Scaleform_GFx_AS3_Class_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_TextSnapshot_MakeClassTraits

// @f4 0x1423a5440
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Text_All_35 {
struct Entry {
    char pad[0x10];
    char* data;
};

struct Source {
    char pad[0xa8];
    bool locked;
};

struct Unknown;

bool Scaleform_GFx_AS3_Value_Convert2Boolean(Unknown* arg);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_part_85;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_374)(char* destination, char* text, bool flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Text_All_23(void* unused, Source* source, Entry* entry, char* text, unsigned int count, Unknown* arg) {
    char* data = entry->data;
    bool flag = false;
    if (count > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(arg);
    if (!source->locked)
        Scaleform_GFx_AS3_ThunkFunc1_Method_374(data + Scaleform_GFx_AS3_ThunkFunc1_Method_part_85, text, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Text_All_35

// @f4 0x1423a54a0
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_40 {
// Bound native method: the target object derives from two bases, so the stored member pointer carries a this adjustment.
struct NativeBaseA
{
    virtual ~NativeBaseA();
};

struct NativeBaseB
{
    virtual ~NativeBaseB();
};

struct NativeTarget : NativeBaseA, NativeBaseB
{
};

extern void (NativeTarget::*Scaleform_GFx_AS3_ThunkFunc0_Method_564)(bool& result);

struct CallState
{
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    uint64_t unknown48;
    uint64_t unknown50;
    uint64_t unknown58;
    uint64_t unknown60;
    uint64_t unknown68;
    uint64_t unknown70;
    uint64_t unknown78;
    uint64_t unknown80;
    uint64_t unknown88;
    uint64_t unknown90;
    uint64_t unknown98;
    uint64_t unknownA0;
    bool failed;  // 0xA8
};

struct CallArgs
{
    uint64_t unknown00;
    uint64_t unknown08;
    NativeTarget* target;  // 0x10
};

struct ResultValue
{
    bool flag;
    uint64_t extra;

    explicit ResultValue(bool newFlag) : flag(newFlag) {}
};

struct ResultSlot
{
    uint32_t flags;  // bit 0: holds a value; bits 1-4: value kind
    uint32_t unknown04;
    uint64_t unknown08;
    ResultValue value;  // 0x10
};

// The call keeps its inputs and the returned flag together; the method writes the flag through a reference.
struct CallContext
{
    CallState* state;
    ResultSlot* out;
    bool result;
};

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_36(void* self, CallState* state, CallArgs* args, ResultSlot* out)
{
    CallContext context = { state, out, false };
    (args->target->*Scaleform_GFx_AS3_ThunkFunc0_Method_564)(context.result);
    if (!context.state->failed)
    {
        ResultSlot* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue(flag);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_40

// @f4 0x1423a55c0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_StyleSheet_MakeClassTraits {
namespace Scaleform { namespace GFx { namespace AS3 {

class MemoryHeap
{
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
    virtual void* Alloc(size_t size, const void* info);
};

struct VM
{
    char pad00[0x30];
    MemoryHeap* MHeap;
};

struct ClassInfo;

template <class T>
struct Pickable
{
    T* pV;
    explicit Pickable(T* p) : pV(p) {}
};

}}}

using namespace Scaleform::GFx::AS3;

extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void Scaleform_GFx_AS3_Class_ctor(void* cls, void* classTraits);
extern const ClassInfo Scaleform_GFx_AS3_fl_text_StyleSheetCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_text_StyleSheet_vftable[];
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_text_StyleSheet_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_text {
class StyleSheet
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    StyleSheet(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_text_StyleSheet_vftable;
    }
    static Pickable<StyleSheet> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_text {
class StyleSheet
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    StyleSheet(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_InstanceTraits_fl_text_StyleSheet_vftable;
    }
};
}}

namespace Classes { namespace fl_text {
class StyleSheet;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f01090 (TypeInfo "StyleSheet", package "flash.text"; its factory slot is this function)
Pickable<ClassTraits::fl_text::StyleSheet> ClassTraits::fl_text::StyleSheet::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<StyleSheet> ctr(new (mh) StyleSheet(vm, Scaleform_GFx_AS3_fl_text_StyleSheetCI));
    Pickable<InstanceTraits::fl_text::StyleSheet> itr(new (mh) InstanceTraits::fl_text::StyleSheet(vm, Scaleform_GFx_AS3_fl_text_StyleSheetCI));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        Scaleform_GFx_AS3_Class_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_StyleSheet_MakeClassTraits

// @f4 0x1423a56a0
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_41 {
struct MovieVM
{
    uint8_t runtimeState[0xa8];
    bool hasException;
};

struct NativeCallTarget
{
    void* dispatchTable;
    void* method;
    uint8_t* receiver;
};

union ValuePayload
{
    bool boolean;
    uintptr_t storage[2];
};

struct MovieValue
{
    uint32_t flags;
    void* traits;
    ValuePayload payload;

};

inline void SetBoolean(bool boolean, MovieValue* result)
{
    ValuePayload value;

    result->flags = (result->flags & ~0x1eu) | 1u;
    value.boolean = boolean;
    result->payload = value;
}

struct NativeCallState
{
    MovieVM* vm;
    MovieValue* result;
    bool boolean;
};

extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_589)(void* receiver, bool* result);
extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_part_131;

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_37(const void* binding, MovieVM* vm, NativeCallTarget* target, MovieValue* result)
{
    NativeCallState state = { vm, result, 0 };
    Scaleform_GFx_AS3_ThunkFunc0_Method_589(target->receiver + Scaleform_GFx_AS3_ThunkFunc0_Method_part_131, &state.boolean);
    if (!state.vm->hasException)
        SetBoolean(state.boolean, state.result);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_41

// @f4 0x1423a5710
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_Font_MakeClassTraits {
struct SubObject {
    void* vtable;
};

struct ObjectAllocator {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual SubObject* Allocate(uint32_t size, uint32_t alignment);
};

struct ConstructionParams {
    uint8_t unknown_00[0x30];
    ObjectAllocator* allocator;
};

// Owning pointer to the object this function builds; returned by value.
struct ObjectHolder {
    explicit ObjectHolder(SubObject* object) : primary(object) {}

    SubObject* primary;
};

extern char Scaleform_GFx_AS3_fl_text_FontCI;
extern char Scaleform_GFx_AS3_ClassTraits_fl_text_Font_vftable;
extern char Scaleform_GFx_AS3_InstanceTraits_fl_text_Font_vftable;
extern char Scaleform_GFx_AS3_Classes_fl_text_Font_vftable;

void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(SubObject* object, ConstructionParams* params, void* baseTable);
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(SubObject* object, ConstructionParams* params, void* baseTable);
void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(SubObject* primary, SubObject* secondary);
void Scaleform_GFx_AS3_Class_ctor(SubObject* object, SubObject* primary);

// Builds the primary object and attaches two helper objects to it, all from the caller's allocator.
ObjectHolder Scaleform_GFx_AS3_ClassTraits_fl_text_Font_MakeClassTraits(ConstructionParams* params)
{
    ObjectAllocator* allocator = params->allocator;

    SubObject* primary = allocator->Allocate(0xd0, 0);
    if (primary) {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(primary, params, &Scaleform_GFx_AS3_fl_text_FontCI);
        primary->vtable = &Scaleform_GFx_AS3_ClassTraits_fl_text_Font_vftable;
    }
    else
        primary = 0;
    ObjectHolder holder(primary);

    SubObject* secondary = allocator->Allocate(0xf0, 0);
    if (secondary) {
        Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(secondary, params, &Scaleform_GFx_AS3_fl_text_FontCI);
        secondary->vtable = &Scaleform_GFx_AS3_InstanceTraits_fl_text_Font_vftable;
    }
    else
        secondary = 0;
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(holder.primary, secondary);

    SubObject* detail = allocator->Allocate(0x50, 0);
    if (detail) {
        Scaleform_GFx_AS3_Class_ctor(detail, holder.primary);
        detail->vtable = &Scaleform_GFx_AS3_Classes_fl_text_Font_vftable;
    }
    return holder;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_Font_MakeClassTraits

// @f4 0x1423a5800
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Text_All_37 {
struct Entry {
    char pad[0x10];
    char* data;
};

struct Source {
    char pad[0xa8];
    bool locked;
};

struct Unknown;

bool Scaleform_GFx_AS3_Value_Convert2Boolean(Unknown* arg);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_part_75;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_358)(char* destination, char* text, bool flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Text_All_25(void* unused, Source* source, Entry* entry, char* text, unsigned int count, Unknown* arg) {
    char* data = entry->data;
    bool flag = false;
    if (count > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(arg);
    if (!source->locked)
        Scaleform_GFx_AS3_ThunkFunc1_Method_358(data + Scaleform_GFx_AS3_ThunkFunc1_Method_part_75, text, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Text_All_37

// @f4 0x1423a5860
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_42 {
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_590)(void* target, void* slot);
extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_part_132;

void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_ASString(void* target, void* slot);
void Scaleform_GFx_ASStringNode_ReleaseNode(void* object);

struct RefObject {
    uint8_t pad0[0x18];
    int32_t refCount;

    void Release() {
        if (--refCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(this);
    }
};

struct Attachment {
    uint8_t pad0[0x40];
    RefObject object;
};

struct Node {
    uint8_t pad0[0x208];
    Attachment* attachment;
};

struct SceneObject {
    uint8_t pad0[0x10];
    Node* node;
    uint8_t pad1[0x90];
    bool visible;
};

struct AnimationContext {
    uint8_t pad0[0x10];
    char* anchor;
};

struct Frame {
    SceneObject* object;
    void* target;
    RefObject* ref;
};

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_38(void* owner, SceneObject* object, AnimationContext* context, void* target) {
    char* anchor = context->anchor;
    Frame frame;
    frame.object = object;
    frame.target = target;
    frame.ref = &frame.object->node->attachment->object;
    ++frame.ref->refCount;
    Scaleform_GFx_AS3_ThunkFunc0_Method_590(anchor + Scaleform_GFx_AS3_ThunkFunc0_Method_part_132, &frame.ref);
    if (!frame.object->visible)
        Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_ASString(frame.target, &frame.ref);
    frame.ref->Release();
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_42

// @f4 0x1423a58d0
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Text_All_38 {
struct Entry {
    char pad[0x10];
    char* data;
};

struct Source {
    char pad[0xa8];
    bool locked;
};

struct Unknown;

bool Scaleform_GFx_AS3_Value_Convert2Boolean(Unknown* arg);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_part_86;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_375)(char* destination, char* text, bool flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Text_All_26(void* unused, Source* source, Entry* entry, char* text, unsigned int count, Unknown* arg) {
    char* data = entry->data;
    bool flag = false;
    if (count > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(arg);
    if (!source->locked)
        Scaleform_GFx_AS3_ThunkFunc1_Method_375(data + Scaleform_GFx_AS3_ThunkFunc1_Method_part_86, text, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Text_All_38

// @f4 0x1423a5930
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_43 {
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_565)(void* target, void* slot);
extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_part_116;

void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_ASString(void* target, void* slot);
void Scaleform_GFx_ASStringNode_ReleaseNode(void* object);

struct RefObject {
    uint8_t pad0[0x18];
    int32_t refCount;

    void Release() {
        if (--refCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(this);
    }
};

struct Attachment {
    uint8_t pad0[0x40];
    RefObject object;
};

struct Node {
    uint8_t pad0[0x208];
    Attachment* attachment;
};

struct SceneObject {
    uint8_t pad0[0x10];
    Node* node;
    uint8_t pad1[0x90];
    bool visible;
};

struct AnimationContext {
    uint8_t pad0[0x10];
    char* anchor;
};

struct Frame {
    SceneObject* object;
    void* target;
    RefObject* ref;
};

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_39(void* owner, SceneObject* object, AnimationContext* context, void* target) {
    char* anchor = context->anchor;
    Frame frame;
    frame.object = object;
    frame.target = target;
    frame.ref = &frame.object->node->attachment->object;
    ++frame.ref->refCount;
    Scaleform_GFx_AS3_ThunkFunc0_Method_565(anchor + Scaleform_GFx_AS3_ThunkFunc0_Method_part_116, &frame.ref);
    if (!frame.object->visible)
        Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_ASString(frame.target, &frame.ref);
    frame.ref->Release();
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_43

// @f4 0x1423a5ba0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_FontStyle_MakeClassTraits {
namespace Scaleform { namespace GFx { namespace AS3 {

class MemoryHeap
{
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
    virtual void* Alloc(size_t size, const void* info);
};

struct VM
{
    char pad00[0x30];
    MemoryHeap* MHeap;
};

struct ClassInfo;

template <class T>
struct Pickable
{
    T* pV;
    explicit Pickable(T* p) : pV(p) {}
};

}}}

using namespace Scaleform::GFx::AS3;

extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void* Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void* traits, VM& vm, const ClassInfo& ci);
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void Scaleform_GFx_AS3_Class_ctor(void* cls, void* classTraits) throw();
extern const ClassInfo Scaleform_GFx_AS3_fl_text_FontStyleCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_text_FontStyle_vftable[];
extern const void* const Scaleform_GFx_AS3_Classes_fl_text_FontStyle_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_text {
class FontStyle
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    FontStyle(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_text_FontStyle_vftable;
    }
    static Pickable<FontStyle> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_text {
class FontStyle;
}}

namespace Classes { namespace fl_text {
class FontStyle
{
public:
    const void* const* vtable;
    char pad08[0x48];
    const char* BOLD;
    const char* BOLD_ITALIC;
    const char* ITALIC;
    const char* REGULAR;

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    FontStyle(ClassTraits::fl_text::FontStyle& traits)
    {
        Scaleform_GFx_AS3_Class_ctor(this, &traits);
        vtable = Scaleform_GFx_AS3_Classes_fl_text_FontStyle_vftable;
        BOLD = "bold";
        BOLD_ITALIC = "boldItalic";
        ITALIC = "italic";
        REGULAR = "regular";
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f015b0 (TypeInfo "FontStyle", package "flash.text"; its factory slot is this function)
Pickable<ClassTraits::fl_text::FontStyle> ClassTraits::fl_text::FontStyle::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<FontStyle> ctr(new (mh) FontStyle(vm, Scaleform_GFx_AS3_fl_text_FontStyleCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_text::FontStyle> itr(static_cast<InstanceTraits::fl_text::FontStyle*>(itrMemory ? Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(itrMemory, vm, Scaleform_GFx_AS3_fl_text_FontStyleCI) : 0));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    Pickable<Classes::fl_text::FontStyle> cl(new (mh) Classes::fl_text::FontStyle(*ctr.pV));
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_FontStyle_MakeClassTraits

// @f4 0x1423a5db0
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_44 {
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_part_133;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_591)(void*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_40(void* apA, void* apB, char* apC, void* apD)
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_591(*reinterpret_cast<char**>(apC + 0x10) + Scaleform_GFx_AS3_ThunkFunc0_Method_part_133, apD);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_44

// @f4 0x1423a5dd0
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Text_All_42 {
// Scaleform GFx AS3 value thunk for TextField slot 68: unboxes one long
// argument, calls the engine method that returns an SPtr<Rectangle> and
// stores the returned reference into the destination value.

// ActionScript value: type flags followed by a 16-byte payload. // src: PDB 1.10.155
struct AS3Value
{
    char pad00[0x10];
    void* pObject; // +0x10
    char pad18[0x08];
};

// The virtual machine sets HandleException while a script exception is pending. // src: PDB 1.10.155
struct AS3VM
{
    char pad00[0xa8];
    unsigned char HandleException; // +0xa8
};

// Garbage-collected object: the low 22 bits of RefCount are the reference count. // src: PDB 1.10.155
struct AS3GCObject
{
    char pad00[0x20];
    volatile unsigned int RefCount; // +0x20
};

// Storage the method thunk writes its result into. // src: PDB 1.10.155
struct UnboxArgV0
{
    AS3VM* Vm;        // +0x00
    AS3Value* Result; // +0x08
    AS3GCObject* r;   // +0x10
};

struct UnboxArgV1 : UnboxArgV0
{
    long a0; // +0x18
};

extern "C" {
extern void Scaleform_GFx_AS3_Value_Convert2Int32(const AS3Value* value, int* checkResult, long* out); // src: PDB 1.10.155 Value::Convert2Int32
extern void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(AS3Value* result, AS3GCObject* object);              // src: PDB 1.10.155 Value::AssignUnsafe
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(AS3GCObject* object);                                // src: PDB 1.10.155 RefCountBaseGC<328>::ReleaseInternal

extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_377)(void* instance, AS3GCObject** outObject, long arg0); // method thunk entry
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_part_88;                                                        // this-adjust delta for the method thunk
}

// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField,68,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle>,long>::Func
// src: PC_PDB_2019 0x1423a5dd0
void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Text_All_30(const void* formal, AS3VM* vm, const AS3Value* obj, AS3Value* result,
                   unsigned int argc, const AS3Value* argv)
{
    void* instancePtr = obj->pObject;
    AS3GCObject* pObject = nullptr;

    UnboxArgV1 args;
    args.Vm = vm;
    args.Result = result;
    args.r = nullptr;
    long a0 = 0;
    args.a0 = 0;

    if (argc > 0)
    {
        int checkResult;
        Scaleform_GFx_AS3_Value_Convert2Int32(argv, &checkResult, &args.a0);
        a0 = (unsigned int)args.a0;
        pObject = args.r;
    }

    if (!vm->HandleException)
    {
        Scaleform_GFx_AS3_ThunkFunc1_Method_377((char*)instancePtr + Scaleform_GFx_AS3_ThunkFunc1_Method_part_88, &args.r, a0);
        pObject = args.r;
    }

    if (!args.Vm->HandleException)
    {
        AS3Value* out = args.Result;
        if (pObject != nullptr)
        {
            ++pObject->RefCount;
            pObject->RefCount &= 0x8FBFFFFF;
        }
        Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(out, pObject);
        if (pObject != nullptr && ((uintptr_t)pObject & 1) == 0)
        {
            unsigned int refCount = pObject->RefCount;
            if ((refCount & 0x3FFFFF) != 0)
            {
                pObject->RefCount = refCount - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(pObject);
            }
        }
        pObject = args.r;
    }

    if (pObject != nullptr && ((uintptr_t)args.r & 1) == 0)
    {
        unsigned int refCount = pObject->RefCount;
        if ((refCount & 0x3FFFFF) != 0)
        {
            pObject->RefCount = refCount - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(pObject);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Text_All_42

// @f4 0x1423a5ed0
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_45 {
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_566)(void* target, void* slot);
extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_part_117;

void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_ASString(void* target, void* slot);
void Scaleform_GFx_ASStringNode_ReleaseNode(void* object);

struct RefObject {
    uint8_t pad0[0x18];
    int32_t refCount;

    void Release() {
        if (--refCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(this);
    }
};

struct Attachment {
    uint8_t pad0[0x40];
    RefObject object;
};

struct Node {
    uint8_t pad0[0x208];
    Attachment* attachment;
};

struct SceneObject {
    uint8_t pad0[0x10];
    Node* node;
    uint8_t pad1[0x90];
    bool visible;
};

struct AnimationContext {
    uint8_t pad0[0x10];
    char* anchor;
};

struct Frame {
    SceneObject* object;
    void* target;
    RefObject* ref;
};

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_41(void* owner, SceneObject* object, AnimationContext* context, void* target) {
    char* anchor = context->anchor;
    Frame frame;
    frame.object = object;
    frame.target = target;
    frame.ref = &frame.object->node->attachment->object;
    ++frame.ref->refCount;
    Scaleform_GFx_AS3_ThunkFunc0_Method_566(anchor + Scaleform_GFx_AS3_ThunkFunc0_Method_part_117, &frame.ref);
    if (!frame.object->visible)
        Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_ASString(frame.target, &frame.ref);
    frame.ref->Release();
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_45

// @f4 0x1423a62b0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_TextColorType_MakeClassTraits {
namespace Scaleform { namespace GFx { namespace AS3 {

class MemoryHeap
{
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
    virtual void* Alloc(size_t size, const void* info);
};

struct VM
{
    char pad00[0x30];
    MemoryHeap* MHeap;
};

struct ClassInfo;

template <class T>
struct Pickable
{
    T* pV;
    explicit Pickable(T* p) : pV(p) {}
};

}}}

using namespace Scaleform::GFx::AS3;

extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void* Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void* traits, VM& vm, const ClassInfo& ci);
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void Scaleform_GFx_AS3_Class_ctor(void* cls, void* classTraits) throw();
extern const ClassInfo Scaleform_GFx_AS3_fl_text_TextColorTypeCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_text_TextColorType_vftable[];
extern const void* const Scaleform_GFx_AS3_Classes_fl_text_TextColorType_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_text {
class TextColorType
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    TextColorType(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_text_TextColorType_vftable;
    }
    static Pickable<TextColorType> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_text {
class TextColorType;
}}

namespace Classes { namespace fl_text {
class TextColorType
{
public:
    const void* const* vtable;
    char pad08[0x48];
    const char* DARK;
    const char* LIGHT;

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    TextColorType(ClassTraits::fl_text::TextColorType& traits)
    {
        Scaleform_GFx_AS3_Class_ctor(this, &traits);
        vtable = Scaleform_GFx_AS3_Classes_fl_text_TextColorType_vftable;
        DARK = "dark";
        LIGHT = "light";
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f01670 (TypeInfo "TextColorType", package "flash.text"; its factory slot is this function)
Pickable<ClassTraits::fl_text::TextColorType> ClassTraits::fl_text::TextColorType::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<TextColorType> ctr(new (mh) TextColorType(vm, Scaleform_GFx_AS3_fl_text_TextColorTypeCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_text::TextColorType> itr(static_cast<InstanceTraits::fl_text::TextColorType*>(itrMemory ? Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(itrMemory, vm, Scaleform_GFx_AS3_fl_text_TextColorTypeCI) : 0));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    Pickable<Classes::fl_text::TextColorType> cl(new (mh) Classes::fl_text::TextColorType(*ctr.pV));
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_TextColorType_MakeClassTraits

// @f4 0x1423a63b0
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_46 {
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_part_134;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_592)(void*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_42(void* apA, void* apB, char* apC, void* apD)
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_592(*reinterpret_cast<char**>(apC + 0x10) + Scaleform_GFx_AS3_ThunkFunc0_Method_part_134, apD);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_46

// @f4 0x1423a6490
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_47 {
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_part_118;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_567)(long long, unsigned int*);

struct Context {
    unsigned char field_00[0xa8];
    unsigned char disabled;
};

struct Source {
    long long field_00;
    long long field_08;
    long long offset;
};

struct Value16 {
    unsigned int code;
    unsigned int field_04;
    long long field_08;
};

struct Record {
    unsigned int flags;
    unsigned int field_04;
    long long field_08;
    Value16 value;
};

struct Lookup {
    Context* context;
    Record* record;
    unsigned int code;
};

// Looks up a value through the global callback and stores it in the record unless the context is disabled.
void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_43(void* unused, Context* context, Source* source, Record* record)
{
    Lookup lookup;
    lookup.context = context;
    lookup.record = record;
    lookup.code = 0;
    Scaleform_GFx_AS3_ThunkFunc0_Method_567(static_cast<long long>(Scaleform_GFx_AS3_ThunkFunc0_Method_part_118) + source->offset, &lookup.code);
    if (lookup.context->disabled == 0) {
        Record* target = lookup.record;
        unsigned int code = lookup.code;
        unsigned int flags = target->flags;
        target->flags = (flags & 0xffffffe2) | 2;
        Value16 result;
        result.code = code;
        target->value = result;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_47

// @f4 0x1423a6640
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_48 {
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_part_149;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_608)(long long, unsigned int*);

struct Context {
    unsigned char field_00[0xa8];
    unsigned char disabled;
};

struct Source {
    long long field_00;
    long long field_08;
    long long offset;
};

struct Value16 {
    unsigned int code;
    unsigned int field_04;
    long long field_08;
};

struct Record {
    unsigned int flags;
    unsigned int field_04;
    long long field_08;
    Value16 value;
};

struct Lookup {
    Context* context;
    Record* record;
    unsigned int code;
};

// Looks up a value through the global callback and stores it in the record unless the context is disabled.
void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_44(void* unused, Context* context, Source* source, Record* record)
{
    Lookup lookup;
    lookup.context = context;
    lookup.record = record;
    lookup.code = 0;
    Scaleform_GFx_AS3_ThunkFunc0_Method_608(static_cast<long long>(Scaleform_GFx_AS3_ThunkFunc0_Method_part_149) + source->offset, &lookup.code);
    if (lookup.context->disabled == 0) {
        Record* target = lookup.record;
        unsigned int code = lookup.code;
        unsigned int flags = target->flags;
        target->flags = (flags & 0xffffffe2) | 2;
        Value16 result;
        result.code = code;
        target->value = result;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_48

// @f4 0x1423a66b0
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_49 {
struct SrcInfo { char pad[0x10]; long long base; };
struct Owner { char pad[0xa8]; bool locked; };
struct Packed { int lo; int hi; long long extra; };
struct Result { unsigned int flags; char pad[0x0c]; Packed value; };
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_part_119;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_568)(long long address, int* out);
struct Frame { Owner* owner; Result* out; int slot; };

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_45(void* unused, Owner* owner, SrcInfo* src, Result* out)
{
    Frame f;
    f.owner = owner;
    f.out = out;
    f.slot = 0;
    Scaleform_GFx_AS3_ThunkFunc0_Method_568(Scaleform_GFx_AS3_ThunkFunc0_Method_part_119 + src->base, &f.slot);
    if (!f.owner->locked) {
        Result* r = f.out;
        int v = f.slot;
        r->flags = (r->flags & 0xFFFFFFE2) | 2;
        Packed tmp;
        tmp.lo = v;
        r->value = tmp;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_49

// @f4 0x1423a6830
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_FontType_MakeClassTraits {
namespace Scaleform { namespace GFx { namespace AS3 {

class MemoryHeap
{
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
    virtual void* Alloc(size_t size, const void* info);
};

struct VM
{
    char pad00[0x30];
    MemoryHeap* MHeap;
};

struct ClassInfo;

template <class T>
struct Pickable
{
    T* pV;
    explicit Pickable(T* p) : pV(p) {}
};

}}}

using namespace Scaleform::GFx::AS3;

extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void* Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void* traits, VM& vm, const ClassInfo& ci);
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void Scaleform_GFx_AS3_Class_ctor(void* cls, void* classTraits) throw();
extern const ClassInfo Scaleform_GFx_AS3_fl_text_FontTypeCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_text_FontType_vftable[];
extern const void* const Scaleform_GFx_AS3_Classes_fl_text_FontType_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_text {
class FontType
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    FontType(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_text_FontType_vftable;
    }
    static Pickable<FontType> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_text {
class FontType;
}}

namespace Classes { namespace fl_text {
class FontType
{
public:
    const void* const* vtable;
    char pad08[0x48];
    const char* DEVICE;
    const char* EMBEDDED;

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    FontType(ClassTraits::fl_text::FontType& traits)
    {
        Scaleform_GFx_AS3_Class_ctor(this, &traits);
        vtable = Scaleform_GFx_AS3_Classes_fl_text_FontType_vftable;
        DEVICE = "device";
        EMBEDDED = "embedded";
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f02748 (TypeInfo "FontType", package "flash.text"; its factory slot is this function)
Pickable<ClassTraits::fl_text::FontType> ClassTraits::fl_text::FontType::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<FontType> ctr(new (mh) FontType(vm, Scaleform_GFx_AS3_fl_text_FontTypeCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_text::FontType> itr(static_cast<InstanceTraits::fl_text::FontType*>(itrMemory ? Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(itrMemory, vm, Scaleform_GFx_AS3_fl_text_FontTypeCI) : 0));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    Pickable<Classes::fl_text::FontType> cl(new (mh) Classes::fl_text::FontType(*ctr.pV));
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_FontType_MakeClassTraits

// @f4 0x1423a6930
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_50 {
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_part_135;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_593)(void*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_46(void* apA, void* apB, char* apC, void* apD)
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_593(*reinterpret_cast<char**>(apC + 0x10) + Scaleform_GFx_AS3_ThunkFunc0_Method_part_135, apD);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_50

// @f4 0x1423a6950
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Text_All_48 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// The result of a value conversion.  src: modding community (Buffout 4 PDB)
class CheckResult {
public:
    CheckResult(bool ok) : result(ok) {}  // src: reasoned (returned through a hidden pointer, so it has a constructor)

    bool result;
};

// An ActionScript 3 value.  src: modding community (Buffout 4 PDB)
class Value {
public:
    // Scaleform::GFx::AS3::Value::Convert2Int32  // src: modding community (Buffout 4 PDB)
    CheckResult Convert2Int32(long& result) const;

    void* GetObject() const { return object; }

    uint32_t flags;    // src: reasoned (the object pointer is at +0x10)
    void* bonus;
    void* object;
};

// The ActionScript 3 virtual machine.  src: RTTI
class VM {
public:
    bool IsException() const { return exceptionPending; }

    uint8_t pad000[0xA8];
    bool exceptionPending;  // src: reasoned (tested before the call)
};

// src: modding community (Buffout 4 PDB)
class ThunkInfo;

namespace Instances {
namespace fl_text {
// class key unknown (no RTTI)
class __multiple_inheritance TextField;
}
}

// The arguments of a one-argument method, read from the script values.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 {
    UnboxArgV1(VM& vm, R& result, uint32_t argc, Value* argv) : vm(vm), result(result), a0(0)
    {
        if (argc > 0) {
            argv[0].Convert2Int32(a0);
        }
    }

    VM& vm;
    R& result;
    A0 a0;
};

// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Instances::fl_text::TextField::*Scaleform_GFx_AS3_ThunkFunc1_Method_361)(Value& result, long a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_text::TextField, 31, Value, long>::Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv)
{
    Instances::fl_text::TextField* object = static_cast<Instances::fl_text::TextField*>(thisValue.GetObject());
    UnboxArgV1<Value, long> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*Scaleform_GFx_AS3_ThunkFunc1_Method_361)(args.result, args.a0);
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Text_All_48

// @f4 0x1423a6dd0
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_51 {
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_part_120;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_569)(long long, unsigned int*);

struct Context {
    unsigned char field_00[0xa8];
    unsigned char disabled;
};

struct Source {
    long long field_00;
    long long field_08;
    long long offset;
};

struct Value16 {
    unsigned int code;
    unsigned int field_04;
    long long field_08;
};

struct Record {
    unsigned int flags;
    unsigned int field_04;
    long long field_08;
    Value16 value;
};

struct Lookup {
    Context* context;
    Record* record;
    unsigned int code;
};

// Looks up a value through the global callback and stores it in the record unless the context is disabled.
void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_47(void* unused, Context* context, Source* source, Record* record)
{
    Lookup lookup;
    lookup.context = context;
    lookup.record = record;
    lookup.code = 0;
    Scaleform_GFx_AS3_ThunkFunc0_Method_569(static_cast<long long>(Scaleform_GFx_AS3_ThunkFunc0_Method_part_120) + source->offset, &lookup.code);
    if (lookup.context->disabled == 0) {
        Record* target = lookup.record;
        unsigned int code = lookup.code;
        unsigned int flags = target->flags;
        target->flags = (flags & 0xffffffe2) | 2;
        Value16 result;
        result.code = code;
        target->value = result;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_51

// @f4 0x1423a7000
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_TextDisplayMode_MakeClassTraits {
namespace Scaleform { namespace GFx { namespace AS3 {

class MemoryHeap
{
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
    virtual void* Alloc(size_t size, const void* info);
};

struct VM
{
    char pad00[0x30];
    MemoryHeap* MHeap;
};

struct ClassInfo;

template <class T>
struct Pickable
{
    T* pV;
    explicit Pickable(T* p) : pV(p) {}
};

}}}

using namespace Scaleform::GFx::AS3;

extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void* Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void* traits, VM& vm, const ClassInfo& ci);
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void Scaleform_GFx_AS3_Class_ctor(void* cls, void* classTraits) throw();
extern const ClassInfo Scaleform_GFx_AS3_fl_text_TextDisplayModeCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_text_TextDisplayMode_vftable[];
extern const void* const Scaleform_GFx_AS3_Classes_fl_text_TextDisplayMode_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_text {
class TextDisplayMode
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    TextDisplayMode(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_text_TextDisplayMode_vftable;
    }
    static Pickable<TextDisplayMode> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_text {
class TextDisplayMode;
}}

namespace Classes { namespace fl_text {
class TextDisplayMode
{
public:
    const void* const* vtable;
    char pad08[0x48];
    const char* CRT;
    const char* DEFAULT;
    const char* LCD;

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    TextDisplayMode(ClassTraits::fl_text::TextDisplayMode& traits)
    {
        Scaleform_GFx_AS3_Class_ctor(this, &traits);
        vtable = Scaleform_GFx_AS3_Classes_fl_text_TextDisplayMode_vftable;
        CRT = "crt";
        DEFAULT = "default";
        LCD = "lcd";
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f027d8 (TypeInfo "TextDisplayMode", package "flash.text"; its factory slot is this function)
Pickable<ClassTraits::fl_text::TextDisplayMode> ClassTraits::fl_text::TextDisplayMode::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<TextDisplayMode> ctr(new (mh) TextDisplayMode(vm, Scaleform_GFx_AS3_fl_text_TextDisplayModeCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_text::TextDisplayMode> itr(static_cast<InstanceTraits::fl_text::TextDisplayMode*>(itrMemory ? Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(itrMemory, vm, Scaleform_GFx_AS3_fl_text_TextDisplayModeCI) : 0));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    Pickable<Classes::fl_text::TextDisplayMode> cl(new (mh) Classes::fl_text::TextDisplayMode(*ctr.pV));
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_TextDisplayMode_MakeClassTraits

// @f4 0x1423a7110
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_52 {
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_part_136;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_594)(void*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_48(void* apA, void* apB, char* apC, void* apD)
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_594(*reinterpret_cast<char**>(apC + 0x10) + Scaleform_GFx_AS3_ThunkFunc0_Method_part_136, apD);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_52

// @f4 0x1423a7130
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_53 {
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_part_121;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_570)(long long, unsigned int*);

struct Context {
    unsigned char field_00[0xa8];
    unsigned char disabled;
};

struct Source {
    long long field_00;
    long long field_08;
    long long offset;
};

struct Value16 {
    unsigned int code;
    unsigned int field_04;
    long long field_08;
};

struct Record {
    unsigned int flags;
    unsigned int field_04;
    long long field_08;
    Value16 value;
};

struct Lookup {
    Context* context;
    Record* record;
    unsigned int code;
};

// Looks up a value through the global callback and stores it in the record unless the context is disabled.
void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_49(void* unused, Context* context, Source* source, Record* record)
{
    Lookup lookup;
    lookup.context = context;
    lookup.record = record;
    lookup.code = 0;
    Scaleform_GFx_AS3_ThunkFunc0_Method_570(static_cast<long long>(Scaleform_GFx_AS3_ThunkFunc0_Method_part_121) + source->offset, &lookup.code);
    if (lookup.context->disabled == 0) {
        Record* target = lookup.record;
        unsigned int code = lookup.code;
        unsigned int flags = target->flags;
        target->flags = (flags & 0xffffffe2) | 2;
        Value16 result;
        result.code = code;
        target->value = result;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_53

// @f4 0x1423a71a0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_TextField_MakeClassTraits {
namespace Scaleform { namespace GFx { namespace AS3 {

class MemoryHeap
{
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
    virtual void* Alloc(size_t size, const void* info);
};

struct VM
{
    char pad00[0x30];
    MemoryHeap* MHeap;
};

struct ClassInfo;

template <class T>
struct Pickable
{
    T* pV;
    explicit Pickable(T* p) : pV(p) {}
};

}}}

using namespace Scaleform::GFx::AS3;

extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_display_InteractiveObject_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void Scaleform_GFx_AS3_InstanceTraits_fl_display_InteractiveObject_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void Scaleform_GFx_AS3_Class_ctor(void* cls, void* classTraits);
extern const ClassInfo Scaleform_GFx_AS3_fl_text_TextFieldCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_text_TextField_vftable[];
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_text_TextField_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_text {
class TextField
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    TextField(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_display_InteractiveObject_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_text_TextField_vftable;
    }
    static Pickable<TextField> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_text {
class TextField
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    TextField(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_InstanceTraits_fl_display_InteractiveObject_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_InstanceTraits_fl_text_TextField_vftable;
    }
};
}}

namespace Classes { namespace fl_text {
class TextField;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f03240 (TypeInfo "TextField", package "flash.text"; its factory slot is this function)
Pickable<ClassTraits::fl_text::TextField> ClassTraits::fl_text::TextField::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<TextField> ctr(new (mh) TextField(vm, Scaleform_GFx_AS3_fl_text_TextFieldCI));
    Pickable<InstanceTraits::fl_text::TextField> itr(new (mh) InstanceTraits::fl_text::TextField(vm, Scaleform_GFx_AS3_fl_text_TextFieldCI));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        Scaleform_GFx_AS3_Class_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_TextField_MakeClassTraits

// @f4 0x1423a7280
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_AntiAliasType_MakeClassTraits {
namespace Scaleform { namespace GFx { namespace AS3 {

class MemoryHeap
{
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
    virtual void* Alloc(size_t size, const void* info);
};

struct VM
{
    char pad00[0x30];
    MemoryHeap* MHeap;
};

struct ClassInfo;

template <class T>
struct Pickable
{
    T* pV;
    explicit Pickable(T* p) : pV(p) {}
};

}}}

using namespace Scaleform::GFx::AS3;

extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void* Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void* traits, VM& vm, const ClassInfo& ci);
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void Scaleform_GFx_AS3_Class_ctor(void* cls, void* classTraits) throw();
extern const ClassInfo Scaleform_GFx_AS3_fl_text_AntiAliasTypeCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_text_AntiAliasType_vftable[];
extern const void* const Scaleform_GFx_AS3_Classes_fl_text_AntiAliasType_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_text {
class AntiAliasType
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    AntiAliasType(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_text_AntiAliasType_vftable;
    }
    static Pickable<AntiAliasType> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_text {
class AntiAliasType;
}}

namespace Classes { namespace fl_text {
class AntiAliasType
{
public:
    const void* const* vtable;
    char pad08[0x48];
    const char* ADVANCED;
    const char* NORMAL;

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    AntiAliasType(ClassTraits::fl_text::AntiAliasType& traits)
    {
        Scaleform_GFx_AS3_Class_ctor(this, &traits);
        vtable = Scaleform_GFx_AS3_Classes_fl_text_AntiAliasType_vftable;
        ADVANCED = "advanced";
        NORMAL = "normal";
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f02838 (TypeInfo "AntiAliasType", package "flash.text"; its factory slot is this function)
Pickable<ClassTraits::fl_text::AntiAliasType> ClassTraits::fl_text::AntiAliasType::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<AntiAliasType> ctr(new (mh) AntiAliasType(vm, Scaleform_GFx_AS3_fl_text_AntiAliasTypeCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_text::AntiAliasType> itr(static_cast<InstanceTraits::fl_text::AntiAliasType*>(itrMemory ? Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(itrMemory, vm, Scaleform_GFx_AS3_fl_text_AntiAliasTypeCI) : 0));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    Pickable<Classes::fl_text::AntiAliasType> cl(new (mh) Classes::fl_text::AntiAliasType(*ctr.pV));
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_AntiAliasType_MakeClassTraits

// @f4 0x1423a7630
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_54 {
// Bound native method: the target object derives from two bases, so the stored member pointer carries a this adjustment.
struct NativeBaseA
{
    virtual ~NativeBaseA();
};

struct NativeBaseB
{
    virtual ~NativeBaseB();
};

struct NativeTarget : NativeBaseA, NativeBaseB
{
};

extern void (NativeTarget::*Scaleform_GFx_AS3_ThunkFunc0_Method_571)(bool& result);

struct CallState
{
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    uint64_t unknown48;
    uint64_t unknown50;
    uint64_t unknown58;
    uint64_t unknown60;
    uint64_t unknown68;
    uint64_t unknown70;
    uint64_t unknown78;
    uint64_t unknown80;
    uint64_t unknown88;
    uint64_t unknown90;
    uint64_t unknown98;
    uint64_t unknownA0;
    bool failed;  // 0xA8
};

struct CallArgs
{
    uint64_t unknown00;
    uint64_t unknown08;
    NativeTarget* target;  // 0x10
};

struct ResultValue
{
    bool flag;
    uint64_t extra;

    explicit ResultValue(bool newFlag) : flag(newFlag) {}
};

struct ResultSlot
{
    uint32_t flags;  // bit 0: holds a value; bits 1-4: value kind
    uint32_t unknown04;
    uint64_t unknown08;
    ResultValue value;  // 0x10
};

// The call keeps its inputs and the returned flag together; the method writes the flag through a reference.
struct CallContext
{
    CallState* state;
    ResultSlot* out;
    bool result;
};

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_50(void* self, CallState* state, CallArgs* args, ResultSlot* out)
{
    CallContext context = { state, out, false };
    (args->target->*Scaleform_GFx_AS3_ThunkFunc0_Method_571)(context.result);
    if (!context.state->failed)
    {
        ResultSlot* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue(flag);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_54

// @f4 0x1423a76a0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_CSMSettings_MakeClassTraits {
namespace Scaleform { namespace GFx { namespace AS3 {

class MemoryHeap
{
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
    virtual void* Alloc(size_t size, const void* info);
};

struct VM
{
    char pad00[0x30];
    MemoryHeap* MHeap;
};

struct ClassInfo;

template <class T>
struct Pickable
{
    T* pV;
    explicit Pickable(T* p) : pV(p) {}
};

}}}

using namespace Scaleform::GFx::AS3;

extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void Scaleform_GFx_AS3_Class_ctor(void* cls, void* classTraits);
extern const ClassInfo Scaleform_GFx_AS3_fl_text_CSMSettingsCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_text_CSMSettings_vftable[];
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_text_CSMSettings_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_text {
class CSMSettings
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    CSMSettings(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_text_CSMSettings_vftable;
    }
    static Pickable<CSMSettings> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_text {
class CSMSettings
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    CSMSettings(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_InstanceTraits_fl_text_CSMSettings_vftable;
    }
};
}}

namespace Classes { namespace fl_text {
class CSMSettings;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f016d0 (TypeInfo "CSMSettings", package "flash.text"; its factory slot is this function)
Pickable<ClassTraits::fl_text::CSMSettings> ClassTraits::fl_text::CSMSettings::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<CSMSettings> ctr(new (mh) CSMSettings(vm, Scaleform_GFx_AS3_fl_text_CSMSettingsCI));
    Pickable<InstanceTraits::fl_text::CSMSettings> itr(new (mh) InstanceTraits::fl_text::CSMSettings(vm, Scaleform_GFx_AS3_fl_text_CSMSettingsCI));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        Scaleform_GFx_AS3_Class_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_CSMSettings_MakeClassTraits

// @f4 0x1423a7780
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Text_All_54 {
struct CheckResult { bool ok; };
struct RefCount { uint8_t pad00[0x20]; uint32_t refCount; };
struct Value { uint32_t flags; uint32_t pad04; void* bonus; uint64_t val0; uint64_t val1; };
struct VM_1423a7780 { uint8_t pad00[0xa8]; bool exception; };
struct BaseA { void* a; };
struct BaseB { void* b; };
struct Obj : BaseA, BaseB {};

extern "C" CheckResult* Scaleform_GFx_AS3_Value_Convert2Int32(const Value* self, CheckResult* outRet, int32_t* outVal);
extern "C" void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(Value* dst, RefCount* obj);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefCount* obj);

struct SPtr {
    RefCount* pObject;
    SPtr() : pObject(nullptr) {}
    void Release() {
        RefCount* p = pObject;
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1u)) {
            uint32_t rc = p->refCount;
            if (rc & 0x3fffffu) {
                p->refCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
            }
        }
    }
};

typedef void (Obj::*Method)(SPtr&, int32_t);
extern "C" Method Scaleform_GFx_AS3_ThunkFunc1_Method_382;

struct CallState {
    VM_1423a7780& vm;
    Value& result;
    SPtr resVal;
    int32_t a1;
    CallState(VM_1423a7780& v, Value& r) : vm(v), result(r), resVal(), a1(0) {}
};

// Dispatches a 1-argument Scaleform AS3 method returning a smart pointer.
// src: PC_PDB_2019 0x1423a7780
void Func(
    const void* ti,
    VM_1423a7780& vm,
    const Value& selfVal,
    Value& result,
    uint32_t argc,
    const Value* argv)
{
    (void)ti;
    Obj* obj = reinterpret_cast<Obj*>(selfVal.val0);
    CallState st(vm, result);
    if (argc > 0) {
        CheckResult cr; Scaleform_GFx_AS3_Value_Convert2Int32(&argv[0], &cr, &st.a1);
    }
    if (!vm.exception) {
        (obj->*Scaleform_GFx_AS3_ThunkFunc1_Method_382)(st.resVal, st.a1);
    }
    if (!st.vm.exception) {
        Value* r = &st.result;
        RefCount* p = st.resVal.pObject;
        if (p) {
            p->refCount++;
            p->refCount &= 0x8fbfffffu;
        }
        Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(r, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1u)) {
            uint32_t rc = p->refCount;
            if (rc & 0x3fffffu) {
                p->refCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
            }
        }
    }
    st.resVal.Release();
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Text_All_54

// @f4 0x1423a79a0
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_55 {
struct ScriptResult;
struct CallbackTarget;

struct ScriptObject
{
    void* dispatch;
    void* owner;
    ScriptObject* prototype;
    uint32_t references;
};

void Scaleform_GFx_ASStringNode_ReleaseNode(ScriptObject* object);

struct CallbackOwner
{
    uint8_t ownerState[0x40];
    ScriptObject object;
};

struct ScriptEnvironment
{
    uint8_t environmentState[0x208];
    CallbackOwner* owner;
};

struct ScriptCall
{
    uint64_t callState;
    uint64_t argumentCount;
    ScriptEnvironment* environment;
    uint8_t argumentState[0x90];
    bool hasExplicitResult;
};

struct CallbackSource
{
    uint64_t sourceState;
    uint64_t callbackState;
    CallbackTarget* target;
};

typedef void (*InvokeCallback)(void*, ScriptObject**);
extern InvokeCallback Scaleform_GFx_AS3_ThunkFunc0_Method_595;
extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_part_137;

void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_ASString(ScriptResult* result, ScriptObject** object);

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_51(void*, ScriptCall* call, CallbackSource* source, ScriptResult* result)
{
    CallbackTarget* target = source->target;
    struct Context
    {
        ScriptCall* call;
        ScriptResult* result;
        ScriptObject* object;
    };
    Context context;
    context.call = call;
    context.result = result;
    context.object = &context.call->environment->owner->object;
    ++context.object->references;

    Scaleform_GFx_AS3_ThunkFunc0_Method_595(reinterpret_cast<uint8_t*>(target) + Scaleform_GFx_AS3_ThunkFunc0_Method_part_137, &context.object);
    if (!context.call->hasExplicitResult)
        Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_ASString(context.result, &context.object);
    ScriptObject* object = context.object;
    if (--object->references == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(object);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_55

// @f4 0x1423a7a10
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Text_All_55 {
struct Entry {
    char pad[0x10];
    char* data;
};

struct Source {
    char pad[0xa8];
    bool locked;
};

struct Unknown;

bool Scaleform_GFx_AS3_Value_Convert2Boolean(Unknown* arg);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_part_78;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_362)(char* destination, char* text, bool flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Text_All_35(void* unused, Source* source, Entry* entry, char* text, unsigned int count, Unknown* arg) {
    char* data = entry->data;
    bool flag = false;
    if (count > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(arg);
    if (!source->locked)
        Scaleform_GFx_AS3_ThunkFunc1_Method_362(data + Scaleform_GFx_AS3_ThunkFunc1_Method_part_78, text, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Text_All_55

// @f4 0x1423a7a70
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_GridFitType_MakeClassTraits {
namespace Scaleform { namespace GFx { namespace AS3 {

class MemoryHeap
{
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
    virtual void* Alloc(size_t size, const void* info);
};

struct VM
{
    char pad00[0x30];
    MemoryHeap* MHeap;
};

struct ClassInfo;

template <class T>
struct Pickable
{
    T* pV;
    explicit Pickable(T* p) : pV(p) {}
};

}}}

using namespace Scaleform::GFx::AS3;

extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void* Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void* traits, VM& vm, const ClassInfo& ci);
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void Scaleform_GFx_AS3_Class_ctor(void* cls, void* classTraits) throw();
extern const ClassInfo Scaleform_GFx_AS3_fl_text_GridFitTypeCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_text_GridFitType_vftable[];
extern const void* const Scaleform_GFx_AS3_Classes_fl_text_GridFitType_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_text {
class GridFitType
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    GridFitType(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_text_GridFitType_vftable;
    }
    static Pickable<GridFitType> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_text {
class GridFitType;
}}

namespace Classes { namespace fl_text {
class GridFitType
{
public:
    const void* const* vtable;
    char pad08[0x48];
    const char* NONE;
    const char* PIXEL;
    const char* SUBPIXEL;

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    GridFitType(ClassTraits::fl_text::GridFitType& traits)
    {
        Scaleform_GFx_AS3_Class_ctor(this, &traits);
        vtable = Scaleform_GFx_AS3_Classes_fl_text_GridFitType_vftable;
        NONE = "none";
        PIXEL = "pixel";
        SUBPIXEL = "subpixel";
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f02918 (TypeInfo "GridFitType", package "flash.text"; its factory slot is this function)
Pickable<ClassTraits::fl_text::GridFitType> ClassTraits::fl_text::GridFitType::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<GridFitType> ctr(new (mh) GridFitType(vm, Scaleform_GFx_AS3_fl_text_GridFitTypeCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_text::GridFitType> itr(static_cast<InstanceTraits::fl_text::GridFitType*>(itrMemory ? Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(itrMemory, vm, Scaleform_GFx_AS3_fl_text_GridFitTypeCI) : 0));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    Pickable<Classes::fl_text::GridFitType> cl(new (mh) Classes::fl_text::GridFitType(*ctr.pV));
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_GridFitType_MakeClassTraits

// @f4 0x1423a7e80
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_56 {
// Bound native method: the target object derives from two bases, so the stored member pointer carries a this adjustment.
struct NativeBaseA
{
    virtual ~NativeBaseA();
};

struct NativeBaseB
{
    virtual ~NativeBaseB();
};

struct NativeTarget : NativeBaseA, NativeBaseB
{
};

extern void (NativeTarget::*Scaleform_GFx_AS3_ThunkFunc0_Method_572)(bool& result);

struct CallState
{
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    uint64_t unknown48;
    uint64_t unknown50;
    uint64_t unknown58;
    uint64_t unknown60;
    uint64_t unknown68;
    uint64_t unknown70;
    uint64_t unknown78;
    uint64_t unknown80;
    uint64_t unknown88;
    uint64_t unknown90;
    uint64_t unknown98;
    uint64_t unknownA0;
    bool failed;  // 0xA8
};

struct CallArgs
{
    uint64_t unknown00;
    uint64_t unknown08;
    NativeTarget* target;  // 0x10
};

struct ResultValue
{
    bool flag;
    uint64_t extra;

    explicit ResultValue(bool newFlag) : flag(newFlag) {}
};

struct ResultSlot
{
    uint32_t flags;  // bit 0: holds a value; bits 1-4: value kind
    uint32_t unknown04;
    uint64_t unknown08;
    ResultValue value;  // 0x10
};

// The call keeps its inputs and the returned flag together; the method writes the flag through a reference.
struct CallContext
{
    CallState* state;
    ResultSlot* out;
    bool result;
};

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_52(void* self, CallState* state, CallArgs* args, ResultSlot* out)
{
    CallContext context = { state, out, false };
    (args->target->*Scaleform_GFx_AS3_ThunkFunc0_Method_572)(context.result);
    if (!context.state->failed)
    {
        ResultSlot* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue(flag);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_56

// @f4 0x1423a8100
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_57 {
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_part_138;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_596)(void*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_53(void* apA, void* apB, char* apC, void* apD)
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_596(*reinterpret_cast<char**>(apC + 0x10) + Scaleform_GFx_AS3_ThunkFunc0_Method_part_138, apD);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_57

// @f4 0x1423a8120
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Text_All_59 {
struct Entry {
    char pad[0x10];
    char* data;
};

struct Source {
    char pad[0xa8];
    bool locked;
};

struct Unknown;

bool Scaleform_GFx_AS3_Value_Convert2Boolean(Unknown* arg);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_part_79;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_363)(char* destination, char* text, bool flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Text_All_37(void* unused, Source* source, Entry* entry, char* text, unsigned int count, Unknown* arg) {
    char* data = entry->data;
    bool flag = false;
    if (count > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(arg);
    if (!source->locked)
        Scaleform_GFx_AS3_ThunkFunc1_Method_363(data + Scaleform_GFx_AS3_ThunkFunc1_Method_part_79, text, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Text_All_59

// @f4 0x1423a8240
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Text_All_61 {
struct ThunkInfo;

struct CheckResult
{
    bool result;

    CheckResult(bool r) : result(r) {}
};

struct VM
{
    uint8_t unk00[0xa8];
    bool exceptionPending;

    bool IsException() const { return exceptionPending; }
};

struct InstanceBase0
{
    void* unk00;
};

struct InstanceBase1
{
    void* unk00;
};

struct Instance : InstanceBase0, InstanceBase1
{
};

struct Value
{
    uint32_t flags;
    uint32_t bonus;
    void* extra;
    Instance* object;
    void* unk18;

    CheckResult Convert2UInt32(uint32_t& out) const;
};

extern void (Instance::*Scaleform_GFx_AS3_ThunkFunc1_Method_405)(Value& result, uint32_t argument);

struct UnboxArgs0
{
    VM& vm;
    Value& result;

    UnboxArgs0(VM& v, Value& r) : vm(v), result(r) {}
};

struct UnboxArgs1 : UnboxArgs0
{
    uint32_t a0;

    UnboxArgs1(VM& v, Value& r, unsigned argc, const Value* argv, uint32_t defaultA0) : UnboxArgs0(v, r), a0(defaultA0)
    {
        if (argc > 0)
            argv[0].Convert2UInt32(a0);
    }
};

// AS3 thunk: unboxes one uint argument (default 0xFFFF00) and calls the bound method.
void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Text_All_38(const ThunkInfo& info, VM& vm, const Value& self, Value& result, unsigned argc, const Value* argv)
{
    Instance* object = self.object;
    UnboxArgs1 args(vm, result, argc, argv, 0xffff00);
    if (!vm.IsException())
        (object->*Scaleform_GFx_AS3_ThunkFunc1_Method_405)(args.result, args.a0);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Text_All_61

// @f4 0x1423a8400
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_58 {
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_part_122;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_573)(long long, unsigned int*);

struct Context {
    unsigned char field_00[0xa8];
    unsigned char disabled;
};

struct Source {
    long long field_00;
    long long field_08;
    long long offset;
};

struct Value16 {
    unsigned int code;
    unsigned int field_04;
    long long field_08;
};

struct Record {
    unsigned int flags;
    unsigned int field_04;
    long long field_08;
    Value16 value;
};

struct Lookup {
    Context* context;
    Record* record;
    unsigned int code;
};

// Looks up a value through the global callback and stores it in the record unless the context is disabled.
void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_54(void* unused, Context* context, Source* source, Record* record)
{
    Lookup lookup;
    lookup.context = context;
    lookup.record = record;
    lookup.code = 0;
    Scaleform_GFx_AS3_ThunkFunc0_Method_573(static_cast<long long>(Scaleform_GFx_AS3_ThunkFunc0_Method_part_122) + source->offset, &lookup.code);
    if (lookup.context->disabled == 0) {
        Record* target = lookup.record;
        unsigned int code = lookup.code;
        unsigned int flags = target->flags;
        target->flags = (flags & 0xffffffe2) | 2;
        Value16 result;
        result.code = code;
        target->value = result;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_58

// @f4 0x1423a8470
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Text_All_7 {
// Scaleform GFx AS3 thunk support types. Only the fields this function touches
// are modeled; layouts follow the PDB class definitions.

struct AS3Value {
    char pad_00[0x10];
    void* pObject;  // +0x10: object payload (obj->value._1)
    char pad_18[0x08];
};
static_assert(sizeof(AS3Value) == 0x20, "AS3Value size");

struct AS3VM {
    char pad_00[0xa8];
    unsigned char HandleException;  // +0xa8
};

// Scaleform::GFx::AS3::RefCountBaseGC keeps refCount at +0x20.
struct AS3GCObject {
    char pad_00[0x20];
    volatile unsigned int refCount;  // +0x20
};

// Unboxed argument/result block passed to the method thunk. Each scalar
// argument occupies an 8-byte slot (object pointer or scalar value).
struct UnboxArgV2 {
    AS3VM* Vm;                        // +0x00
    AS3Value* Result;                 // +0x08
    AS3GCObject* object;              // +0x10: SPtr<TextFormat>::object
    union {
        long a0;
        void* pObject0;
    };                                // +0x18
    union {
        long a1;
        void* pObject1;
    };                                // +0x20
};
static_assert(sizeof(UnboxArgV2) == 0x28, "UnboxArgV2 size");

void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(void* result, void* object);  // Value::AssignUnsafe        // src: PDB 1.10.155
void Scaleform_GFx_AS3_Value_Convert2Int32(const void* value, int* checkResult, long* out);  // Value::Convert2Int32  // src: PDB 1.10.155
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* object);  // RefCountBaseGC<328>::ReleaseInternal       // src: PDB 1.10.155

extern void (*Scaleform_GFx_AS3_ThunkFunc2_Method_180)(void* self, void* outObject, long a0, long a1);  // method thunk entry  // src: PDB 1.10.155
extern int Scaleform_GFx_AS3_ThunkFunc2_Method_part_105;  // this-adjust delta for the method thunk          // src: PDB 1.10.155

// Scaleform::GFx::AS3::ThunkFunc2<Instances::fl_text::TextField,79,
// SPtr<Instances::fl_text::TextFormat>,long,long>::Func  // src: PDB 1.10.155
void Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Text_All_2(const void* formal, AS3VM* vm, const AS3Value* obj, AS3Value* result, unsigned int argc, const AS3Value* argv)
{
    AS3GCObject* pObject = nullptr;
    long a1 = -1;
    void* instance = obj->pObject;

    UnboxArgV2 args;
    args.Vm = vm;
    args.Result = result;
    args.object = nullptr;
    args.a0 = -1;

    if (argc > 0) {
        int checkResult;
        Scaleform_GFx_AS3_Value_Convert2Int32(argv, &checkResult, &args.a0);
        pObject = args.object;
    }

    args.a1 = -1;
    if (vm->HandleException == 0) {
        if (argc > 1) {
            int checkResult;
            Scaleform_GFx_AS3_Value_Convert2Int32(argv + 1, &checkResult, &args.a1);
            a1 = args.a1;
            pObject = args.object;
        }
        if (vm->HandleException == 0) {
            Scaleform_GFx_AS3_ThunkFunc2_Method_180((char*)instance + Scaleform_GFx_AS3_ThunkFunc2_Method_part_105, &args.object, args.a0, a1);
            pObject = args.object;
        }
    }

    if (args.Vm->HandleException == 0) {
        AS3Value* out = args.Result;
        if (pObject != nullptr) {
            ++pObject->refCount;
            pObject->refCount &= 0x8FBFFFFF;
        }
        Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(out, pObject);
        if (pObject != nullptr && ((uintptr_t)pObject & 1) == 0) {
            unsigned int refCount = pObject->refCount;
            if ((refCount & 0x3FFFFF) != 0) {
                pObject->refCount = refCount - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(pObject);
            }
        }
        pObject = args.object;
    }

    if (pObject != nullptr && ((uintptr_t)args.object & 1) == 0) {
        unsigned int refCount = pObject->refCount;
        if ((refCount & 0x3FFFFF) != 0) {
            pObject->refCount = refCount - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(pObject);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Text_All_7

// @f4 0x1423a85b0
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_59 {
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_part_139;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_597)(void*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_55(void* apA, void* apB, char* apC, void* apD)
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_597(*reinterpret_cast<char**>(apC + 0x10) + Scaleform_GFx_AS3_ThunkFunc0_Method_part_139, apD);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_59

// @f4 0x1423a85d0
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_60 {
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_574)(void* target, void* slot);
extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_part_123;

void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_ASString(void* target, void* slot);
void Scaleform_GFx_ASStringNode_ReleaseNode(void* object);

struct RefObject {
    uint8_t pad0[0x18];
    int32_t refCount;

    void Release() {
        if (--refCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(this);
    }
};

struct Attachment {
    uint8_t pad0[0x40];
    RefObject object;
};

struct Node {
    uint8_t pad0[0x208];
    Attachment* attachment;
};

struct SceneObject {
    uint8_t pad0[0x10];
    Node* node;
    uint8_t pad1[0x90];
    bool visible;
};

struct AnimationContext {
    uint8_t pad0[0x10];
    char* anchor;
};

struct Frame {
    SceneObject* object;
    void* target;
    RefObject* ref;
};

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_56(void* owner, SceneObject* object, AnimationContext* context, void* target) {
    char* anchor = context->anchor;
    Frame frame;
    frame.object = object;
    frame.target = target;
    frame.ref = &frame.object->node->attachment->object;
    ++frame.ref->refCount;
    Scaleform_GFx_AS3_ThunkFunc0_Method_574(anchor + Scaleform_GFx_AS3_ThunkFunc0_Method_part_123, &frame.ref);
    if (!frame.object->visible)
        Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_ASString(frame.target, &frame.ref);
    frame.ref->Release();
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_60

// @f4 0x1423a8640
namespace ns_Scaleform_GFx_AS3_ThunkFunc3_Func_AS3_Obj_Text_All_5 {
struct CheckResult { bool ok; };
struct Value_1423a8640 { uint32_t flags; uint32_t pad04; void* bonus; uint64_t val0; uint64_t val1; };
struct VM_1423a8640 { uint8_t pad00[0xa8]; bool exception; };
struct BaseA { void* a; };
struct BaseB { void* b; };
struct Obj : BaseA, BaseB {};

typedef void (Obj::*Method)(const Value_1423a8640&, int32_t, int32_t, bool);
extern "C" Method Scaleform_GFx_AS3_ThunkFunc3_Method_Scaleform_GFx_AS3_Value_long_long_bool;
extern "C" CheckResult* Scaleform_GFx_AS3_Value_Convert2Int32(const Value_1423a8640* self, CheckResult* outRet, int32_t* outVal);
extern "C" bool Scaleform_GFx_AS3_Value_Convert2Boolean(const Value_1423a8640* self);

struct CallState {
    VM_1423a8640& vm;
    Value_1423a8640& result;
    int32_t a1;
    uint32_t pad14;
    int32_t a2;
    uint32_t pad1c;
    bool a3;
    CallState(VM_1423a8640& v, Value_1423a8640& r) : vm(v), result(r), a1(0) {}
};

// Dispatches a 3-argument Scaleform AS3 method with a const Value result reference.
// src: PC_PDB_2019 0x1423a8640
void Func(
    const void* ti,
    VM_1423a8640& vm,
    const Value_1423a8640& selfVal,
    Value_1423a8640& result,
    uint32_t argc,
    const Value_1423a8640* argv)
{
    (void)ti;
    Obj* obj = reinterpret_cast<Obj*>(selfVal.val0);
    CallState st(vm, result);
    if (argc > 0) {
        CheckResult cr;
        Scaleform_GFx_AS3_Value_Convert2Int32(&argv[0], &cr, &st.a1);
    }
    st.a2 = 0;
    if (!vm.exception && argc > 1) {
        CheckResult cr;
        Scaleform_GFx_AS3_Value_Convert2Int32(&argv[1], &cr, &st.a2);
    }
    st.a3 = false;
    if (!vm.exception && argc > 2) {
        st.a3 = Scaleform_GFx_AS3_Value_Convert2Boolean(&argv[2]);
    }
    if (!vm.exception) {
        (obj->*Scaleform_GFx_AS3_ThunkFunc3_Method_Scaleform_GFx_AS3_Value_long_long_bool)(st.result, st.a1, st.a2, st.a3);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc3_Func_AS3_Obj_Text_All_5

// @f4 0x1423a8960
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_TextLineMetrics_MakeClassTraits {
namespace Scaleform { namespace GFx { namespace AS3 {

class MemoryHeap
{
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
    virtual void* Alloc(size_t size, const void* info);
};

struct VM
{
    char pad00[0x30];
    MemoryHeap* MHeap;
};

struct ClassInfo;

template <class T>
struct Pickable
{
    T* pV;
    explicit Pickable(T* p) : pV(p) {}
};

}}}

using namespace Scaleform::GFx::AS3;

extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void Scaleform_GFx_AS3_Class_ctor(void* cls, void* classTraits);
extern const ClassInfo Scaleform_GFx_AS3_fl_text_TextLineMetricsCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_text_TextLineMetrics_vftable[];
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_text_TextLineMetrics_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_text {
class TextLineMetrics
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    TextLineMetrics(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_text_TextLineMetrics_vftable;
    }
    static Pickable<TextLineMetrics> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_text {
class TextLineMetrics
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    TextLineMetrics(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_InstanceTraits_fl_text_TextLineMetrics_vftable;
    }
};
}}

namespace Classes { namespace fl_text {
class TextLineMetrics;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f032a0 (TypeInfo "TextLineMetrics", package "flash.text"; its factory slot is this function)
Pickable<ClassTraits::fl_text::TextLineMetrics> ClassTraits::fl_text::TextLineMetrics::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<TextLineMetrics> ctr(new (mh) TextLineMetrics(vm, Scaleform_GFx_AS3_fl_text_TextLineMetricsCI));
    Pickable<InstanceTraits::fl_text::TextLineMetrics> itr(new (mh) InstanceTraits::fl_text::TextLineMetrics(vm, Scaleform_GFx_AS3_fl_text_TextLineMetricsCI));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        Scaleform_GFx_AS3_Class_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_TextLineMetrics_MakeClassTraits

// @f4 0x1423a8b40
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_TextFormatAlign_MakeClassTraits {
namespace Scaleform { namespace GFx { namespace AS3 {

class MemoryHeap
{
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
    virtual void* Alloc(size_t size, const void* info);
};

struct VM
{
    char pad00[0x30];
    MemoryHeap* MHeap;
};

struct ClassInfo;

template <class T>
struct Pickable
{
    T* pV;
    explicit Pickable(T* p) : pV(p) {}
};

}}}

using namespace Scaleform::GFx::AS3;

extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void* Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void* traits, VM& vm, const ClassInfo& ci);
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void Scaleform_GFx_AS3_Class_ctor(void* cls, void* classTraits) throw();
extern const ClassInfo Scaleform_GFx_AS3_fl_text_TextFormatAlignCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_text_TextFormatAlign_vftable[];
extern const void* const Scaleform_GFx_AS3_Classes_fl_text_TextFormatAlign_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_text {
class TextFormatAlign
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    TextFormatAlign(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_text_TextFormatAlign_vftable;
    }
    static Pickable<TextFormatAlign> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_text {
class TextFormatAlign;
}}

namespace Classes { namespace fl_text {
class TextFormatAlign
{
public:
    const void* const* vtable;
    char pad08[0x48];
    const char* CENTER;
    const char* JUSTIFY;
    const char* LEFT;
    const char* RIGHT;

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    TextFormatAlign(ClassTraits::fl_text::TextFormatAlign& traits)
    {
        Scaleform_GFx_AS3_Class_ctor(this, &traits);
        vtable = Scaleform_GFx_AS3_Classes_fl_text_TextFormatAlign_vftable;
        CENTER = "center";
        JUSTIFY = "justify";
        LEFT = "left";
        RIGHT = "right";
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f03120 (TypeInfo "TextFormatAlign", package "flash.text"; its factory slot is this function)
Pickable<ClassTraits::fl_text::TextFormatAlign> ClassTraits::fl_text::TextFormatAlign::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<TextFormatAlign> ctr(new (mh) TextFormatAlign(vm, Scaleform_GFx_AS3_fl_text_TextFormatAlignCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_text::TextFormatAlign> itr(static_cast<InstanceTraits::fl_text::TextFormatAlign*>(itrMemory ? Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(itrMemory, vm, Scaleform_GFx_AS3_fl_text_TextFormatAlignCI) : 0));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    Pickable<Classes::fl_text::TextFormatAlign> cl(new (mh) Classes::fl_text::TextFormatAlign(*ctr.pV));
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_TextFormatAlign_MakeClassTraits

// @f4 0x1423a8c50
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_61 {
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_part_140;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_598)(void *adjusted, void *value);

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_57(void *, void *, void *context, void *value) {
  const char *bytes = static_cast<const char *>(context);
  char *base = *reinterpret_cast<char *const *>(bytes + 0x10);
  Scaleform_GFx_AS3_ThunkFunc0_Method_598(base + Scaleform_GFx_AS3_ThunkFunc0_Method_part_140, value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_61

// @f4 0x1423a8df0
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_62 {
struct MovieVM
{
    uint8_t runtimeState[0xa8];
    bool hasException;
};

struct NativeCallTarget
{
    void* dispatchTable;
    void* method;
    uint8_t* receiver;
};

union ValuePayload
{
    int32_t integer;
    uintptr_t storage[2];
    explicit ValuePayload(int32_t value) : integer(value) {}
};

struct MovieValue
{
    uint32_t flags;
    void* traits;
    ValuePayload payload;
};

inline void SetInteger(MovieValue* result, int32_t integer)
{
    result->flags = (result->flags & ~0x1du) | 2u;
    result->payload = ValuePayload(integer);
}

struct NativeCallState
{
    MovieVM* vm;
    MovieValue* result;
    int32_t integer;
};

extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_575)(void* receiver, int32_t* result);
extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_part_124;

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_58(const void* binding, MovieVM* vm, NativeCallTarget* target, MovieValue* result)
{
    NativeCallState state = { vm, result, 0 };
    Scaleform_GFx_AS3_ThunkFunc0_Method_575(target->receiver + Scaleform_GFx_AS3_ThunkFunc0_Method_part_124, &state.integer);
    if (!state.vm->hasException)
        SetInteger(state.result, state.integer);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_62

// @f4 0x1423a8e60
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_63 {
// Bound native method: the target object derives from two bases, so the stored member pointer carries a this adjustment.
struct NativeBaseA
{
    virtual ~NativeBaseA();
};

struct NativeBaseB
{
    virtual ~NativeBaseB();
};

struct NativeTarget : NativeBaseA, NativeBaseB
{
};

extern void (NativeTarget::*Scaleform_GFx_AS3_ThunkFunc0_Method_551)(bool& result);

struct CallState
{
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    uint64_t unknown48;
    uint64_t unknown50;
    uint64_t unknown58;
    uint64_t unknown60;
    uint64_t unknown68;
    uint64_t unknown70;
    uint64_t unknown78;
    uint64_t unknown80;
    uint64_t unknown88;
    uint64_t unknown90;
    uint64_t unknown98;
    uint64_t unknownA0;
    bool failed;  // 0xA8
};

struct CallArgs
{
    uint64_t unknown00;
    uint64_t unknown08;
    NativeTarget* target;  // 0x10
};

struct ResultValue
{
    bool flag;
    uint64_t extra;

    explicit ResultValue(bool newFlag) : flag(newFlag) {}
};

struct ResultSlot
{
    uint32_t flags;  // bit 0: holds a value; bits 1-4: value kind
    uint32_t unknown04;
    uint64_t unknown08;
    ResultValue value;  // 0x10
};

// The call keeps its inputs and the returned flag together; the method writes the flag through a reference.
struct CallContext
{
    CallState* state;
    ResultSlot* out;
    bool result;
};

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_59(void* self, CallState* state, CallArgs* args, ResultSlot* out)
{
    CallContext context = { state, out, false };
    (args->target->*Scaleform_GFx_AS3_ThunkFunc0_Method_551)(context.result);
    if (!context.state->failed)
    {
        ResultSlot* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue(flag);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Text_All_63

// @f4 0x1423a8ed0
namespace ns_Scaleform_GFx_AS3_Value_ctor_AS3_Obj_Text_All {
struct Object;
struct Arg1;

struct Object
{
	unsigned int u0;
	char pad04[0x4];
	unsigned __int64 u8;
};

struct Arg1
{
	unsigned __int64 u0;
};

void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(Object*, unsigned __int64);

Object* Scaleform_GFx_AS3_Value_ctor_AS3_Obj_Text_All(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = 0;
	apThis->u8 = 0;
	Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(apThis, apArg1->u0);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_ctor_AS3_Obj_Text_All

// @f4 0x1423a8f00
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Text_All {
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void* apThis);

void* Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Text_All(void* apThis)
{
	Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Text_All

// @f4 0x1423a8f20
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_Scaleform_Pickable_Scaleform_GFx_AS3_Instances_fl_text_Font {
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void* apThis);

void* Scaleform_GFx_AS3_Value_operator_assign_Scaleform_Pickable_Scaleform_GFx_AS3_Instances_fl_text_Font(void* apThis)
{
	Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_Scaleform_Pickable_Scaleform_GFx_AS3_Instances_fl_text_Font

// @f4 0x1423a8f40
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Text_All_2 {
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void* apThis);

void* Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Text_All_2(void* apThis)
{
	Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Text_All_2

// @f4 0x1423a8f60
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Text_All_3 {
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void* apThis);

void* Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Text_All_3(void* apThis)
{
	Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Text_All_3

// @f4 0x1423a8f80
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Text_All_4 {
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void* apThis);

void* Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Text_All_4(void* apThis)
{
	Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Text_All_4

// @f4 0x1423a8fa0
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Text_All_5 {
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void* apThis);

void* Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Text_All_5(void* apThis)
{
	Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Text_All_5

// @f4 0x1423a8fc0
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Text_All_6 {
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void* apThis);

void* Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Text_All_6(void* apThis)
{
	Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Text_All_6

// @f4 0x1423a8fe0
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Text_All_7 {
struct Object {
    void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object();
    Object* Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Text_All_7();
};

// Runs the shared set-up step on the object and returns the object.
Object* Object::Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Text_All_7()
{
    Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object();
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Text_All_7

// @f4 0x1423a9040
namespace ns_Scaleform_GFx_AS3_VM_ConstructBuiltinObject_AS3_Obj_Text_All {
void Scaleform_GFx_AS3_VM_constructBuiltinObject_AS3_All_2(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int, unsigned __int64);

unsigned __int64 Scaleform_GFx_AS3_VM_ConstructBuiltinObject_AS3_Obj_Text_All(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned int auiArg4, unsigned __int64 auiArg5)
{
	Scaleform_GFx_AS3_VM_constructBuiltinObject_AS3_All_2(auiArg0, auiArg1, auiArg2, auiArg3, (unsigned int)auiArg4, auiArg5);
	return auiArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_ConstructBuiltinObject_AS3_Obj_Text_All

// @f4 0x1423a90a0
namespace ns_Scaleform_GFx_AS3_Convert_AS3_Obj_Text_All {
// The key the lookup is performed with.  src: reasoned name
extern "C" char Scaleform_GFx_AS3_fl_text_StyleSheetTI[];

// Fills the result block.  src: reasoned name
extern "C" void Scaleform_GFx_AS3_Impl_CoerceInternal(void* self, void* key, void* result, void* argument);

// Destroy the result block's payload, for the two payload kinds.  src: reasoned name
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(void* result);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(void* result);

// A lookup result: a small flag word and two pointer-sized values.  src: reasoned name
struct Result {
    uint32_t m_uiFlags;   // 0x00
    uint32_t m_uiPad;     // 0x04
    uint64_t m_uValue8;   // 0x08
    uint64_t m_uValue10;  // 0x10
};

// Looks the argument up, hands its value to the caller and releases the payload
// unless it is one of the plain value kinds.  src: reasoned name
void Scaleform_GFx_AS3_Convert_AS3_Obj_Text_All(void* self, uint64_t* out, void* argument)
{
    Result result;
    result.m_uiFlags = 0;
    result.m_uValue8 = 0;

    Scaleform_GFx_AS3_Impl_CoerceInternal(self, Scaleform_GFx_AS3_fl_text_StyleSheetTI, &result, argument);

    *out = result.m_uValue10;

    int32_t flags = (int32_t)result.m_uiFlags;
    if ((flags & 0x1F) <= 9)
        return;

    uint32_t uflags = (uint32_t)flags;
    bool kind = (uflags >> 9) & 1;
    if (kind)
        Scaleform_GFx_AS3_Value_ReleaseWeakRef(&result);
    else
        Scaleform_GFx_AS3_Value_ReleaseInternal(&result);
}
}   // namespace ns_Scaleform_GFx_AS3_Convert_AS3_Obj_Text_All

// @f4 0x1423a9100
namespace ns_Scaleform_GFx_AS3_Convert_AS3_Obj_Text_All_2 {
struct Var
{
    uint32_t type;      // 0x00
    uint64_t value;     // 0x08
    uint64_t result;    // 0x10

    int8_t GetType() const { return (int8_t)(type & 0x1f); }
    bool IsHeap() const { return (type >> 9) & 1; }
};

void Scaleform_GFx_AS3_Impl_CoerceInternal(void* a, void* table, Var* out, void* c);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Var* v);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Var* v);
extern char Scaleform_GFx_AS3_fl_text_TextFormatTI;

void Scaleform_GFx_AS3_Convert_AS3_Obj_Text_All_2(void* a, uint64_t* dst, void* c)
{
    Var v;
    v.type = 0;
    v.value = 0;
    Scaleform_GFx_AS3_Impl_CoerceInternal(a, &Scaleform_GFx_AS3_fl_text_TextFormatTI, &v, c);
    *dst = v.result;
    if ((int)(v.type & 0x1f) > 9)
    {
        if (v.IsHeap()) Scaleform_GFx_AS3_Value_ReleaseWeakRef(&v); else Scaleform_GFx_AS3_Value_ReleaseInternal(&v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Convert_AS3_Obj_Text_All_2

// @f4 0x1423a9160
namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_AS3_Obj_Text_All {
struct GCObject;
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(GCObject* object) throw();

// A garbage-collected object: the low 22 bits of refCount count references, the high bits are collector flags.
struct GCObject {
    char header[0x20];
    uint32_t refCount;

    void AddRef() { refCount = (refCount + 1) & 0x8fbfffff; }
    void Release()
    {
        if ((refCount & 0x3fffff) == 0) {
            return;
        }
        --refCount;
        Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(this);
    }
};

// Strong pointer; a set low bit marks a pointer that holds no reference.
struct GCPtr {
    GCObject* object;

    GCPtr(const GCPtr& other) : object(other.object)
    {
        if (object) {
            object->AddRef();
        }
    }
    ~GCPtr()
    {
        if (object && !(reinterpret_cast<uintptr_t>(object) & 1)) {
            object->Release();
        }
    }
};

struct GCHolder;
extern void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(GCHolder* holder, GCObject* object) throw();

// src: reasoned name (holds a reference to the object across the call)
void GCHolder_Set(GCHolder* holder, const GCPtr& value)
{
    GCPtr held(value);
    Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(holder, held.object);
}
}   // namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_AS3_Obj_Text_All

// @f4 0x1423a91b0
namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_AS3_Obj_Text_All_2 {
struct GCObject;
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(GCObject* object) throw();

// A garbage-collected object: the low 22 bits of refCount count references, the high bits are collector flags.
struct GCObject {
    char header[0x20];
    uint32_t refCount;

    void AddRef() { refCount = (refCount + 1) & 0x8fbfffff; }
    void Release()
    {
        if ((refCount & 0x3fffff) == 0) {
            return;
        }
        --refCount;
        Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(this);
    }
};

// Strong pointer; a set low bit marks a pointer that holds no reference.
struct GCPtr {
    GCObject* object;

    GCPtr(const GCPtr& other) : object(other.object)
    {
        if (object) {
            object->AddRef();
        }
    }
    ~GCPtr()
    {
        if (object && !(reinterpret_cast<uintptr_t>(object) & 1)) {
            object->Release();
        }
    }
};

struct GCHolder;
extern void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(GCHolder* holder, GCObject* object) throw();

// src: reasoned name (holds a reference to the object across the call)
void GCHolder_Set(GCHolder* holder, const GCPtr& value)
{
    GCPtr held(value);
    Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(holder, held.object);
}
}   // namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_AS3_Obj_Text_All_2

// @f4 0x1423a9200
namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_AS3_Obj_Text_All_3 {
struct GCObject;
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(GCObject* object) throw();

// A garbage-collected object: the low 22 bits of refCount count references, the high bits are collector flags.
struct GCObject {
    char header[0x20];
    uint32_t refCount;

    void AddRef() { refCount = (refCount + 1) & 0x8fbfffff; }
    void Release()
    {
        if ((refCount & 0x3fffff) == 0) {
            return;
        }
        --refCount;
        Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(this);
    }
};

// Strong pointer; a set low bit marks a pointer that holds no reference.
struct GCPtr {
    GCObject* object;

    GCPtr(const GCPtr& other) : object(other.object)
    {
        if (object) {
            object->AddRef();
        }
    }
    ~GCPtr()
    {
        if (object && !(reinterpret_cast<uintptr_t>(object) & 1)) {
            object->Release();
        }
    }
};

struct GCHolder;
extern void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(GCHolder* holder, GCObject* object) throw();

// src: reasoned name (holds a reference to the object across the call)
void GCHolder_Set(GCHolder* holder, const GCPtr& value)
{
    GCPtr held(value);
    Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(holder, held.object);
}
}   // namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_AS3_Obj_Text_All_3

// @f4 0x1423a9320
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Text_All {
struct Entry {
    uint32_t flags;
    uint32_t field_04;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

const Entry* Scaleform_GFx_AS3_Value_GetUndefined();
void Scaleform_GFx_AS3_Value_AddRefInternal(const Entry* entry);
void Scaleform_GFx_AS3_Value_AddRefWeakRef(const Entry* entry);

// Copies the shared entry into the object, then dispatches on its flags.
Entry* Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Text_All(Entry* object) {
    const Entry* source = Scaleform_GFx_AS3_Value_GetUndefined();
    uint64_t field_08 = source->field_08;
    uint32_t flags = source->flags;
    object->field_08 = field_08;
    uint64_t field_10 = source->field_10;
    object->flags = flags;
    object->field_10 = field_10;
    object->field_18 = source->field_18;
    if (static_cast<int>(flags & 0x1f) > 9) {
        if (static_cast<uint8_t>(flags >> 9) & 1) {
            Scaleform_GFx_AS3_Value_AddRefWeakRef(source);
        } else {
            Scaleform_GFx_AS3_Value_AddRefInternal(source);
        }
    }
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Text_All

// @f4 0x1423a93a0
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Text_All_2 {
struct Entry {
    uint32_t flags;
    uint32_t field_04;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

const Entry* Scaleform_GFx_AS3_Value_GetUndefined();
void Scaleform_GFx_AS3_Value_AddRefInternal(const Entry* entry);
void Scaleform_GFx_AS3_Value_AddRefWeakRef(const Entry* entry);

// Copies the shared entry into the object, then dispatches on its flags.
Entry* Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Text_All_2(Entry* object) {
    const Entry* source = Scaleform_GFx_AS3_Value_GetUndefined();
    uint64_t field_08 = source->field_08;
    uint32_t flags = source->flags;
    object->field_08 = field_08;
    uint64_t field_10 = source->field_10;
    object->flags = flags;
    object->field_10 = field_10;
    object->field_18 = source->field_18;
    if (static_cast<int>(flags & 0x1f) > 9) {
        if (static_cast<uint8_t>(flags >> 9) & 1) {
            Scaleform_GFx_AS3_Value_AddRefWeakRef(source);
        } else {
            Scaleform_GFx_AS3_Value_AddRefInternal(source);
        }
    }
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Text_All_2

// @f4 0x1423a9820
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Text_All_3 {
struct Entry {
    uint32_t flags;
    uint32_t field_04;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

const Entry* Scaleform_GFx_AS3_Value_GetUndefined();
void Scaleform_GFx_AS3_Value_AddRefInternal(const Entry* entry);
void Scaleform_GFx_AS3_Value_AddRefWeakRef(const Entry* entry);

// Copies the shared entry into the object, then dispatches on its flags.
Entry* Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Text_All_3(Entry* object) {
    const Entry* source = Scaleform_GFx_AS3_Value_GetUndefined();
    uint64_t field_08 = source->field_08;
    uint32_t flags = source->flags;
    object->field_08 = field_08;
    uint64_t field_10 = source->field_10;
    object->flags = flags;
    object->field_10 = field_10;
    object->field_18 = source->field_18;
    if (static_cast<int>(flags & 0x1f) > 9) {
        if (static_cast<uint8_t>(flags >> 9) & 1) {
            Scaleform_GFx_AS3_Value_AddRefWeakRef(source);
        } else {
            Scaleform_GFx_AS3_Value_AddRefInternal(source);
        }
    }
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Text_All_3

// @f4 0x1423a9880
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Text_All_4 {
struct Entry {
    uint32_t flags;
    uint32_t field_04;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

const Entry* Scaleform_GFx_AS3_Value_GetUndefined();
void Scaleform_GFx_AS3_Value_AddRefInternal(const Entry* entry);
void Scaleform_GFx_AS3_Value_AddRefWeakRef(const Entry* entry);

// Copies the shared entry into the object, then dispatches on its flags.
Entry* Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Text_All_4(Entry* object) {
    const Entry* source = Scaleform_GFx_AS3_Value_GetUndefined();
    uint64_t field_08 = source->field_08;
    uint32_t flags = source->flags;
    object->field_08 = field_08;
    uint64_t field_10 = source->field_10;
    object->flags = flags;
    object->field_10 = field_10;
    object->field_18 = source->field_18;
    if (static_cast<int>(flags & 0x1f) > 9) {
        if (static_cast<uint8_t>(flags >> 9) & 1) {
            Scaleform_GFx_AS3_Value_AddRefWeakRef(source);
        } else {
            Scaleform_GFx_AS3_Value_AddRefInternal(source);
        }
    }
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Text_All_4

// @f4 0x1423a98e0
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Text_All_5 {
struct Entry {
    uint32_t flags;
    uint32_t field_04;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

const Entry* Scaleform_GFx_AS3_Value_GetUndefined();
void Scaleform_GFx_AS3_Value_AddRefInternal(const Entry* entry);
void Scaleform_GFx_AS3_Value_AddRefWeakRef(const Entry* entry);

// Copies the shared entry into the object, then dispatches on its flags.
Entry* Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Text_All_5(Entry* object) {
    const Entry* source = Scaleform_GFx_AS3_Value_GetUndefined();
    uint64_t field_08 = source->field_08;
    uint32_t flags = source->flags;
    object->field_08 = field_08;
    uint64_t field_10 = source->field_10;
    object->flags = flags;
    object->field_10 = field_10;
    object->field_18 = source->field_18;
    if (static_cast<int>(flags & 0x1f) > 9) {
        if (static_cast<uint8_t>(flags >> 9) & 1) {
            Scaleform_GFx_AS3_Value_AddRefWeakRef(source);
        } else {
            Scaleform_GFx_AS3_Value_AddRefInternal(source);
        }
    }
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Text_All_5

// @f4 0x1423a9940
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Text_All_6 {
struct Entry {
    uint32_t flags;
    uint32_t field_04;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

const Entry* Scaleform_GFx_AS3_Value_GetUndefined();
void Scaleform_GFx_AS3_Value_AddRefInternal(const Entry* entry);
void Scaleform_GFx_AS3_Value_AddRefWeakRef(const Entry* entry);

// Copies the shared entry into the object, then dispatches on its flags.
Entry* Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Text_All_6(Entry* object) {
    const Entry* source = Scaleform_GFx_AS3_Value_GetUndefined();
    uint64_t field_08 = source->field_08;
    uint32_t flags = source->flags;
    object->field_08 = field_08;
    uint64_t field_10 = source->field_10;
    object->flags = flags;
    object->field_10 = field_10;
    object->field_18 = source->field_18;
    if (static_cast<int>(flags & 0x1f) > 9) {
        if (static_cast<uint8_t>(flags >> 9) & 1) {
            Scaleform_GFx_AS3_Value_AddRefWeakRef(source);
        } else {
            Scaleform_GFx_AS3_Value_AddRefInternal(source);
        }
    }
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Text_All_6

// @f4 0x1423a99a0
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Text_All_7 {
struct Entry {
    uint32_t flags;
    uint32_t field_04;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

const Entry* Scaleform_GFx_AS3_Value_GetUndefined();
void Scaleform_GFx_AS3_Value_AddRefInternal(const Entry* entry);
void Scaleform_GFx_AS3_Value_AddRefWeakRef(const Entry* entry);

// Copies the shared entry into the object, then dispatches on its flags.
Entry* Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Text_All_7(Entry* object) {
    const Entry* source = Scaleform_GFx_AS3_Value_GetUndefined();
    uint64_t field_08 = source->field_08;
    uint32_t flags = source->flags;
    object->field_08 = field_08;
    uint64_t field_10 = source->field_10;
    object->flags = flags;
    object->field_10 = field_10;
    object->field_18 = source->field_18;
    if (static_cast<int>(flags & 0x1f) > 9) {
        if (static_cast<uint8_t>(flags >> 9) & 1) {
            Scaleform_GFx_AS3_Value_AddRefWeakRef(source);
        } else {
            Scaleform_GFx_AS3_Value_AddRefInternal(source);
        }
    }
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Text_All_7

// @f4 0x1423a9a00
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Text_All_8 {
struct Value_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Text_All_8
{
    uint32_t type;      // 0x00
    uint32_t pad;
    uint64_t a;         // 0x08
    uint64_t b;         // 0x10
    uint64_t c;         // 0x18

    Value_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Text_All_8* Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Text_All_8();
};

Value_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Text_All_8* Scaleform_GFx_AS3_Value_GetUndefined(Value_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Text_All_8* self);
void Scaleform_GFx_AS3_Value_AddRefInternal(Value_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Text_All_8* v);
void Scaleform_GFx_AS3_Value_AddRefWeakRef(Value_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Text_All_8* v);

static char TypeOf(uint32_t t) { return t & 0x1f; }
Value_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Text_All_8* Value_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Text_All_8::Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Text_All_8()
{
    Value_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Text_All_8* src = Scaleform_GFx_AS3_Value_GetUndefined(this);
    uint64_t av = src->a;
    uint32_t t = src->type;
    a = av;
    uint64_t bv = src->b;
    type = t;
    b = bv;
    c = src->c;
    unsigned k = t & 0x1f;
    if ((int)k > 9)
    {
        bool owned = (t >> 9) & 1;
        if (owned)
            Scaleform_GFx_AS3_Value_AddRefWeakRef(src);
        else
            Scaleform_GFx_AS3_Value_AddRefInternal(src);
    }
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Text_All_8

// @f4 0x1423a9a60
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Text_All_9 {
struct Entry {
    uint32_t flags;
    uint32_t field_04;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

const Entry* Scaleform_GFx_AS3_Value_GetUndefined();
void Scaleform_GFx_AS3_Value_AddRefInternal(const Entry* entry);
void Scaleform_GFx_AS3_Value_AddRefWeakRef(const Entry* entry);

// Copies the shared entry into the object, then dispatches on its flags.
Entry* Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Text_All_9(Entry* object) {
    const Entry* source = Scaleform_GFx_AS3_Value_GetUndefined();
    uint64_t field_08 = source->field_08;
    uint32_t flags = source->flags;
    object->field_08 = field_08;
    uint64_t field_10 = source->field_10;
    object->flags = flags;
    object->field_10 = field_10;
    object->field_18 = source->field_18;
    if (static_cast<int>(flags & 0x1f) > 9) {
        if (static_cast<uint8_t>(flags >> 9) & 1) {
            Scaleform_GFx_AS3_Value_AddRefWeakRef(source);
        } else {
            Scaleform_GFx_AS3_Value_AddRefInternal(source);
        }
    }
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Text_All_9

// @f4 0x1423a9ac0
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Text_All_10 {
struct Entry {
    uint32_t flags;
    uint32_t field_04;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

const Entry* Scaleform_GFx_AS3_Value_GetUndefined();
void Scaleform_GFx_AS3_Value_AddRefInternal(const Entry* entry);
void Scaleform_GFx_AS3_Value_AddRefWeakRef(const Entry* entry);

// Copies the shared entry into the object, then dispatches on its flags.
Entry* Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Text_All_10(Entry* object) {
    const Entry* source = Scaleform_GFx_AS3_Value_GetUndefined();
    uint64_t field_08 = source->field_08;
    uint32_t flags = source->flags;
    object->field_08 = field_08;
    uint64_t field_10 = source->field_10;
    object->flags = flags;
    object->field_10 = field_10;
    object->field_18 = source->field_18;
    if (static_cast<int>(flags & 0x1f) > 9) {
        if (static_cast<uint8_t>(flags >> 9) & 1) {
            Scaleform_GFx_AS3_Value_AddRefWeakRef(source);
        } else {
            Scaleform_GFx_AS3_Value_AddRefInternal(source);
        }
    }
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Text_All_10

// @f4 0x1423a9b20
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Text_All_11 {
struct Entry {
    uint32_t flags;
    uint32_t field_04;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

const Entry* Scaleform_GFx_AS3_Value_GetUndefined();
void Scaleform_GFx_AS3_Value_AddRefInternal(const Entry* entry);
void Scaleform_GFx_AS3_Value_AddRefWeakRef(const Entry* entry);

// Copies the shared entry into the object, then dispatches on its flags.
Entry* Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Text_All_11(Entry* object) {
    const Entry* source = Scaleform_GFx_AS3_Value_GetUndefined();
    uint64_t field_08 = source->field_08;
    uint32_t flags = source->flags;
    object->field_08 = field_08;
    uint64_t field_10 = source->field_10;
    object->flags = flags;
    object->field_10 = field_10;
    object->field_18 = source->field_18;
    if (static_cast<int>(flags & 0x1f) > 9) {
        if (static_cast<uint8_t>(flags >> 9) & 1) {
            Scaleform_GFx_AS3_Value_AddRefWeakRef(source);
        } else {
            Scaleform_GFx_AS3_Value_AddRefInternal(source);
        }
    }
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Text_All_11

// @f4 0x1423a9b80
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Text_All_12 {
struct Entry {
    uint32_t flags;
    uint32_t field_04;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

const Entry* Scaleform_GFx_AS3_Value_GetUndefined();
void Scaleform_GFx_AS3_Value_AddRefInternal(const Entry* entry);
void Scaleform_GFx_AS3_Value_AddRefWeakRef(const Entry* entry);

// Copies the shared entry into the object, then dispatches on its flags.
Entry* Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Text_All_12(Entry* object) {
    const Entry* source = Scaleform_GFx_AS3_Value_GetUndefined();
    uint64_t field_08 = source->field_08;
    uint32_t flags = source->flags;
    object->field_08 = field_08;
    uint64_t field_10 = source->field_10;
    object->flags = flags;
    object->field_10 = field_10;
    object->field_18 = source->field_18;
    if (static_cast<int>(flags & 0x1f) > 9) {
        if (static_cast<uint8_t>(flags >> 9) & 1) {
            Scaleform_GFx_AS3_Value_AddRefWeakRef(source);
        } else {
            Scaleform_GFx_AS3_Value_AddRefInternal(source);
        }
    }
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Text_All_12

// @f4 0x1423a9c10
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Text_All_13 {
struct Entry {
    uint32_t flags;
    uint32_t field_04;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

const Entry* Scaleform_GFx_AS3_Value_GetUndefined();
void Scaleform_GFx_AS3_Value_AddRefInternal(const Entry* entry);
void Scaleform_GFx_AS3_Value_AddRefWeakRef(const Entry* entry);

// Copies the shared entry into the object, then dispatches on its flags.
Entry* Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Text_All_13(Entry* object) {
    const Entry* source = Scaleform_GFx_AS3_Value_GetUndefined();
    uint64_t field_08 = source->field_08;
    uint32_t flags = source->flags;
    object->field_08 = field_08;
    uint64_t field_10 = source->field_10;
    object->flags = flags;
    object->field_10 = field_10;
    object->field_18 = source->field_18;
    if (static_cast<int>(flags & 0x1f) > 9) {
        if (static_cast<uint8_t>(flags >> 9) & 1) {
            Scaleform_GFx_AS3_Value_AddRefWeakRef(source);
        } else {
            Scaleform_GFx_AS3_Value_AddRefInternal(source);
        }
    }
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Text_All_13

// @f4 0x1423a9cb0
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Text_All_14 {
struct Entry {
    uint32_t flags;
    uint32_t field_04;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

const Entry* Scaleform_GFx_AS3_Value_GetUndefined();
void Scaleform_GFx_AS3_Value_AddRefInternal(const Entry* entry);
void Scaleform_GFx_AS3_Value_AddRefWeakRef(const Entry* entry);

// Copies the shared entry into the object, then dispatches on its flags.
Entry* Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Text_All_14(Entry* object) {
    const Entry* source = Scaleform_GFx_AS3_Value_GetUndefined();
    uint64_t field_08 = source->field_08;
    uint32_t flags = source->flags;
    object->field_08 = field_08;
    uint64_t field_10 = source->field_10;
    object->flags = flags;
    object->field_10 = field_10;
    object->field_18 = source->field_18;
    if (static_cast<int>(flags & 0x1f) > 9) {
        if (static_cast<uint8_t>(flags >> 9) & 1) {
            Scaleform_GFx_AS3_Value_AddRefWeakRef(source);
        } else {
            Scaleform_GFx_AS3_Value_AddRefInternal(source);
        }
    }
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Text_All_14

// @f4 0x1423a9d10
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Text_All_15 {
struct Entry {
    uint32_t flags;
    uint32_t field_04;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

const Entry* Scaleform_GFx_AS3_Value_GetUndefined();
void Scaleform_GFx_AS3_Value_AddRefInternal(const Entry* entry);
void Scaleform_GFx_AS3_Value_AddRefWeakRef(const Entry* entry);

// Copies the shared entry into the object, then dispatches on its flags.
Entry* Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Text_All_15(Entry* object) {
    const Entry* source = Scaleform_GFx_AS3_Value_GetUndefined();
    uint64_t field_08 = source->field_08;
    uint32_t flags = source->flags;
    object->field_08 = field_08;
    uint64_t field_10 = source->field_10;
    object->flags = flags;
    object->field_10 = field_10;
    object->field_18 = source->field_18;
    if (static_cast<int>(flags & 0x1f) > 9) {
        if (static_cast<uint8_t>(flags >> 9) & 1) {
            Scaleform_GFx_AS3_Value_AddRefWeakRef(source);
        } else {
            Scaleform_GFx_AS3_Value_AddRefInternal(source);
        }
    }
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Text_All_15

// @f4 0x1423a9ea0
namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Text_All {
// Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Text_All: a sort entry point: passes the range and the (empty) comparison object on to Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less {
};

void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void* a_first, void* a_last, Less a_pred);

void Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Text_All(void* a_first, void* a_last, Less a_pred)
{
    Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(a_first, a_last, a_pred);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Text_All

// @f4 0x1423a9eb0
namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_text_Font {
// Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_text_Font: a sort entry point: passes the range and the (empty) comparison object on to Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less {
};

void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void* a_first, void* a_last, Less a_pred);

void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_text_Font(void* a_first, void* a_last, Less a_pred)
{
    Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(a_first, a_last, a_pred);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_text_Font

// @f4 0x1423a9ec0
namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Text_All_2 {
// Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Text_All_2: a sort entry point: passes the range and the (empty) comparison object on to Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less {
};

void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void* a_first, void* a_last, Less a_pred);

void Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Text_All_2(void* a_first, void* a_last, Less a_pred)
{
    Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(a_first, a_last, a_pred);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Text_All_2

// @f4 0x1423a9ed0
namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Text_All_3 {
// Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Text_All_3: a sort entry point: passes the range and the (empty) comparison object on to Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less {
};

void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void* a_first, void* a_last, Less a_pred);

void Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Text_All_3(void* a_first, void* a_last, Less a_pred)
{
    Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(a_first, a_last, a_pred);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Text_All_3

// @f4 0x1423a9ee0
namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Text_All_4 {
// Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Text_All_4: a sort entry point: passes the range and the (empty) comparison object on to Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less {
};

void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void* a_first, void* a_last, Less a_pred);

void Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Text_All_4(void* a_first, void* a_last, Less a_pred)
{
    Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(a_first, a_last, a_pred);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Text_All_4

// @f4 0x1423a9ef0
namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Text_All_5 {
// Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Text_All_5: a sort entry point: passes the range and the (empty) comparison object on to Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less {
};

void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void* a_first, void* a_last, Less a_pred);

void Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Text_All_5(void* a_first, void* a_last, Less a_pred)
{
    Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(a_first, a_last, a_pred);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Text_All_5

// @f4 0x1423a9f00
namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Text_All_6 {
// Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Text_All_6: a sort entry point: passes the range and the (empty) comparison object on to Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less {
};

void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void* a_first, void* a_last, Less a_pred);

void Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Text_All_6(void* a_first, void* a_last, Less a_pred)
{
    Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(a_first, a_last, a_pred);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Text_All_6

// @f4 0x1423a9f10
namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Text_All_7 {
// Stores a handle's payload pointer together with the value that goes with it.
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void* handle, void* value);

// The pointer a payload record carries; such a record is passed whole.
struct HandlePayload
{
    void* pointer;  // 0x00
};

// Rebinds a handle to the payload record and value it is given.
void Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Text_All_7(HandlePayload payload, void* value)
{
    Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(payload.pointer, value);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Text_All_7

// @f4 0x1423a9f20
namespace ns_Scaleform_GFx_AS3_ReadArg_Scaleform_GFx_AS3_Instances_fl_text_StyleSheet {
struct Result {
    uint32_t flags;    // +0x00
    uint32_t pad_04;
    void* field_08;    // +0x08
    void* field_10;    // +0x10
}; // sizeof 0x18

extern void Scaleform_GFx_AS3_Impl_CoerceInternal(void* a, void* descriptor, Result* out, uint64_t key);
extern void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Result* r);
extern void Scaleform_GFx_AS3_Value_ReleaseInternal(Result* r);
extern char Scaleform_GFx_AS3_fl_text_StyleSheetTI;

void Scaleform_GFx_AS3_ReadArg_Scaleform_GFx_AS3_Instances_fl_text_StyleSheet(void* a, uint32_t b, void** c, uint32_t d, uint64_t e)
{
    if (d <= b)
        return;

    Result result;
    result.flags = 0;
    result.field_08 = 0;
    Scaleform_GFx_AS3_Impl_CoerceInternal(a, &Scaleform_GFx_AS3_fl_text_StyleSheetTI, &result, e + ((uint64_t)b << 5));

    *c = result.field_10;

    uint32_t flags = result.flags;
    int kind = flags & 0x1f;
    if (kind > 9) {
        if (((uint8_t)(flags >> 9) & 1) != 0)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(&result);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(&result);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ReadArg_Scaleform_GFx_AS3_Instances_fl_text_StyleSheet

// @f4 0x1423a9f90
namespace ns_Scaleform_GFx_AS3_ReadArg_Scaleform_GFx_AS3_Instances_fl_text_TextFormat {

struct Result {
    uint32_t flags;    // +0x00
    uint32_t pad_04;
    void* field_08;    // +0x08
    void* field_10;    // +0x10
}; // sizeof 0x18

extern void Scaleform_GFx_AS3_Impl_CoerceInternal(void* a, void* descriptor, Result* out, uint64_t key);
extern void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Result* r);
extern void Scaleform_GFx_AS3_Value_ReleaseInternal(Result* r);
extern char Scaleform_GFx_AS3_fl_text_TextFormatTI;

void Scaleform_GFx_AS3_ReadArg_Scaleform_GFx_AS3_Instances_fl_text_TextFormat(void* a, uint32_t b, void** c, uint32_t d, uint64_t e)
{
    if (d <= b)
        return;

    Result result;
    result.flags = 0;
    result.field_08 = 0;
    Scaleform_GFx_AS3_Impl_CoerceInternal(a, &Scaleform_GFx_AS3_fl_text_TextFormatTI, &result, e + ((uint64_t)b << 5));

    *c = result.field_10;

    uint32_t flags = result.flags;
    int kind = flags & 0x1f;
    if (kind > 9) {
        if (((uint8_t)(flags >> 9) & 1) != 0)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(&result);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(&result);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ReadArg_Scaleform_GFx_AS3_Instances_fl_text_TextFormat

// @f4 0x1423aa0b0
namespace ns_Scaleform_GFx_AS3_Impl_Coerce_ctor_AS3_Obj_Text_All {
// Reads a named weak-handle variant member into an output slot; the temporary variant releases its value on scope exit.

struct Variant;
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Variant* v) throw();
void Scaleform_GFx_AS3_Value_ReleaseInternal(Variant* v) throw();

struct Variant
{
    unsigned int type;
    unsigned __int64 data;
    unsigned __int64 aux;

    Variant() : type(0), data(0) {}
    ~Variant()
    {
        const unsigned int flags = type;
        if ((int)(flags & 0x1F) > 9)
        {
            if ((char)(flags >> 9) & 1)
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }
};

extern const char Scaleform_GFx_AS3_fl_text_StyleSheetTI[];
void Scaleform_GFx_AS3_Impl_CoerceInternal(void* source, const char* name, Variant* out) throw();

void* Scaleform_GFx_AS3_Impl_Coerce_ctor_AS3_Obj_Text_All(void* self, void* source, unsigned __int64* out)
{
    Variant value;
    Scaleform_GFx_AS3_Impl_CoerceInternal(source, Scaleform_GFx_AS3_fl_text_StyleSheetTI, &value);
    *out = value.aux;
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_Coerce_ctor_AS3_Obj_Text_All

// @f4 0x1423aa130
namespace ns_Scaleform_GFx_AS3_Impl_Coerce_ctor_AS3_Obj_Text_All_2 {
// Reads a named weak-handle variant member into an output slot; the temporary variant releases its value on scope exit.

struct Variant;
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Variant* v) throw();
void Scaleform_GFx_AS3_Value_ReleaseInternal(Variant* v) throw();

struct Variant
{
    unsigned int type;
    unsigned __int64 data;
    unsigned __int64 aux;

    Variant() : type(0), data(0) {}
    ~Variant()
    {
        const unsigned int flags = type;
        if ((int)(flags & 0x1F) > 9)
        {
            if ((char)(flags >> 9) & 1)
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }
};

extern const char Scaleform_GFx_AS3_fl_text_TextFormatTI[];
void Scaleform_GFx_AS3_Impl_CoerceInternal(void* source, const char* name, Variant* out) throw();

void* Scaleform_GFx_AS3_Impl_Coerce_ctor_AS3_Obj_Text_All_2(void* self, void* source, unsigned __int64* out)
{
    Variant value;
    Scaleform_GFx_AS3_Impl_CoerceInternal(source, Scaleform_GFx_AS3_fl_text_TextFormatTI, &value);
    *out = value.aux;
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_Coerce_ctor_AS3_Obj_Text_All_2

// @f4 0x1423aa210
namespace ns_Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_AS3_Obj_Text_All {
// Forwards a tagged handle to a setter, then releases the by-value handle.

struct HandleEntry
{
    void* vtable;
    void* owner;
    void* data;
    unsigned long long flags;
    unsigned int refCount;
};

void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(void* target, HandleEntry* entry) throw();
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(HandleEntry* entry);

struct TaggedHandle
{
    HandleEntry* entry;

    TaggedHandle(const TaggedHandle& other) : entry(other.entry) {}

    ~TaggedHandle()
    {
        HandleEntry* current = entry;
        if (current) {
            if ((unsigned long long)current & 1) {
                entry = (HandleEntry*)((char*)current - 1);
            } else {
                unsigned int count = current->refCount;
                if (count & 0x3FFFFF) {
                    current->refCount = count - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(current);
                }
            }
        }
    }
};

struct HandleSink
{
    HandleSink* Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_AS3_Obj_Text_All(void* target, TaggedHandle handle);
};

HandleSink* HandleSink::Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_AS3_Obj_Text_All(void* target, TaggedHandle handle)
{
    Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(target, handle.entry);
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_AS3_Obj_Text_All

// @f4 0x1423aa280
namespace ns_Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_AS3_Obj_Text_All_2 {
struct GcObject
{
    void* dispatch;
    uintptr_t collectorAndFlags;
    GcObject* next;
    GcObject* previous;
    uint32_t referenceState;
};

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(GcObject* object);

struct ObjectReference
{
    uintptr_t taggedObject;

    void Release()
    {
        if (taggedObject)
        {
            if (taggedObject & 1)
            {
                taggedObject -= 1;
            }
            else
            {
                GcObject* object = reinterpret_cast<GcObject*>(taggedObject);
                uint32_t state = object->referenceState;
                if (state & 0x3fffff)
                {
                    object->referenceState = state - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(object);
                }
            }
        }
    }
};

struct ScriptValue;
struct NativeCall;
void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(ScriptValue* result, ObjectReference object);

NativeCall* Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_AS3_Obj_Text_All_2(NativeCall* call, ScriptValue* result, ObjectReference* object)
{
    Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(result, *object);
    object->Release();
    return call;
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_AS3_Obj_Text_All_2

// @f4 0x1423aa2f0
namespace ns_Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_AS3_Obj_Text_All_3 {
// Forwards a tagged handle to a setter, then releases the by-value handle.

struct HandleEntry
{
    void* vtable;
    void* owner;
    void* data;
    unsigned long long flags;
    unsigned int refCount;
};

void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(void* target, HandleEntry* entry) throw();
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(HandleEntry* entry);

struct TaggedHandle
{
    HandleEntry* entry;

    TaggedHandle(const TaggedHandle& other) : entry(other.entry) {}

    ~TaggedHandle()
    {
        HandleEntry* current = entry;
        if (current) {
            if ((unsigned long long)current & 1) {
                entry = (HandleEntry*)((char*)current - 1);
            } else {
                unsigned int count = current->refCount;
                if (count & 0x3FFFFF) {
                    current->refCount = count - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(current);
                }
            }
        }
    }
};

struct HandleSink
{
    HandleSink* Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_AS3_Obj_Text_All_3(void* target, TaggedHandle handle);
};

HandleSink* HandleSink::Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_AS3_Obj_Text_All_3(void* target, TaggedHandle handle)
{
    Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(target, handle.entry);
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_AS3_Obj_Text_All_3

// @f4 0x1423aa680
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Text_All {
// Generic stand-in layouts: a three-word record and a small result filled by a callee.
struct Record {
    uint64_t first;
    uint64_t second;
    uint64_t third;
};

struct Result {
    int flags;
    uint32_t field_0x04;
    uint64_t key;
    uint64_t value;
};

extern char Scaleform_GFx_AS3_fl_ClassTI;
void Scaleform_GFx_AS3_Impl_CoerceInternal(uint64_t first, void* table, Result* result, uint64_t extra);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Result* result);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Result* result);

// Fills the record from its arguments; when the flag is set, asks a callee for a result and
// reports it through the second callee when its low flag bits are high.
Record* Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Text_All(Record* self, uint64_t first, uint64_t second, int flag, uint64_t extra, uint64_t* source) {
    self->first = first;
    self->second = second;
    self->third = *source;
    if (flag != 0) {
        Result result;
        result.flags = 0;
        result.key = 0;
        Scaleform_GFx_AS3_Impl_CoerceInternal(first, &Scaleform_GFx_AS3_fl_ClassTI, &result, extra);
        self->third = result.value;
        if ((result.flags & 0x1f) > 9) {
            const bool reported = ((static_cast<uint32_t>(result.flags) >> 9) & 1) != 0;
            if (reported) {
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(&result);
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(&result);
            }
        }
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Text_All

// @f4 0x1423aa710
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Text_All_2 {
// Generic stand-in layouts: a three-word record and a small result filled by a callee.
struct Record {
    uint64_t first;
    uint64_t second;
    uint64_t third;
};

struct Result {
    int flags;
    uint32_t field_0x04;
    uint64_t key;
    uint64_t value;
};

extern char Scaleform_GFx_AS3_fl_text_StyleSheetTI;
void Scaleform_GFx_AS3_Impl_CoerceInternal(uint64_t first, void* table, Result* result, uint64_t extra);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Result* result);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Result* result);

// Fills the record from its arguments; when the flag is set, asks a callee for a result and
// reports it through the second callee when its low flag bits are high.
Record* Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Text_All_2(Record* self, uint64_t first, uint64_t second, int flag, uint64_t extra, uint64_t* source) {
    self->first = first;
    self->second = second;
    self->third = *source;
    if (flag != 0) {
        Result result;
        result.flags = 0;
        result.key = 0;
        Scaleform_GFx_AS3_Impl_CoerceInternal(first, &Scaleform_GFx_AS3_fl_text_StyleSheetTI, &result, extra);
        self->third = result.value;
        if ((result.flags & 0x1f) > 9) {
            const bool reported = ((static_cast<uint32_t>(result.flags) >> 9) & 1) != 0;
            if (reported) {
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(&result);
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(&result);
            }
        }
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Text_All_2

// @f4 0x1423aa7a0
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Text_All_3 {
// Generic stand-in layouts: a three-word record and a small result filled by a callee.
struct Record {
    uint64_t first;
    uint64_t second;
    uint64_t third;
};

struct Result {
    int flags;
    uint32_t field_0x04;
    uint64_t key;
    uint64_t value;
};

extern char Scaleform_GFx_AS3_fl_text_TextFormatTI;
void Scaleform_GFx_AS3_Impl_CoerceInternal(uint64_t first, void* table, Result* result, uint64_t extra);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Result* result);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Result* result);

// Fills the record from its arguments; when the flag is set, asks a callee for a result and
// reports it through the second callee when its low flag bits are high.
Record* Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Text_All_3(Record* self, uint64_t first, uint64_t second, int flag, uint64_t extra, uint64_t* source) {
    self->first = first;
    self->second = second;
    self->third = *source;
    if (flag != 0) {
        Result result;
        result.flags = 0;
        result.key = 0;
        Scaleform_GFx_AS3_Impl_CoerceInternal(first, &Scaleform_GFx_AS3_fl_text_TextFormatTI, &result, extra);
        self->third = result.value;
        if ((result.flags & 0x1f) > 9) {
            const bool reported = ((static_cast<uint32_t>(result.flags) >> 9) & 1) != 0;
            if (reported) {
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(&result);
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(&result);
            }
        }
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Text_All_3

// @f4 0x1423aa830
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Text_All_4 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// The result of a value conversion.  src: modding community (Buffout 4 PDB)
class CheckResult {
public:
    CheckResult(bool ok) : result(ok) {}  // src: reasoned (returned through a hidden pointer, so it has a constructor)

    bool result;
};

// An ActionScript 3 value.  src: modding community (Buffout 4 PDB)
class Value {
public:
    Value() : flags(0), bonus(0) {}  // src: reasoned (undefined: kind 0)

    ~Value()
    {
        if (IsRefCounted()) {
            Release();
        }
    }

    bool IsRefCounted() const { return static_cast<KindType>(flags & kKindMask) > kThunkClosure; }
    bool IsWeakRef() const { return (flags & kWeakRef) != 0; }

    void Release()
    {
        if (IsWeakRef()) {
            Scaleform_GFx_AS3_Value_ReleaseWeakRef();
        } else {
            Scaleform_GFx_AS3_Value_ReleaseInternal();
        }
    }

    // Scaleform::GFx::AS3::Value::ReleaseWeakRef  // src: modding community (Buffout 4 PDB)
    void Scaleform_GFx_AS3_Value_ReleaseWeakRef();
    // Scaleform::GFx::AS3::Value::ReleaseInternal  // src: modding community (Buffout 4 PDB)
    void Scaleform_GFx_AS3_Value_ReleaseInternal();
    // Scaleform::GFx::AS3::Value::Convert2Boolean  // src: modding community (Buffout 4 PDB)
    bool Scaleform_GFx_AS3_Value_Convert2Boolean() const;

    void* GetObject() const { return value.VObj; }

    // The value's kind: the low five bits of flags.  src: reasoned (int is kind 2)
    enum { kKindMask = 0x1F, kWeakRef = 0x200 };
    // src: reasoned (9 is the last kind without a counted object)
    enum KindType { kThunkClosure = 9 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    uint32_t flags;  // src: reasoned (the value is at +0x10)
    void* bonus;
    VU value;
};

// The ActionScript 3 virtual machine.  src: RTTI
class VM {
public:
    bool IsException() const { return exceptionPending; }

    uint8_t pad000[0xA8];
    bool exceptionPending;  // src: reasoned (tested before the call)
};

// The type of an ActionScript 3 class.  src: modding community (Buffout 4 PDB)
class TypeInfo;

namespace Impl {
// Scaleform::GFx::AS3::Impl::CoerceInternal  // src: modding community (Buffout 4 PDB)
void Scaleform_GFx_AS3_Impl_CoerceInternal(VM& vm, TypeInfo& type, Value& result, Value& value);
}

namespace Instances {
namespace fl {
class Array;
}
}

// A counted pointer to a script object.  src: modding community (Buffout 4 PDB)
template <class T>
class SPtr {
public:
    SPtr() : pObject(0) {}

    T* pObject;
};

// The default values of a method's arguments.  src: modding community (Buffout 4 PDB)
template <class A0>
struct DefArgs1 {
    A0 a0;
};

template <class A0, class A1>
struct DefArgs2 : DefArgs1<A0> {
    A1 a1;
};

template <class A0, class A1, class A2>
struct DefArgs3 : DefArgs2<A0, A1> {
    A2 a2;
};

// A bool argument: Value::Convert2Boolean.  src: modding community (Buffout 4 PDB)
inline void Unbox(VM& vm, Value& value, bool& out)
{
    out = value.Scaleform_GFx_AS3_Value_Convert2Boolean();
}

// The script result of a native method and the native value it is set from.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result), r() {}

    VM& vm;
    Value& result;
    R r;
};

// A method that sets the script result itself.  src: modding community (Buffout 4 PDB)
template <>
struct UnboxArgV0<Value> {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result) {}

    VM& vm;
    Value& result;
};

// The arguments of a one-argument method: argv[0] when there is one, else the default.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 : UnboxArgV0<R> {
    UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs1<A0>& defaults)
        : UnboxArgV0<R>(vm, result), a0(defaults.a0)
    {
        if (argc > 0) {
            Unbox(vm, argv[0], a0);
        }
    }

    A0 a0;
};

// The arguments of a two-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0, class A1>
struct UnboxArgV2 : UnboxArgV1<R, A0> {
    UnboxArgV2(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs2<A0, A1>& defaults)
        : UnboxArgV1<R, A0>(vm, result, argc, argv, defaults), a1(defaults.a1)
    {
        if (!vm.IsException() && argc > 1) {
            Unbox(vm, argv[1], a1);
        }
    }

    A1 a1;
};

// The arguments of a three-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0, class A1, class A2>
struct UnboxArgV3 : UnboxArgV2<R, A0, A1> {
    UnboxArgV3(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs3<A0, A1, A2>& defaults)
        : UnboxArgV2<R, A0, A1>(vm, result, argc, argv, defaults), a2(defaults.a2)
    {
        if (!vm.IsException() && argc > 2) {
            Unbox(vm, argv[2], a2);
        }
    }

    A2 a2;
};

// The holder's constructor.  src: modding community (Buffout 4 PDB)
template UnboxArgV1<SPtr<Instances::fl::Array>, bool>::UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs1<bool>& defaults);

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Text_All_4

// @f4 0x1423aa870
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Text_All_5 {
// An empty object passed by value to pick the registration's behaviour.
struct RegistrationTag {
    RegistrationTag() {}
    RegistrationTag(const RegistrationTag&) {}
};

// Where values are registered.
struct Registry {
    void Scaleform_GFx_AS3_Value_Convert2Int32(RegistrationTag tag, uint32_t& value);
};

// Two pointers and a value, optionally registered with a registry when built.
struct Binding {
    Binding(void* owner, void* context, uint32_t registerIt, Registry* registry, const uint32_t& value);

    void* owner;
    void* context;
    void* unk10;
    uint32_t value;
};

Binding::Binding(void* owner, void* context, uint32_t registerIt, Registry* registry, const uint32_t& value)
    : owner(owner), context(context), unk10(0), value(value)
{
    if (registerIt) {
        registry->Scaleform_GFx_AS3_Value_Convert2Int32(RegistrationTag(), this->value);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Text_All_5

// @f4 0x1423aa8f0
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Text_All_6 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// The result of a value conversion.  src: modding community (Buffout 4 PDB)
class CheckResult {
public:
    CheckResult(bool ok) : result(ok) {}  // src: reasoned (returned through a hidden pointer, so it has a constructor)

    bool result;
};

// An ActionScript 3 value.  src: modding community (Buffout 4 PDB)
class Value {
public:
    Value() : flags(0), bonus(0) {}  // src: reasoned (undefined: kind 0)

    ~Value()
    {
        if (IsRefCounted()) {
            Release();
        }
    }

    bool IsRefCounted() const { return static_cast<KindType>(flags & kKindMask) > kThunkClosure; }
    bool IsWeakRef() const { return (flags & kWeakRef) != 0; }

    void Release()
    {
        if (IsWeakRef()) {
            Scaleform_GFx_AS3_Value_ReleaseWeakRef();
        } else {
            Scaleform_GFx_AS3_Value_ReleaseInternal();
        }
    }

    // Scaleform::GFx::AS3::Value::ReleaseWeakRef  // src: modding community (Buffout 4 PDB)
    void Scaleform_GFx_AS3_Value_ReleaseWeakRef();
    // Scaleform::GFx::AS3::Value::ReleaseInternal  // src: modding community (Buffout 4 PDB)
    void Scaleform_GFx_AS3_Value_ReleaseInternal();
    // Scaleform::GFx::AS3::Value::Convert2Int32  // src: modding community (Buffout 4 PDB)
    CheckResult Scaleform_GFx_AS3_Value_Convert2Int32(long& result) const;

    void* GetObject() const { return value.VObj; }

    // The value's kind: the low five bits of flags.  src: reasoned (int is kind 2)
    enum { kKindMask = 0x1F, kWeakRef = 0x200 };
    // src: reasoned (9 is the last kind without a counted object)
    enum KindType { kThunkClosure = 9 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    uint32_t flags;  // src: reasoned (the value is at +0x10)
    void* bonus;
    VU value;
};

// The ActionScript 3 virtual machine.  src: RTTI
class VM {
public:
    bool IsException() const { return exceptionPending; }

    uint8_t pad000[0xA8];
    bool exceptionPending;  // src: reasoned (tested before the call)
};

// The type of an ActionScript 3 class.  src: modding community (Buffout 4 PDB)
class TypeInfo;

namespace Impl {
// Scaleform::GFx::AS3::Impl::CoerceInternal  // src: modding community (Buffout 4 PDB)
void Scaleform_GFx_AS3_Impl_CoerceInternal(VM& vm, TypeInfo& type, Value& result, Value& value);
}

namespace Instances {
namespace fl_text {
class TextFormat;
}
}

// A counted pointer to a script object.  src: modding community (Buffout 4 PDB)
template <class T>
class SPtr {
public:
    SPtr() : pObject(0) {}

    T* pObject;
};

// The default values of a method's arguments.  src: modding community (Buffout 4 PDB)
template <class A0>
struct DefArgs1 {
    A0 a0;
};

template <class A0, class A1>
struct DefArgs2 : DefArgs1<A0> {
    A1 a1;
};

template <class A0, class A1, class A2>
struct DefArgs3 : DefArgs2<A0, A1> {
    A2 a2;
};

// A long argument: Value::Convert2Int32.  src: modding community (Buffout 4 PDB)
inline void Unbox(VM& vm, Value& value, long& out)
{
    value.Scaleform_GFx_AS3_Value_Convert2Int32(out);
}

// The script result of a native method and the native value it is set from.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result), r() {}

    VM& vm;
    Value& result;
    R r;
};

// A method that sets the script result itself.  src: modding community (Buffout 4 PDB)
template <>
struct UnboxArgV0<Value> {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result) {}

    VM& vm;
    Value& result;
};

// The arguments of a one-argument method: argv[0] when there is one, else the default.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 : UnboxArgV0<R> {
    UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs1<A0>& defaults)
        : UnboxArgV0<R>(vm, result), a0(defaults.a0)
    {
        if (argc > 0) {
            Unbox(vm, argv[0], a0);
        }
    }

    A0 a0;
};

// The arguments of a two-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0, class A1>
struct UnboxArgV2 : UnboxArgV1<R, A0> {
    UnboxArgV2(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs2<A0, A1>& defaults)
        : UnboxArgV1<R, A0>(vm, result, argc, argv, defaults), a1(defaults.a1)
    {
        if (!vm.IsException() && argc > 1) {
            Unbox(vm, argv[1], a1);
        }
    }

    A1 a1;
};

// The arguments of a three-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0, class A1, class A2>
struct UnboxArgV3 : UnboxArgV2<R, A0, A1> {
    UnboxArgV3(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs3<A0, A1, A2>& defaults)
        : UnboxArgV2<R, A0, A1>(vm, result, argc, argv, defaults), a2(defaults.a2)
    {
        if (!vm.IsException() && argc > 2) {
            Unbox(vm, argv[2], a2);
        }
    }

    A2 a2;
};

// The holder's constructor.  src: modding community (Buffout 4 PDB)
template UnboxArgV1<SPtr<Instances::fl_text::TextFormat>, long>::UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs1<long>& defaults);

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Text_All_6

// @f4 0x1423aa940
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Text_All_7 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// The result of a value conversion.  src: modding community (Buffout 4 PDB)
class CheckResult {
public:
    CheckResult(bool ok) : result(ok) {}  // src: reasoned (returned through a hidden pointer, so it has a constructor)

    bool result;
};

// An ActionScript 3 value.  src: modding community (Buffout 4 PDB)
class Value {
public:
    Value() : flags(0), bonus(0) {}  // src: reasoned (undefined: kind 0)

    ~Value()
    {
        if (IsRefCounted()) {
            Release();
        }
    }

    bool IsRefCounted() const { return static_cast<KindType>(flags & kKindMask) > kThunkClosure; }
    bool IsWeakRef() const { return (flags & kWeakRef) != 0; }

    void Release()
    {
        if (IsWeakRef()) {
            Scaleform_GFx_AS3_Value_ReleaseWeakRef();
        } else {
            Scaleform_GFx_AS3_Value_ReleaseInternal();
        }
    }

    // Scaleform::GFx::AS3::Value::ReleaseWeakRef  // src: modding community (Buffout 4 PDB)
    void Scaleform_GFx_AS3_Value_ReleaseWeakRef();
    // Scaleform::GFx::AS3::Value::ReleaseInternal  // src: modding community (Buffout 4 PDB)
    void Scaleform_GFx_AS3_Value_ReleaseInternal();
    // Scaleform::GFx::AS3::Value::Convert2Int32  // src: modding community (Buffout 4 PDB)
    CheckResult Scaleform_GFx_AS3_Value_Convert2Int32(long& result) const;

    void* GetObject() const { return value.VObj; }

    // The value's kind: the low five bits of flags.  src: reasoned (int is kind 2)
    enum { kKindMask = 0x1F, kWeakRef = 0x200 };
    // src: reasoned (9 is the last kind without a counted object)
    enum KindType { kThunkClosure = 9 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    uint32_t flags;  // src: reasoned (the value is at +0x10)
    void* bonus;
    VU value;
};

// The ActionScript 3 virtual machine.  src: RTTI
class VM {
public:
    bool IsException() const { return exceptionPending; }

    uint8_t pad000[0xA8];
    bool exceptionPending;  // src: reasoned (tested before the call)
};

// The type of an ActionScript 3 class.  src: modding community (Buffout 4 PDB)
class TypeInfo;

namespace Impl {
// Scaleform::GFx::AS3::Impl::CoerceInternal  // src: modding community (Buffout 4 PDB)
void Scaleform_GFx_AS3_Impl_CoerceInternal(VM& vm, TypeInfo& type, Value& result, Value& value);
}

namespace Instances {
namespace fl_text {
class TextLineMetrics;
}
}

// A counted pointer to a script object.  src: modding community (Buffout 4 PDB)
template <class T>
class SPtr {
public:
    SPtr() : pObject(0) {}

    T* pObject;
};

// The default values of a method's arguments.  src: modding community (Buffout 4 PDB)
template <class A0>
struct DefArgs1 {
    A0 a0;
};

template <class A0, class A1>
struct DefArgs2 : DefArgs1<A0> {
    A1 a1;
};

template <class A0, class A1, class A2>
struct DefArgs3 : DefArgs2<A0, A1> {
    A2 a2;
};

// A long argument: Value::Convert2Int32.  src: modding community (Buffout 4 PDB)
inline void Unbox(VM& vm, Value& value, long& out)
{
    value.Scaleform_GFx_AS3_Value_Convert2Int32(out);
}

// The script result of a native method and the native value it is set from.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result), r() {}

    VM& vm;
    Value& result;
    R r;
};

// A method that sets the script result itself.  src: modding community (Buffout 4 PDB)
template <>
struct UnboxArgV0<Value> {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result) {}

    VM& vm;
    Value& result;
};

// The arguments of a one-argument method: argv[0] when there is one, else the default.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 : UnboxArgV0<R> {
    UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs1<A0>& defaults)
        : UnboxArgV0<R>(vm, result), a0(defaults.a0)
    {
        if (argc > 0) {
            Unbox(vm, argv[0], a0);
        }
    }

    A0 a0;
};

// The arguments of a two-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0, class A1>
struct UnboxArgV2 : UnboxArgV1<R, A0> {
    UnboxArgV2(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs2<A0, A1>& defaults)
        : UnboxArgV1<R, A0>(vm, result, argc, argv, defaults), a1(defaults.a1)
    {
        if (!vm.IsException() && argc > 1) {
            Unbox(vm, argv[1], a1);
        }
    }

    A1 a1;
};

// The arguments of a three-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0, class A1, class A2>
struct UnboxArgV3 : UnboxArgV2<R, A0, A1> {
    UnboxArgV3(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs3<A0, A1, A2>& defaults)
        : UnboxArgV2<R, A0, A1>(vm, result, argc, argv, defaults), a2(defaults.a2)
    {
        if (!vm.IsException() && argc > 2) {
            Unbox(vm, argv[2], a2);
        }
    }

    A2 a2;
};

// The holder's constructor.  src: modding community (Buffout 4 PDB)
template UnboxArgV1<SPtr<Instances::fl_text::TextLineMetrics>, long>::UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs1<long>& defaults);

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Text_All_7

// @f4 0x1423aa990
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_Scaleform_GFx_ASString_bool_ctor {
namespace Scaleform {
namespace GFx {

class ASString;

namespace AS3 {

class Value {
public:
    bool Convert2Boolean() const;
    char reserved[32];
};

struct CountedThing {
    char reserved[0x18];
    unsigned int refCount;
};

struct StringManager {
    char reserved[0x208];
    CountedThing* object;
};

class VM {
public:
    char reserved[0x10];
    StringManager* stringManager;
};

template <typename T>
struct DefArgs1;

template <>
struct DefArgs1<bool> {
    bool _0;
};

template <typename T, typename U>
class UnboxArgV1 {
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, Value const* argv, DefArgs1<U> const& da);

    VM* vm;
    Value* result;
    CountedThing* thing;
    bool a0;
};

// src: PC_PDB_2019 0x1423aa990
template <typename T, typename U>
UnboxArgV1<T, U>::UnboxArgV1(VM& vm, Value& result, unsigned int argc, Value const* argv,
                             DefArgs1<U> const& da)
{
    this->vm = &vm;
    this->result = &result;
    CountedThing* thing = reinterpret_cast<CountedThing*>(reinterpret_cast<char*>(vm.stringManager->object) + 0x40);
    this->thing = thing;
    ++thing->refCount;
    this->a0 = da._0;
    if (argc != 0)
        this->a0 = argv[0].Convert2Boolean();
}

template class UnboxArgV1<ASString, bool>;

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_Scaleform_GFx_ASString_bool_ctor

// @f4 0x1423aa9e0
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_bool_long_ctor {
extern "C" void Scaleform_GFx_AS3_Value_Convert2Int32(void* context, void* scratch, uint32_t* value);

struct Result
{
    void* first;
    void* second;
    uint8_t unknown010;
    uint8_t unknown011[0x7];
    uint32_t value;
};

Result* Scaleform_GFx_AS3_UnboxArgV1_bool_long_ctor(Result* result, void* first, void* second, uint32_t flag, void* context, const uint32_t& source)
{
    result->second = second;
    result->first = first;
    result->unknown010 = 0;
    uint32_t loadedValue = source;
    uint32_t* value = &result->value;
    *value = loadedValue;
    if (flag != 0)
    {
        uint32_t scratch;
        Scaleform_GFx_AS3_Value_Convert2Int32(context, &scratch, value);
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_bool_long_ctor

// @f4 0x1423aaaf0
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_long_long_Scaleform_GFx_ASString_ctor {

namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }
namespace Scaleform { namespace GFx { class ASString; } }

extern "C" void* Scaleform_GFx_AS3_Value_Convert2Int32(const void* apValue, void* apCheckResult, long* apiValue);
extern "C" void* Scaleform_GFx_AS3_Value_Convert2String_Scaleform_GFx_ASString(const void* apValue, void* apCheckResult, Scaleform::GFx::ASString* apString);

namespace Scaleform
{
namespace GFx
{
class StringManager;

class ASStringNode
{
public:
    void ReleaseNode();

    unsigned char m_pad_0000[8];            // +0x00
    StringManager* pManager;                // +0x08
    unsigned char m_pad_0010[8];            // +0x10
    int RefCount;                           // +0x18
};

class StringManager
{
public:
    unsigned char m_pad_0000[0x68];         // +0x00
    ASStringNode EmptyStringNode;           // +0x68
};

class ASString
{
public:
    ASString() : pNode(0) {}
    ASString(const ASString& arOther) : pNode(arOther.pNode)
    {
        ++pNode->RefCount;
    }

    ASStringNode* pNode;                    // +0x00
};

namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        long lValue;
        char m_bytes[16];
    };

    unsigned long Flags;                    // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

template <class T>
struct StoredArg
{
    typedef T Type;
};

template <class T>
struct StoredArg<const T&>
{
    typedef T Type;
};

template <class T>
struct DefArgs1
{
    typename StoredArg<T>::Type _0;         // +0x00
};

template <class T, class U>
struct DefArgs2 : DefArgs1<T>
{
    typename StoredArg<U>::Type _1;         // +0x08
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<long>(const Value& arValue, long& arOut)
{
    CheckResult check;
    Scaleform_GFx_AS3_Value_Convert2Int32(&arValue, &check, &arOut);
}

__forceinline void UnboxValue(const Value& arValue, ASString& arOut)
{
    const unsigned int type = arValue.Flags & 0x1f;
    if (((type >= 0xc && type <= 0xf) || type == 0xa) && arValue.value.pObject == 0)
    {
        ASStringNode* pEmpty = &arOut.pNode->pManager->EmptyStringNode;
        ++pEmpty->RefCount;
        ASStringNode* pOld = arOut.pNode;
        if (--pOld->RefCount == 0)
            pOld->ReleaseNode();
        arOut.pNode = pEmpty;
    }
    else
    {
        CheckResult check;
        Scaleform_GFx_AS3_Value_Convert2String_Scaleform_GFx_ASString(&arValue, &check, &arOut);
    }
}

template <class Leading>
class UnboxArgHeader
{
public:
    UnboxArgHeader(VM& vm, Value& result)
        : pVM(&vm), pResult(&result), m_leading(0)
    {
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    Leading m_leading;                      // +0x10
};

template <class Leading, class T1>
class UnboxArgV1 : public UnboxArgHeader<Leading>
{
public:
    typedef typename StoredArg<T1>::Type A0;

    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : UnboxArgHeader<Leading>(vm, result), a0(da._0)
    {
        if (argc != 0)
            UnboxValue(argv[0], a0);
    }

    A0 a0;                                  // +0x18
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    typedef typename StoredArg<T2>::Type A1;

    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da)
        : UnboxArgV1<Leading, T1>(vm, result, argc, argv, da), a1(da._1)
    {
        if (!vm.HandleException && argc > 1)
            UnboxValue(argv[1], a1);
    }

    A1 a1;                                  // +0x20
};

template class UnboxArgV2<long, long, const ASString&>;
}
}
}

// src: PC_PDB_2019 0x1423aaaf0
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_long_long_Scaleform_GFx_ASString_ctor

// @f4 0x1423aabd0
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_long_double_double_ctor {
struct CallbackObject;

struct MovieContext {
    uint64_t movieState[21];
    bool suppressCallback;
};

struct ScriptValue {
    uint64_t valueState[4];
};

bool* Scaleform_GFx_AS3_Value_Convert2Number(const ScriptValue* value, bool* converted, double* number);

struct CallbackArguments {
    MovieContext* movie;
    CallbackObject* callback;
    uint32_t state;
    double first;
    double second;

    CallbackArguments* Scaleform_GFx_AS3_UnboxArgV2_long_double_double_ctor(MovieContext* context, CallbackObject* target,
                                    uint32_t argumentCount, const ScriptValue* arguments,
                                    const double* defaults);
};

CallbackArguments* CallbackArguments::Scaleform_GFx_AS3_UnboxArgV2_long_double_double_ctor(MovieContext* context, CallbackObject* target,
                                                   uint32_t argumentCount, const ScriptValue* arguments,
                                                   const double* defaults)
{
    movie = context;
    callback = target;
    state = 0;
    first = defaults[0];
    if (argumentCount > 0) {
        bool converted;
        Scaleform_GFx_AS3_Value_Convert2Number(arguments, &converted, &first);
    }

    second = defaults[1];
    if (!context->suppressCallback && argumentCount > 1) {
        bool converted;
        Scaleform_GFx_AS3_Value_Convert2Number(arguments + 1, &converted, &second);
    }
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_long_double_double_ctor

// @f4 0x1423aac60
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Text_All_2 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// The result of a value conversion.  src: modding community (Buffout 4 PDB)
class CheckResult {
public:
    CheckResult(bool ok) : result(ok) {}  // src: reasoned (returned through a hidden pointer, so it has a constructor)

    bool result;
};

// An ActionScript 3 value.  src: modding community (Buffout 4 PDB)
class Value {
public:
    Value() : flags(0), bonus(0) {}  // src: reasoned (undefined: kind 0)

    ~Value()
    {
        if (IsRefCounted()) {
            Release();
        }
    }

    bool IsRefCounted() const { return static_cast<KindType>(flags & kKindMask) > kThunkClosure; }
    bool IsWeakRef() const { return (flags & kWeakRef) != 0; }

    void Release()
    {
        if (IsWeakRef()) {
            Scaleform_GFx_AS3_Value_ReleaseWeakRef();
        } else {
            Scaleform_GFx_AS3_Value_ReleaseInternal();
        }
    }

    // Scaleform::GFx::AS3::Value::ReleaseWeakRef  // src: modding community (Buffout 4 PDB)
    void Scaleform_GFx_AS3_Value_ReleaseWeakRef();
    // Scaleform::GFx::AS3::Value::ReleaseInternal  // src: modding community (Buffout 4 PDB)
    void Scaleform_GFx_AS3_Value_ReleaseInternal();
    // Scaleform::GFx::AS3::Value::Convert2Int32  // src: modding community (Buffout 4 PDB)
    CheckResult Scaleform_GFx_AS3_Value_Convert2Int32(long& result) const;

    void* GetObject() const { return value.VObj; }

    // The value's kind: the low five bits of flags.  src: reasoned (int is kind 2)
    enum { kKindMask = 0x1F, kWeakRef = 0x200 };
    // src: reasoned (9 is the last kind without a counted object)
    enum KindType { kThunkClosure = 9 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    uint32_t flags;  // src: reasoned (the value is at +0x10)
    void* bonus;
    VU value;
};

// The ActionScript 3 virtual machine.  src: RTTI
class VM {
public:
    bool IsException() const { return exceptionPending; }

    uint8_t pad000[0xA8];
    bool exceptionPending;  // src: reasoned (tested before the call)
};

// The type of an ActionScript 3 class.  src: modding community (Buffout 4 PDB)
class TypeInfo;

namespace Impl {
// Scaleform::GFx::AS3::Impl::CoerceInternal  // src: modding community (Buffout 4 PDB)
void Scaleform_GFx_AS3_Impl_CoerceInternal(VM& vm, TypeInfo& type, Value& result, Value& value);
}

namespace Instances {
namespace fl_text {
class TextFormat;
}
}

// A counted pointer to a script object.  src: modding community (Buffout 4 PDB)
template <class T>
class SPtr {
public:
    SPtr() : pObject(0) {}

    T* pObject;
};

// The default values of a method's arguments.  src: modding community (Buffout 4 PDB)
template <class A0>
struct DefArgs1 {
    A0 a0;
};

template <class A0, class A1>
struct DefArgs2 : DefArgs1<A0> {
    A1 a1;
};

template <class A0, class A1, class A2>
struct DefArgs3 : DefArgs2<A0, A1> {
    A2 a2;
};

// A long argument: Value::Convert2Int32.  src: modding community (Buffout 4 PDB)
inline void Unbox(VM& vm, Value& value, long& out)
{
    value.Scaleform_GFx_AS3_Value_Convert2Int32(out);
}

// The script result of a native method and the native value it is set from.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result), r() {}

    VM& vm;
    Value& result;
    R r;
};

// A method that sets the script result itself.  src: modding community (Buffout 4 PDB)
template <>
struct UnboxArgV0<Value> {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result) {}

    VM& vm;
    Value& result;
};

// The arguments of a one-argument method: argv[0] when there is one, else the default.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 : UnboxArgV0<R> {
    UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs1<A0>& defaults)
        : UnboxArgV0<R>(vm, result), a0(defaults.a0)
    {
        if (argc > 0) {
            Unbox(vm, argv[0], a0);
        }
    }

    A0 a0;
};

// The arguments of a two-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0, class A1>
struct UnboxArgV2 : UnboxArgV1<R, A0> {
    UnboxArgV2(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs2<A0, A1>& defaults)
        : UnboxArgV1<R, A0>(vm, result, argc, argv, defaults), a1(defaults.a1)
    {
        if (!vm.IsException() && argc > 1) {
            Unbox(vm, argv[1], a1);
        }
    }

    A1 a1;
};

// The arguments of a three-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0, class A1, class A2>
struct UnboxArgV3 : UnboxArgV2<R, A0, A1> {
    UnboxArgV3(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs3<A0, A1, A2>& defaults)
        : UnboxArgV2<R, A0, A1>(vm, result, argc, argv, defaults), a2(defaults.a2)
    {
        if (!vm.IsException() && argc > 2) {
            Unbox(vm, argv[2], a2);
        }
    }

    A2 a2;
};

// The holder's constructor.  src: modding community (Buffout 4 PDB)
template UnboxArgV2<SPtr<Instances::fl_text::TextFormat>, long, long>::UnboxArgV2(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs2<long, long>& defaults);

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Text_All_2

// @f4 0x1423aacf0
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_Scaleform_GFx_ASString_long_long_ctor {
namespace Scaleform { namespace GFx { namespace AS3 {

struct ASStringNode
{
    char pad[0x18];
    int RefCount;
};

struct StringBuiltins
{
    char pad[0x40];
    ASStringNode emptyNode;
};

class StringManager
{
public:
    char pad[0x208];
    StringBuiltins* Builtins;
};

class ASString
{
public:
    ASStringNode* pNode;
    ASString(ASStringNode& node) : pNode(&node) { ++node.RefCount; }
};

class VM
{
public:
    char pad00[0x10];
    StringManager* StringManagerRef;
    char pad18[0xa8 - 0x18];
    bool HandleException;       // 0xa8
};

class CheckResult { public: bool b; };

class Value
{
public:
    unsigned long Flags;
    char pad[0x1c];
    CheckResult Convert2Int32(long& v) const;
};

template <class T0, class T1> struct DefArgs1 { T1 _0; };
template <class T0, class T1> struct DefArgs2;
template <> struct DefArgs2<long, long> : DefArgs1<long, long> { long _1; };

template <class T0, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1(VM& v, Value& r, unsigned int argc, const Value* argv, const DefArgs1<T1, T1>& da)
        : vm(v), result(r), str(v.StringManagerRef->Builtins->emptyNode), a0(da._0)
    {
        if (argc > 0)
            argv[0].Convert2Int32(a0);
    }
    VM& vm;
    Value& result;
    ASString str;
    T1 a0;
};

template <class T0, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<T0, T1>
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);
    T2 a1;
};

// src: PC_PDB_2019 0x1423aacf0
template <>
UnboxArgV2<ASString, long, long>::UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<long, long>& da)
    : UnboxArgV1<ASString, long>(vm, result, argc, argv, da), a1(da._1)
{
    if (!vm.HandleException && argc > 1)
        argv[1].Convert2Int32(a1);
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_Scaleform_GFx_ASString_long_long_ctor

// @f4 0x1423aad90
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_bool_long_long_ctor {
// Scaleform_GFx_AS3_UnboxArgV2_bool_long_long_ctor: initializes a value holder from two descriptor words.
// The name is unknown; the original is kept as the address-derived name.

struct ArgValues
{
    uint32_t first;
    uint32_t second;
};

struct ValueHolder
{
    void* source;
    void* context;
    bool resolved;
    unsigned char padding[7];
    uint32_t valueA;
    uint32_t reserved;
    uint32_t valueB;
};

struct SourceInfo
{
    unsigned char unused[0xa8];
    bool skipExtra;
};

extern "C" void Scaleform_GFx_AS3_Value_Convert2Int32(void* object, bool* out, uint32_t* value);

ValueHolder* Scaleform_GFx_AS3_UnboxArgV2_bool_long_long_ctor(ValueHolder* holder, SourceInfo* source, void* context,
                           uint32_t mode, void* parser, ArgValues* values)
{
    holder->source = source;
    holder->context = context;
    holder->resolved = false;

    bool scratch;
    holder->valueA = values->first;
    if (mode != 0)
        Scaleform_GFx_AS3_Value_Convert2Int32(parser, &scratch, &holder->valueA);

    holder->valueB = values->second;
    if (!source->skipExtra && mode > 1)
        Scaleform_GFx_AS3_Value_Convert2Int32((unsigned char*)parser + 0x20, &scratch, &holder->valueB);

    return holder;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_bool_long_long_ctor

// @f4 0x1423aae20
namespace ns_Scaleform_GFx_AS3_UnboxArgV3_ctor_AS3_Obj_Text_All {
// A reference-counted object (count at +0x18).
struct CountedObject
{
	uint64_t m_unk00;
	uint64_t m_unk08;
	uint64_t m_unk10;
	uint32_t m_refCount;
};

void Scaleform_GFx_ASStringNode_ReleaseNode(CountedObject* a_object);

// The object whose embedded counted part at +0x68 can replace the reference.
struct OwnerObject
{
	uint64_t m_unk00;
	uint64_t m_unk08;
	uint64_t m_unk10;
	uint64_t m_unk18;
	uint64_t m_unk20;
	uint64_t m_unk28;
	uint64_t m_unk30;
	uint64_t m_unk38;
	uint64_t m_unk40;
	uint64_t m_unk48;
	uint64_t m_unk50;
	uint64_t m_unk58;
	uint64_t m_unk60;
	CountedObject m_counted;
};

// A counted object whose owner is at +8.
struct OwnedCounted
{
	uint64_t m_unk00;
	OwnerObject* m_owner;
	uint64_t m_unk10;
	uint32_t m_refCount;
};

// The context the object is built in.
struct BuildContext
{
	uint64_t m_unk00;
	CountedObject* m_counted;
};

struct BuildSource;

// The typed descriptor inside the source.
struct SourceType
{
	uint32_t m_flags;
	uint32_t m_unk04;
	uint64_t m_unk08;
	uint64_t m_link;

	void Scaleform_GFx_AS3_Value_Convert2String_Scaleform_GFx_ASString(BuildContext** a_context, CountedObject** a_target);
};

// What the object is built from.
struct BuildSource
{
	uint64_t m_unk00;
	uint64_t m_unk08;
	uint64_t m_unk10;
	uint64_t m_unk18;
	uint64_t m_unk20;
	uint64_t m_unk28;
	uint64_t m_unk30;
	uint64_t m_unk38;
	SourceType m_type;
};

// The settings of the build.
struct BuildSettings
{
	uint64_t m_unk00;
	uint64_t m_unk08;
	uint64_t m_unk10;
	uint64_t m_unk18;
	uint64_t m_unk20;
	uint64_t m_unk28;
	uint64_t m_unk30;
	uint64_t m_unk38;
	uint64_t m_unk40;
	uint64_t m_unk48;
	uint64_t m_unk50;
	uint64_t m_unk58;
	uint64_t m_unk60;
	uint64_t m_unk68;
	uint64_t m_unk70;
	uint64_t m_unk78;
	uint64_t m_unk80;
	uint64_t m_unk88;
	uint64_t m_unk90;
	uint64_t m_unk98;
	uint64_t m_unka0;
	bool m_locked;
};

// The object being built.
struct BuiltObject
{
	uint64_t m_unk00;
	uint64_t m_unk08;
	uint64_t m_unk10;
	uint64_t m_unk18;
	CountedObject* m_counted;

	void Scaleform_GFx_AS3_UnboxArgV2_Scaleform_GFx_AS3_Value_long_long_ctor(BuildSettings* a_settings, void* a_extra, uint32_t a_level, BuildSource* a_source, BuildContext* a_context);
	BuiltObject* Scaleform_GFx_AS3_UnboxArgV3_ctor_AS3_Obj_Text_All(BuildSettings* a_settings, void* a_extra, uint32_t a_level, BuildSource* a_source, BuildContext* a_context);
};

BuiltObject* BuiltObject::Scaleform_GFx_AS3_UnboxArgV3_ctor_AS3_Obj_Text_All(BuildSettings* a_settings, void* a_extra, uint32_t a_level, BuildSource* a_source, BuildContext* a_context)
{
	BuildContext* context = a_context;
	Scaleform_GFx_AS3_UnboxArgV2_Scaleform_GFx_AS3_Value_long_long_ctor(a_settings, a_extra, a_level, a_source, context);
	m_counted = context->m_counted;
	++m_counted->m_refCount;
	if (!a_settings->m_locked && a_level > 2)
	{
		SourceType& type = a_source->m_type;
		uint32_t kind = type.m_flags & 0x1f;
		if ((kind - 12 <= 3 || kind == 10) && type.m_link == 0)
		{
			CountedObject* replacement = &((OwnedCounted*)m_counted)->m_owner->m_counted;
			++replacement->m_refCount;
			CountedObject* previous = m_counted;
			if (--previous->m_refCount == 0)
				Scaleform_GFx_ASStringNode_ReleaseNode(previous);
			m_counted = replacement;
		}
		else
		{
			type.Scaleform_GFx_AS3_Value_Convert2String_Scaleform_GFx_ASString(&a_context, &m_counted);
		}
	}
	return this;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV3_ctor_AS3_Obj_Text_All

// @f4 0x1423aaee0
namespace ns_Scaleform_GFx_AS3_UnboxArgV3_Scaleform_GFx_AS3_Value_long_long_bool_ctor {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM
{
public:
    char pad00[0xa8];
    bool HandleException;       // 0xa8
};

class Value
{
public:
    unsigned long Flags;
    char pad[0x1c];
    bool Convert2Boolean() const;
};

template <class T0, class T1> struct DefArgs2
{
    T0 _0;
    T1 _1;
};

template <class T0, class T1, class T2> struct DefArgs3 : public DefArgs2<T0, T1>
{
    T2 _2;
};

template <class T0, class T1, class T2>
class UnboxArgV2
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);
    char pad[0x20];
};

template <class T0, class T1, class T2, class T3>
class UnboxArgV3 : public UnboxArgV2<T0, T1, T2>
{
public:
    UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs3<T1, T2, T3>& da);
    T3 a2;
};

// src: PC_PDB_2019 0x1423aaee0
template <class T0, class T1, class T2, class T3>
UnboxArgV3<T0, T1, T2, T3>::UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs3<T1, T2, T3>& da)
    : UnboxArgV2<T0, T1, T2>(vm, result, argc, argv, da), a2(da._2)
{
    if (!vm.HandleException && argc > 2)
        a2 = argv[2].Convert2Boolean();
}

template class UnboxArgV3<const Value, long, long, bool>;

}}}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV3_Scaleform_GFx_AS3_Value_long_long_bool_ctor

// @f4 0x1423aaf60
namespace ns_Scaleform_GFx_AS3_UnboxArgV3_ctor_AS3_Obj_Text_All_2 {
// Unboxes the third default argument (a TextFormat pointer's long fallback)
// for an ActionScript call: Scaleform::GFx::AS3::UnboxArgV3<F, S1, S2, S3>::UnboxArgV3<F, S1, S2, S3>. // src: PDB 1.10.155

// src: PDB 1.10.155
struct Value
{
    char data[0x20];
};

// src: PDB 1.10.155
struct DefArgs3
{
    char pad[0x10];
    long _2;
};

// src: PDB 1.10.155
struct VM
{
    char pad[0xa8];
    bool HandleException;
};

// src: PDB 1.10.155
struct UnboxArgV3
{
    char pad[0x20];
    long a2;
};

extern "C" void Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Text_All(UnboxArgV3* self, VM* vm, Value* result, unsigned int argc, const Value* argv, const DefArgs3* da);
extern "C" void Scaleform_GFx_AS3_Value_Convert2Int32(const Value* value, bool* ok, long* outNum);

extern "C" UnboxArgV3* Scaleform_GFx_AS3_UnboxArgV3_ctor_AS3_Obj_Text_All_2(UnboxArgV3* self, VM* vm, Value* result, unsigned int argc, const Value* argv, const DefArgs3* da)
{
    Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Text_All(self, vm, result, argc, argv, da);
    self->a2 = da->_2;
    if (!vm->HandleException && argc > 2)
    {
        bool ok;
        Scaleform_GFx_AS3_Value_Convert2Int32(argv + 2, &ok, &self->a2);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV3_ctor_AS3_Obj_Text_All_2

// @f4 0x1423aafe0
namespace ns_Scaleform_GFx_AS3_UnboxArgV3_long_long_Scaleform_GFx_ASString_bool_ctor {
// The updated object: a byte-sized flag at offset 0x28.
struct ResultObject {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    bool updated;
};

// The source object: a byte-sized flag at offset 0xa8.
struct SourceObject {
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
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    bool flag;
};

struct ExtraObject {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    BSSpinLock lock;
};

struct FlagObject {
    void* unk00;
    void* unk08;
    bool flag;
};

extern "C" {
void Scaleform_GFx_AS3_UnboxArgV2_long_long_Scaleform_GFx_ASString_ctor(ResultObject* a, SourceObject* b, void* c, uint32_t d, ExtraObject* e, FlagObject* f);
bool Scaleform_GFx_AS3_Value_Convert2Boolean(BSSpinLock* lock);
}

ResultObject* Scaleform_GFx_AS3_UnboxArgV3_long_long_Scaleform_GFx_ASString_bool_ctor(ResultObject* a, SourceObject* b, void* c, uint32_t d, ExtraObject* e, FlagObject* f)
{
    Scaleform_GFx_AS3_UnboxArgV2_long_long_Scaleform_GFx_ASString_ctor(a, b, c, d, e, f);
    a->updated = f->flag;
    if (!b->flag && d > 2)
        a->updated = Scaleform_GFx_AS3_Value_Convert2Boolean(&e->lock);
    return a;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV3_long_long_Scaleform_GFx_ASString_bool_ctor

// @f4 0x1423ab060
namespace ns_Scaleform_GFx_AS3_UnboxArgV3_double_double_double_double_ctor {
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			class CheckResult  // src: Scaleform SDK
			{
			public:
				bool result;
			};

			class VM  // src: Scaleform SDK
			{
			public:
				bool IsException() const { return exception; }

				uint8_t unk00[0xA8];
				bool    exception;  // A8
			};

			class Value  // src: Scaleform SDK
			{
			public:
				CheckResult Convert2Number(double& a_result) const;

				uint8_t raw[0x20];
			};

			template <class T1, class T2>
			struct DefArgs2  // src: Scaleform SDK
			{
				T1 _1;  // 00
				T2 _2;  // 08
			};

			template <class T1, class T2, class T3>
			struct DefArgs3 : public DefArgs2<T1, T2>  // src: Scaleform SDK
			{
				T3 _3;  // 10
			};

			template <class R, class T1, class T2>
			class UnboxArgV2  // src: Scaleform SDK
			{
			public:
				UnboxArgV2(VM& a_vm, Value& a_result, unsigned a_argc, const Value* a_argv, const DefArgs2<T1, T2>& a_defaults);

				VM*    vm;      // 00
				Value* result;  // 08
				R      r;       // 10
				T1     _1;      // 18
				T2     _2;      // 20
			};

			template <class R, class T1, class T2, class T3>
			class UnboxArgV3 : public UnboxArgV2<R, T1, T2>  // src: Scaleform SDK
			{
			public:
				UnboxArgV3(VM& a_vm, Value& a_result, unsigned a_argc, const Value* a_argv, const DefArgs3<T1, T2, T3>& a_defaults);

				T3 _3;  // 28
			};
		}
	}
}

using namespace Scaleform::GFx::AS3;

template <>
UnboxArgV3<double, double, double, double>::UnboxArgV3(VM& a_vm, Value& a_result, unsigned a_argc, const Value* a_argv, const DefArgs3<double, double, double>& a_defaults) :
	UnboxArgV2<double, double, double>(a_vm, a_result, a_argc, a_argv, a_defaults),
	_3(a_defaults._3)
{
	if (!a_vm.IsException() && a_argc > 2)
		a_argv[2].Convert2Number(_3);
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV3_double_double_double_double_ctor

// @f4 0x1423ab0f0
namespace ns_Scaleform_GFx_AS3_UnboxArgV3_Scaleform_GFx_ASString_long_long_bool_ctor {
struct Source {
    uint8_t unk00[0xa8];
    bool locked;
};

struct Settings {
    uint64_t unk00;
    bool enabled;
};

struct Context {
    uint8_t unk00[0x40];
    uint8_t options[8];
};

bool Scaleform_GFx_AS3_Value_Convert2Boolean(void* options);

struct Request {
    Request* Scaleform_GFx_AS3_UnboxArgV2_Scaleform_GFx_ASString_long_long_ctor(Source* source, void* target, uint32_t mode, Context* context, Settings* settings);
    Request* Scaleform_GFx_AS3_UnboxArgV3_Scaleform_GFx_ASString_long_long_bool_ctor(Source* source, void* target, uint32_t mode, Context* context, Settings* settings);

    uint8_t unk00[0x28];
    bool enabled;
};

// Initialises the request and resolves whether it is enabled.
Request* Request::Scaleform_GFx_AS3_UnboxArgV3_Scaleform_GFx_ASString_long_long_bool_ctor(Source* source, void* target, uint32_t mode, Context* context, Settings* settings) {
    Scaleform_GFx_AS3_UnboxArgV2_Scaleform_GFx_ASString_long_long_ctor(source, target, mode, context, settings);
    enabled = settings->enabled;
    if (!source->locked && mode > 2) {
        enabled = Scaleform_GFx_AS3_Value_Convert2Boolean(context->options);
    }
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV3_Scaleform_GFx_ASString_long_long_bool_ctor

// @f4 0x1423ab170
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_AntiAliasType_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_text_AntiAliasType_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_text_AntiAliasType_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_text_AntiAliasType_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_text_AntiAliasType_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_AntiAliasType_ctor

// @f4 0x1423ab1a0
namespace ns_Scaleform_GFx_AS3_Classes_fl_text_AntiAliasType_ctor {
struct Object
{
	void** pVtable;
	char pad08[0x48];
	void** pVtable50;
	void** pVtable58;
};
extern void* Scaleform_GFx_AS3_Classes_fl_text_AntiAliasType_vftable[];
void Scaleform_GFx_AS3_Class_ctor(Object* apThis);
extern void* string_1621[];
extern void* string_296[];

Object* Scaleform_GFx_AS3_Classes_fl_text_AntiAliasType_ctor(Object* apThis)
{
	Scaleform_GFx_AS3_Class_ctor(apThis);
	apThis->pVtable = Scaleform_GFx_AS3_Classes_fl_text_AntiAliasType_vftable;
	apThis->pVtable50 = string_1621;
	apThis->pVtable58 = string_296;
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_text_AntiAliasType_ctor

// @f4 0x1423ab1e0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_CSMSettings_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_text_CSMSettings_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_text_CSMSettings_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_text_CSMSettings_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_text_CSMSettings_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_CSMSettings_ctor

// @f4 0x1423ab210
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_text_CSMSettings_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_text_CSMSettings_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_InstanceTraits_fl_text_CSMSettings_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_InstanceTraits_fl_text_CSMSettings_ctor()
{
    Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_InstanceTraits_fl_text_CSMSettings_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_text_CSMSettings_ctor

// @f4 0x1423ab240
namespace ns_Scaleform_GFx_AS3_Instances_fl_text_CSMSettings_ctor {
struct Object
{
	void** pVtable;
	char pad08[0x38];
	unsigned __int64 u40;
	unsigned __int64 u48;
	unsigned __int64 u50;
};
extern void* Scaleform_GFx_AS3_Instances_fl_text_CSMSettings_vftable[];
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(Object* apThis);

Object* Scaleform_GFx_AS3_Instances_fl_text_CSMSettings_ctor(Object* apThis)
{
	Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(apThis);
	apThis->pVtable = Scaleform_GFx_AS3_Instances_fl_text_CSMSettings_vftable;
	apThis->u40 = 0;
	apThis->u48 = 0;
	apThis->u50 = 0;
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_text_CSMSettings_ctor

// @f4 0x1423ab300
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_Font_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_text_Font_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_text_Font_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_text_Font_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_text_Font_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_Font_ctor

// @f4 0x1423ab330
namespace ns_Scaleform_GFx_AS3_Classes_fl_text_Font_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_Classes_fl_text_Font_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_Classes_fl_text_Font_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_Class_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_Classes_fl_text_Font_ctor()
{
    Scaleform_GFx_AS3_Class_ctor(this);
    vftable = Scaleform_GFx_AS3_Classes_fl_text_Font_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_text_Font_ctor

// @f4 0x1423ab360
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_text_Font_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_text_Font_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_InstanceTraits_fl_text_Font_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_InstanceTraits_fl_text_Font_ctor()
{
    Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_InstanceTraits_fl_text_Font_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_text_Font_ctor

// @f4 0x1423ab390
namespace ns_Scaleform_GFx_AS3_Instances_fl_text_Font_ctor {
struct SharedRefBase
{
    void* unk00;
    void* unk08;
    void* unk10;
    uint32_t refCount;
};

struct Subsystem208
{
    uint8_t unk000[0x208];
    SharedRefBase* shared;
};

struct ParentNode
{
    uint8_t unk00[0x10];
    Subsystem208* subsystem;
};

struct OwnerObject
{
    uint8_t unk00[0x80];
    ParentNode* parent;
};

struct ContextObject
{
    void* vtable;
    uint8_t unk08[0x38];
    SharedRefBase* ref40;
    SharedRefBase* ref48;
    SharedRefBase* ref50;
    SharedRefBase* ref58;
};

void Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(ContextObject* context, OwnerObject* owner, void* unused);
extern void* Scaleform_GFx_AS3_Instances_fl_text_Font_vftable[];

ContextObject* Scaleform_GFx_AS3_Instances_fl_text_Font_ctor(ContextObject* context, OwnerObject* owner, void* unused)
{
    Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(context, owner, unused);
    context->vtable = Scaleform_GFx_AS3_Instances_fl_text_Font_vftable;
    (&context->ref40)[0] = 0;

    SharedRefBase* ref = (SharedRefBase*)((uint8_t*)owner->parent->subsystem->shared + 0x40);
    context->ref48 = ref;
    ref->refCount++;

    ref = (SharedRefBase*)((uint8_t*)owner->parent->subsystem->shared + 0x40);
    context->ref50 = ref;
    ref->refCount++;

    ref = (SharedRefBase*)((uint8_t*)owner->parent->subsystem->shared + 0x40);
    context->ref58 = ref;
    ref->refCount++;

    return context;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_text_Font_ctor

// @f4 0x1423ab420
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_FontStyle_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_text_FontStyle_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_text_FontStyle_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_text_FontStyle_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_text_FontStyle_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_FontStyle_ctor

// @f4 0x1423ab450
namespace ns_Scaleform_GFx_AS3_Classes_fl_text_FontStyle_ctor {
struct Object
{
	void** pVtable;
	char pad08[0x48];
	void** pVtable50;
	void** pVtable58;
	void** pVtable60;
	void** pVtable68;
};
extern void* Scaleform_GFx_AS3_Classes_fl_text_FontStyle_vftable[];
void Scaleform_GFx_AS3_Class_ctor(Object* apThis);
extern void* string_2573[];
extern void* string_2575[];
extern void* string_2574[];
extern void* string_2576[];

Object* Scaleform_GFx_AS3_Classes_fl_text_FontStyle_ctor(Object* apThis)
{
	Scaleform_GFx_AS3_Class_ctor(apThis);
	apThis->pVtable = Scaleform_GFx_AS3_Classes_fl_text_FontStyle_vftable;
	apThis->pVtable50 = string_2573;
	apThis->pVtable58 = string_2575;
	apThis->pVtable60 = string_2574;
	apThis->pVtable68 = string_2576;
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_text_FontStyle_ctor

// @f4 0x1423ab4a0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_FontType_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_text_FontType_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_text_FontType_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_text_FontType_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_text_FontType_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_FontType_ctor

// @f4 0x1423ab4d0
namespace ns_Scaleform_GFx_AS3_Classes_fl_text_FontType_ctor {
struct Object
{
	void** pVtable;
	char pad08[0x48];
	void** pVtable50;
	void** pVtable58;
};
extern void* Scaleform_GFx_AS3_Classes_fl_text_FontType_vftable[];
void Scaleform_GFx_AS3_Class_ctor(Object* apThis);
extern void* string_2577[];
extern void* string_2578[];

Object* Scaleform_GFx_AS3_Classes_fl_text_FontType_ctor(Object* apThis)
{
	Scaleform_GFx_AS3_Class_ctor(apThis);
	apThis->pVtable = Scaleform_GFx_AS3_Classes_fl_text_FontType_vftable;
	apThis->pVtable50 = string_2577;
	apThis->pVtable58 = string_2578;
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_text_FontType_ctor

// @f4 0x1423ab570
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_GridFitType_ctor {
// Base-object initialiser for this record.
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void* self);

// Static description object this record points at.
extern uint8_t Scaleform_GFx_AS3_ClassTraits_fl_text_GridFitType_vftable;

// Record whose first field is the static description it belongs to.
struct DescribedObject
{
    void* unk00;   // 0x00
};

// Initialises the base part and points the record at its description.
DescribedObject* Scaleform_GFx_AS3_ClassTraits_fl_text_GridFitType_ctor(DescribedObject* self)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(self);
    self->unk00 = &Scaleform_GFx_AS3_ClassTraits_fl_text_GridFitType_vftable;
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_GridFitType_ctor

// @f4 0x1423ab5a0
namespace ns_Scaleform_GFx_AS3_Classes_fl_text_GridFitType_ctor {
extern unsigned char Scaleform_GFx_AS3_Classes_fl_text_GridFitType_vftable[];

struct Object
{
    unsigned char* unknown000;
    uint8_t unknown008[0x48];
    const char* none;
    const char* pixel;
    const char* subpixel;
};

void Scaleform_GFx_AS3_Class_ctor(Object* object);

Object* Scaleform_GFx_AS3_Classes_fl_text_GridFitType_ctor(Object* object)
{
    Scaleform_GFx_AS3_Class_ctor(object);
    object->unknown000 = Scaleform_GFx_AS3_Classes_fl_text_GridFitType_vftable;
    object->none = "none";
    object->pixel = "pixel";
    object->subpixel = "subpixel";
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_text_GridFitType_ctor

// @f4 0x1423ab630
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_StaticText_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_text_StaticText_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_text_StaticText_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_display_DisplayObject_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_text_StaticText_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_display_DisplayObject_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_text_StaticText_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_StaticText_ctor

// @f4 0x1423ab660
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_text_StaticText_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_text_StaticText_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_InstanceTraits_fl_text_StaticText_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_InstanceTraits_fl_display_DisplayObject_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_InstanceTraits_fl_text_StaticText_ctor()
{
    Scaleform_GFx_AS3_InstanceTraits_fl_display_DisplayObject_ctor(this);
    vftable = Scaleform_GFx_AS3_InstanceTraits_fl_text_StaticText_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_text_StaticText_ctor

// @f4 0x1423ab690
namespace ns_Scaleform_GFx_AS3_Instances_fl_text_StaticText_ctor {
// The base-class constructor allocates and initialises the Scaleform ref-count object.
extern "C" void* Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor(void* object);

// The vtable installed on the fully constructed object.
extern "C" char Scaleform_GFx_AS3_Instances_fl_text_StaticText_vftable;

// Construct a Scaleform ref-counted object: delegate to its base constructor,
// then install the derived vtable and return the object pointer.
// src: reasoned name from the base ctor's Scaleform RefCountImplCore vtable and the vtable write.
void* ConstructScaleformRefCountObject(void* object)
{
    Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor(object);
    *(char**)object = &Scaleform_GFx_AS3_Instances_fl_text_StaticText_vftable;
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_text_StaticText_ctor

// @f4 0x1423ab6c0
namespace ns_Scaleform_GFx_Text_StyleKey_ctor_void {
struct Member8
{
	char data[0x8];
};

struct Object
{
	unsigned int u0;
	char pad04[0x4];
	Member8 k8;
};
void Scaleform_StringLH_ctor_void(void* apThis);

Object* Scaleform_GFx_Text_StyleKey_ctor_void(Object* apThis)
{
	apThis->u0 = 2;
	Scaleform_StringLH_ctor_void(&apThis->k8);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_Text_StyleKey_ctor_void

// @f4 0x1423ab6f0
namespace ns_Scaleform_GFx_Text_StyleManager_ctor {
extern void* Scaleform_GFx_Text_StyleManager_vftable;

namespace Scaleform {
class StringLH {
public:
    StringLH();
    void* data;
};

namespace GFx {
namespace Text {
struct StyleHash {
    void* pTable;
    StyleHash() : pTable(0) {}
};

class StyleManager {
public:
    void* vtable;
    StyleHash styles;
    int state;
    int pad14;
    StringLH text;
    void* pad20;
    int flags;

    StyleManager();
};

// src: PDB 1.10.155
StyleManager::StyleManager()
    : vtable(&Scaleform_GFx_Text_StyleManager_vftable)
    , styles()
    , state(2)
    , text()
    , flags(0)
{
}
}
}
}
}   // namespace ns_Scaleform_GFx_Text_StyleManager_ctor

// @f4 0x1423ab740
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_StyleSheet_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_text_StyleSheet_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_text_StyleSheet_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_text_StyleSheet_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_text_StyleSheet_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_StyleSheet_ctor

// @f4 0x1423ab770
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_text_StyleSheet_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_text_StyleSheet_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_InstanceTraits_fl_text_StyleSheet_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_InstanceTraits_fl_text_StyleSheet_ctor()
{
    Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(this);
    vftable = Scaleform_GFx_AS3_InstanceTraits_fl_text_StyleSheet_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_text_StyleSheet_ctor

// @f4 0x1423ab7a0
namespace ns_Scaleform_GFx_AS3_Instances_fl_text_StyleSheet_ctor {
struct Member70
{
	char data[0x10];
};

struct Object
{
	void** pVtable;
	char pad08[0x50];
	void** pVtable58;
	volatile unsigned __int64 u60;
	volatile unsigned int u68;
	char pad6c[0x4];
	Member70 k70;
	volatile unsigned int u80;
};
void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ctor(Object* apThis);
extern void* Scaleform_GFx_AS3_Instances_fl_text_StyleSheet_vftable[];
extern void* Scaleform_GFx_Text_StyleManager_vftable[];
void Scaleform_StringLH_ctor_void(void* apThis);

Object* Scaleform_GFx_AS3_Instances_fl_text_StyleSheet_ctor(Object* apThis)
{
	Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ctor(apThis);
	apThis->pVtable = Scaleform_GFx_AS3_Instances_fl_text_StyleSheet_vftable;
	apThis->pVtable58 = Scaleform_GFx_Text_StyleManager_vftable;
	apThis->u60 = 0;
	apThis->u68 = 2;
	Scaleform_StringLH_ctor_void(&apThis->k70);
	apThis->u80 = 0;
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_text_StyleSheet_ctor

// @f4 0x1423ab7f0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_TextColorType_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_text_TextColorType_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_text_TextColorType_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_text_TextColorType_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_text_TextColorType_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_TextColorType_ctor

// @f4 0x1423ab820
namespace ns_Scaleform_GFx_AS3_Classes_fl_text_TextColorType_ctor {
struct Object
{
	void** pVtable;
	char pad08[0x48];
	void** pVtable50;
	void** pVtable58;
};
extern void* Scaleform_GFx_AS3_Classes_fl_text_TextColorType_vftable[];
void Scaleform_GFx_AS3_Class_ctor(Object* apThis);
extern void* string_2581[];
extern void* string_2582[];

Object* Scaleform_GFx_AS3_Classes_fl_text_TextColorType_ctor(Object* apThis)
{
	Scaleform_GFx_AS3_Class_ctor(apThis);
	apThis->pVtable = Scaleform_GFx_AS3_Classes_fl_text_TextColorType_vftable;
	apThis->pVtable50 = string_2581;
	apThis->pVtable58 = string_2582;
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_text_TextColorType_ctor

// @f4 0x1423ab860
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_TextDisplayMode_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_text_TextDisplayMode_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_text_TextDisplayMode_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_text_TextDisplayMode_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_text_TextDisplayMode_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_TextDisplayMode_ctor

// @f4 0x1423ab890
namespace ns_Scaleform_GFx_AS3_Classes_fl_text_TextDisplayMode_ctor {
struct Object
{
	void** pVtable;
	char pad08[0x48];
	void** pVtable50;
	void** pVtable58;
	void** pVtable60;
};
extern void* Scaleform_GFx_AS3_Classes_fl_text_TextDisplayMode_vftable[];
void Scaleform_GFx_AS3_Class_ctor(Object* apThis);
extern void* string_2583[];
extern void* string_294[];
extern void* string_2584[];

Object* Scaleform_GFx_AS3_Classes_fl_text_TextDisplayMode_ctor(Object* apThis)
{
	Scaleform_GFx_AS3_Class_ctor(apThis);
	apThis->pVtable = Scaleform_GFx_AS3_Classes_fl_text_TextDisplayMode_vftable;
	apThis->pVtable50 = string_2583;
	apThis->pVtable58 = string_294;
	apThis->pVtable60 = string_2584;
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_text_TextDisplayMode_ctor

// @f4 0x1423ab8e0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_TextField_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_text_TextField_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_text_TextField_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_display_InteractiveObject_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_text_TextField_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_display_InteractiveObject_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_text_TextField_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_TextField_ctor

// @f4 0x1423ab910
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_text_TextField_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_text_TextField_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_InstanceTraits_fl_text_TextField_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_InstanceTraits_fl_display_InteractiveObject_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_InstanceTraits_fl_text_TextField_ctor()
{
    Scaleform_GFx_AS3_InstanceTraits_fl_display_InteractiveObject_ctor(this);
    vftable = Scaleform_GFx_AS3_InstanceTraits_fl_text_TextField_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_text_TextField_ctor

// @f4 0x1423ab940
namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextField_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_Instances_fl_text_TextField_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_Instances_fl_text_TextField_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_Instances_fl_text_TextField_ctor()
{
    Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_ctor(this);
    vftable = Scaleform_GFx_AS3_Instances_fl_text_TextField_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextField_ctor

// @f4 0x1423ab970
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_TextFieldAutoSize_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_text_TextFieldAutoSize_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_text_TextFieldAutoSize_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_text_TextFieldAutoSize_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_text_TextFieldAutoSize_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_TextFieldAutoSize_ctor

// @f4 0x1423ab9a0
namespace ns_Scaleform_GFx_AS3_Classes_fl_text_TextFieldAutoSize_ctor {
struct Object
{
	void** pVtable;
	char pad08[0x48];
	void** pVtable50;
	void** pVtable58;
	void** pVtable60;
	void** pVtable68;
};
extern void* Scaleform_GFx_AS3_Classes_fl_text_TextFieldAutoSize_vftable[];
void Scaleform_GFx_AS3_Class_ctor(Object* apThis);
extern void* string_566[];
extern void* string_214[];
extern void* string_258[];
extern void* string_215[];

Object* Scaleform_GFx_AS3_Classes_fl_text_TextFieldAutoSize_ctor(Object* apThis)
{
	Scaleform_GFx_AS3_Class_ctor(apThis);
	apThis->pVtable = Scaleform_GFx_AS3_Classes_fl_text_TextFieldAutoSize_vftable;
	apThis->pVtable50 = string_566;
	apThis->pVtable58 = string_214;
	apThis->pVtable60 = string_258;
	apThis->pVtable68 = string_215;
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_text_TextFieldAutoSize_ctor

// @f4 0x1423ab9f0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_TextFieldType_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_text_TextFieldType_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_text_TextFieldType_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_text_TextFieldType_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_text_TextFieldType_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_TextFieldType_ctor

// @f4 0x1423aba20
namespace ns_Scaleform_GFx_AS3_Classes_fl_text_TextFieldType_ctor {
struct Object
{
	void** pVtable;
	char pad08[0x48];
	void** pVtable50;
	void** pVtable58;
};
extern void* Scaleform_GFx_AS3_Classes_fl_text_TextFieldType_vftable[];
void Scaleform_GFx_AS3_Class_ctor(Object* apThis);
extern void* string_370[];
extern void* string_1723[];

Object* Scaleform_GFx_AS3_Classes_fl_text_TextFieldType_ctor(Object* apThis)
{
	Scaleform_GFx_AS3_Class_ctor(apThis);
	apThis->pVtable = Scaleform_GFx_AS3_Classes_fl_text_TextFieldType_vftable;
	apThis->pVtable50 = string_370;
	apThis->pVtable58 = string_1723;
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_text_TextFieldType_ctor

// @f4 0x1423aba60
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_TextFormat_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_text_TextFormat_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_text_TextFormat_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_text_TextFormat_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_text_TextFormat_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_TextFormat_ctor

// @f4 0x1423aba90
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_text_TextFormat_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_text_TextFormat_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_InstanceTraits_fl_text_TextFormat_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_InstanceTraits_fl_text_TextFormat_ctor()
{
    Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_InstanceTraits_fl_text_TextFormat_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_text_TextFormat_ctor

// @f4 0x1423abdc0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_TextFormatAlign_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_text_TextFormatAlign_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_text_TextFormatAlign_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_text_TextFormatAlign_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_text_TextFormatAlign_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_TextFormatAlign_ctor

// @f4 0x1423abdf0
namespace ns_Scaleform_GFx_AS3_Classes_fl_text_TextFormatAlign_ctor {
struct Object
{
	void** pVtable;
	char pad08[0x48];
	void** pVtable50;
	void** pVtable58;
	void** pVtable60;
	void** pVtable68;
};
extern void* Scaleform_GFx_AS3_Classes_fl_text_TextFormatAlign_vftable[];
void Scaleform_GFx_AS3_Class_ctor(Object* apThis);
extern void* string_566[];
extern void* string_2580[];
extern void* string_214[];
extern void* string_215[];

Object* Scaleform_GFx_AS3_Classes_fl_text_TextFormatAlign_ctor(Object* apThis)
{
	Scaleform_GFx_AS3_Class_ctor(apThis);
	apThis->pVtable = Scaleform_GFx_AS3_Classes_fl_text_TextFormatAlign_vftable;
	apThis->pVtable50 = string_566;
	apThis->pVtable58 = string_2580;
	apThis->pVtable60 = string_214;
	apThis->pVtable68 = string_215;
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_text_TextFormatAlign_ctor

// @f4 0x1423abe40
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_TextLineMetrics_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_text_TextLineMetrics_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_text_TextLineMetrics_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_text_TextLineMetrics_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_text_TextLineMetrics_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_TextLineMetrics_ctor

// @f4 0x1423abe70
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_text_TextLineMetrics_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_text_TextLineMetrics_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_InstanceTraits_fl_text_TextLineMetrics_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_InstanceTraits_fl_text_TextLineMetrics_ctor()
{
    Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_InstanceTraits_fl_text_TextLineMetrics_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_text_TextLineMetrics_ctor

// @f4 0x1423abea0
namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextLineMetrics_ctor {
struct Object
{
	void** pVtable;
	char pad08[0x38];
	unsigned __int64 u40;
	unsigned __int64 u48;
	unsigned __int64 u50;
	unsigned __int64 u58;
	unsigned __int64 u60;
	unsigned __int64 u68;
};
extern void* Scaleform_GFx_AS3_Instances_fl_text_TextLineMetrics_vftable[];
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(Object* apThis);

Object* Scaleform_GFx_AS3_Instances_fl_text_TextLineMetrics_ctor(Object* apThis)
{
	Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(apThis);
	apThis->pVtable = Scaleform_GFx_AS3_Instances_fl_text_TextLineMetrics_vftable;
	apThis->u40 = 0;
	apThis->u48 = 0;
	apThis->u50 = 0;
	apThis->u58 = 0;
	apThis->u60 = 0;
	apThis->u68 = 0;
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextLineMetrics_ctor

// @f4 0x1423abee0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_TextRenderer_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_text_TextRenderer_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_text_TextRenderer_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_text_TextRenderer_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_text_TextRenderer_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_TextRenderer_ctor

// @f4 0x1423abf10
namespace ns_Scaleform_GFx_AS3_Classes_fl_text_TextRenderer_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_Classes_fl_text_TextRenderer_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_Classes_fl_text_TextRenderer_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_Class_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_Classes_fl_text_TextRenderer_ctor()
{
    Scaleform_GFx_AS3_Class_ctor(this);
    vftable = Scaleform_GFx_AS3_Classes_fl_text_TextRenderer_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_text_TextRenderer_ctor

// @f4 0x1423abf40
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_TextSnapshot_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_text_TextSnapshot_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_text_TextSnapshot_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_text_TextSnapshot_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_text_TextSnapshot_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_TextSnapshot_ctor

// @f4 0x1423abf70
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_text_TextSnapshot_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_text_TextSnapshot_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_InstanceTraits_fl_text_TextSnapshot_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_InstanceTraits_fl_text_TextSnapshot_ctor()
{
    Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_InstanceTraits_fl_text_TextSnapshot_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_text_TextSnapshot_ctor

// @f4 0x1423abfa0
namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextSnapshot_ctor {
struct Member40
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x38];
	Member40 k40;
};
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(Object* apThis);
extern void* Scaleform_GFx_AS3_Instances_fl_text_TextSnapshot_vftable[];
void Scaleform_GFx_StaticTextSnapshotData_ctor(void* apThis);

Object* Scaleform_GFx_AS3_Instances_fl_text_TextSnapshot_ctor(Object* apThis)
{
	Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(apThis);
	apThis->pVtable = Scaleform_GFx_AS3_Instances_fl_text_TextSnapshot_vftable;
	Scaleform_GFx_StaticTextSnapshotData_ctor(&apThis->k40);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextSnapshot_ctor

// @f4 0x1423ac040
namespace ns_Scaleform_ArrayDataBase_dtor_AS3_Obj_Text_All {
// src: PC_PDB_2019 0x1423ac040
class MemMgr
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Free(void* p);
};

extern MemMgr* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
	class RefCountNTSImpl
	{
	public:
		void Release() const;
	};
}

struct Elem
{
	char m_pad0[0x10];
	Scaleform::RefCountNTSImpl* m_p;
	char m_pad1[8];

	~Elem()
	{
		if (m_p != 0)
			m_p->Release();
	}
};

class Array
{
public:
	Elem* m_pData;
	unsigned __int64 m_uiSize;

	~Array();
};

// src: PC_PDB_2019 0x1423ac040
Array::~Array()
{
	Elem* pData = m_pData;
	unsigned __int64 uiCount = m_uiSize;
	Elem* p = &pData[uiCount - 1];
	if (uiCount != 0)
	{
		do
		{
			p->~Elem();
			--p;
		} while (--uiCount != 0);
	}

	if (m_pData != 0)
	{
		MemMgr& mgr = *Scaleform_Memory_pGlobalHeap;
		mgr.Free(m_pData);
	}
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_AS3_Obj_Text_All

// @f4 0x1423ac0c0
namespace ns_Scaleform_ConstPtr_Scaleform_Render_Text_ParagraphFormat_dtor {
// src: reasoned name. Decrements a reference count and releases through a global manager.
void Scaleform_Render_Text_ParagraphFormat_dtor(void* obj);

struct RefObj
{
    uint8_t pad[8];    // 0x00
    int32_t refCount;  // 0x08
};
struct Self { RefObj* obj; };
struct Manager { void** vtbl; };
extern Manager* Scaleform_Memory_pGlobalHeap;

void Scaleform_ConstPtr_Scaleform_Render_Text_ParagraphFormat_dtor(Self* self)
{
    RefObj* o = self->obj;
    if (!o)
        return;
    if (--o->refCount != 0)
        return;
    Scaleform_Render_Text_ParagraphFormat_dtor(o);
    Manager* m = Scaleform_Memory_pGlobalHeap;
    ((void(*)(Manager*, RefObj*))m->vtbl[12])(m, o);
}
}   // namespace ns_Scaleform_ConstPtr_Scaleform_Render_Text_ParagraphFormat_dtor

// @f4 0x1423ac100
namespace ns_Scaleform_ConstPtr_Scaleform_Render_Text_TextFormat_dtor {
extern unsigned __int64 Scaleform_Memory_pGlobalHeap; // Scaleform::Memory::pGlobalHeap // src: PDB 1.10.155

void Scaleform_Render_Text_TextFormat_dtor(void* pObject); // Scaleform::Render::Text::TextFormat::~TextFormat // src: PDB 1.10.155

struct TextFormat
{
    void* vtable;   // 0x00
    int refCount;   // 0x08
};

// Scaleform::ConstPtr<Scaleform::Render::Text::TextFormat>::~ConstPtr // src: PDB 1.10.155
void Scaleform_ConstPtr_Scaleform_Render_Text_TextFormat_dtor(TextFormat** thisptr)
{
    TextFormat* object = *thisptr;
    if (object != nullptr && --object->refCount == 0)
    {
        Scaleform_Render_Text_TextFormat_dtor(object);
        void** heap = (void**)Scaleform_Memory_pGlobalHeap;
        void** vtable = (void**)*heap;
        ((void(*)(void*, void*))vtable[0xC])(heap, object);
    }
}
}   // namespace ns_Scaleform_ConstPtr_Scaleform_Render_Text_TextFormat_dtor

// @f4 0x1423ac1f0
namespace ns_Scaleform_HashSetBase_dtor_AS3_Obj_Text_All {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void vf50();
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    class String
    {
    public:
        struct DataDesc
        {
            void Release()
            {
                const long old = _InterlockedExchangeAdd(reinterpret_cast<long*>(&RefCount), -1);
                if (old - 1 == 0)
                    Scaleform_Memory_pGlobalHeap->Free(this);
            }

            UPInt Size;
            int RefCount;
            char Data[1];
        };

        struct NoCaseHashFunctor
        {
        };

        ~String() { GetData()->Release(); }
        DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(UPInt)3); }

        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
    };

    class StringLH : public String
    {
    };

    template <class C, class HashF>
    struct StringLH_HashNode
    {
        struct NodeHashF
        {
        };
        struct NodeAltHashF
        {
        };

        StringLH First;
        C Second;
    };

    template <class T, int SID>
    struct AllocatorLH
    {
        static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    };

    template <class C, class HashF>
    class HashsetCachedNodeEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }
        void Free()
        {
            Value.~C();
            NextInChain = -2;
        }

        SPInt NextInChain;
        UPInt HashValue;
        C Value;
    };

    template <class C, class HashF, class AltHashF, class Allocator, class Entry>
    class HashSetBase
    {
    public:
        ~HashSetBase();
        __forceinline void Clear()
        {
            if (pTable)
        {
            UPInt i, n = pTable->SizeMask;
            for (i = 0; i <= n; i++)
            {
                Entry* e = &E(i);
                if (!e->IsEmpty())
                    e->Free();
            }
            Allocator::Free(pTable);
            pTable = 0;
        }
        }

        struct TableType
        {
            UPInt EntryCount;
            UPInt SizeMask;
        };

        Entry& E(UPInt index)
        {
            return *(((Entry*)(pTable + 1)) + index);
        }

        TableType* pTable;
    };

    namespace Render
    {
        namespace Text
        {
            struct Style;
        }
    }

    namespace GFx
    {
        namespace Text
        {
            struct StyleKey
            {
                int Type;
                StringLH Value;
                UPInt HashValue;
            };

            template <class C>
            class StyleHashFunc
            {
            };
        }
    }

    template <class C, class U, class HashF>
    struct HashNode
    {
        struct NodeHashF
        {
        };
        struct NodeAltHashF
        {
        };

        C First;
        U Second;
    };

    template <class C, class HashF>
    class HashsetNodeEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }
        void Free()
        {
            Value.~C();
            NextInChain = -2;
        }

        SPInt NextInChain;
        C Value;
    };

    typedef HashNode<GFx::Text::StyleKey, Render::Text::Style*, GFx::Text::StyleHashFunc<GFx::Text::StyleKey> > NodeT;
    typedef HashSetBase<NodeT, NodeT::NodeHashF, NodeT::NodeAltHashF, AllocatorLH<GFx::Text::StyleKey, 325>, HashsetNodeEntry<NodeT, NodeT::NodeHashF> > HashT;

    // src: PC_PDB_2019 0x1423ac1f0
    template <>
    HashT::~HashSetBase()
    {
        Clear();
    }
}
}   // namespace ns_Scaleform_HashSetBase_dtor_AS3_Obj_Text_All

// @f4 0x1423ac380
namespace ns_Scaleform_GFx_AS3_UnboxArgV0_dtor_AS3_Obj_Text_All {
struct Context
{
    char field_00[0xa8];
    uint8_t skip;
};

struct Object
{
    char field_00[0x20];
    uint32_t refs;
};

struct Holder
{
    Context* context;
    void* target;
    Object* object;
};

extern void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(void* target, Object* object);
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Object* object);

inline bool IsTagged(Object* object)
{
    return (reinterpret_cast<uintptr_t>(object) & 1) != 0;
}

inline void Release(Object* object)
{
    if (object && !IsTagged(object)) {
        uint32_t refs = object->refs;
        if ((refs & 0x3fffff) != 0) {
            object->refs = refs - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(object);
        }
    }
}

// Passes the held object to a handler, then releases the holder's reference.
void Scaleform_GFx_AS3_UnboxArgV0_dtor_AS3_Obj_Text_All(Holder* holder)
{
    if (!holder->context->skip) {
        void* target = holder->target;
        Object* object = holder->object;
        if (object) {
            object->refs = (object->refs + 1) & 0x8fbfffff;
        }
        Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(target, object);
        Release(object);
    }
    Object* held = holder->object;
    if (held) {
        if (IsTagged(held)) {
            holder->object = reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(held) - 1);
            return;
        }
        uint32_t refs = held->refs;
        if ((refs & 0x3fffff) != 0) {
            held->refs = refs - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(held);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV0_dtor_AS3_Obj_Text_All

// @f4 0x1423ac420
namespace ns_Scaleform_GFx_AS3_UnboxArgV0_dtor_AS3_Obj_Text_All_2 {
struct Context
{
    char field_00[0xa8];
    uint8_t skip;
};

struct Object
{
    char field_00[0x20];
    uint32_t refs;
};

struct Holder
{
    Context* context;
    void* target;
    Object* object;
};

extern void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(void* target, Object* object);
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Object* object);

inline bool IsTagged(Object* object)
{
    return (reinterpret_cast<uintptr_t>(object) & 1) != 0;
}

inline void Release(Object* object)
{
    if (object && !IsTagged(object)) {
        uint32_t refs = object->refs;
        if ((refs & 0x3fffff) != 0) {
            object->refs = refs - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(object);
        }
    }
}

// Passes the held object to a handler, then releases the holder's reference.
void Scaleform_GFx_AS3_UnboxArgV0_dtor_AS3_Obj_Text_All_2(Holder* holder)
{
    if (!holder->context->skip) {
        void* target = holder->target;
        Object* object = holder->object;
        if (object) {
            object->refs = (object->refs + 1) & 0x8fbfffff;
        }
        Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(target, object);
        Release(object);
    }
    Object* held = holder->object;
    if (held) {
        if (IsTagged(held)) {
            holder->object = reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(held) - 1);
            return;
        }
        uint32_t refs = held->refs;
        if ((refs & 0x3fffff) != 0) {
            held->refs = refs - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(held);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV0_dtor_AS3_Obj_Text_All_2

// @f4 0x1423ac4c0
namespace ns_Scaleform_GFx_AS3_UnboxArgV0_dtor_AS3_Obj_Text_All_3 {
struct Movie;

// Garbage-collected object: reference count in the low 22 bits of the word at 0x20, flags above.
struct CollectedObject
{
    uint8_t headerData[0x20];
    uint32_t refCount;  // 0x20

    void AddRef() { refCount = (refCount + 1) & 0x8fbfffff; }
};

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(CollectedObject* object);

// Drops one reference and hands the object to the collector.
inline void ReleaseObject(CollectedObject* object)
{
    if ((object->refCount & 0x3fffff) == 0)
        return;
    --object->refCount;
    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(object);
}

// True when the pointer carries the weak tag in bit 0.
inline bool IsTagged(CollectedObject* object)
{
    return (reinterpret_cast<uintptr_t>(object) & 1) != 0;
}

// Host state; set once the movie is shutting down.
struct MovieHost
{
    uint8_t headerData[0xa8];
    bool shuttingDown;  // 0xa8
};

// Pending notification: the host, the movie to notify and the object it concerns.
struct PendingNotify
{
    MovieHost* host;
    Movie* movie;              // 0x08
    CollectedObject* object;   // 0x10 (tagged pointer)

    void Scaleform_GFx_AS3_UnboxArgV0_dtor_AS3_Obj_Text_All_3();
};

void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(Movie* movie, CollectedObject* object);

// Delivers the notification unless the host is shutting down, then drops the object reference.
void PendingNotify::Scaleform_GFx_AS3_UnboxArgV0_dtor_AS3_Obj_Text_All_3()
{
    if (!host->shuttingDown)
    {
        Movie* target = movie;
        CollectedObject* held = object;
        if (held)
            held->AddRef();
        Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(target, held);
        if (held && !IsTagged(held))
            ReleaseObject(held);
    }
    if (object)
    {
        if (IsTagged(object))
            object = reinterpret_cast<CollectedObject*>(reinterpret_cast<uintptr_t>(object) - 1);
        else
            ReleaseObject(object);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV0_dtor_AS3_Obj_Text_All_3

// @f4 0x1423ac590
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_AS3_Obj_Text_All {
struct Context
{
    char field_00[0xa8];
    uint8_t skip;
};

struct Object
{
    char field_00[0x20];
    uint32_t refs;
};

struct Holder
{
    Context* context;
    void* target;
    Object* object;
};

extern void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(void* target, Object* object);
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Object* object);

inline bool IsTagged(Object* object)
{
    return (reinterpret_cast<uintptr_t>(object) & 1) != 0;
}

inline void Release(Object* object)
{
    if (object && !IsTagged(object)) {
        uint32_t refs = object->refs;
        if ((refs & 0x3fffff) != 0) {
            object->refs = refs - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(object);
        }
    }
}

// Passes the held object to a handler, then releases the holder's reference.
void Scaleform_GFx_AS3_UnboxArgV1_dtor_AS3_Obj_Text_All(Holder* holder)
{
    if (!holder->context->skip) {
        void* target = holder->target;
        Object* object = holder->object;
        if (object) {
            object->refs = (object->refs + 1) & 0x8fbfffff;
        }
        Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(target, object);
        Release(object);
    }
    Object* held = holder->object;
    if (held) {
        if (IsTagged(held)) {
            holder->object = reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(held) - 1);
            return;
        }
        uint32_t refs = held->refs;
        if ((refs & 0x3fffff) != 0) {
            held->refs = refs - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(held);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_AS3_Obj_Text_All

// @f4 0x1423ac630
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_AS3_Obj_Text_All_2 {
struct Context
{
    char field_00[0xa8];
    uint8_t skip;
};

struct Object
{
    char field_00[0x20];
    uint32_t refs;
};

struct Holder
{
    Context* context;
    void* target;
    Object* object;
};

extern void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(void* target, Object* object);
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Object* object);

inline bool IsTagged(Object* object)
{
    return (reinterpret_cast<uintptr_t>(object) & 1) != 0;
}

inline void Release(Object* object)
{
    if (object && !IsTagged(object)) {
        uint32_t refs = object->refs;
        if ((refs & 0x3fffff) != 0) {
            object->refs = refs - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(object);
        }
    }
}

// Passes the held object to a handler, then releases the holder's reference.
void Scaleform_GFx_AS3_UnboxArgV1_dtor_AS3_Obj_Text_All_2(Holder* holder)
{
    if (!holder->context->skip) {
        void* target = holder->target;
        Object* object = holder->object;
        if (object) {
            object->refs = (object->refs + 1) & 0x8fbfffff;
        }
        Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(target, object);
        Release(object);
    }
    Object* held = holder->object;
    if (held) {
        if (IsTagged(held)) {
            holder->object = reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(held) - 1);
            return;
        }
        uint32_t refs = held->refs;
        if ((refs & 0x3fffff) != 0) {
            held->refs = refs - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(held);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_AS3_Obj_Text_All_2

// @f4 0x1423ac6d0
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_AS3_Obj_Text_All_3 {
struct Context
{
    char field_00[0xa8];
    uint8_t skip;
};

struct Object
{
    char field_00[0x20];
    uint32_t refs;
};

struct Holder
{
    Context* context;
    void* target;
    Object* object;
};

extern void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(void* target, Object* object);
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Object* object);

inline bool IsTagged(Object* object)
{
    return (reinterpret_cast<uintptr_t>(object) & 1) != 0;
}

inline void Release(Object* object)
{
    if (object && !IsTagged(object)) {
        uint32_t refs = object->refs;
        if ((refs & 0x3fffff) != 0) {
            object->refs = refs - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(object);
        }
    }
}

// Passes the held object to a handler, then releases the holder's reference.
void Scaleform_GFx_AS3_UnboxArgV1_dtor_AS3_Obj_Text_All_3(Holder* holder)
{
    if (!holder->context->skip) {
        void* target = holder->target;
        Object* object = holder->object;
        if (object) {
            object->refs = (object->refs + 1) & 0x8fbfffff;
        }
        Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(target, object);
        Release(object);
    }
    Object* held = holder->object;
    if (held) {
        if (IsTagged(held)) {
            holder->object = reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(held) - 1);
            return;
        }
        uint32_t refs = held->refs;
        if ((refs & 0x3fffff) != 0) {
            held->refs = refs - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(held);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_AS3_Obj_Text_All_3

// @f4 0x1423ac770
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_AS3_Obj_Text_All_4 {
struct Context
{
    char field_00[0xa8];
    uint8_t skip;
};

struct Object
{
    char field_00[0x20];
    uint32_t refs;
};

struct Holder
{
    Context* context;
    void* target;
    Object* object;
};

extern void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(void* target, Object* object);
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Object* object);

inline bool IsTagged(Object* object)
{
    return (reinterpret_cast<uintptr_t>(object) & 1) != 0;
}

inline void Release(Object* object)
{
    if (object && !IsTagged(object)) {
        uint32_t refs = object->refs;
        if ((refs & 0x3fffff) != 0) {
            object->refs = refs - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(object);
        }
    }
}

// Passes the held object to a handler, then releases the holder's reference.
void Scaleform_GFx_AS3_UnboxArgV1_dtor_AS3_Obj_Text_All_4(Holder* holder)
{
    if (!holder->context->skip) {
        void* target = holder->target;
        Object* object = holder->object;
        if (object) {
            object->refs = (object->refs + 1) & 0x8fbfffff;
        }
        Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(target, object);
        Release(object);
    }
    Object* held = holder->object;
    if (held) {
        if (IsTagged(held)) {
            holder->object = reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(held) - 1);
            return;
        }
        uint32_t refs = held->refs;
        if ((refs & 0x3fffff) != 0) {
            held->refs = refs - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(held);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_AS3_Obj_Text_All_4

// @f4 0x1423ac810
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_AS3_Obj_Text_All_5 {
struct Context
{
    char field_00[0xa8];
    uint8_t skip;
};

struct Object
{
    char field_00[0x20];
    uint32_t refs;
};

struct Holder
{
    Context* context;
    void* target;
    Object* object;
};

extern void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(void* target, Object* object);
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Object* object);

inline bool IsTagged(Object* object)
{
    return (reinterpret_cast<uintptr_t>(object) & 1) != 0;
}

inline void Release(Object* object)
{
    if (object && !IsTagged(object)) {
        uint32_t refs = object->refs;
        if ((refs & 0x3fffff) != 0) {
            object->refs = refs - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(object);
        }
    }
}

// Passes the held object to a handler, then releases the holder's reference.
void Scaleform_GFx_AS3_UnboxArgV1_dtor_AS3_Obj_Text_All_5(Holder* holder)
{
    if (!holder->context->skip) {
        void* target = holder->target;
        Object* object = holder->object;
        if (object) {
            object->refs = (object->refs + 1) & 0x8fbfffff;
        }
        Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(target, object);
        Release(object);
    }
    Object* held = holder->object;
    if (held) {
        if (IsTagged(held)) {
            holder->object = reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(held) - 1);
            return;
        }
        uint32_t refs = held->refs;
        if ((refs & 0x3fffff) != 0) {
            held->refs = refs - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(held);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_AS3_Obj_Text_All_5

// @f4 0x1423ac8b0
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_Scaleform_GFx_ASString_bool_dtor {
struct Source
{
    uint8_t unknown000[0xa8];
    uint8_t unknown0a8;
};

struct Counter
{
    uint8_t unknown000[0x18];
    uint32_t unknown018;
};

struct Object
{
    Source* unknown000;
    void* unknown008;
    Counter* unknown010;
};

void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_ASString(void* object, Counter** counter);
void Scaleform_GFx_ASStringNode_ReleaseNode(Counter* counter);

void Scaleform_GFx_AS3_UnboxArgV1_Scaleform_GFx_ASString_bool_dtor(Object* object)
{
    if (object->unknown000->unknown0a8 == 0)
    {
        Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_ASString(object->unknown008, &object->unknown010);
    }
    Counter* counter = object->unknown010;
    if (--counter->unknown018 == 0)
    {
        Scaleform_GFx_ASStringNode_ReleaseNode(counter);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_Scaleform_GFx_ASString_bool_dtor

// @f4 0x1423ac8f0
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_bool_long_dtor {
// Stores a boolean into a typed value slot unless the owner is locked (reasoned name kept as FUN_).

struct ValueOwner
{
    void* vtable;
    unsigned long long fields[20];
    bool locked;
};

struct ValuePayload
{
    union
    {
        bool b;
        long long i;
    };
    long long extra;
};

struct ValueSlot
{
    unsigned int typeFlags;
    unsigned int unused;
    unsigned long long reserved;
    ValuePayload payload;
};

struct SetBoolContext
{
    ValueOwner* owner;
    ValueSlot* slot;
    bool value;
};

inline void StoreBool(ValueSlot* slot, bool value)
{
    slot->typeFlags = (slot->typeFlags & ~0x1eu) | 1u;
    ValuePayload p;
    p.b = value;
    slot->payload = p;
}

void Scaleform_GFx_AS3_UnboxArgV1_bool_long_dtor(SetBoolContext* ctx)
{
    if (!ctx->owner->locked)
    {
        ValueSlot* slot = ctx->slot;
        bool value = ctx->value;
        StoreBool(slot, value);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_bool_long_dtor

// @f4 0x1423ac940
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_long_long_Scaleform_GFx_ASString_dtor {
// src: PC_PDB_2019 0x1423ac940  UnboxArgV2<...>::~UnboxArgV2
struct Ctx { uint8_t pad[0x18]; int32_t refCount; };
void Scaleform_GFx_ASStringNode_ReleaseNode(Ctx*);
struct Owner { uint8_t pad[0xa8]; uint8_t skip; };
struct Payload { uint32_t value; uint32_t pad04; uint64_t extra; };
struct Target { uint32_t flags; uint8_t pad[0xc]; Payload payload; };
struct Guard {
    Owner* owner; Target* target; uint32_t value; uint32_t pad14;
    uint64_t pad18; Ctx* context;
    void FUN();
};
void Guard::FUN()
{
    Ctx* ctx = context;
    if (--ctx->refCount == 0) Scaleform_GFx_ASStringNode_ReleaseNode(ctx);
    if (!owner->skip) {
        Target* t = target;
        uint32_t v = value;
        uint32_t f = t->flags;
        f = (f & 0xffffffe2) | 2;
        t->flags = f;
        Payload p; p.value = v;
        t->payload = p;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_long_long_Scaleform_GFx_ASString_dtor

// @f4 0x1423ac990
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_long_double_double_dtor {
// Scaleform-style value: SetInt sets the kind (2 = int) and stores the int in the 16-byte data union.
union ValueData
{
    ValueData() {}
    ValueData(int32_t v) : intValue(v) {}
    int32_t intValue;
    uint64_t words[2];
};
struct Value
{
    void SetKind(uint32_t k) { flags = (flags & ~0x1fu) | k; }
    void SetInt(int32_t v) { SetKind(2); data = ValueData(v); }
    uint32_t flags;
    uint32_t pad04;
    uint64_t pad08;
    ValueData data;
};

struct Machine
{
    char pad00[0xa8];
    bool locked;                // 0xA8
};

struct SetIntArgs
{
    Machine* machine;
    Value* result;
    int32_t value;
};
void Scaleform_GFx_AS3_UnboxArgV2_long_double_double_dtor(SetIntArgs* args)
{
    if (!args->machine->locked)
    {
        Value* result = args->result;
        result->SetInt(args->value);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_long_double_double_dtor

// @f4 0x1423ac9e0
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_Scaleform_GFx_ASString_long_long_dtor {
struct Source
{
    uint8_t unknown000[0xa8];
    uint8_t unknown0a8;
};

struct Counter
{
    uint8_t unknown000[0x18];
    uint32_t unknown018;
};

struct Object
{
    Source* unknown000;
    void* unknown008;
    Counter* unknown010;
};

void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_ASString(void* object, Counter** counter);
void Scaleform_GFx_ASStringNode_ReleaseNode(Counter* counter);

void Scaleform_GFx_AS3_UnboxArgV2_Scaleform_GFx_ASString_long_long_dtor(Object* object)
{
    if (object->unknown000->unknown0a8 == 0)
    {
        Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_ASString(object->unknown008, &object->unknown010);
    }
    Counter* counter = object->unknown010;
    if (--counter->unknown018 == 0)
    {
        Scaleform_GFx_ASStringNode_ReleaseNode(counter);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_Scaleform_GFx_ASString_long_long_dtor

// @f4 0x1423aca20
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_bool_long_long_dtor {
// Stores a boolean into a typed value slot unless the owner is locked (reasoned name kept as FUN_).

struct ValueOwner
{
    void* vtable;
    unsigned long long fields[20];
    bool locked;
};

struct ValuePayload
{
    union
    {
        bool b;
        long long i;
    };
    long long extra;
};

struct ValueSlot
{
    unsigned int typeFlags;
    unsigned int unused;
    unsigned long long reserved;
    ValuePayload payload;
};

struct SetBoolContext
{
    ValueOwner* owner;
    ValueSlot* slot;
    bool value;
};

inline void StoreBool(ValueSlot* slot, bool value)
{
    slot->typeFlags = (slot->typeFlags & ~0x1eu) | 1u;
    ValuePayload p;
    p.b = value;
    slot->payload = p;
}

void Scaleform_GFx_AS3_UnboxArgV2_bool_long_long_dtor(SetBoolContext* ctx)
{
    if (!ctx->owner->locked)
    {
        ValueSlot* slot = ctx->slot;
        bool value = ctx->value;
        StoreBool(slot, value);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_bool_long_long_dtor

// @f4 0x1423aca90
namespace ns_Scaleform_GFx_AS3_UnboxArgV3_long_long_Scaleform_GFx_ASString_bool_dtor {
namespace Scaleform {
namespace GFx {
struct ASStringNode {
    const char* text;
    void* manager;
    ASStringNode* lowerCase;
    unsigned references;
};

namespace AS3 {
struct VM {
    void* state[21];
    bool exceptionPending;
};

union ValueData {
    long integer;
    uint64_t words[2];
};

struct Value {
    unsigned flags;
    uint64_t metadata;
    ValueData data;

};

struct UnboxedArguments {
    VM* vm;
    Value* result;
    long integer;
    long argument;
    void* stringReference;
    ASStringNode* stringNode;

    ~UnboxedArguments();
};
}
}
}

extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(Scaleform::GFx::ASStringNode* node);

Scaleform::GFx::AS3::UnboxedArguments::~UnboxedArguments()
{
    ASStringNode* node = stringNode;
    if (--node->references == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(node);

    if (!vm->exceptionPending)
    {
        Value* destination = result;
        unsigned flags = destination->flags;
        long resultInteger = integer;
        destination->flags = (flags & ~0x1Du) | 2;
        ValueData output;
        output.integer = resultInteger;
        destination->data = output;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV3_long_long_Scaleform_GFx_ASString_bool_dtor

// @f4 0x1423acae0
namespace ns_Scaleform_GFx_AS3_UnboxArgV3_double_double_double_double_dtor {
struct TimeSpan {
    double start;
    double length;
};

struct TimerState {
    uint32_t flags;
    uint32_t unk04;
    uint64_t unk08;
    TimeSpan span;
};

struct TimerOwner {
    uint8_t unk00[0xa8];
    bool paused;
};

struct TimerStart {
    void Scaleform_GFx_AS3_UnboxArgV3_double_double_double_double_dtor();

    TimerOwner* owner;
    TimerState* timer;
    double time;
};

// Starts the timer at time unless the owner is paused.
void TimerStart::Scaleform_GFx_AS3_UnboxArgV3_double_double_double_double_dtor() {
    if (!owner->paused) {
        TimerState* state = timer;
        TimeSpan span;
        span.start = time;
        state->flags = (state->flags & ~0x1b) | 4;
        state->span = span;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV3_double_double_double_double_dtor

// @f4 0x1423acb20
namespace ns_Scaleform_GFx_AS3_UnboxArgV3_Scaleform_GFx_ASString_long_long_bool_dtor {
struct Source
{
    uint8_t unknown000[0xa8];
    uint8_t unknown0a8;
};

struct Counter
{
    uint8_t unknown000[0x18];
    uint32_t unknown018;
};

struct Object
{
    Source* unknown000;
    void* unknown008;
    Counter* unknown010;
};

void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_ASString(void* object, Counter** counter);
void Scaleform_GFx_ASStringNode_ReleaseNode(Counter* counter);

void Scaleform_GFx_AS3_UnboxArgV3_Scaleform_GFx_ASString_long_long_bool_dtor(Object* object)
{
    if (object->unknown000->unknown0a8 == 0)
    {
        Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_ASString(object->unknown008, &object->unknown010);
    }
    Counter* counter = object->unknown010;
    if (--counter->unknown018 == 0)
    {
        Scaleform_GFx_ASStringNode_ReleaseNode(counter);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV3_Scaleform_GFx_ASString_long_long_bool_dtor

// @f4 0x1423acb60
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_AntiAliasType_dtor {
struct Ref {
    uint8_t pad00[0x20];
    uint32_t refCount;   // 20, low 22 bits
};
// Release a reference that dropped.
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Ref* ref);

struct Object {
    uint8_t pad00[0xc8];
    uintptr_t handle;   // c8: a pointer, or a tagged count when bit 0 is set
    void Scaleform_GFx_AS3_ClassTraits_fl_text_AntiAliasType_dtor();
};
// Finish the object's release.
void Scaleform_GFx_AS3_Traits_dtor(Object* object);

void Object::Scaleform_GFx_AS3_ClassTraits_fl_text_AntiAliasType_dtor()
{
    uintptr_t value = handle;
    if (value != 0)
    {
        if (value & 1)
        {
            handle = value - 1;
        }
        else
        {
            Ref* ref = reinterpret_cast<Ref*>(value);
            uint32_t count = ref->refCount;
            if (count & 0x3fffff)
            {
                ref->refCount = count - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(ref);
            }
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(this);
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_AntiAliasType_dtor

// @f4 0x1423acbd0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_CSMSettings_dtor {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void Scaleform_GFx_AS3_Traits_dtor(HandleOwner* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void Scaleform_GFx_AS3_ClassTraits_fl_text_CSMSettings_dtor(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            Scaleform_GFx_AS3_Traits_dtor(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(target);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(object);
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_CSMSettings_dtor

// @f4 0x1423acc50
namespace ns_Scaleform_GFx_AS3_AvmTextField_CSSHolder_dtor {
uint64_t Scaleform_ArrayDataBase_dtor_AS3_Obj_Text_All(uint64_t);
uint64_t Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint64_t);

extern unsigned char Scaleform_GFx_TextField_CSSHolderBase_vftable[];

uint64_t Scaleform_GFx_AS3_AvmTextField_CSSHolder_dtor(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    if (!(value1 == 0)) {
        if (!((static_cast<uint8_t>(value1) & 1) == 0)) {
            *reinterpret_cast<uint64_t*>(arg1 + 0x28) = value1 - 0x1;
            *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(Scaleform_GFx_TextField_CSSHolderBase_vftable);
            return Scaleform_ArrayDataBase_dtor_AS3_Obj_Text_All(arg1 + 0x8);
        }
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x20);
        if (!((value2 & 0x3fffff) == 0)) {
            *reinterpret_cast<uint32_t*>(value1 + 0x20) = (value2 - 1);
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value1);
            *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(Scaleform_GFx_TextField_CSSHolderBase_vftable);
            return Scaleform_ArrayDataBase_dtor_AS3_Obj_Text_All(arg1 + 0x8);
        }
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(Scaleform_GFx_TextField_CSSHolderBase_vftable);
        return Scaleform_ArrayDataBase_dtor_AS3_Obj_Text_All(arg1 + 0x8);
    }
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(Scaleform_GFx_TextField_CSSHolderBase_vftable);
    return Scaleform_ArrayDataBase_dtor_AS3_Obj_Text_All(arg1 + 0x8);
}
}   // namespace ns_Scaleform_GFx_AS3_AvmTextField_CSSHolder_dtor

// @f4 0x1423accc0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_Font_dtor {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void Scaleform_GFx_AS3_Traits_dtor(HandleOwner* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void Scaleform_GFx_AS3_ClassTraits_fl_text_Font_dtor(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            Scaleform_GFx_AS3_Traits_dtor(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(target);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(object);
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_Font_dtor

// @f4 0x1423acd40
namespace ns_Scaleform_GFx_AS3_Instances_fl_text_Font_dtor {
extern void Scaleform_GFx_ASStringNode_ReleaseNode(void* object);
extern void Scaleform_RefCountImpl_Release(void* object);
extern void Scaleform_GFx_AS3_Instance_dtor(void* object);
inline void ReleaseOwnedResource(void* object)
{
    unsigned int* references = reinterpret_cast<unsigned int*>(static_cast<char*>(object) + 0x18);
    if (--*references == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(object);
}
// src: reasoned name; releases three retained resources and an optional owned object before base cleanup.
void DestroyThreeResourceOwner(void* object)
{
    char* state = static_cast<char*>(object);
    ReleaseOwnedResource(*reinterpret_cast<void**>(state + 0x58));
    ReleaseOwnedResource(*reinterpret_cast<void**>(state + 0x50));
    ReleaseOwnedResource(*reinterpret_cast<void**>(state + 0x48));
    void* owned = *reinterpret_cast<void**>(state + 0x40);
    if (owned)
        Scaleform_RefCountImpl_Release(owned);
    Scaleform_GFx_AS3_Instance_dtor(object);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_text_Font_dtor

// @f4 0x1423acd90
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_FontStyle_dtor {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void Scaleform_GFx_AS3_Traits_dtor(HandleOwner* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void Scaleform_GFx_AS3_ClassTraits_fl_text_FontStyle_dtor(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            Scaleform_GFx_AS3_Traits_dtor(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(target);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(object);
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_FontStyle_dtor

// @f4 0x1423ace00
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_FontType_dtor {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void Scaleform_GFx_AS3_Traits_dtor(HandleOwner* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void Scaleform_GFx_AS3_ClassTraits_fl_text_FontType_dtor(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            Scaleform_GFx_AS3_Traits_dtor(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(target);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(object);
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_FontType_dtor

// @f4 0x1423ace90
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_GridFitType_dtor {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void Scaleform_GFx_AS3_Traits_dtor(HandleOwner* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void Scaleform_GFx_AS3_ClassTraits_fl_text_GridFitType_dtor(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            Scaleform_GFx_AS3_Traits_dtor(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(target);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(object);
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_GridFitType_dtor

// @f4 0x1423acf00
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_StaticText_dtor {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void Scaleform_GFx_AS3_Traits_dtor(HandleOwner* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void Scaleform_GFx_AS3_ClassTraits_fl_text_StaticText_dtor(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            Scaleform_GFx_AS3_Traits_dtor(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(target);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(object);
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_StaticText_dtor

// @f4 0x1423acf80
namespace ns_Scaleform_GFx_StaticTextSnapshotData_dtor {
struct Allocator
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* refCounted);
};

struct Owner
{
    uint8_t unknown000[0x18];
    void* target;
};

extern Allocator* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayDataBase_dtor_GFx_StaticText(Owner* object);

void Scaleform_GFx_StaticTextSnapshotData_dtor(Owner* object)
{
    void* target = object->target;
    uintptr_t alignedBits = (uintptr_t)target & ~(uintptr_t)3;
    if (_InterlockedDecrement((long*)(alignedBits + 8)) == 0)
        Scaleform_Memory_pGlobalHeap->unknown060((void*)alignedBits);
    Scaleform_ArrayDataBase_dtor_GFx_StaticText(object);
}
}   // namespace ns_Scaleform_GFx_StaticTextSnapshotData_dtor

// @f4 0x1423acff0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_StyleSheet_dtor {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void Scaleform_GFx_AS3_Traits_dtor(HandleOwner* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void Scaleform_GFx_AS3_ClassTraits_fl_text_StyleSheet_dtor(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            Scaleform_GFx_AS3_Traits_dtor(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(target);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(object);
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_StyleSheet_dtor

// @f4 0x1423ad060
namespace ns_Scaleform_GFx_AS3_Instances_fl_text_StyleSheet_dtor {
// Scaleform_GFx_AS3_Instances_fl_text_StyleSheet_dtor: runs Scaleform_GFx_Text_StyleManager_dtor on its part at +0x58, then Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_dtor on itself.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00

    void Scaleform_GFx_Text_StyleManager_dtor();
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    Inner part;  // 58

    void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_dtor();
    void Scaleform_GFx_AS3_Instances_fl_text_StyleSheet_dtor();
};

void Object::Scaleform_GFx_AS3_Instances_fl_text_StyleSheet_dtor()
{
    part.Scaleform_GFx_Text_StyleManager_dtor();
    Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_dtor();
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_text_StyleSheet_dtor

// @f4 0x1423ad080
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_TextColorType_dtor {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void Scaleform_GFx_AS3_Traits_dtor(HandleOwner* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void Scaleform_GFx_AS3_ClassTraits_fl_text_TextColorType_dtor(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            Scaleform_GFx_AS3_Traits_dtor(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(target);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(object);
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_TextColorType_dtor

// @f4 0x1423ad0f0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_TextDisplayMode_dtor {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void Scaleform_GFx_AS3_Traits_dtor(HandleOwner* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void Scaleform_GFx_AS3_ClassTraits_fl_text_TextDisplayMode_dtor(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            Scaleform_GFx_AS3_Traits_dtor(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(target);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(object);
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_TextDisplayMode_dtor

// @f4 0x1423ad160
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_TextField_dtor {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void Scaleform_GFx_AS3_Traits_dtor(HandleOwner* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void Scaleform_GFx_AS3_ClassTraits_fl_text_TextField_dtor(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            Scaleform_GFx_AS3_Traits_dtor(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(target);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(object);
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_TextField_dtor

// @f4 0x1423ad1e0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_TextFieldAutoSize_dtor {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void Scaleform_GFx_AS3_Traits_dtor(HandleOwner* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void Scaleform_GFx_AS3_ClassTraits_fl_text_TextFieldAutoSize_dtor(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            Scaleform_GFx_AS3_Traits_dtor(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(target);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(object);
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_TextFieldAutoSize_dtor

// @f4 0x1423ad250
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_TextFieldType_dtor {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void Scaleform_GFx_AS3_Traits_dtor(HandleOwner* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void Scaleform_GFx_AS3_ClassTraits_fl_text_TextFieldType_dtor(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            Scaleform_GFx_AS3_Traits_dtor(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(target);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(object);
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_TextFieldType_dtor

// @f4 0x1423ad2c0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_TextFormat_dtor {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void Scaleform_GFx_AS3_Traits_dtor(HandleOwner* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void Scaleform_GFx_AS3_ClassTraits_fl_text_TextFormat_dtor(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            Scaleform_GFx_AS3_Traits_dtor(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(target);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(object);
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_TextFormat_dtor

// @f4 0x1423ad330
namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextFormat_dtor {
struct Self;

struct Value
{
    uint32_t flags;
    uint8_t unk04[0x1c];
};

void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Value* value);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* value);

static inline void releaseValue(Value* value)
{
    uint32_t flags = value->flags;
    int32_t type = (int32_t)(flags & 0x1f);
    if (type > 9)
    {
        if ((uint8_t)(flags >> 9) & 1)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(value);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(value);
    }
}

struct RefObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;
};

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefObject* object);

struct TextFormat
{
    uint8_t unk00[0x40];
    Value value40;
    Value value60;
    Value value80;
    Value valuea0;
    Value valuec0;
    Value valuee0;
    Value value100;
    Value value120;
    Value value140;
    Value value160;
    Value value180;
    Value value1a0;
    Value value1c0;
    Value value1e0;
    uintptr_t weakTarget;
    Value value208;
    Value value228;
    Value value248;
};
void Scaleform_GFx_AS3_Instance_dtor(Self*);

void Scaleform_GFx_AS3_Instances_fl_text_TextFormat_dtor(TextFormat* self)
{
    releaseValue(&self->value248);
    releaseValue(&self->value228);
    releaseValue(&self->value208);

    uintptr_t target = self->weakTarget;
    if (target != 0)
    {
        if ((target & 1) != 0)
        {
            self->weakTarget = target - 1;
        }
        else
        {
            RefObject* object = (RefObject*)target;
            uint32_t count = object->refCount;
            if ((count & 0x3fffff) != 0)
            {
                object->refCount = count - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(object);
            }
        }
    }

    releaseValue(&self->value1e0);
    releaseValue(&self->value1c0);
    releaseValue(&self->value1a0);
    releaseValue(&self->value180);
    releaseValue(&self->value160);
    releaseValue(&self->value140);
    releaseValue(&self->value120);
    releaseValue(&self->value100);
    releaseValue(&self->valuee0);
    releaseValue(&self->valuec0);
    releaseValue(&self->valuea0);
    releaseValue(&self->value80);
    releaseValue(&self->value60);
    releaseValue(&self->value40);

    Scaleform_GFx_AS3_Instance_dtor((Self*)self);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextFormat_dtor

// @f4 0x1423ad610
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_TextFormatAlign_dtor {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void Scaleform_GFx_AS3_Traits_dtor(HandleOwner* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void Scaleform_GFx_AS3_ClassTraits_fl_text_TextFormatAlign_dtor(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            Scaleform_GFx_AS3_Traits_dtor(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(target);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(object);
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_TextFormatAlign_dtor

// @f4 0x1423ad680
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_TextLineMetrics_dtor {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void Scaleform_GFx_AS3_Traits_dtor(HandleOwner* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void Scaleform_GFx_AS3_ClassTraits_fl_text_TextLineMetrics_dtor(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            Scaleform_GFx_AS3_Traits_dtor(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(target);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(object);
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_TextLineMetrics_dtor

// @f4 0x1423ad700
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_TextRenderer_dtor {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void Scaleform_GFx_AS3_Traits_dtor(HandleOwner* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void Scaleform_GFx_AS3_ClassTraits_fl_text_TextRenderer_dtor(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            Scaleform_GFx_AS3_Traits_dtor(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(target);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(object);
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_TextRenderer_dtor

// @f4 0x1423ad770
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_TextSnapshot_dtor {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void Scaleform_GFx_AS3_Traits_dtor(HandleOwner* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void Scaleform_GFx_AS3_ClassTraits_fl_text_TextSnapshot_dtor(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            Scaleform_GFx_AS3_Traits_dtor(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(target);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(object);
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_TextSnapshot_dtor

// @f4 0x1423ad7e0
namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextSnapshot_dtor {
struct Manager {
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
};

extern Manager* Scaleform_Memory_pGlobalHeap;

struct RefTarget {
    void* unk00;
    long refCount;
};

struct Self {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    uint64_t unk40;
    void* unk48;
    void* unk50;
    uintptr_t taggedRef;
};

void Scaleform_ArrayDataBase_dtor_GFx_StaticText(void* self);
void Scaleform_GFx_AS3_Instance_dtor(Self* self);

void Scaleform_GFx_AS3_Instances_fl_text_TextSnapshot_dtor(Self* self)
{
    RefTarget* target = (RefTarget*)(self->taggedRef & ~3ull);
    void* slot = &self->unk40;
    if (_InterlockedDecrement(&target->refCount) == 0) {
        Scaleform_Memory_pGlobalHeap->unk60();
    }
    Scaleform_ArrayDataBase_dtor_GFx_StaticText(slot);
    Scaleform_GFx_AS3_Instance_dtor(self);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextSnapshot_dtor

// @f4 0x1423ad860
namespace ns_Scaleform_ConstPtr_Scaleform_Render_Text_ParagraphFormat_operator_assign {
// Scaleform::ConstPtr<Scaleform::Render::Text::ParagraphFormat>::operator= // src: PDB 1.10.155

struct Scaleform_Render_Text_ParagraphFormat // src: PDB 1.10.155
{
    void *vtable;       // +0x0
    int RefCount;       // +0x8
};

struct ConstPtr_ParagraphFormat // src: PDB 1.10.155
{
    Scaleform_Render_Text_ParagraphFormat *pObject;
};

typedef void (__fastcall *FreeFunc)(void *heap, void *pObj);

struct Scaleform_Memory_Heap // src: reasoned
{
    void *vtable;
};

extern void __fastcall Scaleform_Render_Text_ParagraphFormat_dtor(Scaleform_Render_Text_ParagraphFormat *pObj);
extern Scaleform_Memory_Heap *Scaleform_Memory_pGlobalHeap;

ConstPtr_ParagraphFormat *__fastcall Scaleform_ConstPtr_Scaleform_Render_Text_ParagraphFormat_operator_assign(
    ConstPtr_ParagraphFormat *thisPtr,
    const ConstPtr_ParagraphFormat *__that)
{
    if (__that->pObject != nullptr)
        ++__that->pObject->RefCount;
    Scaleform_Render_Text_ParagraphFormat *pObject = thisPtr->pObject;
    if (thisPtr->pObject != nullptr && --pObject->RefCount == 0)
    {
        Scaleform_Render_Text_ParagraphFormat_dtor(pObject);
        FreeFunc freeFn = (FreeFunc)((void **)Scaleform_Memory_pGlobalHeap->vtable)[0x60 / 8];
        freeFn(Scaleform_Memory_pGlobalHeap, pObject);
    }
    thisPtr->pObject = __that->pObject;
    return thisPtr;
}
}   // namespace ns_Scaleform_ConstPtr_Scaleform_Render_Text_ParagraphFormat_operator_assign

// @f4 0x1423ad8c0
namespace ns_Scaleform_ConstPtr_Scaleform_Render_Text_TextFormat_operator_assign {
struct Heap
{
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);   // 0x60
};

struct Object
{
    uint64_t pad;
    uint32_t refCount;
};

extern Heap* Scaleform_Memory_pGlobalHeap;

void Scaleform_Render_Text_TextFormat_dtor(Object* object);

struct Ref
{
    Object* ptr;
    Ref* Scaleform_ConstPtr_Scaleform_Render_Text_TextFormat_operator_assign(Ref* other);
};

Ref* Ref::Scaleform_ConstPtr_Scaleform_Render_Text_TextFormat_operator_assign(Ref* other)
{
    Object* p = other->ptr;
    if (p)
        ++p->refCount;
    Object* old = ptr;
    if (old && --old->refCount == 0) {
        Scaleform_Render_Text_TextFormat_dtor(old);
        Scaleform_Memory_pGlobalHeap->Free(old);
    }
    ptr = other->ptr;
    return this;
}
}   // namespace ns_Scaleform_ConstPtr_Scaleform_Render_Text_TextFormat_operator_assign

// @f4 0x1423ad920
namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_AS3_Obj_Text_All {
// Object whose reference count and flag bits share one word at offset 0x20.
struct CountedObject {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint32_t refCountAndFlags;
};

// Handle holding one counted object, or a tagged value that is not a counted object.
struct CountedHandle {
    CountedObject* object;
};

// Releases the reference held on an object (out of line).
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(CountedObject* object);

// Copy-assigns a handle: retains the new object, releases the old one unless it is tagged, then stores the new pointer.
CountedHandle* Scaleform_GFx_AS3_SPtr_operator_assign_AS3_Obj_Text_All(CountedHandle* destination, const CountedHandle* source) {
    if (source != destination) {
        CountedObject* newObject = source->object;
        if (newObject) {
            newObject->refCountAndFlags = (newObject->refCountAndFlags + 1) & 0x8fbfffff;
        }
        CountedObject* previous = destination->object;
        if (previous) {
            if (reinterpret_cast<uintptr_t>(previous) & 1) {
                destination->object = reinterpret_cast<CountedObject*>(reinterpret_cast<uintptr_t>(previous) - 1);
            } else {
                uint32_t count = previous->refCountAndFlags;
                if (count & 0x3fffff) {
                    previous->refCountAndFlags = count - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(previous);
                }
            }
        }
        destination->object = source->object;
    }
    return destination;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_AS3_Obj_Text_All

// @f4 0x1423ad9a0
namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_AS3_Obj_Text_All_2 {
// Object whose reference count and flag bits share one word at offset 0x20.
struct CountedObject {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint32_t refCountAndFlags;
};

// Handle holding one counted object, or a tagged value that is not a counted object.
struct CountedHandle {
    CountedObject* object;
};

// Releases the reference held on an object (out of line).
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(CountedObject* object);

// Copy-assigns a handle: retains the new object, releases the old one unless it is tagged, then stores the new pointer.
CountedHandle* Scaleform_GFx_AS3_SPtr_operator_assign_AS3_Obj_Text_All_2(CountedHandle* destination, const CountedHandle* source) {
    if (source != destination) {
        CountedObject* newObject = source->object;
        if (newObject) {
            newObject->refCountAndFlags = (newObject->refCountAndFlags + 1) & 0x8fbfffff;
        }
        CountedObject* previous = destination->object;
        if (previous) {
            if (reinterpret_cast<uintptr_t>(previous) & 1) {
                destination->object = reinterpret_cast<CountedObject*>(reinterpret_cast<uintptr_t>(previous) - 1);
            } else {
                uint32_t count = previous->refCountAndFlags;
                if (count & 0x3fffff) {
                    previous->refCountAndFlags = count - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(previous);
                }
            }
        }
        destination->object = source->object;
    }
    return destination;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_AS3_Obj_Text_All_2

// @f4 0x1423ade00
namespace ns_Scaleform_HashNode_scalar_deleting_dtor_AS3_Obj_Text_All {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(Object2*);
};


extern Object3* Scaleform_Memory_pGlobalHeap;
void operator_delete_void(Object*);

Object* Scaleform_HashNode_scalar_deleting_dtor_AS3_Obj_Text_All(Object* apArg1, int apArg2)
{
    Object2* sub = (Object2*)(((unsigned __int64)apArg1->m8) & 0xfffffffffffffffc);
    if (_InterlockedDecrement((long*)&sub->m8) == 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(sub);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_void(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_HashNode_scalar_deleting_dtor_AS3_Obj_Text_All

// @f4 0x1423ade50
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_AntiAliasType_scalar_deleting_dtor {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void Scaleform_GFx_AS3_Traits_dtor(Object* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Counted* counted);
extern Allocator* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* Scaleform_GFx_AS3_ClassTraits_fl_text_AntiAliasType_scalar_deleting_dtor(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(counted);
            }
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_AntiAliasType_scalar_deleting_dtor

// @f4 0x1423adec0
namespace ns_Scaleform_GFx_AS3_Classes_fl_text_AntiAliasType_scalar_deleting_dtor {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Class_dtor(void* apThis);

void* Scaleform_GFx_AS3_Classes_fl_text_AntiAliasType_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_GFx_AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_text_AntiAliasType_scalar_deleting_dtor

// @f4 0x1423adf00
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_CSMSettings_scalar_deleting_dtor {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void Scaleform_GFx_AS3_Traits_dtor(Object* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Counted* counted);
extern Allocator* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* Scaleform_GFx_AS3_ClassTraits_fl_text_CSMSettings_scalar_deleting_dtor(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(counted);
            }
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_CSMSettings_scalar_deleting_dtor

// @f4 0x1423adf70
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_text_CSMSettings_scalar_deleting_dtor {
// The global heap; slot 12 frees a block.
class ScaleformMemoryHeap {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern ScaleformMemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_text_CSMSettings_scalar_deleting_dtor

// @f4 0x1423adfb0
namespace ns_Scaleform_GFx_AS3_Instances_fl_text_CSMSettings_scalar_deleting_dtor {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Instance_dtor(void* apThis);

void* Scaleform_GFx_AS3_Instances_fl_text_CSMSettings_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_GFx_AS3_Instance_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_text_CSMSettings_scalar_deleting_dtor

// @f4 0x1423adff0
namespace ns_Scaleform_GFx_AS3_AvmTextField_CSSHolder_scalar_deleting_dtor {
// Releases the pointed-to shared object.  src: reasoned name
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* p);

// Destroys the member at +8.  src: reasoned name
extern "C" void Scaleform_ArrayDataBase_dtor_AS3_Obj_Text_All(void* member);

// Vtable installed by this destructor.  src: RTTI (class key)
extern "C" char Scaleform_GFx_TextField_CSSHolderBase_vftable[];

// Allocator singleton used for the deleting destructor.  src: reasoned name
extern "C" void* Scaleform_Memory_pGlobalHeap;

// Allocator vtable: the release slot is at +0x60.  src: reasoned name
struct ManagerVtbl {
    void* pad000[12];
    void (*release)(void* self, void* obj);     // +0x60
};

struct Manager {
    ManagerVtbl* vtable;
};

// Object destroyed here.  src: reasoned name
struct Obj {
    void* vtable;       // +0
    char pad008[0x20];
    void* ptr28;        // +0x28
};

// Scalar deleting destructor.  src: reasoned name
void* Scaleform_GFx_AS3_AvmTextField_CSSHolder_scalar_deleting_dtor(Obj* self, uint32_t flags)
{
    void* p = self->ptr28;
    if (p) {
        if ((uintptr_t)p & 1) {
            self->ptr28 = (char*)p - 1;
        } else {
            uint32_t count = *(uint32_t*)((char*)p + 0x20);
            if (count & 0x3fffff) {
                *(uint32_t*)((char*)p + 0x20) = count - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
            }
        }
    }

    *(void**)self = Scaleform_GFx_TextField_CSSHolderBase_vftable;
    Scaleform_ArrayDataBase_dtor_AS3_Obj_Text_All((char*)self + 8);

    if (flags & 1) {
        Manager* mgr = (Manager*)Scaleform_Memory_pGlobalHeap;
        mgr->vtable->release(mgr, self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmTextField_CSSHolder_scalar_deleting_dtor

// @f4 0x1423ae070
namespace ns_Scaleform_GFx_TextField_CSSHolderBase_scalar_deleting_dtor {
struct Object;
class Type;

struct Member8_Object
{
	char data[0x8];
};

struct Object
{
	char* p0;
	Member8_Object k8;
};

class Type
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12(Object*);
};

extern char Scaleform_GFx_TextField_CSSHolderBase_vftable[];
extern Type* Scaleform_Memory_pGlobalHeap;
void Scaleform_ArrayDataBase_dtor_AS3_Obj_Text_All(void*);

Object* Scaleform_GFx_TextField_CSSHolderBase_scalar_deleting_dtor(Object* apThis, unsigned int auiArg1)
{
	apThis->p0 = Scaleform_GFx_TextField_CSSHolderBase_vftable;
	Scaleform_ArrayDataBase_dtor_AS3_Obj_Text_All(&apThis->k8);
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	Scaleform_Memory_pGlobalHeap->V12(apThis);
	}
	return apThis;
}
}   // namespace ns_Scaleform_GFx_TextField_CSSHolderBase_scalar_deleting_dtor

// @f4 0x1423ae0c0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_Font_scalar_deleting_dtor {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void Scaleform_GFx_AS3_Traits_dtor(Object* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Counted* counted);
extern Allocator* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* Scaleform_GFx_AS3_ClassTraits_fl_text_Font_scalar_deleting_dtor(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(counted);
            }
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_Font_scalar_deleting_dtor

// @f4 0x1423ae130
namespace ns_Scaleform_GFx_AS3_Classes_fl_text_Font_scalar_deleting_dtor {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Class_dtor(void* apThis);

void* Scaleform_GFx_AS3_Classes_fl_text_Font_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_GFx_AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_text_Font_scalar_deleting_dtor

// @f4 0x1423ae170
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_text_Font_scalar_deleting_dtor {
// The global heap; slot 12 frees a block.
class ScaleformMemoryHeap {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern ScaleformMemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_text_Font_scalar_deleting_dtor

// @f4 0x1423ae1b0
namespace ns_Scaleform_GFx_AS3_Instances_fl_text_Font_scalar_deleting_dtor {
class MemoryHeap
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void Free(void* block);     // 0x60
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform { namespace GFx {

struct ASStringNode
{
    void ReleaseNode() throw();
    char pad00[0x18];
    int32_t RefCount;           // 0x18
};

struct ASString
{
    ~ASString() throw()
    {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0)
            node->ReleaseNode();
    }
    ASStringNode* pNode;
};

} }

using Scaleform::GFx::ASString;

struct RenderFont;
void Scaleform_RefCountImpl_Release(RenderFont* font);   // Scaleform::RefCountVImpl::Release

// Stand-in for Instances::fl::Object; its destructor is Scaleform_GFx_AS3_Instance_dtor.
class Object_Scaleform_GFx_AS3_Instance_dtor
{
public:
    ~Object_Scaleform_GFx_AS3_Instance_dtor() throw();
    char pad00[0x40];
};

struct FontPtr
{
    ~FontPtr() throw()
    {
        if (pObject)
            Scaleform_RefCountImpl_Release(pObject);
    }
    RenderFont* pObject;
};

class Font : public Object_Scaleform_GFx_AS3_Instance_dtor
{
public:

    static void operator delete(void* memory)
    {
        Scaleform_Memory_pGlobalHeap->Free(memory);
    }

    void* Scaleform_GFx_AS3_Instances_fl_text_Font_scalar_deleting_dtor(uint32_t flags);

    FontPtr pFont;        // 0x40
    ASString fontName;              // 0x48
    ASString fontStyle;             // 0x50
    ASString fontType;              // 0x58
};

void* Font::Scaleform_GFx_AS3_Instances_fl_text_Font_scalar_deleting_dtor(uint32_t flags)
{
    this->Font::~Font();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_text_Font_scalar_deleting_dtor

// @f4 0x1423ae230
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_FontStyle_scalar_deleting_dtor {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void Scaleform_GFx_AS3_Traits_dtor(Object* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Counted* counted);
extern Allocator* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* Scaleform_GFx_AS3_ClassTraits_fl_text_FontStyle_scalar_deleting_dtor(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(counted);
            }
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_FontStyle_scalar_deleting_dtor

// @f4 0x1423ae2a0
namespace ns_Scaleform_GFx_AS3_Classes_fl_text_FontStyle_scalar_deleting_dtor {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Class_dtor(void* apThis);

void* Scaleform_GFx_AS3_Classes_fl_text_FontStyle_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_GFx_AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_text_FontStyle_scalar_deleting_dtor

// @f4 0x1423ae2e0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_FontType_scalar_deleting_dtor {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void Scaleform_GFx_AS3_Traits_dtor(Object* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Counted* counted);
extern Allocator* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* Scaleform_GFx_AS3_ClassTraits_fl_text_FontType_scalar_deleting_dtor(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(counted);
            }
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_FontType_scalar_deleting_dtor

// @f4 0x1423ae350
namespace ns_Scaleform_GFx_AS3_Classes_fl_text_FontType_scalar_deleting_dtor {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Class_dtor(void* apThis);

void* Scaleform_GFx_AS3_Classes_fl_text_FontType_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_GFx_AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_text_FontType_scalar_deleting_dtor

// @f4 0x1423ae390
namespace ns_Scaleform_GFx_AS3_Classes_fl_text_Font_enumerateFonts_FontsVisitor_scalar_deleting_dtor {
extern void* Scaleform_GFx_MovieDef_ResourceVisitor_vftable[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Scaleform_GFx_AS3_Classes_fl_text_Font_enumerateFonts_FontsVisitor_scalar_deleting_dtor(void** apThis, unsigned int auiFlags)
{
	*apThis = Scaleform_GFx_MovieDef_ResourceVisitor_vftable;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_text_Font_enumerateFonts_FontsVisitor_scalar_deleting_dtor

// @f4 0x1423ae3c0
namespace ns_Scaleform_GFx_StaticTextSnapshotData_GlyphVisitor_scalar_deleting_dtor {
extern void* Scaleform_GFx_StaticTextSnapshotData_GlyphVisitor_vftable[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Scaleform_GFx_StaticTextSnapshotData_GlyphVisitor_scalar_deleting_dtor(void** apThis, unsigned int auiFlags)
{
	*apThis = Scaleform_GFx_StaticTextSnapshotData_GlyphVisitor_vftable;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_StaticTextSnapshotData_GlyphVisitor_scalar_deleting_dtor

// @f4 0x1423ae3f0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_GridFitType_scalar_deleting_dtor {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void Scaleform_GFx_AS3_Traits_dtor(Object* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Counted* counted);
extern Allocator* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* Scaleform_GFx_AS3_ClassTraits_fl_text_GridFitType_scalar_deleting_dtor(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(counted);
            }
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_GridFitType_scalar_deleting_dtor

// @f4 0x1423ae460
namespace ns_Scaleform_GFx_AS3_Classes_fl_text_GridFitType_scalar_deleting_dtor {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Class_dtor(void* apThis);

void* Scaleform_GFx_AS3_Classes_fl_text_GridFitType_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_GFx_AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_text_GridFitType_scalar_deleting_dtor

// @f4 0x1423ae4a0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_StaticText_scalar_deleting_dtor {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void Scaleform_GFx_AS3_Traits_dtor(Object* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Counted* counted);
extern Allocator* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* Scaleform_GFx_AS3_ClassTraits_fl_text_StaticText_scalar_deleting_dtor(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(counted);
            }
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_StaticText_scalar_deleting_dtor

// @f4 0x1423ae510
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_text_StaticText_scalar_deleting_dtor {
// The global heap; slot 12 frees a block.
class ScaleformMemoryHeap {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern ScaleformMemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_text_StaticText_scalar_deleting_dtor

// @f4 0x1423ae550
namespace ns_Scaleform_GFx_AS3_Instances_fl_text_StaticText_scalar_deleting_dtor {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_dtor(void* apThis);

void* Scaleform_GFx_AS3_Instances_fl_text_StaticText_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_text_StaticText_scalar_deleting_dtor

// @f4 0x1423ae5f0
namespace ns_Scaleform_GFx_Text_StyleManager_scalar_deleting_dtor {
void Scaleform_GFx_Text_StyleManager_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* Scaleform_GFx_Text_StyleManager_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_Text_StyleManager_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_Text_StyleManager_scalar_deleting_dtor

// @f4 0x1423ae620
namespace ns_Scaleform_Render_Text_StyleManagerBase_scalar_deleting_dtor {
extern void* Scaleform_Render_Text_StyleManagerBase_vftable[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Scaleform_Render_Text_StyleManagerBase_scalar_deleting_dtor(void** apThis, unsigned int auiFlags)
{
	*apThis = Scaleform_Render_Text_StyleManagerBase_vftable;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_Text_StyleManagerBase_scalar_deleting_dtor

// @f4 0x1423ae650
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_StyleSheet_scalar_deleting_dtor {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void Scaleform_GFx_AS3_Traits_dtor(Object* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Counted* counted);
extern Allocator* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* Scaleform_GFx_AS3_ClassTraits_fl_text_StyleSheet_scalar_deleting_dtor(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(counted);
            }
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_StyleSheet_scalar_deleting_dtor

// @f4 0x1423ae6c0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_text_StyleSheet_scalar_deleting_dtor {
// The global heap; slot 12 frees a block.
class ScaleformMemoryHeap {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern ScaleformMemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_text_StyleSheet_scalar_deleting_dtor

// @f4 0x1423ae700
namespace ns_Scaleform_GFx_AS3_Instances_fl_text_StyleSheet_scalar_deleting_dtor {
struct Object;
class Type;

struct Member58_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x58];
	Member58_Object k58;
};

class Type
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12(Object*);
};

extern Type* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_Text_StyleManager_dtor(void*);
void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_dtor(Object*);

Object* Scaleform_GFx_AS3_Instances_fl_text_StyleSheet_scalar_deleting_dtor(Object* apThis, unsigned int auiArg1)
{
	Scaleform_GFx_Text_StyleManager_dtor(&apThis->k58);
	Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_dtor(apThis);
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	Scaleform_Memory_pGlobalHeap->V12(apThis);
	}
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_text_StyleSheet_scalar_deleting_dtor

// @f4 0x1423ae750
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_TextColorType_scalar_deleting_dtor {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void Scaleform_GFx_AS3_Traits_dtor(Object* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Counted* counted);
extern Allocator* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* Scaleform_GFx_AS3_ClassTraits_fl_text_TextColorType_scalar_deleting_dtor(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(counted);
            }
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_TextColorType_scalar_deleting_dtor

// @f4 0x1423ae7c0
namespace ns_Scaleform_GFx_AS3_Classes_fl_text_TextColorType_scalar_deleting_dtor {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Class_dtor(void* apThis);

void* Scaleform_GFx_AS3_Classes_fl_text_TextColorType_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_GFx_AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_text_TextColorType_scalar_deleting_dtor

// @f4 0x1423ae800
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_TextDisplayMode_scalar_deleting_dtor {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void Scaleform_GFx_AS3_Traits_dtor(Object* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Counted* counted);
extern Allocator* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* Scaleform_GFx_AS3_ClassTraits_fl_text_TextDisplayMode_scalar_deleting_dtor(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(counted);
            }
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_TextDisplayMode_scalar_deleting_dtor

// @f4 0x1423ae870
namespace ns_Scaleform_GFx_AS3_Classes_fl_text_TextDisplayMode_scalar_deleting_dtor {
// The Scaleform global memory heap; only the slot this file needs is named.
class ScaleformMemoryHeap {
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void Free(void* block);  // 12
};

extern ScaleformMemoryHeap* Scaleform_Memory_pGlobalHeap;  // Scaleform::Memory::pGlobalHeap

struct ScaleformAS3Object;

void Scaleform_GFx_AS3_Class_dtor(ScaleformAS3Object* object) throw();  // base class destructor

// src: reasoned; the class has no RTTI, so the placeholder name stays.
// Scalar deleting destructor: runs the base destructor, then frees the block from the Scaleform heap.
ScaleformAS3Object* Scaleform_GFx_AS3_Classes_fl_text_TextDisplayMode_scalar_deleting_dtor(ScaleformAS3Object* object, unsigned int flags)
{
    Scaleform_GFx_AS3_Class_dtor(object);
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_text_TextDisplayMode_scalar_deleting_dtor

// @f4 0x1423ae8b0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_TextField_scalar_deleting_dtor {
// A garbage-collected script object: the low 22 bits of the word at 0x20 count its references.
struct CollectedObject {
    void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal();

    void Release()
    {
        if ((refCount & 0x3FFFFF) != 0) {
            --refCount;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal();
        }
    }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;
};

// A counted reference to a collected object; bit 0 of the pointer marks a reference that does not count.
struct CollectedPointer {
    void Release()
    {
        if (object) {
            if (reinterpret_cast<uintptr_t>(object) & 1) {
                object = reinterpret_cast<CollectedObject*>(reinterpret_cast<uintptr_t>(object) - 1);
            } else {
                object->Release();
            }
        }
    }

    CollectedObject* object;
};

// The library's memory heap.
class MemoryHeap {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Free(void* block);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct ScriptInstance {
    ~ScriptInstance()
    {
        reference.Release();
        Scaleform_GFx_AS3_Traits_dtor();
    }

    void Scaleform_GFx_AS3_Traits_dtor();
    ScriptInstance* Scaleform_GFx_AS3_ClassTraits_fl_text_TextField_scalar_deleting_dtor(uint32_t flags);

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
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    CollectedPointer reference;
};

// Destroys the instance (its reference at 0xC8, then the base class's teardown) and, when bit 0 of `flags` is set,
// returns its memory to the global heap; returns the instance's address.
ScriptInstance* ScriptInstance::Scaleform_GFx_AS3_ClassTraits_fl_text_TextField_scalar_deleting_dtor(uint32_t flags)
{
    this->~ScriptInstance();
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(this);
    }
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_TextField_scalar_deleting_dtor

// @f4 0x1423ae920
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_text_TextField_scalar_deleting_dtor {
// The global heap; slot 12 frees a block.
class ScaleformMemoryHeap {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern ScaleformMemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_text_TextField_scalar_deleting_dtor

// @f4 0x1423ae960
namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextField_scalar_deleting_dtor {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_dtor(void* apThis);

void* Scaleform_GFx_AS3_Instances_fl_text_TextField_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextField_scalar_deleting_dtor

// @f4 0x1423ae9a0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_TextFieldAutoSize_scalar_deleting_dtor {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void Scaleform_GFx_AS3_Traits_dtor(Object* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Counted* counted);
extern Allocator* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* Scaleform_GFx_AS3_ClassTraits_fl_text_TextFieldAutoSize_scalar_deleting_dtor(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(counted);
            }
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_TextFieldAutoSize_scalar_deleting_dtor

// @f4 0x1423aea10
namespace ns_Scaleform_GFx_AS3_Classes_fl_text_TextFieldAutoSize_scalar_deleting_dtor {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Class_dtor(void* apThis);

void* Scaleform_GFx_AS3_Classes_fl_text_TextFieldAutoSize_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_GFx_AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_text_TextFieldAutoSize_scalar_deleting_dtor

// @f4 0x1423aea50
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_TextFieldType_scalar_deleting_dtor {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void Scaleform_GFx_AS3_Traits_dtor(Object* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Counted* counted);
extern Allocator* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* Scaleform_GFx_AS3_ClassTraits_fl_text_TextFieldType_scalar_deleting_dtor(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(counted);
            }
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_TextFieldType_scalar_deleting_dtor

// @f4 0x1423aeac0
namespace ns_Scaleform_GFx_AS3_Classes_fl_text_TextFieldType_scalar_deleting_dtor {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Class_dtor(void* apThis);

void* Scaleform_GFx_AS3_Classes_fl_text_TextFieldType_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_GFx_AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_text_TextFieldType_scalar_deleting_dtor

// @f4 0x1423aeb00
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_TextFormat_scalar_deleting_dtor {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void Scaleform_GFx_AS3_Traits_dtor(Object* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Counted* counted);
extern Allocator* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* Scaleform_GFx_AS3_ClassTraits_fl_text_TextFormat_scalar_deleting_dtor(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(counted);
            }
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_TextFormat_scalar_deleting_dtor

// @f4 0x1423aeb70
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_text_TextFormat_scalar_deleting_dtor {
// The global heap; slot 12 frees a block.
class ScaleformMemoryHeap {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern ScaleformMemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_text_TextFormat_scalar_deleting_dtor

// @f4 0x1423aebb0
namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextFormat_scalar_deleting_dtor {
// Scaleform::GFx::AS3::Instances::fl_text::TextFormat::`scalar deleting destructor' // src: PDB 1.10.155

extern unsigned __int64 Scaleform_Memory_pGlobalHeap; // Scaleform::Memory::pGlobalHeap // src: PDB 1.10.155

void __fastcall Scaleform_GFx_AS3_Instances_fl_text_TextFormat_dtor(void *thisPtr); // Scaleform::GFx::AS3::Instances::fl_text::TextFormat::~TextFormat // src: PDB 1.10.155

void * __fastcall Scaleform_GFx_AS3_Instances_fl_text_TextFormat_scalar_deleting_dtor(void *thisPtr, int shouldFree) // src: PDB 1.10.155
{
    Scaleform_GFx_AS3_Instances_fl_text_TextFormat_dtor(thisPtr);
    if ((shouldFree & 1) != 0)
    {
        void *heapPtr = (void *)Scaleform_Memory_pGlobalHeap;
        void **vtable = (void **)*(void **)heapPtr;
        ((void(__fastcall **)(void *, void *))vtable)[0x60 / 8](heapPtr, thisPtr);
    }
    return thisPtr;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextFormat_scalar_deleting_dtor

// @f4 0x1423aebf0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_TextFormatAlign_scalar_deleting_dtor {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void Scaleform_GFx_AS3_Traits_dtor(Object* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Counted* counted);
extern Allocator* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* Scaleform_GFx_AS3_ClassTraits_fl_text_TextFormatAlign_scalar_deleting_dtor(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(counted);
            }
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_TextFormatAlign_scalar_deleting_dtor

// @f4 0x1423aec60
namespace ns_Scaleform_GFx_AS3_Classes_fl_text_TextFormatAlign_scalar_deleting_dtor {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Class_dtor(void* apThis);

void* Scaleform_GFx_AS3_Classes_fl_text_TextFormatAlign_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_GFx_AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_text_TextFormatAlign_scalar_deleting_dtor

// @f4 0x1423aeca0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_TextLineMetrics_scalar_deleting_dtor {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void Scaleform_GFx_AS3_Traits_dtor(Object* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Counted* counted);
extern Allocator* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* Scaleform_GFx_AS3_ClassTraits_fl_text_TextLineMetrics_scalar_deleting_dtor(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(counted);
            }
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_TextLineMetrics_scalar_deleting_dtor

// @f4 0x1423aed10
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_text_TextLineMetrics_scalar_deleting_dtor {
// The global heap; slot 12 frees a block.
class ScaleformMemoryHeap {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern ScaleformMemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_text_TextLineMetrics_scalar_deleting_dtor

// @f4 0x1423aed50
namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextLineMetrics_scalar_deleting_dtor {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Instance_dtor(void* apThis);

void* Scaleform_GFx_AS3_Instances_fl_text_TextLineMetrics_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_GFx_AS3_Instance_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextLineMetrics_scalar_deleting_dtor

// @f4 0x1423aed90
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_TextRenderer_scalar_deleting_dtor {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void Scaleform_GFx_AS3_Traits_dtor(Object* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Counted* counted);
extern Allocator* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* Scaleform_GFx_AS3_ClassTraits_fl_text_TextRenderer_scalar_deleting_dtor(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(counted);
            }
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_TextRenderer_scalar_deleting_dtor

// @f4 0x1423aee00
namespace ns_Scaleform_GFx_AS3_Classes_fl_text_TextRenderer_scalar_deleting_dtor {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Class_dtor(void* apThis);

void* Scaleform_GFx_AS3_Classes_fl_text_TextRenderer_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_GFx_AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_text_TextRenderer_scalar_deleting_dtor

// @f4 0x1423aee40
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_TextSnapshot_scalar_deleting_dtor {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void Scaleform_GFx_AS3_Traits_dtor(Object* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Counted* counted);
extern Allocator* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* Scaleform_GFx_AS3_ClassTraits_fl_text_TextSnapshot_scalar_deleting_dtor(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(counted);
            }
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_text_TextSnapshot_scalar_deleting_dtor

// @f4 0x1423aeeb0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_text_TextSnapshot_scalar_deleting_dtor {
// The global heap; slot 12 frees a block.
class ScaleformMemoryHeap {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern ScaleformMemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_text_TextSnapshot_scalar_deleting_dtor

// @f4 0x1423aef60
namespace ns_Scaleform_GFx_AS3_TextSnapshotGlyphVisitor_scalar_deleting_dtor {
extern void* Scaleform_GFx_StaticTextSnapshotData_GlyphVisitor_vftable[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Scaleform_GFx_AS3_TextSnapshotGlyphVisitor_scalar_deleting_dtor(void** apThis, unsigned int auiFlags)
{
	*apThis = Scaleform_GFx_StaticTextSnapshotData_GlyphVisitor_vftable;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_TextSnapshotGlyphVisitor_scalar_deleting_dtor

// @f4 0x1423aef90
namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextFormat_AS3Constructor {
struct Arg2;
struct Object;

struct Member20_Arg2
{
	char data[0x20];
};

struct Member40_Arg2
{
	char data[0x20];
};

struct Member60_Arg2
{
	char data[0x20];
};

struct Member80_Arg2
{
	char data[0x20];
};

struct Membera0_Arg2
{
	char data[0x20];
};

struct Memberc0_Arg2
{
	char data[0x20];
};

struct Membere0_Arg2
{
	char data[0x20];
};

struct Member100_Arg2
{
	char data[0x20];
};

struct Member120_Arg2
{
	char data[0x20];
};

struct Member140_Arg2
{
	char data[0x20];
};

struct Member160_Arg2
{
	char data[0x20];
};

struct Member180_Arg2
{
	char data[0x8];
};

struct Arg2
{
	char pad00[0x20];
	Member20_Arg2 k20;
	Member40_Arg2 k40;
	Member60_Arg2 k60;
	Member80_Arg2 k80;
	Membera0_Arg2 ka0;
	Memberc0_Arg2 kc0;
	Membere0_Arg2 ke0;
	Member100_Arg2 k100;
	Member120_Arg2 k120;
	Member140_Arg2 k140;
	Member160_Arg2 k160;
	Member180_Arg2 k180;
};

struct Member40_Object
{
	char data[0x60];
};

struct Membera0_Object
{
	char data[0x20];
};

struct Memberc0_Object
{
	char data[0x20];
};

struct Membere0_Object
{
	char data[0x20];
};

struct Member100_Object
{
	char data[0x20];
};

struct Member120_Object
{
	char data[0x40];
};

struct Member160_Object
{
	char data[0x20];
};

struct Member180_Object
{
	char data[0x20];
};

struct Member1a0_Object
{
	char data[0x40];
};

struct Member1e0_Object
{
	char data[0x28];
};

struct Member208_Object
{
	char data[0x20];
};

struct Member228_Object
{
	char data[0x20];
};

struct Member248_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x40];
	Member40_Object k40;
	Membera0_Object ka0;
	Memberc0_Object kc0;
	Membere0_Object ke0;
	Member100_Object k100;
	Member120_Object k120;
	Member160_Object k160;
	Member180_Object k180;
	Member1a0_Object k1a0;
	Member1e0_Object k1e0;
	Member208_Object k208;
	Member228_Object k228;
	Member248_Object k248;
};

void Scaleform_GFx_AS3_Object_AS3Constructor();
void Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Value(void*, void*);

void Scaleform_GFx_AS3_Instances_fl_text_TextFormat_AS3Constructor(Object* apThis, unsigned int auiArg1, Arg2* apArg2)
{
	Scaleform_GFx_AS3_Object_AS3Constructor();
	if ((unsigned int)auiArg1 >= 1)
	{
	Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Value(&apThis->ke0, apArg2);
	}
	if ((unsigned int)auiArg1 >= 2)
	{
	Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Value(&apThis->k1e0, &apArg2->k20);
	}
	if ((unsigned int)auiArg1 >= 3)
	{
	Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Value(&apThis->kc0, &apArg2->k40);
	}
	if ((unsigned int)auiArg1 >= 4)
	{
	Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Value(&apThis->ka0, &apArg2->k60);
	}
	if ((unsigned int)auiArg1 >= 5)
	{
	Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Value(&apThis->k100, &apArg2->k80);
	}
	if ((unsigned int)auiArg1 >= 6)
	{
	Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Value(&apThis->k228, &apArg2->ka0);
	}
	if ((unsigned int)auiArg1 >= 7)
	{
	Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Value(&apThis->k248, &apArg2->kc0);
	}
	if ((unsigned int)auiArg1 >= 8)
	{
	Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Value(&apThis->k208, &apArg2->ke0);
	}
	if ((unsigned int)auiArg1 >= 9)
	{
	Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Value(&apThis->k40, &apArg2->k100);
	}
	if ((unsigned int)auiArg1 >= 0xa)
	{
	Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Value(&apThis->k180, &apArg2->k120);
	}
	if ((unsigned int)auiArg1 >= 0xb)
	{
	Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Value(&apThis->k1a0, &apArg2->k140);
	}
	if ((unsigned int)auiArg1 >= 0xc)
	{
	Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Value(&apThis->k120, &apArg2->k160);
	}
	if ((unsigned int)auiArg1 >= 0xd)
	{
	Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Value(&apThis->k160, &apArg2->k180);
	}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextFormat_AS3Constructor

// @f4 0x1423af0f0
namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextLineMetrics_AS3Constructor {
struct Slot {
    uint8_t unk00[0x20];
};

struct Owner {
    uint8_t unk00[0x40];
    uint64_t value40;
    uint64_t value48;
    uint64_t value50;
    uint64_t value58;
    uint64_t value60;
    uint64_t value68;
};

uint8_t* Scaleform_GFx_AS3_Value_Convert2Number(Slot* slot, uint32_t* scratch, uint64_t* value);

void Scaleform_GFx_AS3_Instances_fl_text_TextLineMetrics_AS3Constructor(Owner* owner, uint32_t count, Slot* slots)
{
    uint32_t scratch;
    if (count == 0)
        return;
    if (count >= 1)
        Scaleform_GFx_AS3_Value_Convert2Number(&slots[0], &scratch, &owner->value40);
    if (count >= 2)
        Scaleform_GFx_AS3_Value_Convert2Number(&slots[1], &scratch, &owner->value48);
    if (count >= 3)
        Scaleform_GFx_AS3_Value_Convert2Number(&slots[2], &scratch, &owner->value50);
    if (count >= 4)
        Scaleform_GFx_AS3_Value_Convert2Number(&slots[3], &scratch, &owner->value58);
    if (count >= 5)
        Scaleform_GFx_AS3_Value_Convert2Number(&slots[4], &scratch, &owner->value60);
    if (count >= 6)
        Scaleform_GFx_AS3_Value_Convert2Number(&slots[5], &scratch, &owner->value68);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextLineMetrics_AS3Constructor

// @f4 0x1423af230
namespace ns_Scaleform_GFx_TextField_AppendText {
struct Object;

struct Object
{
	char pad00[0xe0];
	unsigned __int64 ue0;
	char pade8[0x14];
	unsigned int ufc;
};

unsigned __int64 Scaleform_Render_Text_DocView_AppendText(unsigned __int64);

void Scaleform_GFx_TextField_AppendText(Object* apThis)
{
	unsigned __int64 r0 = Scaleform_Render_Text_DocView_AppendText(apThis->ue0);
	unsigned __int64 v0 = r0;
	apThis->ufc = apThis->ufc | 0x10000;
}
}   // namespace ns_Scaleform_GFx_TextField_AppendText

// @f4 0x1423af3e0
namespace ns_Scaleform_HashsetNodeEntry_Clear_AS3_Obj_Text_All {
struct Block
{
    char pad00[8];
    volatile long refCount;     // 0x08
};

class Pool
{
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Release(Block* block);   // slot 12
};

extern Pool* Scaleform_Memory_pGlobalHeap;

struct Handle
{
    int64_t id;                 // 0x00
    char pad08[8];
    uint64_t taggedBlock;       // 0x10

    void Scaleform_HashsetNodeEntry_Clear_AS3_Obj_Text_All();
};

void Handle::Scaleform_HashsetNodeEntry_Clear_AS3_Obj_Text_All()
{
    Block* block = (Block*)(taggedBlock & ~3ull);
    if (_InterlockedDecrement(&block->refCount) == 0)
        Scaleform_Memory_pGlobalHeap->Release(block);
    id = -2;
}
}   // namespace ns_Scaleform_HashsetNodeEntry_Clear_AS3_Obj_Text_All

// @f4 0x1423af6f0
namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextField_CreateStageObject {
namespace Scaleform {
class RefCountNTSImpl {
public:
    virtual ~RefCountNTSImpl();
    void Release() const;

protected:
    long RefCount;
};

class WeakPtrProxy;
class RefCountWeakSupportImpl : public RefCountNTSImpl {
    WeakPtrProxy* pWeakProxy;
};

template <class T> class Ptr {
public:
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
    void Pick(T* object)
    {
        if (pObject)
            pObject->Release();
        pObject = object;
    }

private:
    T* pObject;
};

template <class T, unsigned PageShift, unsigned PagePoolSize, unsigned Stat> class ArrayPagedCC {
public:
    size_t GetSize() const { return Size; }
    const T& Back() const
    {
        const size_t index = Size - 1;
        return Pages[index >> PageShift][index & ((size_t(1) << PageShift) - 1)];
    }

private:
    void* pHeap;
    size_t Size;
    size_t NumPages;
    size_t MaxPages;
    T** Pages;
};

namespace GFx {
class ASIMEManager;
class MemoryContext;
struct MemoryParams;
class InteractiveObject;
class MovieDefImpl;
class Resource;
class CharacterDef;
class AvmDisplayObjBase;
struct CharacterCreateInfo;

class ResourceId {
public:
    enum IdType {
        Id_EmptyTextField = 0x10002
    };

    explicit ResourceId(IdType id) : Id(id) {}
    ResourceId(const ResourceId& other) : Id(other.Id) {}

private:
    unsigned Id;
};

class CharacterDef {
public:
    enum CharacterDefType { Character_Unknown };
};

struct CharacterCreateInfo {
    CharacterDef* pCharDef;
    MovieDefImpl* pBindDefImpl;
    Resource* pResource;
};

class MovieDefImpl {
public:
    CharacterCreateInfo GetCharacterCreateInfo(ResourceId id);
};

class MovieImpl {
public:
    MovieDefImpl* GetMovieDefImpl() const { return pMovieDef; }

private:
    unsigned char movieState[0x48];
    MovieDefImpl* pMovieDef;
};

template <class T> class LogBase {
public:
    virtual ~LogBase();
};

class AvmDisplayObjBase {
public:
    virtual ~AvmDisplayObjBase();
};

class DisplayObjectBase : public RefCountWeakSupportImpl, public LogBase<DisplayObjectBase> {
public:
    AvmDisplayObjBase* GetAvmObj()
    {
        return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<unsigned char*>(this) +
                                                    sizeof(uint32_t) * AvmObjOffset);
    }

private:
    unsigned char displayState[0x4d];
    unsigned char AvmObjOffset;
};

class DisplayObject : public DisplayObjectBase {};

class ASSupport {
public:
    virtual ~ASSupport();
    virtual MovieImpl* CreateMovie(MemoryContext*);
    virtual Ptr<ASIMEManager> CreateASIMEManager();
    virtual MemoryContext* CreateMemoryContext(const char*, const MemoryParams&, bool);
    virtual DisplayObjectBase* CreateCharacterInstance(MovieImpl*, const CharacterCreateInfo&, InteractiveObject*,
                                                       ResourceId, CharacterDef::CharacterDefType);
};

namespace AS3 {
class VMAppDomain;
class VMAbcFile;
class AvmDisplayObj;
namespace Instances { namespace fl_display { class DisplayObject; } }

class MovieRoot {
public:
    MovieImpl* GetMovieImpl() const { return pMovieImpl; }
    ASSupport* GetASSupport() const { return pASSupport; }

private:
    unsigned char rootState[0x10];
    MovieImpl* pMovieImpl;
    ASSupport* pASSupport;
};

namespace Abc {
class File {
public:
    MovieDefImpl* GetMovieDefImpl() const { return pMovieDef; }

private:
    unsigned char fileState[0x170];
    MovieDefImpl* pMovieDef;
};
}

class VMAbcFile {
public:
    const Abc::File& GetAbcFile() const { return *pFile; }

private:
    unsigned char vmFileState[0x98];
    Abc::File* pFile;
};

class CallFrame {
public:
    const VMAbcFile& GetFile() const { return *pFile; }

private:
    unsigned char frameState[0x28];
    VMAbcFile* pFile;
    unsigned char executionState[0x58];
};

class VM {
public:
    typedef ArrayPagedCC<CallFrame, 6, 64, 329> CallStackType;
    const CallStackType& GetCallStack() const { return CallStack; }

private:
    unsigned char vmState[0xe8];
    CallStackType CallStack;
    unsigned char runtimeState[0x1c0];
};

class ASVM : public VM {
public:
    MovieRoot* GetMovieRoot() const { return pMovieRoot; }

private:
    MovieRoot* pMovieRoot;
};

class Traits {
public:
    VM& GetVM() const { return *pVM; }
    VMAppDomain& GetAppDomain() const;

private:
    unsigned char traitsState[0x80];
    VM* pVM;
};

class AvmDisplayObj : public AvmDisplayObjBase {
public:
    void AssignAS3Obj(Instances::fl_display::DisplayObject* object);
    void SetAppDomain(VMAppDomain& domain);
};

inline AvmDisplayObj* ToAvmDisplayObj(GFx::DisplayObject* object)
{
    if (!object)
        return nullptr;
    return static_cast<AvmDisplayObj*>(object->GetAvmObj());
}

namespace Instances {
namespace fl_display {
class DisplayObject {
public:
    virtual GFx::DisplayObject* CreateStageObject();

protected:
    const Traits& GetTraits() const { return *pTraits; }

    unsigned char objectState[0x20];
    const Traits* pTraits;
    unsigned char displayState[0x30];
    Ptr<GFx::DisplayObject> pDispObj;
};
}

namespace fl_text {
class TextField : public fl_display::DisplayObject {
protected:
    virtual GFx::DisplayObject* CreateStageObject();
};

// src: PC_PDB_2019 0x1423af6f0
GFx::DisplayObject* TextField::CreateStageObject()
{
    if (!pDispObj) {
        MovieRoot* root = static_cast<ASVM&>(GetTraits().GetVM()).GetMovieRoot();
        CharacterCreateInfo info = root->GetMovieImpl()->GetMovieDefImpl()->GetCharacterCreateInfo(
            ResourceId(ResourceId::Id_EmptyTextField));
        if (GetTraits().GetVM().GetCallStack().GetSize() > 0)
            info.pBindDefImpl = GetTraits().GetVM().GetCallStack().Back().GetFile().GetAbcFile().GetMovieDefImpl();
        pDispObj.Pick(static_cast<GFx::DisplayObject*>(root->GetASSupport()->CreateCharacterInstance(
            root->GetMovieImpl(), info, nullptr, ResourceId(ResourceId::Id_EmptyTextField),
            CharacterDef::Character_Unknown)));
        AvmDisplayObj* avm = ToAvmDisplayObj(pDispObj);
        avm->AssignAS3Obj(this);
        avm->SetAppDomain(GetTraits().GetAppDomain());
    }
    return pDispObj;
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextField_CreateStageObject

// @f4 0x1423af8c0
namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextFormat_ForEachChild_GC {
// src: PC_PDB_2019 0x1423af8c0

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            template <int Stat>
            class RefCountCollector;

            template <int Stat>
            class RefCountBaseGC;

            // A dynamically typed AS3 value: a tag at the front, the payload
            // behind it.
            class Value
            {
            public:
                // True when the value holds a reference counted object that
                // the collector has to visit.
                bool IsCollectible() const
                {
                    return (int)(Flags & 0x1f) > 10 && ((unsigned char)(Flags >> 9) & 1) == 0;
                }

                unsigned int Flags;     // +0x00
                char         m_payload[0x1c];
            };

            void ForEachChild_GC_Internal(RefCountCollector<328>* prcc, const Value& value,
                void (*pfnForEach)(RefCountCollector<328>*, const RefCountBaseGC<328>**));

            class Object
            {
            public:
                virtual void ForEachChild_GC(RefCountCollector<328>* prcc,
                    void (*pfnForEach)(RefCountCollector<328>*, const RefCountBaseGC<328>**)) const;

            private:
                char m_padObject[0x38];     // +0x08
            };

            namespace Instances
            {
                namespace fl_text
                {
                    class TextFormat : public Object
                    {
                    public:
                        virtual void ForEachChild_GC(RefCountCollector<328>* prcc,
                            void (*pfnForEach)(RefCountCollector<328>*, const RefCountBaseGC<328>**)) const;

                    private:
                        Value                      mAlign;          // +0x40
                        Value                      mBlockIndent;    // +0x60
                        Value                      mBullet;         // +0x80
                        Value                      mBold;           // +0xa0
                        Value                      mColor;          // +0xc0
                        Value                      mFont;           // +0xe0
                        Value                      mItalic;         // +0x100
                        Value                      mIndent;         // +0x120
                        Value                      mKerning;        // +0x140
                        Value                      mLeading;        // +0x160
                        Value                      mLeftMargin;     // +0x180
                        Value                      mRightMargin;    // +0x1a0
                        Value                      mLetterSpacing;  // +0x1c0
                        Value                      mSize;           // +0x1e0
                        const RefCountBaseGC<328>* m_pTabStops;     // +0x200
                        Value                      mTarget;         // +0x208
                        Value                      mUnderline;      // +0x228
                        Value                      mUrl;            // +0x248
                    };
                }
            }
        }
    }
}

// Hands the object references this format owns to the collector, after the
// references of the base class.
void Scaleform::GFx::AS3::Instances::fl_text::TextFormat::ForEachChild_GC(
    Scaleform::GFx::AS3::RefCountCollector<328>* prcc,
    void (*pfnForEach)(Scaleform::GFx::AS3::RefCountCollector<328>*,
        const Scaleform::GFx::AS3::RefCountBaseGC<328>**)) const
{
    Object::ForEachChild_GC(prcc, pfnForEach);

    if (mAlign.IsCollectible())
        Scaleform::GFx::AS3::ForEachChild_GC_Internal(prcc, mAlign, pfnForEach);

    if (mBlockIndent.IsCollectible())
        Scaleform::GFx::AS3::ForEachChild_GC_Internal(prcc, mBlockIndent, pfnForEach);

    if (mBullet.IsCollectible())
        Scaleform::GFx::AS3::ForEachChild_GC_Internal(prcc, mBullet, pfnForEach);

    if (mBold.IsCollectible())
        Scaleform::GFx::AS3::ForEachChild_GC_Internal(prcc, mBold, pfnForEach);

    if (mColor.IsCollectible())
        Scaleform::GFx::AS3::ForEachChild_GC_Internal(prcc, mColor, pfnForEach);

    if (mFont.IsCollectible())
        Scaleform::GFx::AS3::ForEachChild_GC_Internal(prcc, mFont, pfnForEach);

    if (mItalic.IsCollectible())
        Scaleform::GFx::AS3::ForEachChild_GC_Internal(prcc, mItalic, pfnForEach);

    if (mIndent.IsCollectible())
        Scaleform::GFx::AS3::ForEachChild_GC_Internal(prcc, mIndent, pfnForEach);

    if (mKerning.IsCollectible())
        Scaleform::GFx::AS3::ForEachChild_GC_Internal(prcc, mKerning, pfnForEach);

    if (mLeading.IsCollectible())
        Scaleform::GFx::AS3::ForEachChild_GC_Internal(prcc, mLeading, pfnForEach);

    if (mLeftMargin.IsCollectible())
        Scaleform::GFx::AS3::ForEachChild_GC_Internal(prcc, mLeftMargin, pfnForEach);

    if (mRightMargin.IsCollectible())
        Scaleform::GFx::AS3::ForEachChild_GC_Internal(prcc, mRightMargin, pfnForEach);

    if (mLetterSpacing.IsCollectible())
        Scaleform::GFx::AS3::ForEachChild_GC_Internal(prcc, mLetterSpacing, pfnForEach);

    if (mSize.IsCollectible())
        Scaleform::GFx::AS3::ForEachChild_GC_Internal(prcc, mSize, pfnForEach);

    if (m_pTabStops)
        pfnForEach(prcc, (const Scaleform::GFx::AS3::RefCountBaseGC<328>**)&m_pTabStops);

    if (mTarget.IsCollectible())
        Scaleform::GFx::AS3::ForEachChild_GC_Internal(prcc, mTarget, pfnForEach);

    if (mUnderline.IsCollectible())
        Scaleform::GFx::AS3::ForEachChild_GC_Internal(prcc, mUnderline, pfnForEach);

    if (mUrl.IsCollectible())
        Scaleform::GFx::AS3::ForEachChild_GC_Internal(prcc, mUrl, pfnForEach);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextFormat_ForEachChild_GC

// @f4 0x1423afba0
namespace ns_Scaleform_HashsetNodeEntry_Free_AS3_Obj_Text_All {
class DispatchInterface_21 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

extern uint64_t Scaleform_Memory_pGlobalHeap;

void Scaleform_HashsetNodeEntry_Free_AS3_Obj_Text_All(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    const uint32_t atomicValue2 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>((value1 & 0xfffffffffffffffcULL) + 0x8)->fetch_sub(1) - 1);
    if (!(atomicValue2 != 0)) {
        const uint64_t value3 = Scaleform_Memory_pGlobalHeap;
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3);
        reinterpret_cast<DispatchInterface_21*>(value3)->Invoke((value1 & 0xfffffffffffffffcULL));
        *reinterpret_cast<uint64_t*>(arg1) = 0xfffffffffffffffeULL;
        return;
    }
    *reinterpret_cast<uint64_t*>(arg1) = 0xfffffffffffffffeULL;
    return;
}
}   // namespace ns_Scaleform_HashsetNodeEntry_Free_AS3_Obj_Text_All

// @f4 0x1423afcc0
namespace ns_Scaleform_GFx_TextField_GetHScrollOffset {
struct Object
{
    uint8_t unknown000[0xe0];
    uint64_t unknown0e0;
};

extern double real_3fa999999999999a;

uint32_t Scaleform_Render_Text_DocView_GetHScrollOffset(uint64_t value);

double Scaleform_GFx_TextField_GetHScrollOffset(Object* object)
{
    return (double)Scaleform_Render_Text_DocView_GetHScrollOffset(object->unknown0e0) * real_3fa999999999999a;
}
}   // namespace ns_Scaleform_GFx_TextField_GetHScrollOffset

// @f4 0x1423afd80
namespace ns_Scaleform_GFx_TextField_GetMaxHScroll {
struct PlaybackTimer;
uint32_t Scaleform_Render_Text_DocView_GetMaxHScroll(PlaybackTimer* timer);

struct PlaybackState {
    unsigned char playbackData[0xe0];
    PlaybackTimer* timer;

    double Scaleform_GFx_TextField_GetMaxHScroll();
};

double PlaybackState::Scaleform_GFx_TextField_GetMaxHScroll()
{
    const uint32_t remainingTicks = Scaleform_Render_Text_DocView_GetMaxHScroll(timer);
    return remainingTicks * 0.05;
}
}   // namespace ns_Scaleform_GFx_TextField_GetMaxHScroll

// @f4 0x1423aff30
namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextFormat_GetTextFormat {
extern const float real_41a00000;
extern const float real_454ccccd;
extern const double real_4086800000000000;
extern const double real_c086800000000000;

struct ASStringNode {
    const char* pData;
    char metadata[0x10];
    unsigned RefCount;
};

struct StringManager {
    char storage[0x40];
    ASStringNode EmptyStringNode;
};

struct AS3StringManager {
    char builtins[0x208];
    StringManager* pStringManager;
};

struct TextVM {
    char header[0x10];
    AS3StringManager* StringManagerRef;
};

struct TextTraits {
    char header[0x80];
    TextVM* pVM;
};

struct TextValue {
    unsigned Flags;
    char details[0xc];
    void* object;
    char extra[8];

    bool HasValue() const
    {
        unsigned kind = Flags & 31;
        return kind != 0 && ((kind - 12 > 3 && kind != 10) || object != nullptr);
    }
};

struct ParagraphFormat {
    char tabStopsAndMetrics[0x18];
    unsigned short BlockIndent;
    short Indent;
    short Leading;
    unsigned short LeftMargin, RightMargin, PresentMask;
};

struct RenderTextFormat {
    char fontListAndHandle[0x20];
    void* Url;
    char fontData[0x18];
    unsigned Color;
    short LetterSpacing;
    unsigned short FontSize;
    unsigned char FormatFlags;
    unsigned short PresentMask;
};

struct SparseTabStops {
    size_t Length;
};

struct TabStopsArray {
    char objectHeader[0x40];
    SparseTabStops values;
};

struct TextFormat {
    char objectHeader[0x28];
    TextTraits* pTraits;
    char instanceData[0x10];
    TextValue mAlign, mBlockIndent, mBullet, mBold, mColor, mFont, mItalic;
    TextValue mIndent, mKerning, mLeading, mLeftMargin, mRightMargin, mLetterSpacing, mSize;
    TabStopsArray* mTabStops;
    TextValue mTarget, mUnderline, mUrl;
};

struct CheckResult {
    bool success;
};

extern bool Scaleform_GFx_AS3_Value_Convert2Boolean(const TextValue*);
extern void Scaleform_GFx_AS3_Value_Convert2Int32(const TextValue*, CheckResult*, int*);
extern void Scaleform_GFx_AS3_Value_Convert2Number(const TextValue*, CheckResult*, double*);
extern void Scaleform_GFx_AS3_Value_Convert2String_Scaleform_GFx_ASString(const TextValue*, CheckResult*, ASStringNode**);
extern void Scaleform_GFx_AS3_Value_Convert2UInt32(const TextValue*, CheckResult*, unsigned*);
extern void Scaleform_String_Clear(void**);
extern const TextValue* Scaleform_GFx_AS3_Impl_SparseArray_At(const SparseTabStops*, size_t);
extern void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode*);
extern void Scaleform_Render_Text_ParagraphFormat_AllocTabStops(ParagraphFormat*, unsigned);
extern void Scaleform_Render_Text_ParagraphFormat_FreeTabStops(ParagraphFormat*);
extern void Scaleform_Render_Text_TextFormat_SetBold(RenderTextFormat*, bool);
extern void Scaleform_Render_Text_TextFormat_SetFontList_char_u_int64(RenderTextFormat*, const char*, size_t);
extern void Scaleform_Render_Text_TextFormat_SetItalic(RenderTextFormat*, bool);
extern void Scaleform_Render_Text_TextFormat_SetKerning(RenderTextFormat*, bool);
extern void Scaleform_Render_Text_ParagraphFormat_SetTabStopsElement(ParagraphFormat*, unsigned, size_t);
extern void Scaleform_Render_Text_TextFormat_SetUnderline(RenderTextFormat*, bool);
extern void Scaleform_Render_Text_TextFormat_SetUrl_char_u_int64(RenderTextFormat*, const char*, size_t);

// Scaleform::GFx::AS3::Instances::fl_text::TextFormat::GetTextFormat
// src: PC_PDB_2019 0x1423aff30
void Scaleform_GFx_AS3_Instances_fl_text_TextFormat_GetTextFormat(TextFormat* format, ParagraphFormat* parafmt, RenderTextFormat* fmt)
{
    size_t tabIndex = 0;
    AS3StringManager* strings = format->pTraits->pVM->StringManagerRef;
    CheckResult result;
    if (format->mAlign.HasValue()) {
        ASStringNode* value = &strings->pStringManager->EmptyStringNode;
        ++value->RefCount;
        Scaleform_GFx_AS3_Value_Convert2String_Scaleform_GFx_ASString(&format->mAlign, &result, &value);
        ASStringNode* node = value;
        const char* text = node->pData;
        if (strcmp(text, "left") == 0) {
            parafmt->PresentMask &= 0xf9ff;
            parafmt->PresentMask |= 1;
        } else if (strcmp(text, "right") == 0) {
            parafmt->PresentMask &= 0xfbff;
            parafmt->PresentMask |= 0x201;
        } else if (strcmp(text, "center") == 0) {
            parafmt->PresentMask |= 0x601;
        } else if (strcmp(text, "justify") == 0) {
            parafmt->PresentMask &= 0xfdff;
            parafmt->PresentMask |= 0x401;
        } else {
            parafmt->PresentMask &= 0xf9fe;
        }
        if (--node->RefCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(node);
    }

    const int maximumIndent = 720;
    const int minimumIndent = -720;
    if (format->mBlockIndent.HasValue()) {
        int value;
        Scaleform_GFx_AS3_Value_Convert2Int32(&format->mBlockIndent, &result, &value);
        const int clamped = value < 0 ? 0 : (value > maximumIndent ? maximumIndent : value);
        parafmt->PresentMask |= 2;
        parafmt->BlockIndent = static_cast<unsigned short>(clamped);
    } else {
        parafmt->PresentMask &= 0xfffd;
        parafmt->BlockIndent = 0;
    }

    if (format->mBold.HasValue())
        Scaleform_Render_Text_TextFormat_SetBold(fmt, Scaleform_GFx_AS3_Value_Convert2Boolean(&format->mBold));
    else {
        fmt->FormatFlags &= 0xfe;
        fmt->PresentMask &= 0xffef;
    }
    if (format->mItalic.HasValue())
        Scaleform_Render_Text_TextFormat_SetItalic(fmt, Scaleform_GFx_AS3_Value_Convert2Boolean(&format->mItalic));
    else {
        fmt->FormatFlags &= 0xfd;
        fmt->PresentMask &= 0xffdf;
    }
    if (format->mUnderline.HasValue())
        Scaleform_Render_Text_TextFormat_SetUnderline(fmt, Scaleform_GFx_AS3_Value_Convert2Boolean(&format->mUnderline));
    else {
        fmt->FormatFlags &= 0xfb;
        fmt->PresentMask &= 0xffbf;
    }
    if (format->mBullet.HasValue()) {
        if (Scaleform_GFx_AS3_Value_Convert2Boolean(&format->mBullet))
            parafmt->PresentMask |= 0x8000;
        else
            parafmt->PresentMask &= 0x7fff;
        parafmt->PresentMask |= 0x80;
    } else {
        parafmt->PresentMask &= 0x7f7f;
    }
    if (format->mColor.HasValue()) {
        unsigned value;
        Scaleform_GFx_AS3_Value_Convert2UInt32(&format->mColor, &result, &value);
        fmt->Color &= 0xff000000;
        fmt->Color |= value & 0xffffff;
        fmt->PresentMask |= 1;
    } else {
        fmt->Color = 0xff000000;
        fmt->PresentMask &= 0xfffe;
    }
    if (format->mFont.HasValue()) {
        ASStringNode* value = &strings->pStringManager->EmptyStringNode;
        ++value->RefCount;
        Scaleform_GFx_AS3_Value_Convert2String_Scaleform_GFx_ASString(&format->mFont, &result, &value);
        Scaleform_Render_Text_TextFormat_SetFontList_char_u_int64(fmt, value->pData, size_t(-1));
        ASStringNode* node = value;
        if (--node->RefCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(node);
    } else {
        fmt->PresentMask &= 0xeffb;
    }
    if (format->mIndent.HasValue()) {
        int value;
        Scaleform_GFx_AS3_Value_Convert2Int32(&format->mIndent, &result, &value);
        const int clamped = value < minimumIndent ? minimumIndent : (value > maximumIndent ? maximumIndent : value);
        parafmt->PresentMask |= 4;
        parafmt->Indent = static_cast<short>(clamped);
    } else {
        parafmt->Indent = 0;
        parafmt->PresentMask &= 0xfffb;
    }
    if (format->mLeading.HasValue()) {
        int value;
        Scaleform_GFx_AS3_Value_Convert2Int32(&format->mLeading, &result, &value);
        int leading = minimumIndent;
        if (value >= minimumIndent)
            leading = value > maximumIndent ? maximumIndent : value;
        parafmt->PresentMask |= 8;
        parafmt->Leading = static_cast<short>(leading);
    } else {
        parafmt->PresentMask &= 0xfff7;
        parafmt->Leading = 0;
    }
    if (format->mLeftMargin.HasValue()) {
        int value;
        Scaleform_GFx_AS3_Value_Convert2Int32(&format->mLeftMargin, &result, &value);
        const int clamped = value < 0 ? 0 : (value > maximumIndent ? maximumIndent : value);
        parafmt->PresentMask |= 0x10;
        parafmt->LeftMargin = static_cast<unsigned short>(clamped);
    } else {
        parafmt->LeftMargin = 0;
        parafmt->PresentMask &= 0xffef;
    }
    if (format->mRightMargin.HasValue()) {
        int value;
        Scaleform_GFx_AS3_Value_Convert2Int32(&format->mRightMargin, &result, &value);
        const int clamped = value < 0 ? 0 : (value > maximumIndent ? maximumIndent : value);
        parafmt->PresentMask |= 0x20;
        parafmt->RightMargin = static_cast<unsigned short>(clamped);
    } else {
        parafmt->RightMargin = 0;
        parafmt->PresentMask &= 0xffdf;
    }
    if (format->mSize.HasValue()) {
        int value;
        Scaleform_GFx_AS3_Value_Convert2Int32(&format->mSize, &result, &value);
        if (value >= 0) {
            if (value < 128) {
                float pixels = static_cast<float>(static_cast<unsigned>(value));
                __int64 twips = pixels < real_454ccccd ? static_cast<__int64>(pixels * 20.0f) : 65535;
                fmt->PresentMask |= 8;
                fmt->FontSize = static_cast<unsigned short>(twips);
            } else {
                fmt->PresentMask |= 8;
                fmt->FontSize = 127 * 20;
            }
        }
    } else {
        fmt->FontSize = 0;
        fmt->PresentMask &= 0xfff7;
    }
    if (format->mUrl.HasValue()) {
        ASStringNode* value = &strings->pStringManager->EmptyStringNode;
        ++value->RefCount;
        Scaleform_GFx_AS3_Value_Convert2String_Scaleform_GFx_ASString(&format->mUrl, &result, &value);
        Scaleform_Render_Text_TextFormat_SetUrl_char_u_int64(fmt, value->pData, size_t(-1));
        ASStringNode* node = value;
        if (--node->RefCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(node);
    } else {
        Scaleform_String_Clear(&fmt->Url);
        fmt->PresentMask &= 0xfeff;
    }
    if (format->mLetterSpacing.HasValue()) {
        double value;
        Scaleform_GFx_AS3_Value_Convert2Number(&format->mLetterSpacing, &result, &value);
        const double minimum = real_c086800000000000;
        double pixels = value;
        if (minimum > pixels)
            pixels = minimum;
        else if (pixels > real_4086800000000000)
            pixels = real_4086800000000000;
        fmt->PresentMask |= 2;
        fmt->LetterSpacing = static_cast<short>(static_cast<float>(pixels) * real_41a00000);
    } else {
        fmt->LetterSpacing = 0;
        fmt->PresentMask &= 0xfffd;
    }
    if (format->mKerning.HasValue())
        Scaleform_Render_Text_TextFormat_SetKerning(fmt, Scaleform_GFx_AS3_Value_Convert2Boolean(&format->mKerning));
    else {
        fmt->FormatFlags &= 0xf7;
        fmt->PresentMask &= 0xff7f;
    }
    if (format->mTabStops) {
        size_t length = format->mTabStops->values.Length;
        Scaleform_Render_Text_ParagraphFormat_AllocTabStops(parafmt, static_cast<unsigned>(length));
        parafmt->PresentMask |= 0x40;
        for (; tabIndex < length; ++tabIndex) {
            double value;
            Scaleform_GFx_AS3_Value_Convert2Number(Scaleform_GFx_AS3_Impl_SparseArray_At(&format->mTabStops->values, tabIndex), &result, &value);
            Scaleform_Render_Text_ParagraphFormat_SetTabStopsElement(parafmt, static_cast<unsigned>(tabIndex), static_cast<__int64>(value));
        }
    } else {
        Scaleform_Render_Text_ParagraphFormat_FreeTabStops(parafmt);
        parafmt->PresentMask &= 0xffbf;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextFormat_GetTextFormat

// @f4 0x1423b06e0
namespace ns_Scaleform_GFx_AS3_AvmTextField_CSSHolder_GetTextStyleManager {
struct LinkedState
{
    uint8_t pad00[0x58];
    uint8_t settings[0x10];  // 0x58
};

struct StateHolder
{
    uint8_t pad00[0x28];
    LinkedState* state;  // 0x28

    void* Scaleform_GFx_AS3_AvmTextField_CSSHolder_GetTextStyleManager();
};

// Returns the linked state's settings block, or null when there is no state.
void* StateHolder::Scaleform_GFx_AS3_AvmTextField_CSSHolder_GetTextStyleManager()
{
    return state ? state->settings : 0;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmTextField_CSSHolder_GetTextStyleManager

// @f4 0x1423b06f0
namespace ns_Scaleform_GFx_AS3_Instances_fl_text_StyleSheet_GetTypeInfo {
extern char Scaleform_GFx_AS3_fl_text_StyleSheetTI;

class BGSProcedureRangeExecState
{
public:
    const void* Scaleform_GFx_AS3_Instances_fl_text_StyleSheet_GetTypeInfo() const;
};

const void* BGSProcedureRangeExecState::Scaleform_GFx_AS3_Instances_fl_text_StyleSheet_GetTypeInfo() const
{
    return &Scaleform_GFx_AS3_fl_text_StyleSheetTI;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_text_StyleSheet_GetTypeInfo

// @f4 0x1423b0700
namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextFormat_GetTypeInfo {
extern char Scaleform_GFx_AS3_fl_text_TextFormatTI;

class BGSProcedureRangeExecState
{
public:
    const void* Scaleform_GFx_AS3_Instances_fl_text_TextFormat_GetTypeInfo() const;
};

const void* BGSProcedureRangeExecState::Scaleform_GFx_AS3_Instances_fl_text_TextFormat_GetTypeInfo() const
{
    return &Scaleform_GFx_AS3_fl_text_TextFormatTI;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextFormat_GetTypeInfo

// @f4 0x1423b0710
namespace ns_Scaleform_GFx_AS3_UnboxArgV0_GetVM_AS3_Obj_Text_All {
__int64 Scaleform_GFx_AS3_UnboxArgV0_GetVM_AS3_Obj_Text_All(const __int64* value)
{
    return *value;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV0_GetVM_AS3_Obj_Text_All

// @f4 0x1423b0720
namespace ns_Scaleform_GFx_AS3_UnboxArgV0_GetVM_AS3_Obj_Text_All_2 {
__int64 Scaleform_GFx_AS3_UnboxArgV0_GetVM_AS3_Obj_Text_All_2(const __int64* value)
{
    return *value;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV0_GetVM_AS3_Obj_Text_All_2

// @f4 0x1423b0730
namespace ns_Scaleform_GFx_AS3_UnboxArgV0_GetVM_AS3_Obj_Text_All_3 {
__int64 Scaleform_GFx_AS3_UnboxArgV0_GetVM_AS3_Obj_Text_All_3(const __int64* value)
{
    return *value;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV0_GetVM_AS3_Obj_Text_All_3

// @f4 0x1423b0740
namespace ns_Scaleform_GFx_TextField_GetVScrollOffset {
// Scaleform_GFx_TextField_GetVScrollOffset: passes the call on to the object held at +0xE0.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00

    void Scaleform_Render_Text_DocView_GetVScrollOffset();
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    Inner* inner;  // E0

    void Scaleform_GFx_TextField_GetVScrollOffset();
};

void Object::Scaleform_GFx_TextField_GetVScrollOffset()
{
    inner->Scaleform_Render_Text_DocView_GetVScrollOffset();
}
}   // namespace ns_Scaleform_GFx_TextField_GetVScrollOffset

// @f4 0x1423b0750
namespace ns_Scaleform_GFx_AS3_AvmTextField_CSSHolder_HasASStyleSheet {
struct Object
{
    void *field00;
    void *field08;
    void *field10;
    void *field18;
    void *field20;
    void *value;
};

int Scaleform_GFx_AS3_AvmTextField_CSSHolder_HasASStyleSheet(Object *object)
{
    return object->value != 0;
}
}   // namespace ns_Scaleform_GFx_AS3_AvmTextField_CSSHolder_HasASStyleSheet

// @f4 0x1423b0760
namespace ns_Scaleform_GFx_TextField_HasBackground {
struct Scaleform_GFx_TextField_HasBackground_Data
{
    uint8_t  unk000[0x13c];
    volatile uint32_t flags; // 0x13c, updated by other threads
};

// Reasoned: whether the top byte of the data's flags is nonzero.
struct Scaleform_GFx_TextField_HasBackground_Owner
{
    bool Scaleform_GFx_TextField_HasBackground() const;

    uint8_t             unk00[0xe0];
    Scaleform_GFx_TextField_HasBackground_Data* data; // 0xe0
};

bool Scaleform_GFx_TextField_HasBackground_Owner::Scaleform_GFx_TextField_HasBackground() const
{
    return (uint8_t)(data->flags >> 24) != 0;
}
}   // namespace ns_Scaleform_GFx_TextField_HasBackground

// @f4 0x1423b0780
namespace ns_Scaleform_GFx_TextField_HasBorder {
// src: reasoned
struct Data
{
    uint8_t  unk000[0x138];
    volatile uint32_t packed; // 0x138, shared state; the top byte is a count
};

// src: reasoned
struct Owner
{
    bool Scaleform_GFx_TextField_HasBorder() const;

    uint8_t         unk00[0xE0];
    Data* data; // 0xE0
};

// Whether the data's top-byte count is non-zero.
bool Owner::Scaleform_GFx_TextField_HasBorder() const
{
    return (uint8_t)(data->packed >> 24) != 0;
}
}   // namespace ns_Scaleform_GFx_TextField_HasBorder

// @f4 0x1423b07a0
namespace ns_Scaleform_GFx_TextField_HasMaxLength {
struct Scaleform_GFx_TextField_HasMaxLength_Data
{
    uint8_t  unk00[0xc8];
    uint32_t count; // 0xc8
};

// Reasoned: whether the data at 0xe0 has a nonzero count.
struct Scaleform_GFx_TextField_HasMaxLength_Owner
{
    bool Scaleform_GFx_TextField_HasMaxLength() const;

    uint8_t             unk00[0xe0];
    Scaleform_GFx_TextField_HasMaxLength_Data* data; // 0xe0
};

bool Scaleform_GFx_TextField_HasMaxLength_Owner::Scaleform_GFx_TextField_HasMaxLength() const
{
    return data->count != 0;
}
}   // namespace ns_Scaleform_GFx_TextField_HasMaxLength

// @f4 0x1423b07c0
namespace ns_Scaleform_GFx_AS3_Instances_fl_text_Font_InitInstance {
extern bool Scaleform_GFx_AS3_Instances_fl_text_Font_CreateLibraryObject(void* context);

void Scaleform_GFx_AS3_Instances_fl_text_Font_InitInstance(void* context, bool enabled)
{
    if (!enabled)
        Scaleform_GFx_AS3_Instances_fl_text_Font_CreateLibraryObject(context);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_text_Font_InitInstance

// @f4 0x1423b07d0
namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextField_InitInstance {
void Scaleform_GFx_AS3_Instances_fl_text_TextField_CreateStageObject(void* self);
void Scaleform_GFx_TextField_SetTextValue(void* target, const char* name, uint8_t flag, uint8_t value);
extern const char string_2[];
extern double real_4059000000000000;

struct Node
{
    unsigned char unk00[0x60];
    struct Target* target;
};

struct Target
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168(double value) = 0;
    virtual void unk170();
    virtual void unk178(double value) = 0;
};

void Scaleform_GFx_AS3_Instances_fl_text_TextField_InitInstance(Node* node, uint8_t flag)
{
    if (flag != 0)
        return;
    Scaleform_GFx_AS3_Instances_fl_text_TextField_CreateStageObject(node);
    Target* target = node->target;
    target->unk168(real_4059000000000000);
    target->unk178(real_4059000000000000);
    Scaleform_GFx_TextField_SetTextValue(target, string_2, 1, 1);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextField_InitInstance

// @f4 0x1423b0910
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_text_CSMSettings_MakeInstance {
namespace Scaleform {
template <class T>
class Pickable_3b0910
{
public:
    Pickable_3b0910(T* p) : pV(p) {}
    T* pV;
};

namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_text {
class CSMSettings;
}
}

namespace InstanceTraits {
class Traits
{
public:
    void* Alloc() const;
};

namespace fl_text {
class CSMSettings : public Traits
{
public:
    static Pickable_3b0910<Instances::fl_text::CSMSettings> MakeInstance(CSMSettings& t);
};
}
}
}
}
}

extern char Scaleform_GFx_AS3_Instances_fl_text_CSMSettings_vftable;

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_text {
class CSMSettings
{
public:
    void* vtable;
    uint8_t pad08[0x38];
    void* m40;
    void* m48;
    void* m50;
};
}
}
}
}
}

void* Scaleform_GFx_AS3_Traits_Alloc(void* source);
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(Scaleform::GFx::AS3::Instances::fl_text::CSMSettings* created, void* source);

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace InstanceTraits {
namespace fl_text {
// src: PC_PDB_2019 0x1423b0910
Pickable_3b0910<Instances::fl_text::CSMSettings> CSMSettings::MakeInstance(CSMSettings& t)
{
    void* mem = Scaleform_GFx_AS3_Traits_Alloc(&t);
    Instances::fl_text::CSMSettings* created = (Instances::fl_text::CSMSettings*)mem;
    if (mem != 0)
    {
        Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(created, &t);
        created->vtable = &Scaleform_GFx_AS3_Instances_fl_text_CSMSettings_vftable;
        created->m40 = 0;
        created->m48 = 0;
        created->m50 = 0;
    }
    return Pickable_3b0910<Instances::fl_text::CSMSettings>(created);
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_text_CSMSettings_MakeInstance

// @f4 0x1423b0990
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_text_Font_MakeInstance {
void* Scaleform_GFx_AS3_Traits_Alloc(void* object);
void* Scaleform_GFx_AS3_Instances_fl_text_Font_ctor(void* object, void* source);

struct ResultHolder
{
    void* unknown000;
};

ResultHolder* Scaleform_GFx_AS3_InstanceTraits_fl_text_Font_MakeInstance(ResultHolder* output, void* source)
{
    void* found = Scaleform_GFx_AS3_Traits_Alloc(source);
    if (found)
    {
        output->unknown000 = Scaleform_GFx_AS3_Instances_fl_text_Font_ctor(found, source);
        return output;
    }
    output->unknown000 = 0;
    return output;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_text_Font_MakeInstance

// @f4 0x1423b09e0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_text_StaticText_MakeInstance {
extern unsigned char Scaleform_GFx_AS3_Instances_fl_text_StaticText_vftable[];

struct CreatedObject
{
    unsigned char* unknown000;
};

struct ObjectOutput
{
    CreatedObject* object;
};

CreatedObject* Scaleform_GFx_AS3_Traits_Alloc(void* source);
void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor(CreatedObject* object, void* source);

ObjectOutput* Scaleform_GFx_AS3_InstanceTraits_fl_text_StaticText_MakeInstance(ObjectOutput* output, void* source)
{
    CreatedObject* object = Scaleform_GFx_AS3_Traits_Alloc(source);
    if (object != NULL)
    {
        Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor(object, source);
        output->object = object;
        object->unknown000 = Scaleform_GFx_AS3_Instances_fl_text_StaticText_vftable;
        return output;
    }
    output->object = NULL;
    return output;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_text_StaticText_MakeInstance

// @f4 0x1423b0a50
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_text_StyleSheet_MakeInstance {
extern "C" const void* const Scaleform_GFx_AS3_Instances_fl_text_StyleSheet_vftable[];
extern "C" const void* const Scaleform_GFx_Text_StyleManager_vftable[];
extern "C" void Scaleform_StringLH_ctor_void(void* self);

namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}

private:
    T* pV;
};

namespace GFx
{
namespace Text
{
struct StyleManagerBase
{
    const void* const* baseState;
};

struct StyleKey
{
    int kind;
    char keyState[4];
    char name[8];
    char keyTail[8];
};

struct StyleManager
{
    StyleManagerBase base;
    void* styles;
    StyleKey tempKey;
    int state;
    char managerTail[4];
};
}

namespace AS3
{
class Traits
{
public:
    void* Alloc() const;
};

namespace InstanceTraits
{
class Traits : public AS3::Traits {};
namespace fl
{
class Object : public Traits {};
}
namespace fl_events
{
class Event : public fl::Object {};
class EventDispatcher : public Event {};
}
}

namespace Instances
{
namespace fl_events
{
class EventDispatcher
{
public:
protected:
    __declspec(nothrow) explicit EventDispatcher(InstanceTraits::Traits& traits);

    const void* const* vtable;

private:
    char objectState[0x50];
};
}
namespace fl_text
{
class StyleSheet : public fl_events::EventDispatcher
{
public:
    explicit StyleSheet(InstanceTraits::Traits& traits) : EventDispatcher(traits)
    {
        ((const void**)this)[0] = Scaleform_GFx_AS3_Instances_fl_text_StyleSheet_vftable;
        const void* const** base = &cssBase;
        *base = Scaleform_GFx_Text_StyleManager_vftable;
        cssStyles = 0;
        cssKind = 2;
        Scaleform_StringLH_ctor_void(cssName);
        cssState = 0;
    }

private:
    const void* const* cssBase;
    void* cssStyles;
    int cssKind;
    char cssPad[4];
    char cssName[8];
    char cssKeyTail[8];
    int cssState;
};
}
}

namespace InstanceTraits
{
namespace fl_text
{
class StyleSheet : public fl_events::EventDispatcher
{
public:
    static Pickable<Instances::fl_text::StyleSheet> MakeInstance(StyleSheet& t);
};

// src: PC_PDB_2019 0x1423b0a50
Pickable<Instances::fl_text::StyleSheet> StyleSheet::MakeInstance(StyleSheet& t)
{
    void* storage = t.Alloc();
    return Pickable<Instances::fl_text::StyleSheet>(
        storage ? new (storage) Instances::fl_text::StyleSheet(t) : 0);
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_text_StyleSheet_MakeInstance

// @f4 0x1423b0ae0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_text_TextField_MakeInstance {
extern unsigned char Scaleform_GFx_AS3_Instances_fl_text_TextField_vftable[];

struct CreatedObject
{
    unsigned char* unknown000;
};

struct ObjectOutput
{
    CreatedObject* object;
};

CreatedObject* Scaleform_GFx_AS3_Traits_Alloc(void* source);
void Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_ctor(CreatedObject* object, void* source);

ObjectOutput* Scaleform_GFx_AS3_InstanceTraits_fl_text_TextField_MakeInstance(ObjectOutput* output, void* source)
{
    CreatedObject* object = Scaleform_GFx_AS3_Traits_Alloc(source);
    if (object != NULL)
    {
        Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_ctor(object, source);
        output->object = object;
        object->unknown000 = Scaleform_GFx_AS3_Instances_fl_text_TextField_vftable;
        return output;
    }
    output->object = NULL;
    return output;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_text_TextField_MakeInstance

// @f4 0x1423b0b50
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_text_TextFormat_MakeInstance {
void *Scaleform_GFx_AS3_Traits_Alloc(void *key);
void *Scaleform_GFx_AS3_Instances_fl_text_TextFormat_ctor(void *parent, void *key);

void **Scaleform_GFx_AS3_InstanceTraits_fl_text_TextFormat_MakeInstance(void **slot, void *key)
{
    void *parent = Scaleform_GFx_AS3_Traits_Alloc(key);
    if (parent)
        *slot = Scaleform_GFx_AS3_Instances_fl_text_TextFormat_ctor(parent, key);
    else
        *slot = 0;
    return slot;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_text_TextFormat_MakeInstance

// @f4 0x1423b0ba0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_text_TextLineMetrics_MakeInstance {
struct TargetObj {
    void* vtable;
    uint8_t unk_08[0x38];
    uint64_t unk_40;
    uint64_t unk_48;
    uint64_t unk_50;
    uint64_t unk_58;
    uint64_t unk_60;
    uint64_t unk_68;
};

struct OutHolder {
    TargetObj* ptr;
    OutHolder(TargetObj* p) : ptr(p) {}
};

extern void* Scaleform_GFx_AS3_Instances_fl_text_TextLineMetrics_vftable;
TargetObj* Scaleform_GFx_AS3_Traits_Alloc(void* arg);
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(TargetObj* obj, void* arg);

OutHolder Scaleform_GFx_AS3_InstanceTraits_fl_text_TextLineMetrics_MakeInstance(void* arg) {
    TargetObj* obj = Scaleform_GFx_AS3_Traits_Alloc(arg);
    if (obj) {
        Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(obj, arg);
        obj->vtable = &Scaleform_GFx_AS3_Instances_fl_text_TextLineMetrics_vftable;
        obj->unk_40 = 0;
        obj->unk_48 = 0;
        obj->unk_50 = 0;
        obj->unk_58 = 0;
        obj->unk_60 = 0;
        obj->unk_68 = 0;
    }
    return OutHolder(obj);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_text_TextLineMetrics_MakeInstance

// @f4 0x1423b0c20
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_text_TextSnapshot_MakeInstance {
// src: PDB 1.10.155

// Head of an AS3 instance object: the vtable pointer and the traits pointer come
// from the AS3 object base; the dynamic-attribute hash and the user-data holder
// follow it. The derived instance data starts right after this part.
struct AS3ObjectHeader
{
    const void *__vftable;
    void *pTraits;
    int64_t dynAttrs[5];
    void *pUserDataHolder;
};

void *Scaleform_GFx_AS3_Traits_Alloc(void *traits);                     // Scaleform::GFx::AS3::Traits::Alloc
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(void *object, void *traits);        // Scaleform::GFx::AS3::Instances::fl::Object::Object
void Scaleform_GFx_StaticTextSnapshotData_ctor(void *snapshotData);                // Scaleform::GFx::StaticTextSnapshotData::StaticTextSnapshotData

extern const void *Scaleform_GFx_AS3_Instances_fl_text_TextSnapshot_vftable[];                    // TextSnapshot vtable

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl_text
{
struct TextSnapshot;
}
}

template <class T>
struct Pickable
{
    T *pV;
};

namespace InstanceTraits
{
namespace fl_text
{
struct TextSnapshot
{
    static Scaleform::GFx::AS3::Pickable<Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot> *
    MakeInstance(Scaleform::GFx::AS3::Pickable<Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot> *result,
                 TextSnapshot *t);
};
}
}
}
}
}

Scaleform::GFx::AS3::Pickable<Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot> *
Scaleform::GFx::AS3::InstanceTraits::fl_text::TextSnapshot::MakeInstance(
    Scaleform::GFx::AS3::Pickable<Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot> *result,
    Scaleform::GFx::AS3::InstanceTraits::fl_text::TextSnapshot *t)
{
    AS3ObjectHeader *instance = (AS3ObjectHeader *)Scaleform_GFx_AS3_Traits_Alloc(t);

    if (instance != nullptr)
    {
        Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(instance, t);
        instance->__vftable = Scaleform_GFx_AS3_Instances_fl_text_TextSnapshot_vftable;
        Scaleform_GFx_StaticTextSnapshotData_ctor((char *)instance + sizeof(AS3ObjectHeader));
        result->pV = (Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot *)instance;
    }
    else
    {
        result->pV = nullptr;
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_text_TextSnapshot_MakeInstance

// @f4 0x1423b0ca0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_text_CSMSettings_MakeObject {
struct Traits;

extern const void* Scaleform_GFx_AS3_Instances_fl_text_CSMSettings_vftable[];

struct Instance
{
    const void* const* vtable;
    uint8_t unk08[0x38];
    void* unk40;
    void* unk48;
    void* unk50;
};

void* Scaleform_GFx_AS3_Traits_Alloc(Traits& traits);
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(Instance* object, Traits& traits);

struct InstancePointer
{
    Instance* object;

    void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(Instance* other);
};

struct InstanceTraits
{
    void Scaleform_GFx_AS3_InstanceTraits_fl_text_CSMSettings_MakeObject(InstancePointer& result, Traits& traits);
};

void InstanceTraits::Scaleform_GFx_AS3_InstanceTraits_fl_text_CSMSettings_MakeObject(InstancePointer& result, Traits& traits)
{
    void* memory = Scaleform_GFx_AS3_Traits_Alloc(traits);
    Instance* object;
    if (memory)
    {
        object = static_cast<Instance*>(memory);
        Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(object, traits);
        object->vtable = Scaleform_GFx_AS3_Instances_fl_text_CSMSettings_vftable;
        object->unk40 = 0;
        object->unk48 = 0;
        object->unk50 = 0;
    }
    else
    {
        object = 0;
    }
    result.Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(object);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_text_CSMSettings_MakeObject

// @f4 0x1423b0d10
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_text_Font_MakeObject {
void* Scaleform_GFx_AS3_Traits_Alloc(void* object);
void* Scaleform_GFx_AS3_Instances_fl_text_Font_ctor(void* object, void* source);
void* Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void* destination, void* value);

void* Scaleform_GFx_AS3_InstanceTraits_fl_text_Font_MakeObject(void* object, void* destination, void* source)
{
    void* found = Scaleform_GFx_AS3_Traits_Alloc(source);
    if (found)
        found = Scaleform_GFx_AS3_Instances_fl_text_Font_ctor(found, source);
    return Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(destination, found);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_text_Font_MakeObject

// @f4 0x1423b0d50
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_text_StaticText_MakeObject {
extern unsigned char Scaleform_GFx_AS3_Instances_fl_text_StaticText_vftable[];

struct CreatedObject
{
    unsigned char* unknown000;
};

CreatedObject* Scaleform_GFx_AS3_Traits_Alloc(void* source);
void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor(CreatedObject* object, void* source);
void* Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void* output, CreatedObject* object);

void* Scaleform_GFx_AS3_InstanceTraits_fl_text_StaticText_MakeObject(void* object, void* output, void* source)
{
    CreatedObject* created = Scaleform_GFx_AS3_Traits_Alloc(source);
    if (created != NULL)
    {
        Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor(created, source);
        created->unknown000 = Scaleform_GFx_AS3_Instances_fl_text_StaticText_vftable;
    }
    else
    {
        created = NULL;
    }
    return Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(output, created);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_text_StaticText_MakeObject

// @f4 0x1423b0db0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_text_StyleSheet_MakeObject {
// src: PC_PDB_2019 0x1423b0db0 (declaration types; members are read and written at byte offsets)

extern uint8_t Scaleform_GFx_Text_StyleManager_vftable[];
extern uint8_t Scaleform_GFx_AS3_Instances_fl_text_StyleSheet_vftable[];
uint8_t* Scaleform_GFx_AS3_Traits_Alloc(uint8_t*);
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(uint8_t*, uint8_t*);
void Scaleform_StringLH_ctor_void(uint8_t*);
void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ctor(uint8_t*, uint8_t*);

void Scaleform_GFx_AS3_InstanceTraits_fl_text_StyleSheet_MakeObject(uint8_t* self, uint8_t* a1, uint8_t* a2)
{
    uint8_t* v0;
    uint8_t* r0;
    r0 = Scaleform_GFx_AS3_Traits_Alloc(a2);
    if (((uint64_t)r0 != (uint64_t)0)) {
        Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ctor(r0, a2);
        *(uint64_t*)(r0) = (uint64_t)Scaleform_GFx_AS3_Instances_fl_text_StyleSheet_vftable;
        *(uint64_t*)(r0 + 0x58) = (uint64_t)Scaleform_GFx_Text_StyleManager_vftable;
        ((uint64_t*)(r0 + 0x60))[0] = (uint64_t)0;
        *(uint32_t*)(r0 + 0x68) = 2;
        Scaleform_StringLH_ctor_void((r0 + 0x70));
        *(uint32_t*)(r0 + 0x80) = 0;
        v0 = r0;
    } else {
        v0 = 0;
    }
    Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(a1, v0);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_text_StyleSheet_MakeObject

// @f4 0x1423b0e40
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_text_TextField_MakeObject {
extern unsigned char Scaleform_GFx_AS3_Instances_fl_text_TextField_vftable[];

struct CreatedObject
{
    unsigned char* unknown000;
};

CreatedObject* Scaleform_GFx_AS3_Traits_Alloc(void* source);
void Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_ctor(CreatedObject* object, void* source);
void* Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void* output, CreatedObject* object);

void* Scaleform_GFx_AS3_InstanceTraits_fl_text_TextField_MakeObject(void* object, void* output, void* source)
{
    CreatedObject* created = Scaleform_GFx_AS3_Traits_Alloc(source);
    if (created != NULL)
    {
        Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_ctor(created, source);
        created->unknown000 = Scaleform_GFx_AS3_Instances_fl_text_TextField_vftable;
    }
    else
    {
        created = NULL;
    }
    return Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(output, created);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_text_TextField_MakeObject

// @f4 0x1423b0ea0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_text_TextFormat_MakeObject {
struct Owner;
struct Target;
struct Node;

Node* Scaleform_GFx_AS3_Traits_Alloc(Target* target);
Node* Scaleform_GFx_AS3_Instances_fl_text_TextFormat_ctor(Node* node, Target* target);
void* Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(Owner* owner, Node* node);

// Finds the target's node, resolves it against the target, and hands the result to the owner.
void* Scaleform_GFx_AS3_InstanceTraits_fl_text_TextFormat_MakeObject(void* context, Owner* owner, Target* target)
{
    Node* node = Scaleform_GFx_AS3_Traits_Alloc(target);
    if (node)
    {
        node = Scaleform_GFx_AS3_Instances_fl_text_TextFormat_ctor(node, target);
    }
    return Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(owner, node);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_text_TextFormat_MakeObject

// @f4 0x1423b0ee0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_text_TextLineMetrics_MakeObject {
extern unsigned char Scaleform_GFx_AS3_Instances_fl_text_TextLineMetrics_vftable[];

struct CreatedObject
{
    unsigned char* unknown000;
    uint8_t unknown008[0x38];
    uint64_t unknown040;
    uint64_t unknown048;
    uint64_t unknown050;
    uint64_t unknown058;
    uint64_t unknown060;
    uint64_t unknown068;
};

CreatedObject* Scaleform_GFx_AS3_Traits_Alloc(void* context);
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(CreatedObject* object, void* context);
void* Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void* source, CreatedObject* object);

void* Scaleform_GFx_AS3_InstanceTraits_fl_text_TextLineMetrics_MakeObject(void* output, void* source, void* context)
{
    CreatedObject* created = Scaleform_GFx_AS3_Traits_Alloc(context);
    if (created != NULL)
    {
        Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(created, context);
        created->unknown000 = Scaleform_GFx_AS3_Instances_fl_text_TextLineMetrics_vftable;
        created->unknown040 = 0;
        created->unknown048 = 0;
        created->unknown050 = 0;
        created->unknown058 = 0;
        created->unknown060 = 0;
        created->unknown068 = 0;
    }
    else
    {
        created = NULL;
    }
    return Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(source, created);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_text_TextLineMetrics_MakeObject

// @f4 0x1423b0f60
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_text_TextSnapshot_MakeObject {
struct Result0;

struct Member40_Result0
{
	char data[0x8];
};

struct Result0
{
	char* p0;
	char pad08[0x38];
	Member40_Result0 k40;
};

extern char Scaleform_GFx_AS3_Instances_fl_text_TextSnapshot_vftable[];
Result0* Scaleform_GFx_AS3_Traits_Alloc(unsigned __int64);
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(Result0*, unsigned __int64);
void Scaleform_GFx_StaticTextSnapshotData_ctor(void*);
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(unsigned __int64, Result0*);

void Scaleform_GFx_AS3_InstanceTraits_fl_text_TextSnapshot_MakeObject(void*, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	Result0* r0 = Scaleform_GFx_AS3_Traits_Alloc(auiArg2);
	Result0* v0;
	if (r0)
	{
	Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(r0, auiArg2);
	r0->p0 = Scaleform_GFx_AS3_Instances_fl_text_TextSnapshot_vftable;
	Scaleform_GFx_StaticTextSnapshotData_ctor(&r0->k40);
	v0 = r0;
	}
	else
	{
	v0 = 0;
	}
	Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(auiArg1, v0);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_text_TextSnapshot_MakeObject

// @f4 0x1423b1e40
namespace ns_Scaleform_GFx_AS3_SPtr_Set_AS3_Obj_Text_All {

// Object whose reference count and flag bits share one word at offset 0x20.
struct CountedObject {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint32_t refCountAndFlags;
};

// Handle holding one counted object, or a tagged value that is not a counted object.
struct CountedHandle {
    CountedObject* object;
};

// Releases the reference held on an object (out of line).
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(CountedObject* object);

// Copy-assigns a handle: retains the new object, releases the old one unless it is tagged, then stores the new pointer.
CountedHandle* Scaleform_GFx_AS3_SPtr_Set_AS3_Obj_Text_All(CountedHandle* destination, const CountedHandle* source) {
    if (source != destination) {
        CountedObject* newObject = source->object;
        if (newObject) {
            newObject->refCountAndFlags = (newObject->refCountAndFlags + 1) & 0x8fbfffff;
        }
        CountedObject* previous = destination->object;
        if (previous) {
            if (reinterpret_cast<uintptr_t>(previous) & 1) {
                destination->object = reinterpret_cast<CountedObject*>(reinterpret_cast<uintptr_t>(previous) - 1);
            } else {
                uint32_t count = previous->refCountAndFlags;
                if (count & 0x3fffff) {
                    previous->refCountAndFlags = count - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(previous);
                }
            }
        }
        destination->object = source->object;
    }
    return destination;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Set_AS3_Obj_Text_All

// @f4 0x1423b1eb0
namespace ns_Scaleform_GFx_AS3_SPtr_Set_AS3_Obj_Text_All_2 {

// Object whose reference count and flag bits share one word at offset 0x20.
struct CountedObject {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint32_t refCountAndFlags;
};

// Handle holding one counted object, or a tagged value that is not a counted object.
struct CountedHandle {
    CountedObject* object;
};

// Releases the reference held on an object (out of line).
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(CountedObject* object);

// Copy-assigns a handle: retains the new object, releases the old one unless it is tagged, then stores the new pointer.
CountedHandle* Scaleform_GFx_AS3_SPtr_Set_AS3_Obj_Text_All_2(CountedHandle* destination, const CountedHandle* source) {
    if (source != destination) {
        CountedObject* newObject = source->object;
        if (newObject) {
            newObject->refCountAndFlags = (newObject->refCountAndFlags + 1) & 0x8fbfffff;
        }
        CountedObject* previous = destination->object;
        if (previous) {
            if (reinterpret_cast<uintptr_t>(previous) & 1) {
                destination->object = reinterpret_cast<CountedObject*>(reinterpret_cast<uintptr_t>(previous) - 1);
            } else {
                uint32_t count = previous->refCountAndFlags;
                if (count & 0x3fffff) {
                    previous->refCountAndFlags = count - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(previous);
                }
            }
        }
        destination->object = source->object;
    }
    return destination;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Set_AS3_Obj_Text_All_2

// @f4 0x1423b2030
namespace ns_Scaleform_GFx_AS3_SPtr_SetPtr_Scaleform_GFx_AS3_Instances_fl_text_StyleSheet {
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void);

uint64_t* Scaleform_GFx_AS3_SPtr_SetPtr_Scaleform_GFx_AS3_Instances_fl_text_StyleSheet(uint64_t* arg1, uint64_t arg2)
{
    uint64_t value1;
    if (arg2 != *arg1) {
        if (arg2 != 0) {
            *(uint32_t*)(arg2 + 0x20) = *(int*)(arg2 + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *arg1;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *arg1 = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal();
            }
        }
        *arg1 = arg2;
    }
    return arg1;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_SetPtr_Scaleform_GFx_AS3_Instances_fl_text_StyleSheet

// @f4 0x1423b20c0
namespace ns_Scaleform_Render_Text_ParagraphFormat_SetTabStopsNum {
struct Object;

struct Object
{
	char pad00[0x22];
	unsigned short u22;
};

unsigned __int64 Scaleform_Render_Text_ParagraphFormat_AllocTabStops();

void Scaleform_Render_Text_ParagraphFormat_SetTabStopsNum(Object* apThis)
{
	unsigned __int64 r0 = Scaleform_Render_Text_ParagraphFormat_AllocTabStops();
	unsigned __int64 v0 = r0;
	apThis->u22 = apThis->u22 | 0x40;
}
}   // namespace ns_Scaleform_Render_Text_ParagraphFormat_SetTabStopsNum

// @f4 0x1423b30b0
namespace ns_Scaleform_GFx_AS3_ToAvmTextField {
class DispatchInterface_f {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t Scaleform_GFx_AS3_ToAvmTextField(uint64_t arg1)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x6d);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_f*>(arg1 + (static_cast<uint64_t>(static_cast<uint32_t>(value1)) * 4))->Invoke();
    if (!(callResult1 == 0)) {
        return (callResult1 + 0xffffffffffffffc8ULL);
    }
    return callResult1;
}
}   // namespace ns_Scaleform_GFx_AS3_ToAvmTextField

// @f4 0x1423b30e0
namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextField_UpdateAutosizeSettings {
namespace Scaleform {
namespace Render { namespace Text { class DocView; } }
extern "C" void Scaleform_Render_Text_DocView_SetAutoSizeX(Render::Text::DocView*);
extern "C" void Scaleform_Render_Text_DocView_SetAutoSizeY(Render::Text::DocView*);

namespace Render { namespace Text {
class DocView {
public:
    unsigned char& FormatFlags() { return *(reinterpret_cast<unsigned char*>(this) + 0x148); }
    bool IsWordWrap() { return (FormatFlags() & 8) != 0; }
};
} }

namespace GFx {
class TextField {
public:
    Render::Text::DocView* Document() {
        return *reinterpret_cast<Render::Text::DocView**>(reinterpret_cast<char*>(this) + 0xe0);
    }
    unsigned& Flags() { return *reinterpret_cast<unsigned*>(reinterpret_cast<char*>(this) + 0xfc); }
    void SetAutoSizeX(bool enable) {
        if (enable) Scaleform_Render_Text_DocView_SetAutoSizeX(Document());
        else Document()->FormatFlags() &= ~1;
    }
    void SetAutoSizeY(bool enable) {
        if (enable) Scaleform_Render_Text_DocView_SetAutoSizeY(Document());
        else Document()->FormatFlags() &= ~2;
    }
    void SetDirtyFlag();
};

namespace AS3 { namespace Instances { namespace fl_text {
class TextField {
protected:
    void UpdateAutosizeSettings();
    GFx::TextField* DisplayField() {
        return *reinterpret_cast<GFx::TextField**>(reinterpret_cast<char*>(this) + 0x60);
    }
};

// src: PC_PDB_2019 0x1423b30e0
void TextField::UpdateAutosizeSettings() {
    GFx::TextField* field = DisplayField();
    bool autosize = (field->Flags() & 1) != 0;
    // Q14: Fetch the horizontal setter receiver separately from the flag checks.
    DisplayField()->SetAutoSizeX(autosize && !field->Document()->IsWordWrap());
    field->SetAutoSizeY(autosize);
    field->Flags() |= 0x2000;
    field->SetDirtyFlag();
}
} } }
} }
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextField_UpdateAutosizeSettings

// @f4 0x1423b3170
namespace ns_Scaleform_GFx_AS3_Classes_fl_text_Font_enumerateFonts_FontsVisitor_Visit {
// The interface the kind is read from.  src: reasoned name
struct KindSourceVtable;

struct KindSource
{
    KindSourceVtable* m_pVtable;  // +0x00
    char pad08[0x10];        // +0x08
    unsigned long long m_uiField18;  // +0x18
};

// The part of the vtable this function uses.  src: reasoned name
struct KindSourceVtable
{
    void* m_pUnused[0x10 / 8];
    unsigned int (*m_pGetKind)(KindSource* aSelf);
};

// The owner whose field is forwarded.  src: reasoned name
struct KindOwner
{
    char pad0[8];
    void* m_pField8;  // +0x08
};

void Scaleform_HashSetBase_Set_void_Scaleform_Render_Font(void* aTarget, void* aTarget2, unsigned long long* aValue);

// Forwards the value when the source reports the expected kind.
// src: reasoned name
void Scaleform_GFx_AS3_Classes_fl_text_Font_enumerateFonts_FontsVisitor_Visit(KindOwner* aOwner, void* aArg2, KindSource* aSource)
{
    if ((aSource->m_pVtable->m_pGetKind(aSource) & 0xFF00) != 0x200)
        return;

    unsigned long long value = aSource->m_uiField18;
    Scaleform_HashSetBase_Set_void_Scaleform_Render_Font(aOwner->m_pField8, aOwner->m_pField8, &value);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_text_Font_enumerateFonts_FontsVisitor_Visit

// @f4 0x1423b31c0
namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextFormat_alignGet {
namespace Scaleform
{
namespace GFx
{
class ASStringManager;
struct ASStringNode
{
    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned RefCount;
    unsigned HashFlags;
    unsigned Size;
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }


    void ReleaseNode();
};

class ASStringManager
{
public:
    ASStringNode* GetNullStringNode() { return &NullStringNode; }

private:
    unsigned char allocatorState[0x40];
    ASStringNode EmptyStringNode;
    ASStringNode NullStringNode;
};

class ASConstString
{
protected:
    ASStringNode* pNode;
};

namespace AS3 { class Value; }

class ASString : public ASConstString
{
public:
    ASStringManager* GetManager() const { return pNode->pManager; }
    void operator=(const AS3::Value& value);


    void AssignNode(ASStringNode* node)
    {
        ++node->RefCount;
        pNode->Release();
        pNode = node;
    }
};

namespace AS3
{
class Value
{
public:
    bool IsNull() const
    {
        const unsigned kind = Flags & KindMask;
        return ((kind >= kObject && kind <= kThunkFunction) || kind == kString) && value.VStr == nullptr;
    }

    ASStringNode* GetStringNode() const { return value.VStr; }

private:
    enum KindType { kString = 10, kObject = 12, kThunkFunction = 15, KindMask = 0x1f };

    unsigned Flags;
    uintptr_t Bonus;
    union
    {
        ASStringNode* VStr;
        uintptr_t words[2];
    } value;
};
} // namespace AS3

inline void ASString::operator=(const AS3::Value& value)
{
    if (value.IsNull())
        AssignNode(GetManager()->GetNullStringNode());
    else
        AssignNode(value.GetStringNode());
}

namespace AS3
{

namespace Instances
{
namespace fl_text
{
class TextFormat
{
public:
    void alignGet(ASString& result);

private:
    unsigned char objectState[0x40];
    Value Align;
};

// src: PC_PDB_2019 0x1423b31c0
void TextFormat::alignGet(ASString& result)
{
    result = Align;
}
} // namespace fl_text
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextFormat_alignGet

// @f4 0x1423b3220
namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextFormat_alignSet {
namespace Scaleform {
namespace GFx {

class ASString;

namespace AS3 {

class Value
{
public:
    void Assign(const Value& other);
    void Assign(const ASString& text);

    uint64_t unk00, unk08, unk10, unk18;
};

namespace Instances {
namespace fl_text {

class TextFormat
{
public:
    void alignSet(const Value& result, const ASString& value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    Value align;
};

// src: STRING "align" (property setter of the ActionScript class flash.text.TextFormat)
void TextFormat::alignSet(const Value&, const ASString& value)
{
    align.Assign(value);
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextFormat_alignSet

// @f4 0x1423b3230
namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextField_alwaysShowSelectionGet {
struct Data { unsigned char unknown[0xfc]; unsigned flags; };
struct Binding { unsigned char unknown[0x60]; Data* data; };

void Scaleform_GFx_AS3_Instances_fl_text_TextField_alwaysShowSelectionGet(const Binding* self, unsigned char* result)
{
    *result = (self->data->flags & 0x200u) != 0;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextField_alwaysShowSelectionGet

// @f4 0x1423b3250
namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextField_alwaysShowSelectionSet {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x60];
    Object2* m60; // +0x60
};

struct Object2
{
    uint8_t pad0[0xfc];
    int mfc; // +0xfc
};


void* Scaleform_GFx_AS3_Instances_fl_text_TextField_alwaysShowSelectionSet(Object* apArg1, void* apArg2, unsigned char apArg3)
{
    if (apArg3 != 0)
    {
        void* value = apArg1->m60;
        apArg1->m60->mfc |= 0x200;
        return value;
    }
    void* value2 = apArg1->m60;
    apArg1->m60->mfc &= -0x201;
    return value2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextField_alwaysShowSelectionSet

// @f4 0x1423b3300
namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextField_antiAliasTypeSet {
struct Flags {
    char pad[0x148];
    uint8_t flags;
};

struct Target {
    char pad[0xe0];
    Flags* data;
};

struct Owner {
    char pad[0x60];
    Target* target;
};

struct StrRef {
    const char* str;
};

void Scaleform_GFx_TextField_SetDirtyFlag(Target* t);

void Scaleform_GFx_AS3_Instances_fl_text_TextField_antiAliasTypeSet(Owner* self, void* unused, StrRef** name)
{
    Target* t = self->target;
    const char* s = (*name)->str;
    if (strcmp(s, "normal") == 0) {
        t->data->flags &= 0xbf;
    } else if (strcmp(s, "advanced") == 0) {
        t->data->flags |= 0x40;
    }
    Scaleform_GFx_TextField_SetDirtyFlag(t);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextField_antiAliasTypeSet

// @f4 0x1423b3380
namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextField_appendText {
extern "C" bool Scaleform_GFx_TextField_HasStyleSheet(void* self);
extern "C" void Scaleform_Render_Text_DocView_AppendText(void* self, void* ptr, int64_t count);
extern "C" void Scaleform_GFx_TextField_SetDirtyFlag(void* self);

struct Cls {
    uint8_t unk00[0x60];
    void* field60;
};

extern "C" void Scaleform_GFx_AS3_Instances_fl_text_TextField_appendText(Cls* self, void* arg2, void** arg3)
{
    void* rbx = self->field60;
    void** rdi = arg3;
    if (!Scaleform_GFx_TextField_HasStyleSheet(rbx)) {
        void* rdx = *rdi;
        void* rcx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) + 0xe0);
        rdx = *reinterpret_cast<void**>(rdx);
        Scaleform_Render_Text_DocView_AppendText(rcx, rdx, -1);
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rbx) + 0xfc) |= 0x10000U;
        Scaleform_GFx_TextField_SetDirtyFlag(rbx);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextField_appendText

// @f4 0x1423b33d0
namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextField_autoSizeGet {
struct RefObj {
    uint8_t unk00[0x18];
    int32_t refCount;
};

struct Heap {
    uint8_t unk00[0x208];
    void* unk208;
};

struct Env {
    uint8_t unk00[0x10];
    Heap* unk10;
};

struct Owner {
    uint8_t unk00[0x80];
    Env* unk80;
};

struct Style {
    uint8_t unk00[0x149];
    uint8_t unk149;
};

struct Source {
    uint8_t unk00[0xe0];
    Style* unkE0;
};

struct Node {
    uint8_t unk00[0xe0];
    Style* unkE0;
    uint8_t unkE8[0x14];
    uint8_t unkFC;
};

struct Widget {
    uint8_t unk00[0x28];
    Owner* unk28;
    uint8_t unk30[0x30];
    Node* unk60;
};

RefObj* Scaleform_GFx_ASStringManager_CreateConstStringNode(void* heap, const char* text, uint32_t length, uint32_t flags);
void Scaleform_GFx_ASStringNode_ReleaseNode(RefObj* object);

static inline RefObj* MakeText(Widget* widget, const char* text, uint32_t length)
{
    Heap* heap = widget->unk28->unk80->unk10;
    void* pool = heap->unk208;
    return Scaleform_GFx_ASStringManager_CreateConstStringNode(pool, text, length, 0);
}
struct TextRef {
    RefObj* object;
};

static inline void AssignText(Widget* widget, RefObj** out, const char* text, uint32_t length)
{
    TextRef result;
    result.object = MakeText(widget, text, length);
    result.object->refCount += 2;
    RefObj* previous = *out;
    if (--previous->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(previous);
    *out = result.object;
    if (--result.object->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(result.object);
}

void Scaleform_GFx_AS3_Instances_fl_text_TextField_autoSizeGet(Widget* widget, RefObj** out)
{
    if (!(widget->unk60->unkFC & 1)) {
        AssignText(widget, out, "none", 4);
        return;
    }
    switch (widget->unk60->unkE0->unk149 & 3) {
    case 0:
        AssignText(widget, out, "left", 4);
        break;
    case 1:
        AssignText(widget, out, "right", 5);
        break;
    case 2:
        AssignText(widget, out, "center", 6);
        break;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextField_autoSizeGet

// @f4 0x1423b34a0
namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextField_autoSizeSet {
namespace Scaleform {
namespace Render {
namespace Text {
class DocView {
    enum {
        Flag_AutoSizeX = 1,
        Flag_AutoSizeY = 2,
        Flag_WordWrap = 8,
        AlignmentMask = 3,
        Reformat_Required = 1
    };

    unsigned char reserved[0x148];
    unsigned char layoutFlags;
    unsigned char alignmentFlags;
    unsigned char reservedTextFlags;
    unsigned char reformatFlags;

public:
    enum ViewAlignment { Align_Left, Align_Right, Align_Center };

    ViewAlignment GetAlignment() const
    {
        return static_cast<ViewAlignment>(alignmentFlags & AlignmentMask);
    }
    void SetAlignment(ViewAlignment alignment)
    {
        alignmentFlags = (alignmentFlags & ~AlignmentMask) | alignment;
        reformatFlags |= Reformat_Required;
    }
    bool IsWordWrap() const { return (layoutFlags & Flag_WordWrap) != 0; }
    void ClearAutoSizeX() { layoutFlags &= ~Flag_AutoSizeX; }
    void ClearAutoSizeY() { layoutFlags &= ~Flag_AutoSizeY; }
    void Scaleform_Render_Text_DocView_SetAutoSizeX();
    void Scaleform_Render_Text_DocView_SetAutoSizeY();
};
}
}

namespace GFx {
struct ASStringNode {
    const char* pData;
};

class ASString {
    ASStringNode* pNode;

public:
    const char* ToCStr() const { return pNode->pData; }
    bool operator==(const char* other) const { return strcmp(ToCStr(), other) == 0; }
};

class TextField {
    enum {
        Flag_AutoSize = 1,
        Flag_NeedUpdateLayout = 0x2000
    };

    unsigned char reserved[0xe0];

public:
    Render::Text::DocView* pDocument;

private:
    unsigned char reservedAfterDocument[0x14];
    unsigned int flags;

public:
    bool IsAutoSize() const { return (flags & Flag_AutoSize) != 0; }
    bool IsWordWrap() const { return pDocument->IsWordWrap(); }
    void SetAutoSize(bool enable)
    {
        if (enable)
            flags |= Flag_AutoSize;
        else
            flags &= ~Flag_AutoSize;
    }
    void SetAutoSizeX(bool enable)
    {
        if (enable)
            pDocument->Scaleform_Render_Text_DocView_SetAutoSizeX();
        else
            pDocument->ClearAutoSizeX();
    }
    void SetDirtyFlag();
    void SetNeedUpdateLayoutFlag() { flags |= Flag_NeedUpdateLayout; }
};

namespace AS3 {
class Value;
namespace Instances {
namespace fl_text {
class TextField {
    unsigned char reserved[0x60];
    GFx::TextField* pTextField;

protected:
    void UpdateAutosizeSettings();

public:
    void autoSizeSet(const Value& result, const ASString& value);
};

// src: symbol map, Scaleform AS3 TextField autoSize setter
void TextField::autoSizeSet(const Value&, const ASString& value)
{
    typedef Render::Text::DocView DocView;
    GFx::TextField* field = pTextField;
    const bool oldAutoSize = field->IsAutoSize();
    const DocView::ViewAlignment oldAlignment = field->pDocument->GetAlignment();

    if (value == "none") {
        field->SetAutoSize(false);
        field->pDocument->SetAlignment(DocView::Align_Left);
    } else {
        field->SetAutoSize(true);
        if (value == "left")
            field->pDocument->SetAlignment(DocView::Align_Left);
        else if (value == "right")
            field->pDocument->SetAlignment(DocView::Align_Right);
        else if (value == "center")
            field->pDocument->SetAlignment(DocView::Align_Center);
    }

    if (oldAlignment != field->pDocument->GetAlignment() || oldAutoSize != field->IsAutoSize())
        UpdateAutosizeSettings();
    field->SetDirtyFlag();
}

inline void TextField::UpdateAutosizeSettings()
{
    GFx::TextField* field = pTextField;
    const bool autoSize = field->IsAutoSize();
    pTextField->SetAutoSizeX(autoSize && !field->IsWordWrap());
    if (autoSize)
        field->pDocument->Scaleform_Render_Text_DocView_SetAutoSizeY();
    else
        field->pDocument->ClearAutoSizeY();
    field->SetNeedUpdateLayoutFlag();
    field->SetDirtyFlag();
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextField_autoSizeSet

// @f4 0x1423b3680
namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextField_backgroundColorGet {
namespace Scaleform {
typedef unsigned long UInt32;
namespace GFx {

// Lays out and draws the text of a text field.
class TextDocumentView
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8, unkE0, unkE8, unkF0, unkF8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130;
    uint32_t unk138;
    uint32_t backgroundColor;   // alpha in the top byte
};

// The text field on the stage that belongs to the ActionScript object.
class TextField
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8;
    TextDocumentView* pDocument;
};

namespace AS3 {

namespace Instances {
namespace fl_text {

class TextField
{
public:
    void backgroundColorGet(UInt32& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    GFx::TextField* pTextField;
};

// src: STRING "backgroundColor" (property getter of the ActionScript class flash.text.TextField)
void TextField::backgroundColorGet(UInt32& result)
{
    result = pTextField->pDocument->backgroundColor & 0xFFFFFF;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextField_backgroundColorGet

// @f4 0x1423b36a0
#pragma push_macro("F4_TEXT_FIELD_DECL")
namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextField_backgroundColorSet {
#ifndef F4_TEXT_FIELD_DECL
#define F4_TEXT_FIELD_DECL
namespace Scaleform { namespace GFx {
class TextField
{
public:
    void SetBackgroundColor(unsigned long);
    void SetBorderColor(unsigned long);
    void SetTextColor(unsigned long);
};
}}
#endif
struct Binding { unsigned char unknown[0x60]; Scaleform::GFx::TextField* field; };

void Scaleform_GFx_AS3_Instances_fl_text_TextField_backgroundColorSet(Binding* self, void*, unsigned long color)
{
    self->field->SetBackgroundColor(color);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextField_backgroundColorSet
#pragma pop_macro("F4_TEXT_FIELD_DECL")

// @f4 0x1423b36b0
namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextField_backgroundGet {
namespace Scaleform {
namespace GFx {

// A colour: its four channels, or all of them as one number.
union Color
{
    uint8_t GetAlpha() const { return channels.alpha; }

    struct
    {
        uint8_t blue, green, red, alpha;
    } channels;
    uint32_t raw;
};

// Layout and look of the text.
class TextDocView
{
public:
    Color GetBackgroundColor() const { return backgroundColor; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8, unkE0, unkE8, unkF0, unkF8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130;
    uint32_t unk138;
    Color backgroundColor;
};

class TextField
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8;
    TextDocView* pDocument;
};

namespace AS3 {

namespace Instances {
namespace fl_text {

class TextField
{
public:
    void backgroundGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    GFx::TextField* pField;
};

// src: STRING "background" (property getter of the ActionScript class flash.text.TextField)
void TextField::backgroundGet(bool& result)
{
    result = pField->pDocument->GetBackgroundColor().GetAlpha() != 0;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextField_backgroundGet

// @f4 0x1423b36d0
namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextField_backgroundSet {
namespace Scaleform {
namespace GFx {

// The text field on the stage that belongs to the ActionScript object.
class TextField
{
public:
    void SetBackground(bool value);
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_text {

class TextField
{
public:
    void backgroundSet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    GFx::TextField* pTextField;
};

// src: STRING "background" (property setter of the ActionScript class flash.text.TextField)
void TextField::backgroundSet(const Value&, bool value)
{
    pTextField->SetBackground(value);
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextField_backgroundSet

// @f4 0x1423b36e0
#pragma push_macro("AS3_VALUE_ASSIGN_DECL")
namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextFormat_blockIndentGet {
#ifndef AS3_VALUE_ASSIGN_DECL
#define AS3_VALUE_ASSIGN_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value
{
public:
    void Assign(const Value&);
};
}}}
#endif
struct Binding
{
    unsigned char unknown[0x60];
    Scaleform::GFx::AS3::Value value;
};

void Scaleform_GFx_AS3_Instances_fl_text_TextFormat_blockIndentGet(const Binding* self, Scaleform::GFx::AS3::Value& result)
{
    result.Assign(self->value);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextFormat_blockIndentGet
#pragma pop_macro("AS3_VALUE_ASSIGN_DECL")

// @f4 0x1423b36f0
#pragma push_macro("AS3_VALUE_ASSIGN_DECL")
namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextFormat_blockIndentSet {
#ifndef AS3_VALUE_ASSIGN_DECL
#define AS3_VALUE_ASSIGN_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value
{
public:
    void Assign(const Value&);
};
}}}
#endif
struct Binding
{
    unsigned char unknown[0x60];
    Scaleform::GFx::AS3::Value value;
};

void Scaleform_GFx_AS3_Instances_fl_text_TextFormat_blockIndentSet(Binding* self, void*, const Scaleform::GFx::AS3::Value& source)
{
    self->value.Assign(source);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextFormat_blockIndentSet
#pragma pop_macro("AS3_VALUE_ASSIGN_DECL")

// @f4 0x1423b3700
#pragma push_macro("AS3_VALUE_ASSIGN_DECL")
namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextFormat_boldGet {
#ifndef AS3_VALUE_ASSIGN_DECL
#define AS3_VALUE_ASSIGN_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value
{
public:
    void Assign(const Value&);
};
}}}
#endif
struct Binding
{
    unsigned char unknown[0xa0];
    Scaleform::GFx::AS3::Value value;
};

void Scaleform_GFx_AS3_Instances_fl_text_TextFormat_boldGet(const Binding* self, Scaleform::GFx::AS3::Value& result)
{
    result.Assign(self->value);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextFormat_boldGet
#pragma pop_macro("AS3_VALUE_ASSIGN_DECL")

// @f4 0x1423b3720
#pragma push_macro("AS3_VALUE_ASSIGN_DECL")
namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextFormat_boldSet {
#ifndef AS3_VALUE_ASSIGN_DECL
#define AS3_VALUE_ASSIGN_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value
{
public:
    void Assign(const Value&);
};
}}}
#endif
struct Binding
{
    unsigned char unknown[0xa0];
    Scaleform::GFx::AS3::Value value;
};

void Scaleform_GFx_AS3_Instances_fl_text_TextFormat_boldSet(Binding* self, void*, const Scaleform::GFx::AS3::Value& source)
{
    self->value.Assign(source);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextFormat_boldSet
#pragma pop_macro("AS3_VALUE_ASSIGN_DECL")

// @f4 0x1423b3730
namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextField_borderColorGet {
namespace Scaleform {
typedef unsigned long UInt32;
namespace GFx {

// Lays out and draws the text of a text field.
class TextDocumentView
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8, unkE0, unkE8, unkF0, unkF8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130;
    uint32_t borderColor;   // alpha in the top byte
};

// The text field on the stage that belongs to the ActionScript object.
class TextField
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8;
    TextDocumentView* pDocument;
};

namespace AS3 {

namespace Instances {
namespace fl_text {

class TextField
{
public:
    void borderColorGet(UInt32& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    GFx::TextField* pTextField;
};

// src: STRING "borderColor" (property getter of the ActionScript class flash.text.TextField)
void TextField::borderColorGet(UInt32& result)
{
    result = pTextField->pDocument->borderColor & 0xFFFFFF;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextField_borderColorGet

// @f4 0x1423b3750
#pragma push_macro("F4_TEXT_FIELD_DECL")
namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextField_borderColorSet {
#ifndef F4_TEXT_FIELD_DECL
#define F4_TEXT_FIELD_DECL
namespace Scaleform { namespace GFx {
class TextField
{
public:
    void SetBackgroundColor(unsigned long);
    void SetBorderColor(unsigned long);
    void SetTextColor(unsigned long);
};
}}
#endif
struct Binding { unsigned char unknown[0x60]; Scaleform::GFx::TextField* field; };

void Scaleform_GFx_AS3_Instances_fl_text_TextField_borderColorSet(Binding* self, void*, unsigned long color)
{
    self->field->SetBorderColor(color);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextField_borderColorSet
#pragma pop_macro("F4_TEXT_FIELD_DECL")

// @f4 0x1423b3760
namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextField_borderGet {
namespace Scaleform {
namespace GFx {

// A colour: its four channels, or all of them as one number.
union Color
{
    uint8_t GetAlpha() const { return channels.alpha; }

    struct
    {
        uint8_t blue, green, red, alpha;
    } channels;
    uint32_t raw;
};

// Layout and look of the text.
class TextDocView
{
public:
    Color GetBorderColor() const { return borderColor; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8, unkE0, unkE8, unkF0, unkF8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130;
    Color borderColor;
};

class TextField
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8;
    TextDocView* pDocument;
};

namespace AS3 {

namespace Instances {
namespace fl_text {

class TextField
{
public:
    void borderGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    GFx::TextField* pField;
};

// src: STRING "border" (property getter of the ActionScript class flash.text.TextField)
void TextField::borderGet(bool& result)
{
    result = pField->pDocument->GetBorderColor().GetAlpha() != 0;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextField_borderGet

// @f4 0x1423b3780
namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextField_borderSet {
namespace Scaleform {
namespace GFx {

// The text field on the stage that belongs to the ActionScript object.
class TextField
{
public:
    void SetBorder(bool value);
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_text {

class TextField
{
public:
    void borderSet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    GFx::TextField* pTextField;
};

// src: STRING "border" (property setter of the ActionScript class flash.text.TextField)
void TextField::borderSet(const Value&, bool value)
{
    pTextField->SetBorder(value);
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextField_borderSet

// @f4 0x1423b3790
namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextField_bottomScrollVGet {
extern "C" {
    uint32_t Scaleform_Render_Text_DocView_GetBottomVScroll(void* param1);
}

struct TargetObject {
    uint64_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    void* unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_a;
    uint64_t unk_field_b;
    uint64_t unk_field_c;
    uint64_t unk_field_d;
    uint64_t unk_field_e;
    void* unk_field_f;
};

void Scaleform_GFx_AS3_Instances_fl_text_TextField_bottomScrollVGet(TargetObject* self, uint32_t* out_param) {
    void* unk_ptr = *(void**)((uint8_t*)self + 0x60);
    void* arg_rcx = *(void**)((uint8_t*)unk_ptr + 0xe0);

    uint32_t result = Scaleform_Render_Text_DocView_GetBottomVScroll(arg_rcx);

    out_param[0] = result + 1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextField_bottomScrollVGet

// @f4 0x1423b37c0
namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextFormat_bulletGet {
// Same code as 0x14165a310 (matched). Original name unknown.

struct Object;

struct Object
{
    uint8_t pad0[0x80];
    unsigned char m80;
};

void Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Value(void*, void*);

void Scaleform_GFx_AS3_Instances_fl_text_TextFormat_bulletGet(Object* apArg1, void* apArg2)
{
    Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Value(apArg2, &apArg1->m80);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextFormat_bulletGet

// @f4 0x1423b37e0
#pragma push_macro("AS3_VALUE_ASSIGN_DECL")
namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextFormat_bulletSet {
#ifndef AS3_VALUE_ASSIGN_DECL
#define AS3_VALUE_ASSIGN_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value
{
public:
    void Assign(const Value&);
};
}}}
#endif
struct Binding
{
    unsigned char unknown[0x80];
    Scaleform::GFx::AS3::Value value;
};

void Scaleform_GFx_AS3_Instances_fl_text_TextFormat_bulletSet(Binding* self, void*, const Scaleform::GFx::AS3::Value& source)
{
    self->value.Assign(source);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextFormat_bulletSet
#pragma pop_macro("AS3_VALUE_ASSIGN_DECL")

// @f4 0x1423b37f0
namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextField_caretIndexGet {
extern "C" {
    int32_t Scaleform_GFx_TextField_GetCaretIndex(void* param);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    void* member;
};

void Scaleform_GFx_AS3_Instances_fl_text_TextField_caretIndexGet(TargetObject* self, void* out_ptr) {
    void* target = *(void**)((uint8_t*)self + 0x60);
    int32_t result = Scaleform_GFx_TextField_GetCaretIndex(target);
    *(int32_t*)out_ptr = result;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextField_caretIndexGet

// @f4 0x1423b3810
namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextSnapshot_charCountGet {
struct Arg1;

struct Arg1
{
	unsigned int u0;
};

unsigned int Scaleform_GFx_StaticTextSnapshotData_GetCharCount(unsigned __int64);

void Scaleform_GFx_AS3_Instances_fl_text_TextSnapshot_charCountGet(unsigned __int64 auiArg0, Arg1* apArg1)
{
	unsigned int r0 = Scaleform_GFx_StaticTextSnapshotData_GetCharCount(auiArg0 + 0x40);
	unsigned __int64 v0 = r0;
	apArg1->u0 = (unsigned int)v0;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextSnapshot_charCountGet

// @f4 0x1423b3830
namespace ns_Scaleform_GFx_AS3_Instances_fl_text_StyleSheet_clear {
// Same code as 0x1417d9220 (matched). Original name unknown.

struct Object;

struct Object
{
    uint8_t pad0[0x58];
    unsigned char m58;
};

void Scaleform_GFx_Text_StyleManager_ClearStyles(void*);

void Scaleform_GFx_AS3_Instances_fl_text_StyleSheet_clear(Object* apArg1)
{
    Scaleform_GFx_Text_StyleManager_ClearStyles(&apArg1->m58);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_text_StyleSheet_clear

// @f4 0x1423b3840
#pragma push_macro("AS3_VALUE_ASSIGN_DECL")
namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextFormat_colorGet {
#ifndef AS3_VALUE_ASSIGN_DECL
#define AS3_VALUE_ASSIGN_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value
{
public:
    void Assign(const Value&);
};
}}}
#endif
struct Binding
{
    unsigned char unknown[0xc0];
    Scaleform::GFx::AS3::Value value;
};

void Scaleform_GFx_AS3_Instances_fl_text_TextFormat_colorGet(const Binding* self, Scaleform::GFx::AS3::Value& result)
{
    result.Assign(self->value);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextFormat_colorGet
#pragma pop_macro("AS3_VALUE_ASSIGN_DECL")

// @f4 0x1423b3860
#pragma push_macro("AS3_VALUE_ASSIGN_DECL")
namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextFormat_colorSet {
#ifndef AS3_VALUE_ASSIGN_DECL
#define AS3_VALUE_ASSIGN_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value
{
public:
    void Assign(const Value&);
};
}}}
#endif
struct Binding
{
    unsigned char unknown[0xc0];
    Scaleform::GFx::AS3::Value value;
};

void Scaleform_GFx_AS3_Instances_fl_text_TextFormat_colorSet(Binding* self, void*, const Scaleform::GFx::AS3::Value& source)
{
    self->value.Assign(source);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextFormat_colorSet
#pragma pop_macro("AS3_VALUE_ASSIGN_DECL")

// @f4 0x1423b3870
namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextField_condenseWhiteGet {
struct Data { unsigned char unknown[0xfc]; unsigned flags; };
struct Binding { unsigned char unknown[0x60]; Data* data; };

void Scaleform_GFx_AS3_Instances_fl_text_TextField_condenseWhiteGet(const Binding* self, unsigned char* result)
{
    *result = (self->data->flags & 0x10u) != 0;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextField_condenseWhiteGet

// @f4 0x1423b3890
namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextField_condenseWhiteSet {
struct Flags { unsigned char unknown[0xfc]; unsigned bits; };
struct Owner { unsigned char unknown[0x60]; Flags* flags; };

void Scaleform_GFx_AS3_Instances_fl_text_TextField_condenseWhiteSet(Owner* self, void*, bool enabled)
{
    if (enabled)
        self->flags->bits |= 0x10u;
    else
        self->flags->bits &= ~0x10u;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextField_condenseWhiteSet

// @f4 0x1423b38b0
namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextField_contextMenuGet {
struct Log
{
    virtual ~Log();
    virtual void Write(unsigned level, const char* message);
};
struct Services { unsigned char unknown[0x20]; Log* log; };
struct Runtime { unsigned char unknown[0x80]; Services* services; };
struct Binding { unsigned char unknown[0x28]; Runtime* runtime; };
extern const char string_2585[];

void Scaleform_GFx_AS3_Instances_fl_text_TextField_contextMenuGet(const Binding* binding)
{
    binding->runtime->services->log->Write(2, string_2585);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextField_contextMenuGet

// @f4 0x1423b38e0
namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextField_defaultTextFormatGet_void {
struct Arg1;
struct Object;
struct Type2_60;
struct Type3_e0;
struct Type4_10;
struct Type5_28;
struct Type6_80;

struct Arg1
{
	unsigned __int64 u0;
};

struct Object
{
	char pad00[0x28];
	Type5_28* p28;
	char pad30[0x30];
	Type2_60* p60;
};

struct Type2_60
{
	char pad00[0xe0];
	Type3_e0* pe0;
};

struct Type3_e0
{
	char pad00[0x10];
	Type4_10* p10;
};

struct Type4_10
{
	char pad00[0x30];
	unsigned __int64 u30;
	unsigned __int64 u38;
};

struct Type5_28
{
	char pad00[0x80];
	Type6_80* p80;
};

struct Type6_80
{
	char pad00[0x3a0];
	unsigned __int64 u3a0;
};

void Scaleform_GFx_AS3_ASVM_constructInstance(Type6_80*, Arg1*, unsigned __int64, unsigned int, unsigned __int64);
void Scaleform_GFx_AS3_Instances_fl_text_TextFormat_SetTextFormat(unsigned __int64, unsigned __int64, unsigned __int64);

Arg1* Scaleform_GFx_AS3_Instances_fl_text_TextField_defaultTextFormatGet_void(Object* apThis, Arg1* apArg1)
{
	apArg1->u0 = 0;
	unsigned __int64 v0 = apThis->p60->pe0->p10->u38;
	unsigned __int64 v1 = apThis->p60->pe0->p10->u30;
	Scaleform_GFx_AS3_ASVM_constructInstance(apThis->p28->p80, apArg1, apThis->p28->p80->u3a0, 0, 0);
	Scaleform_GFx_AS3_Instances_fl_text_TextFormat_SetTextFormat(apArg1->u0, v1, v0);
	return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextField_defaultTextFormatGet_void

// @f4 0x1423b3960
namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextField_defaultTextFormatGet_AS3_Obj_Text_All {
struct Object;
struct Type1_60;
struct Type2_e0;
struct Type3_10;
struct Type4_28;
struct Type5_80;
struct Arg1;

struct Object
{
	char pad00[0x28];
	Type4_28* p28;
	char pad30[0x30];
	Type1_60* p60;
};

struct Type1_60
{
	char pad00[0xe0];
	Type2_e0* pe0;
};

struct Type2_e0
{
	char pad00[0x10];
	Type3_10* p10;
};

struct Type3_10
{
	char pad00[0x30];
	unsigned __int64 u30;
	unsigned __int64 u38;
};

struct Type4_28
{
	char pad00[0x80];
	Type5_80* p80;
};

struct Type5_80
{
	char pad00[0x3a0];
	unsigned __int64 u3a0;
};

struct Arg1
{
	unsigned __int64 u0;
};

void Scaleform_GFx_AS3_ASVM_constructInstance(Type5_80*, Arg1*, unsigned __int64, unsigned int, unsigned __int64);
void Scaleform_GFx_AS3_Instances_fl_text_TextFormat_SetTextFormat(unsigned __int64, unsigned __int64, unsigned __int64);

void Scaleform_GFx_AS3_Instances_fl_text_TextField_defaultTextFormatGet_AS3_Obj_Text_All(Object* apThis, Arg1* apArg1)
{
	unsigned __int64 v0 = apThis->p60->pe0->p10->u38;
	unsigned __int64 v1 = apThis->p60->pe0->p10->u30;
	Scaleform_GFx_AS3_ASVM_constructInstance(apThis->p28->p80, apArg1, apThis->p28->p80->u3a0, 0, 0);
	Scaleform_GFx_AS3_Instances_fl_text_TextFormat_SetTextFormat(apArg1->u0, v1, v0);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextField_defaultTextFormatGet_AS3_Obj_Text_All

// @f4 0x1423b3b10
namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextField_displayAsPasswordGet {
struct Data { unsigned char unknown[0xfc]; unsigned flags; };
struct Binding { unsigned char unknown[0x60]; Data* data; };

void Scaleform_GFx_AS3_Instances_fl_text_TextField_displayAsPasswordGet(const Binding* self, unsigned char* result)
{
    *result = (self->data->flags & 0x4u) != 0;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextField_displayAsPasswordGet

// @f4 0x1423b3b30
namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextField_displayAsPasswordSet {
namespace Scaleform {
namespace GFx {

// Layout and look of the text.
class TextDocView
{
public:
    enum { Mode_Password = 0x10 };
    enum { Change_Reformat = 0x02 };

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8, unkE0, unkE8, unkF0, unkF8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140;
    uint8_t modeFlags;
    uint8_t unk149, unk14A;
    uint8_t changeFlags;
};

class TextField
{
public:
    enum { Flag_Password = 0x04 };

    void SetDirtyFlag();
    bool IsPassword() const { return (flags >> 2) & 1; }
    void SetPassword(bool password)
    {
        TextDocView* const document = pDocument;
        if (password)
        {
            flags |= Flag_Password;
            document->modeFlags |= TextDocView::Mode_Password;
        }
        else
        {
            flags &= ~Flag_Password;
            document->modeFlags &= ~TextDocView::Mode_Password;
        }
    }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8;
    TextDocView* pDocument;
    uint64_t unkE8, unkF0;
    uint32_t unkF8;
    uint32_t flags;
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_text {

class TextField
{
public:
    void displayAsPasswordSet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    GFx::TextField* pField;
};

// src: STRING "displayAsPassword" (property setter of the ActionScript class flash.text.TextField)
void TextField::displayAsPasswordSet(const Value&, bool value)
{
    GFx::TextField* const field = pField;
    if (field->IsPassword() != value)
    {
        field->SetPassword(value);
        field->pDocument->changeFlags |= TextDocView::Change_Reformat;
    }
    field->SetDirtyFlag();
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextField_displayAsPasswordSet

// @f4 0x1423b3b90
namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextField_embedFontsGet {
struct Style { unsigned char unknown[0x148]; unsigned char value; };
struct Field { unsigned char unknown[0xe0]; Style* style; };
struct Entry { unsigned char unknown[0x60]; Field* field; };

void Scaleform_GFx_AS3_Instances_fl_text_TextField_embedFontsGet(const Entry* self, bool* result)
{
    *result = (self->field->style->value & 32) == 0;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextField_embedFontsGet
