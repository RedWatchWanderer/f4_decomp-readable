// Functions of Scaleform/gfx/as3/obj/geom/as3_obj_geom_rectangle in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <type_traits>
#include <atomic>
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <math.h>
#include <new>
#include <string.h>

// @f4 0x1423bd4b0
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All {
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

extern LookupFn Scaleform_GFx_AS3_ThunkFunc0_Method_635;
extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_part_159;

void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(void* target, RefObject* obj);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
    }
}

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All(void* unused, Context* ctx, Holder* holder, void* target)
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
    Scaleform_GFx_AS3_ThunkFunc0_Method_635(holder->unk10 + Scaleform_GFx_AS3_ThunkFunc0_Method_part_159, &l.obj);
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
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All

// @f4 0x1423bd560
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_2 {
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

extern NumberSetterMethod Scaleform_GFx_AS3_ThunkFunc0_Method_660;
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
    (object->*Scaleform_GFx_AS3_ThunkFunc0_Method_660)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_2

// @f4 0x1423bd5d0
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_3 {
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_657)(void* target, void* slot);
extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_part_175;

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

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_2(void* owner, SceneObject* object, AnimationContext* context, void* target) {
    char* anchor = context->anchor;
    Frame frame;
    frame.object = object;
    frame.target = target;
    frame.ref = &frame.object->node->attachment->object;
    ++frame.ref->refCount;
    Scaleform_GFx_AS3_ThunkFunc0_Method_657(anchor + Scaleform_GFx_AS3_ThunkFunc0_Method_part_175, &frame.ref);
    if (!frame.object->visible)
        Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_ASString(frame.target, &frame.ref);
    frame.ref->Release();
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_3

// @f4 0x1423bd640
namespace ns_Scaleform_GFx_AS3_ThunkFunc3_Func_AS3_Obj_Geom_All_2 {
struct AS3Value {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;
};

struct CheckResult {
    bool ok;
};

extern "C" {
double Scaleform_GFx_NumberUtil_NaN();
CheckResult* Scaleform_GFx_AS3_Value_Convert2Number(const AS3Value* self, CheckResult* out, double& v);
}

struct ThunkInfo {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_1423bd640 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr {
    void (*fn)(void*, AS3Value&, double, double, double);
    int32_t adj;
};

extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc3_Method_25;

struct UnboxArgV0 {
    VM_1423bd640* vm;
    AS3Value* result;

    UnboxArgV0(VM_1423bd640& v, AS3Value& r) : vm(&v), result(&r) {}
};

struct UnboxArgV1 : public UnboxArgV0 {
    double v1;

    UnboxArgV1(VM_1423bd640& vm, AS3Value& r, uint32_t argc, const AS3Value* argv, double def)
        : UnboxArgV0(vm, r), v1(def) {
        if (argc > 0) {
            CheckResult cr;
            Scaleform_GFx_AS3_Value_Convert2Number(&argv[0], &cr, v1);
        }
    }
};

struct UnboxArgV2 : public UnboxArgV1 {
    double v2;

    UnboxArgV2(VM_1423bd640& vm, AS3Value& r, uint32_t argc, const AS3Value* argv, double def1, double def2)
        : UnboxArgV1(vm, r, argc, argv, def1), v2(def2) {
        if (!vm.ExceptionThrown && argc > 1) {
            CheckResult cr;
            Scaleform_GFx_AS3_Value_Convert2Number(&argv[1], &cr, v2);
        }
    }
};

struct UnboxArgV3 : public UnboxArgV2 {
    double v3;

    UnboxArgV3(VM_1423bd640& vm, AS3Value& r, uint32_t argc, const AS3Value* argv, double def1, double def2, double def3)
        : UnboxArgV2(vm, r, argc, argv, def1, def2), v3(def3) {
        if (!vm.ExceptionThrown && argc > 2) {
            CheckResult cr;
            Scaleform_GFx_AS3_Value_Convert2Number(&argv[2], &cr, v3);
        }
    }
};

// src: PC_PDB_2019 0x1423bd640
void Scaleform_GFx_AS3_ThunkFunc3_Func_AS3_Obj_Geom_All(
    const void*,
    VM_1423bd640& vm,
    const ThunkInfo& ti,
    AS3Value& result,
    uint32_t argc,
    const AS3Value* argv
) {
    void* obj = ti.obj;
    double d3 = Scaleform_GFx_NumberUtil_NaN();
    double d2 = Scaleform_GFx_NumberUtil_NaN();
    double d1 = Scaleform_GFx_NumberUtil_NaN();
    UnboxArgV3 args(vm, result, argc, argv, d1, d2, d3);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc3_Method_25.adj;
        Scaleform_GFx_AS3_ThunkFunc3_Method_25.fn(self, *args.result, args.v1, args.v2, args.v3);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc3_Func_AS3_Obj_Geom_All_2

// @f4 0x1423bd8b0
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Geom_All_2 {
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
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_part_133;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_445)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Geom_All(void* first, Object* object, Source* source, void* target, uint32_t count, void* context)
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
        Scaleform_GFx_AS3_ThunkFunc1_Method_445(Scaleform_GFx_AS3_ThunkFunc1_Method_part_133 + base, request.target, request.amount);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Geom_All_2

// @f4 0x1423bd940
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_geom_Matrix_MakeClassTraits {
struct MovieHeap;
struct MovieLoadContext;
struct ObjectDefinition;
struct MovieRoot
{
    const void* dispatch;
};
struct MovieChild
{
    const void* dispatch;
};
struct MovieWrapper;

struct HeapDispatch
{
    void (*heapOperations[10])();
    void* (*allocate)(MovieHeap*, size_t, const void*);
};

struct MovieHeap
{
    const HeapDispatch* dispatch;

    void* Allocate(size_t bytes)
    {
        return dispatch->allocate(this, bytes, nullptr);
    }
};

struct MovieLoadContext
{
    void* loadStates[6];
    MovieHeap* heap;
};

extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_geom_Matrix_vftable[];
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_geom_Matrix_vftable[];
extern const ObjectDefinition Scaleform_GFx_AS3_fl_geom_MatrixCI;

void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(MovieRoot*, MovieLoadContext*, const ObjectDefinition*);
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(MovieChild*, MovieLoadContext*, const ObjectDefinition*);
void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(MovieRoot*, MovieChild*);
void Scaleform_GFx_AS3_Class_ctor(MovieWrapper*, MovieRoot*);

struct MovieInstance
{
    MovieRoot* root;

    MovieInstance* Scaleform_GFx_AS3_ClassTraits_fl_geom_Matrix_MakeClassTraits(MovieLoadContext* context);
};

MovieInstance* MovieInstance::Scaleform_GFx_AS3_ClassTraits_fl_geom_Matrix_MakeClassTraits(MovieLoadContext* context)
{
    MovieHeap* heap = context->heap;
    MovieRoot* newRoot = static_cast<MovieRoot*>(heap->Allocate(0xd0));
    if (newRoot)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(newRoot, context, &Scaleform_GFx_AS3_fl_geom_MatrixCI);
        newRoot->dispatch = Scaleform_GFx_AS3_ClassTraits_fl_geom_Matrix_vftable;
    }
    else
        newRoot = nullptr;
    const HeapDispatch* dispatch = heap->dispatch;
    root = newRoot;
    MovieChild* child = static_cast<MovieChild*>(dispatch->allocate(heap, 0xf0, nullptr));
    if (child)
    {
        Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(child, context, &Scaleform_GFx_AS3_fl_geom_MatrixCI);
        child->dispatch = Scaleform_GFx_AS3_InstanceTraits_fl_geom_Matrix_vftable;
    }
    else
        child = nullptr;
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(root, child);

    MovieWrapper* wrapper = static_cast<MovieWrapper*>(heap->Allocate(0x50));
    if (wrapper)
        Scaleform_GFx_AS3_Class_ctor(wrapper, root);
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_geom_Matrix_MakeClassTraits

// @f4 0x1423bda20
namespace ns_Scaleform_GFx_AS3_ThunkFunc3_Func_AS3_Obj_Geom_All_3 {
struct AS3Value {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;
};

struct CheckResult {
    bool ok;
};

extern "C" {
double Scaleform_GFx_NumberUtil_NaN();
CheckResult* Scaleform_GFx_AS3_Value_Convert2Number(const AS3Value* self, CheckResult* out, double& v);
}

struct ThunkInfo {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_1423bda20 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr {
    void (*fn)(void*, AS3Value&, double, double, double);
    int32_t adj;
};

extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc3_Method_26;

struct UnboxArgV0 {
    VM_1423bda20* vm;
    AS3Value* result;

    UnboxArgV0(VM_1423bda20& v, AS3Value& r) : vm(&v), result(&r) {}
};

struct UnboxArgV1 : public UnboxArgV0 {
    double v1;

    UnboxArgV1(VM_1423bda20& vm, AS3Value& r, uint32_t argc, const AS3Value* argv, double def)
        : UnboxArgV0(vm, r), v1(def) {
        if (argc > 0) {
            CheckResult cr;
            Scaleform_GFx_AS3_Value_Convert2Number(&argv[0], &cr, v1);
        }
    }
};

struct UnboxArgV2 : public UnboxArgV1 {
    double v2;

    UnboxArgV2(VM_1423bda20& vm, AS3Value& r, uint32_t argc, const AS3Value* argv, double def1, double def2)
        : UnboxArgV1(vm, r, argc, argv, def1), v2(def2) {
        if (!vm.ExceptionThrown && argc > 1) {
            CheckResult cr;
            Scaleform_GFx_AS3_Value_Convert2Number(&argv[1], &cr, v2);
        }
    }
};

struct UnboxArgV3 : public UnboxArgV2 {
    double v3;

    UnboxArgV3(VM_1423bda20& vm, AS3Value& r, uint32_t argc, const AS3Value* argv, double def1, double def2, double def3)
        : UnboxArgV2(vm, r, argc, argv, def1, def2), v3(def3) {
        if (!vm.ExceptionThrown && argc > 2) {
            CheckResult cr;
            Scaleform_GFx_AS3_Value_Convert2Number(&argv[2], &cr, v3);
        }
    }
};

// src: PC_PDB_2019 0x1423bda20
void Scaleform_GFx_AS3_ThunkFunc3_Func_AS3_Obj_Geom_All_2(
    const void*,
    VM_1423bda20& vm,
    const ThunkInfo& ti,
    AS3Value& result,
    uint32_t argc,
    const AS3Value* argv
) {
    void* obj = ti.obj;
    double d3 = Scaleform_GFx_NumberUtil_NaN();
    double d2 = Scaleform_GFx_NumberUtil_NaN();
    double d1 = Scaleform_GFx_NumberUtil_NaN();
    UnboxArgV3 args(vm, result, argc, argv, d1, d2, d3);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc3_Method_26.adj;
        Scaleform_GFx_AS3_ThunkFunc3_Method_26.fn(self, *args.result, args.v1, args.v2, args.v3);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc3_Func_AS3_Obj_Geom_All_3

// @f4 0x1423bdb50
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_4 {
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

extern NumberSetterMethod Scaleform_GFx_AS3_ThunkFunc0_Method_661;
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
    (object->*Scaleform_GFx_AS3_ThunkFunc0_Method_661)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_4

// @f4 0x1423bdc70
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Geom_All_4 {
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
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_part_134;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_446)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Geom_All_3(void* first, Object* object, Source* source, void* target, uint32_t count, void* context)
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
        Scaleform_GFx_AS3_ThunkFunc1_Method_446(Scaleform_GFx_AS3_ThunkFunc1_Method_part_134 + base, request.target, request.amount);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Geom_All_4

// @f4 0x1423bdf10
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_5 {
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

extern LookupFn Scaleform_GFx_AS3_ThunkFunc0_Method_662;
extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_part_177;

void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(void* target, RefObject* obj);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
    }
}

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_3(void* unused, Context* ctx, Holder* holder, void* target)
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
    Scaleform_GFx_AS3_ThunkFunc0_Method_662(holder->unk10 + Scaleform_GFx_AS3_ThunkFunc0_Method_part_177, &l.obj);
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
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_5

// @f4 0x1423be2d0
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Geom_All_3 {
struct Object
{
    uint8_t unknown000[0xa8];
    uint8_t unknown0a8;
};

struct Source
{
    uint8_t unknown000[0x10];
    uint8_t* unknown010;
};

struct Result
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
};

struct Aux
{
    uint64_t unknown000;
    uint64_t unknown008;
};

void Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Geom_All_4(Result* result, Object* object, uint64_t value, int32_t count, uint64_t extra, Aux* aux);

extern int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_part_107;
extern void (*Scaleform_GFx_AS3_ThunkFunc2_Method_188)(uint8_t*, uint64_t, uint64_t, uint64_t);

void Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Geom_All(void* context, Object* object, Source* source, uint64_t value, int32_t count, uint64_t extra)
{
    uint8_t* data = source->unknown010;
    Result result;
    Aux aux = {};
    Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Geom_All_4(&result, object, value, count, extra, &aux);
    if (object->unknown0a8 != 0)
        return;
    Scaleform_GFx_AS3_ThunkFunc2_Method_188(data + Scaleform_GFx_AS3_ThunkFunc2_Method_part_107, result.unknown008, result.unknown010, result.unknown018);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Geom_All_3

// @f4 0x1423be400
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_6 {
struct NumericCallContext;
struct NumericCallArguments {
    void* values;
    uint32_t count;
    void* receiver;
};
struct NumericCallResult;
// src: modding community; AS3 values use a number or a pair of object references.
union NumericPayload {
    double number;
    struct { void* first; void* second; } objects;
};
struct NumericCallResult {
    uint32_t flags;
    void* typeInfo;
    NumericPayload payload;
};

extern double Scaleform_GFx_NumberUtil_NaN();
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_663)(void* receiver, double* value);
extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_part_178;

struct NumericInvocation {
    NumericCallContext* context;
    NumericCallResult* output;
    double value;
    NumericInvocation(NumericCallContext* context, NumericCallResult* output)
        : context(context), output(output), value(Scaleform_GFx_NumberUtil_NaN()) {}
};

// src: reasoned name; invokes a numeric binding and stores its result when the context allows it.
void InvokeBoundNumericValue(void* environment, NumericCallContext* context,
                            const NumericCallArguments* arguments, NumericCallResult* output)
{
    (void)environment;
    void* receiver = arguments->receiver;
    NumericInvocation invocation(context, output);
    Scaleform_GFx_AS3_ThunkFunc0_Method_663(static_cast<char*>(receiver) + Scaleform_GFx_AS3_ThunkFunc0_Method_part_178, &invocation.value);
    if (!reinterpret_cast<const uint8_t*>(invocation.context)[0xa8]) {
        NumericCallResult* result = invocation.output;
        NumericPayload payload;
        payload.number = invocation.value;
        result->flags = (result->flags & ~0x1bU) | 4U;
        result->payload = payload;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_6

// @f4 0x1423be470
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_7 {
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_part_167;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_646)(void*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_4(void* apA, void* apB, char* apC, void* apD)
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_646(*reinterpret_cast<char**>(apC + 0x10) + Scaleform_GFx_AS3_ThunkFunc0_Method_part_167, apD);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_7

// @f4 0x1423be5f0
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Geom_All_9 {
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
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_part_136;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_448)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Geom_All_6(void* first, Object* object, Source* source, void* target, uint32_t count, void* context)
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
        Scaleform_GFx_AS3_ThunkFunc1_Method_448(Scaleform_GFx_AS3_ThunkFunc1_Method_part_136 + base, request.target, request.amount);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Geom_All_9

// @f4 0x1423be680
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_8 {
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_part_160;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_636)(void*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_5(void* apA, void* apB, char* apC, void* apD)
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_636(*reinterpret_cast<char**>(apC + 0x10) + Scaleform_GFx_AS3_ThunkFunc0_Method_part_160, apD);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_8

// @f4 0x1423be6a0
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_9 {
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

extern LookupFn Scaleform_GFx_AS3_ThunkFunc0_Method_664;
extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_part_179;

void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(void* target, RefObject* obj);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
    }
}

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_6(void* unused, Context* ctx, Holder* holder, void* target)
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
    Scaleform_GFx_AS3_ThunkFunc0_Method_664(holder->unk10 + Scaleform_GFx_AS3_ThunkFunc0_Method_part_179, &l.obj);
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
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_9

// @f4 0x1423be750
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_10 {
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

extern NumberSetterMethod Scaleform_GFx_AS3_ThunkFunc0_Method_637;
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
    (object->*Scaleform_GFx_AS3_ThunkFunc0_Method_637)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_10

// @f4 0x1423be930
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_11 {
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_part_161;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_638)(void*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_7(void* apA, void* apB, char* apC, void* apD)
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_638(*reinterpret_cast<char**>(apC + 0x10) + Scaleform_GFx_AS3_ThunkFunc0_Method_part_161, apD);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_11

// @f4 0x1423be950
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_12 {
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

extern LookupFn Scaleform_GFx_AS3_ThunkFunc0_Method_665;
extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_part_180;

void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(void* target, RefObject* obj);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
    }
}

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_8(void* unused, Context* ctx, Holder* holder, void* target)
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
    Scaleform_GFx_AS3_ThunkFunc0_Method_665(holder->unk10 + Scaleform_GFx_AS3_ThunkFunc0_Method_part_180, &l.obj);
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
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_12

// @f4 0x1423beb70
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Geom_All_11 {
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
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_part_113;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_423)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Geom_All_8(void* first, Object* object, Source* source, void* target, uint32_t count, void* context)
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
        Scaleform_GFx_AS3_ThunkFunc1_Method_423(Scaleform_GFx_AS3_ThunkFunc1_Method_part_113 + base, request.target, request.amount);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Geom_All_11

// @f4 0x1423befe0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_geom_Transform_MakeClassTraits {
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
extern const ClassInfo Scaleform_GFx_AS3_fl_geom_TransformCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_geom_Transform_vftable[];
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_geom_Transform_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_geom {
class Transform
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    Transform(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_geom_Transform_vftable;
    }
    static Pickable<Transform> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_geom {
class Transform
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    Transform(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_InstanceTraits_fl_geom_Transform_vftable;
    }
};
}}

namespace Classes { namespace fl_geom {
class Transform;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f090f0 (TypeInfo "Transform", package "flash.geom"; its factory slot is this function)
Pickable<ClassTraits::fl_geom::Transform> ClassTraits::fl_geom::Transform::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<Transform> ctr(new (mh) Transform(vm, Scaleform_GFx_AS3_fl_geom_TransformCI));
    Pickable<InstanceTraits::fl_geom::Transform> itr(new (mh) InstanceTraits::fl_geom::Transform(vm, Scaleform_GFx_AS3_fl_geom_TransformCI));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        Scaleform_GFx_AS3_Class_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_geom_Transform_MakeClassTraits

// @f4 0x1423bf0c0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_geom_Point_MakeClassTraits {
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

extern char Scaleform_GFx_AS3_fl_geom_PointCI;
extern char Scaleform_GFx_AS3_ClassTraits_fl_geom_Point_vftable;
extern char Scaleform_GFx_AS3_InstanceTraits_fl_geom_Point_vftable;
extern char Scaleform_GFx_AS3_Classes_fl_geom_Point_vftable;

void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(SubObject* object, ConstructionParams* params, void* baseTable);
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(SubObject* object, ConstructionParams* params, void* baseTable);
void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(SubObject* primary, SubObject* secondary);
void Scaleform_GFx_AS3_Class_ctor(SubObject* object, SubObject* primary);

// Builds the primary object and attaches two helper objects to it, all from the caller's allocator.
ObjectHolder Scaleform_GFx_AS3_ClassTraits_fl_geom_Point_MakeClassTraits(ConstructionParams* params)
{
    ObjectAllocator* allocator = params->allocator;

    SubObject* primary = allocator->Allocate(0xd0, 0);
    if (primary) {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(primary, params, &Scaleform_GFx_AS3_fl_geom_PointCI);
        primary->vtable = &Scaleform_GFx_AS3_ClassTraits_fl_geom_Point_vftable;
    }
    else
        primary = 0;
    ObjectHolder holder(primary);

    SubObject* secondary = allocator->Allocate(0xf0, 0);
    if (secondary) {
        Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(secondary, params, &Scaleform_GFx_AS3_fl_geom_PointCI);
        secondary->vtable = &Scaleform_GFx_AS3_InstanceTraits_fl_geom_Point_vftable;
    }
    else
        secondary = 0;
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(holder.primary, secondary);

    SubObject* detail = allocator->Allocate(0x50, 0);
    if (detail) {
        Scaleform_GFx_AS3_Class_ctor(detail, holder.primary);
        detail->vtable = &Scaleform_GFx_AS3_Classes_fl_geom_Point_vftable;
    }
    return holder;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_geom_Point_MakeClassTraits

// @f4 0x1423bf2a0
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_13 {
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_639)(void* target, void* slot);
extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_part_162;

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

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_9(void* owner, SceneObject* object, AnimationContext* context, void* target) {
    char* anchor = context->anchor;
    Frame frame;
    frame.object = object;
    frame.target = target;
    frame.ref = &frame.object->node->attachment->object;
    ++frame.ref->refCount;
    Scaleform_GFx_AS3_ThunkFunc0_Method_639(anchor + Scaleform_GFx_AS3_ThunkFunc0_Method_part_162, &frame.ref);
    if (!frame.object->visible)
        Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_ASString(frame.target, &frame.ref);
    frame.ref->Release();
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_13

// @f4 0x1423bf310
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Geom_All_14 {
// Bound native method taking one handle argument; the target object derives from two bases, so the stored member
// pointer carries a this adjustment.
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

extern void (NativeTarget::*Scaleform_GFx_AS3_ThunkFunc1_Method_451)(bool& result, uint64_t handle);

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

// Temporary argument value; releases what it holds when it goes out of scope.
struct ArgValue;
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(ArgValue* value) throw();
void Scaleform_GFx_AS3_Value_ReleaseInternal(ArgValue* value) throw();

struct ArgValue
{
    uint32_t type;
    uint64_t data;
    uint64_t handle;
    uint64_t unknown18;

    ArgValue() : type(0), data(0) {}
    ~ArgValue()
    {
        const uint32_t flags = type;
        if ((int)(flags & 0x1F) > 9)
        {
            if ((char)(flags >> 9) & 1)
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }
};

extern const char Scaleform_GFx_AS3_fl_geom_RectangleTI[];
void Scaleform_GFx_AS3_Impl_CoerceInternal(CallState* state, const char* name, ArgValue* out, void* extra) throw();

// The call keeps its inputs, the returned flag and the argument together.
struct CallContext
{
    CallState* state;
    ResultSlot* out;
    bool result;
    uint64_t handle;
};

void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Geom_All_9(void* self, CallState* state, CallArgs* args, ResultSlot* out,
                   uint32_t argCount, void* extra)
{
    NativeTarget* target = args->target;
    CallContext context = { state, out, false, 0 };
    if (argCount > 0)
    {
        ArgValue arg;
        Scaleform_GFx_AS3_Impl_CoerceInternal(state, Scaleform_GFx_AS3_fl_geom_RectangleTI, &arg, extra);
        context.handle = arg.handle;
    }
    if (!state->failed)
        (target->*Scaleform_GFx_AS3_ThunkFunc1_Method_451)(context.result, context.handle);
    if (!context.state->failed)
    {
        ResultSlot* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue(flag);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Geom_All_14

// @f4 0x1423bf4f0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_geom_PerspectiveProjection_MakeClassTraits {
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
extern const ClassInfo Scaleform_GFx_AS3_fl_geom_PerspectiveProjectionCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_geom_PerspectiveProjection_vftable[];
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_geom_PerspectiveProjection_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_geom {
class PerspectiveProjection
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    PerspectiveProjection(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_geom_PerspectiveProjection_vftable;
    }
    static Pickable<PerspectiveProjection> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_geom {
class PerspectiveProjection
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    PerspectiveProjection(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_InstanceTraits_fl_geom_PerspectiveProjection_vftable;
    }
};
}}

namespace Classes { namespace fl_geom {
class PerspectiveProjection;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f08d88 (TypeInfo "PerspectiveProjection", package "flash.geom"; its factory slot is this function)
Pickable<ClassTraits::fl_geom::PerspectiveProjection> ClassTraits::fl_geom::PerspectiveProjection::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<PerspectiveProjection> ctr(new (mh) PerspectiveProjection(vm, Scaleform_GFx_AS3_fl_geom_PerspectiveProjectionCI));
    Pickable<InstanceTraits::fl_geom::PerspectiveProjection> itr(new (mh) InstanceTraits::fl_geom::PerspectiveProjection(vm, Scaleform_GFx_AS3_fl_geom_PerspectiveProjectionCI));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        Scaleform_GFx_AS3_Class_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_geom_PerspectiveProjection_MakeClassTraits

// @f4 0x1423bf5d0
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_14 {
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

extern LookupFn Scaleform_GFx_AS3_ThunkFunc0_Method_669;
extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_part_183;

void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(void* target, RefObject* obj);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
    }
}

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_10(void* unused, Context* ctx, Holder* holder, void* target)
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
    Scaleform_GFx_AS3_ThunkFunc0_Method_669(holder->unk10 + Scaleform_GFx_AS3_ThunkFunc0_Method_part_183, &l.obj);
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
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_14

// @f4 0x1423bf680
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Geom_All_7 {
struct CallContext;

struct Machine
{
    uint8_t executionState[0xa8];
    bool parsing;
};

struct ObjectValue
{
    uint32_t flags;
    void* reference;
    uint8_t* object;
};

struct Value
{
    uint32_t flags;
    void* reference;
    uint64_t payload;
    uint64_t extra;
};

struct CallArguments
{
    Machine* machine;
    CallContext* context;
    double first;
    double second;
};

extern int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_part_108;
extern void (*Scaleform_GFx_AS3_ThunkFunc2_Method_194)(void* object, CallContext* context, double first, double second);

double Scaleform_GFx_NumberUtil_NaN();
bool* Scaleform_GFx_AS3_Value_Convert2Number(const Value* value, bool* converted, double* result);

void Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Geom_All_2(void* binding, Machine* machine, const ObjectValue* receiver, CallContext* context,
                   uint32_t argumentCount, const Value* values)
{
    uint8_t* object = receiver->object;
    double defaultSecond = Scaleform_GFx_NumberUtil_NaN();
    double defaultFirst = Scaleform_GFx_NumberUtil_NaN();
    CallArguments arguments;
    arguments.machine = machine;
    arguments.context = context;
    arguments.first = defaultFirst;
    if (argumentCount > 0)
    {
        bool parsed;
        Scaleform_GFx_AS3_Value_Convert2Number(values, &parsed, &arguments.first);
    }

    arguments.second = defaultSecond;
    if (!machine->parsing)
    {
        if (argumentCount > 1)
        {
            bool parsed;
            Scaleform_GFx_AS3_Value_Convert2Number(values + 1, &parsed, &arguments.second);
            defaultSecond = arguments.second;
        }
        if (!machine->parsing)
            Scaleform_GFx_AS3_ThunkFunc2_Method_194(object + Scaleform_GFx_AS3_ThunkFunc2_Method_part_108, arguments.context, arguments.first, defaultSecond);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Geom_All_7

// @f4 0x1423bf800
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Geom_All_17 {
extern "C" void Scaleform_GFx_AS3_Impl_CoerceInternal(void* manager, void* table, void* out, void* arg);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(void* handle);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(void* handle);

extern "C" char Scaleform_GFx_AS3_fl_geom_PointTI[];
extern "C" int Scaleform_GFx_AS3_ThunkFunc1_Method_part_138;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc1_Method_453)(void*, void*, void*);

// A value handle filled by the lookup: a type tag followed by object pointers.  src: layout of the released handle
struct Handle {
    int type;       // 0x00
    void* ptr08;    // 0x08
    void* ptr10;    // 0x10
    void* ptr18;    // 0x18
};

// The object that owns the lookup table and the dispatch flag.
struct Manager {
    uint64_t f000, f008, f010, f018, f020, f028, f030, f038;
    uint64_t f040, f048, f050, f058, f060, f068, f070, f078;
    uint64_t f080, f088, f090, f098, f0a0;
    uint8_t dispatchFlag;   // 0xa8
};

// The object holding a pointer to the dispatch table.
struct Holder {
    uint64_t f00, f08;
    void* tableBase;        // 0x10
};

// Looks up a handle, releases it when required, then dispatches to the callback.
void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Geom_All_11(void* unused, Manager* manager, Holder* holder, void* arg4,
                   uint32_t count, void* arg6)
{
    void* base = holder->tableBase;
    Handle handle;
    void* payload = 0;
    if (count > 0) {
        handle.type = 0;
        handle.ptr08 = 0;
        Scaleform_GFx_AS3_Impl_CoerceInternal(manager, Scaleform_GFx_AS3_fl_geom_PointTI, &handle, arg6);
        int tag = handle.type;
        payload = handle.ptr10;
        if ((tag & 0x1f) > 9) {
            uint8_t releaseFlag = (uint8_t)((uint32_t)tag >> 9);
            if (releaseFlag & 1)
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(&handle);
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(&handle);
        }
    }
    if (manager->dispatchFlag == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_453((char*)base + Scaleform_GFx_AS3_ThunkFunc1_Method_part_138, arg4, payload);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Geom_All_17

// @f4 0x1423bf8b0
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_15 {
struct ScriptObject
{
    const void* dispatch;
    uintptr_t collector;
    ScriptObject* next;
    ScriptObject* previous;
    volatile uint32_t referenceState;
};

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(ScriptObject* object);

struct ScriptReference
{
    ScriptObject* object;

    void Release()
    {
        ScriptObject* target = object;
        if (target && !(reinterpret_cast<uintptr_t>(target) & 1))
        {
            const uint32_t state = target->referenceState;
            if (state & 0x3fffff)
            {
                target->referenceState = state - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(target);
            }
        }
    }

    ScriptReference Copy() const
    {
        ScriptReference copy = { object };
        if (copy.object)
        {
            ++copy.object->referenceState;
            copy.object->referenceState &= 0x8fbfffff;
        }
        return copy;
    }
};

struct LoadState
{
    std::aligned_storage<0xa8, 8>::type state;
    bool cancelled;
};

struct ResultReceiver;

struct ScriptSource
{
    const void* dispatch;
    uint64_t flags;
    char* object;
};

struct ScriptCallbackState
{
    LoadState* load;
    ResultReceiver* receiver;
    ScriptReference result;
};

extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_651)(void* receiver, ScriptReference* result);
extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_part_172;

void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(ResultReceiver* receiver, ScriptObject* object);

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_11(void* unusedContext, LoadState* load, const ScriptSource* source, ResultReceiver* receiver)
{
    ScriptCallbackState callback = { load, receiver, { 0 } };
    Scaleform_GFx_AS3_ThunkFunc0_Method_651(source->object + Scaleform_GFx_AS3_ThunkFunc0_Method_part_172, &callback.result);
    if (!callback.load->cancelled)
    {
        ResultReceiver* destination = callback.receiver;
        ScriptReference result = callback.result.Copy();
        Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(destination, result.object);
        result.Release();
    }
    callback.result.Release();
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_15

// @f4 0x1423bf960
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_16 {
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

extern LookupFn Scaleform_GFx_AS3_ThunkFunc0_Method_670;
extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_part_184;

void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(void* target, RefObject* obj);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
    }
}

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_12(void* unused, Context* ctx, Holder* holder, void* target)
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
    Scaleform_GFx_AS3_ThunkFunc0_Method_670(holder->unk10 + Scaleform_GFx_AS3_ThunkFunc0_Method_part_184, &l.obj);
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
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_16

// @f4 0x1423bfc00
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_17 {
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

extern LookupFn Scaleform_GFx_AS3_ThunkFunc0_Method_671;
extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_part_185;

void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(void* target, RefObject* obj);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
    }
}

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_13(void* unused, Context* ctx, Holder* holder, void* target)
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
    Scaleform_GFx_AS3_ThunkFunc0_Method_671(holder->unk10 + Scaleform_GFx_AS3_ThunkFunc0_Method_part_185, &l.obj);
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
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_17

// @f4 0x1423bfda0
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_18 {
class __multiple_inheritance Listener;

struct MovieContext
{
    void* movieState[21];
    bool blockCallbacks;
};

struct CallbackTarget
{
    void* handler;
    void* movie;
    Listener* listener;
};

struct ActionValue
{
    uint32_t type;
    void* objectInterface;
    double number;
    double auxiliary;
};

union CallbackResult
{
    ActionValue* value;
    double storage;
};

struct CallbackArguments
{
    MovieContext* context;
    CallbackResult result;
    double number;
};

double Scaleform_GFx_NumberUtil_NaN();
extern void (Listener::*Scaleform_GFx_AS3_ThunkFunc0_Method_652)(double*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_14(void* handler, MovieContext* context, const CallbackTarget* target,
                  ActionValue* result)
{
    Listener* listener = target->listener;
    CallbackArguments callback;
    callback.context = context;
    callback.result.value = result;
    callback.number = Scaleform_GFx_NumberUtil_NaN();

    (listener->*Scaleform_GFx_AS3_ThunkFunc0_Method_652)(&callback.number);
    if (!callback.context->blockCallbacks)
    {
        ActionValue* value = callback.result.value;
        const uint32_t type = value->type;
        value->number = callback.number;
        value->type = (type & ~0x1bu) | 4;
        value->auxiliary = callback.result.storage;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_18

// @f4 0x1423bfe10
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_19 {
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

extern LookupFn Scaleform_GFx_AS3_ThunkFunc0_Method_672;
extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_part_186;

void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(void* target, RefObject* obj);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
    }
}

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_15(void* unused, Context* ctx, Holder* holder, void* target)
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
    Scaleform_GFx_AS3_ThunkFunc0_Method_672(holder->unk10 + Scaleform_GFx_AS3_ThunkFunc0_Method_part_186, &l.obj);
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
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_19

// @f4 0x1423bfec0
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_20 {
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

extern void (NativeTarget::*Scaleform_GFx_AS3_ThunkFunc0_Method_666)(bool& result);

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

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_16(void* self, CallState* state, CallArgs* args, ResultSlot* out)
{
    CallContext context = { state, out, false };
    (args->target->*Scaleform_GFx_AS3_ThunkFunc0_Method_666)(context.result);
    if (!context.state->failed)
    {
        ResultSlot* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue(flag);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_20

// @f4 0x1423bff30
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Geom_All_21 {
// The object whose flag decides whether the value is passed on.  src: reasoned
// name (call site; flag byte at +0xA8)
struct SampleTarget {
    uint8_t pad00[0xA8];  // 0x00
    uint8_t enabled;      // 0xA8
};

// The record that carries a byte offset into the hook block.  src: reasoned
// name (call site; pointer-sized offset at +0x10)
struct SampleRecord {
    uint8_t pad00[0x10];  // 0x00
    intptr_t offset;      // 0x10
};

extern "C" double Scaleform_GFx_NumberUtil_NaN(void* a, void* b, void* c, void* d);
extern "C" void* Scaleform_GFx_AS3_Value_Convert2Number(void* context, uint32_t* count, double* value);

// Function hook used for the sampled value, with its base offset next to it.
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc1_Method_437)(intptr_t address, void* userData, double value);
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_part_126;

// Samples a value and passes it to the engine hook when the target has not
// disabled sampling.  src: reasoned name (call site; hook pair in .data)
void Sample_InvokeHook(void* owner, SampleTarget* target, SampleRecord* record,
                       void* userData, uint32_t count, void* context)
{
    intptr_t offset = record->offset;
    double value = Scaleform_GFx_NumberUtil_NaN(owner, target, record, userData);
    struct SampleCall {
        SampleTarget* target;  // 0x00
        void* userData;        // 0x08
        double value;          // 0x10
    } call;
    call.target = target;
    call.userData = userData;
    call.value = value;
    if (count > 0)
        Scaleform_GFx_AS3_Value_Convert2Number(context, &count, &call.value);
    if (target->enabled == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_437(offset + Scaleform_GFx_AS3_ThunkFunc1_Method_part_126, call.userData, call.value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Geom_All_21

// @f4 0x1423bffc0
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_21 {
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

extern LookupFn Scaleform_GFx_AS3_ThunkFunc0_Method_647;
extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_part_168;

void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(void* target, RefObject* obj);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
    }
}

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_17(void* unused, Context* ctx, Holder* holder, void* target)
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
    Scaleform_GFx_AS3_ThunkFunc0_Method_647(holder->unk10 + Scaleform_GFx_AS3_ThunkFunc0_Method_part_168, &l.obj);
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
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_21

// @f4 0x1423c0120
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Geom_All_8 {
// The result of a value conversion (a class with a constructor, so it is returned through a hidden pointer).
class CheckResult {
public:
    CheckResult(bool ok) : result(ok) {}
    bool result;
};

// An ActionScript 3 value: kind flags (low five bits), a bonus word and a two-word payload (0x20 bytes).
struct Value {
    uint32_t flags;
    void* bonus;
    void* object;
    void* unk18;

    CheckResult Scaleform_GFx_AS3_Value_Convert2Number(double& number) const;
};

// The virtual machine; only its pending-exception flag is used here.
struct VM {
    bool IsException() const { return *(reinterpret_cast<const uint8_t*>(this) + 0xa8) != 0; }
};

struct ThunkInfo;

struct InstanceBase {
    void* unk00;
};
struct InstanceInterface {
    void* unk00;
};
// The native object the thunk calls into (more than one base, so its member pointers carry a this adjustment).
struct Instance : InstanceBase, InstanceInterface {
};

double Scaleform_GFx_NumberUtil_NaN();

extern void (Instance::*Scaleform_GFx_AS3_ThunkFunc2_Method_195)(Value& result, double a0, double a1);

struct DefaultArgs {
    DefaultArgs(double first, double second) : a0(first), a1(second) {}
    double a0;
    double a1;
};

struct UnboxArgs0 {
    UnboxArgs0(VM& machine, Value& returned) : vm(machine), result(returned) {}
    VM& vm;
    Value& result;
};

struct UnboxArgs1 : UnboxArgs0 {
    UnboxArgs1(VM& machine, Value& returned, unsigned argc, const Value* argv, const DefaultArgs& defaults)
        : UnboxArgs0(machine, returned), a0(defaults.a0)
    {
        if (argc > 0)
            argv[0].Scaleform_GFx_AS3_Value_Convert2Number(a0);
    }
    double a0;
};

struct UnboxArgs2 : UnboxArgs1 {
    UnboxArgs2(VM& machine, Value& returned, unsigned argc, const Value* argv, const DefaultArgs& defaults)
        : UnboxArgs1(machine, returned, argc, argv, defaults), a1(defaults.a1)
    {
        if (!machine.IsException() && argc > 1)
            argv[1].Scaleform_GFx_AS3_Value_Convert2Number(a1);
    }
    double a1;
};

// Native method thunk taking two Numbers: unboxes the arguments (NaN when missing) and, unless the VM has a pending
// exception, calls the bound method with the result value and both numbers.
void Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Geom_All_3(const ThunkInfo& info, VM& vm, const Value& self, Value& result, unsigned argc, const Value* argv)
{
    Instance* object = static_cast<Instance*>(self.object);
    UnboxArgs2 args(vm, result, argc, argv, DefaultArgs(Scaleform_GFx_NumberUtil_NaN(), Scaleform_GFx_NumberUtil_NaN()));
    if (!vm.IsException())
        (object->*Scaleform_GFx_AS3_ThunkFunc2_Method_195)(args.result, args.a0, args.a1);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Geom_All_8

// @f4 0x1423c01f0
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_22 {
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

extern NumberSetterMethod Scaleform_GFx_AS3_ThunkFunc0_Method_653;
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
    (object->*Scaleform_GFx_AS3_ThunkFunc0_Method_653)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_22

// @f4 0x1423c0310
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_23 {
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

extern NumberSetterMethod Scaleform_GFx_AS3_ThunkFunc0_Method_640;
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
    (object->*Scaleform_GFx_AS3_ThunkFunc0_Method_640)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_23

// @f4 0x1423c0380
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_24 {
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

extern LookupFn Scaleform_GFx_AS3_ThunkFunc0_Method_673;
extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_part_187;

void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(void* target, RefObject* obj);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
    }
}

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_18(void* unused, Context* ctx, Holder* holder, void* target)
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
    Scaleform_GFx_AS3_ThunkFunc0_Method_673(holder->unk10 + Scaleform_GFx_AS3_ThunkFunc0_Method_part_187, &l.obj);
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
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_24

// @f4 0x1423c04e0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_geom_Vector3D_MakeClassTraits {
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
extern "C" void Scaleform_GFx_AS3_Classes_fl_geom_Vector3D_ctor(void* cls, void* classTraits);
extern const ClassInfo Scaleform_GFx_AS3_fl_geom_Vector3DCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_geom_Vector3D_vftable[];
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_geom_Vector3D_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_geom {
class Vector3D
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    Vector3D(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_geom_Vector3D_vftable;
    }
    static Pickable<Vector3D> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_geom {
class Vector3D
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    Vector3D(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_InstanceTraits_fl_geom_Vector3D_vftable;
    }
};
}}

namespace Classes { namespace fl_geom {
class Vector3D;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f08de8 (TypeInfo "Vector3D", package "flash.geom"; its factory slot is this function)
Pickable<ClassTraits::fl_geom::Vector3D> ClassTraits::fl_geom::Vector3D::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<Vector3D> ctr(new (mh) Vector3D(vm, Scaleform_GFx_AS3_fl_geom_Vector3DCI));
    Pickable<InstanceTraits::fl_geom::Vector3D> itr(new (mh) InstanceTraits::fl_geom::Vector3D(vm, Scaleform_GFx_AS3_fl_geom_Vector3DCI));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x68, 0);
    if (cl)
        Scaleform_GFx_AS3_Classes_fl_geom_Vector3D_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_geom_Vector3D_MakeClassTraits

// @f4 0x1423c05c0
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Geom_All_25 {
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
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_part_127;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_438)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Geom_All_17(void* first, Object* object, Source* source, void* target, uint32_t count, void* context)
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
        Scaleform_GFx_AS3_ThunkFunc1_Method_438(Scaleform_GFx_AS3_ThunkFunc1_Method_part_127 + base, request.target, request.amount);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Geom_All_25

// @f4 0x1423c0650
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_25 {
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

extern LookupFn Scaleform_GFx_AS3_ThunkFunc0_Method_641;
extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_part_163;

void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(void* target, RefObject* obj);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
    }
}

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_19(void* unused, Context* ctx, Holder* holder, void* target)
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
    Scaleform_GFx_AS3_ThunkFunc0_Method_641(holder->unk10 + Scaleform_GFx_AS3_ThunkFunc0_Method_part_163, &l.obj);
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
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_25

// @f4 0x1423c07b0
namespace ns_Scaleform_GFx_AS3_ThunkFunc5_Func_AS3_Obj_Geom_All {
extern double Scaleform_GFx_NumberUtil_NaN();
struct CheckResult { bool result; };
struct Value;
extern CheckResult* Scaleform_GFx_AS3_Value_Convert2Number(const Value* val, CheckResult* cr, double& out);

struct VU_1423c07b0 {
    union {
        bool vbool;
        int32_t vint;
        uint32_t vuint;
        double vnumber;
        struct {
            void* p1;
            void* p2;
        } vptr;
    };

};

struct Value {
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    VU_1423c07b0 value;

};

struct VM_1423c07b0 {
    uint8_t unk00[0xA8];
    bool handleException;
};

struct BaseA { uint64_t a; };
struct BaseB { uint64_t b; };
struct Target : BaseA, BaseB {};

typedef void (Target::*MethodPtr)(Value&, double, double, double, double, double);
extern MethodPtr Scaleform_GFx_AS3_ThunkFunc5_Method_6;

struct UnboxBase {
    VM_1423c07b0* vm;
    Value* result;

    __forceinline UnboxBase(VM_1423c07b0& v, Value& res)
        : vm(&v), result(&res) {}
};
struct UnboxArgV1 : UnboxBase {
    double a1;

    __forceinline UnboxArgV1(VM_1423c07b0& v, Value& res, uint32_t argc, const Value* argv, double d1)
        : UnboxBase(v, res), a1(d1) {
        if (argc > 0) {
            CheckResult cr; Scaleform_GFx_AS3_Value_Convert2Number(&argv[0], &cr, a1);
        }
    }
};
struct UnboxArgV2 : UnboxArgV1 {
    double a2;

    __forceinline UnboxArgV2(VM_1423c07b0& v, Value& res, uint32_t argc, const Value* argv, double d1, double d2)
        : UnboxArgV1(v, res, argc, argv, d1), a2(d2) {
        if (!v.handleException && argc > 1) {
            CheckResult cr; Scaleform_GFx_AS3_Value_Convert2Number(&argv[1], &cr, a2);
        }
    }
};
struct UnboxArgV3 : UnboxArgV2 {
    double a3;

    __forceinline UnboxArgV3(VM_1423c07b0& v, Value& res, uint32_t argc, const Value* argv, double d1, double d2, double d3)
        : UnboxArgV2(v, res, argc, argv, d1, d2), a3(d3) {
        if (!v.handleException && argc > 2) {
            CheckResult cr; Scaleform_GFx_AS3_Value_Convert2Number(&argv[2], &cr, a3);
        }
    }
};
struct UnboxArgV4 : UnboxArgV3 {
    double a4;

    __forceinline UnboxArgV4(VM_1423c07b0& v, Value& res, uint32_t argc, const Value* argv, double d1, double d2, double d3, double d4)
        : UnboxArgV3(v, res, argc, argv, d1, d2, d3), a4(d4) {
        if (!v.handleException && argc > 3) {
            CheckResult cr; Scaleform_GFx_AS3_Value_Convert2Number(&argv[3], &cr, a4);
        }
    }
};
struct UnboxArgV5 : UnboxArgV4 {
    double a5;

    __forceinline UnboxArgV5(VM_1423c07b0& v, Value& res, uint32_t argc, const Value* argv, double d1, double d2, double d3, double d4, double d5)
        : UnboxArgV4(v, res, argc, argv, d1, d2, d3, d4), a5(d5) {
        if (!v.handleException && argc > 4) {
            CheckResult cr; Scaleform_GFx_AS3_Value_Convert2Number(&argv[4], &cr, a5);
        }
    }
};

struct ThunkInfo {};

struct ThunkFunc5 {
    static void Func(const ThunkInfo& ti, VM_1423c07b0& vm, const Value& _this, Value& result, uint32_t argc, const Value* argv);
};

// src: PC_PDB_2019 0x1423c07b0
void ThunkFunc5::Func(const ThunkInfo& ti, VM_1423c07b0& vm, const Value& _this, Value& result, uint32_t argc, const Value* argv) {
    Target* obj = (Target*)_this.value.vptr.p1;
    UnboxArgV5 args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN(), Scaleform_GFx_NumberUtil_NaN(), 0.0, 0.0, 0.0);
    if (!vm.handleException) {
        (obj->*Scaleform_GFx_AS3_ThunkFunc5_Method_6)(*args.result, args.a1, args.a2, args.a3, args.a4, args.a5);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc5_Func_AS3_Obj_Geom_All

// @f4 0x1423c0940
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_26 {
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_part_181;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_667)(void*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_20(void* apA, void* apB, char* apC, void* apD)
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_667(*reinterpret_cast<char**>(apC + 0x10) + Scaleform_GFx_AS3_ThunkFunc0_Method_part_181, apD);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_26

// @f4 0x1423c0960
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_27 {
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

extern LookupFn Scaleform_GFx_AS3_ThunkFunc0_Method_654;
extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_part_173;

void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(void* target, RefObject* obj);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
    }
}

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_21(void* unused, Context* ctx, Holder* holder, void* target)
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
    Scaleform_GFx_AS3_ThunkFunc0_Method_654(holder->unk10 + Scaleform_GFx_AS3_ThunkFunc0_Method_part_173, &l.obj);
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
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_27

// @f4 0x1423c0ac0
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_28 {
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

extern LookupFn Scaleform_GFx_AS3_ThunkFunc0_Method_674;
extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_part_188;

void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(void* target, RefObject* obj);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
    }
}

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_22(void* unused, Context* ctx, Holder* holder, void* target)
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
    Scaleform_GFx_AS3_ThunkFunc0_Method_674(holder->unk10 + Scaleform_GFx_AS3_ThunkFunc0_Method_part_188, &l.obj);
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
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_28

// @f4 0x1423c0b70
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_29 {
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_668)(void* target, void* slot);
extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_part_182;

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

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_23(void* owner, SceneObject* object, AnimationContext* context, void* target) {
    char* anchor = context->anchor;
    Frame frame;
    frame.object = object;
    frame.target = target;
    frame.ref = &frame.object->node->attachment->object;
    ++frame.ref->refCount;
    Scaleform_GFx_AS3_ThunkFunc0_Method_668(anchor + Scaleform_GFx_AS3_ThunkFunc0_Method_part_182, &frame.ref);
    if (!frame.object->visible)
        Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_ASString(frame.target, &frame.ref);
    frame.ref->Release();
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_29

// @f4 0x1423c0be0
namespace ns_Scaleform_GFx_AS3_ThunkFunc5_Func_AS3_Obj_Geom_All_2 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// src: reasoned from the callback signature.
struct ThunkInfo;
class __multiple_inheritance Instance;

// src: reasoned from the conversion's status return.
struct CheckResult {
    bool succeeded;
};

// src: reasoned from the argument stride and receiver payload.
struct Value {
    std::aligned_storage<16, 8>::type metadata;
    Instance* object;
    uintptr_t auxiliaryPayload;

    CheckResult Scaleform_GFx_AS3_Value_Convert2Number(double& number) const;
};

// src: reasoned from the exception check during argument conversion.
struct VM {
    std::aligned_storage<0xa8, 8>::type runtimeState;
    bool handlingException;
};

}
}
}

using namespace Scaleform::GFx::AS3;

extern double Scaleform_GFx_NumberUtil_NaN();
extern void (Instance::*Scaleform_GFx_AS3_ThunkFunc5_Method_7)(Value&, double, double, double, double, double);

// src: reasoned from converting up to five numeric arguments and invoking the bound method.
void InvokeFiveNumberThunk(const ThunkInfo&, VM& vm, const Value& receiver, Value& result,
                          unsigned count, const Value* values)
{
    Instance* instance = receiver.object;
    double secondDefault = Scaleform_GFx_NumberUtil_NaN();
    // src: reasoned from the result buffer and converted positional arguments.
    struct Arguments {
        VM* vm;
        Value* result;
        double first;
        double second;
        double third;
        double fourth;
        double fifth;
    };
    double firstDefault = Scaleform_GFx_NumberUtil_NaN();
    Arguments args;
    args.result = &result;
    unsigned supplied = count;
    args.vm = &vm;
    args.first = firstDefault;
    if (supplied > 0)
        values[0].Scaleform_GFx_AS3_Value_Convert2Number(args.first);
    args.second = secondDefault;
    if (!vm.handlingException && supplied > 1)
        values[1].Scaleform_GFx_AS3_Value_Convert2Number(args.second);
    args.third = 0.0;
    if (!vm.handlingException && supplied > 2)
        values[2].Scaleform_GFx_AS3_Value_Convert2Number(args.third);
    args.fourth = 0.0;
    if (!vm.handlingException && supplied > 3)
        values[3].Scaleform_GFx_AS3_Value_Convert2Number(args.fourth);
    args.fifth = 0.0;
    if (!vm.handlingException) {
        if (supplied > 4)
            values[4].Scaleform_GFx_AS3_Value_Convert2Number(args.fifth);
        if (!vm.handlingException)
            (instance->*Scaleform_GFx_AS3_ThunkFunc5_Method_7)(*args.result, args.first, args.second, args.third,
                                     args.fourth, args.fifth);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc5_Func_AS3_Obj_Geom_All_2

// @f4 0x1423c0d70
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_30 {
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

extern LookupFn Scaleform_GFx_AS3_ThunkFunc0_Method_642;
extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_part_164;

void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(void* target, RefObject* obj);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
    }
}

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_24(void* unused, Context* ctx, Holder* holder, void* target)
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
    Scaleform_GFx_AS3_ThunkFunc0_Method_642(holder->unk10 + Scaleform_GFx_AS3_ThunkFunc0_Method_part_164, &l.obj);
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
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_30

// @f4 0x1423c1200
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_31 {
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

extern LookupFn Scaleform_GFx_AS3_ThunkFunc0_Method_675;
extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_part_189;

void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(void* target, RefObject* obj);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
    }
}

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_25(void* unused, Context* ctx, Holder* holder, void* target)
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
    Scaleform_GFx_AS3_ThunkFunc0_Method_675(holder->unk10 + Scaleform_GFx_AS3_ThunkFunc0_Method_part_189, &l.obj);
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
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_31

// @f4 0x1423c1370
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_32 {
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_part_169;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_648)(void*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_26(void* apA, void* apB, char* apC, void* apD)
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_648(*reinterpret_cast<char**>(apC + 0x10) + Scaleform_GFx_AS3_ThunkFunc0_Method_part_169, apD);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_32

// @f4 0x1423c1640
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_33 {
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_part_170;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_649)(void*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_27(void* apA, void* apB, char* apC, void* apD)
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_649(*reinterpret_cast<char**>(apC + 0x10) + Scaleform_GFx_AS3_ThunkFunc0_Method_part_170, apD);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_33

// @f4 0x1423c17c0
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Geom_All_34 {
struct Obj {
    char pad[0xa8];
    uint8_t disabled;
};

struct Rec {
    char pad[0x10];
    int64_t index;
};

struct Args {
    Obj* self;
    void* key;
    double value;
};

extern double Scaleform_GFx_NumberUtil_NaN(void* a);
extern void Scaleform_GFx_AS3_Value_Convert2Number(void* ctx, uint32_t* count, double* value);
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_434)(int64_t index, void* key, double value);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_part_123;

void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Geom_All_23(void* a, Obj* self, Rec* rec, void* key, uint32_t count, void* ctx) {
    int64_t index = rec->index;
    Args args;
    args.value = Scaleform_GFx_NumberUtil_NaN(a);
    args.self = self;
    args.key = key;
    if (count > 0) {
        Scaleform_GFx_AS3_Value_Convert2Number(ctx, &count, &args.value);
    }
    if (!self->disabled) {
        Scaleform_GFx_AS3_ThunkFunc1_Method_434(Scaleform_GFx_AS3_ThunkFunc1_Method_part_123 + index, args.key, args.value);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Geom_All_34

// @f4 0x1423c1850
namespace ns_Scaleform_GFx_AS3_ThunkFunc3_Func_AS3_Obj_Geom_All_7 {
struct AS3Value {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;
};

struct CheckResult {
    bool ok;
};

extern "C" {
double Scaleform_GFx_NumberUtil_NaN();
CheckResult* Scaleform_GFx_AS3_Value_Convert2Number(const AS3Value* self, CheckResult* out, double& v);
}

struct ThunkInfo {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_1423c1850 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr {
    void (*fn)(void*, AS3Value&, double, double, double);
    int32_t adj;
};

extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc3_Method_20;

struct UnboxArgV0 {
    VM_1423c1850* vm;
    AS3Value* result;

    UnboxArgV0(VM_1423c1850& v, AS3Value& r) : vm(&v), result(&r) {}
};

struct UnboxArgV1 : public UnboxArgV0 {
    double v1;

    UnboxArgV1(VM_1423c1850& vm, AS3Value& r, uint32_t argc, const AS3Value* argv, double def)
        : UnboxArgV0(vm, r), v1(def) {
        if (argc > 0) {
            CheckResult cr;
            Scaleform_GFx_AS3_Value_Convert2Number(&argv[0], &cr, v1);
        }
    }
};

struct UnboxArgV2 : public UnboxArgV1 {
    double v2;

    UnboxArgV2(VM_1423c1850& vm, AS3Value& r, uint32_t argc, const AS3Value* argv, double def1, double def2)
        : UnboxArgV1(vm, r, argc, argv, def1), v2(def2) {
        if (!vm.ExceptionThrown && argc > 1) {
            CheckResult cr;
            Scaleform_GFx_AS3_Value_Convert2Number(&argv[1], &cr, v2);
        }
    }
};

struct UnboxArgV3 : public UnboxArgV2 {
    double v3;

    UnboxArgV3(VM_1423c1850& vm, AS3Value& r, uint32_t argc, const AS3Value* argv, double def1, double def2, double def3)
        : UnboxArgV2(vm, r, argc, argv, def1, def2), v3(def3) {
        if (!vm.ExceptionThrown && argc > 2) {
            CheckResult cr;
            Scaleform_GFx_AS3_Value_Convert2Number(&argv[2], &cr, v3);
        }
    }
};

// src: PC_PDB_2019 0x1423c1850
void Scaleform_GFx_AS3_ThunkFunc3_Func_AS3_Obj_Geom_All_3(
    const void*,
    VM_1423c1850& vm,
    const ThunkInfo& ti,
    AS3Value& result,
    uint32_t argc,
    const AS3Value* argv
) {
    void* obj = ti.obj;
    double d3 = Scaleform_GFx_NumberUtil_NaN();
    double d2 = Scaleform_GFx_NumberUtil_NaN();
    double d1 = Scaleform_GFx_NumberUtil_NaN();
    UnboxArgV3 args(vm, result, argc, argv, d1, d2, d3);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc3_Method_20.adj;
        Scaleform_GFx_AS3_ThunkFunc3_Method_20.fn(self, *args.result, args.v1, args.v2, args.v3);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc3_Func_AS3_Obj_Geom_All_7

// @f4 0x1423c1980
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Geom_All_11 {
// Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Geom_All_4: the script-side entry of a native method that takes two numbers: reads the first two arguments as
// numbers (Scaleform_GFx_NumberUtil_NaN's value for each that is missing), stopping once the call has raised an exception, and
// unless it has, calls the method held in Scaleform_GFx_AS3_ThunkFunc2_Method_189 on the target object. Written after the Scaleform GFx source
// (private reference); every type is a private stand-in with names of our own.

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
    uint8_t unknown018[0x8];
};

struct ScriptMachine
{
    uint8_t unknown000[0xa8];
    bool exceptionPending;
};

struct CallInfo;

extern void (ScriptObject::*Scaleform_GFx_AS3_ThunkFunc2_Method_189)(ScriptValue& result, double first, double second);

double Scaleform_GFx_NumberUtil_NaN();

// Reads the first argument as a number, keeping the fallback when there is none.
struct OneNumberArgument
{
    OneNumberArgument(ScriptMachine& machine, ScriptValue& result, uint32_t count, const ScriptValue* arguments,
                      double fallback)
        : machine(machine), result(result), first(fallback)
    {
        if (count > 0)
            arguments[0].Scaleform_GFx_AS3_Value_Convert2Number(first);
    }

    ScriptMachine& machine;
    ScriptValue& result;
    double first;
};

// Adds the second argument, read only while no exception is pending.
struct TwoNumberArguments : OneNumberArgument
{
    TwoNumberArguments(ScriptMachine& machine, ScriptValue& result, uint32_t count, const ScriptValue* arguments,
                       double firstFallback, double secondFallback)
        : OneNumberArgument(machine, result, count, arguments, firstFallback), second(secondFallback)
    {
        if (!machine.exceptionPending && count > 1)
            arguments[1].Scaleform_GFx_AS3_Value_Convert2Number(second);
    }

    double second;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Geom_All_4(const CallInfo& info, ScriptMachine& machine, const ScriptValue& self, ScriptValue& result,
                   uint32_t count, const ScriptValue* arguments)
{
    ScriptObject* object = self.object;
    TwoNumberArguments values(machine, result, count, arguments, Scaleform_GFx_NumberUtil_NaN(), Scaleform_GFx_NumberUtil_NaN());
    if (!machine.exceptionPending)
        (object->*Scaleform_GFx_AS3_ThunkFunc2_Method_189)(values.result, values.first, values.second);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Geom_All_11

// @f4 0x1423c1a50
namespace ns_Scaleform_GFx_AS3_ThunkFunc3_Func_AS3_Obj_Geom_All_8 {
struct AS3Value {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;
};

struct CheckResult {
    bool ok;
};

extern "C" {
double Scaleform_GFx_NumberUtil_NaN();
CheckResult* Scaleform_GFx_AS3_Value_Convert2Number(const AS3Value* self, CheckResult* out, double& v);
}

struct ThunkInfo {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_1423c1a50 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr {
    void (*fn)(void*, AS3Value&, double, double, double);
    int32_t adj;
};

extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc3_Method_21;

struct UnboxArgV0 {
    VM_1423c1a50* vm;
    AS3Value* result;

    UnboxArgV0(VM_1423c1a50& v, AS3Value& r) : vm(&v), result(&r) {}
};

struct UnboxArgV1 : public UnboxArgV0 {
    double v1;

    UnboxArgV1(VM_1423c1a50& vm, AS3Value& r, uint32_t argc, const AS3Value* argv, double def)
        : UnboxArgV0(vm, r), v1(def) {
        if (argc > 0) {
            CheckResult cr;
            Scaleform_GFx_AS3_Value_Convert2Number(&argv[0], &cr, v1);
        }
    }
};

struct UnboxArgV2 : public UnboxArgV1 {
    double v2;

    UnboxArgV2(VM_1423c1a50& vm, AS3Value& r, uint32_t argc, const AS3Value* argv, double def1, double def2)
        : UnboxArgV1(vm, r, argc, argv, def1), v2(def2) {
        if (!vm.ExceptionThrown && argc > 1) {
            CheckResult cr;
            Scaleform_GFx_AS3_Value_Convert2Number(&argv[1], &cr, v2);
        }
    }
};

struct UnboxArgV3 : public UnboxArgV2 {
    double v3;

    UnboxArgV3(VM_1423c1a50& vm, AS3Value& r, uint32_t argc, const AS3Value* argv, double def1, double def2, double def3)
        : UnboxArgV2(vm, r, argc, argv, def1, def2), v3(def3) {
        if (!vm.ExceptionThrown && argc > 2) {
            CheckResult cr;
            Scaleform_GFx_AS3_Value_Convert2Number(&argv[2], &cr, v3);
        }
    }
};

// src: PC_PDB_2019 0x1423c1a50
void Scaleform_GFx_AS3_ThunkFunc3_Func_AS3_Obj_Geom_All_4(
    const void*,
    VM_1423c1a50& vm,
    const ThunkInfo& ti,
    AS3Value& result,
    uint32_t argc,
    const AS3Value* argv
) {
    void* obj = ti.obj;
    double d3 = Scaleform_GFx_NumberUtil_NaN();
    double d2 = Scaleform_GFx_NumberUtil_NaN();
    double d1 = Scaleform_GFx_NumberUtil_NaN();
    UnboxArgV3 args(vm, result, argc, argv, d1, d2, d3);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc3_Method_21.adj;
        Scaleform_GFx_AS3_ThunkFunc3_Method_21.fn(self, *args.result, args.v1, args.v2, args.v3);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc3_Func_AS3_Obj_Geom_All_8

// @f4 0x1423c1b80
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_34 {
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_650)(void* target, void* slot);
extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_part_171;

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

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_28(void* owner, SceneObject* object, AnimationContext* context, void* target) {
    char* anchor = context->anchor;
    Frame frame;
    frame.object = object;
    frame.target = target;
    frame.ref = &frame.object->node->attachment->object;
    ++frame.ref->refCount;
    Scaleform_GFx_AS3_ThunkFunc0_Method_650(anchor + Scaleform_GFx_AS3_ThunkFunc0_Method_part_171, &frame.ref);
    if (!frame.object->visible)
        Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_ASString(frame.target, &frame.ref);
    frame.ref->Release();
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_34

// @f4 0x1423c1bf0
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_35 {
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

extern NumberSetterMethod Scaleform_GFx_AS3_ThunkFunc0_Method_629;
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
    (object->*Scaleform_GFx_AS3_ThunkFunc0_Method_629)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_35

// @f4 0x1423c1c60
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_36 {
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_part_157;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_627)(long long, unsigned int*);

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
void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_29(void* unused, Context* context, Source* source, Record* record)
{
    Lookup lookup;
    lookup.context = context;
    lookup.record = record;
    lookup.code = 0;
    Scaleform_GFx_AS3_ThunkFunc0_Method_627(static_cast<long long>(Scaleform_GFx_AS3_ThunkFunc0_Method_part_157) + source->offset, &lookup.code);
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
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_36

// @f4 0x1423c1cd0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_geom_Rectangle_MakeClassTraits {
struct PoolVTable {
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
    void* (__fastcall* allocate)(void* self, uint32_t byteCount, uint32_t flags);
};

struct Pool {
    PoolVTable* vtable;
};

struct Context {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    Pool* pool;
};

struct Handle {
    void* first;
};

extern "C" {
extern char Scaleform_GFx_AS3_fl_geom_RectangleCI[];
extern char Scaleform_GFx_AS3_ClassTraits_fl_geom_Rectangle_vftable[];
extern char Scaleform_GFx_AS3_InstanceTraits_fl_geom_Rectangle_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void* object, Context* context, const void* tag);
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void* object, Context* context, const void* tag);
void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(void* first, void* second);
void Scaleform_GFx_AS3_Class_ctor(void* object, void* first);
}

Handle* Scaleform_GFx_AS3_ClassTraits_fl_geom_Rectangle_MakeClassTraits(Handle* out, Context* context) {
    void* first;
    void* second;
    Pool* pool = context->pool;
    if (void* p = pool->vtable->allocate(pool, 0xd0, 0)) {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(p, context, &Scaleform_GFx_AS3_fl_geom_RectangleCI);
        *(void**)p = &Scaleform_GFx_AS3_ClassTraits_fl_geom_Rectangle_vftable;
        first = p;
    } else {
        first = nullptr;
    }
    PoolVTable* vtable = pool->vtable;
    out->first = first;
    if (void* q = vtable->allocate(pool, 0xf0, 0)) {
        Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(q, context, &Scaleform_GFx_AS3_fl_geom_RectangleCI);
        *(void**)q = &Scaleform_GFx_AS3_InstanceTraits_fl_geom_Rectangle_vftable;
        second = q;
    } else {
        second = nullptr;
    }
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(out->first, second);
    if (void* r = pool->vtable->allocate(pool, 0x50, 0)) {
        Scaleform_GFx_AS3_Class_ctor(r, out->first);
    }
    return out;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_geom_Rectangle_MakeClassTraits

// @f4 0x1423c1db0
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_37 {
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

extern LookupFn Scaleform_GFx_AS3_ThunkFunc0_Method_643;
extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_part_165;

void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(void* target, RefObject* obj);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
    }
}

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_30(void* unused, Context* ctx, Holder* holder, void* target)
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
    Scaleform_GFx_AS3_ThunkFunc0_Method_643(holder->unk10 + Scaleform_GFx_AS3_ThunkFunc0_Method_part_165, &l.obj);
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
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_37

// @f4 0x1423c1fa0
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_38 {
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

extern NumberSetterMethod Scaleform_GFx_AS3_ThunkFunc0_Method_630;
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
    (object->*Scaleform_GFx_AS3_ThunkFunc0_Method_630)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_38

// @f4 0x1423c2130
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Geom_All_37 {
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
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_part_105;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_415)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Geom_All_24(void* first, Object* object, Source* source, void* target, uint32_t count, void* context)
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
        Scaleform_GFx_AS3_ThunkFunc1_Method_415(Scaleform_GFx_AS3_ThunkFunc1_Method_part_105 + base, request.target, request.amount);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Geom_All_37

// @f4 0x1423c21c0
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Geom_All_12 {
// Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Geom_All_5: the script-side entry of a native method that takes two numbers: reads the first two arguments as
// numbers (Scaleform_GFx_NumberUtil_NaN's value for each that is missing), stopping once the call has raised an exception, and
// unless it has, calls the method held in Scaleform_GFx_AS3_ThunkFunc2_Method_190 on the target object. Written after the Scaleform GFx source
// (private reference); every type is a private stand-in with names of our own.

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
    uint8_t unknown018[0x8];
};

struct ScriptMachine
{
    uint8_t unknown000[0xa8];
    bool exceptionPending;
};

struct CallInfo;

extern void (ScriptObject::*Scaleform_GFx_AS3_ThunkFunc2_Method_190)(ScriptValue& result, double first, double second);

double Scaleform_GFx_NumberUtil_NaN();

// Reads the first argument as a number, keeping the fallback when there is none.
struct OneNumberArgument
{
    OneNumberArgument(ScriptMachine& machine, ScriptValue& result, uint32_t count, const ScriptValue* arguments,
                      double fallback)
        : machine(machine), result(result), first(fallback)
    {
        if (count > 0)
            arguments[0].Scaleform_GFx_AS3_Value_Convert2Number(first);
    }

    ScriptMachine& machine;
    ScriptValue& result;
    double first;
};

// Adds the second argument, read only while no exception is pending.
struct TwoNumberArguments : OneNumberArgument
{
    TwoNumberArguments(ScriptMachine& machine, ScriptValue& result, uint32_t count, const ScriptValue* arguments,
                       double firstFallback, double secondFallback)
        : OneNumberArgument(machine, result, count, arguments, firstFallback), second(secondFallback)
    {
        if (!machine.exceptionPending && count > 1)
            arguments[1].Scaleform_GFx_AS3_Value_Convert2Number(second);
    }

    double second;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Geom_All_5(const CallInfo& info, ScriptMachine& machine, const ScriptValue& self, ScriptValue& result,
                   uint32_t count, const ScriptValue* arguments)
{
    ScriptObject* object = self.object;
    TwoNumberArguments values(machine, result, count, arguments, Scaleform_GFx_NumberUtil_NaN(), Scaleform_GFx_NumberUtil_NaN());
    if (!machine.exceptionPending)
        (object->*Scaleform_GFx_AS3_ThunkFunc2_Method_190)(values.result, values.first, values.second);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Geom_All_12

// @f4 0x1423c2290
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Geom_All_38 {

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

extern HandlerMethod Scaleform_GFx_AS3_ThunkFunc1_Method_413;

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

void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Geom_All_25(void* self, Caller* caller, Owner* owner, void* data, uint32_t argCount, const GFxValue* args)
{
    Handler* handler = owner->handler;
    CallArgs call = { caller, data, 0 };
    if (argCount > 0)
    {
        args->Scaleform_GFx_AS3_Value_Convert2UInt32(&call.value);
    }
    if (!caller->disabled)
    {
        (handler->*Scaleform_GFx_AS3_ThunkFunc1_Method_413)(call.data, call.value);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Geom_All_38

// @f4 0x1423c2440
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_39 {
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

extern NumberSetterMethod Scaleform_GFx_AS3_ThunkFunc0_Method_631;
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
    (object->*Scaleform_GFx_AS3_ThunkFunc0_Method_631)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_39

// @f4 0x1423c2560
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_geom_Matrix3D_MakeClassTraits {
// A memory allocator exposing Allocate in virtual slot 0x50.  src: reasoned name (vtable slot).
struct Allocator {
    virtual void slot00() = 0;
    virtual void slot01() = 0;
    virtual void slot02() = 0;
    virtual void slot03() = 0;
    virtual void slot04() = 0;
    virtual void slot05() = 0;
    virtual void slot06() = 0;
    virtual void slot07() = 0;
    virtual void slot08() = 0;
    virtual void slot09() = 0;
    virtual void* Allocate(uint32_t size, uint32_t flags) = 0;
};

// The object that owns the allocator.  src: reasoned name (allocator at +0x30).
struct Creator {
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
    Allocator* allocator;       // +0x30
};

// The pair of created objects returned by the factory.  src: reasoned name.
struct Result {
    void* first;                // +0x00
};

extern "C" char Scaleform_GFx_AS3_fl_geom_Matrix3DCI;
extern "C" char Scaleform_GFx_AS3_ClassTraits_fl_geom_Matrix3D_vftable;
extern "C" char Scaleform_GFx_AS3_InstanceTraits_fl_geom_Matrix3D_vftable;
extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void* object, void* creator, void* info);
extern "C" void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void* object, void* creator, void* info);
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(void* first, void* second);
extern "C" void Scaleform_GFx_AS3_Class_ctor(void* object, void* first);

// Creates the two paired objects, links them, and registers a third helper.  src: reasoned name (call site).
Result* Scaleform_GFx_AS3_ClassTraits_fl_geom_Matrix3D_MakeClassTraits(Result* __restrict result, Creator* __restrict creator)
{
    void* first;
    Allocator* allocator = creator->allocator;
    first = allocator->Allocate(0xd0, 0);
    if (first)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(first, creator, &Scaleform_GFx_AS3_fl_geom_Matrix3DCI);
        *(void**)first = &Scaleform_GFx_AS3_ClassTraits_fl_geom_Matrix3D_vftable;
    }
    else
    {
        first = nullptr;
    }

    result->first = first;

    void* second;
    second = allocator->Allocate(0xf0, 0);
    if (second)
    {
        Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(second, creator, &Scaleform_GFx_AS3_fl_geom_Matrix3DCI);
        *(void**)second = &Scaleform_GFx_AS3_InstanceTraits_fl_geom_Matrix3D_vftable;
    }
    else
    {
        second = nullptr;
    }

    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(result->first, second);

    void* helper = allocator->Allocate(0x50, 0);
    if (helper)
        Scaleform_GFx_AS3_Class_ctor(helper, result->first);

    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_geom_Matrix3D_MakeClassTraits

// @f4 0x1423c2640
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_40 {
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_part_166;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_644)(void*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_31(void* apA, void* apB, char* apC, void* apD)
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_644(*reinterpret_cast<char**>(apC + 0x10) + Scaleform_GFx_AS3_ThunkFunc0_Method_part_166, apD);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_40

// @f4 0x1423c2660
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_41 {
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

extern NumberSetterMethod Scaleform_GFx_AS3_ThunkFunc0_Method_655;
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
    (object->*Scaleform_GFx_AS3_ThunkFunc0_Method_655)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_41

// @f4 0x1423c26d0
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Geom_All_41 {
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
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_part_106;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_416)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Geom_All_27(void* first, Object* object, Source* source, void* target, uint32_t count, void* context)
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
        Scaleform_GFx_AS3_ThunkFunc1_Method_416(Scaleform_GFx_AS3_ThunkFunc1_Method_part_106 + base, request.target, request.amount);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Geom_All_41

// @f4 0x1423c2760
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_42 {
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_628)(void* target, void* slot);
extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_part_158;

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

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_32(void* owner, SceneObject* object, AnimationContext* context, void* target) {
    char* anchor = context->anchor;
    Frame frame;
    frame.object = object;
    frame.target = target;
    frame.ref = &frame.object->node->attachment->object;
    ++frame.ref->refCount;
    Scaleform_GFx_AS3_ThunkFunc0_Method_628(anchor + Scaleform_GFx_AS3_ThunkFunc0_Method_part_158, &frame.ref);
    if (!frame.object->visible)
        Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_ASString(frame.target, &frame.ref);
    frame.ref->Release();
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_42

// @f4 0x1423c2910
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_43 {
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

extern NumberSetterMethod Scaleform_GFx_AS3_ThunkFunc0_Method_632;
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
    (object->*Scaleform_GFx_AS3_ThunkFunc0_Method_632)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_43

// @f4 0x1423c2980
namespace ns_Scaleform_GFx_AS3_ThunkFunc3_Func_AS3_Obj_Geom_All_9 {
struct Counted {
    char pad00[0x20];
    uint32_t refBits;
};

struct Target {
    char pad00[0xa8];
    bool locked;
};

struct Region {
    char pad00[0x10];
    char* base;
};

struct Holder {
    char pad00[0x40];
    char slots[1];
};

struct Result {
    Target* target;
    void* link;
    Counted* object;
    uint64_t extra0;
    uint64_t extra1;
};

struct Frame {
    double now;
    Result result;
    double stamp;
};

struct Pair {
    uint64_t first;
    uint64_t second;
};

typedef void (*ApplyFn)(char* where, Counted** object, uint64_t extra0, uint64_t extra1, double stamp);

extern int32_t Scaleform_GFx_AS3_ThunkFunc3_Method_part_3;
extern ApplyFn Scaleform_GFx_AS3_ThunkFunc3_Method_22;

double Scaleform_GFx_NumberUtil_NaN();
void Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Geom_All_5(Result* out, Target* target, void* arg, uint32_t mode, Holder* holder, Pair* pair);
void Scaleform_GFx_AS3_Value_Convert2Number(char* slots, Target** target, double* stamp);
void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(void* link, Counted* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Counted* object);

inline bool IsPointerTagged(const void* p) { return ((uintptr_t)p & 1) != 0; }

inline void ReleaseRef(Counted* object)
{
    if (object && !IsPointerTagged(object) && (object->refBits & 0x3fffff) != 0) {
        object->refBits = object->refBits - 1;
        Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(object);
    }
}

void Scaleform_GFx_AS3_ThunkFunc3_Func_AS3_Obj_Geom_All_5(void* context, Target* target, Region* region, void* arg, uint32_t mode, Holder* holder)
{
    char* base = region->base;
    Pair pair = { 0, 0 };
    Frame frame;
    frame.now = Scaleform_GFx_NumberUtil_NaN();
    double stamp = frame.now;
    Result& result = frame.result;
    Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Geom_All_5(&result, target, arg, mode, holder, &pair);
    frame.stamp = stamp;
    if (!target->locked) {
        if (mode > 2) {
            Target* scratch;
            Scaleform_GFx_AS3_Value_Convert2Number(holder->slots, &scratch, &frame.stamp);
            stamp = frame.stamp;
        }
        if (!target->locked)
            Scaleform_GFx_AS3_ThunkFunc3_Method_22(base + Scaleform_GFx_AS3_ThunkFunc3_Method_part_3, &result.object, result.extra0, result.extra1, stamp);
    }
    if (!result.target->locked) {
        Counted* object = result.object;
        void* link = result.link;
        if (object) {
            object->refBits = object->refBits + 1;
            object->refBits &= 0x8fbfffff;
        }
        Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(link, object);
        if (object && !IsPointerTagged(object) && (object->refBits & 0x3fffff) != 0) {
            object->refBits = object->refBits - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(object);
        }
    }
    ReleaseRef(result.object);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc3_Func_AS3_Obj_Geom_All_9

// @f4 0x1423c2af0
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_44 {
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

extern LookupFn Scaleform_GFx_AS3_ThunkFunc0_Method_656;
extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_part_174;

void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(void* target, RefObject* obj);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
    }
}

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_33(void* unused, Context* ctx, Holder* holder, void* target)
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
    Scaleform_GFx_AS3_ThunkFunc0_Method_656(holder->unk10 + Scaleform_GFx_AS3_ThunkFunc0_Method_part_174, &l.obj);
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
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_44

// @f4 0x1423c2ba0
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Geom_All_43 {
struct CallbackObject;
struct ScriptValue;
struct NativeCallback;

struct MovieContext
{
    uint8_t movieState[0xa8];
    bool suppressCallback;
};

struct CallbackTarget
{
    void* dispatch;
    void* movie;
    char* object;
};

struct CallbackInvocation
{
    MovieContext* movie;
    CallbackObject* callback;
    double number;
};

double Scaleform_GFx_NumberUtil_NaN();
bool* Scaleform_GFx_AS3_Value_Convert2Number(const ScriptValue* value, bool* converted, double* number);
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_part_107;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_417)(void* receiver, CallbackObject* callback, double number);

void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Geom_All_28(NativeCallback*, MovieContext* movie, const CallbackTarget* target,
                   CallbackObject* callback, uint32_t argumentCount, const ScriptValue* arguments)
{
    char* receiver = target->object;
    double defaultNumber = Scaleform_GFx_NumberUtil_NaN();
    CallbackInvocation invocation = {movie, callback, defaultNumber};
    if (argumentCount > 0)
    {
        bool converted;
        Scaleform_GFx_AS3_Value_Convert2Number(arguments, &converted, &invocation.number);
    }
    if (!movie->suppressCallback)
        Scaleform_GFx_AS3_ThunkFunc1_Method_417(receiver + Scaleform_GFx_AS3_ThunkFunc1_Method_part_107, invocation.callback, invocation.number);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Geom_All_43

// @f4 0x1423c2e30
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_45 {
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

extern NumberSetterMethod Scaleform_GFx_AS3_ThunkFunc0_Method_633;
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
    (object->*Scaleform_GFx_AS3_ThunkFunc0_Method_633)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_45

// @f4 0x1423c2ea0
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_46 {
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

extern NumberSetterMethod Scaleform_GFx_AS3_ThunkFunc0_Method_658;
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
    (object->*Scaleform_GFx_AS3_ThunkFunc0_Method_658)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_46

// @f4 0x1423c2f10
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_47 {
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

extern void (NativeTarget::*Scaleform_GFx_AS3_ThunkFunc0_Method_645)(bool& result);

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

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_34(void* self, CallState* state, CallArgs* args, ResultSlot* out)
{
    CallContext context = { state, out, false };
    (args->target->*Scaleform_GFx_AS3_ThunkFunc0_Method_645)(context.result);
    if (!context.state->failed)
    {
        ResultSlot* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue(flag);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_47

// @f4 0x1423c2f80
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Geom_All_45 {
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
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_part_129;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_441)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Geom_All_30(void* first, Object* object, Source* source, void* target, uint32_t count, void* context)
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
        Scaleform_GFx_AS3_ThunkFunc1_Method_441(Scaleform_GFx_AS3_ThunkFunc1_Method_part_129 + base, request.target, request.amount);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Geom_All_45

// @f4 0x1423c3010
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Geom_All_46 {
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
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_part_108;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_418)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Geom_All_31(void* first, Object* object, Source* source, void* target, uint32_t count, void* context)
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
        Scaleform_GFx_AS3_ThunkFunc1_Method_418(Scaleform_GFx_AS3_ThunkFunc1_Method_part_108 + base, request.target, request.amount);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Geom_All_46

// @f4 0x1423c30a0
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Geom_All_47 {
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
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_part_131;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_443)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Geom_All_32(void* first, Object* object, Source* source, void* target, uint32_t count, void* context)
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
        Scaleform_GFx_AS3_ThunkFunc1_Method_443(Scaleform_GFx_AS3_ThunkFunc1_Method_part_131 + base, request.target, request.amount);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Geom_All_47

// @f4 0x1423c3130
namespace ns_Scaleform_GFx_AS3_ThunkFunc3_Func_AS3_Obj_Geom_All_10 {
// src: PC_PDB_2019 0x1423c3130

struct Value
{
    enum Kind
    {
        LastPrimitive = 9,
        KindMask = 31
    };

    union VU
    {
        struct
        {
            void* VStr;   // +0x10
            void* VObj;   // +0x18
        } VS;
        double VNumber;
    };

    unsigned int Flags;   // +0x00
    int pad_04;           // +0x04
    void* Bonus;          // +0x08
    VU value;             // +0x10
};

struct VM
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
    uint64_t unknowna0;
    bool HandleException;   // +0xa8
};

// Default argument block handed to the unbox constructor.
struct DefArgs3
{
    void* Default0;   // +0x00
    void* Default1;   // +0x08
    void* Default2;   // +0x10
};

// Unboxed arguments handed to the script method.
struct __declspec(align(16)) UnboxArgV2
{
    VM* Vm;        // +0x00
    Value* Result; // +0x08
    void* Arg0;    // +0x10
    void* Arg1;    // +0x18
    uint64_t unknown20;
    uint64_t unknown28;
};

extern const unsigned char Scaleform_GFx_AS3_fl_geom_Vector3DTI[];   // Vector3D type info
extern void (*Scaleform_GFx_AS3_ThunkFunc3_Method_23)(void* self, Value* result, void* arg0, void* arg1, void* arg2);
extern int Scaleform_GFx_AS3_ThunkFunc3_Method_part_4;                     // this-adjust delta for the method

void Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Geom_All_3(UnboxArgV2* self, VM* vm, Value* result, unsigned int argc, const Value* argv,
                   const DefArgs3* defaults);
void Scaleform_GFx_AS3_Impl_CoerceInternal(VM* vm, const void* type, Value* out, const Value* in);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* value);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Value* value);

// Scaleform::GFx::AS3::ThunkFunc3<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D,16,
//     Scaleform::GFx::AS3::Value const, Scaleform::GFx::AS3::Instances::fl_geom::Vector3D*,
//     Scaleform::GFx::AS3::Instances::fl_geom::Vector3D*,
//     Scaleform::GFx::AS3::Instances::fl_geom::Vector3D*>::Func
void Scaleform_GFx_AS3_ThunkFunc3_Func_AS3_Obj_Geom_All_6(const void* formal, VM* vm, const Value* obj, Value* result, unsigned int argc,
                   const Value* argv)
{
    void* instance = obj->value.VS.VStr;
    void* extra = 0;

    UnboxArgV2 args;
    {
        DefArgs3 defaults = { 0, 0, 0 };
        Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Geom_All_3(&args, vm, result, argc, argv, &defaults);
    }

    if (!vm->HandleException && argc > 2)
    {
        Value value;
        Value* coerced = &value;
        coerced->Flags = 0;
        coerced->Bonus = 0;
        Scaleform_GFx_AS3_Impl_CoerceInternal(vm, Scaleform_GFx_AS3_fl_geom_Vector3DTI, coerced, argv + 2);
        extra = coerced->value.VS.VStr;
        int flags = coerced->Flags;
        if ((flags & 0x1f) > 9)
        {
            if ((unsigned char)(coerced->Flags >> 9) & 1)
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(coerced);
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(coerced);
        }
    }

    if (!vm->HandleException)
        Scaleform_GFx_AS3_ThunkFunc3_Method_23((char*)instance + Scaleform_GFx_AS3_ThunkFunc3_Method_part_4, args.Result, args.Arg0, args.Arg1, extra);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc3_Func_AS3_Obj_Geom_All_10

// @f4 0x1423c3230
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_48 {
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

extern NumberSetterMethod Scaleform_GFx_AS3_ThunkFunc0_Method_634;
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
    (object->*Scaleform_GFx_AS3_ThunkFunc0_Method_634)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_48

// @f4 0x1423c32a0
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_49 {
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

extern LookupFn Scaleform_GFx_AS3_ThunkFunc0_Method_659;
extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_part_176;

void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(void* target, RefObject* obj);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
    }
}

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_35(void* unused, Context* ctx, Holder* holder, void* target)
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
    Scaleform_GFx_AS3_ThunkFunc0_Method_659(holder->unk10 + Scaleform_GFx_AS3_ThunkFunc0_Method_part_176, &l.obj);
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
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Geom_All_49

// @f4 0x1423c3350
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Geom_All_14 {
// Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Geom_All_6: the script-side entry of a native method that takes two numbers: reads the first two arguments as
// numbers (Scaleform_GFx_NumberUtil_NaN's value for each that is missing), stopping once the call has raised an exception, and
// unless it has, calls the method held in Scaleform_GFx_AS3_ThunkFunc2_Method_191 on the target object. Written after the Scaleform GFx source
// (private reference); every type is a private stand-in with names of our own.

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
    uint8_t unknown018[0x8];
};

struct ScriptMachine
{
    uint8_t unknown000[0xa8];
    bool exceptionPending;
};

struct CallInfo;

extern void (ScriptObject::*Scaleform_GFx_AS3_ThunkFunc2_Method_191)(ScriptValue& result, double first, double second);

double Scaleform_GFx_NumberUtil_NaN();

// Reads the first argument as a number, keeping the fallback when there is none.
struct OneNumberArgument
{
    OneNumberArgument(ScriptMachine& machine, ScriptValue& result, uint32_t count, const ScriptValue* arguments,
                      double fallback)
        : machine(machine), result(result), first(fallback)
    {
        if (count > 0)
            arguments[0].Scaleform_GFx_AS3_Value_Convert2Number(first);
    }

    ScriptMachine& machine;
    ScriptValue& result;
    double first;
};

// Adds the second argument, read only while no exception is pending.
struct TwoNumberArguments : OneNumberArgument
{
    TwoNumberArguments(ScriptMachine& machine, ScriptValue& result, uint32_t count, const ScriptValue* arguments,
                       double firstFallback, double secondFallback)
        : OneNumberArgument(machine, result, count, arguments, firstFallback), second(secondFallback)
    {
        if (!machine.exceptionPending && count > 1)
            arguments[1].Scaleform_GFx_AS3_Value_Convert2Number(second);
    }

    double second;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Geom_All_6(const CallInfo& info, ScriptMachine& machine, const ScriptValue& self, ScriptValue& result,
                   uint32_t count, const ScriptValue* arguments)
{
    ScriptObject* object = self.object;
    TwoNumberArguments values(machine, result, count, arguments, Scaleform_GFx_NumberUtil_NaN(), Scaleform_GFx_NumberUtil_NaN());
    if (!machine.exceptionPending)
        (object->*Scaleform_GFx_AS3_ThunkFunc2_Method_191)(values.result, values.first, values.second);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Geom_All_14

// @f4 0x1423c36c0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_geom_ColorTransform_MakeClassTraits {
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
extern const ClassInfo Scaleform_GFx_AS3_fl_geom_ColorTransformCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_geom_ColorTransform_vftable[];
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_geom_ColorTransform_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_geom {
class ColorTransform
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    ColorTransform(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_geom_ColorTransform_vftable;
    }
    static Pickable<ColorTransform> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_geom {
class ColorTransform
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    ColorTransform(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_InstanceTraits_fl_geom_ColorTransform_vftable;
    }
};
}}

namespace Classes { namespace fl_geom {
class ColorTransform;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f0a0a0 (TypeInfo "ColorTransform", package "flash.geom"; its factory slot is this function)
Pickable<ClassTraits::fl_geom::ColorTransform> ClassTraits::fl_geom::ColorTransform::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<ColorTransform> ctr(new (mh) ColorTransform(vm, Scaleform_GFx_AS3_fl_geom_ColorTransformCI));
    Pickable<InstanceTraits::fl_geom::ColorTransform> itr(new (mh) InstanceTraits::fl_geom::ColorTransform(vm, Scaleform_GFx_AS3_fl_geom_ColorTransformCI));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        Scaleform_GFx_AS3_Class_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_geom_ColorTransform_MakeClassTraits

// @f4 0x1423c38e0
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Geom_All {
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void* apThis);

void* Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Geom_All(void* apThis)
{
	Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Geom_All

// @f4 0x1423c3900
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Geom_All_2 {
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void* apThis);

void* Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Geom_All_2(void* apThis)
{
	Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Geom_All_2

// @f4 0x1423c3920
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Geom_All_3 {
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void* apThis);

void* Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Geom_All_3(void* apThis)
{
	Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Geom_All_3

// @f4 0x1423c3940
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Geom_All_4 {
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void* apThis);

void* Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Geom_All_4(void* apThis)
{
	Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Geom_All_4

// @f4 0x1423c3960
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_Scaleform_Pickable_Scaleform_GFx_AS3_Instances_fl_geom_Point {
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void* apThis);

void* Scaleform_GFx_AS3_Value_operator_assign_Scaleform_Pickable_Scaleform_GFx_AS3_Instances_fl_geom_Point(void* apThis)
{
	Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_Scaleform_Pickable_Scaleform_GFx_AS3_Instances_fl_geom_Point

// @f4 0x1423c3980
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Geom_All_5 {
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void* apThis);

void* Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Geom_All_5(void* apThis)
{
	Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Geom_All_5

// @f4 0x1423c39a0
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Geom_All_6 {
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void* apThis);

void* Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Geom_All_6(void* apThis)
{
	Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Geom_All_6

// @f4 0x1423c39c0
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Geom_All_7 {
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void* apThis);

void* Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Geom_All_7(void* apThis)
{
	Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Geom_All_7

// @f4 0x1423c3a20
namespace ns_Scaleform_GFx_AS3_VM_ConstructBuiltinObject_AS3_Obj_Geom_All {
void Scaleform_GFx_AS3_VM_constructBuiltinObject_AS3_All_2(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int, unsigned __int64);

unsigned __int64 Scaleform_GFx_AS3_VM_ConstructBuiltinObject_AS3_Obj_Geom_All(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned int auiArg4, unsigned __int64 auiArg5)
{
	Scaleform_GFx_AS3_VM_constructBuiltinObject_AS3_All_2(auiArg0, auiArg1, auiArg2, auiArg3, (unsigned int)auiArg4, auiArg5);
	return auiArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_ConstructBuiltinObject_AS3_Obj_Geom_All

// @f4 0x1423c3a50
namespace ns_Scaleform_GFx_AS3_VM_ConstructBuiltinObject_AS3_Obj_Geom_All_2 {
void Scaleform_GFx_AS3_VM_constructBuiltinObject_AS3_All_2(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int, unsigned __int64);

unsigned __int64 Scaleform_GFx_AS3_VM_ConstructBuiltinObject_AS3_Obj_Geom_All_2(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned int auiArg4, unsigned __int64 auiArg5)
{
	Scaleform_GFx_AS3_VM_constructBuiltinObject_AS3_All_2(auiArg0, auiArg1, auiArg2, auiArg3, (unsigned int)auiArg4, auiArg5);
	return auiArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_ConstructBuiltinObject_AS3_Obj_Geom_All_2

// @f4 0x1423c3a80
namespace ns_Scaleform_GFx_AS3_VM_ConstructBuiltinObject_AS3_Obj_Geom_All_3 {
void Scaleform_GFx_AS3_VM_constructBuiltinObject_AS3_All_2(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int, unsigned __int64);

unsigned __int64 Scaleform_GFx_AS3_VM_ConstructBuiltinObject_AS3_Obj_Geom_All_3(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned int auiArg4, unsigned __int64 auiArg5)
{
	Scaleform_GFx_AS3_VM_constructBuiltinObject_AS3_All_2(auiArg0, auiArg1, auiArg2, auiArg3, (unsigned int)auiArg4, auiArg5);
	return auiArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_ConstructBuiltinObject_AS3_Obj_Geom_All_3

// @f4 0x1423c3ab0
namespace ns_Scaleform_GFx_AS3_VM_ConstructBuiltinObject_AS3_Obj_Geom_All_4 {
void Scaleform_GFx_AS3_VM_constructBuiltinObject_AS3_All_2(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int, unsigned __int64);

unsigned __int64 Scaleform_GFx_AS3_VM_ConstructBuiltinObject_AS3_Obj_Geom_All_4(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned int auiArg4, unsigned __int64 auiArg5)
{
	Scaleform_GFx_AS3_VM_constructBuiltinObject_AS3_All_2(auiArg0, auiArg1, auiArg2, auiArg3, (unsigned int)auiArg4, auiArg5);
	return auiArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_ConstructBuiltinObject_AS3_Obj_Geom_All_4

// @f4 0x1423c3b40
namespace ns_Scaleform_GFx_AS3_Convert_AS3_Obj_Geom_All {
struct ScriptContext;
struct PropertyName;
struct ScriptValue;

extern const PropertyName Scaleform_GFx_AS3_fl_geom_Matrix3DTI;
void Scaleform_GFx_AS3_Impl_CoerceInternal(ScriptContext* context, const PropertyName* name,
                  ScriptValue* result, const ScriptValue* argument) throw();
void Scaleform_GFx_AS3_Value_ReleaseInternal(ScriptValue* value) throw();
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(ScriptValue* value) throw();

struct ScriptValue
{
    int32_t flags;
    void* reference;
    uint64_t payload;
    uint64_t extendedPayload;

    ScriptValue() : flags(0), reference(0) {}

    ~ScriptValue() throw()
    {
        int32_t type = flags;
        if ((type & 0x1f) > 9)
        {
            if ((static_cast<uint8_t>(static_cast<uint32_t>(type) >> 9) & 1) ? true : false)
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }
};

void Scaleform_GFx_AS3_Convert_AS3_Obj_Geom_All(ScriptContext* context, uint64_t& payload, const ScriptValue* argument)
{
    ScriptValue value;
    Scaleform_GFx_AS3_Impl_CoerceInternal(context, &Scaleform_GFx_AS3_fl_geom_Matrix3DTI, &value, argument);
    payload = value.payload;
}
}   // namespace ns_Scaleform_GFx_AS3_Convert_AS3_Obj_Geom_All

// @f4 0x1423c3ba0
namespace ns_Scaleform_GFx_AS3_Convert_AS3_Obj_Geom_All_2 {
extern const unsigned char Scaleform_GFx_AS3_fl_geom_PerspectiveProjectionTI[];

// src: PDB 1.10.155 - Scaleform::GFx::AS3::Value
struct AS3Value
{
    int Flags;         // 0x0
    int pad_04;        // 0x4
    void* pWeakProxy;  // 0x8
    union
    {
        struct
        {
            void* VStr;  // 0x10
            void* VObj;  // 0x18
        } VS;
        double VNumber;  // 0x10
    } value;
};

extern "C" void Scaleform_GFx_AS3_Impl_CoerceInternal(void* vm, const unsigned char* typeInfo, AS3Value* to,
                              const AS3Value* from);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(AS3Value* value);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(AS3Value* value);

// Scaleform::GFx::AS3::Convert<Scaleform::GFx::AS3::Instances::fl_geom::PerspectiveProjection *,Scaleform::GFx::AS3::Value>
// src: PDB 1.10.155
void Scaleform_GFx_AS3_Convert_AS3_Obj_Geom_All_2(void* vm, void** to, const AS3Value* from)
{
    AS3Value v;
    v.Flags = 0;
    v.pWeakProxy = nullptr;
    Scaleform_GFx_AS3_Impl_CoerceInternal(vm, Scaleform_GFx_AS3_fl_geom_PerspectiveProjectionTI, &v, from);
    int flags = v.Flags;
    *to = v.value.VS.VStr;
    if ((flags & 0x1f) > 9)
    {
        if (((unsigned char)((unsigned int)flags >> 9)) & 1)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(&v);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(&v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Convert_AS3_Obj_Geom_All_2

// @f4 0x1423c3c00
namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_AS3_Obj_Geom_All {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// Reference-counted garbage-collected base, 328th generation.
// src: PDB 1.10.155
class RefCountBaseGC
{
public:
    void* __vftable;
    void* _pRCC;
    const RefCountBaseGC* pNext;
    const RefCountBaseGC* pPrev;
    unsigned int RefCount;
};

// src: PDB 1.10.155
template <class T>
class SPtr
{
public:
    T* pObject;
};

class Value;

namespace Instances {
namespace fl_geom {

// src: PDB 1.10.155
class ColorTransform : public RefCountBaseGC
{
};

} // namespace fl_geom
} // namespace Instances

// Value::AssignUnsafe  // src: PDB 1.10.155
void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(Value* to, RefCountBaseGC* pobject);

// RefCountBaseGC<328>::ReleaseInternal  // src: PDB 1.10.155
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefCountBaseGC* self);

// ConvertUnsafe<Value, SPtr<ColorTransform>>  // src: PDB 1.10.155
void ConvertUnsafe(Value* to, const SPtr<Instances::fl_geom::ColorTransform>* from)
{
    Instances::fl_geom::ColorTransform* pObject = from->pObject;

    if (pObject != nullptr)
        pObject->RefCount = (pObject->RefCount + 1) & 0x8FBFFFFF;

    Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(to, pObject);

    if (pObject != nullptr && ((uintptr_t)pObject & 1) == 0)
    {
        unsigned int refCount = pObject->RefCount;
        if ((refCount & 0x3FFFFF) != 0)
        {
            pObject->RefCount = refCount - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(pObject);
        }
    }
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_AS3_Obj_Geom_All

// @f4 0x1423c3c50
namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_AS3_Obj_Geom_All_2 {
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
}   // namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_AS3_Obj_Geom_All_2

// @f4 0x1423c3ca0
namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_AS3_Obj_Geom_All_3 {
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
}   // namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_AS3_Obj_Geom_All_3

// @f4 0x1423c3cf0
namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_AS3_Obj_Geom_All_4 {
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
}   // namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_AS3_Obj_Geom_All_4

// @f4 0x1423c3e80
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Geom_All {
uint64_t Scaleform_GFx_ASStringManager_CreateConstStringNode(uint64_t, uint64_t, uint32_t, uint32_t);

extern unsigned char string_2481[];

uint64_t Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Geom_All(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0x208);
    const uint64_t callResult1 = Scaleform_GFx_ASStringManager_CreateConstStringNode(value1, reinterpret_cast<uintptr_t>(string_2481), static_cast<uint32_t>(static_cast<uint64_t>(0) + 0xb), 0);
    *reinterpret_cast<uint64_t*>(arg1) = callResult1;
    *reinterpret_cast<uint32_t*>(callResult1 + 0x18) = (*reinterpret_cast<const uint32_t*>(callResult1 + 0x18) + 1);
    return arg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Geom_All

// @f4 0x1423c3f90
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Geom_All_2 {
// Reference-counted modifier produced by the factory; +0x18 is its count.
struct Modifier {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;       // +0x18
};

// Component whose factory at +0x208 creates named modifiers.  src: reasoned name.
struct CameraComponent {
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038, unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078, unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8, unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138, unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8, unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8, unk200;
    void* modifierFactory;  // +0x208
};

// Holder that keeps the produced modifier at +0x00.  src: reasoned name ("eulerAngles" member).
struct EulerAngleModifierHolder {
    Modifier* modifier;     // +0x00
};

// Looks up a named modifier through the component's factory.
extern "C" Modifier* Scaleform_GFx_ASStringManager_CreateConstStringNode(void* factory, const char* name, int nameLength, int flags);

EulerAngleModifierHolder* CreateEulerAngleModifier(EulerAngleModifierHolder* self, CameraComponent* component)
{
    void* factory = component->modifierFactory;
    Modifier* modifier = Scaleform_GFx_ASStringManager_CreateConstStringNode(factory, "eulerAngles", 11, 0);
    self->modifier = modifier;
    ++modifier->refCount;
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Geom_All_2

// @f4 0x1423c4570
namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Geom_All {
// Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Geom_All: a sort entry point: passes the range and the (empty) comparison object on to Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less {
};

void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void* a_first, void* a_last, Less a_pred);

void Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Geom_All(void* a_first, void* a_last, Less a_pred)
{
    Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(a_first, a_last, a_pred);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Geom_All

// @f4 0x1423c4580
namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Geom_All_2 {
// Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Geom_All_2: a sort entry point: passes the range and the (empty) comparison object on to Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less {
};

void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void* a_first, void* a_last, Less a_pred);

void Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Geom_All_2(void* a_first, void* a_last, Less a_pred)
{
    Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(a_first, a_last, a_pred);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Geom_All_2

// @f4 0x1423c4590
namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_geom_Matrix {
// Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_geom_Matrix: a sort entry point: passes the range and the (empty) comparison object on to Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less {
};

void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void* a_first, void* a_last, Less a_pred);

void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_geom_Matrix(void* a_first, void* a_last, Less a_pred)
{
    Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(a_first, a_last, a_pred);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_geom_Matrix

// @f4 0x1423c45a0
namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Geom_All_3 {
// Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Geom_All_3: a sort entry point: passes the range and the (empty) comparison object on to Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less {
};

void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void* a_first, void* a_last, Less a_pred);

void Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Geom_All_3(void* a_first, void* a_last, Less a_pred)
{
    Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(a_first, a_last, a_pred);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Geom_All_3

// @f4 0x1423c45b0
namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_geom_Point {
// Sets a handle's payload pointer and the value that goes with it.
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void* handle, void* value);

// The pointer a payload record carries; the whole record is passed by value.
struct HandlePayload
{
    void* pointer;  // 0x00
};

// Rebinds a handle to the payload record and value it is given.
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_geom_Point(HandlePayload payload, void* value)
{
    Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(payload.pointer, value);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_geom_Point

// @f4 0x1423c45c0
namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Geom_All_4 {
// Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Geom_All_4: a sort entry point: passes the range and the (empty) comparison object on to Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less {
};

void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void* a_first, void* a_last, Less a_pred);

void Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Geom_All_4(void* a_first, void* a_last, Less a_pred)
{
    Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(a_first, a_last, a_pred);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Geom_All_4

// @f4 0x1423c45d0
namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Geom_All_5 {
// Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Geom_All_5: a sort entry point: passes the range and the (empty) comparison object on to Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less {
};

void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void* a_first, void* a_last, Less a_pred);

void Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Geom_All_5(void* a_first, void* a_last, Less a_pred)
{
    Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(a_first, a_last, a_pred);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Geom_All_5

// @f4 0x1423c45e0
namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Geom_All_6 {
// Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Geom_All_6: a sort entry point: passes the range and the (empty) comparison object on to Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less {
};

void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void* a_first, void* a_last, Less a_pred);

void Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Geom_All_6(void* a_first, void* a_last, Less a_pred)
{
    Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(a_first, a_last, a_pred);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Geom_All_6

// @f4 0x1423c45f0
namespace ns_Scaleform_GFx_AS3_ReadArg_Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D {

struct Result {
    uint32_t flags;    // +0x00
    uint32_t pad_04;
    void* field_08;    // +0x08
    void* field_10;    // +0x10
}; // sizeof 0x18

extern void Scaleform_GFx_AS3_Impl_CoerceInternal(void* a, void* descriptor, Result* out, uint64_t key);
extern void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Result* r);
extern void Scaleform_GFx_AS3_Value_ReleaseInternal(Result* r);
extern char Scaleform_GFx_AS3_fl_geom_Matrix3DTI;

void Scaleform_GFx_AS3_ReadArg_Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D(void* a, uint32_t b, void** c, uint32_t d, uint64_t e)
{
    if (d <= b)
        return;

    Result result;
    result.flags = 0;
    result.field_08 = 0;
    Scaleform_GFx_AS3_Impl_CoerceInternal(a, &Scaleform_GFx_AS3_fl_geom_Matrix3DTI, &result, e + ((uint64_t)b << 5));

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
}   // namespace ns_Scaleform_GFx_AS3_ReadArg_Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D

// @f4 0x1423c4660
namespace ns_Scaleform_GFx_AS3_ReadArg_AS3_Obj_Geom_All {
// A 32-byte script value: flags (the kind in the low five bits), a spare word, and the value itself.
struct Value {
    // The kinds of value; kinds above KIND_LAST_PLAIN hold a reference.
    enum Kind { KIND_LAST_PLAIN = 9 };

    Value() throw() : flags(0), bonus(0) {}
    ~Value() throw()
    {
        if (GetKind() > KIND_LAST_PLAIN) {
            if (IsWeakRef()) {
                Scaleform_GFx_AS3_Value_ReleaseWeakRef();
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal();
            }
        }
    }

    Kind GetKind() const throw() { return static_cast<Kind>(flags & 0x1F); }
    // Whether the reference held is a weak one.
    bool IsWeakRef() const throw() { return (flags >> 9) & 1; }

    void Scaleform_GFx_AS3_Value_ReleaseWeakRef() throw();
    void Scaleform_GFx_AS3_Value_ReleaseInternal() throw();

    uint32_t flags;
    void* bonus;
    void* object;
    void* extra;
};

struct TypeTraits;
extern TypeTraits Scaleform_GFx_AS3_fl_geom_PerspectiveProjectionTI;

struct ScriptObject {
    void Scaleform_GFx_AS3_Impl_CoerceInternal(TypeTraits* traits, Value* result, const Value* source) throw();
    void Scaleform_GFx_AS3_ReadArg_AS3_Obj_Geom_All(uint32_t index, void** object, uint32_t argCount, const Value* args);
};

// Reads the argument at `index`, when the call has that many, as an object of the fixed type and stores it in
// `object`.
void ScriptObject::Scaleform_GFx_AS3_ReadArg_AS3_Obj_Geom_All(uint32_t index, void** object, uint32_t argCount, const Value* args)
{
    if (argCount > index) {
        Value converted;
        Scaleform_GFx_AS3_Impl_CoerceInternal(&Scaleform_GFx_AS3_fl_geom_PerspectiveProjectionTI, &converted, &args[index]);
        *object = converted.object;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ReadArg_AS3_Obj_Geom_All

// @f4 0x1423c46d0
namespace ns_Scaleform_GFx_AS3_Impl_Coerce_ctor_AS3_Obj_Geom_All {
namespace Scaleform { namespace GFx { namespace AS3 {

class Value;
void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* value) throw();  // ReleaseInternal
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Value* value) throw();  // ReleaseWeakRef

// src: Scaleform SDK (AS3::Value: flags with the kind in the low 5 bits, bonus, value)
class Value
{
public:
    Value() : flags(0), bonus(0) {}
    ~Value() throw()
    {
        if ((int)kind > 9)
        {
            if (IsWeakRef())
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }

    union
    {
        uint32_t flags;  // 00
        struct
        {
            uint32_t kind : 5;
            uint32_t unknown : 4;
            uint32_t weakRef : 1;
        };
    };
    bool IsWeakRef() const { return weakRef != 0; }

    void* bonus;     // 08
    void* value;     // 10
};

class Object;
extern const char Scaleform_GFx_AS3_fl_geom_Matrix3DTI[];

void Scaleform_GFx_AS3_Impl_CoerceInternal(Object* object, const char* name, Value& result) throw();

struct ObjectSlot
{
    ObjectSlot& Scaleform_GFx_AS3_Impl_Coerce_ctor_AS3_Obj_Geom_All(Object* object, void** result);
};

ObjectSlot& ObjectSlot::Scaleform_GFx_AS3_Impl_Coerce_ctor_AS3_Obj_Geom_All(Object* object, void** result)
{
    Value value;
    Scaleform_GFx_AS3_Impl_CoerceInternal(object, Scaleform_GFx_AS3_fl_geom_Matrix3DTI, value);
    *result = value.value;
    return *this;
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_Coerce_ctor_AS3_Obj_Geom_All

// @f4 0x1423c4750
namespace ns_Scaleform_GFx_AS3_Impl_Coerce_ctor_AS3_Obj_Geom_All_2 {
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

extern const char Scaleform_GFx_AS3_fl_geom_PerspectiveProjectionTI[];
void Scaleform_GFx_AS3_Impl_CoerceInternal(void* source, const char* name, Variant* out) throw();

void* Scaleform_GFx_AS3_Impl_Coerce_ctor_AS3_Obj_Geom_All_2(void* self, void* source, unsigned __int64* out)
{
    Variant value;
    Scaleform_GFx_AS3_Impl_CoerceInternal(source, Scaleform_GFx_AS3_fl_geom_PerspectiveProjectionTI, &value);
    *out = value.aux;
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_Coerce_ctor_AS3_Obj_Geom_All_2

// @f4 0x1423c47d0
namespace ns_Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_AS3_Obj_Geom_All {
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
    HandleSink* Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_AS3_Obj_Geom_All(void* target, TaggedHandle handle);
};

HandleSink* HandleSink::Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_AS3_Obj_Geom_All(void* target, TaggedHandle handle)
{
    Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(target, handle.entry);
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_AS3_Obj_Geom_All

// @f4 0x1423c4840
namespace ns_Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_AS3_Obj_Geom_All_2 {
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
    HandleSink* Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_AS3_Obj_Geom_All_2(void* target, TaggedHandle handle);
};

HandleSink* HandleSink::Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_AS3_Obj_Geom_All_2(void* target, TaggedHandle handle)
{
    Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(target, handle.entry);
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_AS3_Obj_Geom_All_2

// @f4 0x1423c48b0
namespace ns_Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_AS3_Obj_Geom_All_3 {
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
    HandleSink* Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_AS3_Obj_Geom_All_3(void* target, TaggedHandle handle);
};

HandleSink* HandleSink::Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_AS3_Obj_Geom_All_3(void* target, TaggedHandle handle)
{
    Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(target, handle.entry);
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_AS3_Obj_Geom_All_3

// @f4 0x1423c4920
namespace ns_Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_AS3_Obj_Geom_All_4 {
struct GcObject {
    void* dispatch;
    uintptr_t collectorAndFlags;
    GcObject* next;
    GcObject* previous;
    uint32_t referenceState;
};

extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(GcObject* object);

struct GcPointer {
    uintptr_t taggedObject;

    void Release() {
        if (taggedObject) {
            if (taggedObject & 1) {
                --taggedObject;
            } else {
                GcObject* object = reinterpret_cast<GcObject*>(taggedObject);
                if (object->referenceState & 0x3fffff) {
                    --object->referenceState;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(object);
                }
            }
        }
    }
};

struct ScriptValue;
struct ScriptBinding;

extern void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(ScriptValue* value, GcPointer object);

ScriptBinding* Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_AS3_Obj_Geom_All_4(ScriptBinding* binding, ScriptValue* value, GcPointer* object) {
    Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(value, *object);
    object->Release();
    return binding;
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_AS3_Obj_Geom_All_4

// @f4 0x1423c4c70
namespace ns_Scaleform_Render_Matrix4x4_double_ctor_AS3_Obj_Geom_All {
void Scaleform_Render_Matrix4x4_double_MultiplyMatrix_NonOpt(void* apThis);

void* Scaleform_Render_Matrix4x4_double_ctor_AS3_Obj_Geom_All(void* apThis)
{
	Scaleform_Render_Matrix4x4_double_MultiplyMatrix_NonOpt(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_Matrix4x4_double_ctor_AS3_Obj_Geom_All

// @f4 0x1423c4de0
namespace ns_Scaleform_Render_Matrix4x4_double_ctor_void {
uint64_t memset_2(uint64_t, uint32_t, uint32_t);

uint64_t Scaleform_Render_Matrix4x4_double_ctor_void(uint64_t arg1)
{
    memset_2(arg1, 0, 0x80);
    *reinterpret_cast<uint64_t*>(arg1) = 0x3ff0000000000000ULL;
    *reinterpret_cast<uint64_t*>(arg1 + 0x28) = 0x3ff0000000000000ULL;
    *reinterpret_cast<uint64_t*>(arg1 + 0x50) = 0x3ff0000000000000ULL;
    *reinterpret_cast<uint64_t*>(arg1 + 0x78) = 0x3ff0000000000000ULL;
    return arg1;
}
}   // namespace ns_Scaleform_Render_Matrix4x4_double_ctor_void

// @f4 0x1423c5070
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Geom_All {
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

extern char Scaleform_GFx_AS3_fl_geom_ColorTransformTI;
void Scaleform_GFx_AS3_Impl_CoerceInternal(uint64_t first, void* table, Result* result, uint64_t extra);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Result* result);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Result* result);

// Fills the record from its arguments; when the flag is set, asks a callee for a result and
// reports it through the second callee when its low flag bits are high.
Record* Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Geom_All(Record* self, uint64_t first, uint64_t second, int flag, uint64_t extra, uint64_t* source) {
    self->first = first;
    self->second = second;
    self->third = *source;
    if (flag != 0) {
        Result result;
        result.flags = 0;
        result.key = 0;
        Scaleform_GFx_AS3_Impl_CoerceInternal(first, &Scaleform_GFx_AS3_fl_geom_ColorTransformTI, &result, extra);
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
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Geom_All

// @f4 0x1423c5100
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Geom_All_2 {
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

extern char Scaleform_GFx_AS3_fl_geom_Matrix3DTI;
void Scaleform_GFx_AS3_Impl_CoerceInternal(uint64_t first, void* table, Result* result, uint64_t extra);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Result* result);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Result* result);

// Fills the record from its arguments; when the flag is set, asks a callee for a result and
// reports it through the second callee when its low flag bits are high.
Record* Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Geom_All_2(Record* self, uint64_t first, uint64_t second, int flag, uint64_t extra, uint64_t* source) {
    self->first = first;
    self->second = second;
    self->third = *source;
    if (flag != 0) {
        Result result;
        result.flags = 0;
        result.key = 0;
        Scaleform_GFx_AS3_Impl_CoerceInternal(first, &Scaleform_GFx_AS3_fl_geom_Matrix3DTI, &result, extra);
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
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Geom_All_2

// @f4 0x1423c5190
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Geom_All_3 {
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

extern char Scaleform_GFx_AS3_fl_geom_MatrixTI;
void Scaleform_GFx_AS3_Impl_CoerceInternal(uint64_t first, void* table, Result* result, uint64_t extra);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Result* result);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Result* result);

// Fills the record from its arguments; when the flag is set, asks a callee for a result and
// reports it through the second callee when its low flag bits are high.
Record* Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Geom_All_3(Record* self, uint64_t first, uint64_t second, int flag, uint64_t extra, uint64_t* source) {
    self->first = first;
    self->second = second;
    self->third = *source;
    if (flag != 0) {
        Result result;
        result.flags = 0;
        result.key = 0;
        Scaleform_GFx_AS3_Impl_CoerceInternal(first, &Scaleform_GFx_AS3_fl_geom_MatrixTI, &result, extra);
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
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Geom_All_3

// @f4 0x1423c5220
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Geom_All_4 {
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

extern char Scaleform_GFx_AS3_fl_geom_PerspectiveProjectionTI;
void Scaleform_GFx_AS3_Impl_CoerceInternal(uint64_t first, void* table, Result* result, uint64_t extra);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Result* result);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Result* result);

// Fills the record from its arguments; when the flag is set, asks a callee for a result and
// reports it through the second callee when its low flag bits are high.
Record* Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Geom_All_4(Record* self, uint64_t first, uint64_t second, int flag, uint64_t extra, uint64_t* source) {
    self->first = first;
    self->second = second;
    self->third = *source;
    if (flag != 0) {
        Result result;
        result.flags = 0;
        result.key = 0;
        Scaleform_GFx_AS3_Impl_CoerceInternal(first, &Scaleform_GFx_AS3_fl_geom_PerspectiveProjectionTI, &result, extra);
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
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Geom_All_4

// @f4 0x1423c52b0
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Geom_All_5 {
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

extern char Scaleform_GFx_AS3_fl_geom_PointTI;
void Scaleform_GFx_AS3_Impl_CoerceInternal(uint64_t first, void* table, Result* result, uint64_t extra);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Result* result);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Result* result);

// Fills the record from its arguments; when the flag is set, asks a callee for a result and
// reports it through the second callee when its low flag bits are high.
Record* Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Geom_All_5(Record* self, uint64_t first, uint64_t second, int flag, uint64_t extra, uint64_t* source) {
    self->first = first;
    self->second = second;
    self->third = *source;
    if (flag != 0) {
        Result result;
        result.flags = 0;
        result.key = 0;
        Scaleform_GFx_AS3_Impl_CoerceInternal(first, &Scaleform_GFx_AS3_fl_geom_PointTI, &result, extra);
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
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Geom_All_5

// @f4 0x1423c5340
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Geom_All_6 {
extern const unsigned char Scaleform_GFx_AS3_fl_geom_Vector3DTI[];

// src: PDB 1.10.155 - Scaleform::GFx::AS3::Value
struct AS3Value
{
    int Flags;         // 0x0
    int pad_04;        // 0x4
    void* pWeakProxy;  // 0x8
    union
    {
        struct
        {
            void* VStr;  // 0x10
            void* VObj;  // 0x18
        } VS;
        double VNumber;  // 0x10
    } value;
};

// src: PDB 1.10.155 - Scaleform::GFx::AS3::DefArgs1<Vector3D*>
struct DefArgs1_Vector3DPtr
{
    void* _0;  // 0x0
};

// src: PDB 1.10.155 - Scaleform::GFx::AS3::UnboxArgV1<Value const, Vector3D*>
struct UnboxArgV1_Vector3DPtr
{
    void* Vm;     // 0x0
    AS3Value* r;  // 0x8
    void* a0;     // 0x10
};

extern "C" void* Scaleform_GFx_AS3_Impl_CoerceInternal(void* vm, const unsigned char* typeInfo, AS3Value* result, const AS3Value* from);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(AS3Value* value);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(AS3Value* value);

// Scaleform::GFx::AS3::UnboxArgV1<Value const, Vector3D*>::UnboxArgV1  // src: PDB 1.10.155
UnboxArgV1_Vector3DPtr* Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Geom_All_6(UnboxArgV1_Vector3DPtr* this_ptr,
                                       void* vm,
                                       AS3Value* result,
                                       unsigned int argc,
                                       const AS3Value* argv,
                                       const DefArgs1_Vector3DPtr* da)
{
    this_ptr->Vm = vm;
    this_ptr->r = result;
    this_ptr->a0 = da->_0;
    if (argc != 0)
    {
        AS3Value to;
        to.Flags = 0;
        to.pWeakProxy = nullptr;
        Scaleform_GFx_AS3_Impl_CoerceInternal(vm, Scaleform_GFx_AS3_fl_geom_Vector3DTI, &to, argv);
        int flags = to.Flags;
        this_ptr->a0 = to.value.VS.VStr;
        if ((flags & 0x1f) > 9)
        {
            if (((unsigned char)((unsigned int)flags >> 9)) & 1)
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(&to);
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(&to);
        }
    }
    return this_ptr;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Geom_All_6

// @f4 0x1423c53d0
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Geom_All_7 {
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

extern char Scaleform_GFx_AS3_fl_vec_Vector_doubleTI;
void Scaleform_GFx_AS3_Impl_CoerceInternal(uint64_t first, void* table, Result* result, uint64_t extra);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Result* result);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Result* result);

// Fills the record from its arguments; when the flag is set, asks a callee for a result and
// reports it through the second callee when its low flag bits are high.
Record* Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Geom_All_7(Record* self, uint64_t first, uint64_t second, int flag, uint64_t extra, uint64_t* source) {
    self->first = first;
    self->second = second;
    self->third = *source;
    if (flag != 0) {
        Result result;
        result.flags = 0;
        result.key = 0;
        Scaleform_GFx_AS3_Impl_CoerceInternal(first, &Scaleform_GFx_AS3_fl_vec_Vector_doubleTI, &result, extra);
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
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Geom_All_7

// @f4 0x1423c5510
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Geom_All_9 {
class TypeInfo;
class Instance;

extern const TypeInfo Scaleform_GFx_AS3_fl_geom_Vector3DTI;

// Not-a-number default for numeric arguments.
double Scaleform_GFx_NumberUtil_NaN();

// Script value: kind in the low five flag bits, weak-reference bit 9, payload at +0x10.
struct Value {
    union {
        uint32_t flags;
        struct {
            uint32_t kind : 5;
            uint32_t unk05 : 4;
            uint32_t weakRef : 1;
            uint32_t unk0A : 22;
        } bits;
    };
    uint32_t unk04;
    void* bonus;
    Instance* object;
    void* unk18;

    Value() : flags(0), bonus(0) {}
    int GetKind() const { return bits.kind; }
    bool IsWeakRef() const { return bits.weakRef != 0; }
    void Scaleform_GFx_AS3_Value_ReleaseWeakRef();
    void Scaleform_GFx_AS3_Value_ReleaseInternal();
    void Release() {
        if (GetKind() > 9) {
            if (IsWeakRef())
                Scaleform_GFx_AS3_Value_ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal();
        }
    }
};

struct VM {
    void Scaleform_GFx_AS3_Impl_CoerceInternal(const TypeInfo& type, Value& result, const Value& value);
};

// Unpacked arguments of a native method: a number defaulting to NaN and an object argument.
struct UnboxArgs {
    VM& vm;
    Value& result;
    double a0;
    Instance* a1;

    UnboxArgs(VM& machine, Value& returnValue, uint32_t argc, const Value* argv, Instance* const& defaultObject);
};

UnboxArgs::UnboxArgs(VM& machine, Value& returnValue, uint32_t argc, const Value* argv, Instance* const& defaultObject)
    : vm(machine), result(returnValue), a0(Scaleform_GFx_NumberUtil_NaN()), a1(defaultObject) {
    if (argc) {
        Value converted;
        machine.Scaleform_GFx_AS3_Impl_CoerceInternal(Scaleform_GFx_AS3_fl_geom_Vector3DTI, converted, *argv);
        a1 = converted.object;
        converted.Release();
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Geom_All_9

// @f4 0x1423c55c0
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Geom_All_10 {
// Result of a lookup: a flags word (low 5 bits: kind; bit 9: owned flag), then two pointers.
struct LookupResult {
    int flags;
    void* reserved;
    void* found;
};

// Record that keeps the owner and reference, a cleared slot and the resolved value.
struct LookupRecord {
    void* owner;
    void* reference;
    void* cleared;
    void* value;
};

extern char Scaleform_GFx_AS3_fl_display_DisplayObjectTI[];

void Scaleform_GFx_AS3_Impl_CoerceInternal(void* owner, void* key, LookupResult* result, void* extra);
void Scaleform_GFx_AS3_Value_ReleaseInternal(LookupResult* result);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(LookupResult* result);

LookupRecord* Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Geom_All_8(LookupRecord* self, void* owner, void* reference, int resolve, void* extra,
                            void** outValue)
{
    self->owner = owner;
    self->reference = reference;
    self->cleared = NULL;
    self->value = *outValue;
    if (resolve != 0) {
        LookupResult result;
        result.flags = 0;
        result.reserved = NULL;
        Scaleform_GFx_AS3_Impl_CoerceInternal(owner, Scaleform_GFx_AS3_fl_display_DisplayObjectTI, &result, extra);
        self->value = result.found;
        if ((result.flags & 0x1f) > 9) {
            if ((unsigned char)((unsigned)result.flags >> 9) & 1) {
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(&result);
                return self;
            }
            Scaleform_GFx_AS3_Value_ReleaseInternal(&result);
        }
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Geom_All_10

// @f4 0x1423c5650
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Geom_All_11 {
struct Value
{
    uint32_t flags;         // 0x00
    void* pad;              // 0x08
    uint64_t data;          // 0x10

    int8_t GetType() const { return (int8_t)(flags & 0x1f); }
    bool IsHeap() const { return (flags >> 9) & 1; }
};

struct Node
{
    void* a;            // 0x00
    void* b;            // 0x08
    uint64_t c;         // 0x10
    uint64_t d;         // 0x18
};

void Scaleform_GFx_AS3_Impl_CoerceInternal(void* a, const void* table, Value* value, void* e);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Value* v);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* v);
extern const char Scaleform_GFx_AS3_fl_geom_Matrix3DTI[];

Node* Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Geom_All_9(Node* self, void* a, void* b, int enable, void* e, const uint64_t* d)
{
    self->a = a;
    self->b = b;
    self->c = 0;
    self->d = *d;
    if (enable)
    {
        Value value;
        value.flags = 0;
        value.pad = 0;
        Scaleform_GFx_AS3_Impl_CoerceInternal(a, Scaleform_GFx_AS3_fl_geom_Matrix3DTI, &value, e);
        self->d = value.data;
        int32_t t = value.flags & 0x1f;
        bool heap = value.IsHeap();
        if (t > 9)
        {
            if (heap) Scaleform_GFx_AS3_Value_ReleaseWeakRef(&value); else Scaleform_GFx_AS3_Value_ReleaseInternal(&value);
        }
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Geom_All_11

// @f4 0x1423c56e0
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Geom_All_12 {
void Scaleform_GFx_AS3_Value_Convert2Number(void* target, uint32_t* result, uint64_t* value);

struct Node
{
    void* a;            // 0x00
    void* b;            // 0x08
    void* c;            // 0x10
    uint64_t d;         // 0x18
};

Node* Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Geom_All_10(Node* self, void* a, void* b, uint32_t flag, void* target, uint64_t* d)
{
    self->b = b;
    self->a = a;
    self->c = 0;
    self->d = *d;
    if (flag)
    {
        uint32_t result;
        Scaleform_GFx_AS3_Value_Convert2Number(target, &result, &self->d);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Geom_All_12

// @f4 0x1423c57c0
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Geom_All_14 {
struct ASStringNode;

void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* node);

// src: Scaleform GFx SDK (public) string node and AS3 value layout
struct ASStringNode
{
    const char* data;
    char* manager;
    ASStringNode* nextAlloc;
    uint32_t refCount;

    void AddRef() { ++refCount; }
    void Release()
    {
        if (--refCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(this);
    }
};

struct ASString
{
    ASStringNode* node;

    ASString(const ASString& other) : node(other.node) { node->AddRef(); }

    void SetEmpty()
    {
        ASStringNode* empty = reinterpret_cast<ASStringNode*>(node->manager + 0x68);
        empty->AddRef();
        node->Release();
        node = empty;
    }
};

struct CheckResult
{
    bool result;
    CheckResult(bool r) : result(r) {}
};

struct Value
{
    uint32_t flags;
    uint32_t unk04;
    void* unk08;
    void* object;

    CheckResult Convert2String(ASString& result) const;
};

struct StringConverter
{
    void* unk00;
    void* unk08;
    void* unk10;
    ASString str;

    StringConverter(void* a, void* b, int convert, const Value& value, const ASString& init);
};

// src: reasoned name; keeps a string that is optionally converted from a value
StringConverter::StringConverter(void* a, void* b, int convert, const Value& value, const ASString& init)
    : unk00(a), unk08(b), unk10(0), str(init)
{
    if (convert)
    {
        uint32_t kind = value.flags & 0x1f;
        if (((kind >= 12 && kind <= 15) || kind == 10) && value.object == 0)
            str.SetEmpty();
        else
            value.Convert2String(str);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Geom_All_14

// @f4 0x1423c5870
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Geom_All_15 {
struct ScriptValue {
    uint32_t flags;
    void* data;
    void* extra;
};

struct ScriptResult {
    void* owner;
    void* name;
    uint8_t resolved;
    void* handle;
};

extern char Scaleform_GFx_AS3_fl_geom_RectangleTI;
void Scaleform_GFx_AS3_Impl_CoerceInternal(void* owner, char* table, ScriptValue* value, void* argument);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(ScriptValue* value);
void Scaleform_GFx_AS3_Value_ReleaseInternal(ScriptValue* value);

ScriptResult* Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Geom_All_11(ScriptResult* result, void* owner, void* name, int hasValue, void* argument, void** source)
{
    result->owner = owner;
    result->name = name;
    result->resolved = 0;
    result->handle = *source;
    if (hasValue != 0) {
        ScriptValue value;
        value.flags = 0;
        value.data = 0;
        Scaleform_GFx_AS3_Impl_CoerceInternal(owner, &Scaleform_GFx_AS3_fl_geom_RectangleTI, &value, argument);
        result->handle = value.extra;
        int kind = value.flags & 0x1f;
        if (kind > 9) {
            bool heap = (value.flags >> 9 & 1) != 0;
            if (heap)
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(&value);
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(&value);
        }
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Geom_All_15

// @f4 0x1423c5900
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Geom_All_16 {
struct ScriptValue {
    uint32_t flags;
    void* data;
    void* extra;
};

struct ScriptResult {
    void* owner;
    void* name;
    uint8_t resolved;
    void* handle;
};

extern char Scaleform_GFx_AS3_fl_geom_Vector3DTI;
void Scaleform_GFx_AS3_Impl_CoerceInternal(void* owner, char* table, ScriptValue* value, void* argument);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(ScriptValue* value);
void Scaleform_GFx_AS3_Value_ReleaseInternal(ScriptValue* value);

ScriptResult* Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Geom_All_12(ScriptResult* result, void* owner, void* name, int hasValue, void* argument, void** source)
{
    result->owner = owner;
    result->name = name;
    result->resolved = 0;
    result->handle = *source;
    if (hasValue != 0) {
        ScriptValue value;
        value.flags = 0;
        value.data = 0;
        Scaleform_GFx_AS3_Impl_CoerceInternal(owner, &Scaleform_GFx_AS3_fl_geom_Vector3DTI, &value, argument);
        result->handle = value.extra;
        int kind = value.flags & 0x1f;
        if (kind > 9) {
            bool heap = (value.flags >> 9 & 1) != 0;
            if (heap)
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(&value);
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(&value);
        }
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Geom_All_16

// @f4 0x1423c5990
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Geom_All_17 {
struct ScriptValue {
    uint32_t flags;
    void* data;
    void* extra;
};

struct ScriptResult {
    void* owner;
    void* name;
    uint8_t resolved;
    void* handle;
};

extern char Scaleform_GFx_AS3_fl_vec_Vector_objectTI;
void Scaleform_GFx_AS3_Impl_CoerceInternal(void* owner, char* table, ScriptValue* value, void* argument);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(ScriptValue* value);
void Scaleform_GFx_AS3_Value_ReleaseInternal(ScriptValue* value);

ScriptResult* Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Geom_All_13(ScriptResult* result, void* owner, void* name, int hasValue, void* argument, void** source)
{
    result->owner = owner;
    result->name = name;
    result->resolved = 0;
    result->handle = *source;
    if (hasValue != 0) {
        ScriptValue value;
        value.flags = 0;
        value.data = 0;
        Scaleform_GFx_AS3_Impl_CoerceInternal(owner, &Scaleform_GFx_AS3_fl_vec_Vector_objectTI, &value, argument);
        result->handle = value.extra;
        int kind = value.flags & 0x1f;
        if (kind > 9) {
            bool heap = (value.flags >> 9 & 1) != 0;
            if (heap)
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(&value);
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(&value);
        }
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Geom_All_17

// @f4 0x1423c5af0
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Geom_All_2 {
struct Machine
{
    uint8_t executionState[0xa8];
    bool parsing;
};

struct Name;
struct Value
{
    uint32_t flags;
    void* reference;
    uint64_t payload;
    uint64_t extra;
};

struct Arguments
{
    Value first;
    Value second;
};

struct Defaults
{
    uint64_t first;
    uint64_t second;
};

struct Binding
{
    Machine* machine;
    void* receiver;
    uint64_t first;
    uint64_t second;
};

extern const Name Scaleform_GFx_AS3_fl_geom_Matrix3DTI;
void Scaleform_GFx_AS3_Impl_CoerceInternal(Machine* machine, const Name* name, Value* result, const Arguments* args);
bool* Scaleform_GFx_AS3_Value_Convert2Number(const Value* argument, bool* converted, uint64_t* result);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* value);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Value* value);

Binding* Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Geom_All_2(Binding* binding, Machine* machine, void* receiver, uint32_t argumentCount,
                       const Arguments* arguments, const Defaults* defaults)
{
    binding->machine = machine;
    binding->receiver = receiver;
    binding->first = defaults->first;
    if (argumentCount != 0)
    {
        Value value;
        value.flags = 0;
        value.reference = 0;
        Scaleform_GFx_AS3_Impl_CoerceInternal(machine, &Scaleform_GFx_AS3_fl_geom_Matrix3DTI, &value, arguments);
        binding->first = value.payload;
        uint32_t flags = value.flags;
        if (static_cast<int32_t>(flags & 0x1f) > 9)
        {
            if ((flags & 0x200) ? true : false)
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(&value);
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(&value);
        }
    }

    binding->second = defaults->second;
    if (!machine->parsing && argumentCount > 1)
    {
        bool converted;
        Scaleform_GFx_AS3_Value_Convert2Number(&arguments->second, &converted, &binding->second);
    }
    return binding;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Geom_All_2

// @f4 0x1423c6180
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Geom_All_8 {
struct Slot_1423c94a0;

struct Slot_1423c6180 {
    uint8_t unk00[0x20];
};

struct Source {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct Result {
    uint64_t value00;
    uint64_t value08;
    uint64_t value10;
    uint64_t value18;
    uint64_t value20;
};
uint8_t* Scaleform_GFx_AS3_Value_Convert2Number(Slot_1423c94a0*,uint32_t*,uint64_t*);

Result* Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Geom_All_6(Result* result, uint64_t a, uint64_t b, uint32_t count,
                                Slot_1423c6180* slots, uint64_t* source)
{
    uint32_t scratch;
    result->value08 = b;
    result->value00 = a;
    result->value10 = 0;
    result->value18 = source[0];
    if (count != 0)
        Scaleform_GFx_AS3_Value_Convert2Number((Slot_1423c94a0*)(&slots[0]), &scratch, &result->value18);
    result->value20 = source[1];
    if (*(uint8_t*)((uint8_t*)a + 0xa8) == 0 && count > 1)
        Scaleform_GFx_AS3_Value_Convert2Number((Slot_1423c94a0*)(&slots[1]), &scratch, &result->value20);
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Geom_All_8

// @f4 0x1423c6400
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Geom_All_11 {
extern char Scaleform_GFx_AS3_fl_geom_Vector3DTI;

struct Variable
{
    uint32_t flags;             // 0x00 (low 5 bits: type, bit 9: kind)
    uint32_t pad04;
    void* data;                 // 0x08
    void* result;               // 0x10

    int8_t Type() const { return flags & 0x1f; }
    bool IsHeap() const { return (flags >> 9) & 1; }
};

struct Owner
{
    char pad00[0xa8];
    uint8_t flag;               // 0xa8
};

struct Settings
{
    void* value;                // 0x00
    uint8_t option;             // 0x08
};

struct Extra
{
    char pad00[0x20];
    char member[1];             // 0x20
};

void Scaleform_GFx_AS3_Impl_CoerceInternal(Owner* owner, void* name, Variable* out, Extra* extra);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Variable* variable);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Variable* variable);
uint8_t Scaleform_GFx_AS3_Value_Convert2Boolean(void* member);

struct Binding
{
    Owner* owner;     // 0x00
    void* second;               // 0x08
    uint8_t unused10;           // 0x10
    void* value;                // 0x18
    uint8_t option;             // 0x20

    Binding* Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Geom_All_8(Owner* ownerIn, void* secondIn, uint32_t count, Extra* extra, Settings* settings);
};

Binding* Binding::Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Geom_All_8(Owner* ownerIn, void* secondIn, uint32_t count, Extra* extra, Settings* settings)
{
    owner = ownerIn;
    second = secondIn;
    unused10 = 0;
    value = settings->value;
    if (count)
    {
        Variable variable;
        variable.flags = 0;
        variable.data = 0;
        Scaleform_GFx_AS3_Impl_CoerceInternal(ownerIn, &Scaleform_GFx_AS3_fl_geom_Vector3DTI, &variable, extra);
        value = variable.result;
        int32_t type = variable.flags & 0x1f;
        bool heap = variable.IsHeap();
        if (type > 9)
        {
            if (heap)
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(&variable);
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(&variable);
        }
    }
    option = settings->option;
    if (!ownerIn->flag && count > 1)
        option = Scaleform_GFx_AS3_Value_Convert2Boolean(extra->member);
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Geom_All_11

// @f4 0x1423c6600
namespace ns_Scaleform_GFx_AS3_UnboxArgV3_ctor_AS3_Obj_Geom_All {
// src: reasoned name
struct Result {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

// src: reasoned name
struct Context {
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
    uint64_t unka0;
    uint8_t flag;   // 0xa8
};

// src: reasoned name
struct Source {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

// src: reasoned name
struct Frame {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
};

// src: reasoned name
struct Variant {
    int32_t bits;
    uint64_t value;
    uint64_t extra;

    inline void Release();
};

Result* Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Geom_All(Result* self, Context* context, void* arg3, uint32_t count, Frame* frame, Source* source);
void Scaleform_GFx_AS3_Impl_CoerceInternal(Context* context, const void* name, Variant* out, uint64_t* slot);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Variant* variant);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Variant* variant);
extern char Scaleform_GFx_AS3_fl_geom_Vector3DTI;

inline void Variant::Release()
{
    int bitsCopy = bits;
    if ((bitsCopy & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)bitsCopy >> 9) & 1)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(this);
    }
}

Result* Scaleform_GFx_AS3_UnboxArgV3_ctor_AS3_Obj_Geom_All(Result* self, Context* context, void* arg3, uint32_t count, Frame* frame, Source* source)
{
    Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Geom_All(self, context, arg3, count, frame, source);
    self->unk20 = source->unk10;
    if (context->flag == 0 && count > 2) {
        Variant variant;
        variant.bits = 0;
        variant.value = 0;
        Scaleform_GFx_AS3_Impl_CoerceInternal(context, &Scaleform_GFx_AS3_fl_geom_Vector3DTI, &variant, &frame->unk40);
        self->unk20 = variant.extra;
        variant.Release();
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV3_ctor_AS3_Obj_Geom_All

// @f4 0x1423c66d0
namespace ns_Scaleform_GFx_AS3_UnboxArgV3_ctor_AS3_Obj_Geom_All_2 {
struct PropertyName;
struct ScriptContext;
struct CallReceiver;
struct CallArguments;
struct ScriptValue;

extern const PropertyName Scaleform_GFx_AS3_fl_geom_Vector3DTI;
void Scaleform_GFx_AS3_Impl_CoerceInternal(ScriptContext* context, const PropertyName* name,
                   ScriptValue* result, const ScriptValue* argument) throw();
void Scaleform_GFx_AS3_Value_ReleaseInternal(ScriptValue* value) throw();
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(ScriptValue* value) throw();

struct ScriptValue
{
    int32_t flags;
    void* weakReference;
    void* payload;
    void* extendedPayload;

    ScriptValue() : flags(0), weakReference(0) {}

    ~ScriptValue() throw()
    {
        if ((flags & 0x1f) > 9)
        {
            if ((static_cast<uint8_t>(static_cast<uint32_t>(flags) >> 9) & 1) ? true : false)
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }
};

struct ScriptContext
{
    static const size_t PropertyReadDisabledOffset = 0xa8;

    bool PropertyReadDisabled() const
    {
        const char* storage = reinterpret_cast<const char*>(this);
        return *reinterpret_cast<const bool*>(storage + PropertyReadDisabledOffset);
    }
};

struct ScriptCall
{
    ScriptContext* context;
    CallReceiver* receiver;
    void* result;
    const ScriptValue* arguments;
    void* member;

    ScriptCall* Scaleform_GFx_AS3_UnboxArgV3_ctor_AS3_Obj_Geom_All_2(ScriptContext* context, CallReceiver* receiver,
                           uint32_t argumentCount, const ScriptValue* arguments,
                           const ScriptValue* defaultMember);
};

void Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Geom_All_3(ScriptCall* call, ScriptContext* context, CallReceiver* receiver,
                   uint32_t argumentCount, const ScriptValue* arguments,
                   const ScriptValue* defaultMember);

ScriptCall* ScriptCall::Scaleform_GFx_AS3_UnboxArgV3_ctor_AS3_Obj_Geom_All_2(ScriptContext* context, CallReceiver* receiver,
                                    uint32_t argumentCount, const ScriptValue* arguments,
                                    const ScriptValue* defaultMember)
{
    Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Geom_All_3(this, context, receiver, argumentCount, arguments, defaultMember);
    member = defaultMember->payload;
    if (!context->PropertyReadDisabled() && argumentCount > 2)
    {
        ScriptValue property;
        Scaleform_GFx_AS3_Impl_CoerceInternal(context, &Scaleform_GFx_AS3_fl_geom_Vector3DTI, &property, &arguments[2]);
        member = property.payload;
    }
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV3_ctor_AS3_Obj_Geom_All_2

// @f4 0x1423c67a0
namespace ns_Scaleform_GFx_AS3_UnboxArgV3_ctor_AS3_Obj_Geom_All_3 {
extern "C" void* Scaleform_GFx_AS3_Value_Convert2Number(const void* apValue, void* apCheckResult, double* apdValue);

namespace Scaleform
{
namespace GFx
{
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
        double dValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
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
struct DefArgs1
{
    T _0;                                   // +0x00
};

template <class T, class U>
struct DefArgs2 : DefArgs1<T>
{
    U _1;                                   // +0x08
};

template <class T, class U, class V>
struct DefArgs3 : DefArgs2<T, U>
{
    V _2;                                   // +0x10
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<double>(const Value& arValue, double& arOut)
{
    CheckResult check;
    Scaleform_GFx_AS3_Value_Convert2Number(&arValue, &check, &arOut);
}

template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}

    T* pObject;                             // +0x00
};

namespace Instances
{
namespace fl_geom
{
class Matrix3D
{
};
}
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da);

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    Leading m_leading;                      // +0x10
    T1 a0;                                  // +0x18
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);

    T2 a1;                                  // +0x20
};

template <class Leading, class T1, class T2, class T3>
class UnboxArgV3 : public UnboxArgV2<Leading, T1, T2>
{
public:
    UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs3<T1, T2, T3>& da)
        : UnboxArgV2<Leading, T1, T2>(vm, result, argc, argv, da), a2(da._2)
    {
        if (!vm.HandleException && argc > 2)
            UnboxValue<T3>(argv[2], a2);
    }

    T3 a2;                                  // +0x28
};

template class UnboxArgV3<SPtr<Instances::fl_geom::Matrix3D>, Instances::fl_geom::Matrix3D*,
                          Instances::fl_geom::Matrix3D*, double>;
}
}
}

// src: PC_PDB_2019 0x1423c67a0
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV3_ctor_AS3_Obj_Geom_All_3

// @f4 0x1423c6830
namespace ns_Scaleform_GFx_AS3_UnboxArgV3_ctor_AS3_Obj_Geom_All_4 {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM
{
public:
    char pad00[0xa8];
    bool HandleException;       // 0xa8
};

class CheckResult { public: bool b; };

class Value
{
public:
    unsigned long Flags;
    char pad[0x1c];
    CheckResult Convert2Number(double& v) const;
};

namespace Instances { namespace fl_geom { class Point; } }

template <class T>
class SPtr
{
public:
    T* pObject;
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
    char pad[0x28];
};

template <class T0, class T1, class T2, class T3>
class UnboxArgV3 : public UnboxArgV2<T0, T1, T2>
{
public:
    UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs3<T1, T2, T3>& da);
    T3 a2;
};

// src: PC_PDB_2019 0x1423c6830
template <class T0, class T1, class T2, class T3>
UnboxArgV3<T0, T1, T2, T3>::UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs3<T1, T2, T3>& da)
    : UnboxArgV2<T0, T1, T2>(vm, result, argc, argv, da), a2(da._2)
{
    if (!vm.HandleException && argc > 2)
        argv[2].Convert2Number(a2);
}

template class UnboxArgV3<SPtr<Instances::fl_geom::Point>, Instances::fl_geom::Point*, Instances::fl_geom::Point*, double>;

}}}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV3_ctor_AS3_Obj_Geom_All_4

// @f4 0x1423c68c0
namespace ns_Scaleform_GFx_AS3_UnboxArgV3_ctor_AS3_Obj_Geom_All_5 {
// src: PDB 1.10.155
struct Value
{
    char data[0x20];
};

// src: PDB 1.10.155
struct DefArgs3
{
    char pad[0x10];
    bool _2;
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
    char pad[0x28];
    bool a2;
};

extern "C" void Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Geom_All_7(UnboxArgV3* self, VM* vm, Value* result, unsigned int argc, const Value* argv, const DefArgs3* da);
extern "C" bool Scaleform_GFx_AS3_Value_Convert2Boolean(const Value* value);

extern "C" UnboxArgV3* Scaleform_GFx_AS3_UnboxArgV3_ctor_AS3_Obj_Geom_All_3(UnboxArgV3* self, VM* vm, Value* result, unsigned int argc, const Value* argv, const DefArgs3* da)
{
    Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Geom_All_7(self, vm, result, argc, argv, da);
    self->a2 = da->_2;
    if (!vm->HandleException && argc > 2)
        self->a2 = Scaleform_GFx_AS3_Value_Convert2Boolean(argv + 2);
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV3_ctor_AS3_Obj_Geom_All_5

// @f4 0x1423c6940
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_geom_ColorTransform_ctor {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(ConstructedObject* object);

extern const char Scaleform_GFx_AS3_ClassTraits_fl_geom_ColorTransform_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* Scaleform_GFx_AS3_ClassTraits_fl_geom_ColorTransform_ctor(ConstructedObject* object)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(object);
    object->vtable = &Scaleform_GFx_AS3_ClassTraits_fl_geom_ColorTransform_vftable;
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_geom_ColorTransform_ctor

// @f4 0x1423c6970
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_geom_ColorTransform_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_geom_ColorTransform_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_InstanceTraits_fl_geom_ColorTransform_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_InstanceTraits_fl_geom_ColorTransform_ctor()
{
    Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_InstanceTraits_fl_geom_ColorTransform_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_geom_ColorTransform_ctor

// @f4 0x1423c69a0
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_ColorTransform_ctor {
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
	unsigned __int64 u70;
	unsigned __int64 u78;
};
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(Object* apThis);
extern void* Scaleform_GFx_AS3_Instances_fl_geom_ColorTransform_vftable[];

Object* Scaleform_GFx_AS3_Instances_fl_geom_ColorTransform_ctor(Object* apThis)
{
	Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(apThis);
	apThis->pVtable = Scaleform_GFx_AS3_Instances_fl_geom_ColorTransform_vftable;
	apThis->u70 = 0x3ff0000000000000;
	apThis->u60 = 0x3ff0000000000000;
	apThis->u50 = 0x3ff0000000000000;
	apThis->u40 = 0x3ff0000000000000;
	apThis->u78 = 0;
	apThis->u68 = 0;
	apThis->u58 = 0;
	apThis->u48 = 0;
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_ColorTransform_ctor

// @f4 0x1423c69f0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_geom_Matrix3D_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_geom_Matrix3D_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_geom_Matrix3D_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_geom_Matrix3D_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_geom_Matrix3D_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_geom_Matrix3D_ctor

// @f4 0x1423c6a20
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_geom_Matrix3D_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_geom_Matrix3D_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_InstanceTraits_fl_geom_Matrix3D_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_InstanceTraits_fl_geom_Matrix3D_ctor()
{
    Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_InstanceTraits_fl_geom_Matrix3D_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_geom_Matrix3D_ctor

// @f4 0x1423c6a50
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_ctor {
// The class's vftable.
extern const void* const Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_vftable[];
// The CRT memset linked into the game.
void memset_2(void* destination, int value, size_t size);

// A 4x4 double matrix (Scaleform Matrix4x4<double>).
struct Matrix {
    double m[4][4];

    void SetIdentity()
    {
        memset_2(m, 0, sizeof(m));
        m[0][0] = 1.0;
        m[1][1] = 1.0;
        m[2][2] = 1.0;
        m[3][3] = 1.0;
    }
};

struct Object {
    const void* const* vftable;  // 00
    char pad08[0x38];
    Matrix matrix;      // 40
    void* extra;                 // C0

    Object* Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(Object* object);

// Constructor: identity matrix, no extra data.
Object* Object::Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_ctor()
{
    Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(this);
    vftable = Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_vftable;
    matrix.SetIdentity();
    extra = NULL;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_ctor

// @f4 0x1423c6ac0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_geom_Matrix_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_geom_Matrix_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_geom_Matrix_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_geom_Matrix_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_geom_Matrix_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_geom_Matrix_ctor

// @f4 0x1423c6af0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_geom_Matrix_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_geom_Matrix_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_InstanceTraits_fl_geom_Matrix_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_InstanceTraits_fl_geom_Matrix_ctor()
{
    Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_InstanceTraits_fl_geom_Matrix_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_geom_Matrix_ctor

// @f4 0x1423c6b20
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix_ctor {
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
extern void* Scaleform_GFx_AS3_Instances_fl_geom_Matrix_vftable[];
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(Object* apThis);

Object* Scaleform_GFx_AS3_Instances_fl_geom_Matrix_ctor(Object* apThis)
{
	Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(apThis);
	apThis->pVtable = Scaleform_GFx_AS3_Instances_fl_geom_Matrix_vftable;
	apThis->u40 = 0;
	apThis->u48 = 0;
	apThis->u50 = 0;
	apThis->u58 = 0;
	apThis->u60 = 0;
	apThis->u68 = 0;
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix_ctor

// @f4 0x1423c6b60
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_geom_PerspectiveProjection_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_geom_PerspectiveProjection_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_geom_PerspectiveProjection_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_geom_PerspectiveProjection_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_geom_PerspectiveProjection_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_geom_PerspectiveProjection_ctor

// @f4 0x1423c6b90
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_geom_PerspectiveProjection_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_geom_PerspectiveProjection_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_InstanceTraits_fl_geom_PerspectiveProjection_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_InstanceTraits_fl_geom_PerspectiveProjection_ctor()
{
    Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_InstanceTraits_fl_geom_PerspectiveProjection_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_geom_PerspectiveProjection_ctor

// @f4 0x1423c6bc0
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_PerspectiveProjection_ctor {
uint64_t Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits();
double tan_2(double);

extern double real_3fdeb7c166fdfe3a;
extern unsigned char Scaleform_GFx_AS3_Instances_fl_geom_PerspectiveProjection_vftable[];
extern double real_406f400000000000;

uint64_t Scaleform_GFx_AS3_Instances_fl_geom_PerspectiveProjection_ctor(uint64_t arg1)
{
    Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits();
    const double value2 = real_3fdeb7c166fdfe3a;
    *reinterpret_cast<uint64_t*>(arg1 + 0x58) = 0;
    *reinterpret_cast<uint32_t*>(arg1 + 0x40) = 0x437a0000;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(Scaleform_GFx_AS3_Instances_fl_geom_PerspectiveProjection_vftable);
    *reinterpret_cast<uint32_t*>(arg1 + 0x44) = 0x437a0000;
    *reinterpret_cast<uint64_t*>(arg1 + 0x50) = 0x404b800000000000ULL;
    const double callResult2 = tan_2(value2);
    const double value9 = real_406f400000000000;
    *reinterpret_cast<double*>(arg1 + 0x48) = (value9 / callResult2);
    return arg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_PerspectiveProjection_ctor

// @f4 0x1423c6c30
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_geom_Point_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_geom_Point_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_geom_Point_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_geom_Point_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_geom_Point_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_geom_Point_ctor

// @f4 0x1423c6c60
namespace ns_Scaleform_GFx_AS3_Classes_fl_geom_Point_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_Classes_fl_geom_Point_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_Classes_fl_geom_Point_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_Class_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_Classes_fl_geom_Point_ctor()
{
    Scaleform_GFx_AS3_Class_ctor(this);
    vftable = Scaleform_GFx_AS3_Classes_fl_geom_Point_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_geom_Point_ctor

// @f4 0x1423c6c90
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_geom_Point_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_geom_Point_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_InstanceTraits_fl_geom_Point_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_InstanceTraits_fl_geom_Point_ctor()
{
    Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_InstanceTraits_fl_geom_Point_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_geom_Point_ctor

// @f4 0x1423c6cc0
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Point_ctor {
struct Object
{
	void** pVtable;
	char pad08[0x38];
	unsigned __int64 u40;
	unsigned __int64 u48;
};
extern void* Scaleform_GFx_AS3_Instances_fl_geom_Point_vftable[];
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(Object* apThis);

Object* Scaleform_GFx_AS3_Instances_fl_geom_Point_ctor(Object* apThis)
{
	Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(apThis);
	apThis->pVtable = Scaleform_GFx_AS3_Instances_fl_geom_Point_vftable;
	apThis->u40 = 0;
	apThis->u48 = 0;
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Point_ctor

// @f4 0x1423c6cf0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_geom_Rectangle_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_geom_Rectangle_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_geom_Rectangle_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_geom_Rectangle_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_geom_Rectangle_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_geom_Rectangle_ctor

// @f4 0x1423c6d20
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_geom_Rectangle_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_geom_Rectangle_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_InstanceTraits_fl_geom_Rectangle_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_InstanceTraits_fl_geom_Rectangle_ctor()
{
    Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_InstanceTraits_fl_geom_Rectangle_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_geom_Rectangle_ctor

// @f4 0x1423c6d50
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_ctor {
struct Object
{
	void** pVtable;
	char pad08[0x38];
	unsigned __int64 u40;
	unsigned __int64 u48;
	unsigned __int64 u50;
	unsigned __int64 u58;
};
extern void* Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_vftable[];
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(Object* apThis);

Object* Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_ctor(Object* apThis)
{
	Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(apThis);
	apThis->pVtable = Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_vftable;
	apThis->u40 = 0;
	apThis->u48 = 0;
	apThis->u50 = 0;
	apThis->u58 = 0;
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_ctor

// @f4 0x1423c6d90
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_geom_Transform_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_geom_Transform_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_geom_Transform_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_geom_Transform_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_geom_Transform_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_geom_Transform_ctor

// @f4 0x1423c6dc0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_geom_Transform_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_geom_Transform_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_InstanceTraits_fl_geom_Transform_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_InstanceTraits_fl_geom_Transform_ctor()
{
    Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_InstanceTraits_fl_geom_Transform_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_geom_Transform_ctor

// @f4 0x1423c6df0
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Transform_ctor {
struct Object
{
	void** pVtable;
	char pad08[0x38];
	unsigned __int64 uiValue;
};
extern void* Scaleform_GFx_AS3_Instances_fl_geom_Transform_vftable[];
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(Object* apThis);

Object* Scaleform_GFx_AS3_Instances_fl_geom_Transform_ctor(Object* apThis)
{
	Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(apThis);
	apThis->pVtable = Scaleform_GFx_AS3_Instances_fl_geom_Transform_vftable;
	apThis->uiValue = 0;
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Transform_ctor

// @f4 0x1423c6e20
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_geom_Vector3D_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_geom_Vector3D_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_ClassTraits_fl_geom_Vector3D_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_ClassTraits_fl_geom_Vector3D_ctor()
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_ClassTraits_fl_geom_Vector3D_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_geom_Vector3D_ctor

// @f4 0x1423c6e50
namespace ns_Scaleform_GFx_AS3_Classes_fl_geom_Vector3D_ctor {
struct Object2
{
    uint8_t pad0[0xc8];
    void* mc8;
};

struct Object3
{
    void* __restrict m0;
    uint8_t pad8[0x38];
    int64_t m40;
    uint64_t m48;
    uint64_t m50;
    uint64_t m58;
};

struct Object4
{
    uint8_t pad0[0x20];
    uint32_t m20;
};

extern "C" void* Scaleform_GFx_AS3_Classes_fl_geom_Vector3D_vftable;
extern "C" void* Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_vftable;

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);
void Scaleform_GFx_AS3_Class_ctor(void*) throw();
void* Scaleform_GFx_AS3_Traits_Alloc(void*);
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(void*, void*);

static inline void release_ref(Object4*& ref, void* __restrict newValue)
{
    Object4* old = ref;
    if (newValue != old)
    {
        if (old)
        {
            if (0 != ((uintptr_t)old & 1))
            {
                ref = (Object4*)((uint8_t*)old - 1);
            }
            else
            {
                uint32_t count;
                count = (&old->m20)[0];
                if (0 != (count & 0x3fffff))
                {
                    (&old->m20)[0] = count - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(old);
                }
            }
        }
        ref = (Object4*)newValue;
    }
}

void* Scaleform_GFx_AS3_Classes_fl_geom_Vector3D_ctor(void* __restrict apArg1)
{
    Scaleform_GFx_AS3_Class_ctor(apArg1);
    auto t2 = (void**)apArg1;
    (t2)[0] = (void*)&Scaleform_GFx_AS3_Classes_fl_geom_Vector3D_vftable;
    ((void**)apArg1)[10] = 0;
    ((void**)apArg1)[11] = 0;
    auto t1 = (void**)apArg1;
    (t1)[12] = 0;
    Object3* traits = (Object3*)((Object2*)((void**)apArg1)[5])->mc8;

    void* __restrict inst = Scaleform_GFx_AS3_Traits_Alloc(traits);
    void* value;
    if (nullptr != inst)
    {
        Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(inst, traits);
        ((void**)inst)[0] = (void*)&Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_vftable;
        ((Object3*)inst)->m40 = 0;
        ((Object3*)inst)->m48 = 0;
        ((Object3*)inst)->m50 = 0;
        ((Object3*)inst)->m58 = 0;
        value = inst;
    }
    else
    {
        value = 0;
    }
    release_ref(*(Object4**)&((void**)apArg1)[10], value);

    inst = Scaleform_GFx_AS3_Traits_Alloc(traits);
    if (inst)
    {
        Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(inst, traits);
        (((void**)inst))[0] = (void*)&Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_vftable;
        ((Object3*)inst)->m40 = 0;
        ((Object3*)inst)->m48 = 0;
        ((Object3*)inst)->m50 = 0;
        ((Object3*)inst)->m58 = 0;
        value = inst;
    }
    else
    {
        value = 0;
    }
    release_ref(*(Object4**)&((void**)apArg1)[11], value);

    inst = Scaleform_GFx_AS3_Traits_Alloc(traits);
    if (0 != inst) {
        Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(inst, traits);
        ((void**)inst)[0] = (void*)&Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_vftable;
        ((Object3*)inst)->m40 = 0;
        ((((Object3*)inst)))->m48 = 0;
        ((Object3*)inst)->m50 = 0;
        ((Object3*)inst)->m58 = 0;
        value = inst;
    } else {
        value = 0;
    }
    release_ref(*(Object4**)&((void**)apArg1)[12], value);

    ((Object3*)*(void**)&((void**)apArg1)[10])->m40 = 0x3ff0000000000000ui64;
    ((Object3*)*(void**)&((void**)apArg1)[11])->m48 = 0x3ff0000000000000ui64;
    ((Object3*)*(void**)&((void**)apArg1)[12])->m50 = 0x3ff0000000000000ui64;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_geom_Vector3D_ctor

// @f4 0x1423c7020
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_geom_Vector3D_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_geom_Vector3D_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* Scaleform_GFx_AS3_InstanceTraits_fl_geom_Vector3D_ctor();
};
// Base class constructor.
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::Scaleform_GFx_AS3_InstanceTraits_fl_geom_Vector3D_ctor()
{
    Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this);
    vftable = Scaleform_GFx_AS3_InstanceTraits_fl_geom_Vector3D_vftable;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_geom_Vector3D_ctor

// @f4 0x1423c7050
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_ctor {
struct ListenerBase
{
    const void* dispatch;
    uint8_t listenerState[0x38];
};

struct Listener : ListenerBase
{
    void* source;
    void* target;
    void* callback;
    void* context;
};

extern const void* Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_vftable[];
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(ListenerBase* listener);

Listener* Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_ctor(Listener* listener)
{
    Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(listener);
    listener->dispatch = Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_vftable;
    listener->source = 0;
    listener->target = 0;
    listener->callback = 0;
    listener->context = 0;
    return listener;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_ctor

// @f4 0x1423c7160
namespace ns_Scaleform_GFx_AS3_UnboxArgV0_dtor_AS3_Obj_Geom_All {
// Tagged reference: bit 0 set marks a non-refcounted reference; clear marks a heap
// object whose packed reference count lives at offset 0x20.
struct RefCounted {
    char reserved[0x20];
    uint32_t refCount;
};

struct FlagObj {
    char reserved[0xa8];
    uint8_t flag;
};

struct Manager {};

struct Owner {
    FlagObj* obj;         // +0x00
    Manager* manager;     // +0x08
    uintptr_t reference;  // +0x10
};

void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(Manager* mgr, uintptr_t ref);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uintptr_t ref);

void Scaleform_GFx_AS3_UnboxArgV0_dtor_AS3_Obj_Geom_All(Owner* self) {  // flagged: Q9
    if (self->obj->flag == 0) {
        Manager* mgr = self->manager;
        uintptr_t ref = self->reference;
        if (ref) {
            RefCounted* p = (RefCounted*)ref;
            p->refCount = (p->refCount + 1) & 0x8fbfffffu;
        }
        Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(mgr, ref);
        if (ref) {
            if (!(ref & 1)) {
                RefCounted* p = (RefCounted*)ref;
                if (p->refCount & 0x3fffffu) {
                    p->refCount--;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(ref);
                }
            }
        }
    }
    uintptr_t ref = self->reference;
    if (ref) {
        if (ref & 1) {
            self->reference = ref - 1;
            return;
        }
        RefCounted* p = (RefCounted*)ref;
        if (p->refCount & 0x3fffffu) {
            p->refCount--;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(ref);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV0_dtor_AS3_Obj_Geom_All

// @f4 0x1423c7200
namespace ns_Scaleform_GFx_AS3_UnboxArgV0_dtor_AS3_Obj_Geom_All_2 {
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
void Scaleform_GFx_AS3_UnboxArgV0_dtor_AS3_Obj_Geom_All_2(Holder* holder)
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
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV0_dtor_AS3_Obj_Geom_All_2

// @f4 0x1423c72a0
namespace ns_Scaleform_GFx_AS3_UnboxArgV0_dtor_AS3_Obj_Geom_All_3 {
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
void Scaleform_GFx_AS3_UnboxArgV0_dtor_AS3_Obj_Geom_All_3(Holder* holder)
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
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV0_dtor_AS3_Obj_Geom_All_3

// @f4 0x1423c7340
namespace ns_Scaleform_GFx_AS3_UnboxArgV0_dtor_AS3_Obj_Geom_All_4 {
// Scaleform::GFx::AS3::UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::PerspectiveProjection> >::~UnboxArgV0
// src: PDB 1.10.155

// ActionScript value: type flags and a 16-byte payload. // src: PDB 1.10.155
struct Value
{
    unsigned int Flags; // +0x00
    int pad04;          // +0x04
    void* pad08;        // +0x08
    void* pad10;        // +0x10
};

// ActionScript virtual machine: HandleException is set while an ActionScript
// exception is pending and no result may be produced. // src: PDB 1.10.155
struct Vm
{
    char pad00[0xa8];
    bool HandleException; // +0xa8
};

// Garbage-collected ActionScript object: the reference count keeps the count in
// the low 22 bits and the collector state and flags above it. // src: PDB 1.10.155
struct GcObject
{
    void* pVtable;         // +0x00
    void* pCollector;      // +0x08
    void* pNext;           // +0x10
    void* pPrev;           // +0x18
    unsigned int RefCount; // +0x20
};

// Temporary reference the unboxing helper holds for one argument. // src: PDB 1.10.155
struct UnboxArgV0
{
    Vm* Vm;         // +0x00
    Value* Result;  // +0x08
    GcObject* r;    // +0x10
};

// src: PDB 1.10.155
void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(Value* pResult, GcObject* pObject);
// src: PDB 1.10.155
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(GcObject* pObject);

enum
{
    Mask_RefCount = 0x3FFFFF,        // src: PDB 1.10.155
    Mask_AddRef = 0x8FBFFFFF         // src: PDB 1.10.155
};

// Stores the held reference into the result value, then drops the reference the
// helper owns.
void Scaleform_GFx_AS3_UnboxArgV0_dtor_AS3_Obj_Geom_All_4(UnboxArgV0* self)
{
    if (!self->Vm->HandleException)
    {
        Value* pResult = self->Result;
        GcObject* pObject = self->r;
        if (pObject != nullptr)
            pObject->RefCount = (pObject->RefCount + 1) & Mask_AddRef;
        Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(pResult, pObject);
        if (pObject != nullptr && ((uintptr_t)pObject & 1) == 0)
        {
            unsigned int refCount = pObject->RefCount;
            if ((refCount & Mask_RefCount) != 0)
            {
                pObject->RefCount = refCount - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(pObject);
            }
        }
    }

    GcObject* pStored = self->r;
    if (pStored != nullptr)
    {
        if ((uintptr_t)pStored & 1)
        {
            self->r = (GcObject*)((char*)pStored - 1);
        }
        else
        {
            unsigned int refCount = pStored->RefCount;
            if ((refCount & Mask_RefCount) != 0)
            {
                pStored->RefCount = refCount - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(pStored);
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV0_dtor_AS3_Obj_Geom_All_4

// @f4 0x1423c7450
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_AS3_Obj_Geom_All {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// An ActionScript 3 value.  src: modding community (Buffout 4 PDB)
class Value {
public:
    // The value's kind: the low five bits of flags.  src: reasoned (int is kind 2)
    enum { kKindMask = 0x1F, kInt = 2, kUInt = 3, kNumber = 4 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        VU() {}
        VU(double value) : VNumber(value) {}

        double VNumber;
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    void SetKind(uint32_t kind) { flags = (flags & ~kKindMask) | kind; }

    void SetNumber(double v)
    {
        SetKind(kNumber);
        value = VU(v);
    }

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

namespace Instances {
namespace fl_geom {
class Point;
}
}

// The script result of a native method and the native value it is set from when the holder goes away.
// src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    ~UnboxArgV0();

    VM& vm;
    Value& result;
    R r;
};

template <class R>
inline UnboxArgV0<R>::~UnboxArgV0()
{
    if (!vm.IsException()) {
        Value& value = result;
        value.SetNumber(r);
    }
}

// The arguments of a one-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 : UnboxArgV0<R> {
    ~UnboxArgV1();

    A0 a0;
};


// The holder's destructor.  src: modding community (Buffout 4 PDB)
template <>
UnboxArgV1<double, Instances::fl_geom::Point*>::~UnboxArgV1()
{
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_AS3_Obj_Geom_All

// @f4 0x1423c7490
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_AS3_Obj_Geom_All_2 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// An ActionScript 3 value.  src: modding community (Buffout 4 PDB)
class Value {
public:
    // The value's kind: the low five bits of flags.  src: reasoned (int is kind 2)
    enum { kKindMask = 0x1F, kInt = 2, kUInt = 3, kNumber = 4 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        VU() {}
        VU(double value) : VNumber(value) {}

        double VNumber;
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    void SetKind(uint32_t kind) { flags = (flags & ~kKindMask) | kind; }

    void SetNumber(double v)
    {
        SetKind(kNumber);
        value = VU(v);
    }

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

namespace Instances {
namespace fl_geom {
class Vector3D;
}
}

// The script result of a native method and the native value it is set from when the holder goes away.
// src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    ~UnboxArgV0();

    VM& vm;
    Value& result;
    R r;
};

template <class R>
inline UnboxArgV0<R>::~UnboxArgV0()
{
    if (!vm.IsException()) {
        Value& value = result;
        value.SetNumber(r);
    }
}

// The arguments of a one-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 : UnboxArgV0<R> {
    ~UnboxArgV1();

    A0 a0;
};


// The holder's destructor.  src: modding community (Buffout 4 PDB)
template <>
UnboxArgV1<double, Instances::fl_geom::Vector3D*>::~UnboxArgV1()
{
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_AS3_Obj_Geom_All_2

// @f4 0x1423c74d0
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_AS3_Obj_Geom_All_3 {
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
void Scaleform_GFx_AS3_UnboxArgV1_dtor_AS3_Obj_Geom_All(Holder* holder)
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
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_AS3_Obj_Geom_All_3

// @f4 0x1423c7570
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_AS3_Obj_Geom_All_4 {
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
void Scaleform_GFx_AS3_UnboxArgV1_dtor_AS3_Obj_Geom_All_2(Holder* holder)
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
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_AS3_Obj_Geom_All_4

// @f4 0x1423c7610
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_AS3_Obj_Geom_All_5 {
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
void Scaleform_GFx_AS3_UnboxArgV1_dtor_AS3_Obj_Geom_All_3(Holder* holder)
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
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_AS3_Obj_Geom_All_5

// @f4 0x1423c76b0
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_AS3_Obj_Geom_All_6 {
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
void Scaleform_GFx_AS3_UnboxArgV1_dtor_AS3_Obj_Geom_All_4(Holder* holder)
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
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_AS3_Obj_Geom_All_6

// @f4 0x1423c7750
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_AS3_Obj_Geom_All_7 {
struct RefCounted {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint32_t refCountAndFlags;
};

struct SharedCounter {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint32_t count;
};

struct VtableObject {
    uint8_t leadingBytes[0xa8];
    uint8_t flag_a8;
};

struct TargetObject {
    VtableObject* vtableObject;
    uint64_t field_08;
    RefCounted* refObject;
    SharedCounter* counter;
};

void Scaleform_GFx_ASStringNode_ReleaseNode(SharedCounter* counter);
void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(uint64_t arg1, RefCounted* refObject);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefCounted* refObject);

void Scaleform_GFx_AS3_UnboxArgV1_dtor_AS3_Obj_Geom_All_5(TargetObject* target) {
    SharedCounter* counter = target->counter;
    counter->count -= 1;
    if (counter->count == 0) {
        Scaleform_GFx_ASStringNode_ReleaseNode(counter);
    }

    VtableObject* vtableObject = target->vtableObject;
    if (vtableObject->flag_a8 == 0) {
        uint64_t arg1 = target->field_08;
        RefCounted* refObject = target->refObject;
        if (refObject) {
            refObject->refCountAndFlags = (refObject->refCountAndFlags + 1) & 0x8fbfffff;
        }
        Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(arg1, refObject);
        if (refObject) {
            if (!(reinterpret_cast<uintptr_t>(refObject) & 1)) {
                uint32_t count = refObject->refCountAndFlags;
                if (count & 0x3fffff) {
                    refObject->refCountAndFlags = count - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(refObject);
                }
            }
        }
    }

    RefCounted* refObject = target->refObject;
    if (refObject) {
        if (reinterpret_cast<uintptr_t>(refObject) & 1) {
            target->refObject = reinterpret_cast<RefCounted*>(reinterpret_cast<uintptr_t>(refObject) - 1);
        } else {
            uint32_t count = refObject->refCountAndFlags;
            if (count & 0x3fffff) {
                refObject->refCountAndFlags = count - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(refObject);
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_AS3_Obj_Geom_All_7

// @f4 0x1423c7800
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_AS3_Obj_Geom_All_8 {
struct Config
{
    char pad00[0xa8];
    uint8_t locked;         // 0xa8
};

struct Payload
{
    uint8_t value;
    uint64_t extra;
};

struct Dest
{
    uint32_t flags;         // 0x00
    char pad04[0x0c];
    Payload payload;  // 0x10
};

struct Source
{
    Config* config;   // 0x00
    Dest* dest;       // 0x08
    uint8_t value;              // 0x10

    void Scaleform_GFx_AS3_UnboxArgV1_dtor_AS3_Obj_Geom_All_6();
};

void Source::Scaleform_GFx_AS3_UnboxArgV1_dtor_AS3_Obj_Geom_All_6()
{
    if (!config->locked)
    {
        Dest* d = dest;
        uint8_t v = value;
        d->flags = (d->flags & 0xffffffe1) | 1;   // mark set, clear kind bits
        Payload p;
        p.value = v;
        d->payload = p;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_AS3_Obj_Geom_All_8

// @f4 0x1423c7840
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_AS3_Obj_Geom_All_9 {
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

void Scaleform_GFx_AS3_UnboxArgV1_dtor_AS3_Obj_Geom_All_7(SetBoolContext* ctx)
{
    if (!ctx->owner->locked)
    {
        ValueSlot* slot = ctx->slot;
        bool value = ctx->value;
        StoreBool(slot, value);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_AS3_Obj_Geom_All_9

// @f4 0x1423c7880
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_AS3_Obj_Geom_All_10 {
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

void Scaleform_GFx_AS3_UnboxArgV1_dtor_AS3_Obj_Geom_All_8(SetBoolContext* ctx)
{
    if (!ctx->owner->locked)
    {
        ValueSlot* slot = ctx->slot;
        bool value = ctx->value;
        StoreBool(slot, value);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_AS3_Obj_Geom_All_10

// @f4 0x1423c7900
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_dtor_AS3_Obj_Geom_All {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// An ActionScript 3 value.  src: modding community (Buffout 4 PDB)
class Value {
public:
    // The value's kind: the low five bits of flags.  src: reasoned (int is kind 2)
    enum { kKindMask = 0x1F, kInt = 2, kUInt = 3, kNumber = 4 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        VU() {}
        VU(double value) : VNumber(value) {}

        double VNumber;
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    void SetKind(uint32_t kind) { flags = (flags & ~kKindMask) | kind; }

    void SetNumber(double v)
    {
        SetKind(kNumber);
        value = VU(v);
    }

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

namespace Instances {
namespace fl_geom {
class Point;
}
}

// The script result of a native method and the native value it is set from when the holder goes away.
// src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    ~UnboxArgV0();

    VM& vm;
    Value& result;
    R r;
};

template <class R>
inline UnboxArgV0<R>::~UnboxArgV0()
{
    if (!vm.IsException()) {
        Value& value = result;
        value.SetNumber(r);
    }
}

// The arguments of a one-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 : UnboxArgV0<R> {
    ~UnboxArgV1();

    A0 a0;
};

template <class R, class A0>
inline UnboxArgV1<R, A0>::~UnboxArgV1()
{
}

// The arguments of a two-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0, class A1>
struct UnboxArgV2 : UnboxArgV1<R, A0> {
    ~UnboxArgV2();

    A1 a1;
};


// The holder's destructor.  src: modding community (Buffout 4 PDB)
template <>
UnboxArgV2<double, Instances::fl_geom::Point*, Instances::fl_geom::Point*>::~UnboxArgV2()
{
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_dtor_AS3_Obj_Geom_All

// @f4 0x1423c7940
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_dtor_AS3_Obj_Geom_All_2 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// An ActionScript 3 value.  src: modding community (Buffout 4 PDB)
class Value {
public:
    // The value's kind: the low five bits of flags.  src: reasoned (int is kind 2)
    enum { kKindMask = 0x1F, kInt = 2, kUInt = 3, kNumber = 4 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        VU() {}
        VU(double value) : VNumber(value) {}

        double VNumber;
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    void SetKind(uint32_t kind) { flags = (flags & ~kKindMask) | kind; }

    void SetNumber(double v)
    {
        SetKind(kNumber);
        value = VU(v);
    }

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

namespace Instances {
namespace fl_geom {
class Vector3D;
}
}

// The script result of a native method and the native value it is set from when the holder goes away.
// src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    ~UnboxArgV0();

    VM& vm;
    Value& result;
    R r;
};

template <class R>
inline UnboxArgV0<R>::~UnboxArgV0()
{
    if (!vm.IsException()) {
        Value& value = result;
        value.SetNumber(r);
    }
}

// The arguments of a one-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 : UnboxArgV0<R> {
    ~UnboxArgV1();

    A0 a0;
};

template <class R, class A0>
inline UnboxArgV1<R, A0>::~UnboxArgV1()
{
}

// The arguments of a two-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0, class A1>
struct UnboxArgV2 : UnboxArgV1<R, A0> {
    ~UnboxArgV2();

    A1 a1;
};


// The holder's destructor.  src: modding community (Buffout 4 PDB)
template <>
UnboxArgV2<double, Instances::fl_geom::Vector3D*, Instances::fl_geom::Vector3D*>::~UnboxArgV2()
{
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_dtor_AS3_Obj_Geom_All_2

// @f4 0x1423c79b0
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_dtor_AS3_Obj_Geom_All_3 {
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

void Scaleform_GFx_AS3_UnboxArgV2_dtor_AS3_Obj_Geom_All(SetBoolContext* ctx)
{
    if (!ctx->owner->locked)
    {
        ValueSlot* slot = ctx->slot;
        bool value = ctx->value;
        StoreBool(slot, value);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_dtor_AS3_Obj_Geom_All_3

// @f4 0x1423c79f0
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_dtor_AS3_Obj_Geom_All_4 {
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

void Scaleform_GFx_AS3_UnboxArgV2_dtor_AS3_Obj_Geom_All_2(SetBoolContext* ctx)
{
    if (!ctx->owner->locked)
    {
        ValueSlot* slot = ctx->slot;
        bool value = ctx->value;
        StoreBool(slot, value);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_dtor_AS3_Obj_Geom_All_4

// @f4 0x1423c7a30
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_dtor_AS3_Obj_Geom_All_5 {
// Scaleform::GFx::AS3::UnboxArgV2<bool,Scaleform::GFx::AS3::Instances::fl_vec::Vector_object *,Scaleform::GFx::ASString const &>::~UnboxArgV2  // src: PDB 1.10.155

namespace Scaleform {
    namespace GFx {
        struct ASStringNode {
            const char* pData;
            void* pManager;
            ASStringNode* pNext;
            uint32_t refCount;
            uint32_t hashFlags;
            uint32_t size;
        };

        struct ASString {
            ASStringNode* pNode;
        };

        namespace AS3 {
            struct VM {
                char pad00[0xa8];
                bool HandleException;
            };

            struct Value {
                union V1U {
                    bool VBool;
                    uint64_t pad;
                };

                union V2U {
                    void* VObj;
                    uint64_t pad;
                };

                struct VStruct {
                    V1U _1;
                    V2U _2;
                };

                union VU {
                    long double VNumber;
                    VStruct VS;
                };

                uint32_t Flags;
                char pad04[4];
                void* Bonus;
                VU value;
            };

            struct UnboxArgV2 {
                VM* Vm;
                Value* Result;
                bool r;
                char pad11[7];
                void* a0;
                ASString a1;
            };
        }
    }
}

extern void Scaleform_GFx_ASStringNode_ReleaseNode(Scaleform::GFx::ASStringNode* pNode);

void Scaleform_GFx_AS3_UnboxArgV2_dtor_AS3_Obj_Geom_All_3(Scaleform::GFx::AS3::UnboxArgV2* thisPtr)
{
    Scaleform::GFx::ASStringNode* pNode = thisPtr->a1.pNode;
    if (--pNode->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(pNode);

    if (!thisPtr->Vm->HandleException)
    {
        Scaleform::GFx::AS3::Value* result = thisPtr->Result;
        bool r = thisPtr->r;
        result->Flags = (result->Flags & 0xFFFFFFE1) | 1;
        Scaleform::GFx::AS3::Value::VStruct vs;
        vs._1.VBool = r;
        result->value.VS = vs;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_dtor_AS3_Obj_Geom_All_5

// @f4 0x1423c7ad0
namespace ns_Scaleform_GFx_AS3_UnboxArgV3_dtor_AS3_Obj_Geom_All {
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

void Scaleform_GFx_AS3_UnboxArgV3_dtor_AS3_Obj_Geom_All(SetBoolContext* ctx)
{
    if (!ctx->owner->locked)
    {
        ValueSlot* slot = ctx->slot;
        bool value = ctx->value;
        StoreBool(slot, value);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV3_dtor_AS3_Obj_Geom_All

// @f4 0x1423c7b10
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_geom_ColorTransform_dtor {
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
void Scaleform_GFx_AS3_ClassTraits_fl_geom_ColorTransform_dtor(HandleOwner* object) {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_geom_ColorTransform_dtor

// @f4 0x1423c7b90
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_geom_Matrix3D_dtor {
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
void Scaleform_GFx_AS3_ClassTraits_fl_geom_Matrix3D_dtor(HandleOwner* object) {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_geom_Matrix3D_dtor

// @f4 0x1423c7c10
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_geom_Matrix_dtor {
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
void Scaleform_GFx_AS3_ClassTraits_fl_geom_Matrix_dtor(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            return Scaleform_GFx_AS3_Traits_dtor(object);
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(target);
        }
    }
    return Scaleform_GFx_AS3_Traits_dtor(object);
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_geom_Matrix_dtor

// @f4 0x1423c7c90
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_geom_PerspectiveProjection_dtor {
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
void Scaleform_GFx_AS3_ClassTraits_fl_geom_PerspectiveProjection_dtor(HandleOwner* object) {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_geom_PerspectiveProjection_dtor

// @f4 0x1423c7d10
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_geom_Point_dtor {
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
void Scaleform_GFx_AS3_ClassTraits_fl_geom_Point_dtor(HandleOwner* object) {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_geom_Point_dtor

// @f4 0x1423c7da0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_geom_Rectangle_dtor {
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
void Scaleform_GFx_AS3_ClassTraits_fl_geom_Rectangle_dtor(HandleOwner* object) {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_geom_Rectangle_dtor

// @f4 0x1423c7e20
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_geom_Transform_dtor {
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
void Scaleform_GFx_AS3_ClassTraits_fl_geom_Transform_dtor(HandleOwner* object) {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_geom_Transform_dtor

// @f4 0x1423c7ea0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_geom_Vector3D_dtor {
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
void Scaleform_GFx_AS3_ClassTraits_fl_geom_Vector3D_dtor(HandleOwner* object) {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_geom_Vector3D_dtor

// @f4 0x1423c7f00
namespace ns_Scaleform_GFx_AS3_Classes_fl_geom_Vector3D_dtor {
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* self);
extern "C" void Scaleform_GFx_AS3_Class_dtor(void* self);

struct Cls {
    uint8_t unk00[0x50];
    void* unk50;
    void* unk58;
    void* unk60;
};

extern "C" void Scaleform_GFx_AS3_Classes_fl_geom_Vector3D_dtor(Cls* self)
{
    void* p60 = self->unk60;
    if (p60 != nullptr) {
        if ((reinterpret_cast<uintptr_t>(p60) & 1) != 0) {
            self->unk60 = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(p60) - 1);
        } else {
            uint32_t v = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p60) + 0x20);
            if ((v & 0x3fffff) != 0) {
                *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p60) + 0x20) = v - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p60);
            }
        }
    }
    void* p58 = self->unk58;
    if (p58 != nullptr) {
        if ((reinterpret_cast<uintptr_t>(p58) & 1) != 0) {
            self->unk58 = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(p58) - 1);
        } else {
            uint32_t v = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p58) + 0x20);
            if ((v & 0x3fffff) != 0) {
                *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p58) + 0x20) = v - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p58);
            }
        }
    }
    void* p50 = self->unk50;
    if (p50 != nullptr) {
        if ((reinterpret_cast<uintptr_t>(p50) & 1) != 0) {
            self->unk50 = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(p50) - 1);
            Scaleform_GFx_AS3_Class_dtor(self);
            return;
        }
        uint32_t v = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p50) + 0x20);
        if ((v & 0x3fffff) != 0) {
            *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p50) + 0x20) = v - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p50);
        }
    }
    Scaleform_GFx_AS3_Class_dtor(self);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_geom_Vector3D_dtor

// @f4 0x1423c8080
namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_AS3_Obj_Geom_All {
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
CountedHandle* Scaleform_GFx_AS3_SPtr_operator_assign_AS3_Obj_Geom_All(CountedHandle* destination, const CountedHandle* source) {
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
}   // namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_AS3_Obj_Geom_All

// @f4 0x1423c80f0
namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_AS3_Obj_Geom_All_2 {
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
CountedHandle* Scaleform_GFx_AS3_SPtr_operator_assign_AS3_Obj_Geom_All_2(CountedHandle* destination, const CountedHandle* source) {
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
}   // namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_AS3_Obj_Geom_All_2

// @f4 0x1423c8160
namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_AS3_Obj_Geom_All_3 {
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
CountedHandle* Scaleform_GFx_AS3_SPtr_operator_assign_AS3_Obj_Geom_All_3(CountedHandle* destination, const CountedHandle* source) {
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
}   // namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_AS3_Obj_Geom_All_3

// @f4 0x1423c81d0
namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_AS3_Obj_Geom_All_4 {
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
CountedHandle* Scaleform_GFx_AS3_SPtr_operator_assign_AS3_Obj_Geom_All_4(CountedHandle* destination, const CountedHandle* source) {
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
}   // namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_AS3_Obj_Geom_All_4

// @f4 0x1423c8240
namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_AS3_Obj_Geom_All_5 {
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
CountedHandle* Scaleform_GFx_AS3_SPtr_operator_assign_AS3_Obj_Geom_All_5(CountedHandle* destination, const CountedHandle* source) {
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
}   // namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_AS3_Obj_Geom_All_5

// @f4 0x1423c82b0
namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_AS3_Obj_Geom_All_6 {
namespace Scaleform
{
	typedef uintptr_t UPInt;

	template <class T>
	class Pickable
	{
	public:
		T* GetPtr() const { return pV; }

		T* pV;
	};

	namespace GFx
	{
		namespace AS3
		{
			// Garbage-collected object; the low 22 bits of RefCount count references.
			template <int Stat>
			class RefCountBaseGC
			{
			public:
				void Release()
				{
					if ((RefCount & 0x3FFFFF) == 0)
						return;
					--RefCount;
					ReleaseInternal();
				}

			private:
				void ReleaseInternal() const;

			public:
				void* unk00;
				void* unk08;
				void* unk10;
				void* unk18;
				uint32_t RefCount;  // 20
			};

			namespace Instances
			{
				namespace fl_geom
				{
					class Vector3D : public RefCountBaseGC<328>
					{
					};
				}
			}

			// Strong pointer; an odd value is a tagged pointer that holds no reference.
			template <class T>
			class SPtr
			{
			public:
				SPtr& operator=(Pickable<T> v);

				SPtr& Pick(Pickable<T> v)
				{
					if (v.GetPtr() != pObject)
					{
						Release();
						pObject = v.GetPtr();
					}
					return *this;
				}

				void Release()
				{
					if (pObject)
					{
						if (reinterpret_cast<UPInt>(pObject) & 1)
							pObject = reinterpret_cast<T*>(reinterpret_cast<UPInt>(pObject) - 1);
						else
							pObject->Release();
					}
				}

				T* pObject;
			};

			// src: PC_PDB_2019 0x1423c82b0
			template <>
			SPtr<Instances::fl_geom::Vector3D>& SPtr<Instances::fl_geom::Vector3D>::operator=(Pickable<Instances::fl_geom::Vector3D> v)
			{
				return Pick(v);
			}
		}
	}
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_AS3_Obj_Geom_All_6

// @f4 0x1423c8430
namespace ns_Scaleform_Render_operator_mul_AS3_Obj_Geom_All {
void Scaleform_Render_Matrix3x4_float_MultiplyMatrix_Render_Matrix3x4(void* apThis);

void* Scaleform_Render_operator_mul_AS3_Obj_Geom_All(void* apThis)
{
	Scaleform_Render_Matrix3x4_float_MultiplyMatrix_Render_Matrix3x4(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_operator_mul_AS3_Obj_Geom_All

// @f4 0x1423c8490
namespace ns_Scaleform_operator_add_Scaleform_String_Scaleform_GFx_ASString {
uint64_t Scaleform_String_ctor_char_u_int64(uint64_t, uint64_t, uint32_t);
uint64_t Scaleform_String_operator_add_Scaleform_String(uint64_t, uint64_t, uint64_t);
class DispatchInterface_4b {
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

uint64_t Scaleform_operator_add_Scaleform_String_Scaleform_GFx_ASString(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    uint64_t outputValue1;
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg3);
    const uint32_t value191 = *reinterpret_cast<const uint32_t*>(value101 + 0x20);
    const uint64_t value231 = *reinterpret_cast<const uint64_t*>(value101);
    const uint64_t callResult311 = Scaleform_String_ctor_char_u_int64(reinterpret_cast<uintptr_t>(&outputValue1), value231, value191);
    Scaleform_String_operator_add_Scaleform_String(arg2, arg1, callResult311);
    const uint64_t value501 = outputValue1;
    const uint32_t atomicValue591 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>((value501 & 0xfffffffffffffffcULL) + 0x8)->fetch_sub(1) - 1);
    if (!(atomicValue591 != 0)) {
        const uint64_t value651 = Scaleform_Memory_pGlobalHeap;
        const uint64_t value721 = *reinterpret_cast<const uint64_t*>(value651);
        reinterpret_cast<DispatchInterface_4b*>(value651)->Invoke((value501 & 0xfffffffffffffffcULL));
    }
    return arg1;
}
}   // namespace ns_Scaleform_operator_add_Scaleform_String_Scaleform_GFx_ASString

// @f4 0x1423c84f0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_geom_ColorTransform_scalar_deleting_dtor {
// Scaleform_GFx_AS3_ClassTraits_fl_geom_ColorTransform_scalar_deleting_dtor: deleting destructor: drops the tagged value reference (a tagged pointer just
// loses its tag bit's extra count; an object loses one reference and is checked for release),
// runs the base teardown and frees the object through the global heap when asked.

struct TaggedTarget
{
    void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal();

    unsigned char pad00[0x20];
    unsigned int refBits;
};

struct GlobalHeap
{
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Free(void* a_block);
};

extern GlobalHeap* Scaleform_Memory_pGlobalHeap;

struct TaggedHolder
{
    TaggedHolder* Scaleform_GFx_AS3_ClassTraits_fl_geom_ColorTransform_scalar_deleting_dtor(unsigned int a_flags);
    void Scaleform_GFx_AS3_Traits_dtor();

    unsigned char pad00[0xc8];
    unsigned long long tagged;
};

TaggedHolder* TaggedHolder::Scaleform_GFx_AS3_ClassTraits_fl_geom_ColorTransform_scalar_deleting_dtor(unsigned int a_flags)
{
    unsigned long long value = tagged;
    if (value) {
        if (value & 1) {
            tagged = value - 1;
        } else {
            TaggedTarget* target = reinterpret_cast<TaggedTarget*>(value);
            unsigned int bits = target->refBits;
            if (bits & 0x3fffff) {
                target->refBits = bits - 1;
                target->Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal();
            }
        }
    }
    Scaleform_GFx_AS3_Traits_dtor();
    if (a_flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(this);
    }
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_geom_ColorTransform_scalar_deleting_dtor

// @f4 0x1423c8560
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_geom_ColorTransform_scalar_deleting_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_geom_ColorTransform_scalar_deleting_dtor

// @f4 0x1423c85a0
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_ColorTransform_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_Instances_fl_geom_ColorTransform_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_GFx_AS3_Instance_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_ColorTransform_scalar_deleting_dtor

// @f4 0x1423c85e0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_geom_Matrix3D_scalar_deleting_dtor {
struct GcObject
{
    void* dispatch;
    uintptr_t collectorAndFlags;
    GcObject* next;
    GcObject* previous;
    uint32_t referenceState;
};

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(GcObject* object);

struct GcPointer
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
                if (object->referenceState & 0x3fffff)
                {
                    --object->referenceState;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(object);
                }
            }
        }
    }
};

struct ScaleformHeap
{
    enum { kFreeSlot = 12 };
    void** dispatch;

    void Free(void* memory)
    {
        typedef void (*FreeFunction)(ScaleformHeap*, void*);
        reinterpret_cast<FreeFunction>(dispatch[kFreeSlot])(this, memory);
    }
};

extern ScaleformHeap* Scaleform_Memory_pGlobalHeap;

struct ScriptObject
{
    void* dispatch;
    uintptr_t collectorAndFlags;
    GcObject* next;
    GcObject* previous;
    uint32_t referenceState;
    uint32_t objectFlags;
    uint64_t objectData28;
    uint64_t objectData30;
    uint64_t propertyData38;
    uint64_t propertyData40;
    uint64_t propertyData48;
    uint64_t propertyData50;
    uint64_t propertyData58;
    uint64_t propertyData60;
    uint64_t propertyData68;
    uint64_t propertyData70;
    uint64_t propertyData78;
    uint64_t propertyData80;
    GcPointer objectLink;
    GcPointer ownerLink;
    uint64_t memberData98;
    uint64_t memberDataA0;
    void* memberStorage;
    uint64_t memberStorageSize;
    uint64_t objectDataB8;
    uint64_t objectDataC0;
    GcPointer retainedObject;

    ScriptObject* Scaleform_GFx_AS3_ClassTraits_fl_geom_Matrix3D_scalar_deleting_dtor(unsigned deleteFlags);
};

void Scaleform_GFx_AS3_Traits_dtor(ScriptObject* object);

ScriptObject* ScriptObject::Scaleform_GFx_AS3_ClassTraits_fl_geom_Matrix3D_scalar_deleting_dtor(unsigned deleteFlags)
{
    retainedObject.Release();
    Scaleform_GFx_AS3_Traits_dtor(this);
    if (deleteFlags & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_geom_Matrix3D_scalar_deleting_dtor

// @f4 0x1423c8650
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_geom_Matrix3D_scalar_deleting_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_geom_Matrix3D_scalar_deleting_dtor

// @f4 0x1423c8690
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_GFx_AS3_Instance_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_scalar_deleting_dtor

// @f4 0x1423c86d0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_geom_Matrix_scalar_deleting_dtor {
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
Object* Scaleform_GFx_AS3_ClassTraits_fl_geom_Matrix_scalar_deleting_dtor(Object* object, uint32_t flags)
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_geom_Matrix_scalar_deleting_dtor

// @f4 0x1423c8740
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_geom_Matrix_scalar_deleting_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_geom_Matrix_scalar_deleting_dtor

// @f4 0x1423c8780
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_Instances_fl_geom_Matrix_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_GFx_AS3_Instance_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix_scalar_deleting_dtor

// @f4 0x1423c87c0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_geom_PerspectiveProjection_scalar_deleting_dtor {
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
Object* Scaleform_GFx_AS3_ClassTraits_fl_geom_PerspectiveProjection_scalar_deleting_dtor(Object* object, uint32_t flags)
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_geom_PerspectiveProjection_scalar_deleting_dtor

// @f4 0x1423c8830
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_geom_PerspectiveProjection_scalar_deleting_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_geom_PerspectiveProjection_scalar_deleting_dtor

// @f4 0x1423c8870
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_PerspectiveProjection_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_Instances_fl_geom_PerspectiveProjection_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_GFx_AS3_Instance_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_PerspectiveProjection_scalar_deleting_dtor

// @f4 0x1423c88b0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_geom_Point_scalar_deleting_dtor {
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
Object* Scaleform_GFx_AS3_ClassTraits_fl_geom_Point_scalar_deleting_dtor(Object* object, uint32_t flags)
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_geom_Point_scalar_deleting_dtor

// @f4 0x1423c8920
namespace ns_Scaleform_GFx_AS3_Classes_fl_geom_Point_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_Classes_fl_geom_Point_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_GFx_AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_geom_Point_scalar_deleting_dtor

// @f4 0x1423c8960
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_geom_Point_scalar_deleting_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_geom_Point_scalar_deleting_dtor

// @f4 0x1423c89a0
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Point_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_Instances_fl_geom_Point_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_GFx_AS3_Instance_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Point_scalar_deleting_dtor

// @f4 0x1423c89e0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_geom_Rectangle_scalar_deleting_dtor {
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
Object* Scaleform_GFx_AS3_ClassTraits_fl_geom_Rectangle_scalar_deleting_dtor(Object* object, uint32_t flags)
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_geom_Rectangle_scalar_deleting_dtor

// @f4 0x1423c8a50
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_geom_Rectangle_scalar_deleting_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_geom_Rectangle_scalar_deleting_dtor

// @f4 0x1423c8a90
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_GFx_AS3_Instance_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_scalar_deleting_dtor

// @f4 0x1423c8ad0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_geom_Transform_scalar_deleting_dtor {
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
Object* Scaleform_GFx_AS3_ClassTraits_fl_geom_Transform_scalar_deleting_dtor(Object* object, uint32_t flags)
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_geom_Transform_scalar_deleting_dtor

// @f4 0x1423c8b40
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_geom_Transform_scalar_deleting_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_geom_Transform_scalar_deleting_dtor

// @f4 0x1423c8b80
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Transform_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_Instances_fl_geom_Transform_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_GFx_AS3_Instance_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Transform_scalar_deleting_dtor

// @f4 0x1423c8bc0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_geom_Vector3D_scalar_deleting_dtor {
// Reference-counted pool entry: the low 22 bits of refCount hold the count.
struct PoolEntry {
    void* vtable;
    PoolEntry* next;
    void* data;
    uint64_t hash;
    uint32_t refCount;
};

// Heap interface reached through the global memory manager.
struct ScrapHeap {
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
    virtual void Deallocate(void* block);
};

struct Scaleform_GFx_AS3_ClassTraits_fl_geom_Vector3D_scalar_deleting_dtor_Owner {
    uint8_t base[0xc8];
    PoolEntry* entry;
};

extern ScrapHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(PoolEntry* entry);
void Scaleform_GFx_AS3_Traits_dtor(Scaleform_GFx_AS3_ClassTraits_fl_geom_Vector3D_scalar_deleting_dtor_Owner* object);

// Scalar deleting destructor: drops the entry reference, runs the base destructor and frees the object on request.
Scaleform_GFx_AS3_ClassTraits_fl_geom_Vector3D_scalar_deleting_dtor_Owner* Scaleform_GFx_AS3_ClassTraits_fl_geom_Vector3D_scalar_deleting_dtor(Scaleform_GFx_AS3_ClassTraits_fl_geom_Vector3D_scalar_deleting_dtor_Owner* object, uint32_t flags)
{
    PoolEntry* entry = object->entry;
    if (entry) {
        if ((uintptr_t)entry & 1) {
            object->entry = (PoolEntry*)((uintptr_t)entry - 1);
        } else if (entry->refCount & 0x3fffff) {
            --entry->refCount;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(entry);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(object);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Deallocate(object);
    }
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_geom_Vector3D_scalar_deleting_dtor

// @f4 0x1423c8c30
namespace ns_Scaleform_GFx_AS3_Classes_fl_geom_Vector3D_scalar_deleting_dtor {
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
void Scaleform_GFx_AS3_Classes_fl_geom_Vector3D_dtor(void* apThis);

void* Scaleform_GFx_AS3_Classes_fl_geom_Vector3D_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_GFx_AS3_Classes_fl_geom_Vector3D_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_geom_Vector3D_scalar_deleting_dtor

// @f4 0x1423c8c70
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_geom_Vector3D_scalar_deleting_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_geom_Vector3D_scalar_deleting_dtor

// @f4 0x1423c8cb0
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_GFx_AS3_Instance_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_scalar_deleting_dtor

// @f4 0x1423c8cf0
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_ColorTransform_AS3Constructor {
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
    uint64_t value70;
    uint64_t value78;
};

uint8_t* Scaleform_GFx_AS3_Value_Convert2Number(Slot* slot, uint32_t* scratch, uint64_t* value);

void Scaleform_GFx_AS3_Instances_fl_geom_ColorTransform_AS3Constructor(Owner* owner, uint32_t count, Slot* slots)
{
    uint32_t scratch;
    if (count == 0)
        return;
    if (!*Scaleform_GFx_AS3_Value_Convert2Number(&slots[0], &scratch, &owner->value70) || count <= 1)
        return;
    if (!*Scaleform_GFx_AS3_Value_Convert2Number(&slots[1], &scratch, &owner->value60) || count <= 2)
        return;
    if (!*Scaleform_GFx_AS3_Value_Convert2Number(&slots[2], &scratch, &owner->value50) || count <= 3)
        return;
    if (!*Scaleform_GFx_AS3_Value_Convert2Number(&slots[3], &scratch, &owner->value40) || count <= 4)
        return;
    if (!*Scaleform_GFx_AS3_Value_Convert2Number(&slots[4], &scratch, &owner->value78) || count <= 5)
        return;
    if (!*Scaleform_GFx_AS3_Value_Convert2Number(&slots[5], &scratch, &owner->value68) || count <= 6)
        return;
    if (!*Scaleform_GFx_AS3_Value_Convert2Number(&slots[6], &scratch, &owner->value58) || count <= 7)
        return;
    Scaleform_GFx_AS3_Value_Convert2Number(&slots[7], &scratch, &owner->value48);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_ColorTransform_AS3Constructor

// @f4 0x1423c9150
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix_AS3Constructor {
// src: PC_PDB_2019 0x1423c9150
namespace Scaleform { namespace GFx { namespace AS3 {
class CheckResult {
public:
    bool ok;
    CheckResult(bool b) throw() : ok(b) {}
    operator bool() const throw() { return ok; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const throw();
    unsigned long long Flags;
    unsigned long long Bonus;
    unsigned long long v0;
    unsigned long long v1;
};
namespace Instances {
namespace fl {
class Object {
public:
    virtual void vslot0();
    char pad[0x38];
};
}
namespace fl_geom {
class Matrix : public fl::Object {
public:
    double a, b, c, d, tx, ty;
    virtual void AS3Constructor(unsigned int argc, const Value* argv);
};
void Matrix::AS3Constructor(unsigned int argc, const Value* argv)
{
    a = 1.0;
    b = 0.0;
    c = 0.0;
    d = 1.0;
    tx = 0.0;
    ty = 0.0;
    if (argc > 0 && argv[0].Convert2Number(a)
        && argc > 1 && argv[1].Convert2Number(b)
        && argc > 2 && argv[2].Convert2Number(c)
        && argc > 3 && argv[3].Convert2Number(d)
        && argc > 4 && argv[4].Convert2Number(tx)
        && argc > 5)
        argv[5].Convert2Number(ty);
}
}}}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix_AS3Constructor

// @f4 0x1423c9270
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_PerspectiveProjection_AS3Constructor {
namespace Scaleform { namespace GFx {
namespace NumberUtil { bool IsNaN(double number); }
namespace AS3 {
class CheckResult {
    bool Result;
public:
    operator bool() const { return Result; }
};
class Value {
    uint64_t Storage[4];
public:
    CheckResult Convert2Number(double& number) const;
};
namespace Instances { namespace fl_geom {
class PerspectiveProjection {
protected:
    virtual void AS3Constructor(unsigned argc, const Value* argv);
private:
    char ObjectState[0x38];
    float ProjectionCenterX;
    float ProjectionCenterY;
    double FocalLength;
    double FieldOfView;
};

// src: reasoned from the registered constructor and its numeric conversions
void PerspectiveProjection::AS3Constructor(unsigned argc, const Value* argv)
{
    if (argc > 0) {
        double number;
        if (argv[0].Convert2Number(number)) {
            if (number != 0.0)
                FieldOfView = number;
            if (argc > 1 && argv[1].Convert2Number(number)) {
                if (number != 0.0)
                    FocalLength = number;
                double y;
                double x;
                if (argc > 2 && argv[2].Convert2Number(x) && argv[3].Convert2Number(y)) {
                    const double centerX = x;
                    if (!NumberUtil::IsNaN(centerX) && !NumberUtil::IsNaN(y)) {
                        ProjectionCenterX = static_cast<float>(centerX);
                        ProjectionCenterY = static_cast<float>(y);
                    }
                }
            }
        }
    }
}
}}}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_PerspectiveProjection_AS3Constructor

// @f4 0x1423c9390
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Point_AS3Constructor {
struct Slot {
    uint8_t unk00[0x20];
};

struct Owner {
    uint8_t unk00[0x40];
    uint64_t value40;
    uint64_t value48;
};

uint8_t* Scaleform_GFx_AS3_Value_Convert2Number(Slot* slot, uint32_t* scratch, uint64_t* value);

void Scaleform_GFx_AS3_Instances_fl_geom_Point_AS3Constructor(Owner* owner, uint32_t count, Slot* slots)
{
    uint32_t scratch;
    if (count == 0)
        return;
    if (!*Scaleform_GFx_AS3_Value_Convert2Number(&slots[0], &scratch, &owner->value40) || count <= 1)
        return;
    Scaleform_GFx_AS3_Value_Convert2Number(&slots[1], &scratch, &owner->value48);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Point_AS3Constructor

// @f4 0x1423c93f0
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_AS3Constructor {
struct Slot {
    uint8_t unk00[0x20];
};

struct Owner {
    uint8_t unk00[0x40];
    uint64_t value40;
    uint64_t value48;
    uint64_t value50;
    uint64_t value58;
};

uint8_t* Scaleform_GFx_AS3_Value_Convert2Number(Slot* slot, uint32_t* scratch, uint64_t* value);

void Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_AS3Constructor(Owner* owner, uint32_t count, Slot* slots)
{
    uint32_t scratch;
    if (count == 0)
        return;
    if (!*Scaleform_GFx_AS3_Value_Convert2Number(&slots[0], &scratch, &owner->value50) || count <= 1)
        return;
    if (!*Scaleform_GFx_AS3_Value_Convert2Number(&slots[1], &scratch, &owner->value58) || count <= 2)
        return;
    if (!*Scaleform_GFx_AS3_Value_Convert2Number(&slots[2], &scratch, &owner->value48) || count <= 3)
        return;
    Scaleform_GFx_AS3_Value_Convert2Number(&slots[3], &scratch, &owner->value40);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_AS3Constructor

// @f4 0x1423c9490
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Transform_AS3Constructor {
// Does nothing (an empty override or callback).
void Scaleform_GFx_AS3_Instances_fl_geom_Transform_AS3Constructor()
{
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Transform_AS3Constructor

// @f4 0x1423c94a0
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_AS3Constructor {
struct Slot {
    uint8_t unk00[0x20];
};

struct Owner {
    uint8_t unk00[0x40];
    uint64_t value40;
    uint64_t value48;
    uint64_t value50;
    uint64_t value58;
};

uint8_t* Scaleform_GFx_AS3_Value_Convert2Number(Slot* slot, uint32_t* scratch, uint64_t* value);

void Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_AS3Constructor(Owner* owner, uint32_t count, Slot* slots)
{
    uint32_t scratch;
    if (count == 0)
        return;
    if (!*Scaleform_GFx_AS3_Value_Convert2Number(&slots[0], &scratch, &owner->value40) || count <= 1)
        return;
    if (!*Scaleform_GFx_AS3_Value_Convert2Number(&slots[1], &scratch, &owner->value48) || count <= 2)
        return;
    if (!*Scaleform_GFx_AS3_Value_Convert2Number(&slots[2], &scratch, &owner->value50) || count <= 3)
        return;
    Scaleform_GFx_AS3_Value_Convert2Number(&slots[3], &scratch, &owner->value58);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_AS3Constructor

// @f4 0x1423c95d0
namespace ns_Scaleform_Render_Matrix4x4_double_Append {
// 0x80-byte value: sixteen named qwords keep the copy unrolled.
struct Src141 {
    uint64_t a;             // +0x00
    uint64_t b;             // +0x08
    uint64_t c;             // +0x10
    uint64_t d;             // +0x18
    uint64_t e;             // +0x20
    uint64_t f;             // +0x28
    uint64_t g;             // +0x30
    uint64_t h;             // +0x38
    uint64_t i;             // +0x40
    uint64_t j;             // +0x48
    uint64_t k;             // +0x50
    uint64_t l;             // +0x58
    uint64_t m;             // +0x60
    uint64_t n;             // +0x68
    uint64_t o;             // +0x70
    uint64_t p;             // +0x78
};

extern void Scaleform_Render_Matrix4x4_double_MultiplyMatrix_NonOpt(void*, void*, void*);

void Scaleform_Render_Matrix4x4_double_Append(Src141* src, void* p2)
{
    Src141 local;
    local.a = src->a;
    local.b = src->b;
    local.c = src->c;
    local.d = src->d;
    local.e = src->e;
    local.f = src->f;
    local.g = src->g;
    local.h = src->h;
    local.i = src->i;
    local.j = src->j;
    local.k = src->k;
    local.l = src->l;
    local.m = src->m;
    local.n = src->n;
    local.o = src->o;
    local.p = src->p;
    Scaleform_Render_Matrix4x4_double_MultiplyMatrix_NonOpt(src, p2, &local);
}
}   // namespace ns_Scaleform_Render_Matrix4x4_double_Append

// @f4 0x1423c9670
namespace ns_Scaleform_Render_Matrix2x4_double_AppendRotation {
namespace Scaleform
{
namespace Render
{

template<typename T>
class Matrix2x4
{
public:
    Matrix2x4() {}

    Matrix2x4(const Matrix2x4& m)
    {
        M[0][0] = m.M[0][0];
        M[0][1] = m.M[0][1];
        M[0][2] = m.M[0][2];
        M[0][3] = m.M[0][3];
        M[1][0] = m.M[1][0];
        M[1][1] = m.M[1][1];
        M[1][2] = m.M[1][2];
        M[1][3] = m.M[1][3];
    }

    Matrix2x4(T sx, T shx, T tx, T shy, T sy, T ty)
    {
        M[0][0] = sx;
        M[0][1] = shx;
        M[0][2] = 0;
        M[0][3] = tx;
        M[1][0] = shy;
        M[1][1] = sy;
        M[1][2] = 0;
        M[1][3] = ty;
    }

    static Matrix2x4 Scaling(T sx, T sy) { return Matrix2x4(sx, 0, 0, 0, sy, 0); }

    // Multiplies m in before this matrix (this = this * m).
    Matrix2x4& Prepend(const Matrix2x4& m)
    {
        Matrix2x4 t(*this);
        M[0][0] = t.M[0][0] * m.M[0][0] + t.M[0][1] * m.M[1][0];
        M[1][0] = t.M[1][0] * m.M[0][0] + t.M[1][1] * m.M[1][0];
        M[0][1] = t.M[0][0] * m.M[0][1] + t.M[0][1] * m.M[1][1];
        M[1][1] = t.M[1][0] * m.M[0][1] + t.M[1][1] * m.M[1][1];
        M[1][2] = 0;
        M[0][2] = 0;
        M[0][3] = t.M[0][0] * m.M[0][3] + t.M[0][1] * m.M[1][3] + t.M[0][3];
        M[1][3] = t.M[1][0] * m.M[0][3] + t.M[1][1] * m.M[1][3] + t.M[1][3];
        return *this;
    }

    Matrix2x4& PrependScaling(T sx, T sy)
    {
        return Prepend(Scaling(sx, sy));
    }

    void SetIdentity()
    {
        M[0][0] = 1;
        M[0][1] = 0;
        M[0][2] = 0;
        M[0][3] = 0;
        M[1][0] = 0;
        M[1][1] = 1;
        M[1][2] = 0;
        M[1][3] = 0;
    }

    void SetInverse(const Matrix2x4& m);

    void Invert()
    {
        Matrix2x4 m(*this);
        SetInverse(m);
    }

    Matrix2x4 GetInverse() const
    {
        Matrix2x4 m(*this);
        m.Invert();
        return m;
    }

    static Matrix2x4 Rotation(T angle)
    {
        T cosAngle = cos(angle);
        T sinAngle = sin(angle);
        return Matrix2x4(cosAngle, -sinAngle, 0, sinAngle, cosAngle, 0);
    }

    // Applies m after this matrix (this = m * this).
    Matrix2x4& Append(const Matrix2x4& m)
    {
        Matrix2x4 t(*this);
        M[0][0] = m.M[0][0] * t.M[0][0] + m.M[0][1] * t.M[1][0];
        M[1][0] = m.M[1][0] * t.M[0][0] + m.M[1][1] * t.M[1][0];
        M[0][1] = m.M[0][0] * t.M[0][1] + m.M[0][1] * t.M[1][1];
        M[1][1] = m.M[1][0] * t.M[0][1] + m.M[1][1] * t.M[1][1];
        M[0][2] = 0;
        M[1][2] = 0;
        M[0][3] = m.M[0][0] * t.M[0][3] + m.M[0][1] * t.M[1][3] + m.M[0][3];
        M[1][3] = m.M[1][0] * t.M[0][3] + m.M[1][1] * t.M[1][3] + m.M[1][3];
        return *this;
    }

    // Rotates by angle radians after this matrix.
    // src: PC_PDB_2019 0x1423c9670
    Matrix2x4& AppendRotation(T angle)
    {
        return Append(Rotation(angle));
    }

    T M[2][4];
};

template Matrix2x4<double>& Matrix2x4<double>::AppendRotation(double angle);

}
}
}   // namespace ns_Scaleform_Render_Matrix2x4_double_AppendRotation

// @f4 0x1423c9900
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_PerspectiveProjection_CalculateFOV {
// The arc tangent.  src: reasoned name
extern "C" double atan(double aValue);

// The measured object.  src: reasoned name
struct Self
{
    char pad000[0x48];
    double m_d48;  // 0x48
};

// Reports the angle in degrees from the ratio.
// src: reasoned name
double Scaleform_GFx_AS3_Instances_fl_geom_PerspectiveProjection_CalculateFOV(Self* self, float a2)
{
    return atan((double)a2 / (self->m_d48 * 2.0)) * 114.59155902616465;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_PerspectiveProjection_CalculateFOV

// @f4 0x1423c9930
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_PerspectiveProjection_CalculateFocalLength {
double tan_2(double radians);

struct Projection
{
    uint8_t projectionState[0x50];
    double fieldOfViewDegrees;

    double Scaleform_GFx_AS3_Instances_fl_geom_PerspectiveProjection_CalculateFocalLength(float viewportHeight) const;
};

double Projection::Scaleform_GFx_AS3_Instances_fl_geom_PerspectiveProjection_CalculateFocalLength(float viewportHeight) const
{
    const double halfHeight = viewportHeight * 0.5f;
    const double halfAngle = fieldOfViewDegrees * 0.5;
    const double angleRadians = halfAngle * 3.141592653589793 / 180.0;
    return halfHeight / tan_2(angleRadians);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_PerspectiveProjection_CalculateFocalLength

// @f4 0x1423c9a60
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_geom_ColorTransform_GetCxformFromColorTransform {
extern "C" void Scaleform_Render_Cxform_ctor(void* self);
extern "C" void Scaleform_Render_Cxform_Normalize(void* self);

struct Cls {
    float unk00;
    float unk04;
    float unk08;
    float unk0c;
    float unk10;
    float unk14;
    float unk18;
    float unk1c;
};

struct Src {
    uint8_t unk00[0x40];
    double unk40;
    double unk48;
    double unk50;
    double unk58;
    double unk60;
    double unk68;
    double unk70;
    double unk78;
};

extern "C" Cls* Scaleform_GFx_AS3_ClassTraits_fl_geom_ColorTransform_GetCxformFromColorTransform(Cls* self, Src* src)
{
    Scaleform_Render_Cxform_ctor(self);
    if (src != nullptr) {
        self->unk00 = static_cast<float>(src->unk70);
        self->unk04 = static_cast<float>(src->unk60);
        self->unk08 = static_cast<float>(src->unk50);
        self->unk0c = static_cast<float>(src->unk40);
        self->unk10 = static_cast<float>(src->unk78);
        self->unk14 = static_cast<float>(src->unk68);
        self->unk18 = static_cast<float>(src->unk58);
        self->unk1c = static_cast<float>(src->unk48);
        Scaleform_Render_Cxform_Normalize(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_geom_ColorTransform_GetCxformFromColorTransform

// @f4 0x1423c9b00
namespace ns_Scaleform_Render_Matrix4x4_double_GetDeterminant {
namespace Scaleform
{
namespace Render
{

template<typename T>
class Matrix4x4
{
public:
    // Determinant, by expansion along the first row.
    // src: PC_PDB_2019 0x1423c9b00
    T GetDeterminant() const
    {
        return M[0][0] * GetMinor(*this, 1, 2, 3, 1, 2, 3) -
               M[0][1] * GetMinor(*this, 1, 2, 3, 0, 2, 3) +
               M[0][2] * GetMinor(*this, 1, 2, 3, 0, 1, 3) -
               M[0][3] * GetMinor(*this, 1, 2, 3, 0, 1, 2);
    }

    T M[4][4];

private:
    // Determinant of the 3x3 submatrix of m on rows r0..r2 and columns c0..c2.
    T GetMinor(const Matrix4x4& m, size_t r0, size_t r1, size_t r2, size_t c0, size_t c1, size_t c2) const
    {
        return m.M[r0][c0] * (m.M[r1][c1] * m.M[r2][c2] - m.M[r2][c1] * m.M[r1][c2]) -
               m.M[r0][c1] * (m.M[r1][c0] * m.M[r2][c2] - m.M[r2][c0] * m.M[r1][c2]) +
               m.M[r0][c2] * (m.M[r1][c0] * m.M[r2][c1] - m.M[r2][c0] * m.M[r1][c1]);
    }
};

template double Matrix4x4<double>::GetDeterminant() const;

}
}
}   // namespace ns_Scaleform_Render_Matrix4x4_double_GetDeterminant

// @f4 0x1423c9cf0
namespace ns_Scaleform_Render_Matrix4x4_double_GetInverse {
// src: PC_PDB_2019 0x1423c9cf0 (function name)
// src: PDB 1.10.155 (class, member, method, parameter and local names, layouts, template arguments)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (member)
        template <class Element>
        class Matrix4x4Data
        {
        public:
            Element M[4][4];
        };

        // src: PDB 1.10.155 (base, constructors and their parameters, assignment, Set, SetIdentity, Clear,
        // Tx / Ty / Tz, GetInverse)
        template <class Element>
        class Matrix4x4 : public Matrix4x4Data<Element>
        {
        public:
            Matrix4x4() { SetIdentity(); }
            Matrix4x4(const Matrix4x4& mat) { *this = mat; }
            Matrix4x4(Element v1, Element v2, Element v3, Element v4, Element v5, Element v6, Element v7, Element v8,
                      Element v9, Element v10, Element v11, Element v12, Element v13, Element v14, Element v15,
                      Element v16)
            {
                this->M[0][0] = v1;
                this->M[0][1] = v2;
                this->M[0][2] = v3;
                this->M[0][3] = v4;
                this->M[1][0] = v5;
                this->M[1][1] = v6;
                this->M[1][2] = v7;
                this->M[1][3] = v8;
                this->M[2][0] = v9;
                this->M[2][1] = v10;
                this->M[2][2] = v11;
                this->M[2][3] = v12;
                this->M[3][0] = v13;
                this->M[3][1] = v14;
                this->M[3][2] = v15;
                this->M[3][3] = v16;
            }

            const Matrix4x4& operator=(const Matrix4x4& mat)
            {
                Set(mat);
                return *this;
            }

            void Set(const Element* pVals, int count) { memcpy(this->M, pVals, count * sizeof(Element)); }
            void Set(const Matrix4x4& mat) { Set(&mat.M[0][0], 16); }
            void Clear() { memset(this->M, 0, sizeof(this->M)); }

            void SetIdentity()
            {
                Clear();
                this->M[0][0] = 1;
                this->M[1][1] = 1;
                this->M[2][2] = 1;
                this->M[3][3] = 1;
            }

            Element& Tx() { return this->M[0][3]; }
            Element& Ty() { return this->M[1][3]; }
            Element& Tz() { return this->M[2][3]; }
            const Element& Tx() const { return this->M[0][3]; }
            const Element& Ty() const { return this->M[1][3]; }
            const Element& Tz() const { return this->M[2][3]; }

            Matrix4x4 GetInverse() const;
        };

        // The inverse by cofactors: the 2x2 determinants of the lower rows give the first column's cofactors and
        // the determinant; those of other row pairs give the rest. A matrix that cannot be inverted gives the
        // identity with the translation negated.
        template <>
        Matrix4x4<double> Matrix4x4<double>::GetInverse() const
        {
            double a00 = M[0][0], a01 = M[0][1], a02 = M[0][2], a03 = M[0][3];
            double a10 = M[1][0], a11 = M[1][1], a12 = M[1][2], a13 = M[1][3];
            double a20 = M[2][0], a21 = M[2][1], a22 = M[2][2], a23 = M[2][3];
            double a30 = M[3][0], a31 = M[3][1], a32 = M[3][2], a33 = M[3][3];

            double pair0 = a20 * a31 - a21 * a30;
            double pair1 = a20 * a32 - a22 * a30;
            double pair2 = a20 * a33 - a23 * a30;
            double pair3 = a21 * a32 - a22 * a31;
            double pair4 = a21 * a33 - a23 * a31;
            double pair5 = a22 * a33 - a23 * a32;

            double c00 = +(pair5 * a11 - pair4 * a12 + pair3 * a13);
            double c10 = -(pair5 * a10 - pair2 * a12 + pair1 * a13);
            double c20 = +(pair4 * a10 - pair2 * a11 + pair0 * a13);
            double c30 = -(pair3 * a10 - pair1 * a11 + pair0 * a12);

            double determinant = (c00 * a00 + c10 * a01 + c20 * a02 + c30 * a03);
            if (determinant == 0)
            {
                Matrix4x4<double> tmp;
                tmp.Tx() = -Tx();
                tmp.Ty() = -Ty();
                tmp.Tz() = -Tz();
                return tmp;
            }
            double scale = 1 / determinant;

            double r00 = c00 * scale;
            double r10 = c10 * scale;
            double r20 = c20 * scale;
            double r30 = c30 * scale;

            double r01 = -(pair5 * a01 - pair4 * a02 + pair3 * a03) * scale;
            double r11 = +(pair5 * a00 - pair2 * a02 + pair1 * a03) * scale;
            double r21 = -(pair4 * a00 - pair2 * a01 + pair0 * a03) * scale;
            double r31 = +(pair3 * a00 - pair1 * a01 + pair0 * a02) * scale;

            pair0 = a10 * a31 - a11 * a30;
            pair1 = a10 * a32 - a12 * a30;
            pair2 = a10 * a33 - a13 * a30;
            pair3 = a11 * a32 - a12 * a31;
            pair4 = a11 * a33 - a13 * a31;
            pair5 = a12 * a33 - a13 * a32;

            double r02 = +(pair5 * a01 - pair4 * a02 + pair3 * a03) * scale;
            double r12 = -(pair5 * a00 - pair2 * a02 + pair1 * a03) * scale;
            double r22 = +(pair4 * a00 - pair2 * a01 + pair0 * a03) * scale;
            double r32 = -(pair3 * a00 - pair1 * a01 + pair0 * a02) * scale;

            pair0 = a21 * a10 - a20 * a11;
            pair1 = a22 * a10 - a20 * a12;
            pair2 = a23 * a10 - a20 * a13;
            pair3 = a22 * a11 - a21 * a12;
            pair4 = a23 * a11 - a21 * a13;
            pair5 = a23 * a12 - a22 * a13;

            double r03 = -(pair5 * a01 - pair4 * a02 + pair3 * a03) * scale;
            double r13 = +(pair5 * a00 - pair2 * a02 + pair1 * a03) * scale;
            double r23 = -(pair4 * a00 - pair2 * a01 + pair0 * a03) * scale;
            double r33 = +(pair3 * a00 - pair1 * a01 + pair0 * a02) * scale;

            return Matrix4x4<double>(r00, r01, r02, r03, r10, r11, r12, r13, r20, r21, r22, r23, r30, r31, r32, r33);
        }
    }
}
}   // namespace ns_Scaleform_Render_Matrix4x4_double_GetInverse

// @f4 0x1423ca3f0
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_GetMatrix3DF {
// src: PC_PDB_2019 0x1423ca3f0

namespace Scaleform {
namespace Render {

template <class T>
class Matrix4x4Data {
public:
    T M[4][4];
};

template <class T>
class Matrix4x4 : public Matrix4x4Data<T> {
public:
    Matrix4x4() {
        SetIdentity();
    }
    void SetIdentity() {
        memset(this->M, 0, sizeof(this->M));
        this->M[0][0] = 1;
        this->M[1][1] = 1;
        this->M[2][2] = 1;
        this->M[3][3] = 1;
    }
    const T* Data() const { return &this->M[0][0]; }
    T* Data() { return &this->M[0][0]; }
};

} // namespace Render

namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {
class Object {
public:
    char pad[64];
};
}
namespace fl_geom {

class Matrix3D : public fl::Object {
public:
    Scaleform::Render::Matrix4x4<double> mat4;
    void* pDispObj;

    Scaleform::Render::Matrix4x4<float> GetMatrix3DF() const;
};

Scaleform::Render::Matrix4x4<float> Matrix3D::GetMatrix3DF() const {
    Scaleform::Render::Matrix4x4<float> result;
    for (int i = 0; i < 16; ++i) result.Data()[i] = (float)mat4.Data()[i];
    return result;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_GetMatrix3DF

// @f4 0x1423ca4d0
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix_GetMatrix {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned __int64 u38;
};

struct Object
{
	char pad00[0x40];
	unsigned __int64 u40;
	unsigned __int64 u48;
	unsigned __int64 u50;
	unsigned __int64 u58;
	unsigned __int64 u60;
	unsigned __int64 u68;
};

Arg1* Scaleform_GFx_AS3_Instances_fl_geom_Matrix_GetMatrix(Object* apThis, Arg1* apArg1)
{
	apArg1->u10 = 0;
	apArg1->u30 = 0;
	apArg1->u0 = apThis->u40;
	apArg1->u20 = apThis->u48;
	apArg1->u8 = apThis->u50;
	apArg1->u28 = apThis->u58;
	apArg1->u18 = apThis->u60;
	apArg1->u38 = apThis->u68;
	return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix_GetMatrix

// @f4 0x1423ca510
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix_GetMatrixF {
struct Matrix2F
{
	float M[2][4];
};

class DoubleTransform
{
public:
	Matrix2F Scaleform_GFx_AS3_Instances_fl_geom_Matrix_GetMatrixF() const;

	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	uint64_t unk30;  // 30
	uint64_t unk38;  // 38
	double   a;      // 40
	double   b;      // 48
	double   c;      // 50
	double   d;      // 58
	double   tx;     // 60
	double   ty;     // 68
};

Matrix2F DoubleTransform::Scaleform_GFx_AS3_Instances_fl_geom_Matrix_GetMatrixF() const
{
	Matrix2F result;
	result.M[0][2] = 0.0f;
	result.M[1][2] = 0.0f;
	result.M[0][0] = (float)a;
	result.M[1][0] = (float)b;
	result.M[0][1] = (float)c;
	result.M[1][1] = (float)d;
	result.M[0][3] = (float)tx;
	result.M[1][3] = (float)ty;
	return result;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix_GetMatrixF

// @f4 0x1423ca570
namespace ns_Scaleform_Render_Matrix4x4_double_GetMinor {
namespace Scaleform
{
namespace Render
{

template<typename T>
class Matrix4x4
{
public:
    T M[4][4];

private:
    // Determinant of the 3x3 submatrix of m on rows r0..r2 and columns c0..c2.
    // src: PC_PDB_2019 0x1423ca570
    T GetMinor(const Matrix4x4& m, size_t r0, size_t r1, size_t r2, size_t c0, size_t c1, size_t c2) const
    {
        return m.M[r0][c0] * (m.M[r1][c1] * m.M[r2][c2] - m.M[r2][c1] * m.M[r1][c2]) -
               m.M[r0][c1] * (m.M[r1][c0] * m.M[r2][c2] - m.M[r2][c0] * m.M[r1][c2]) +
               m.M[r0][c2] * (m.M[r1][c0] * m.M[r2][c1] - m.M[r2][c0] * m.M[r1][c1]);
    }
};

template double Matrix4x4<double>::GetMinor(const Matrix4x4<double>& m, size_t r0, size_t r1, size_t r2, size_t c0, size_t c1, size_t c2) const;

}
}
}   // namespace ns_Scaleform_Render_Matrix4x4_double_GetMinor

// @f4 0x1423ca7b0
namespace ns_Scaleform_Render_Matrix2x4_double_Invert {
struct Matrix8 {
    double a, b, c, d, e, f, g, h;
    Matrix8(const Matrix8& o) : a(o.a), b(o.b), c(o.c), d(o.d), e(o.e), f(o.f), g(o.g), h(o.h) {}
};

struct Holder {
    Matrix8 data;
};

Holder* Scaleform_Render_Matrix2x4_double_SetInverse(Holder* self, Matrix8 value);

Holder* Scaleform_Render_Matrix2x4_double_Invert(Holder* self) {
    Scaleform_Render_Matrix2x4_double_SetInverse(self, self->data);
    return self;
}
}   // namespace ns_Scaleform_Render_Matrix2x4_double_Invert

// @f4 0x1423ca820
namespace ns_Scaleform_Render_Matrix4x4_double_Invert {
// Reasoned: a 128-byte value (copied as a whole).
struct Scaleform_Render_Matrix4x4_double_Invert_Value
{
    uint64_t data[16];
};

struct Scaleform_Render_Matrix4x4_double_Invert_Object
{
    Scaleform_Render_Matrix4x4_double_Invert_Value Scaleform_Render_Matrix4x4_double_GetInverse(); // computes the value from the current state
    void                Scaleform_Render_Matrix4x4_double_Invert();

    Scaleform_Render_Matrix4x4_double_Invert_Value value; // 0x00
};

// Replaces the object with the value it computes.
void Scaleform_Render_Matrix4x4_double_Invert_Object::Scaleform_Render_Matrix4x4_double_Invert()
{
    value = Scaleform_Render_Matrix4x4_double_GetInverse();
}
}   // namespace ns_Scaleform_Render_Matrix4x4_double_Invert

// @f4 0x1423ca8f0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_geom_ColorTransform_MakeInstance {
extern "C" void* Scaleform_GFx_AS3_Traits_Alloc(void* arg);
extern "C" void Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(void* self, void* arg);
extern "C" void* Scaleform_GFx_AS3_Instances_fl_geom_ColorTransform_vftable;

struct Cls {
    uint8_t unk00[0x40];
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
};

extern "C" void** Scaleform_GFx_AS3_InstanceTraits_fl_geom_ColorTransform_MakeInstance(void** out, void* arg)
{
    void* rbx = Scaleform_GFx_AS3_Traits_Alloc(arg);
    if (rbx != nullptr) {
        Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(rbx, arg);
        void* vtbl = &Scaleform_GFx_AS3_Instances_fl_geom_ColorTransform_vftable;
        *out = rbx;
        *reinterpret_cast<void**>(rbx) = vtbl;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        Cls* obj = static_cast<Cls*>(rbx);
        obj->unk70 = 0x3ff0000000000000ULL;
        obj->unk60 = 0x3ff0000000000000ULL;
        obj->unk50 = 0x3ff0000000000000ULL;
        obj->unk40 = 0x3ff0000000000000ULL;
        obj->unk78 = 0;
        obj->unk68 = 0;
        obj->unk58 = 0;
        obj->unk48 = 0;
        return out;
    }
    *out = rbx;
    return out;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_geom_ColorTransform_MakeInstance

// @f4 0x1423ca990
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_geom_Matrix3D_MakeInstance {
struct MovieContext;
struct TransformState;

void* Scaleform_GFx_AS3_Traits_Alloc(MovieContext* context);
TransformState* Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_ctor(void* storage, MovieContext* context);

TransformState** Scaleform_GFx_AS3_InstanceTraits_fl_geom_Matrix3D_MakeInstance(TransformState** result, MovieContext* context)
{
    void* storage = Scaleform_GFx_AS3_Traits_Alloc(context);
    *result = storage ? Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_ctor(storage, context) : 0;
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_geom_Matrix3D_MakeInstance

// @f4 0x1423ca9e0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_geom_Matrix_MakeInstance {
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

extern void* Scaleform_GFx_AS3_Instances_fl_geom_Matrix_vftable;
TargetObj* Scaleform_GFx_AS3_Traits_Alloc(void* arg);
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(TargetObj* obj, void* arg);

OutHolder Scaleform_GFx_AS3_InstanceTraits_fl_geom_Matrix_MakeInstance(void* arg) {
    TargetObj* obj = Scaleform_GFx_AS3_Traits_Alloc(arg);
    if (obj) {
        Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(obj, arg);
        obj->vtable = &Scaleform_GFx_AS3_Instances_fl_geom_Matrix_vftable;
        obj->unk_40 = 0;
        obj->unk_48 = 0;
        obj->unk_50 = 0;
        obj->unk_58 = 0;
        obj->unk_60 = 0;
        obj->unk_68 = 0;
    }
    return OutHolder(obj);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_geom_Matrix_MakeInstance

// @f4 0x1423caa60
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_geom_PerspectiveProjection_MakeInstance {
uint64_t Scaleform_GFx_AS3_Traits_Alloc(uint64_t);
uint64_t Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(uint64_t, uint64_t);
double tan_2(double);

extern unsigned char Scaleform_GFx_AS3_Instances_fl_geom_PerspectiveProjection_vftable[];
extern double real_3fdeb7c166fdfe3a;
extern double real_406f400000000000;

uint64_t Scaleform_GFx_AS3_InstanceTraits_fl_geom_PerspectiveProjection_MakeInstance(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = Scaleform_GFx_AS3_Traits_Alloc(arg2);
    if (!(callResult1 == 0)) {
        Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(callResult1, arg2);
        *reinterpret_cast<uint64_t*>(callResult1 + 0x58) = 0;
        const double value4 = real_3fdeb7c166fdfe3a;
        *reinterpret_cast<uint64_t*>(callResult1) = reinterpret_cast<uintptr_t>(Scaleform_GFx_AS3_Instances_fl_geom_PerspectiveProjection_vftable);
        *reinterpret_cast<uint32_t*>(callResult1 + 0x40) = 0x437a0000;
        *reinterpret_cast<uint64_t*>(callResult1 + 0x50) = 0x404b800000000000ULL;
        *reinterpret_cast<uint32_t*>(callResult1 + 0x44) = 0x437a0000;
        const double callResult3 = tan_2(value4);
        const double value10 = real_406f400000000000;
        *reinterpret_cast<uint64_t*>(arg1) = callResult1;
        *reinterpret_cast<double*>(callResult1 + 0x48) = (value10 / callResult3);
        return arg1;
    }
    *reinterpret_cast<uint64_t*>(arg1) = 0;
    return arg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_geom_PerspectiveProjection_MakeInstance

// @f4 0x1423cab10
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_geom_Point_MakeInstance {
extern "C" const void* const Scaleform_GFx_AS3_Instances_fl_geom_Point_vftable[];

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
}

namespace Instances
{
namespace fl
{
class Object
{
public:
protected:
    __declspec(nothrow) explicit Object(InstanceTraits::Traits& traits);

    const void* const* vtable;

private:
    char objectState[0x38];
};
}
namespace fl_geom
{
class Point : public fl::Object
{
public:
    explicit Point(InstanceTraits::Traits& traits) : fl::Object(traits)
    {
        vtable = Scaleform_GFx_AS3_Instances_fl_geom_Point_vftable;
        x = 0.0;
        y = 0.0;
    }

private:
    double x;
    double y;
};
}
}

namespace InstanceTraits
{
namespace fl_geom
{
class Point : public fl::Object
{
public:
    static Pickable<Instances::fl_geom::Point> MakeInstance(Point& t);
};

// src: PC_PDB_2019 0x1423cab10
Pickable<Instances::fl_geom::Point> Point::MakeInstance(Point& t)
{
    void* storage = t.Alloc();
    return Pickable<Instances::fl_geom::Point>(
        storage ? new (storage) Instances::fl_geom::Point(t) : 0);
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_geom_Point_MakeInstance

// @f4 0x1423cab80
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_geom_Rectangle_MakeInstance {
namespace Scaleform {
template <class T>
class Pickable_3cab80
{
public:
    Pickable_3cab80(T* p) : pV(p) {}
    T* pV;
};

namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_geom {
class Rectangle;
}
}
namespace InstanceTraits {
namespace fl_geom {
class Rectangle
{
public:
    static Pickable_3cab80<Instances::fl_geom::Rectangle> MakeInstance(Rectangle& t);
    uint8_t pad0[0xf0];
};
}
}
}
}
}

void* Scaleform_GFx_AS3_Traits_Alloc(void* t);
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(void* obj, void* t);

extern const uint8_t Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_vftable[];

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace InstanceTraits {
namespace fl_geom {

// src: PC_PDB_2019 0x1423cab80
Pickable_3cab80<Instances::fl_geom::Rectangle> Rectangle::MakeInstance(Rectangle& t)
{
    Instances::fl_geom::Rectangle* instance = (Instances::fl_geom::Rectangle*)Scaleform_GFx_AS3_Traits_Alloc(&t);
    if (instance != 0)
    {
        Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(instance, &t);
        *(const uint8_t**)instance = Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_vftable;
        *(uint64_t*)((uint8_t*)instance + 0x40) = 0;
        *(uint64_t*)((uint8_t*)instance + 0x48) = 0;
        *(uint64_t*)((uint8_t*)instance + 0x50) = 0;
        *(uint64_t*)((uint8_t*)instance + 0x58) = 0;
    }
    return Pickable_3cab80<Instances::fl_geom::Rectangle>(instance);
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_geom_Rectangle_MakeInstance

// @f4 0x1423cac00
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_geom_Transform_MakeInstance {
uint64_t Scaleform_GFx_AS3_Traits_Alloc(uint64_t);
uint64_t Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(uint64_t, uint64_t);

extern unsigned char Scaleform_GFx_AS3_Instances_fl_geom_Transform_vftable[];

uint64_t Scaleform_GFx_AS3_InstanceTraits_fl_geom_Transform_MakeInstance(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = Scaleform_GFx_AS3_Traits_Alloc(arg2);
    if (!(callResult1 == 0)) {
        Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(callResult1, arg2);
        *reinterpret_cast<uint64_t*>(callResult1 + 0x40) = 0;
        *reinterpret_cast<uint64_t*>(callResult1) = reinterpret_cast<uintptr_t>(Scaleform_GFx_AS3_Instances_fl_geom_Transform_vftable);
        *reinterpret_cast<uint64_t*>(arg1) = callResult1;
        return arg1;
    }
    *reinterpret_cast<uint64_t*>(arg1) = 0;
    return arg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_geom_Transform_MakeInstance

// @f4 0x1423cac80
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_geom_Vector3D_MakeInstance {
extern "C" const void* const Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_vftable[];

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
}

namespace Instances
{
namespace fl
{
class Object
{
public:
protected:
    __declspec(nothrow) explicit Object(InstanceTraits::Traits& traits);

    const void* const* vtable;

private:
    char objectState[0x38];
};
}
namespace fl_geom
{
class Vector3D : public fl::Object
{
public:
    explicit Vector3D(InstanceTraits::Traits& traits) : fl::Object(traits)
    {
        vtable = Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_vftable;
        x = 0.0;
        y = 0.0;
        z = 0.0;
        w = 0.0;
    }

private:
    double x;
    double y;
    double z;
    double w;
};
}
}

namespace InstanceTraits
{
namespace fl_geom
{
class Vector3D : public fl::Object
{
public:
    static Pickable<Instances::fl_geom::Vector3D> MakeInstance(Vector3D& t);
};

// src: PC_PDB_2019 0x1423cac80
Pickable<Instances::fl_geom::Vector3D> Vector3D::MakeInstance(Vector3D& t)
{
    void* storage = t.Alloc();
    return Pickable<Instances::fl_geom::Vector3D>(
        storage ? new (storage) Instances::fl_geom::Vector3D(t) : 0);
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_geom_Vector3D_MakeInstance

// @f4 0x1423cad00
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_geom_ColorTransform_MakeObject {
class ScriptHeap;
class TransformOwner;

// A scale and offset pair; the identity is scale 1, offset 0.
struct LinearMap {
    double scale;
    double offset;
};

struct ColorTransform {
    const void* const* vtable;
    uint8_t unk08[0x38];
    LinearMap red;
    LinearMap green;
    LinearMap blue;
    LinearMap alpha;
};

extern const void* const Scaleform_GFx_AS3_Instances_fl_geom_ColorTransform_vftable[];

ColorTransform* Scaleform_GFx_AS3_Traits_Alloc(ScriptHeap* heap);
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(ColorTransform* transform, ScriptHeap* heap);
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(TransformOwner* owner, ColorTransform* transform);

// Constructs an identity colour transform in memory.
inline ColorTransform* InitIdentity(ColorTransform* transform, ScriptHeap* heap) {
    Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(transform, heap);
    transform->vtable = Scaleform_GFx_AS3_Instances_fl_geom_ColorTransform_vftable;
    transform->alpha.scale = 1.0;
    transform->blue.scale = 1.0;
    transform->green.scale = 1.0;
    transform->red.scale = 1.0;
    transform->alpha.offset = 0.0;
    transform->blue.offset = 0.0;
    transform->green.offset = 0.0;
    transform->red.offset = 0.0;
    return transform;
}

// Creates an identity colour transform on heap and hands it to owner.
void Scaleform_GFx_AS3_InstanceTraits_fl_geom_ColorTransform_MakeObject(void* unused, TransformOwner* owner, ScriptHeap* heap) {
    ColorTransform* memory = Scaleform_GFx_AS3_Traits_Alloc(heap);
    ColorTransform* transform = memory ? InitIdentity(memory, heap) : 0;
    Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(owner, transform);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_geom_ColorTransform_MakeObject

// @f4 0x1423cad90
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_geom_Matrix3D_MakeObject {
void* Scaleform_GFx_AS3_Traits_Alloc(void* object);
void* Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_ctor(void* object, void* source);
void* Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void* destination, void* value);

void* Scaleform_GFx_AS3_InstanceTraits_fl_geom_Matrix3D_MakeObject(void* object, void* destination, void* source)
{
    void* found = Scaleform_GFx_AS3_Traits_Alloc(source);
    if (found)
        found = Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_ctor(found, source);
    return Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(destination, found);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_geom_Matrix3D_MakeObject

// @f4 0x1423cadd0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_geom_Matrix_MakeObject {
extern unsigned char Scaleform_GFx_AS3_Instances_fl_geom_Matrix_vftable[];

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

void* Scaleform_GFx_AS3_InstanceTraits_fl_geom_Matrix_MakeObject(void* output, void* source, void* context)
{
    CreatedObject* created = Scaleform_GFx_AS3_Traits_Alloc(context);
    if (created != NULL)
    {
        Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(created, context);
        created->unknown000 = Scaleform_GFx_AS3_Instances_fl_geom_Matrix_vftable;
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
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_geom_Matrix_MakeObject

// @f4 0x1423cae50
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_geom_PerspectiveProjection_MakeObject {
extern "C" void* Scaleform_GFx_AS3_Traits_Alloc(void* self);
extern "C" void Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(void* self, void* a);
extern "C" double tan_2(double x);
extern "C" void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void* self, void* a);
extern "C" double real_3fdeb7c166fdfe3a;
extern "C" double real_406f400000000000;
extern "C" float Scaleform_GFx_AS3_Instances_fl_geom_PerspectiveProjection_vftable[];

struct Cls {
    void* unk00;
    uint8_t unk08[0x38];
    uint32_t unk40;
    uint32_t unk44;
    double unk48;
    uint64_t unk50;
    uint64_t unk58;
};

extern "C" void Scaleform_GFx_AS3_InstanceTraits_fl_geom_PerspectiveProjection_MakeObject(void* self, void* a, void* b)
{
    void* rbx = Scaleform_GFx_AS3_Traits_Alloc(b);
    if (rbx != nullptr) {
        Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(rbx, b);
        Cls* obj = static_cast<Cls*>(rbx);
        obj->unk58 = 0;
        double xmm0 = real_3fdeb7c166fdfe3a;
        obj->unk00 = Scaleform_GFx_AS3_Instances_fl_geom_PerspectiveProjection_vftable;
        obj->unk40 = 0x437a0000U;
        obj->unk50 = 0x404b800000000000ULL;
        obj->unk44 = 0x437a0000U;
        double t = tan_2(xmm0);
        obj->unk48 = real_406f400000000000 / t;
    } else {
        rbx = nullptr;
    }
    Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(a, rbx);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_geom_PerspectiveProjection_MakeObject

// @f4 0x1423caef0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_geom_Point_MakeObject {
struct Result0;

struct Result0
{
	char* p0;
	char pad08[0x38];
	unsigned __int64 u40;
	unsigned __int64 u48;
};

extern char Scaleform_GFx_AS3_Instances_fl_geom_Point_vftable[];
Result0* Scaleform_GFx_AS3_Traits_Alloc(unsigned __int64);
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(Result0*, unsigned __int64);
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(unsigned __int64, Result0*);

void Scaleform_GFx_AS3_InstanceTraits_fl_geom_Point_MakeObject(void*, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	Result0* r0 = Scaleform_GFx_AS3_Traits_Alloc(auiArg2);
	Result0* v0;
	if (r0)
	{
	Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(r0, auiArg2);
	r0->u40 = 0;
	r0->p0 = Scaleform_GFx_AS3_Instances_fl_geom_Point_vftable;
	r0->u48 = 0;
	v0 = r0;
	}
	else
	{
	v0 = 0;
	}
	Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(auiArg1, v0);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_geom_Point_MakeObject

// @f4 0x1423caf60
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_geom_Rectangle_MakeObject {
extern unsigned char Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_vftable[];

struct CreatedObject
{
    void* unknown000;
    uint8_t unknown008[0x38];
    uint64_t unknown040;
    uint64_t unknown048;
    uint64_t unknown050;
    uint64_t unknown058;
};

CreatedObject* Scaleform_GFx_AS3_Traits_Alloc(void* source);
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(CreatedObject* object, void* source);
void* Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void* output, CreatedObject* object);

void* Scaleform_GFx_AS3_InstanceTraits_fl_geom_Rectangle_MakeObject(void* context, void* output, void* source)
{
    CreatedObject* created = Scaleform_GFx_AS3_Traits_Alloc(source);
    if (created != NULL)
    {
        Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(created, source);
        created->unknown000 = &Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_vftable;
        created->unknown040 = 0;
        created->unknown048 = 0;
        created->unknown050 = 0;
        created->unknown058 = 0;
    }
    else
    {
        created = NULL;
    }
    return Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(output, created);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_geom_Rectangle_MakeObject

// @f4 0x1423cafd0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_geom_Transform_MakeObject {
struct Result0;

struct Result0
{
	char* p0;
	char pad08[0x38];
	unsigned __int64 u40;
};

extern char Scaleform_GFx_AS3_Instances_fl_geom_Transform_vftable[];
Result0* Scaleform_GFx_AS3_Traits_Alloc(unsigned __int64);
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(Result0*, unsigned __int64);
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(unsigned __int64, Result0*);

void Scaleform_GFx_AS3_InstanceTraits_fl_geom_Transform_MakeObject(void*, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	Result0* r0 = Scaleform_GFx_AS3_Traits_Alloc(auiArg2);
	Result0* v0;
	if (r0)
	{
	Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(r0, auiArg2);
	r0->u40 = 0;
	r0->p0 = Scaleform_GFx_AS3_Instances_fl_geom_Transform_vftable;
	v0 = r0;
	}
	else
	{
	v0 = 0;
	}
	Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(auiArg1, v0);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_geom_Transform_MakeObject

// @f4 0x1423cb030
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_geom_Vector3D_MakeObject {
extern unsigned char Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_vftable[];

struct CreatedObject
{
    void* unknown000;
    uint8_t unknown008[0x38];
    uint64_t unknown040;
    uint64_t unknown048;
    uint64_t unknown050;
    uint64_t unknown058;
};

CreatedObject* Scaleform_GFx_AS3_Traits_Alloc(void* source);
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(CreatedObject* object, void* source);
void* Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void* output, CreatedObject* object);

void* Scaleform_GFx_AS3_InstanceTraits_fl_geom_Vector3D_MakeObject(void* context, void* output, void* source)
{
    CreatedObject* created = Scaleform_GFx_AS3_Traits_Alloc(source);
    if (created != NULL)
    {
        Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(created, source);
        created->unknown000 = &Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_vftable;
        created->unknown040 = 0;
        created->unknown048 = 0;
        created->unknown050 = 0;
        created->unknown058 = 0;
    }
    else
    {
        created = NULL;
    }
    return Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(output, created);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_geom_Vector3D_MakeObject

// @f4 0x1423cb0b0
namespace ns_Scaleform_Render_Matrix4x4_double_MultiplyMatrix_NonOpt {
// src: PC_PDB_2019 0x1423cb0b0

namespace Scaleform {
namespace Render {

// src: PC_PDB_2019 0x1423cb0b0
template <typename T>
class Matrix4x4Data {
public:
    T M[4][4];
};

// src: PC_PDB_2019 0x1423cb0b0
template <typename T>
class Matrix4x4 : public Matrix4x4Data<T> {
public:
    void MultiplyMatrix_NonOpt(const Matrix4x4<T>& m1, const Matrix4x4<T>& m2);
};

// src: PC_PDB_2019 0x1423cb0b0
template <typename T>
void Matrix4x4<T>::MultiplyMatrix_NonOpt(const Matrix4x4<T>& m1, const Matrix4x4<T>& m2) {
    this->M[0][0] = m1.M[0][0] * m2.M[0][0] + m1.M[0][1] * m2.M[1][0] + m1.M[0][2] * m2.M[2][0] + m1.M[0][3] * m2.M[3][0];
    this->M[0][1] = m1.M[0][0] * m2.M[0][1] + m1.M[0][1] * m2.M[1][1] + m1.M[0][2] * m2.M[2][1] + m1.M[0][3] * m2.M[3][1];
    this->M[0][2] = m1.M[0][0] * m2.M[0][2] + m1.M[0][1] * m2.M[1][2] + m1.M[0][2] * m2.M[2][2] + m1.M[0][3] * m2.M[3][2];
    this->M[0][3] = m1.M[0][0] * m2.M[0][3] + m1.M[0][1] * m2.M[1][3] + m1.M[0][2] * m2.M[2][3] + m1.M[0][3] * m2.M[3][3];

    this->M[1][0] = m1.M[1][0] * m2.M[0][0] + m1.M[1][1] * m2.M[1][0] + m1.M[1][2] * m2.M[2][0] + m1.M[1][3] * m2.M[3][0];
    this->M[1][1] = m1.M[1][0] * m2.M[0][1] + m1.M[1][1] * m2.M[1][1] + m1.M[1][2] * m2.M[2][1] + m1.M[1][3] * m2.M[3][1];
    this->M[1][2] = m1.M[1][0] * m2.M[0][2] + m1.M[1][1] * m2.M[1][2] + m1.M[1][2] * m2.M[2][2] + m1.M[1][3] * m2.M[3][2];
    this->M[1][3] = m1.M[1][0] * m2.M[0][3] + m1.M[1][1] * m2.M[1][3] + m1.M[1][2] * m2.M[2][3] + m1.M[1][3] * m2.M[3][3];

    this->M[2][0] = m1.M[2][0] * m2.M[0][0] + m1.M[2][1] * m2.M[1][0] + m1.M[2][2] * m2.M[2][0] + m1.M[2][3] * m2.M[3][0];
    this->M[2][1] = m1.M[2][0] * m2.M[0][1] + m1.M[2][1] * m2.M[1][1] + m1.M[2][2] * m2.M[2][1] + m1.M[2][3] * m2.M[3][1];
    this->M[2][2] = m1.M[2][0] * m2.M[0][2] + m1.M[2][1] * m2.M[1][2] + m1.M[2][2] * m2.M[2][2] + m1.M[2][3] * m2.M[3][2];
    this->M[2][3] = m1.M[2][0] * m2.M[0][3] + m1.M[2][1] * m2.M[1][3] + m1.M[2][2] * m2.M[2][3] + m1.M[2][3] * m2.M[3][3];

    this->M[3][0] = m1.M[3][0] * m2.M[0][0] + m1.M[3][1] * m2.M[1][0] + m1.M[3][2] * m2.M[2][0] + m1.M[3][3] * m2.M[3][0];
    this->M[3][1] = m1.M[3][0] * m2.M[0][1] + m1.M[3][1] * m2.M[1][1] + m1.M[3][2] * m2.M[2][1] + m1.M[3][3] * m2.M[3][1];
    this->M[3][2] = m1.M[3][0] * m2.M[0][2] + m1.M[3][1] * m2.M[1][2] + m1.M[3][2] * m2.M[2][2] + m1.M[3][3] * m2.M[3][2];
    this->M[3][3] = m1.M[3][0] * m2.M[0][3] + m1.M[3][1] * m2.M[1][3] + m1.M[3][2] * m2.M[2][3] + m1.M[3][3] * m2.M[3][3];
}

template void Matrix4x4<double>::MultiplyMatrix_NonOpt(const Matrix4x4<double>& m1, const Matrix4x4<double>& m2);

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_Matrix4x4_double_MultiplyMatrix_NonOpt

// @f4 0x1423cb480
namespace ns_Scaleform_Render_Point3_double_Normalize {
double sqrt_2(double, double, double);

double Scaleform_Render_Point3_double_Normalize(uint64_t arg1)
{
    const double value111 = *reinterpret_cast<const double*>(arg1);
    const double value201 = *reinterpret_cast<const double*>(arg1 + 0x8);
    const double value371 = *reinterpret_cast<const double*>(arg1 + 0x10);
    const double callResult711 = sqrt_2((((value111 * value111) + (value201 * value201)) + (value371 * value371)), (value201 * value201), (value371 * value371));
    *reinterpret_cast<double*>(arg1) = (value111 / callResult711);
    *reinterpret_cast<double*>(arg1 + 0x8) = (value201 / callResult711);
    *reinterpret_cast<double*>(arg1 + 0x10) = (value371 / callResult711);
    return callResult711;
}
}   // namespace ns_Scaleform_Render_Point3_double_Normalize

// @f4 0x1423cb500
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_Pick {
// Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_Pick
struct Obj {
    char pad[0x20];
    uint32_t refs;
};

struct TaggedPtr {
    uintptr_t value;
};

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(Obj* p);

TaggedPtr* Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_Pick(TaggedPtr* self, TaggedPtr other)
{
    uintptr_t old = self->value;
    if (other.value == old)
        return self;
    if (old) {
        if (old & 1) {
            self->value = old - 1;
        }
        else {
        Obj* obj = (Obj*)old;
        uint32_t count = obj->refs;
        if (count & 0x3fffff) {
            obj->refs = count - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
        }
        }
    }
    self->value = other.value;
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_Pick

// @f4 0x1423cb560
namespace ns_Scaleform_Render_Matrix4x4_double_Prepend {
struct Object;
struct Localm88;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned __int64 u48;
	unsigned __int64 u50;
	unsigned __int64 u58;
	unsigned __int64 u60;
	unsigned __int64 u68;
	unsigned __int64 u70;
	unsigned __int64 u78;
};

struct Localm88
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned __int64 u48;
	unsigned __int64 u50;
	unsigned __int64 u58;
	unsigned __int64 u60;
	unsigned __int64 u68;
	unsigned __int64 u70;
	unsigned __int64 u78;
};

void Scaleform_Render_Matrix4x4_double_MultiplyMatrix_NonOpt(Object*, void*, unsigned __int64);

void Scaleform_Render_Matrix4x4_double_Prepend(Object* apThis, unsigned __int64 auiArg1)
{
	Localm88 kLocalm88;
	kLocalm88.u0 = apThis->u0;
	kLocalm88.u8 = apThis->u8;
	kLocalm88.u10 = apThis->u10;
	kLocalm88.u18 = apThis->u18;
	kLocalm88.u20 = apThis->u20;
	kLocalm88.u28 = apThis->u28;
	kLocalm88.u30 = apThis->u30;
	kLocalm88.u38 = apThis->u38;
	kLocalm88.u40 = apThis->u40;
	kLocalm88.u48 = apThis->u48;
	kLocalm88.u50 = apThis->u50;
	kLocalm88.u58 = apThis->u58;
	kLocalm88.u60 = apThis->u60;
	kLocalm88.u68 = apThis->u68;
	kLocalm88.u70 = apThis->u70;
	kLocalm88.u78 = apThis->u78;
	Scaleform_Render_Matrix4x4_double_MultiplyMatrix_NonOpt(apThis, &kLocalm88, auiArg1);
}
}   // namespace ns_Scaleform_Render_Matrix4x4_double_Prepend

// @f4 0x1423cb6c0
namespace ns_Scaleform_Render_Matrix2x4_double_Rotation {
// A 2x4 matrix of doubles.  src: reasoned name
struct Matrix
{
    double m[2][4];
};

// Builds the rotation matrix for the given angle.
extern "C" Matrix* Scaleform_Render_Matrix2x4_double_Rotation(Matrix* result, double angle)
{
    double c = cos(angle);
    double s = sin(angle);
    result->m[0][0] = c;
    result->m[0][1] = -s;
    result->m[0][2] = 0.0;
    result->m[0][3] = 0.0;
    result->m[1][0] = s;
    result->m[1][1] = c;
    result->m[1][2] = 0.0;
    result->m[1][3] = 0.0;
    return result;
}
}   // namespace ns_Scaleform_Render_Matrix2x4_double_Rotation

// @f4 0x1423cb890
namespace ns_Scaleform_Render_Matrix4x4_double_Rotation_double_Scaleform_Render_Point3_double {
// src: PC_PDB_2019 0x1423cb890 (function name, class names)
// src: PDB 1.10.155 (members, parameter and helper names, layouts, base classes, template arguments)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (members)
        template <class T>
        class Point3
        {
        public:
            T x;
            T y;
            T z;
        };

        // src: PDB 1.10.155 (member)
        template <class T>
        class Matrix4x4Data
        {
        public:
            T M[4][4];
        };

        template <class T> class Matrix4x4;

        // src: PDB 1.10.155 (base, constructor, Clear, SetIdentity, Rotation)
        template <>
        class Matrix4x4<double> : public Matrix4x4Data<double>
        {
        public:
            Matrix4x4() { SetIdentity(); }

            void Clear() { memset(M, 0, sizeof(M)); }
            void SetIdentity()
            {
                Clear();
                M[0][0] = 1;
                M[1][1] = 1;
                M[2][2] = 1;
                M[3][3] = 1;
            }

            static Matrix4x4 Rotation(double angle, const Point3<double>& axis);
        };

        Matrix4x4<double> Matrix4x4<double>::Rotation(double angle, const Point3<double>& axis)
        {
            Matrix4x4<double> result;

            // the rotation by angle about the unit axis
            double cosine = cosf((float)angle);
            double sine = sinf((float)angle);
            double versine = 1.0f - cosine;
            double xSq = axis.x * axis.x;
            double ySq = axis.y * axis.y;
            double zSq = axis.z * axis.z;
            double xyV = axis.x * axis.y * versine;
            double xzV = axis.x * axis.z * versine;
            double yzV = axis.y * axis.z * versine;
            double xSin = axis.x * sine;
            double ySin = axis.y * sine;
            double zSin = axis.z * sine;

            result.M[0][0] = xSq * versine + cosine;
            result.M[0][1] = xyV - zSin;
            result.M[0][2] = xzV + ySin;
            result.M[1][0] = xyV + zSin;
            result.M[1][1] = ySq * versine + cosine;
            result.M[1][2] = yzV - xSin;
            result.M[2][0] = xzV - ySin;
            result.M[2][1] = yzV + xSin;
            result.M[2][2] = zSq * versine + cosine;

            return result;
        }
    }
}
}   // namespace ns_Scaleform_Render_Matrix4x4_double_Rotation_double_Scaleform_Render_Point3_double

// @f4 0x1423cba10
namespace ns_Scaleform_Render_Matrix4x4_double_Scaling {
struct Transform128 {
    double x;
    uint8_t unk08[0x20];
    double y;
    uint8_t unk30[0x20];
    double z;
    uint8_t unk58[0x20];
    double scale;
};

Transform128* Scaleform_Render_Matrix4x4_double_Scaling(Transform128* transform, double x, double y, double z, double w)
{
    memset(transform, 0, 0x80);
    transform->x = x;
    transform->y = y;
    transform->z = z;
    transform->scale = 1.0;
    return transform;
}
}   // namespace ns_Scaleform_Render_Matrix4x4_double_Scaling

// @f4 0x1423cbb10
namespace ns_Scaleform_GFx_AS3_SPtr_Set_AS3_Obj_Geom_All {
// A reference-counted object: the intrusive counter lives at offset 0x20.
struct RefCounted {
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    uint32_t refCount;
};

// A smart pointer holding one reference-counted object.
struct Handle {
    RefCounted* ptr;
};

// Releases one strong reference held by a RefCounted object.
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefCounted* object);

// src: reasoned from intrusive refcount at 0x20 and the release call.
// Rebinds a smart pointer to the object held by another, keeping both
// reference counts consistent. The low bit of a held pointer marks a weak
// reference, which is cleared instead of released.
Handle* RefCountedHandle_Assign(Handle* self, const Handle* other)
{
    if (other != self) {
        RefCounted* incoming = other->ptr;
        if (incoming)
            incoming->refCount = (incoming->refCount + 1) & 0x8fbfffffu;

        RefCounted* held = self->ptr;
        if (held) {
            if ((uintptr_t)held & 1) {
                self->ptr = (RefCounted*)((uintptr_t)held - 1);
            } else if (held->refCount & 0x3fffffu) {
                held->refCount--;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(held);
            }
        }

        self->ptr = other->ptr;
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Set_AS3_Obj_Geom_All

// @f4 0x1423cbb80
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_Set {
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
CountedHandle* Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_Set(CountedHandle* destination, const CountedHandle* source) {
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
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_Set

// @f4 0x1423cbbf0
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_geom_Matrix_Set {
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
CountedHandle* Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_geom_Matrix_Set(CountedHandle* destination, const CountedHandle* source) {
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
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_geom_Matrix_Set

// @f4 0x1423cbc60
namespace ns_Scaleform_GFx_AS3_SPtr_Set_AS3_Obj_Geom_All_2 {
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
CountedHandle* Scaleform_GFx_AS3_SPtr_Set_AS3_Obj_Geom_All(CountedHandle* destination, const CountedHandle* source) {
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
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Set_AS3_Obj_Geom_All_2

// @f4 0x1423cbcd0
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_Set {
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
CountedHandle* Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_Set(CountedHandle* destination, const CountedHandle* source) {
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
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_Set

// @f4 0x1423cbd50
namespace ns_Scaleform_Render_Matrix4x4_double_SetIdentity {
uint64_t memset_2(uint64_t, uint32_t, uint32_t);

uint64_t Scaleform_Render_Matrix4x4_double_SetIdentity(uint64_t arg1)
{
    memset_2(arg1, 0, 0x80);
    *reinterpret_cast<uint64_t*>(arg1) = 0x3ff0000000000000ULL;
    *reinterpret_cast<uint64_t*>(arg1 + 0x28) = 0x3ff0000000000000ULL;
    *reinterpret_cast<uint64_t*>(arg1 + 0x50) = 0x3ff0000000000000ULL;
    *reinterpret_cast<uint64_t*>(arg1 + 0x78) = 0x3ff0000000000000ULL;
    return 0x3ff0000000000000ULL;
}
}   // namespace ns_Scaleform_Render_Matrix4x4_double_SetIdentity

// @f4 0x1423cbd90
namespace ns_Scaleform_Render_Matrix2x4_double_SetInverse {
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4 {
public:
    void SetIdentity() {
        M[0][0] = T(1); M[0][1] = T(0); M[0][2] = T(0); M[0][3] = T(0);
        M[1][0] = T(0); M[1][1] = T(1); M[1][2] = T(0); M[1][3] = T(0);
    }
    void SetInverse(const Matrix2x4<T>& m);
    T M[2][4];
};
}}

// src: PC_PDB_2019 0x1423cbd90
template <>
void Scaleform::Render::Matrix2x4<double>::SetInverse(const Matrix2x4<double>& m) {
    double det = m.M[0][0] * m.M[1][1] - m.M[0][1] * m.M[1][0];
    if (det == 0) {
        SetIdentity();
        M[0][3] = -m.M[0][3];
        M[1][3] = -m.M[1][3];
    } else {
        double invDet = 1.0 / det;
        M[0][0] = m.M[1][1] * invDet;
        M[1][1] = m.M[0][0] * invDet;
        M[0][1] = -m.M[0][1] * invDet;
        M[1][0] = -m.M[1][0] * invDet;
        M[0][3] = -(M[0][0] * m.M[0][3] + M[0][1] * m.M[1][3]);
        M[1][3] = -(M[1][0] * m.M[0][3] + M[1][1] * m.M[1][3]);
    }
}
}   // namespace ns_Scaleform_Render_Matrix2x4_double_SetInverse

// @f4 0x1423cbfe0
namespace ns_Scaleform_Render_Matrix4x4_double_Transform {
namespace Scaleform
{
namespace Render
{

template<typename T>
class Point3
{
public:
    Point3(T x0, T y0, T z0) : x(x0), y(y0), z(z0) {}

    T x;
    T y;
    T z;
};

template<typename T>
class Matrix4x4
{
public:
    // Transforms p as the point (x, y, z, 1).
    // src: PC_PDB_2019 0x1423cbfe0
    Point3<T> Transform(const Point3<T>& p) const
    {
        return Point3<T>(M[0][0] * p.x + M[0][1] * p.y + M[0][2] * p.z + M[0][3],
                         M[1][0] * p.x + M[1][1] * p.y + M[1][2] * p.z + M[1][3],
                         M[2][0] * p.x + M[2][1] * p.y + M[2][2] * p.z + M[2][3]);
    }

    T M[4][4];
};

template Point3<double> Matrix4x4<double>::Transform(const Point3<double>& p) const;

}
}
}   // namespace ns_Scaleform_Render_Matrix4x4_double_Transform

// @f4 0x1423cc080
namespace ns_Scaleform_Render_Matrix4x4_double_Translation {
struct TransformState {
    double unk00;
    double unk08;
    double unk10;
    double unk18;
    double unk20;
    double unk28;
    double unk30;
    double unk38;
    double unk40;
    double unk48;
    double unk50;
    double unk58;
    double unk60;
    double unk68;
    double unk70;
    double unk78;
};

TransformState* Scaleform_Render_Matrix4x4_double_Translation(TransformState* state, double a, double b, double c)
{
    memset(state, 0, 0x80);
    state->unk18 = a;
    state->unk38 = b;
    state->unk58 = c;
    state->unk00 = 1.0;
    state->unk28 = 1.0;
    state->unk50 = 1.0;
    state->unk78 = 1.0;
    return state;
}
}   // namespace ns_Scaleform_Render_Matrix4x4_double_Translation

// @f4 0x1423cc100
namespace ns_Scaleform_Render_Matrix4x4_double_Transpose {
namespace Scaleform
{
namespace Render
{

template<typename T>
class Matrix4x4
{
public:
    Matrix4x4() {}

    Matrix4x4 GetTranspose() const
    {
        Matrix4x4 m;
        for (int i = 0; i < 4; ++i)
        {
            for (int j = 0; j < 4; ++j)
            {
                m.M[j][i] = M[i][j];
            }
        }
        return m;
    }

    // Swaps rows and columns.
    // src: PC_PDB_2019 0x1423cc100
    void Transpose()
    {
        *this = GetTranspose();
    }

    T M[4][4];
};

template void Matrix4x4<double>::Transpose();

}
}
}   // namespace ns_Scaleform_Render_Matrix4x4_double_Transpose

// @f4 0x1423cc2b0
namespace ns_Scaleform_Render_Matrix3x4_double_View {
namespace Scaleform
{
namespace Render
{

template<typename T>
class Point3
{
public:
    T Dot(const Point3& p) const { return x * p.x + y * p.y + z * p.z; }

    // Sets this point to the cross product a x b.
    void Cross(const Point3& a, const Point3& b)
    {
        x = a.y * b.z - a.z * b.y;
        y = a.z * b.x - a.x * b.z;
        z = a.x * b.y - a.y * b.x;
    }

    void Normalize()
    {
        T length = sqrt(x * x + y * y + z * z);
        x /= length;
        y /= length;
        z /= length;
    }

    T x;
    T y;
    T z;
};

template<typename T>
class Matrix3x4
{
public:
    // View (camera) matrix for a camera at eyePt looking along zAxis, with upVec giving the up direction.
    // src: PC_PDB_2019 0x1423cc2b0
    void View(const Point3<T>& eyePt, const Point3<T>& zAxis, const Point3<T>& upVec)
    {
        Point3<T> xAxis;
        xAxis.Cross(upVec, zAxis);
        xAxis.Normalize();
        Point3<T> yAxis;
        yAxis.Cross(zAxis, xAxis);

        M[0][0] = xAxis.x;
        M[0][1] = xAxis.y;
        M[0][2] = xAxis.z;
        M[0][3] = -xAxis.Dot(eyePt);
        M[1][0] = yAxis.x;
        M[1][1] = yAxis.y;
        M[1][2] = yAxis.z;
        M[1][3] = -yAxis.Dot(eyePt);
        M[2][0] = zAxis.x;
        M[2][1] = zAxis.y;
        M[2][2] = zAxis.z;
        M[2][3] = -zAxis.Dot(eyePt);
    }

    T M[3][4];
};

template void Matrix3x4<double>::View(const Point3<double>& eyePt, const Point3<double>& zAxis, const Point3<double>& upVec);

}
}
}   // namespace ns_Scaleform_Render_Matrix3x4_double_View

// @f4 0x1423cc4a0
namespace ns_Scaleform_Render_Matrix4x4_double_View {
namespace Scaleform
{
namespace Render
{

template<typename T>
class Point3
{
public:
    T x;
    T y;
    T z;
};

template<typename T>
class Matrix4x4;

template<typename T>
class Matrix3x4
{
public:
    Matrix3x4() {}

    Matrix3x4(const Matrix4x4<T>& m)
    {
        M[0][0] = m.M[0][0];
        M[0][1] = m.M[0][1];
        M[0][2] = m.M[0][2];
        M[0][3] = m.M[0][3];
        M[1][0] = m.M[1][0];
        M[1][1] = m.M[1][1];
        M[1][2] = m.M[1][2];
        M[1][3] = m.M[1][3];
        M[2][0] = m.M[2][0];
        M[2][1] = m.M[2][1];
        M[2][2] = m.M[2][2];
        M[2][3] = m.M[2][3];
    }

    void View(const Point3<T>& eye, const Point3<T>& lookAt, const Point3<T>& up);

    T M[3][4];
};

template<typename T>
class Matrix4x4
{
public:
    Matrix4x4() {}

    // View (camera) matrix: the 3x4 view transform in the top three rows, then (0, 0, 0, 1).
    // src: PC_PDB_2019 0x1423cc4a0
    void View(const Point3<T>& eye, const Point3<T>& lookAt, const Point3<T>& up)
    {
        // The top three rows are viewed as a Matrix3x4 constructed in place (from an unset matrix; View overwrites them).
        Matrix4x4<T> m;
        Matrix3x4<T>* m34 = new (this) Matrix3x4<T>(m);
        m34->View(eye, lookAt, up);
        M[3][0] = 0;
        M[3][1] = 0;
        M[3][2] = 0;
        M[3][3] = 1;
    }

    T M[4][4];
};

template void Matrix4x4<double>::View(const Point3<double>& eye, const Point3<double>& lookAt, const Point3<double>& up);

}
}
}   // namespace ns_Scaleform_Render_Matrix4x4_double_View

// @f4 0x1423cc560
namespace ns_Scaleform_Render_Matrix4x4_double_ViewRH {
struct Vec3 {
    double x;
    double y;
    double z;
};

void Scaleform_Render_Matrix4x4_double_View(void* self, const Vec3* point, const Vec3* direction, void* arg);

void Scaleform_Render_Matrix4x4_double_ViewRH(void* self, const Vec3* point, const Vec3* origin, void* arg)
{
    const double* p = &point->x;
    const double* o = &origin->x;

    double d0 = p[0] - o[0];
    double d1 = p[1] - o[1];
    double d2 = p[2] - o[2];

    double sum = d0 * d0;
    sum += d1 * d1;
    sum += d2 * d2;

    double length = sqrt(sum);

    Vec3 direction;
    double* dir = &direction.x;
    dir[0] = d0 / length;
    dir[1] = d1 / length;
    dir[2] = d2 / length;

    Scaleform_Render_Matrix4x4_double_View(self, point, &direction, arg);
}
}   // namespace ns_Scaleform_Render_Matrix4x4_double_ViewRH

// @f4 0x1423cc760
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_add {
// src: PC_PDB_2019 0x1423cc760

extern "C" char Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_vftable[];
extern "C" void Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(void* obj, void* traits) throw();

namespace Scaleform {
namespace GFx {

class ASStringNode {
    char pad[0x18];
public:
    unsigned int RefCount;
    void ReleaseNode() throw();
};

class ASString {
public:
    ASStringNode* pNode;
    ~ASString() throw() {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0)
            node->ReleaseNode();
    }
};

namespace AS3 {

class VM {
public:
    enum ErrorID { eUninitializedVarError = 0x3f1 };
    class Error {
    public:
        char pad[8];
        ASString String;
        Error(ErrorID id, VM& vm) throw();
    };
    void ThrowUninitializedError(const Error& e) throw();
};

template <unsigned int N>
class RefCountBaseGC {
public:
    void* pVTable;              // +0x00
    char pad0[0x18];
    unsigned int RefCount;      // +0x20
private:
    void ReleaseInternal() const throw();
    friend class Vector3D_friend;
public:
    void callReleaseInternal() const throw() { ReleaseInternal(); }
};

class Traits {
public:
    char pad[0x80];
    VM* pVM;                    // +0x80
    void* Alloc() const throw();
};

namespace InstanceTraits {
class Traits : public Scaleform::GFx::AS3::Traits {
};
}

namespace Instances {
namespace fl {

class Object : public RefCountBaseGC<328> {
protected:
    Object(InstanceTraits::Traits& t) throw();
public:
    InstanceTraits::Traits* pTraits;   // +0x28
    char pad1[0x10];                    // +0x30..+0x3f
};

} // namespace fl
} // namespace Instances

template <class T>
class SPtr {
public:
    T* pObject;
};

namespace Instances {
namespace fl_geom {

class Vector3D : public Instances::fl::Object {
public:
    double x;   // +0x40
    double y;   // +0x48
    double z;   // +0x50
    double w;   // +0x58

    void add(SPtr<Vector3D>& result, Vector3D* v);
};

} // namespace fl_geom
} // namespace Instances

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

using namespace Scaleform::GFx::AS3;
using Scaleform::GFx::AS3::Instances::fl_geom::Vector3D;

// src: PC_PDB_2019 0x1423cc760
void Vector3D::add(SPtr<Vector3D>& result, Vector3D* v) throw()
{
    if (!v) {
        VM& vm = *pTraits->pVM;
        vm.ThrowUninitializedError(VM::Error(VM::eUninitializedVarError, vm));
        return;
    }

    InstanceTraits::Traits* traits = pTraits;
    void* mem = traits->Alloc();
    Vector3D* res;
    if (mem) {
        Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(mem, traits);
        *((void**)mem) = Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_vftable;
        res = (Vector3D*)mem;
        res->x = 0.0;
        res->y = 0.0;
        res->z = 0.0;
        res->w = 0.0;
    } else
        res = 0;

    res->x = x + v->x;
    res->y = y + v->y;
    res->z = z + v->z;

    if (res != result.pObject) {
        Vector3D* old = result.pObject;
        if (old) {
            if ((size_t)old & 1)
                result.pObject = (Vector3D*)((size_t)old - 1);
            else if ((old->RefCount & 0x3fffff) != 0) {
                --old->RefCount;
                old->callReleaseInternal();
            }
        }
        result.pObject = res;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_add

// @f4 0x1423cc890
namespace ns_Scaleform_GFx_AS3_Classes_fl_geom_Vector3D_angleBetween {
struct Vector3d {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    double x;
    double y;
    double z;
};

void Scaleform_GFx_AS3_Classes_fl_geom_Vector3D_angleBetween(void* unused, double* result, const Vector3d* a, const Vector3d* b)
{
    double ay = a->y;
    double ax = a->x;
    double az = a->z;
    double by = b->y;
    double bx = b->x;
    double bz = b->z;

    double dot = ay * by + ax * bx + az * bz;
    double lenA = sqrt(ay * ay + ax * ax + az * az);
    double lenB = sqrt(bx * bx + by * by + bz * bz);

    *result = acos(dot / (lenA * lenB));
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_geom_Vector3D_angleBetween

// @f4 0x1423cd3c0
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_bottomGet {
struct Record { unsigned char unknown[0x40]; double origin; double unknown2[2]; double extent; };

void Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_bottomGet(const Record* self, double* result)
{
    *result = self->origin + self->extent;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_bottomGet

// @f4 0x1423cd3d0
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_bottomRightGet_void {
void Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_bottomRightGet_AS3_Obj_Geom_All(void* apThis, void** apOut);

void** Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_bottomRightGet_void(void* apThis, void** apOut)
{
	*apOut = 0;
	Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_bottomRightGet_AS3_Obj_Geom_All(apThis, apOut);
	return apOut;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_bottomRightGet_void

// @f4 0x1423cd4b0
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_bottomRightSet {
struct EventPayload;
struct DisplayEvent
{
    EventPayload* payload;
    struct EventReference* reference;
};

struct EventReference
{
    void* vtable;
    void* movie;
    void* owner;
    uint32_t references;
};

struct MovieRoot;

struct MovieState
{
    void* stateSlots[16];
    MovieRoot* root;
};

struct PointerEvent
{
    uint64_t eventState[8];
    double x;
    double y;
};

struct DragHandler
{
    void* vtable;
    void* owner;
    void* callback;
    void* target;
    void* state;
    MovieState* movie;
    void* capture;
    void* dragTarget;
    double dragY;
    double dragX;
    double originX;
    double originY;

    void Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_bottomRightSet(void* sender, const PointerEvent* position);
};

DisplayEvent* Scaleform_GFx_AS3_VM_Error_ctor(DisplayEvent* event, unsigned eventId, MovieRoot* root);
void Scaleform_GFx_AS3_VM_ThrowTypeError(MovieRoot* root, DisplayEvent* event);
void Scaleform_GFx_ASStringNode_ReleaseNode(EventReference* reference);

void DragHandler::Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_bottomRightSet(void* sender, const PointerEvent* position)
{
    if (!position)
    {
        MovieRoot* root = movie->root;
        DisplayEvent event;
        Scaleform_GFx_AS3_VM_ThrowTypeError(root, Scaleform_GFx_AS3_VM_Error_ctor(&event, 0x3f1, root));
        EventReference* reference = event.reference;
        if (--reference->references == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(reference);
    }
    else
    {
        dragX = position->x - originX;
        dragY = position->y - originY;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_bottomRightSet

// @f4 0x1423cd530
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_bottomSet {
struct Record { unsigned char unknown[0x40]; double value; unsigned char gap[16]; double offset; };

void Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_bottomSet(Record* self, void*, double value)
{
    self->value = value - self->offset;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_bottomSet

// @f4 0x1423cd7e0
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Point_clone {
// src: reasoned name
struct Variant;

struct Value {
    int32_t type;
    uint32_t unk04;
    uint64_t data;
    double number;
    uint64_t unk18;
};
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Variant*);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Variant*);

static inline void ReleaseValue(Value* value, int bitsCopy)
{
    if ((bitsCopy & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)bitsCopy >> 9) & 1)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(reinterpret_cast<Variant*>(value));
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(reinterpret_cast<Variant*>(value));
    }
}

struct Inner {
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
    void* target;
};

struct Holder {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    Inner* inner;
    uint64_t unk30;
    uint64_t unk38;
    double x;
    double y;
};

extern "C" char string_2427;

void Scaleform_GFx_AS3_VM_constructBuiltinObject_AS3_All_2(void* obj, void* output, void* arg, const char* className, uint32_t count, Value* values);

void Scaleform_GFx_AS3_Instances_fl_geom_Point_clone(Holder* holder, void* arg)
{
    Value values[2];
    values[0].type = 4;
    values[0].data = 0;
    values[0].number = holder->x;
    values[1].type = 4;
    values[1].data = 0;
    values[1].number = holder->y;

    void* result;
    Scaleform_GFx_AS3_VM_constructBuiltinObject_AS3_All_2(holder->inner->target, &result, arg, &string_2427, 2, values);

    Value* p = values + 2;
    for (int i = 1; i >= 0; --i) {
        p -= 1;
        ReleaseValue(p, p->type);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Point_clone

// @f4 0x1423cdac0
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_ColorTransform_colorGet {
namespace Scaleform {
typedef unsigned long UInt32;
namespace GFx {

namespace AS3 {

namespace Instances {
namespace fl_geom {

class ColorTransform
{
public:
    void colorGet(UInt32& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    double alphaMultiplier;
    double alphaOffset;
    double blueMultiplier;
    double blueOffset;
    double greenMultiplier;
    double greenOffset;
    double redMultiplier;
    double redOffset;
};

// src: STRING "color" (property getter of the ActionScript class flash.geom.ColorTransform)
void ColorTransform::colorGet(UInt32& result)
{
    result = (static_cast<uint8_t>(redOffset) << 16) | (static_cast<uint8_t>(greenOffset) << 8) | static_cast<uint8_t>(blueOffset);
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_ColorTransform_colorGet

// @f4 0x1423cdaf0
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_ColorTransform_colorSet {
namespace Scaleform {
typedef unsigned long UInt32;
namespace GFx {

namespace AS3 {

class Value;

namespace Instances {
namespace fl_geom {

class ColorTransform
{
public:
    void colorSet(const Value& result, UInt32 value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    double alphaMultiplier;
    double alphaOffset;
    double blueMultiplier;
    double blueOffset;
    double greenMultiplier;
    double greenOffset;
    double redMultiplier;
    double redOffset;
};

// src: STRING "color" (property setter of the ActionScript class flash.geom.ColorTransform)
void ColorTransform::colorSet(const Value&, UInt32 value)
{
    redMultiplier = greenMultiplier = blueMultiplier = 0.0;
    redOffset = static_cast<float>((value >> 16) & 0xFF);
    greenOffset = static_cast<float>((value >> 8) & 0xFF);
    blueOffset = static_cast<float>(value & 0xFF);
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_ColorTransform_colorSet

// @f4 0x1423cdb50
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Transform_colorTransformGet_void {
void Scaleform_GFx_AS3_Instances_fl_geom_Transform_colorTransformGet_AS3_Obj_Geom_All(void* apThis, void** apOut);

void** Scaleform_GFx_AS3_Instances_fl_geom_Transform_colorTransformGet_void(void* apThis, void** apOut)
{
	*apOut = 0;
	Scaleform_GFx_AS3_Instances_fl_geom_Transform_colorTransformGet_AS3_Obj_Geom_All(apThis, apOut);
	return apOut;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Transform_colorTransformGet_void

// @f4 0x1423ce080
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_ColorTransform_concat {
namespace Scaleform {
namespace GFx {

namespace AS3 {

class Value;

namespace Instances {
namespace fl_geom {

class ColorTransform
{
public:
    void concat(const Value& result, fl_geom::ColorTransform* second);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    double alphaMultiplier;
    double alphaOffset;
    double blueMultiplier;
    double blueOffset;
    double greenMultiplier;
    double greenOffset;
    double redMultiplier;
    double redOffset;
};

// src: STRING "concat" (method of the ActionScript class flash.geom.ColorTransform)
void ColorTransform::concat(const Value&, fl_geom::ColorTransform* second)
{
    redOffset += redMultiplier * second->redOffset;
    blueOffset += blueMultiplier * second->blueOffset;
    greenOffset += greenMultiplier * second->greenOffset;
    alphaOffset += alphaMultiplier * second->alphaOffset;
    redMultiplier *= second->redMultiplier;
    greenMultiplier *= second->greenMultiplier;
    blueMultiplier *= second->blueMultiplier;
    alphaMultiplier *= second->alphaMultiplier;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_ColorTransform_concat

// @f4 0x1423ce290
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Transform_concatenatedColorTransformGet_void {
void Scaleform_GFx_AS3_Instances_fl_geom_Transform_concatenatedColorTransformGet_AS3_Obj_Geom_All(void* apThis, void** apOut);

void** Scaleform_GFx_AS3_Instances_fl_geom_Transform_concatenatedColorTransformGet_void(void* apThis, void** apOut)
{
	*apOut = 0;
	Scaleform_GFx_AS3_Instances_fl_geom_Transform_concatenatedColorTransformGet_AS3_Obj_Geom_All(apThis, apOut);
	return apOut;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Transform_concatenatedColorTransformGet_void

// @f4 0x1423ce6d0
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Transform_concatenatedMatrixGet_void {
void Scaleform_GFx_AS3_Instances_fl_geom_Transform_concatenatedMatrixGet_AS3_Obj_Geom_All(void* apThis, void** apOut);

void** Scaleform_GFx_AS3_Instances_fl_geom_Transform_concatenatedMatrixGet_void(void* apThis, void** apOut)
{
	*apOut = 0;
	Scaleform_GFx_AS3_Instances_fl_geom_Transform_concatenatedMatrixGet_AS3_Obj_Geom_All(apThis, apOut);
	return apOut;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Transform_concatenatedMatrixGet_void

// @f4 0x1423cea70
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_contains {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    double m40; // +0x40
    double m48; // +0x48
    double m50; // +0x50
    double m58; // +0x58
};

struct Object2
{
    unsigned char m0; // +0x0
};


void Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_contains(Object* apArg1, Object2* apArg2, double apArg3, double apArg4)
{
    if ((apArg1->m50 + apArg1->m48) > apArg3)
    {
        if (apArg3 >= apArg1->m50)
        {
            if ((apArg1->m58 + apArg1->m40) > apArg4)
            {
                if (apArg4 >= apArg1->m58)
                {
                    apArg2->m0 = 1;
                    return;
                }
            }
        }
    }
    apArg2->m0 = 0;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_contains

// @f4 0x1423ceab0
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_containsPoint {
// src: PC_PDB_2019 0x1423ceab0
namespace Scaleform { namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode();
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    int RefCount; // 0x18
};

class ASString
{
public:
    ~ASString() { pNode->Release(); }
    ASStringNode* pNode;
};

namespace AS3 {

class VM
{
public:
    enum ErrorID { eNullPointerError = 1009 };
    class Error
    {
    public:
        Error(ErrorID id, VM& vm);
        int ID;
        ASString Message;
    };
    void ThrowUninitializedError(const Error& e) throw();
};

class Traits
{
public:
    char pad[0x80];
    VM* pVM; // +0x80
    VM& GetVM() const { return *pVM; }
};

namespace Instances { namespace fl {
class Object
{
public:
    virtual ~Object();
    char pad08[0x20];
    Traits* pTraits; // +0x28
    char pad30[0x10];
    Traits& GetTraits() const { return *pTraits; }
    VM& GetVM() const { return GetTraits().GetVM(); }
};
} }

namespace Instances { namespace fl_geom {

class Point : public fl::Object
{
public:
    double x; // +0x40
    double y; // +0x48
};

class Rectangle : public fl::Object
{
public:
    double height; // +0x40
    double width;  // +0x48
    double x;      // +0x50
    double y;      // +0x58
    void equals(bool& result, Rectangle* toCompare);
    void containsPoint(bool& result, Point* point);
};

void Rectangle::containsPoint(bool& result, Point* point)
{
    if (!point)
    {
        VM& vm = GetVM();
        vm.ThrowUninitializedError(VM::Error(VM::eNullPointerError, vm));
        return;
    }
    const double px = point->x;
    const double py = point->y;
    result = x + width > px && px >= x && y + height > py && py >= y;
}

} }

} } }
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_containsPoint

// @f4 0x1423cec60
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix_createBox {
namespace Scaleform {
namespace Render {

template<class T>
class Matrix2x4 {
public:
    T M[2][4];

    Matrix2x4(T v0, T v1, T v2, T v3, T v4, T v5) {
        M[0][2] = 0.0;
        M[1][2] = 0.0;
        M[0][0] = v0;
        M[1][0] = v1;
        M[0][1] = v2;
        M[1][1] = v3;
        M[0][3] = v4;
        M[1][3] = v5;
    }

    Matrix2x4& AppendRotation(T radians) throw();

    Matrix2x4& AppendScaling(T sx, T sy) {
        M[0][0] *= sx;
        M[0][1] *= sx;
        M[0][3] *= sx;
        M[1][0] *= sy;
        M[1][1] *= sy;
        M[1][3] *= sy;
        return *this;
    }

    Matrix2x4& AppendTranslation(T dx, T dy) {
        M[0][3] += dx;
        M[1][3] += dy;
        return *this;
    }
};

}

namespace GFx {
namespace AS3 {

struct Matrix {
    char pad00[0x40];
    double a;  // +0x40
    double b;  // +0x48
    double c;  // +0x50
    double d;  // +0x58
    double tx; // +0x60
    double ty; // +0x68

    void createBox(void* result, double scaleX, double scaleY, double rotation, double tx_, double ty_);
};

void Matrix::createBox(void* result, double scaleX, double scaleY, double rotation, double tx_, double ty_) {
    Render::Matrix2x4<double> m(a, b, c, d, tx, ty);
    m.AppendRotation(rotation);
    m.AppendScaling(scaleX, scaleY);
    m.AppendTranslation(tx_, ty_);
    a = m.M[0][0];
    b = m.M[1][0];
    c = m.M[0][1];
    d = m.M[1][1];
    tx = m.M[0][3];
    ty = m.M[1][3];
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix_createBox

// @f4 0x1423ced60
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix_createGradientBox {
namespace Scaleform
{
    namespace Render
    {
        template <class T>
        class Matrix2x4
        {
        public:
            Matrix2x4() { SetIdentity(); }

            void SetIdentity()
            {
                M[0][0] = 1;
                M[0][1] = 0;
                M[0][2] = 0;
                M[0][3] = 0;
                M[1][0] = 0;
                M[1][1] = 1;
                M[1][2] = 0;
                M[1][3] = 0;
            }

            Matrix2x4& AppendRotation(T radians);

            Matrix2x4& AppendScaling(T sx, T sy)
            {
                M[0][0] *= sx;
                M[0][1] *= sx;
                M[0][2] *= sx;
                M[0][3] *= sx;
                M[1][0] *= sy;
                M[1][1] *= sy;
                M[1][2] *= sy;
                M[1][3] *= sy;
                return *this;
            }

            Matrix2x4& AppendTranslation(T tx, T ty)
            {
                M[0][3] += tx;
                M[1][3] += ty;
                return *this;
            }

            __declspec(align(16)) T M[2][4];
        };
    }

    namespace GFx
    {
        namespace AS3
        {
            class Value;

            namespace Instances
            {
                namespace fl
                {
                    class Object
                    {
                    public:
                        virtual ~Object();

                        void* unk08[7];
                    };
                }

                namespace fl_geom
                {
                    class Matrix : public fl::Object
                    {
                    public:
                        void createGradientBox(const Value& result, double width, double height, double rotation, double tx, double ty);

                        void SetMatrix(const Render::Matrix2x4<double>& m)
                        {
                            a = m.M[0][0];
                            b = m.M[1][0];
                            c = m.M[0][1];
                            d = m.M[1][1];
                            this->tx = m.M[0][3];
                            this->ty = m.M[1][3];
                        }

                        double a;
                        double b;
                        double c;
                        double d;
                        double tx;
                        double ty;
                    };

                    // src: PC_PDB_2019 0x1423ced60
                    void Matrix::createGradientBox(const Value& result, double width, double height, double rotation, double tx, double ty)
                    {
                        float w = (float)width;
                        float h = (float)height;
                        Render::Matrix2x4<double> m;
                        m.AppendRotation((float)rotation);
                        m.AppendScaling(w * 0.0006103515625f, h * 0.0006103515625f);
                        m.AppendTranslation((float)tx + w * 0.5f, (float)ty + h * 0.5f);
                        SetMatrix(m);
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix_createGradientBox

// @f4 0x1423ceed0
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_crossProduct {
namespace Scaleform {
namespace GFx {

class ASStringNode {
public:
    void ReleaseNode() throw();
    uint8_t pad[0x18];
    int RefCount;
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
};

class ASString {
public:
    ~ASString() throw() { pNode->Release(); }
    ASStringNode* pNode;
};

namespace AS3 {

class VM;

template <unsigned N> class RefCountBaseGC {
private:
    void ReleaseInternal() const throw();
public:
    void Release() throw()
    {
        if (RefCount & 0x3fffff) {
            --RefCount;
            ReleaseInternal();
        }
    }
    virtual ~RefCountBaseGC();
    uint8_t pad[0x18];
    mutable uint32_t RefCount;
    uint32_t pad2;
};

class Traits {
public:
    void* Alloc() const throw();
    uint8_t pad[0x80];
    VM* pVM;
};

namespace InstanceTraits {
class Traits : public AS3::Traits {};
}

class VM {
public:
    enum ErrorID {
        eConvertNullToObjectError = 0x3f1
    };
    class Error {
    public:
        Error(ErrorID id, VM& vm) throw();
        int ID;
        ASString Message;
    };
    void ThrowUninitializedError(const Error& e) throw();
};

namespace Instances { namespace fl {

class Object : public RefCountBaseGC<328> {
public:
    Object(InstanceTraits::Traits& t) throw();
    InstanceTraits::Traits* pTraits;
    uint8_t pad3[0x40 - 0x30];
    VM& GetVM() const { return *pTraits->pVM; }
};

} }

template <class T> class Pickable {
public:
    T* pObject;
    Pickable(T* p) throw()
    {
        if (p)
            pObject = p;
        else
            pObject = 0;
    }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }
};

template <class T> class SPtr {
public:
    void Release()
    {
        if ((uintptr_t)pObject & 1)
            pObject = (T*)((char*)pObject - 1);
        else
            pObject->Release();
    }
    void SetPtr(T* p)
    {
        if (p != pObject) {
            if (pObject)
                Release();
            pObject = p;
        }
    }
    T* pObject;
};

namespace Instances { namespace fl_geom {

class Vector3D : public fl::Object {
public:
    virtual ~Vector3D();
    Vector3D(InstanceTraits::Traits& t) throw() : fl::Object(t), x(0), y(0), z(0), w(0) {}
    void crossProduct(SPtr<Vector3D>& result, Vector3D* v) throw();
    double x, y, z, w;
};

extern "C" void Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(void* obj, const InstanceTraits::Traits& t) throw();
extern const void* const Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_vftable[];

// src: PC_PDB_2019 0x1423ceed0
void Vector3D::crossProduct(SPtr<Vector3D>& result, Vector3D* v) throw()
{
    if (!v)
        return (GetVM().ThrowUninitializedError(VM::Error(VM::eConvertNullToObjectError, GetVM())));

    InstanceTraits::Traits& tr = *pTraits;
    Pickable<Vector3D> r = (Vector3D*)tr.Alloc();
    if (r.pObject) {
        Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(r.pObject, tr);
        *(const void**&)r.pObject = Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_vftable;
        r->x = 0;
        r->y = 0;
        r->z = 0;
        r->w = 0;
    }

    double tx = (y * v->z - z * v->y);
    double ty = (z * v->x - x * v->z);
    double tz = (x * v->y - y * v->x);

    r->x = tx;
    r->y = ty;
    r->z = tz;

    result.SetPtr(r.pObject);
}

} } } } }
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_crossProduct

// @f4 0x1423cf090
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_decompose_AS3_Obj_Geom_All {
struct RefObj {
    char pad[0x18];
    int refCount;
};

struct Status {
    int code;
    RefObj* obj;
};

struct Source {
    char pad[0x28];
    void* ptr;
};

struct Holder {
    char pad[0x80];
    void* obj;
};

Status* Scaleform_GFx_AS3_VM_Error_ctor(Status* out, int code, void* obj);
void Scaleform_GFx_AS3_VM_ThrowError(void* a, Status* b);
void Scaleform_GFx_ASStringNode_ReleaseNode(RefObj* obj);

void Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_decompose_AS3_Obj_Geom_All(Source* src) {
    Status st;
    void* o = ((Holder*)src->ptr)->obj;
    Scaleform_GFx_AS3_VM_ThrowError(o, Scaleform_GFx_AS3_VM_Error_ctor(&st, 1001, o));
    RefObj* obj = st.obj;
    if (--obj->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(obj);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_decompose_AS3_Obj_Geom_All

// @f4 0x1423cf0e0
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_decrementBy {
struct Vec3 {
    double x;
    double y;
    double z;
};

struct Obj {
    uint8_t unk00[0x28];
    void* unk28;
    uint8_t unk30[0x10];
    Vec3 position;
};

struct Ref {
    uint8_t unk00[0x18];
    int refCount;
};

struct Holder {
    uint8_t unk00[8];
    Ref* ref;
};

void* Scaleform_GFx_AS3_VM_Error_ctor(void* out, int type, void* arg);
void Scaleform_GFx_AS3_VM_ThrowTypeError(void* arg, void* result);
void Scaleform_GFx_ASStringNode_ReleaseNode(Ref* ref);

void Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_decrementBy(Obj* obj, void* unused, Obj* other)
{
    if (other == 0)
    {
        void* inner = *(void**)((uint8_t*)obj->unk28 + 0x80);
        Holder holder;
        void* result = Scaleform_GFx_AS3_VM_Error_ctor(&holder, 0x3f1, inner);
        Scaleform_GFx_AS3_VM_ThrowTypeError(inner, result);
        Ref* ref = holder.ref;
        if (--ref->refCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(ref);
    }
    else
    {
        obj->position.x -= other->position.x;
        obj->position.y -= other->position.y;
        obj->position.z -= other->position.z;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_decrementBy

// @f4 0x1423cf170
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix_deltaTransformPoint_Scaleform_GFx_AS3_Instances_fl_geom_Point {
void Scaleform_GFx_AS3_Instances_fl_geom_Matrix_deltaTransformPoint_AS3_Obj_Geom_All(void* apThis, void** apOut);

void** Scaleform_GFx_AS3_Instances_fl_geom_Matrix_deltaTransformPoint_Scaleform_GFx_AS3_Instances_fl_geom_Point(void* apThis, void** apOut)
{
	*apOut = 0;
	Scaleform_GFx_AS3_Instances_fl_geom_Matrix_deltaTransformPoint_AS3_Obj_Geom_All(apThis, apOut);
	return apOut;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix_deltaTransformPoint_Scaleform_GFx_AS3_Instances_fl_geom_Point

// @f4 0x1423cf2c0
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_deltaTransformVector_Scaleform_GFx_AS3_Instances_fl_geom_Vector3D {
void Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_deltaTransformVector_AS3_Obj_Geom_All(void* apThis, void** apOut);

void** Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_deltaTransformVector_Scaleform_GFx_AS3_Instances_fl_geom_Vector3D(void* apThis, void** apOut)
{
	*apOut = 0;
	Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_deltaTransformVector_AS3_Obj_Geom_All(apThis, apOut);
	return apOut;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_deltaTransformVector_Scaleform_GFx_AS3_Instances_fl_geom_Vector3D

// @f4 0x1423cf2e0
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_deltaTransformVector_AS3_Obj_Geom_All {
extern const void* const Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_vftable[];

namespace Scaleform
{
namespace Render
{
// src: PC_PDB_2019 0x1423cbfe0
template <class T>
class Point3
{
public:
    Point3() {}
    template <class V> explicit Point3(const V& o) : x(o.x), y(o.y), z(o.z) {}
    Point3(T x, T y, T z) : x(x), y(y), z(z) {}
    T x, y, z;
};

// src: PC_PDB_2019 0x1423cbfe0
template <class T>
class Matrix4x4
{
public:

    Matrix4x4(const Matrix4x4& mat) { Set(&mat.M[0][0], 16); }
    void Set(const T* pVals, int count) { memcpy(M, pVals, count * sizeof(T)); }
    void SetTranslation(const Point3<T>& p) { M[0][3] = p.x; M[1][3] = p.y; M[2][3] = p.z; }
    T& Tx() { return M[0][3]; }
    T& Ty() { return M[1][3]; }
    T& Tz() { return M[2][3]; }

    Point3<T> Transform(const Point3<T>& point) const
    {
        const T x = M[0][0] * point.x + M[0][1] * point.y + M[0][2] * point.z + M[0][3];
        const T y = M[1][0] * point.x + M[1][1] * point.y + M[1][2] * point.z + M[1][3];
        const T z = M[2][0] * point.x + M[2][1] * point.y + M[2][2] * point.z + M[2][3];
        return Point3<T>(x, y, z);
    }

    T M[4][4];
};
}

namespace GFx
{
class DisplayObject;

// src: PC_PDB_2019 0x1421aca00
struct ASStringNode
{
    const char* pData;
    void* pManager;
    ASStringNode* pLower;
    unsigned refCount;

    void ReleaseNode();
};

struct ASString
{
    ASStringNode* pNode;

    ~ASString()
    {
        ASStringNode* node = pNode;
        if (--node->refCount == 0)
            node->ReleaseNode();
    }
};

namespace AS3
{
// src: PC_PDB_2019 0x1420d8800
class VM
{
public:
    enum ErrorID
    {
        NullPointerError = 1009
    };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm);

    private:
        ErrorID id;
        ASString message;
    };

    void ThrowUninitializedError(const Error& error) throw();
};

// src: PC_PDB_2019 0x142080150
class Traits
{
public:
    void* Alloc() const;

    const void* vftable;
    void* pMemoryHeap;
    void* pAllocator;
    void* pCollector;
    unsigned refCount;
    unsigned flags;
    void* pParent;
    void* pConstructor;
    void* pNamespace;
    void* pTypeInfo;
    void* pBindings;
    void* pSlots;
    void* pSlotNames;
    void* pVTable;
    void* pInterfaces;
    void* pDomain;
    void* pScope;
    VM* pVM;
};

namespace InstanceTraits
{
class Traits : public AS3::Traits
{};
}

// src: PC_PDB_2019 0x1420c6790
template <int Stat>
class RefCountBaseGC
{
public:
    void Release() const
    {
        if (refCount & 0x3fffff)
        {
            --refCount;
            ReleaseInternal();
        }
    }

protected:
    const void* vftable;
    void* pNext;
    void* pPrev;
    void* pCollector;
    mutable unsigned refCount;

private:
    void ReleaseInternal() const;
};

// src: PC_PDB_2019 0x1423cf2e0
template <class T>
class SPtr
{
public:
    void Pick(T* object)
    {
        if (object != pObject)
        {
            if (pObject)
            {
                uintptr_t tagged = reinterpret_cast<uintptr_t>(pObject);
                if (tagged & 1)
                    pObject = reinterpret_cast<T*>(tagged - 1);
                else
                    pObject->Release();
            }
            pObject = object;
        }
    }

private:
    T* pObject;
};

namespace Instances
{
namespace fl
{
// src: PC_PDB_2019 0x142166f40
class Object : public RefCountBaseGC<328>
{
protected:
    explicit Object(InstanceTraits::Traits& traits) throw();

public:
    InstanceTraits::Traits* pTraits;
    void* pPrototype;
    void* pDynamicSlots;
};
}

namespace fl_geom
{
// src: PC_PDB_2019 0x1423cf2e0
class Vector3D : public fl::Object
{
public:
    explicit Vector3D(InstanceTraits::Traits& traits) throw()
        : Object(traits)
    {
        vftable = Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_vftable;
        x = 0.0;
        y = 0.0;
        z = 0.0;
        w = 0.0;
    }

    double x;
    double y;
    double z;
    double w;
};

// src: PC_PDB_2019 0x1423cf2e0
class Matrix3D : public fl::Object
{
public:
    void deltaTransformVector(SPtr<Vector3D>& result, Vector3D* v);

private:
    Render::Matrix4x4<double> mat4;
    DisplayObject* pDispObj;
};

// src: PC_PDB_2019 0x1423cf2e0
void Matrix3D::deltaTransformVector(SPtr<Vector3D>& result, Vector3D* v)
{
    if (!v)
    {
        VM& vm = *pTraits->pVM;
        vm.ThrowUninitializedError(VM::Error(VM::NullPointerError, vm));
        return;
    }

    Render::Point3<double> vp; vp.x = v->x; vp.y = v->y; vp.z = v->z;
    Render::Matrix4x4<double> mat4NoTrans = mat4;
    mat4NoTrans.Tx() = mat4NoTrans.Ty() = mat4NoTrans.Tz() = 0.0;
    const Render::Point3<double> point = mat4NoTrans.Transform(vp);

    InstanceTraits::Traits& traits = *v->pTraits;
    Vector3D* transformed = new (traits.Alloc()) Vector3D(traits);
    transformed->x = point.x;
    transformed->y = point.y;
    transformed->z = point.z;
    result.Pick(transformed);
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_deltaTransformVector_AS3_Obj_Geom_All

// @f4 0x1423cf550
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_determinantGet {
struct Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_determinantGet_Part
{
    uint8_t data[8];
};

double Scaleform_Render_Matrix4x4_double_GetDeterminant(Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_determinantGet_Part* part);

// Reasoned: writes the value of the part at 0x40.
struct Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_determinantGet_Owner
{
    void Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_determinantGet(double* out);

    uint8_t            unk00[0x40];
    Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_determinantGet_Part part; // 0x40
};

void Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_determinantGet_Owner::Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_determinantGet(double* out)
{
    *out = Scaleform_Render_Matrix4x4_double_GetDeterminant(&part);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_determinantGet

// @f4 0x1423cf570
namespace ns_Scaleform_GFx_AS3_Classes_fl_geom_Point_distance {
struct Point
{
    uint8_t unk00[0x40];
    double  x; // 0x40
    double  y; // 0x48
};

struct Object
{
    void Scaleform_GFx_AS3_Classes_fl_geom_Point_distance(double* distance, const Point* a, const Point* b);
};

void Object::Scaleform_GFx_AS3_Classes_fl_geom_Point_distance(double* distance, const Point* a, const Point* b)
{
    double dy = a->y - b->y;
    double dx = a->x - b->x;
    *distance = sqrt(dx * dx + dy * dy);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_geom_Point_distance

// @f4 0x1423cf5b0
namespace ns_Scaleform_GFx_AS3_Classes_fl_geom_Vector3D_distance {
// Writes the distance between the double-precision positions (+40) of two points to the result.

struct DoublePoint
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	uint64_t unk30;  // 30
	uint64_t unk38;  // 38
	double x;        // 40
	double y;        // 48
	double z;        // 50
};

struct PointMath
{
	void Scaleform_GFx_AS3_Classes_fl_geom_Vector3D_distance(double* a_result, const DoublePoint* a_first, const DoublePoint* a_second);
};

void PointMath::Scaleform_GFx_AS3_Classes_fl_geom_Vector3D_distance(double* a_result, const DoublePoint* a_first, const DoublePoint* a_second)
{
	double dy = a_first->y - a_second->y;
	double dx = a_first->x - a_second->x;
	double dz = a_first->z - a_second->z;
	*a_result = sqrt(dx * dx + dy * dy + dz * dz);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_geom_Vector3D_distance

// @f4 0x1423cf600
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_dotProduct {
// Scaleform::GFx::AS3::Instances::fl_geom::Vector3D::dotProduct  // src: PDB 1.10.155

struct ASStringNode
{
	char pad[0x18];
	int RefCount;
};

struct ErrorMessage
{
	ASStringNode* pNode;
};

struct VMError
{
	int ID;
	char pad[4];
	ErrorMessage Message;
};

struct Traits
{
	char pad[0x80];
	void* pVM;
};

extern "C" {
VMError* Scaleform_GFx_AS3_VM_Error_ctor(VMError* error, int id, void* pVM);
void Scaleform_GFx_AS3_VM_ThrowTypeError(void* pVM, VMError* error);
void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* pNode);
}

struct Vector3D_1423cf600
{
	char pad[0x28];
	Traits* pTraits;
	char pad2[0x10];
	double x;
	double y;
	double z;

	void dotProduct(double* result, Vector3D_1423cf600* a);
};

void Vector3D_1423cf600::dotProduct(double* result, Vector3D_1423cf600* a)
{
	if (!a)
	{
		void* pVM = pTraits->pVM;
		VMError error;
		VMError* errorPtr = Scaleform_GFx_AS3_VM_Error_ctor(&error, 0x3f1, pVM);
		Scaleform_GFx_AS3_VM_ThrowTypeError(pVM, errorPtr);
		ASStringNode* pNode = error.Message.pNode;
		if (--pNode->RefCount == 0)
			Scaleform_GFx_ASStringNode_ReleaseNode(pNode);
		return;
	}
	*result = a->y * y + a->x * x + a->z * z;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_dotProduct

// @f4 0x1423cf690
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Point_equals {
struct Scaleform_GFx_AS3_Instances_fl_geom_Point_equals_Shared {
    char unknown0[0x18];
    int32_t count;
};

struct Scaleform_GFx_AS3_Instances_fl_geom_Point_equals_Message {
    void* unknown0;
    Scaleform_GFx_AS3_Instances_fl_geom_Point_equals_Shared* data;
};

struct Scaleform_GFx_AS3_Instances_fl_geom_Point_equals_Machine;

struct Scaleform_GFx_AS3_Instances_fl_geom_Point_equals_Context {
    char unknown0[0x80];
    Scaleform_GFx_AS3_Instances_fl_geom_Point_equals_Machine* machine;
};

struct Scaleform_GFx_AS3_Instances_fl_geom_Point_equals_Value {
    char unknown0[0x28];
    Scaleform_GFx_AS3_Instances_fl_geom_Point_equals_Context* context;
    char unknown30[0x10];
    double first;
    double second;

    void Scaleform_GFx_AS3_Instances_fl_geom_Point_equals(bool* result, Scaleform_GFx_AS3_Instances_fl_geom_Point_equals_Value* other);
};

void* Scaleform_GFx_AS3_VM_Error_ctor(Scaleform_GFx_AS3_Instances_fl_geom_Point_equals_Message* message, uint32_t code, Scaleform_GFx_AS3_Instances_fl_geom_Point_equals_Machine* machine);
void Scaleform_GFx_AS3_VM_ThrowTypeError(Scaleform_GFx_AS3_Instances_fl_geom_Point_equals_Machine* machine, void* error);
void Scaleform_GFx_ASStringNode_ReleaseNode(Scaleform_GFx_AS3_Instances_fl_geom_Point_equals_Shared* data);

// Compares the two values into the result flag; a missing other value raises the script error 0x3f1 instead.
void Scaleform_GFx_AS3_Instances_fl_geom_Point_equals_Value::Scaleform_GFx_AS3_Instances_fl_geom_Point_equals(bool* result, Scaleform_GFx_AS3_Instances_fl_geom_Point_equals_Value* other)
{
    if (!other) {
        Scaleform_GFx_AS3_Instances_fl_geom_Point_equals_Machine* machine = context->machine;
        Scaleform_GFx_AS3_Instances_fl_geom_Point_equals_Message message;
        Scaleform_GFx_AS3_VM_ThrowTypeError(machine, Scaleform_GFx_AS3_VM_Error_ctor(&message, 0x3f1, machine));
        Scaleform_GFx_AS3_Instances_fl_geom_Point_equals_Shared* data = message.data;
        if (--data->count == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(data);
        }
        return;
    }
    *result = first == other->first && second == other->second;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Point_equals

// @f4 0x1423cf720
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_equals {
// src: PC_PDB_2019 0x1423cf720
namespace Scaleform { namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode();
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    int RefCount; // 0x18
};

class ASString
{
public:
    ~ASString() { pNode->Release(); }
    ASStringNode* pNode;
};

namespace AS3 {

class VM
{
public:
    enum ErrorID { eNullPointerError = 1009 };
    class Error
    {
    public:
        Error(ErrorID id, VM& vm);
        int ID;
        ASString Message;
    };
    void ThrowUninitializedError(const Error& e) throw();
};

class Traits
{
public:
    char pad[0x80];
    VM* pVM; // +0x80
    VM& GetVM() const { return *pVM; }
};

namespace Instances { namespace fl {
class Object
{
public:
    virtual ~Object();
    char pad08[0x20];
    Traits* pTraits; // +0x28
    char pad30[0x10];
    Traits& GetTraits() const { return *pTraits; }
    VM& GetVM() const { return GetTraits().GetVM(); }
};
} }

namespace Instances { namespace fl_geom {

class Point : public fl::Object
{
public:
    double x; // +0x40
    double y; // +0x48
};

class Rectangle : public fl::Object
{
public:
    double height; // +0x40
    double width;  // +0x48
    double x;      // +0x50
    double y;      // +0x58
    void equals(bool& result, Rectangle* toCompare);
    void containsPoint(bool& result, Point* point);
};

void Rectangle::equals(bool& result, Rectangle* toCompare)
{
    if (!toCompare)
    {
        VM& vm = GetVM();
        vm.ThrowUninitializedError(VM::Error(VM::eNullPointerError, vm));
        return;
    }
    result = x == toCompare->x && y == toCompare->y && width == toCompare->width && height == toCompare->height;
}

} }

} } }
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_equals

// @f4 0x1423cf870
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_PerspectiveProjection_fieldOfViewGet {
struct Record
{
    unsigned char unknown[0x50];
    unsigned __int64 value;
};

void Scaleform_GFx_AS3_Instances_fl_geom_PerspectiveProjection_fieldOfViewGet(const Record* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_PerspectiveProjection_fieldOfViewGet

// @f4 0x1423cf960
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_PerspectiveProjection_focalLengthGet {
struct Record
{
    unsigned char unknown[0x48];
    unsigned __int64 value;
};

void Scaleform_GFx_AS3_Instances_fl_geom_PerspectiveProjection_focalLengthGet(const Record* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_PerspectiveProjection_focalLengthGet

// @f4 0x1423cfa30
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Transform_getRelativeMatrix3D_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject {
void Scaleform_GFx_AS3_Instances_fl_geom_Transform_getRelativeMatrix3D_AS3_Obj_Geom_All(void* apThis, void** apOut);

void** Scaleform_GFx_AS3_Instances_fl_geom_Transform_getRelativeMatrix3D_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject(void* apThis, void** apOut)
{
	*apOut = 0;
	Scaleform_GFx_AS3_Instances_fl_geom_Transform_getRelativeMatrix3D_AS3_Obj_Geom_All(apThis, apOut);
	return apOut;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Transform_getRelativeMatrix3D_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject

// @f4 0x1423cfed0
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix_identity {
namespace Scaleform {
namespace GFx {

namespace AS3 {

class Value;

namespace Instances {
namespace fl_geom {

class Matrix
{
public:
    void identity(const Value& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    double a;
    double b;
    double c;
    double d;
    double tx;
    double ty;
};

// src: STRING "identity" (method of the ActionScript class flash.geom.Matrix)
void Matrix::identity(const Value&)
{
    a = 1.0;
    b = 0.0;
    c = 0.0;
    d = 1.0;
    tx = 0.0;
    ty = 0.0;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix_identity

// @f4 0x1423cff90
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_inflate {
namespace Scaleform {
namespace GFx {

namespace AS3 {

class Value;

namespace Instances {
namespace fl_geom {

class Rectangle
{
public:
    void inflate(const Value& result, double dx, double dy);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    double height;
    double width;
    double x;
    double y;
};

// src: STRING "inflate" (method of the ActionScript class flash.geom.Rectangle)
void Rectangle::inflate(const Value&, double dx, double dy)
{
    x -= dx;
    width += dx * 2.0;
    y -= dy;
    height += dy * 2.0;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_inflate

// @f4 0x1423cffe0
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_inflatePoint {
// src: reasoned name for the two incoming coordinate adjustments.
struct CoordinateUpdate {
    uintptr_t unknown00;
    uintptr_t unknown08;
    uintptr_t unknown10;
    uintptr_t unknown18;
    uintptr_t unknown20;
    uintptr_t unknown28;
    uintptr_t unknown30;
    uintptr_t unknown38;
    double horizontal;
    double vertical;
};

struct UpdateReceiver;

// src: reasoned name for the object that provides the message receiver.
struct UpdateContext {
    uintptr_t unknown00;
    uintptr_t unknown08;
    uintptr_t unknown10;
    uintptr_t unknown18;
    uintptr_t unknown20;
    uintptr_t unknown28;
    uintptr_t unknown30;
    uintptr_t unknown38;
    uintptr_t unknown40;
    uintptr_t unknown48;
    uintptr_t unknown50;
    uintptr_t unknown58;
    uintptr_t unknown60;
    uintptr_t unknown68;
    uintptr_t unknown70;
    uintptr_t unknown78;
    UpdateReceiver* receiver;
};

// src: reasoned name for the state holding the coordinates and offsets.
struct CoordinateState {
    uintptr_t unknown00;
    uintptr_t unknown08;
    uintptr_t unknown10;
    uintptr_t unknown18;
    uintptr_t unknown20;
    UpdateContext* context;
    uintptr_t unknown30;
    uintptr_t unknown38;
    double verticalOffset;
    double horizontalOffset;
    double horizontalRemaining;
    double verticalRemaining;
};

// src: reasoned name for the reference-counted message data.
struct UpdateReference {
    uintptr_t unknown00;
    uintptr_t unknown08;
    uintptr_t unknown10;
    int32_t refCount;
};

// src: reasoned name for the message passed to the receiver.
struct UpdateMessage {
    void* payload;
    UpdateReference* reference;
};

UpdateMessage* Scaleform_GFx_AS3_VM_Error_ctor(UpdateMessage* message, int32_t id, UpdateReceiver* receiver);
void Scaleform_GFx_AS3_VM_ThrowTypeError(UpdateReceiver* receiver, const UpdateMessage* message);
void Scaleform_GFx_ASStringNode_ReleaseNode(UpdateReference* reference);

// src: reasoned name based on the paired coordinate adjustments.
void ApplyCoordinateUpdate(CoordinateState* state, void*, const CoordinateUpdate* update)
{
    if (!update)
    {
        UpdateReceiver* receiver = state->context->receiver;
        UpdateMessage message;
        Scaleform_GFx_AS3_VM_ThrowTypeError(receiver, Scaleform_GFx_AS3_VM_Error_ctor(&message, 1009, receiver));
        UpdateReference* reference = message.reference;
        if (--reference->refCount == 0)
        {
            Scaleform_GFx_ASStringNode_ReleaseNode(reference);
        }
    }
    else
    {
        const double horizontal = update->horizontal;
        const double vertical = update->vertical;
        state->horizontalRemaining -= horizontal;
        state->horizontalOffset += horizontal * 2.0;
        state->verticalRemaining -= vertical;
        state->verticalOffset += vertical * 2.0;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_inflatePoint

// @f4 0x1423d0080
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_interpolate {
// An engine object with a plain reference count.  src: reasoned name
struct RefObject {
    char pad00[0x18];
    int32_t refCount;  // +0x18
};

// The 16-byte lookup entry the helper fills in: a request id and the object it
// resolved to.  src: reasoned name
struct LookupEntry {
    uint32_t id;         // +0x00
    uint32_t pad04;      // +0x04
    RefObject* object;   // +0x08
};

// The record lookup source, reached from the host object.  src: reasoned name
struct LookupTable {
    char pad00[0x80];
    void* owner;  // +0x80
};

// The object this function is a member of.  src: reasoned name
struct LookupHost {
    char pad00[0x28];
    LookupTable* table;  // +0x28
};

extern "C" LookupEntry* Scaleform_GFx_AS3_VM_Error_ctor(LookupEntry* entry, uint32_t id, void* owner);
extern "C" void Scaleform_GFx_AS3_VM_ThrowError(void* owner, LookupEntry* entry);
extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(RefObject* object);

// Resolves the table's entry 1001, stores it and releases the temporary
// reference.  src: reasoned name
void Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_interpolate(LookupHost* self)
{
    void* owner = self->table->owner;
    LookupEntry entry;
    LookupEntry* resolved = Scaleform_GFx_AS3_VM_Error_ctor(&entry, 0x3e9, owner);
    Scaleform_GFx_AS3_VM_ThrowError(owner, resolved);

    RefObject* object = entry.object;
    if (--object->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(object);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_interpolate

// @f4 0x1423d01b0
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_interpolateTo {
struct Movie;
struct ValueStorage
{
    void* dispatch;
    void* context;
    void* value;
    uint32_t references;
};
struct MovieValue
{
    uintptr_t value;
    ValueStorage* storage;
};
struct MenuState
{
    uint8_t stateFields[0x80];
    Movie* movie;
};
struct MenuAction
{
    uint8_t actionFields[0x28];
    MenuState* state;
};

MovieValue* Scaleform_GFx_AS3_VM_Error_ctor(MovieValue*, uint32_t, Movie*);
void Scaleform_GFx_AS3_VM_ThrowError(Movie*, MovieValue*);
void Scaleform_GFx_ASStringNode_ReleaseNode(ValueStorage*);

void Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_interpolateTo(MenuAction* action)
{
    Movie* movie = action->state->movie;
    MovieValue value;
    Scaleform_GFx_AS3_VM_ThrowError(movie, Scaleform_GFx_AS3_VM_Error_ctor(&value, 1001, movie));
    ValueStorage* storage = value.storage;
    if (!--storage->references)
        Scaleform_GFx_ASStringNode_ReleaseNode(storage);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_interpolateTo

// @f4 0x1423d06f0
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix_invert {
// 2x4 affine matrix of doubles (rows: x, y; columns: x, y, z, translation).
struct Matrix2x4d
{
    double M[2][4];

    Matrix2x4d(double v0, double v1, double v2, double v3, double v4, double v5)
    {
        M[0][0] = v0;
        M[0][1] = v1;
        M[0][2] = 0;
        M[0][3] = v2;
        M[1][0] = v3;
        M[1][1] = v4;
        M[1][2] = 0;
        M[1][3] = v5;
    }

    Matrix2x4d& Scaleform_Render_Matrix2x4_double_SetInverse(const Matrix2x4d& m);
};

// AS3 flash.geom.Matrix instance: a, b, c, d, tx, ty.
struct GeomMatrix
{
    const void* const* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    double a;
    double b;
    double c;
    double d;
    double tx;
    double ty;

    Matrix2x4d GetMatrix() const { return Matrix2x4d(a, c, tx, b, d, ty); }
    void SetMatrix(const Matrix2x4d& m)
    {
        a = m.M[0][0];
        b = m.M[1][0];
        c = m.M[0][1];
        d = m.M[1][1];
        tx = m.M[0][3];
        ty = m.M[1][3];
    }

    void Scaleform_GFx_AS3_Instances_fl_geom_Matrix_invert();
};

// Replaces the matrix with its inverse.
void GeomMatrix::Scaleform_GFx_AS3_Instances_fl_geom_Matrix_invert()
{
    Matrix2x4d m(GetMatrix());
    m.Scaleform_Render_Matrix2x4_double_SetInverse(GetMatrix());
    SetMatrix(m);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix_invert

// @f4 0x1423d07e0
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_isEmpty {
struct Bounds { unsigned char unknown[0x40]; double width, height; };

void Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_isEmpty(const Bounds* self, bool* result)
{
    *result = self->height <= 0.0 || self->width <= 0.0;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_isEmpty

// @f4 0x1423d0800
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_leftGet {
struct Record
{
    unsigned char unknown[0x50];
    unsigned __int64 value;
};

void Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_leftGet(const Record* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_leftGet

// @f4 0x1423d0810
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_leftSet {
struct Bounds { unsigned char unknown[0x48]; double extent; double position; };

void Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_leftSet(Bounds* self, void*, double position)
{
    double old = self->position;
    self->position = position;
    self->extent += old - position;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_leftSet

// @f4 0x1423d0830
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Point_lengthGet {
// The square root.  src: reasoned name
extern "C" double sqrt(double aValue);

// The measured object.  src: reasoned name
struct Self
{
    char pad000[0x40];
    double m_d40;  // 0x40
    double m_d48;  // 0x48
};

// Reports the length of the two components.
// src: reasoned name
void Scaleform_GFx_AS3_Instances_fl_geom_Point_lengthGet(Self* self, double* out)
{
    *out = sqrt(self->m_d40 * self->m_d40 + self->m_d48 * self->m_d48);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Point_lengthGet

// @f4 0x1423d0860
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_lengthGet {
extern "C" double sqrt_2(double value);

struct Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_lengthGet_Struct {
    uint64_t unk00[8];
    double x;
    double y;
    double z;
};

extern "C" void Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_lengthGet(Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_lengthGet_Struct* self, double* out)
{
    double y = self->y;
    double x = self->x;
    double z = self->z;
    *out = sqrt_2(x * x + y * y + z * z);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_lengthGet

// @f4 0x1423d08a0
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_lengthSquaredGet {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    double m40; // +0x40
    double m48; // +0x48
    double m50; // +0x50
};

struct Object2
{
    double m0; // +0x0
};


double Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_lengthSquaredGet(Object* apArg1, Object2* apArg2)
{
    double value = apArg1->m48 * apArg1->m48;
    apArg2->m0 = ((apArg1->m40 * apArg1->m40) + (apArg1->m48 * apArg1->m48)) + (apArg1->m50 * apArg1->m50);
    return value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_lengthSquaredGet

// @f4 0x1423d08d0
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Transform_matrix3DGet_void {
struct Self;
struct Result;
void Scaleform_GFx_AS3_Instances_fl_geom_Transform_matrix3DGet_AS3_Obj_Geom_All(Self* self, Result** out);

// Clears the out pointer, lets the helper fill it, and returns it.
Result** Scaleform_GFx_AS3_Instances_fl_geom_Transform_matrix3DGet_void(Self* self, Result** out)
{
    *out = 0;
    Scaleform_GFx_AS3_Instances_fl_geom_Transform_matrix3DGet_AS3_Obj_Geom_All(self, out);
    return out;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Transform_matrix3DGet_void

// @f4 0x1423d0ea0
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Transform_matrixGet_void {
struct Self;
struct Result;
void Scaleform_GFx_AS3_Instances_fl_geom_Transform_matrixGet_AS3_Obj_Geom_All(Self* self, Result** out);

// Clears the out pointer, lets the helper fill it, and returns it.
Result** Scaleform_GFx_AS3_Instances_fl_geom_Transform_matrixGet_void(Self* self, Result** out)
{
    *out = 0;
    Scaleform_GFx_AS3_Instances_fl_geom_Transform_matrixGet_AS3_Obj_Geom_All(self, out);
    return out;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Transform_matrixGet_void

// @f4 0x1423d1420
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_nearEquals {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    char pad00[0x18];
    unsigned int RefCount; // +0x18
    void ReleaseNode();
};

class ASString {
public:
    ASStringNode* pNode;
    ~ASString() {
        ASStringNode* n = pNode;
        if (--n->RefCount == 0) {
            n->ReleaseNode();
        }
    }
};

namespace AS3 {

class VM {
public:
    enum ErrorID {
        eNullPointerError = 0x3f1
    };

    class Error {
    public:
        int ID;
        int pad04;
        ASString Message;

        Error(ErrorID id, VM& vm) throw();
    };

    void ThrowUninitializedError(const Error& e) throw();
};

static inline double Abs(double v) {
    if (v < 0.0) {
        v = -v;
    }
    return v;
}

class Vector3D {
public:
    char pad00[0x28];
    char* pTraits; // +0x28
    char pad30[0x10];
    double x;      // +0x40
    double y;      // +0x48
    double z;      // +0x50
    double w;      // +0x58

    void nearEquals(bool& result, Vector3D* toCompare, double tolerance, bool allFour);
};

void Vector3D::nearEquals(bool& result, Vector3D* toCompare, double tolerance, bool allFour) {
    if (!toCompare) {
        VM* vm = *reinterpret_cast<VM**>(pTraits + 0x80);
        vm->ThrowUninitializedError(VM::Error(VM::eNullPointerError, *vm));
        return;
    }
    result = (Abs(x - toCompare->x) < tolerance) &&
             (Abs(y - toCompare->y) < tolerance) &&
             (Abs(z - toCompare->z) < tolerance);
    if (allFour) {
        result = result && (Abs(w - toCompare->w) < tolerance);
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_nearEquals

// @f4 0x1423d1520
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_negate {
namespace Scaleform {
namespace GFx {

namespace AS3 {

class Value;

namespace Instances {
namespace fl_geom {

class Vector3D
{
public:
    void negate(const Value& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    double x;
    double y;
    double z;
    double w;
};

// src: STRING "negate" (method of the ActionScript class flash.geom.Vector3D)
void Vector3D::negate(const Value&)
{
    x = -x;
    y = -y;
    z = -z;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_negate

// @f4 0x1423d1560
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Point_normalize {
extern "C" double sqrt(double);

struct VectorState {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    double x;
    double y;
};

void Scaleform_GFx_AS3_Instances_fl_geom_Point_normalize(VectorState* state, double reservedA, double scale)
{
    double vx = state->x;
    if (vx == 0.0 && state->y == 0.0)
    {
        state->x = 0.0;
        state->y = 0.0;
        return;
    }

    double vy = state->y;
    double length = sqrt(vx * vx + vy * vy);
    double numerators[2] = { vx * scale, vy * scale };
    double results[2] = { numerators[0] / length, numerators[1] / length };
    state->y = results[1];
    state->x = results[0];
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Point_normalize

// @f4 0x1423d1610
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_normalize {
double sqrt_2(double, double, double);

void Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_normalize(uint64_t arg1, uint64_t arg2)
{
    const double value1 = *reinterpret_cast<const double*>(arg1 + 0x48);
    const double value2 = *reinterpret_cast<const double*>(arg1 + 0x40);
    const double value3 = *reinterpret_cast<const double*>(arg1 + 0x50);
    const double callResult1 = sqrt_2((((value2 * value2) + (value1 * value1)) + (value3 * value3)), (value1 * value1), (value3 * value3));
    *reinterpret_cast<double*>(arg2) = callResult1;
    const double value6 = *reinterpret_cast<const double*>(arg1 + 0x40);
    const double value7 = *reinterpret_cast<const double*>(arg1 + 0x48);
    *reinterpret_cast<double*>(arg1 + 0x40) = (value6 / callResult1);
    const double value9 = *reinterpret_cast<const double*>(arg2);
    const double value10 = *reinterpret_cast<const double*>(arg1 + 0x50);
    *reinterpret_cast<double*>(arg1 + 0x48) = (value7 / value9);
    const double value12 = *reinterpret_cast<const double*>(arg2);
    *reinterpret_cast<double*>(arg1 + 0x50) = (value10 / value12);
    return;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_normalize

// @f4 0x1423d1690
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Point_offset {
struct Point { unsigned char unknown[0x40]; double x, y; };

void Scaleform_GFx_AS3_Instances_fl_geom_Point_offset(Point* self, void*, double dx, double dy)
{
    self->x += dx;
    self->y += dy;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Point_offset

// @f4 0x1423d16b0
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_offset {
struct Point { unsigned char unknown[0x50]; double x, y; };

void Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_offset(Point* self, void*, double dx, double dy)
{
    self->x += dx;
    self->y += dy;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_offset

// @f4 0x1423d16d0
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_offsetPoint {
struct ScriptVM;

struct ScriptTraits
{
    void* dispatch;
    uint32_t references;
    uint32_t attributes;
    void* collector;
    void* objectType;
    void* baseType;
    void* parentType;
    void* namespaceName;
    void* typeName;
    void* slots;
    void* methods;
    void* interfaces;
    void* constructor;
    void* prototype;
    void* classInfo;
    void* instanceInfo;
    void* applicationDomain;
    ScriptVM* vm;
};

struct ScriptObject
{
    void* methods;
    uint32_t references;
    uint32_t flags;
    void* collector;
    void* propertyTable;
    void* prototype;
    ScriptTraits* traits;
    void* dynamicSlots;
    void* nativeData;
};

struct ScriptPoint : ScriptObject
{
    double x;
    double y;
};

struct StringNode
{
    const char* text;
    void* manager;
    StringNode* lowerCase;
    uint32_t references;
};

struct ScriptError
{
    int32_t code;
    StringNode* message;
};

void Scaleform_GFx_ASStringNode_ReleaseNode(StringNode* message);
ScriptError* Scaleform_GFx_AS3_VM_Error_ctor(ScriptError* error, int32_t code, ScriptVM* vm);
void Scaleform_GFx_AS3_VM_ThrowTypeError(ScriptVM* vm, const ScriptError* error);

struct ScriptPosition : ScriptObject
{
    double width;
    double height;
    double x;
    double y;

    void Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_offsetPoint(void*, const ScriptPoint* point);
};

void ScriptPosition::Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_offsetPoint(void*, const ScriptPoint* point)
{
    if (!point)
    {
        ScriptVM* vm = traits->vm;
        ScriptError error;
        Scaleform_GFx_AS3_VM_ThrowTypeError(vm, Scaleform_GFx_AS3_VM_Error_ctor(&error, 1009, vm));
        StringNode* message = error.message;
        if (--message->references == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(message);
    }
    else
    {
        x = point->x + x;
        y = point->y + y;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_offsetPoint

// @f4 0x1423d1750
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Transform_perspectiveProjectionGet_void {
struct Self;
struct Result;
void Scaleform_GFx_AS3_Instances_fl_geom_Transform_perspectiveProjectionGet_AS3_Obj_Geom_All(Self* self, Result** out);

// Clears the out pointer, lets the helper fill it, and returns it.
Result** Scaleform_GFx_AS3_Instances_fl_geom_Transform_perspectiveProjectionGet_void(Self* self, Result** out)
{
    *out = 0;
    Scaleform_GFx_AS3_Instances_fl_geom_Transform_perspectiveProjectionGet_AS3_Obj_Geom_All(self, out);
    return out;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Transform_perspectiveProjectionGet_void

// @f4 0x1423d1d50
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Transform_pixelBoundsGet_void {
struct Self;
struct Result;
void Scaleform_GFx_AS3_Instances_fl_geom_Transform_pixelBoundsGet_AS3_Obj_Geom_All(Self* self, Result** out);

// Clears the out pointer, lets the helper fill it, and returns it.
Result** Scaleform_GFx_AS3_Instances_fl_geom_Transform_pixelBoundsGet_void(Self* self, Result** out)
{
    *out = 0;
    Scaleform_GFx_AS3_Instances_fl_geom_Transform_pixelBoundsGet_AS3_Obj_Geom_All(self, out);
    return out;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Transform_pixelBoundsGet_void

// @f4 0x1423d24a0
namespace ns_Scaleform_GFx_AS3_Classes_fl_geom_Point_polar {
struct Value;
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Value* v) throw();
void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* v) throw();

struct Value
{
    uint32_t flags;         // 0x00
    void* object;           // 0x08
    double number;          // 0x10
    void* pad;              // 0x18

    static bool IsHeap(uint32_t f) { return ((f >> 9) & 1) != 0; }
    void Init() { flags = 4; object = 0; }
    void Destroy()
    {
        uint32_t f = flags;
        int type = f & 0x1f;
        if ((int8_t)9 < type)
        {
            if (IsHeap(f)) Scaleform_GFx_AS3_Value_ReleaseWeakRef(this); else Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }
};

struct Dummy
{
    void* p;
};

struct Holder
{
    char pad0[0x80];
    void* holder;           // 0x80
};

struct Owner
{
    char pad0[0x28];
    Holder* movie;    // 0x28
};

void Scaleform_GFx_AS3_VM_constructBuiltinObject_AS3_All_2(void* holder, Dummy* result, void* out, const char* name, uint32_t count, Value* args) throw();

void Scaleform_GFx_AS3_Classes_fl_geom_Point_polar(Owner* self, void* out, double scale, double angle)
{
    Value args[2];
    args[0].Init();
    double x = cos(angle) * scale;
    args[0].number = x;
    args[1].Init();
    args[1].number = sin(angle) * scale;
    Dummy result;
    Scaleform_GFx_AS3_VM_constructBuiltinObject_AS3_All_2(self->movie->holder, &result, out, "flash.geom.Point", 2, args);
    Value* p = args + 2;
    for (int i = 1; i >= 0; --i)
    {
        --p;
        p->Destroy();
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_geom_Point_polar

// @f4 0x1423d25a0
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_positionGet_void {
struct Self;
struct Result;
void Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_positionGet_AS3_Obj_Geom_All(Self* self, Result** out);

// Clears the out pointer, lets the helper fill it, and returns it.
Result** Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_positionGet_void(Self* self, Result** out)
{
    *out = 0;
    Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_positionGet_AS3_Obj_Geom_All(self, out);
    return out;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_positionGet_void

// @f4 0x1423d31f0
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_project {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object;

struct Object
{
    uint8_t pad0[0x40];
    double m40; // +0x40
    double m48; // +0x48
    double m50; // +0x50
    double m58; // +0x58
};


double Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_project(Object* apArg1)
{
    double value = apArg1->m58;
    double value2 = apArg1->m48 / apArg1->m58;
    apArg1->m40 = apArg1->m40 / apArg1->m58;
    double value3 = apArg1->m50;
    apArg1->m48 = value2;
    apArg1->m50 = value3 / value;
    return value3 / value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_project

// @f4 0x1423d3220
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_PerspectiveProjection_projectionCenterGet_void {
struct Self;
struct Result;
void Scaleform_GFx_AS3_Instances_fl_geom_PerspectiveProjection_projectionCenterGet_AS3_Obj_Geom_All(Self* self, Result** out);

// Clears the out pointer, lets the helper fill it, and returns it.
Result** Scaleform_GFx_AS3_Instances_fl_geom_PerspectiveProjection_projectionCenterGet_void(Self* self, Result** out)
{
    *out = 0;
    Scaleform_GFx_AS3_Instances_fl_geom_PerspectiveProjection_projectionCenterGet_AS3_Obj_Geom_All(self, out);
    return out;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_PerspectiveProjection_projectionCenterGet_void

// @f4 0x1423d3240
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_PerspectiveProjection_projectionCenterGet_AS3_Obj_Geom_All {
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(void* object);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(void* object);
extern "C" void Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_geom_Point_SetPtr(void* destination, void* source);

// A reference-counted value passed to and returned from the query.
struct LocalValue {
    union {
        uint64_t typeAndFlags;
        uint32_t type;
    };
    void* value;
    union {
        void* pointer;
        double number;
    } extra;
    void* extension;
};

struct DispatchObject {
    void** vtable;
};

struct Bridge {
    char reserved[0x390];
    DispatchObject* manager;
};

struct Subsystem {
    char reserved[0x80];
    Bridge* bridge;
};

struct SourceObject {
    char reserved[0x28];
    Subsystem* subsystem;
    char gap[0x10];
    float first;
    float second;
};

typedef void (*QueryFn)(void*, LocalValue*, uint32_t, LocalValue*, bool);

void Scaleform_GFx_AS3_Instances_fl_geom_PerspectiveProjection_projectionCenterGet_AS3_Obj_Geom_All(SourceObject* self, void* destination) {
    LocalValue inputs[2];
    LocalValue result;
    inputs[0].type = 4;
    inputs[0].value = nullptr;
    inputs[0].extra.number = (double)self->first;
    inputs[1].type = 4;
    inputs[1].value = nullptr;
    inputs[1].extra.number = (double)self->second;
    result.type = 0;
    result.value = nullptr;

    DispatchObject* manager = self->subsystem->bridge->manager;
    ((QueryFn)manager->vtable[12])(manager, &result, 2, inputs, true);
    Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_geom_Point_SetPtr(destination, result.extra.pointer);

    uint32_t kind = result.type;
    if ((int)(kind & 0x1f) > 9) {
        uint8_t selected = (uint8_t)(kind >> 9);
        if (selected & 1)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(&result);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(&result);
    }

    LocalValue* item = inputs + 2;
    for (int i = 1; i >= 0; --i) {
        --item;
        uint32_t k = item->type;
        if ((int)(k & 0x1f) > 9) {
            uint8_t selected = (uint8_t)(k >> 9);
            if (selected & 1)
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(item);
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(item);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_PerspectiveProjection_projectionCenterGet_AS3_Obj_Geom_All

// @f4 0x1423d3340
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_PerspectiveProjection_projectionCenterSet {
namespace Scaleform {
namespace Render {
template<class T> class Point {
public:
    T x, y;
    Point(T x, T y) : x(x), y(y) {}
    Point(const Point& p) : x(p.x), y(p.y) {}
};
}
namespace GFx {
class DisplayObjectBase {
private:
    virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
    virtual void slot4(); virtual void slot5(); virtual void slot6(); virtual void slot7();
    virtual void slot8(); virtual void slot9(); virtual void slot10(); virtual void slot11();
    virtual void slot12(); virtual void slot13(); virtual void slot14(); virtual void slot15();
    virtual void slot16(); virtual void slot17(); virtual void slot18(); virtual void slot19();
    virtual void slot20(); virtual void slot21(); virtual void slot22(); virtual void slot23();
    virtual void slot24(); virtual void slot25(); virtual void slot26(); virtual void slot27();
    virtual void slot28(); virtual void slot29(); virtual void slot30(); virtual void slot31();
    virtual void slot32(); virtual void slot33(); virtual void slot34(); virtual void slot35();
    virtual void slot36(); virtual void slot37(); virtual void slot38(); virtual void slot39();
    virtual void slot40(); virtual void slot41(); virtual void slot42();
public:
    virtual void SetProjectionCenter(Render::Point<float> center);
};
class DisplayObject : public DisplayObjectBase {};
namespace AS3 {
class Value;
namespace Instances {
namespace fl { class Object { unsigned char objectState[64]; }; }
namespace fl_geom {
class Point : public fl::Object { public: double x, y; };
class PerspectiveProjection : public fl::Object {
    Render::Point<float> projectionCenter;
    double focalLength, fieldOfView;
    DisplayObject* pDispObj;
public:
    void projectionCenterSet(const Value& result, Point* value);
};

// src: PC_PDB_2019 0x1423d3340
void PerspectiveProjection::projectionCenterSet(const Value&, Point* value)
{
    projectionCenter.x = static_cast<float>(value->x);
    projectionCenter.y = static_cast<float>(value->y);
    if (pDispObj) {
        Render::Point<float> twips = projectionCenter;
        twips.x *= 20.0f;
        twips.y *= 20.0f;
        pDispObj->SetProjectionCenter(twips);
    }
}
} } } } }
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_PerspectiveProjection_projectionCenterSet

// @f4 0x1423d33b0
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_rawDataGet_void {
struct Self;
struct Result;
void Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_rawDataGet_AS3_Obj_Geom_All(Self* self, Result** out);

// Clears the out pointer, lets the helper fill it, and returns it.
Result** Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_rawDataGet_void(Self* self, Result** out)
{
    *out = 0;
    Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_rawDataGet_AS3_Obj_Geom_All(self, out);
    return out;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_rawDataGet_void

// @f4 0x1423d3a60
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_recompose {
struct Shared
{
    char pad00[0x18];
    int refCount;               // 0x18
};

struct Result
{
    void* first;                // 0x00
    Shared* shared;   // 0x08
};

struct Target
{
    char pad00[0x80];
    void* handle;               // 0x80
};

struct Owner
{
    void Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_recompose();

    char pad00[0x28];
    Target* target;   // 0x28
};

Result* Scaleform_GFx_AS3_VM_Error_ctor(Result* out, uint32_t id, void* handle) throw();
void Scaleform_GFx_AS3_VM_ThrowError(void* handle, Result* result) throw();
void Scaleform_GFx_ASStringNode_ReleaseNode(Shared* shared) throw();

void Owner::Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_recompose()
{
    void* h = target->handle;
    Result result;
    Scaleform_GFx_AS3_VM_ThrowError(h, Scaleform_GFx_AS3_VM_Error_ctor(&result, 0x3e9, h));
    Shared* shared = result.shared;
    if (--shared->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(shared);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_recompose

// @f4 0x1423d3ab0
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_rightGet {
struct Record { unsigned char unknown[0x48]; double origin; double extent; };

void Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_rightGet(const Record* self, double* result)
{
    *result = self->origin + self->extent;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_rightGet

// @f4 0x1423d3ac0
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_rightSet {
struct Record { unsigned char unknown[0x48]; double value; double offset; };

void Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_rightSet(Record* self, void*, double value)
{
    self->value = value - self->offset;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_rightSet

// @f4 0x1423d3ad0
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix_rotate {
// src: reasoned name unknown; kept as the placeholder.
// Applies a transform to the object's 3x2 double matrix through a 2x4 working copy.

struct Matrix2x4
{
    double m[2][4];
};

void Scaleform_Render_Matrix2x4_double_AppendRotation(Matrix2x4* matrix, double amount);

struct Object
{
    uint8_t unk00[0x40];
    double m[3][2];

    void Scaleform_GFx_AS3_Instances_fl_geom_Matrix_rotate(void* unused, double amount);
};

void Object::Scaleform_GFx_AS3_Instances_fl_geom_Matrix_rotate(void* unused, double amount)
{
    Matrix2x4 work;
    work.m[0][0] = m[0][0];
    work.m[0][1] = m[1][0];
    work.m[0][2] = 0.0;
    work.m[0][3] = m[2][0];
    work.m[1][0] = m[0][1];
    work.m[1][1] = m[1][1];
    work.m[1][2] = 0.0;
    work.m[1][3] = m[2][1];
    Scaleform_Render_Matrix2x4_double_AppendRotation(&work, amount);
    m[0][0] = work.m[0][0];
    m[0][1] = work.m[1][0];
    m[1][0] = work.m[0][1];
    m[1][1] = work.m[1][1];
    m[2][0] = work.m[0][3];
    m[2][1] = work.m[1][3];
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix_rotate

// @f4 0x1423d3b80
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix_scale {
namespace Scaleform
{
	namespace Render
	{
		template <class T>
		class Matrix2x4
		{
		public:
			T M[2][4];

			Matrix2x4(T sx, T shx, T tx, T shy, T sy, T ty)
			{
				M[0][0] = sx;  M[0][1] = shx; M[0][2] = 0; M[0][3] = tx;
				M[1][0] = shy; M[1][1] = sy;  M[1][2] = 0; M[1][3] = ty;
			}

			void AppendScaling(T sx, T sy)
			{
				M[0][0] *= sx; M[0][1] *= sx; M[0][2] *= sx; M[0][3] *= sx;
				M[1][0] *= sy; M[1][1] *= sy; M[1][2] *= sy; M[1][3] *= sy;
			}
		};
	}

	namespace GFx
	{
		namespace AS3
		{
			class Value;

			namespace Instances
			{
				namespace fl
				{
					class Object
					{
					public:
						char pad00[0x40];
					};
				}

				namespace fl_geom
				{
					class Matrix : public fl::Object
					{
					public:
						double a;    // 40
						double b;    // 48
						double c;    // 50
						double d;    // 58
						double tx;   // 60
						double ty;   // 68

						Render::Matrix2x4<double> GetMatrixF() const
						{
							return Render::Matrix2x4<double>(a, c, tx, b, d, ty);
						}

						void SetMatrix(const Render::Matrix2x4<double>& m)
						{
							a = m.M[0][0];
							b = m.M[1][0];
							c = m.M[0][1];
							d = m.M[1][1];
							tx = m.M[0][3];
							ty = m.M[1][3];
						}

						void scale(const Value& result, double sx, double sy);
					};
				}
			}
		}
	}
}

// src: PC_PDB_2019 0x1423d3b80
void Scaleform::GFx::AS3::Instances::fl_geom::Matrix::scale(const Value& result, double sx, double sy)
{
	Render::Matrix2x4<double> m = GetMatrixF();
	m.AppendScaling(sx, sy);
	SetMatrix(m);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix_scale

// @f4 0x1423d3c00
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_scaleBy {
namespace Scaleform {
namespace GFx {

namespace AS3 {

class Value;

namespace Instances {
namespace fl_geom {

class Vector3D
{
public:
    void scaleBy(const Value& result, double factor);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    double x;
    double y;
    double z;
    double w;
};

// src: STRING "scaleBy" (method of the ActionScript class flash.geom.Vector3D)
void Vector3D::scaleBy(const Value&, double factor)
{
    x *= factor;
    y *= factor;
    z *= factor;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_scaleBy

// @f4 0x1423d3c30
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_setEmpty {
// Same code as 0x140043a30 (matched). Original name unknown.

void Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_setEmpty()
{
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_setEmpty

// @f4 0x1423d3c40
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_sizeGet_void {
struct Self;
struct Result;
void Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_sizeGet_AS3_Obj_Geom_All(Self* self, Result** out);

// Clears the out pointer, lets the helper fill it, and returns it.
Result** Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_sizeGet_void(Self* self, Result** out)
{
    *out = 0;
    Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_sizeGet_AS3_Obj_Geom_All(self, out);
    return out;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_sizeGet_void

// @f4 0x1423d3c60
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_sizeGet_AS3_Obj_Geom_All {
struct Value;
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Value* v) throw();
void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* v) throw();

struct Value
{
    uint32_t flags;         // 0x00
    void* object;           // 0x08
    double number;          // 0x10
    void* pad;              // 0x18

    static bool IsHeap(uint32_t f) { return ((f >> 9) & 1) != 0; }
    void Init() { flags = 4; object = 0; }
    void Destroy()
    {
        uint32_t f = flags;
        int type = f & 0x1f;
        if ((int8_t)9 < type)
        {
            if (IsHeap(f)) Scaleform_GFx_AS3_Value_ReleaseWeakRef(this); else Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }
};

struct Dummy
{
    void* p;
};

struct Holder
{
    char pad0[0x80];
    void* holder;           // 0x80
};

struct Rectangle
{
    char pad0[0x28];
    Holder* movie;    // 0x28
    char pad30[0x10];
    double height;              // 0x40
    double width;               // 0x48

    void Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_sizeGet_AS3_Obj_Geom_All(void* result);
};

void Scaleform_GFx_AS3_VM_constructBuiltinObject_AS3_All_2(void* holder, Dummy* result, void* out, const char* name, uint32_t count, Value* args) throw();

void Rectangle::Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_sizeGet_AS3_Obj_Geom_All(void* out)
{
    Value args[2];
    args[0].Init();
    args[0].number = width;
    args[1].Init();
    args[1].number = height;
    Dummy result;
    Scaleform_GFx_AS3_VM_constructBuiltinObject_AS3_All_2(movie->holder, &result, out, "flash.geom.Point", 2, args);
    Value* p = args + 2;
    for (int i = 1; i >= 0; --i)
    {
        --p;
        p->Destroy();
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_sizeGet_AS3_Obj_Geom_All

// @f4 0x1423d3d20
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_sizeSet {
namespace Scaleform { namespace GFx {

// A reference-counted string node.  src: PC_PDB_2019
class ASStringNode
{
public:
    void ReleaseNode();
    char m_pad000[0x18];
    int m_iRefCount;   // 0x18
};

namespace AS3 {

// A script value.  src: PC_PDB_2019
class Value
{
public:
    uint32_t Flags;                  // 0x00
    uint32_t m_pad004;               // 0x04
    GFx::ASStringNode* m_pStringNode; // 0x08
    char m_pad010[0x10];             // 0x10
};

class VM
{
public:
    // src: reasoned
    enum ErrorID
    {
        kUninitializedProperty = 0x3f1
    };

    class Error
    {
    public:
        Error(ErrorID eID, VM& arVM) throw();
        ~Error() throw()
        {
            GFx::ASStringNode* pNode = m_pMessage;
            if (--pNode->m_iRefCount == 0)
                pNode->ReleaseNode();
        }

        ErrorID eID;                    // 0x00
        uint32_t m_pad004;              // 0x04
        GFx::ASStringNode* m_pMessage;  // 0x08
    };

    void ThrowUninitializedError(Error const& arError) throw();
};

namespace Instances {

// Per-instance script traits.  src: reasoned
struct Traits
{
    char m_pad000[0x80];
    VM* m_pVM;   // 0x80
};

class Object
{
public:
    char m_pad000[0x28];
    Traits* m_pTraits;   // 0x28
    char m_pad030[0x10];

    VM& GetVM() const { return *m_pTraits->m_pVM; }
};

namespace fl_geom {

class Point : public Object
{
public:
    double x;   // 0x40
    double y;   // 0x48
};

class Rectangle : public Object
{
public:
    double height;   // 0x40
    double width;    // 0x48
    double x;        // 0x50
    double y;        // 0x58

    void sizeSet(Value const& result, Point* value);
};

}}}}}

// src: PC_PDB_2019 0x1423d3d20
void Scaleform::GFx::AS3::Instances::fl_geom::Rectangle::sizeSet(
    Scaleform::GFx::AS3::Value const& result,
    Scaleform::GFx::AS3::Instances::fl_geom::Point* value)
{
    if (value == NULL)
    {
        Scaleform::GFx::AS3::VM& vm = GetVM();
        vm.ThrowUninitializedError(
            Scaleform::GFx::AS3::VM::Error(
                Scaleform::GFx::AS3::VM::kUninitializedProperty, vm));
        return;
    }

    width = value->x;
    height = value->y;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_sizeSet

// @f4 0x1423d3eb0
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_subtract {
// src: PC_PDB_2019 0x1423d3eb0

extern "C" char Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_vftable[];
extern "C" void Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(void* obj, void* traits) throw();

namespace Scaleform {
namespace GFx {

class ASStringNode {
    char pad[0x18];
public:
    unsigned int RefCount;
    void ReleaseNode() throw();
};

class ASString {
public:
    ASStringNode* pNode;
    ~ASString() throw() {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0)
            node->ReleaseNode();
    }
};

namespace AS3 {

class VM {
public:
    enum ErrorID { eUninitializedVarError = 0x3f1 };
    class Error {
    public:
        char pad[8];
        ASString String;
        Error(ErrorID id, VM& vm) throw();
    };
    void ThrowUninitializedError(const Error& e) throw();
};

template <unsigned int N>
class RefCountBaseGC {
public:
    void* pVTable;              // +0x00
    char pad0[0x18];
    unsigned int RefCount;      // +0x20
private:
    void ReleaseInternal() const throw();
    friend class Vector3D_friend;
public:
    void callReleaseInternal() const throw() { ReleaseInternal(); }
};

class Traits {
public:
    char pad[0x80];
    VM* pVM;                    // +0x80
    void* Alloc() const throw();
};

namespace InstanceTraits {
class Traits : public Scaleform::GFx::AS3::Traits {
};
}

namespace Instances {
namespace fl {

class Object : public RefCountBaseGC<328> {
protected:
    Object(InstanceTraits::Traits& t) throw();
public:
    InstanceTraits::Traits* pTraits;   // +0x28
    char pad1[0x10];                    // +0x30..+0x3f
};

} // namespace fl
} // namespace Instances

template <class T>
class SPtr {
public:
    T* pObject;
};

namespace Instances {
namespace fl_geom {

class Vector3D : public Instances::fl::Object {
public:
    double x;   // +0x40
    double y;   // +0x48
    double z;   // +0x50
    double w;   // +0x58

    void subtract(SPtr<Vector3D>& result, Vector3D* v);
};

} // namespace fl_geom
} // namespace Instances

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

using namespace Scaleform::GFx::AS3;
using Scaleform::GFx::AS3::Instances::fl_geom::Vector3D;

// src: PC_PDB_2019 0x1423d3eb0
void Vector3D::subtract(SPtr<Vector3D>& result, Vector3D* v) throw()
{
    if (!v) {
        VM& vm = *pTraits->pVM;
        vm.ThrowUninitializedError(VM::Error(VM::eUninitializedVarError, vm));
        return;
    }

    InstanceTraits::Traits* traits = pTraits;
    void* mem = traits->Alloc();
    Vector3D* res;
    if (mem) {
        Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(mem, traits);
        *((void**)mem) = Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_vftable;
        res = (Vector3D*)mem;
        res->x = 0.0;
        res->y = 0.0;
        res->z = 0.0;
        res->w = 0.0;
    } else
        res = 0;

    res->x = x - v->x;
    res->y = y - v->y;
    res->z = z - v->z;

    // original reads result.pObject only after the coordinate subtractions,
    // at the start of the if block (keep the load inside the block)
    if (res != result.pObject) {
        Vector3D* old = result.pObject;
        if (old) {
            if ((size_t)old & 1)
                result.pObject = (Vector3D*)((size_t)old - 1);
            else if ((old->RefCount & 0x3fffff) != 0) {
                --old->RefCount;
                old->callReleaseInternal();
            }
        }
        result.pObject = res;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_subtract

// @f4 0x1423d3fe0
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_PerspectiveProjection_toMatrix3D_void {
struct Self;
struct Result;
void Scaleform_GFx_AS3_Instances_fl_geom_PerspectiveProjection_toMatrix3D_AS3_Obj_Geom_All(Self* self, Result** out);

// Clears the out pointer, lets the helper fill it, and returns it.
Result** Scaleform_GFx_AS3_Instances_fl_geom_PerspectiveProjection_toMatrix3D_void(Self* self, Result** out)
{
    *out = 0;
    Scaleform_GFx_AS3_Instances_fl_geom_PerspectiveProjection_toMatrix3D_AS3_Obj_Geom_All(self, out);
    return out;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_PerspectiveProjection_toMatrix3D_void

// @f4 0x1423d4290
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_ColorTransform_toString {
struct Node;
struct Formatter;
struct StringManager;
struct Number;
void Scaleform_GFx_ASStringNode_ReleaseNode(Node*);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Number*);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Number*);
Node* Scaleform_GFx_ASStringManager_CreateConstStringNode(StringManager*, const char*, size_t, unsigned);

struct Node {
    const char* characters;
    Node* next;
    void* owner;
    unsigned references;
};
struct Text {
    Node* node;
    Text* Scaleform_GFx_ASString_operator_add_Scaleform_GFx_ASString(Text* result, const Text& suffix) const;
    Text() {}
    void Scaleform_GFx_ASString_Append_Scaleform_GFx_ASString(const Text& source);
    template<size_t N> Text(StringManager* manager, const char (&label)[N]) {
        node = Scaleform_GFx_ASStringManager_CreateConstStringNode(manager, label, N - 1, 0);
        ++node->references;
    }
    void Release() {
        Node* released = node;
        if (!--released->references) Scaleform_GFx_ASStringNode_ReleaseNode(released);
    }
};
struct Number {
    unsigned flags;
    void* traits;
    double number;
    void* object;
    Number(double value) : flags(4), traits(0), number(value) {}
    void Release() {
        const unsigned state = flags;
        const int type = state & 0x1f;
        if (type > 9) {
            if (static_cast<unsigned char>(state >> 9) & 1) Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
            else Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }
};
struct Runtime {
    StringManager* Strings() {
        return *reinterpret_cast<StringManager**>(reinterpret_cast<char*>(this) + 0x208);
    }
};
struct Formatter {
    Runtime* RuntimeObject() {
        return *reinterpret_cast<Runtime**>(reinterpret_cast<char*>(this) + 0x10);
    }
    Text* Scaleform_GFx_AS3_VM_AsString(Text* result, const Number& value);
};
struct Traits {
    Formatter* Format() {
        return *reinterpret_cast<Formatter**>(reinterpret_cast<char*>(this) + 0x80);
    }
};
struct ColorTransform {
    Formatter* Format() {
        return (*reinterpret_cast<Traits**>(reinterpret_cast<char*>(this) + 0x28))->Format();
    }
    struct Components { double alphaMultiplier, alphaOffset, blueMultiplier, blueOffset, greenMultiplier, greenOffset, redMultiplier, redOffset; };
    Components& Size() {
        return *reinterpret_cast<Components*>(reinterpret_cast<char*>(this) + 0x40);
    }
    template<size_t N> Text Literal(const char (&label)[N]) {
        return Text(Format()->RuntimeObject()->Strings(), label);
    }
    void toString(Text& result);
};

void ColorTransform::toString(Text& result)
{
    Text close = Literal(")");
    Number alphaOffsetValue(Size().alphaOffset);
    Formatter* alphaOffsetFormatter = Format();
    Text alphaOffsetLabel = Literal("alphaOffset=");
    Text alphaOffsetSeparator = Literal(", ");
    Number blueOffsetValue(Size().blueOffset);
    Formatter* blueOffsetFormatter = Format();
    Text blueOffsetLabel = Literal("blueOffset=");
    Text blueOffsetSeparator = Literal(", ");
    Number greenOffsetValue(Size().greenOffset);
    Formatter* greenOffsetFormatter = Format();
    Text greenOffsetLabel = Literal("greenOffset=");
    Text greenOffsetSeparator = Literal(", ");
    Number redOffsetValue(Size().redOffset);
    Formatter* redOffsetFormatter = Format();
    Text redOffsetLabel = Literal("redOffset=");
    Text redOffsetSeparator = Literal(", ");
    Number alphaMultiplierValue(Size().alphaMultiplier);
    Formatter* alphaMultiplierFormatter = Format();
    Text alphaMultiplierLabel = Literal("alphaMultiplier=");
    Text alphaMultiplierSeparator = Literal(", ");
    Number blueMultiplierValue(Size().blueMultiplier);
    Formatter* blueMultiplierFormatter = Format();
    Text blueMultiplierLabel = Literal("blueMultiplier=");
    Text blueMultiplierSeparator = Literal(", ");
    Number greenMultiplierValue(Size().greenMultiplier);
    Formatter* greenMultiplierFormatter = Format();
    Text greenMultiplierLabel = Literal("greenMultiplier=");
    Text greenMultiplierSeparator = Literal(", ");
    Number redMultiplierValue(Size().redMultiplier);
    Formatter* redMultiplierFormatter = Format();
    Text redMultiplierLabel = Literal("(redMultiplier=");
    Text alphaOffsetText;
    Text blueOffsetText;
    Text greenOffsetText;
    Text redOffsetText;
    Text alphaMultiplierText;
    Text blueMultiplierText;
    Text greenMultiplierText;
    Text redMultiplierText;
    Text redMultiplierField;
    Text greenMultiplierStart;
    Text greenMultiplierPrefix;
    Text greenMultiplierField;
    Text blueMultiplierStart;
    Text blueMultiplierPrefix;
    Text blueMultiplierField;
    Text alphaMultiplierStart;
    Text alphaMultiplierPrefix;
    Text alphaMultiplierField;
    Text redOffsetStart;
    Text redOffsetPrefix;
    Text redOffsetField;
    Text greenOffsetStart;
    Text greenOffsetPrefix;
    Text greenOffsetField;
    Text blueOffsetStart;
    Text blueOffsetPrefix;
    Text blueOffsetField;
    Text alphaOffsetStart;
    Text alphaOffsetPrefix;
    Text alphaOffsetField;
    Text complete;
    result.Scaleform_GFx_ASString_Append_Scaleform_GFx_ASString(*redMultiplierLabel.Scaleform_GFx_ASString_operator_add_Scaleform_GFx_ASString(&redMultiplierField, *redMultiplierFormatter->Scaleform_GFx_AS3_VM_AsString(&redMultiplierText, redMultiplierValue))
        ->Scaleform_GFx_ASString_operator_add_Scaleform_GFx_ASString(&greenMultiplierStart, greenMultiplierSeparator)
        ->Scaleform_GFx_ASString_operator_add_Scaleform_GFx_ASString(&greenMultiplierPrefix, greenMultiplierLabel)
        ->Scaleform_GFx_ASString_operator_add_Scaleform_GFx_ASString(&greenMultiplierField, *greenMultiplierFormatter->Scaleform_GFx_AS3_VM_AsString(&greenMultiplierText, greenMultiplierValue))
        ->Scaleform_GFx_ASString_operator_add_Scaleform_GFx_ASString(&blueMultiplierStart, blueMultiplierSeparator)
        ->Scaleform_GFx_ASString_operator_add_Scaleform_GFx_ASString(&blueMultiplierPrefix, blueMultiplierLabel)
        ->Scaleform_GFx_ASString_operator_add_Scaleform_GFx_ASString(&blueMultiplierField, *blueMultiplierFormatter->Scaleform_GFx_AS3_VM_AsString(&blueMultiplierText, blueMultiplierValue))
        ->Scaleform_GFx_ASString_operator_add_Scaleform_GFx_ASString(&alphaMultiplierStart, alphaMultiplierSeparator)
        ->Scaleform_GFx_ASString_operator_add_Scaleform_GFx_ASString(&alphaMultiplierPrefix, alphaMultiplierLabel)
        ->Scaleform_GFx_ASString_operator_add_Scaleform_GFx_ASString(&alphaMultiplierField, *alphaMultiplierFormatter->Scaleform_GFx_AS3_VM_AsString(&alphaMultiplierText, alphaMultiplierValue))
        ->Scaleform_GFx_ASString_operator_add_Scaleform_GFx_ASString(&redOffsetStart, redOffsetSeparator)
        ->Scaleform_GFx_ASString_operator_add_Scaleform_GFx_ASString(&redOffsetPrefix, redOffsetLabel)
        ->Scaleform_GFx_ASString_operator_add_Scaleform_GFx_ASString(&redOffsetField, *redOffsetFormatter->Scaleform_GFx_AS3_VM_AsString(&redOffsetText, redOffsetValue))
        ->Scaleform_GFx_ASString_operator_add_Scaleform_GFx_ASString(&greenOffsetStart, greenOffsetSeparator)
        ->Scaleform_GFx_ASString_operator_add_Scaleform_GFx_ASString(&greenOffsetPrefix, greenOffsetLabel)
        ->Scaleform_GFx_ASString_operator_add_Scaleform_GFx_ASString(&greenOffsetField, *greenOffsetFormatter->Scaleform_GFx_AS3_VM_AsString(&greenOffsetText, greenOffsetValue))
        ->Scaleform_GFx_ASString_operator_add_Scaleform_GFx_ASString(&blueOffsetStart, blueOffsetSeparator)
        ->Scaleform_GFx_ASString_operator_add_Scaleform_GFx_ASString(&blueOffsetPrefix, blueOffsetLabel)
        ->Scaleform_GFx_ASString_operator_add_Scaleform_GFx_ASString(&blueOffsetField, *blueOffsetFormatter->Scaleform_GFx_AS3_VM_AsString(&blueOffsetText, blueOffsetValue))
        ->Scaleform_GFx_ASString_operator_add_Scaleform_GFx_ASString(&alphaOffsetStart, alphaOffsetSeparator)
        ->Scaleform_GFx_ASString_operator_add_Scaleform_GFx_ASString(&alphaOffsetPrefix, alphaOffsetLabel)
        ->Scaleform_GFx_ASString_operator_add_Scaleform_GFx_ASString(&alphaOffsetField, *alphaOffsetFormatter->Scaleform_GFx_AS3_VM_AsString(&alphaOffsetText, alphaOffsetValue))
        ->Scaleform_GFx_ASString_operator_add_Scaleform_GFx_ASString(&complete, close));
    complete.Release();
    alphaOffsetField.Release();
    alphaOffsetPrefix.Release();
    alphaOffsetStart.Release();
    blueOffsetField.Release();
    blueOffsetPrefix.Release();
    blueOffsetStart.Release();
    greenOffsetField.Release();
    greenOffsetPrefix.Release();
    greenOffsetStart.Release();
    redOffsetField.Release();
    redOffsetPrefix.Release();
    redOffsetStart.Release();
    alphaMultiplierField.Release();
    alphaMultiplierPrefix.Release();
    alphaMultiplierStart.Release();
    blueMultiplierField.Release();
    blueMultiplierPrefix.Release();
    blueMultiplierStart.Release();
    greenMultiplierField.Release();
    greenMultiplierPrefix.Release();
    greenMultiplierStart.Release();
    redMultiplierField.Release();
    redMultiplierLabel.Release();
    redMultiplierText.Release();
    redMultiplierValue.Release();
    greenMultiplierSeparator.Release();
    greenMultiplierLabel.Release();
    greenMultiplierText.Release();
    greenMultiplierValue.Release();
    blueMultiplierSeparator.Release();
    blueMultiplierLabel.Release();
    blueMultiplierText.Release();
    blueMultiplierValue.Release();
    alphaMultiplierSeparator.Release();
    alphaMultiplierLabel.Release();
    alphaMultiplierText.Release();
    alphaMultiplierValue.Release();
    redOffsetSeparator.Release();
    redOffsetLabel.Release();
    redOffsetText.Release();
    redOffsetValue.Release();
    greenOffsetSeparator.Release();
    greenOffsetLabel.Release();
    greenOffsetText.Release();
    greenOffsetValue.Release();
    blueOffsetSeparator.Release();
    blueOffsetLabel.Release();
    blueOffsetText.Release();
    blueOffsetValue.Release();
    alphaOffsetSeparator.Release();
    alphaOffsetLabel.Release();
    alphaOffsetText.Release();
    alphaOffsetValue.Release();
    close.Release();
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_ColorTransform_toString

// @f4 0x1423d4d20
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix_toString {
struct Node;
struct Formatter;
struct StringManager;
struct Number;
void Scaleform_GFx_ASStringNode_ReleaseNode(Node*);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Number*);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Number*);
Node* Scaleform_GFx_ASStringManager_CreateConstStringNode(StringManager*, const char*, size_t, unsigned);

struct Node {
    const char* characters;
    Node* next;
    void* owner;
    unsigned references;
};
struct Text {
    Node* node;
    Text* Scaleform_GFx_ASString_operator_add_Scaleform_GFx_ASString(Text* result, const Text& suffix) const;
    Text() {}
    void Scaleform_GFx_ASString_Append_Scaleform_GFx_ASString(const Text& source);
    template<size_t N> Text(StringManager* manager, const char (&label)[N]) {
        node = Scaleform_GFx_ASStringManager_CreateConstStringNode(manager, label, N - 1, 0);
        ++node->references;
    }
    void Release() {
        Node* released = node;
        if (!--released->references) Scaleform_GFx_ASStringNode_ReleaseNode(released);
    }
};
struct Number {
    unsigned flags;
    void* traits;
    double number;
    void* object;
    Number(double value) : flags(4), traits(0), number(value) {}
    void Release() {
        const unsigned state = flags;
        const int type = state & 0x1f;
        if (type > 9) {
            if (static_cast<unsigned char>(state >> 9) & 1) Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
            else Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }
};
struct Runtime {
    StringManager* Strings() {
        return *reinterpret_cast<StringManager**>(reinterpret_cast<char*>(this) + 0x208);
    }
};
struct Formatter {
    Runtime* RuntimeObject() {
        return *reinterpret_cast<Runtime**>(reinterpret_cast<char*>(this) + 0x10);
    }
    Text* Scaleform_GFx_AS3_VM_AsString(Text* result, const Number& value);
};
struct Traits {
    Formatter* Format() {
        return *reinterpret_cast<Formatter**>(reinterpret_cast<char*>(this) + 0x80);
    }
};
struct Matrix {
    Formatter* Format() {
        return (*reinterpret_cast<Traits**>(reinterpret_cast<char*>(this) + 0x28))->Format();
    }
    struct Components { double a, b, c, d, tx, ty; };
    Components& Size() {
        return *reinterpret_cast<Components*>(reinterpret_cast<char*>(this) + 0x40);
    }
    template<size_t N> Text Literal(const char (&label)[N]) {
        return Text(Format()->RuntimeObject()->Strings(), label);
    }
    void toString(Text& result);
};

void Matrix::toString(Text& result)
{
    Text close = Literal(")");
    Number tyValue(Size().ty);
    Formatter* tyFormatter = Format();
    Text tyLabel = Literal("ty=");
    Text tySeparator = Literal(", ");
    Number txValue(Size().tx);
    Formatter* txFormatter = Format();
    Text txLabel = Literal("tx=");
    Text txSeparator = Literal(", ");
    Number dValue(Size().d);
    Formatter* dFormatter = Format();
    Text dLabel = Literal("d=");
    Text dSeparator = Literal(", ");
    Number cValue(Size().c);
    Formatter* cFormatter = Format();
    Text cLabel = Literal("c=");
    Text cSeparator = Literal(", ");
    Number bValue(Size().b);
    Formatter* bFormatter = Format();
    Text bLabel = Literal("b=");
    Text bSeparator = Literal(", ");
    Number aValue(Size().a);
    Formatter* aFormatter = Format();
    Text aLabel = Literal("(a=");
    Text tyText;
    Text txText;
    Text dText;
    Text cText;
    Text bText;
    Text aText;
    Text aField;
    Text bStart;
    Text bPrefix;
    Text bField;
    Text cStart;
    Text cPrefix;
    Text cField;
    Text dStart;
    Text dPrefix;
    Text dField;
    Text txStart;
    Text txPrefix;
    Text txField;
    Text tyStart;
    Text tyPrefix;
    Text tyField;
    Text complete;
    result.Scaleform_GFx_ASString_Append_Scaleform_GFx_ASString(*aLabel.Scaleform_GFx_ASString_operator_add_Scaleform_GFx_ASString(&aField, *aFormatter->Scaleform_GFx_AS3_VM_AsString(&aText, aValue))
        ->Scaleform_GFx_ASString_operator_add_Scaleform_GFx_ASString(&bStart, bSeparator)
        ->Scaleform_GFx_ASString_operator_add_Scaleform_GFx_ASString(&bPrefix, bLabel)
        ->Scaleform_GFx_ASString_operator_add_Scaleform_GFx_ASString(&bField, *bFormatter->Scaleform_GFx_AS3_VM_AsString(&bText, bValue))
        ->Scaleform_GFx_ASString_operator_add_Scaleform_GFx_ASString(&cStart, cSeparator)
        ->Scaleform_GFx_ASString_operator_add_Scaleform_GFx_ASString(&cPrefix, cLabel)
        ->Scaleform_GFx_ASString_operator_add_Scaleform_GFx_ASString(&cField, *cFormatter->Scaleform_GFx_AS3_VM_AsString(&cText, cValue))
        ->Scaleform_GFx_ASString_operator_add_Scaleform_GFx_ASString(&dStart, dSeparator)
        ->Scaleform_GFx_ASString_operator_add_Scaleform_GFx_ASString(&dPrefix, dLabel)
        ->Scaleform_GFx_ASString_operator_add_Scaleform_GFx_ASString(&dField, *dFormatter->Scaleform_GFx_AS3_VM_AsString(&dText, dValue))
        ->Scaleform_GFx_ASString_operator_add_Scaleform_GFx_ASString(&txStart, txSeparator)
        ->Scaleform_GFx_ASString_operator_add_Scaleform_GFx_ASString(&txPrefix, txLabel)
        ->Scaleform_GFx_ASString_operator_add_Scaleform_GFx_ASString(&txField, *txFormatter->Scaleform_GFx_AS3_VM_AsString(&txText, txValue))
        ->Scaleform_GFx_ASString_operator_add_Scaleform_GFx_ASString(&tyStart, tySeparator)
        ->Scaleform_GFx_ASString_operator_add_Scaleform_GFx_ASString(&tyPrefix, tyLabel)
        ->Scaleform_GFx_ASString_operator_add_Scaleform_GFx_ASString(&tyField, *tyFormatter->Scaleform_GFx_AS3_VM_AsString(&tyText, tyValue))
        ->Scaleform_GFx_ASString_operator_add_Scaleform_GFx_ASString(&complete, close));
    complete.Release();
    tyField.Release();
    tyPrefix.Release();
    tyStart.Release();
    txField.Release();
    txPrefix.Release();
    txStart.Release();
    dField.Release();
    dPrefix.Release();
    dStart.Release();
    cField.Release();
    cPrefix.Release();
    cStart.Release();
    bField.Release();
    bPrefix.Release();
    bStart.Release();
    aField.Release();
    aLabel.Release();
    aText.Release();
    aValue.Release();
    bSeparator.Release();
    bLabel.Release();
    bText.Release();
    bValue.Release();
    cSeparator.Release();
    cLabel.Release();
    cText.Release();
    cValue.Release();
    dSeparator.Release();
    dLabel.Release();
    dText.Release();
    dValue.Release();
    txSeparator.Release();
    txLabel.Release();
    txText.Release();
    txValue.Release();
    tySeparator.Release();
    tyLabel.Release();
    tyText.Release();
    tyValue.Release();
    close.Release();
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix_toString

// @f4 0x1423d5760
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_toString {
struct Node;
struct Formatter;
struct StringManager;
struct Number;
void Scaleform_GFx_ASStringNode_ReleaseNode(Node*);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Number*);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Number*);
Node* Scaleform_GFx_ASStringManager_CreateConstStringNode(StringManager*, const char*, size_t, unsigned);

struct Node {
    const char* characters;
    Node* next;
    void* owner;
    unsigned references;
};
struct Text {
    Node* node;
    Text* Scaleform_GFx_ASString_operator_add_Scaleform_GFx_ASString(Text* result, const Text& suffix) const;
    Text() {}
    void Scaleform_GFx_ASString_Append_Scaleform_GFx_ASString(const Text& source);
    template<size_t N> Text(StringManager* manager, const char (&label)[N]) {
        node = Scaleform_GFx_ASStringManager_CreateConstStringNode(manager, label, N - 1, 0);
        ++node->references;
    }
    void Release() {
        Node* released = node;
        if (!--released->references) Scaleform_GFx_ASStringNode_ReleaseNode(released);
    }
};
struct Number {
    unsigned flags;
    void* traits;
    double number;
    void* object;
    Number(double value) : flags(4), traits(0), number(value) {}
    void Release() {
        const unsigned state = flags;
        const int type = state & 0x1f;
        if (type > 9) {
            if (static_cast<unsigned char>(state >> 9) & 1) Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
            else Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }
};
struct Runtime {
    StringManager* Strings() {
        return *reinterpret_cast<StringManager**>(reinterpret_cast<char*>(this) + 0x208);
    }
};
struct Formatter {
    Runtime* RuntimeObject() {
        return *reinterpret_cast<Runtime**>(reinterpret_cast<char*>(this) + 0x10);
    }
    Text* Scaleform_GFx_AS3_VM_AsString(Text* result, const Number& value);
};
struct Traits {
    Formatter* Format() {
        return *reinterpret_cast<Formatter**>(reinterpret_cast<char*>(this) + 0x80);
    }
};
struct Rectangle {
    Formatter* Format() {
        return (*reinterpret_cast<Traits**>(reinterpret_cast<char*>(this) + 0x28))->Format();
    }
    struct Dimensions { double height, width, x, y; };
    Dimensions& Size() {
        return *reinterpret_cast<Dimensions*>(reinterpret_cast<char*>(this) + 0x40);
    }
    template<size_t N> Text Literal(const char (&label)[N]) {
        return Text(Format()->RuntimeObject()->Strings(), label);
    }
    void toString(Text& result);
};

void Rectangle::toString(Text& result)
{
    Text close = Literal(")");
    Number heightValue(Size().height);
    Formatter* heightFormatter = Format();
    Text heightLabel = Literal("h=");
    Text heightSeparator = Literal(", ");
    Number widthValue(Size().width);
    Formatter* widthFormatter = Format();
    Text widthLabel = Literal("w=");
    Text widthSeparator = Literal(", ");
    Number yValue(Size().y);
    Formatter* yFormatter = Format();
    Text yLabel = Literal("y=");
    Text ySeparator = Literal(", ");
    Number xValue(Size().x);
    Formatter* xFormatter = Format();
    Text xLabel = Literal("(x=");
    Text heightText;
    Text* heightResult = heightFormatter->Scaleform_GFx_AS3_VM_AsString(&heightText, heightValue);
    Text widthText;
    Text* widthResult = widthFormatter->Scaleform_GFx_AS3_VM_AsString(&widthText, widthValue);
    Text yText;
    Text* yResult = yFormatter->Scaleform_GFx_AS3_VM_AsString(&yText, yValue);
    Text xText;
    Text* xResult = xFormatter->Scaleform_GFx_AS3_VM_AsString(&xText, xValue);
    Text xField;
    Text* joined = xLabel.Scaleform_GFx_ASString_operator_add_Scaleform_GFx_ASString(&xField, *xResult);
    Text afterX;
    joined = joined->Scaleform_GFx_ASString_operator_add_Scaleform_GFx_ASString(&afterX, ySeparator);
    Text yPrefix;
    joined = joined->Scaleform_GFx_ASString_operator_add_Scaleform_GFx_ASString(&yPrefix, yLabel);
    Text yField;
    joined = joined->Scaleform_GFx_ASString_operator_add_Scaleform_GFx_ASString(&yField, *yResult);
    Text afterY;
    joined = joined->Scaleform_GFx_ASString_operator_add_Scaleform_GFx_ASString(&afterY, widthSeparator);
    Text widthPrefix;
    joined = joined->Scaleform_GFx_ASString_operator_add_Scaleform_GFx_ASString(&widthPrefix, widthLabel);
    Text widthField;
    joined = joined->Scaleform_GFx_ASString_operator_add_Scaleform_GFx_ASString(&widthField, *widthResult);
    Text afterWidth;
    joined = joined->Scaleform_GFx_ASString_operator_add_Scaleform_GFx_ASString(&afterWidth, heightSeparator);
    Text heightPrefix;
    joined = joined->Scaleform_GFx_ASString_operator_add_Scaleform_GFx_ASString(&heightPrefix, heightLabel);
    Text heightField;
    joined = joined->Scaleform_GFx_ASString_operator_add_Scaleform_GFx_ASString(&heightField, *heightResult);
    Text complete;
    joined = joined->Scaleform_GFx_ASString_operator_add_Scaleform_GFx_ASString(&complete, close);
    result.Scaleform_GFx_ASString_Append_Scaleform_GFx_ASString(*joined);
    complete.Release();
    heightField.Release();
    heightPrefix.Release();
    afterWidth.Release();
    widthField.Release();
    widthPrefix.Release();
    afterY.Release();
    yField.Release();
    yPrefix.Release();
    afterX.Release();
    xField.Release();
    xLabel.Release();
    xText.Release();
    xValue.Release();
    ySeparator.Release();
    yLabel.Release();
    yText.Release();
    yValue.Release();
    widthSeparator.Release();
    widthLabel.Release();
    widthText.Release();
    widthValue.Release();
    heightSeparator.Release();
    heightLabel.Release();
    heightText.Release();
    heightValue.Release();
    close.Release();
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_toString

// @f4 0x1423d5fc0
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_topGet {
struct Record
{
    unsigned char unknown[0x58];
    unsigned __int64 value;
};

void Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_topGet(const Record* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_topGet

// @f4 0x1423d5fd0
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_topLeftGet_void {
struct Self;
struct Result;
void Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_topLeftGet_AS3_Obj_Geom_All(Self* self, Result** out);

// Clears the out pointer, lets the helper fill it, and returns it.
Result** Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_topLeftGet_void(Self* self, Result** out)
{
    *out = 0;
    Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_topLeftGet_AS3_Obj_Geom_All(self, out);
    return out;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_topLeftGet_void

// @f4 0x1423d60b0
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_topLeftSet {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28;
    uint8_t pad30[0x10];
    double m40;
    double m48;
    double m50;
    double m58;
};

struct Object2
{
    uint8_t pad0[0x80];
    void* m80;
};

struct Object3
{
    uint8_t pad0[0x18];
    uint32_t m18;
};

struct Object4
{
    uint8_t pad0[0x40];
    double m40;
    double m48;
};

struct StackObj20
{
    uint8_t pad0[0x8];
    Object3* m8;
};

extern "C" void* Scaleform_GFx_AS3_VM_Error_ctor(void*, int, void*);
extern "C" void Scaleform_GFx_AS3_VM_ThrowTypeError(void*, void*);
void Scaleform_GFx_ASStringNode_ReleaseNode(Object3*);

void Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_topLeftSet(Object* apArg1, void* apArg2, Object4* apArg3)
{
    StackObj20 tmp;
    if (apArg3 == nullptr)
    {
        void* vm = apArg1->m28->m80;
        Scaleform_GFx_AS3_VM_ThrowTypeError(vm, Scaleform_GFx_AS3_VM_Error_ctor(&tmp, 0x3f1, vm));
        Object3* node = tmp.m8;
        if (--node->m18 == 0)
        {
            Scaleform_GFx_ASStringNode_ReleaseNode(node);
        }
        return;
    }
    apArg1->m48 = apArg1->m50 - apArg3->m40 + apArg1->m48;
    apArg1->m40 = apArg1->m58 - apArg3->m48 + apArg1->m40;
    apArg1->m50 = apArg3->m40;
    apArg1->m58 = apArg3->m48;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_topLeftSet

// @f4 0x1423d6140
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_topSet {
struct Bounds { unsigned char unknown[0x40]; double extent; double unknown2[2]; double position; };

void Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_topSet(Bounds* self, void*, double position)
{
    double old = self->position;
    self->position = position;
    self->extent += old - position;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_topSet

// @f4 0x1423d6160
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix_transformPoint_Scaleform_GFx_AS3_Instances_fl_geom_Point {
struct Self;
struct Result;
void Scaleform_GFx_AS3_Instances_fl_geom_Matrix_transformPoint_AS3_Obj_Geom_All(Self* self, Result** out);

// Clears the out pointer, lets the helper fill it, and returns it.
Result** Scaleform_GFx_AS3_Instances_fl_geom_Matrix_transformPoint_Scaleform_GFx_AS3_Instances_fl_geom_Point(Self* self, Result** out)
{
    *out = 0;
    Scaleform_GFx_AS3_Instances_fl_geom_Matrix_transformPoint_AS3_Obj_Geom_All(self, out);
    return out;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix_transformPoint_Scaleform_GFx_AS3_Instances_fl_geom_Point

// @f4 0x1423d6180
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix_transformPoint_AS3_Obj_Geom_All {
class VM;

// Script value: kind in the low 5 bits of flags, weak-reference bit 9.
class Value {
public:
    uint32_t flags;
    void* bonus;
    double number;
    void* unk18;

    Value(double v) : flags(4), bonus(0), number(v) {}
    void Release()
    {
        if (GetKind() > 9) {
            if (IsWeakRef())
                Scaleform_GFx_AS3_Value_ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal();
        }
    }
    int GetKind() const { return flags & 0x1f; }
    bool IsWeakRef() const { return (flags >> 9) & 1; }
    void Scaleform_GFx_AS3_Value_ReleaseWeakRef();
    void Scaleform_GFx_AS3_Value_ReleaseInternal();
};

// Shared string node released when its count drops to zero.
struct ASStringNode {
    const char* data;
    void* manager;
    void* next;
    int32_t refCount;
    void Scaleform_GFx_ASStringNode_ReleaseNode();
};

struct ASString {
    ASStringNode* node;
    void Release()
    {
        ASStringNode* current = node;
        if (--current->refCount == 0)
            current->Scaleform_GFx_ASStringNode_ReleaseNode();
    }
};

class VMError {
public:
    int32_t id;
    ASString message;
};
VMError* Scaleform_GFx_AS3_VM_Error_ctor(VMError* error, int32_t id, VM* vm);

class CheckResult {
public:
    bool result;
    CheckResult(bool r) : result(r) {}
};

class PointInstance {
public:
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* traits;
    void* unk30;
    void* unk38;
    double x;
    double y;
};

class VM {
public:
    void Scaleform_GFx_AS3_VM_ThrowTypeError(const VMError& error);
    CheckResult constructBuiltinObject(void* result, const char* className, uint32_t argc, Value* argv);
};

class Traits;

class MatrixInstance {
public:
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    Traits* traits;
    void* unk30;
    void* unk38;
    double a;
    double b;
    double c;
    double d;
    double tx;
    double ty;

    VM& GetVM() const { return **reinterpret_cast<VM**>(reinterpret_cast<uint8_t*>(traits) + 0x80); }
    void Scaleform_GFx_AS3_Instances_fl_geom_Matrix_transformPoint_AS3_Obj_Geom_All(void* result, PointInstance* point);
};

void MatrixInstance::Scaleform_GFx_AS3_Instances_fl_geom_Matrix_transformPoint_AS3_Obj_Geom_All(void* result, PointInstance* point)
{
    if (point == 0) {
        VM& vm = GetVM();
        VMError error;
        vm.Scaleform_GFx_AS3_VM_ThrowTypeError(*Scaleform_GFx_AS3_VM_Error_ctor(&error, 0x3f1, &vm));
        error.message.Release();
        return;
    }
    double x = point->x;
    double y = point->y;
    Value argv[2] = { Value(a * x + c * y + tx), Value(b * x + d * y + ty) };
    GetVM().constructBuiltinObject(result, "flash.geom.Point", 2, argv);
    Value* item = argv + 2;
    for (int i = 1; i >= 0; --i) {
        --item;
        item->Release();
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix_transformPoint_AS3_Obj_Geom_All

// @f4 0x1423d62c0
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_transformVector_Scaleform_GFx_AS3_Instances_fl_geom_Vector3D {
struct Self;
struct Result;
void Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_transformVector_AS3_Obj_Geom_All(Self* self, Result** out);

// Clears the out pointer, lets the helper fill it, and returns it.
Result** Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_transformVector_Scaleform_GFx_AS3_Instances_fl_geom_Vector3D(Self* self, Result** out)
{
    *out = 0;
    Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_transformVector_AS3_Obj_Geom_All(self, out);
    return out;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_transformVector_Scaleform_GFx_AS3_Instances_fl_geom_Vector3D

// @f4 0x1423d62e0
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_transformVector_AS3_Obj_Geom_All {
struct VM_1423d62e0;
struct Object;

// Reference-counted string node.
struct StringNode
{
    const char* pData;
    void* pManager;
    StringNode* pNextAlloc;
    int32_t RefCount;   // 18

    void Release();
};

// Error raised by the script machine: an id and its message.
struct Error_1423d62e0
{
    int32_t ID;
    StringNode* Message;
};

void* Scaleform_GFx_AS3_Traits_Alloc(void*);
Error_1423d62e0* Scaleform_GFx_AS3_VM_Error_ctor(Error_1423d62e0* self, int32_t id, VM_1423d62e0* vm);
void Scaleform_GFx_AS3_VM_ThrowTypeError(VM_1423d62e0* vm, const Error_1423d62e0& e);
void Scaleform_GFx_ASStringNode_ReleaseNode(StringNode* node);
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(void* self, Object* traits);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* self);

extern const char Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_vftable;

inline void StringNode::Release()
{
    if (--RefCount == 0) {
        Scaleform_GFx_ASStringNode_ReleaseNode(this);
    }
}

struct TraitsHeader
{
    char pad00[0x80];
    VM_1423d62e0* pVM;   // 80
};

// Script object carrying a 3-D vector.
struct Vector3D
{
    const void* vtbl;
    char pad08[0x18];
    uint32_t RefCount;   // 20
    char pad24[4];
    Object* pTraits;   // 28
    char pad30[0x10];
    double x;   // 40
    double y;   // 48
    double z;   // 50
    double w;   // 58

    Vector3D(Object* t) throw()
    {
        Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(this, t);
        vtbl = &Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_vftable;
        x = 0;
        y = 0;
        z = 0;
        w = 0;
    }

    void Release()
    {
        if ((RefCount & 0x3FFFFF) == 0) {
            return;
        }
        --RefCount;
        Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(this);
    }
};

// Script-side strong pointer; a set low bit marks a pointer that holds no reference.
struct Object2
{
    Vector3D* pObject;

    void Set(Vector3D* p)
    {
        if (p != pObject) {
            if (pObject) {
                if (reinterpret_cast<uintptr_t>(pObject) & 1) {
                    pObject = reinterpret_cast<Vector3D*>(reinterpret_cast<uintptr_t>(pObject) - 1);
                } else {
                    pObject->Release();
                }
            }
            pObject = p;
        }
    }
};

struct Matrix3D
{
    const void* vtbl;
    char pad08[0x20];
    TraitsHeader* pTraits;   // 28
    char pad30[0x10];
    double mat4[4][4];   // 40
    void* pDispObj;   // c0
};

// Transforms v by the matrix (rotation, scale and translation) into a new vector object.
void Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_transformVector_AS3_Obj_Geom_All(Matrix3D* self, Object2& result, Vector3D* v)
{
    if (!v) {
        VM_1423d62e0* vm = self->pTraits->pVM;
        Error_1423d62e0 err;
        Scaleform_GFx_AS3_VM_ThrowTypeError(vm, *Scaleform_GFx_AS3_VM_Error_ctor(&err, 1009, vm));
        err.Message->Release();
        return;
    }
    const double (*m)[4] = self->mat4;
    const double x = v->x;
    const double y = v->y;
    const double z = v->z;
    double nx = m[0][0] * x + m[0][1] * y + m[0][2] * z + m[0][3];
    double ny = m[1][0] * x + m[1][1] * y + m[1][2] * z + m[1][3];
    double nz = m[2][0] * x + m[2][1] * y + m[2][2] * z + m[2][3];
    Object* tr = v->pTraits;
    Vector3D* res = ::new (Scaleform_GFx_AS3_Traits_Alloc(tr)) Vector3D(tr);
    res->x = nx;
    res->y = ny;
    res->z = nz;
    result.Set(res);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_transformVector_AS3_Obj_Geom_All

// @f4 0x1423d6490
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_transformVectors {
struct Value;
struct VM;
struct Traits;
struct VectorBase;
struct Vector_double;
struct ArrayData;
struct RangeError;
struct StringNode;

struct CheckResult {
    bool Result;
    explicit CheckResult(bool result) : Result(result) {}
    operator bool() const { return Result; }
};

extern "C" {
RangeError* Scaleform_GFx_AS3_VM_Error_ctor(RangeError*, int, VM*);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Value*);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Value*);
void Scaleform_GFx_AS3_VM_ThrowRangeError(VM*, const RangeError*);
void Scaleform_GFx_ASStringNode_ReleaseNode(StringNode*);
void Scaleform_ArrayDataDH_Resize_AS3_Obj_Vec_All_2(ArrayData*, size_t);
void Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_lengthGet_u_long(Vector_double*, int*);
}

// Value, Matrix3D, Vector_double and member names: src: PDB 1.10.155
struct Value {
    enum Kind { Number = 4, LastPrimitive = 9, KindMask = 31 };
    unsigned int Flags;
    void* Bonus;
    union Payload {
        double number;
        struct {
            double number;
            void* auxiliary;
        } pair;
    } data;

    Value() : Flags(0), Bonus(0) {}
    explicit Value(double number) : Flags(Number), Bonus(0)
    {
        data.number = number;
    }

    __forceinline void Release()
    {
        const unsigned int flags = Flags;
        if (static_cast<Kind>(flags & KindMask) > LastPrimitive) {
            if (static_cast<unsigned char>(flags >> 9) & 1)
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }

    __forceinline ~Value()
    {
        Release();
    }

    __forceinline void AssignNumber(double number)
    {
        Payload source;
        source.number = number;
        unsigned int flags = Flags;
        if (static_cast<Kind>(flags & KindMask) > LastPrimitive) {
            if (static_cast<unsigned char>(flags >> 9) & 1)
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            flags = Flags;
        }
        flags &= ~(KindMask ^ Number);
        data = source;
        Flags = flags | Number;
    }

    CheckResult Convert2Number(double& number) const;
};

struct VM {
    char prefix[0x1f8];
    const Traits* TraitsNumber;
};

struct InstanceTraits {
    char prefix[0x80];
    VM* pVM;
};

struct Instance {
    char prefix[0x28];
    const InstanceTraits* pTraits;
    char suffix[0x10];
};

struct StringNode {
    char prefix[0x18];
    unsigned int RefCount;
};

struct RangeError {
    int ID;
    StringNode* Message;

    __forceinline ~RangeError()
    {
        StringNode* node = Message;
        if (--node->RefCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(node);
    }
};

struct ArrayData {
    double* Data;
    size_t Size;
    size_t Capacity;
    const void* Heap;

    __forceinline void Resize(size_t size)
    {
        const size_t oldSize = Size;
        Scaleform_ArrayDataDH_Resize_AS3_Obj_Vec_All_2(this, size);
        for (size_t index = oldSize; index < size; ++index)
            Data[index] = 0.0;
    }

};

struct VectorBase {
    void* vtable;
    bool Fixed;
    VM* VMRef;
    ArrayData ValueA;

    CheckResult Scaleform_GFx_AS3_ArrayBase_CheckCoerce(const Traits*, const Value&, Value&) const;
    CheckResult Scaleform_GFx_AS3_ArrayBase_CheckFixed() const;

    __forceinline void GetValue(unsigned int index, Value& value) const
    {
        if (index < static_cast<unsigned int>(ValueA.Size))
            value.AssignNumber(ValueA.Data[index]);
    }

    __forceinline bool Resize(size_t size)
    {
        if (!Scaleform_GFx_AS3_ArrayBase_CheckFixed())
            return false;
        ValueA.Resize(size);
        return true;
    }

    __forceinline bool SetValue(unsigned int index, const Traits* traits, const Value& value)
    {
        const int invalidIndex = 1125;
        if (Fixed && index >= static_cast<unsigned int>(ValueA.Size)) {
            RangeError error;
            VM* vm = VMRef;
            Scaleform_GFx_AS3_VM_ThrowRangeError(vm, Scaleform_GFx_AS3_VM_Error_ctor(&error, invalidIndex, vm));
            return false;
        }
        const unsigned int size = static_cast<unsigned int>(ValueA.Size);
        if (index > size) {
            RangeError error;
            VM* vm = VMRef;
            Scaleform_GFx_AS3_VM_ThrowRangeError(vm, Scaleform_GFx_AS3_VM_Error_ctor(&error, invalidIndex, vm));
            return false;
        }
        if (index == size && !Resize(index + 1))
            return false;
        Value coerced;
        if (!Scaleform_GFx_AS3_ArrayBase_CheckCoerce(traits, value, coerced))
            return false;
        ValueA.Data[index] = coerced.data.number;
        return true;
    }
};

struct Vector_double : Instance {
    VectorBase V;
};

struct Point3 {
    double x;
    double y;
    double z;
};

struct Matrix3D : Instance {
    struct {
        double M[4][4];
    } mat4;

    __forceinline Point3 TransformPoint(const Point3& point) const
    {
        const double (&m)[4][4] = mat4.M;
        Point3 result;
        result.x = point.x * m[0][0];
        result.x += point.y * m[0][1];
        result.x += point.z * m[0][2];
        result.x += m[0][3];
        result.y = point.x * m[1][0];
        result.y += point.y * m[1][1];
        result.y += point.z * m[1][2];
        result.y += m[1][3];
        result.z = point.x * m[2][0];
        result.z += point.y * m[2][1];
        result.z += point.z * m[2][2];
        result.z += m[2][3];
        return result;
    }
};

// Matrix3D::transformVectors // src: PDB 1.10.155
extern "C" void Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_transformVectors(const Matrix3D* matrix, const Value*, Vector_double* vin,
                             Vector_double* vout)
{
    Value xValue, yValue, zValue;
    int length;
    Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_lengthGet_u_long(vin, &length);
    const Traits* numberTraits = vout->pTraits->pVM->TraitsNumber;
    for (unsigned int index = 0; static_cast<int>(index) < length; index += 3) {
        double x, z, y;
        vin->V.GetValue(index, xValue);
        if (!xValue.Convert2Number(x))
            x = 0.0;
        const unsigned int yIndex = index + 1;
        vin->V.GetValue(yIndex, yValue);
        if (!yValue.Convert2Number(y))
            y = 0.0;
        const unsigned int zIndex = index + 2;
        vin->V.GetValue(zIndex, zValue);
        if (!zValue.Convert2Number(z))
            z = 0.0;

        const Point3 point = {x, y, z};
        const Point3 out = matrix->TransformPoint(point);
        {
            const Value output(out.x);
            vout->V.SetValue(index, numberTraits, output);
        }
        {
            const Value output(out.y);
            vout->V.SetValue(yIndex, numberTraits, output);
        }
        {
            const Value output(out.z);
            vout->V.SetValue(zIndex, numberTraits, output);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_transformVectors

// @f4 0x1423d6d60
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix_translate {
struct Point { double x, y; void move(double dx, double dy) { x += dx; y += dy; } };
struct Entry { unsigned char unknown[0x60]; Point position; };
void Scaleform_GFx_AS3_Instances_fl_geom_Matrix_translate(Entry* self, void*, double dx, double dy)
{
    Point p = {self->position.x, self->position.y};
    p.x += dx; p.y += dy;
    self->position.x = p.x; self->position.y = p.y;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Matrix_translate

// @f4 0x1423d72a0
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_wGet {
struct Record
{
    unsigned char unknown[0x58];
    unsigned __int64 value;
};

void Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_wGet(const Record* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_wGet

// @f4 0x1423d72b0
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_wSet {
struct Record
{
    unsigned char unknown[0x58];
    double value;
};

void Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_wSet(Record* self, void*, double value)
{
    self->value = value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_wSet

// @f4 0x1423d72c0
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_xGet {
struct Record
{
    unsigned char unknown[0x40];
    unsigned __int64 value;
};

void Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_xGet(const Record* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_xGet

// @f4 0x1423d72d0
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_xSet {
struct Record
{
    unsigned char unknown[0x40];
    double value;
};

void Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_xSet(Record* self, void*, double value)
{
    self->value = value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_xSet

// @f4 0x1423d72e0
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_yGet {
struct Record
{
    unsigned char unknown[0x48];
    unsigned __int64 value;
};

void Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_yGet(const Record* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_yGet

// @f4 0x1423d72f0
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_ySet {
struct Record
{
    unsigned char unknown[0x48];
    double value;
};

void Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_ySet(Record* self, void*, double value)
{
    self->value = value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_ySet

// @f4 0x1423d7300
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_zGet {
struct Record
{
    unsigned char unknown[0x50];
    unsigned __int64 value;
};

void Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_zGet(const Record* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_zGet

// @f4 0x1423d7310
namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_zSet {
struct Record
{
    unsigned char unknown[0x50];
    double value;
};

void Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_zSet(Record* self, void*, double value)
{
    self->value = value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_geom_Vector3D_zSet

// @f4 0x142b33b00
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_AS3_Obj_Geom_All {
struct Matrix3x4
{
    float rows[3][4];
};

extern Matrix3x4 Scaleform_Render_Matrix3x4_float_Identity;

// src: reasoned name, twin of 0x142b212d0 (zeroes a 3x4 float matrix and sets its diagonal to 1)
void InitIdentityMatrix()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.rows[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.rows[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.rows[2][2] = 1.0f;
}
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_AS3_Obj_Geom_All

// @f4 0x142b33b40
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Geom_All {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_geom_ColorTransform_toString();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_628)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Geom_All()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_628 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_geom_ColorTransform_toString;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Geom_All

// @f4 0x142b33b70
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Geom_All_2 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_geom_ColorTransform_colorGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_627)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Geom_All_2() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_627 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_geom_ColorTransform_colorGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Geom_All_2

// @f4 0x142b33ba0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Geom_All_3 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_positionGet_AS3_Obj_Geom_All();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_641)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Geom_All_3()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_641 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_positionGet_AS3_Obj_Geom_All;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Geom_All_3

// @f4 0x142b33bd0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Geom_All_4 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_rawDataGet_AS3_Obj_Geom_All();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_642)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Geom_All_4()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_642 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_rawDataGet_AS3_Obj_Geom_All;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Geom_All_4

// @f4 0x142b33c00
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Geom_All_5 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_clone();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_643)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Geom_All_5()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_643 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_clone;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Geom_All_5

// @f4 0x142b33c30
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Geom_All_6 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_determinantGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_640)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Geom_All_6()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_640 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_determinantGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Geom_All_6

// @f4 0x142b33c60
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Geom_All_7 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_transpose();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_646)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Geom_All_7()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_646 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_transpose;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Geom_All_7

// @f4 0x142b33c90
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Geom_All_8 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_identity();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_644)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Geom_All_8()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_644 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_identity;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Geom_All_8

// @f4 0x142b33cc0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Geom_All_9 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_invert();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_645)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Geom_All_9()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_645 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_geom_Matrix3D_invert;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Geom_All_9

// @f4 0x142b33cf0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Geom_All_10 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_geom_Matrix_identity(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_648)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Geom_All_10() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_648 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_geom_Matrix_identity;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Geom_All_10

// @f4 0x142b33d20
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Geom_All_11 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_geom_Matrix_invert();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_649)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Geom_All_11()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_649 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_geom_Matrix_invert;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_AS3_Obj_Geom_All_11
