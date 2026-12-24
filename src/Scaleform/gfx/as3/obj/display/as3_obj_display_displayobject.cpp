// Functions of Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <cstdint>
#include <stdint.h>

// @f4 0x14222d770
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_GraphicsPathCommand_MakeClassTraits {
namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}
    T* operator->() const { return pV; }
    T& operator*() const { return *pV; }

private:
    T* pV;
};

struct AllocInfo
{
    unsigned int StatId;
};

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    __declspec(nothrow) virtual void* Alloc(size_t size, const AllocInfo* info);
};

namespace GFx
{
namespace AS3
{
struct ClassInfo;
extern const ClassInfo Scaleform_GFx_AS3_fl_display_GraphicsPathCommandCI;

class VM
{
public:
    MemoryHeap* GetMemoryHeap() const { return MHeap; }

private:
    char VMState[0x30];
    MemoryHeap* MHeap;
};

namespace InstanceTraits
{
class Traits;
}

namespace ClassTraits
{
class Traits
{
public:
    __declspec(nothrow) void SetInstanceTraits(Pickable<InstanceTraits::Traits> traits);

protected:
    const void* VirtualTable;
};
}

extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(ClassTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern "C" InstanceTraits::Traits* Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(InstanceTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_display_GraphicsPathCommand_vftable[];
extern const void* const Scaleform_GFx_AS3_Classes_fl_display_GraphicsPathCommand_vftable[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_display
{
class GraphicsPathCommand : public Traits
{
private:
    char TraitState[0xe8];
};
}
}

namespace ClassTraits
{
namespace fl
{
class Object : public Traits
{
protected:
    Object(VM& vm, const ClassInfo& info)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, info);
    }
};
}

namespace fl_display
{
class GraphicsPathCommand : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    GraphicsPathCommand(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = Scaleform_GFx_AS3_ClassTraits_fl_display_GraphicsPathCommand_vftable;
    }

    char TraitState[0xc8];
};
}
}

class Class
{
public:
    __declspec(nothrow) explicit Class(ClassTraits::Traits& traits);

protected:
    const void* VirtualTable;
    char ClassState[0x48];
};

namespace
{
class GraphicsPathCommandClass : public Class
{
public:
    __declspec(nothrow) explicit GraphicsPathCommandClass(ClassTraits::Traits& traits) : Class(traits)
    {
        VirtualTable = Scaleform_GFx_AS3_Classes_fl_display_GraphicsPathCommand_vftable;
        f0 = 6;
        f1 = 3;
        f2 = 2;
        f3 = 1;
        f4 = 0;
        f5 = 5;
        f6 = 4;
    }

private:
    unsigned int f0;
    unsigned int f1;
    unsigned int f2;
    unsigned int f3;
    unsigned int f4;
    unsigned int f5;
    unsigned int f6;
};
}

namespace ClassTraits
{
namespace fl_display
{
// src: PC_PDB_2019 0x14222d770
Pickable<Traits> GraphicsPathCommand::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(GraphicsPathCommand), 0)) GraphicsPathCommand(vm, Scaleform_GFx_AS3_fl_display_GraphicsPathCommandCI));
    InstanceTraits::fl_display::GraphicsPathCommand* instance =
        new (heap->Alloc(sizeof(InstanceTraits::fl_display::GraphicsPathCommand), 0))
            InstanceTraits::fl_display::GraphicsPathCommand;
    Pickable<InstanceTraits::Traits> instanceTraits(
        instance ? Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(instance, vm, Scaleform_GFx_AS3_fl_display_GraphicsPathCommandCI) : instance);
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(GraphicsPathCommandClass), 0)) GraphicsPathCommandClass(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_GraphicsPathCommand_MakeClassTraits

// @f4 0x14222ddb0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_StageDisplayState_MakeClassTraits {
struct MemoryHeap {
    void (**vtbl)(void);
    __forceinline void* Alloc(size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap*, size_t, const void*))vtbl[10])(this, sz, info);
    }
};

struct VM_14222ddb0 {
    uint8_t unk00[0x30];
    MemoryHeap* heap;
};

struct ClassTraitsObj {
    void* vtbl;
};

struct InstanceTraitsObj {
    void* vtbl;
};

struct ClassObj {
    void* vtbl;
    uint8_t unk8[0x48];
    const char* s0;
    const char* s1;
    const char* s2;
};

struct PickableClassTraits {
    ClassTraitsObj* pV;
    PickableClassTraits(ClassTraitsObj* p) : pV(p) {}
};

extern "C" {
extern uint8_t Scaleform_GFx_AS3_fl_display_StageDisplayStateCI;
extern uint8_t Scaleform_GFx_AS3_ClassTraits_fl_display_StageDisplayState_vftable;
extern uint8_t Scaleform_GFx_AS3_Classes_fl_display_StageDisplayState_vftable;
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(ClassTraitsObj* self, VM_14222ddb0& vm, const void* ci);
InstanceTraitsObj* Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void* mem, VM_14222ddb0& vm, const void* ci);
void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ClassTraitsObj* ct, InstanceTraitsObj* it);
void Scaleform_GFx_AS3_Class_ctor(ClassObj* self, ClassTraitsObj& ct);
}

// src: PC_PDB_2019 0x14222ddb0
PickableClassTraits MakeClassTraits(VM_14222ddb0& vm) {
    MemoryHeap* heap = vm.heap;
    ClassTraitsObj* ct = (ClassTraitsObj*)heap->Alloc(0xd0, 0);
    if (ct) {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(ct, vm, &Scaleform_GFx_AS3_fl_display_StageDisplayStateCI);
        ct->vtbl = &Scaleform_GFx_AS3_ClassTraits_fl_display_StageDisplayState_vftable;
    } else {
        ct = 0;
    }
    PickableClassTraits result(ct);
    void* itMem = heap->Alloc(0xf0, 0);
    InstanceTraitsObj* it = 0;
    if (itMem) {
        it = Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(itMem, vm, &Scaleform_GFx_AS3_fl_display_StageDisplayStateCI);
    }
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(result.pV, it);
    ClassObj* cls = (ClassObj*)heap->Alloc(0x68, 0);
    if (cls) {
        Scaleform_GFx_AS3_Class_ctor(cls, *result.pV);
        cls->vtbl = &Scaleform_GFx_AS3_Classes_fl_display_StageDisplayState_vftable;
        cls->s0 = "fullScreen";
        cls->s1 = "fullScreenInteractive";
        cls->s2 = "normal";
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_StageDisplayState_MakeClassTraits

// @f4 0x14222df30
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Display_All_8 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_part_88;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_441)(uint64_t, void*, Object*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Display_All_2(int32_t first, void* second, Object* object, void* value)
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_441(Scaleform_GFx_AS3_ThunkFunc0_Method_part_88 + object->unknown010, value, object, value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Display_All_8

// @f4 0x14222e2b0
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_6 {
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
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_part_44;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_243)(uint64_t target, void* context, uint32_t flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_2(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(buffer);
    if (condition->unknown0a8 == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_243(target + Scaleform_GFx_AS3_ThunkFunc1_Method_part_44, context, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_6

// @f4 0x14222e3f0
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_7 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct ThunkInfo {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_14222e3f0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_201;

struct UnboxArg {
    VM_14222e3f0* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(VM_14222e3f0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14222e3f0
void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_3(
    const void*,
    VM_14222e3f0& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_201.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_201.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_7

// @f4 0x14222e750
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Display_All_18 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_part_72;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_354)(uint64_t, void*, Object*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Display_All_3(int32_t first, void* second, Object* object, void* value)
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_354(Scaleform_GFx_AS3_ThunkFunc0_Method_part_72 + object->unknown010, value, object, value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Display_All_18

// @f4 0x14222e770
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_9 {
struct CheckResult { bool ok; };
struct RefCount { uint8_t pad00[0x20]; uint32_t refCount; };
struct Value { uint32_t flags; uint32_t pad04; void* bonus; uint64_t val0; uint64_t val1; };
struct VM_14222e770 { uint8_t pad00[0xa8]; bool exception; };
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
extern "C" Method Scaleform_GFx_AS3_ThunkFunc1_Method_285;

struct CallState {
    VM_14222e770& vm;
    Value& result;
    SPtr resVal;
    int32_t a1;
    CallState(VM_14222e770& v, Value& r) : vm(v), result(r), resVal(), a1(0) {}
};

// Dispatches a 1-argument Scaleform AS3 method returning a smart pointer.
// src: PC_PDB_2019 0x14222e770
void Func(
    const void* ti,
    VM_14222e770& vm,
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
        (obj->*Scaleform_GFx_AS3_ThunkFunc1_Method_285)(st.resVal, st.a1);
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
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_9

// @f4 0x14222e870
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_10 {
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
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_part_38;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_219)(uint64_t target, void* context, uint32_t flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_5(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(buffer);
    if (condition->unknown0a8 == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_219(target + Scaleform_GFx_AS3_ThunkFunc1_Method_part_38, context, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_10

// @f4 0x14222e8d0
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_11 {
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
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_part_40;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_231)(uint64_t target, void* context, uint32_t flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_6(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(buffer);
    if (condition->unknown0a8 == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_231(target + Scaleform_GFx_AS3_ThunkFunc1_Method_part_40, context, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_11

// @f4 0x14222f0e0
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_14 {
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
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_part_53;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_262)(uint64_t target, void* context, uint32_t flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_9(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(buffer);
    if (condition->unknown0a8 == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_262(target + Scaleform_GFx_AS3_ThunkFunc1_Method_part_53, context, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_14

// @f4 0x14222f370
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_GraphicsPathWinding_MakeClassTraits {
// src: PC_PDB_2019 0x14222f370

class Traits;

class MemoryHeap {
public:
    virtual void Method0();
    virtual void Method1();
    virtual void Method2();
    virtual void Method3();
    virtual void Method4();
    virtual void Method5();
    virtual void Method6();
    virtual void Method7();
    virtual void Method8();
    virtual void Method9();
    virtual void* Alloc(unsigned long long size, unsigned int alignment);
};

class VM {
public:
    char m_pad[0x30];
    MemoryHeap* MHeap;
};

class ClassObject {
public:
    void* m_vtable;
    char m_pad[0xc8];
};

class InstanceObject {
public:
    void* m_vtable;
    char m_pad[0xe8];
};

class ClassClass {
public:
    void* m_vtable;
    char m_pad[0x48];
    const char* m_name;
    const char* m_alternateName;
};

class Pickable {
public:
    Traits* pV;

    explicit Pickable(Traits* value) : pV(value) {}
    Pickable(Pickable const& other);
};

extern char Scaleform_GFx_AS3_fl_display_GraphicsPathWindingCI[];
extern char Scaleform_GFx_AS3_ClassTraits_fl_display_GraphicsPathWinding_vftable[];
extern char Scaleform_GFx_AS3_Classes_fl_display_GraphicsPathWinding_vftable[];

extern void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void* self, VM* vm, void* classInfo);
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void* self, VM* vm, void* classInfo);
extern void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(void* traits, void* instanceTraits);
extern void Scaleform_GFx_AS3_Class_ctor(void* self, void* traits);

Pickable Scaleform_GFx_AS3_ClassTraits_fl_display_GraphicsPathWinding_MakeClassTraits(VM* vm) {
    MemoryHeap* heap = vm->MHeap;
    ClassObject* classObject = static_cast<ClassObject*>(heap->Alloc(sizeof(ClassObject), 0));
    if (classObject) {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(classObject, vm, Scaleform_GFx_AS3_fl_display_GraphicsPathWindingCI);
        classObject->m_vtable = Scaleform_GFx_AS3_ClassTraits_fl_display_GraphicsPathWinding_vftable;
    } else {
        classObject = 0;
    }
    Pickable result(reinterpret_cast<Traits*>(classObject));
    InstanceObject* instance = 0;
    InstanceObject* instanceAlloc = static_cast<InstanceObject*>(heap->Alloc(sizeof(InstanceObject), 0));
    if (instanceAlloc)
        instance = static_cast<InstanceObject*>(Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(instanceAlloc, vm, Scaleform_GFx_AS3_fl_display_GraphicsPathWindingCI));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(result.pV, instance);
    ClassClass* classClass = static_cast<ClassClass*>(heap->Alloc(sizeof(ClassClass), 0));
    if (classClass) {
        Scaleform_GFx_AS3_Class_ctor(classClass, result.pV);
        classClass->m_vtable = Scaleform_GFx_AS3_Classes_fl_display_GraphicsPathWinding_vftable;
        classClass->m_name = "evenOdd";
        classClass->m_alternateName = "nonZero";
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_GraphicsPathWinding_MakeClassTraits

// @f4 0x14222f640
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_16 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct ThunkInfo {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_14222f640 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_220;

struct UnboxArg {
    VM_14222f640* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(VM_14222f640& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14222f640
void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_10(
    const void*,
    VM_14222f640& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_220.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_220.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_16

// @f4 0x14222f6d0
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Display_All_28 {
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,6,bool>::Func
// Unboxes no arguments, calls the native method at its thunk offset and
// stores the returned bool into the result value. // src: PC_PDB_2019 0x14222f6d0

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

struct ThunkInfo;

// src: PC_PDB_2019 0x14222f6d0
union VU1
{
    bool VBool;
    int VInt;
    unsigned int VUInt;
    char* VStr;
    void* VObj;
    double VNumber;
};

// src: PC_PDB_2019 0x14222f6d0
struct VSUnion
{
    VU1 _1;
    void* _2;
};

// src: PC_PDB_2019 0x14222f6d0
union VU
{
    VSUnion VS;
};

// ActionScript value: type flags followed by a 16-byte union. // src: PC_PDB_2019 0x14222f6d0
class Value
{
public:
    unsigned long Flags;   // +0x00
    unsigned int m_pad04;  // +0x04
    void* m_pad08;         // +0x08
    VU value;              // +0x10
};

// src: PC_PDB_2019 0x14222f6d0
class VM
{
public:
    char pad[0xa8];
    bool HandleException; // +0xa8
};

// Argument collector of the thunk: the VM and result so the callee can be
// checked for a thrown exception, plus the native result storage. // src: PC_PDB_2019 0x14222f6d0
template <class R>
struct UnboxArgV0
{
    VM* Vm;        // +0x00
    Value* Result; // +0x08
    R r;           // +0x10
};

namespace Instances
{
namespace fl_display
{
class DisplayObject;
}
}

template <class T, int N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& __formal, VM& vm, const Value& obj, Value& result, unsigned int args,
                     const Value* argValues);
};

extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_316)(char* instance, bool* result);
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_part_63;

template <>
void ThunkFunc0<Instances::fl_display::DisplayObject, 6, bool>::Func(const ThunkInfo& __formal, VM& vm,
                                                                    const Value& obj, Value& result,
                                                                    unsigned int args, const Value* argValues)
{
    UnboxArgV0<bool> callArgs;

    callArgs.Vm = &vm;
    char* instance = (char*)obj.value.VS._1.VStr + Scaleform_GFx_AS3_ThunkFunc0_Method_part_63;
    callArgs.Result = &result;
    callArgs.r = false;
    Scaleform_GFx_AS3_ThunkFunc0_Method_316(instance, &callArgs.r);
    if (!callArgs.Vm->HandleException)
    {
        bool bValue = callArgs.r;
        VU returned;
        Value* pResult = callArgs.Result;
        pResult->Flags = pResult->Flags & 0xFFFFFFE1 | 1;
        returned.VS._1.VBool = bValue;
        pResult->value = returned;
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Display_All_28

// @f4 0x14222f740
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All {
// ActionScript 3 values, virtual machine and thunk argument block.
// Layouts follow the class definitions. // src: PDB 1.10.155

struct Value
{
    enum Kind
    {
        LastPrimitive = 9,
        KindMask = 31
    };

    union Payload
    {
        void* Object;   // +0x10
        double Number;
        struct
        {
            void* First;
            void* Second;
        } Pair;
    };

    unsigned int Flags;   // +0x00
    void* Bonus;          // +0x08
    Payload data;         // +0x10
};

struct VM
{
    char pad[0xa8];
    bool HandleException;   // +0xa8
};

// Unboxed arguments handed to the script method.
struct UnboxArgV2
{
    VM* Vm;        // +0x00
    Value* Result; // +0x08
    void* Arg0;    // +0x10
    long Arg1;     // +0x18
};

// Value::ReleaseInternal / Value::ReleaseWeakRef
void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* value);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Value* value);
// AS3::Impl::CoerceInternal
void Scaleform_GFx_AS3_Impl_CoerceInternal(VM* vm, const void* type, Value* out, const Value* in);
// Value::Convert2Int32
void Scaleform_GFx_AS3_Value_Convert2Int32(const Value* value, bool* ok, long* out);

extern const unsigned char Scaleform_GFx_AS3_fl_display_DisplayObjectTI[];   // DisplayObject type info
extern void (*Scaleform_GFx_AS3_ThunkFunc2_Method_109)(void* self, Value* result, void* arg0, long arg1);
extern int Scaleform_GFx_AS3_ThunkFunc2_Method_part_75;                     // this-adjust delta for the method

// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_display::Stage,48,
//     Scaleform::GFx::AS3::Value const, Scaleform::GFx::AS3::Instances::fl_display::DisplayObject*,
//     long>::Func
// src: PC_PDB_2019 0x14222f740
void Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All(const void* formal, VM& vm, const Value& obj, Value& result, unsigned int argc,
                   const Value* argv)
{
    void* instance = obj.data.Object;

    UnboxArgV2 args;
    args.Vm = &vm;
    args.Result = &result;
    args.Arg0 = 0;

    if (argc > 0)
    {
        Value converted;
        converted.Flags = 0;
        converted.Bonus = 0;
        Scaleform_GFx_AS3_Impl_CoerceInternal(&vm, Scaleform_GFx_AS3_fl_display_DisplayObjectTI, &converted, argv);
        args.Arg0 = converted.data.Object;
        if (static_cast<Value::Kind>(converted.Flags & Value::KindMask) > Value::LastPrimitive)
        {
            if ((unsigned char)(converted.Flags >> 9) & 1)
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(&converted);
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(&converted);
        }
    }

    args.Arg1 = 0;
    long arg1 = 0;
    if (!vm.HandleException && argc > 1)
    {
        bool ok;
        Scaleform_GFx_AS3_Value_Convert2Int32(argv + 1, &ok, &args.Arg1);
        arg1 = args.Arg1;
    }

    if (!vm.HandleException)
        Scaleform_GFx_AS3_ThunkFunc2_Method_109((char*)instance + Scaleform_GFx_AS3_ThunkFunc2_Method_part_75, args.Result, args.Arg0, arg1);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All

// @f4 0x14222f8f0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_StageQuality_MakeClassTraits {
struct MemoryHeap {
    void (**vtbl)(void);
    __forceinline void* Alloc(size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap*, size_t, const void*))vtbl[10])(this, sz, info);
    }
};

struct VM_14222f8f0 {
    uint8_t unk00[0x30];
    MemoryHeap* heap;
};

struct ClassTraitsObj {
    void* vtbl;
};

struct InstanceTraitsObj {
    void* vtbl;
};

struct ClassObj {
    void* vtbl;
    uint8_t unk8[0x48];
    const char* f0;
    const char* f1;
    const char* f2;
    const char* f3;
};

struct PickableClassTraits {
    ClassTraitsObj* pV;
    PickableClassTraits(ClassTraitsObj* p) : pV(p) {}
};

extern "C" {
extern uint8_t Scaleform_GFx_AS3_fl_display_StageQualityCI;
extern uint8_t Scaleform_GFx_AS3_ClassTraits_fl_display_StageQuality_vftable;
extern uint8_t Scaleform_GFx_AS3_Classes_fl_display_StageQuality_vftable;
extern uint8_t string_2532;
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(ClassTraitsObj* self, VM_14222f8f0& vm, const void* ci);
InstanceTraitsObj* Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void* mem, VM_14222f8f0& vm, const void* ci);
void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ClassTraitsObj* ct, InstanceTraitsObj* it);
void Scaleform_GFx_AS3_Class_ctor(ClassObj* self, ClassTraitsObj& ct);
}

// src: PC_PDB_2019 0x14222f8f0
PickableClassTraits MakeClassTraits(VM_14222f8f0& vm) {
    MemoryHeap* heap = vm.heap;
    ClassTraitsObj* ct = (ClassTraitsObj*)heap->Alloc(0xd0, 0);
    if (ct) {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(ct, vm, &Scaleform_GFx_AS3_fl_display_StageQualityCI);
        ct->vtbl = &Scaleform_GFx_AS3_ClassTraits_fl_display_StageQuality_vftable;
    } else {
        ct = 0;
    }
    PickableClassTraits result(ct);
    void* itMem = heap->Alloc(0xf0, 0);
    InstanceTraitsObj* it = 0;
    if (itMem) {
        it = Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(itMem, vm, &Scaleform_GFx_AS3_fl_display_StageQualityCI);
    }
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(result.pV, it);
    ClassObj* cls = (ClassObj*)heap->Alloc(0x70, 0);
    if (cls) {
        Scaleform_GFx_AS3_Class_ctor(cls, *result.pV);
        cls->vtbl = &Scaleform_GFx_AS3_Classes_fl_display_StageQuality_vftable;
        cls->f0 = "best";
        cls->f1 = "high";
        cls->f2 = (const char*)&string_2532;
        cls->f3 = "medium";
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_StageQuality_MakeClassTraits

// @f4 0x14222fb20
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_IBitmapDrawable_MakeClassTraits {
// src: PC_PDB_2019 0x1422143c0 (twin 0x14222fb20)

struct Heap {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void V4() = 0;
    virtual void V5() = 0;
    virtual void V6() = 0;
    virtual void V7() = 0;
    virtual void V8() = 0;
    virtual void V9() = 0;
    virtual void* Alloc(uint64_t size, uint64_t align) = 0;
};

struct VM_14222fb20 {
    uint64_t f0[6];
    Heap* MHeap;
};

struct Traits {
    void* vftable;
    uint8_t data[200];
};

struct InstTraits {
    void* vftable;
    uint8_t data[232];
};

struct Ctor {
    uint8_t data[80];
};

struct Pickable {
    Traits* p;
    Pickable(Traits* q) : p(q) {}
    Pickable(const Pickable& o) : p(o.p) {}
};

extern "C" void* Scaleform_GFx_AS3_fl_display_IBitmapDrawableCI;
extern "C" void* Scaleform_GFx_AS3_ClassTraits_fl_display_IBitmapDrawable_vftable;
extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(Traits* t, VM_14222fb20* vm, void* ci);
extern "C" InstTraits* Scaleform_GFx_AS3_InstanceTraits_Interface_ctor(InstTraits* t, VM_14222fb20* vm, void* ci);
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(Traits* t, InstTraits* it);
extern "C" void Scaleform_GFx_AS3_Class_ctor(Ctor* c, Traits* t);

Pickable Scaleform_GFx_AS3_ClassTraits_fl_display_IBitmapDrawable_MakeClassTraits(VM_14222fb20& vm) {
    Heap* heap = vm.MHeap;
    Traits* mem = static_cast<Traits*>(heap->Alloc(0xd0, 0));
    Pickable result(mem ? (Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(mem, &vm, &Scaleform_GFx_AS3_fl_display_IBitmapDrawableCI), mem->vftable = &Scaleform_GFx_AS3_ClassTraits_fl_display_IBitmapDrawable_vftable, mem) : nullptr);
    InstTraits* mem2 = static_cast<InstTraits*>(heap->Alloc(0xf0, 0));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(result.p, mem2 ? Scaleform_GFx_AS3_InstanceTraits_Interface_ctor(mem2, &vm, &Scaleform_GFx_AS3_fl_display_IBitmapDrawableCI) : nullptr);
    Ctor* mem3 = static_cast<Ctor*>(heap->Alloc(0x50, 0));
    if (mem3) {
        Scaleform_GFx_AS3_Class_ctor(mem3, result.p);
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_IBitmapDrawable_MakeClassTraits

// @f4 0x14222fc00
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_17 {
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
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_part_45;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_245)(uint64_t target, void* context, uint32_t flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_11(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(buffer);
    if (condition->unknown0a8 == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_245(target + Scaleform_GFx_AS3_ThunkFunc1_Method_part_45, context, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_17

// @f4 0x14222fc60
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Display_All_32 {
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_340)(void* self, double* out);
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_part_68;
extern "C" double Scaleform_GFx_NumberUtil_NaN();

namespace Scaleform {
namespace GFx {
namespace AS3 {

namespace Instances { namespace fl_display { class DisplayObject; } }

struct ThunkInfo
{
    char data[0x30];
};

class VM
{
public:
    char pad[0xa8];
    bool HandleException;
};

class Value
{
public:
    union VU
    {
        double NValue;
        void* VObj[2];
    };

    uint32_t Flags;
    char pad[4];
    void* Bonus;
    VU value;
};

template <class Obj, int N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& unused, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* args);
};

}
}
}

using namespace Scaleform::GFx::AS3;


struct UnboxArgV0_Number
{
    UnboxArgV0_Number(VM& v, Value& res) throw() : vm(&v), result(&res), r(Scaleform_GFx_NumberUtil_NaN()) {}
    VM* vm;
    Value* result;
    double r;
};

// src: PC_PDB_2019 0x14222fc60
template <>
void ThunkFunc0<Instances::fl_display::DisplayObject, 48, double>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned, const Value*)
{
    char* self = (char*)obj.value.VObj[0];
    UnboxArgV0_Number a(vm, result);
    Scaleform_GFx_AS3_ThunkFunc0_Method_340(self + Scaleform_GFx_AS3_ThunkFunc0_Method_part_68, &a.r);
    if (!a.vm->HandleException)
    {
        Value::VU v;
        v.NValue = a.r;
        Value* res = a.result;
        res->Flags = (res->Flags & 0xffffffe4) | 4;
        res->value = v;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Display_All_32

// @f4 0x14222fcd0
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_18 {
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
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_part_41;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_232)(uint64_t target, void* context, uint32_t flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_12(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(buffer);
    if (condition->unknown0a8 == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_232(target + Scaleform_GFx_AS3_ThunkFunc1_Method_part_41, context, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_18

// @f4 0x14222fe20
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_19 {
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
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_part_36;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_203)(uint64_t target, void* context, uint32_t flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_13(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(buffer);
    if (condition->unknown0a8 == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_203(target + Scaleform_GFx_AS3_ThunkFunc1_Method_part_36, context, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_19

// @f4 0x142230030
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_21 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct ThunkInfo {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_142230030 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_270;

struct UnboxArg {
    VM_142230030* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(VM_142230030& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x142230030
void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_15(
    const void*,
    VM_142230030& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_270.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_270.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_21

// @f4 0x142230130
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_2 {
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

void Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Display_All_9(Result* result, Object* object, uint64_t value, int32_t count, uint64_t extra, Aux* aux);

extern int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_part_56;
extern void (*Scaleform_GFx_AS3_ThunkFunc2_Method_73)(uint8_t*, uint64_t, uint64_t, uint64_t);

void Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_2(void* context, Object* object, Source* source, uint64_t value, int32_t count, uint64_t extra)
{
    uint8_t* data = source->unknown010;
    Result result;
    Aux aux = {};
    Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Display_All_9(&result, object, value, count, extra, &aux);
    if (object->unknown0a8 != 0)
        return;
    Scaleform_GFx_AS3_ThunkFunc2_Method_73(data + Scaleform_GFx_AS3_ThunkFunc2_Method_part_56, result.unknown008, result.unknown010, result.unknown018);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_2

// @f4 0x1422302d0
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_22 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct ThunkInfo {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_1422302d0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_221;

struct UnboxArg {
    VM_1422302d0* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(VM_1422302d0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x1422302d0
void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_16(
    const void*,
    VM_1422302d0& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_221.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_221.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_22

// @f4 0x1422306a0
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_3 {
// src: PC_PDB_2019 0x1422306a0
// Scaleform AS3 thunk for Stage method 50 (int and int arguments, returns a value): unboxes the arguments (defaults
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
namespace fl_display
{
class __multiple_inheritance Stage;
}
}

class Value;

typedef void (Instances::fl_display::Stage::*StageMethod)(Value& result, long a0, long a1);
extern StageMethod Scaleform_GFx_AS3_ThunkFunc2_Method_110;   // the thunk's method pointer (code, this adjustment)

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
void ThunkFunc2<Instances::fl_display::Stage, 50, const Value, long, long>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                    Value& result, unsigned int argc,
                                                                    const Value* argv)
{
    Instances::fl_display::Stage* self = reinterpret_cast<Instances::fl_display::Stage*>(obj.GetObject());
    UnboxArgV2<const Value, long, long> args(
        vm, result, argc, argv,
        DefArgs2<long, long>(0, 0));
    if (!vm.IsException())
        (self->*Scaleform_GFx_AS3_ThunkFunc2_Method_110)(args.r, args.a0, args.a1);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_3

// @f4 0x142230870
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_24 {
extern "C" char Scaleform_GFx_AS3_fl_display_BitmapDataTI;
extern "C" int Scaleform_GFx_AS3_ThunkFunc1_Method_part_35;

struct Value
{
    int Flags;
    char pad[4];
    unsigned __int64 Bonus;
    unsigned __int64 value;
};

struct VM
{
    char pad[0xa8];
    char flag;
};

struct ThunkInfo
{
    char pad[0x30];
};

extern "C" void (*Scaleform_GFx_AS3_ThunkFunc1_Method_195)(void*, Value&, void*);
extern "C" void Scaleform_GFx_AS3_Impl_CoerceInternal(VM&, void*, Value*, const Value*);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Value*);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Value*);

// src: PC_PDB_2019 0x142230870
void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_18(const ThunkInfo& info, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv)
{
    void* objPtr = (void*)obj.value;
    unsigned int zero = 0;
    void* ptr = 0;
    if (argc > zero)
    {
        Value local;
        local.Flags = 0;
        local.Bonus = 0;
        Scaleform_GFx_AS3_Impl_CoerceInternal(vm, &Scaleform_GFx_AS3_fl_display_BitmapDataTI, &local, argv);
        int flags = local.Flags;
        ptr = (void*)local.value;
        if ((flags & 0x1f) > 9)
        {
            unsigned char shifted = (unsigned char)((unsigned int)flags >> 9);
            if ((shifted & 1) != 0)
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(&local);
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(&local);
        }
    }
    if (vm.flag == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_195((char*)objPtr + Scaleform_GFx_AS3_ThunkFunc1_Method_part_35, result, ptr);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_24

// @f4 0x142230920
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_CapsStyle_MakeClassTraits {
struct MemoryHeap {
    void (**vtbl)(void);
    __forceinline void* Alloc(size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap*, size_t, const void*))vtbl[10])(this, sz, info);
    }
};

struct VM_142230920 {
    uint8_t unk00[0x30];
    MemoryHeap* heap;
};

struct ClassTraitsObj {
    void* vtbl;
};

struct InstanceTraitsObj {
    void* vtbl;
};

struct ClassObj {
    void* vtbl;
    uint8_t unk8[0x48];
    const char* s0;
    const char* s1;
    const char* s2;
};

struct PickableClassTraits {
    ClassTraitsObj* pV;
    PickableClassTraits(ClassTraitsObj* p) : pV(p) {}
};

extern "C" {
extern uint8_t Scaleform_GFx_AS3_fl_display_CapsStyleCI;
extern uint8_t Scaleform_GFx_AS3_ClassTraits_fl_display_CapsStyle_vftable;
extern uint8_t Scaleform_GFx_AS3_Classes_fl_display_CapsStyle_vftable;
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(ClassTraitsObj* self, VM_142230920& vm, const void* ci);
InstanceTraitsObj* Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void* mem, VM_142230920& vm, const void* ci);
void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ClassTraitsObj* ct, InstanceTraitsObj* it);
void Scaleform_GFx_AS3_Class_ctor(ClassObj* self, ClassTraitsObj& ct);
}

// src: PC_PDB_2019 0x142230920
PickableClassTraits MakeClassTraits(VM_142230920& vm) {
    MemoryHeap* heap = vm.heap;
    ClassTraitsObj* ct = (ClassTraitsObj*)heap->Alloc(0xd0, 0);
    if (ct) {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(ct, vm, &Scaleform_GFx_AS3_fl_display_CapsStyleCI);
        ct->vtbl = &Scaleform_GFx_AS3_ClassTraits_fl_display_CapsStyle_vftable;
    } else {
        ct = 0;
    }
    PickableClassTraits result(ct);
    void* itMem = heap->Alloc(0xf0, 0);
    InstanceTraitsObj* it = 0;
    if (itMem) {
        it = Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(itMem, vm, &Scaleform_GFx_AS3_fl_display_CapsStyleCI);
    }
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(result.pV, it);
    ClassObj* cls = (ClassObj*)heap->Alloc(0x68, 0);
    if (cls) {
        Scaleform_GFx_AS3_Class_ctor(cls, *result.pV);
        cls->vtbl = &Scaleform_GFx_AS3_Classes_fl_display_CapsStyle_vftable;
        cls->s0 = "none";
        cls->s1 = "round";
        cls->s2 = "square";
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_CapsStyle_MakeClassTraits

// @f4 0x142230a30
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_25 {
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
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_part_46;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_246)(uint64_t target, void* context, uint32_t flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_19(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(buffer);
    if (condition->unknown0a8 == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_246(target + Scaleform_GFx_AS3_ThunkFunc1_Method_part_46, context, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_25

// @f4 0x1422310c0
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_30 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct ThunkInfo {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_1422310c0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_222;

struct UnboxArg {
    VM_1422310c0* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(VM_1422310c0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x1422310c0
void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_21(
    const void*,
    VM_1422310c0& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_222.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_222.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_30

// @f4 0x142231150
namespace ns_Scaleform_GFx_AS3_ThunkFunc5_Func_AS3_Obj_Display_All {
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
    uint8_t flag;
};

struct Provider {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t* base;
};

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
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
};

struct Result {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
};

struct InitBlock {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
};

struct Variant {
    int32_t bits;
    uint64_t value;
    uint64_t extra;

    void Release();
};

struct Name {
    const char* data;
};

extern "C" {
extern char Scaleform_GFx_AS3_fl_geom_PointTI;
extern int32_t Scaleform_GFx_AS3_ThunkFunc5_Method_part;
extern void (*Scaleform_GFx_AS3_ThunkFunc5_Method_3)(uint8_t*, uint64_t, uint64_t, uint64_t, uint64_t, uint32_t, uint32_t);
}

void Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Display_All_3(Result* result, Context* context, void* arg4, uint32_t count, Frame* frame, InitBlock* init);
void Scaleform_GFx_AS3_Impl_CoerceInternal(Context* context, const char* name, Variant* variant, uint64_t* slot);
void Scaleform_GFx_AS3_Value_Convert2UInt32(void* field, Name* name, uint32_t* out);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Variant* variant);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Variant* variant);

inline void Variant::Release()
{
    int32_t bitsCopy = bits;
    if ((bitsCopy & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)bitsCopy >> 9) & 1)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(this);
    }
}

void Scaleform_GFx_AS3_ThunkFunc5_Func_AS3_Obj_Display_All(void* self, Context* context, Provider* provider,
                   void* arg4, uint32_t count, Frame* frame)
{
    uint8_t* base = provider->base;
    Result result;
    Name name;

    {
        InitBlock init;
        init.unk00 = 0;
        init.unk08 = 0;
        init.unk10 = 0;
        init.unk18 = 0;
        init.unk20 = 0;
        Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Display_All_3(&result, context, arg4, count, frame, &init);
    }

    result.unk20 = 0;
    if (context->flag == 0 && count > 2) {
        Variant variant;
        variant.bits = 0;
        variant.value = 0;
        Scaleform_GFx_AS3_Impl_CoerceInternal(context, &Scaleform_GFx_AS3_fl_geom_PointTI, &variant, &frame->unk40);
        result.unk20 = variant.extra;
        variant.Release();
    }

    result.unk28 = 0;
    if (context->flag == 0 && count > 3)
        Scaleform_GFx_AS3_Value_Convert2UInt32(&frame->unk60, &name, &result.unk28);

    result.unk30 = 0;
    if (context->flag == 0 && count > 4)
        Scaleform_GFx_AS3_Value_Convert2UInt32(&frame->unk80, &name, &result.unk30);

    uint32_t last = result.unk30;
    if (context->flag == 0)
        Scaleform_GFx_AS3_ThunkFunc5_Method_3(base + Scaleform_GFx_AS3_ThunkFunc5_Method_part, result.unk08, result.unk10, result.unk18,
                      result.unk20, result.unk28, last);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc5_Func_AS3_Obj_Display_All

// @f4 0x142231660
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_32 {
// src: PC_PDB_2019 0x142231660

// The Scaleform AS3 value type, the virtual machine, the thunk table entry and the dispatch
// helper this thunk uses are not part of the shared headers, so the pieces the function needs
// are declared here.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class VM;
class Value;
struct ThunkInfo;

namespace Instances
{
namespace fl_display
{
class InteractiveObject;
}
}  // namespace Instances

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

// Outcome of a value coercion: false when the value could not be converted.
class CheckResult
{
public:
    CheckResult(bool result);
    CheckResult(const CheckResult& other);

    bool Result;
};

// The AS3 virtual machine. Only the exception flag is used here, but the members before it
// are named so the flag keeps the offset the engine's own code gives it: the two reference
// members, the initializer counter and the heap pointer, then the operand stack, the register
// file and the scope stack of the current call frame, which this function never touches.
class VM
{
public:
    virtual void Unused();

    bool Initialized;                        // 0x08
    bool InDestructor;                       // 0x09
    bool LoadingAbcFile;                     // 0x0a
    void* pStringManager;                    // 0x10
    void* pGCGuard;                          // 0x18
    void* pFlashUI;                          // 0x20
    int InInitializer;                       // 0x28
    void* pMemoryHeap;                       // 0x30
    void* pXMLSupport;                       // 0x38
    unsigned __int64 OpStack[4];             // 0x40
    unsigned __int64 RegisterFile[5];        // 0x60
    unsigned __int64 ScopeStack[4];          // 0x88
    bool HandleException;                    // 0xa8, set while an AS3 exception unwinds
};

// An AS3 value: the type flags, the extra word and the payload.
class Value
{
public:
    CheckResult Convert2Int32(long& result) const;

    unsigned long Flags;                     // 0x00
    unsigned __int64 Bonus;                  // 0x08
    union
    {
        void* m_pointer;
        unsigned __int64 m_integer;
        double m_number;
        unsigned __int64 m_bits[2];
    } value;                                 // 0x10
};

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl_display
{

// The event-dispatch base of the display tree and the interface a display object offers to
// the Flash player; a display object is both.
class EventDispatcherBase
{
public:
    virtual void Unused1();
};

class IPlayerObject
{
public:
    virtual void Unused2();
};

class InteractiveObject : public EventDispatcherBase, public IPlayerObject
{
public:
    void tabIndexSet(const Value& value, long index);
};

}  // namespace fl_display
}  // namespace Instances

// Entry of the table of compiled method pointers: the function to call and the adjustment the
// engine applies to the object pointer. Filled in when the unit is registered.
typedef void (Instances::fl_display::InteractiveObject::*MethodPtr)(const Value&, long);

extern MethodPtr Scaleform_GFx_AS3_ThunkFunc1_Method_247;

// Unboxes the argument of a one-argument method and keeps the value the method is called on.
class UnboxArg1
{
public:
    UnboxArg1(VM& vm, Value& result, unsigned argc, const Value* argv);

    VM* m_pVM;
    Value* m_pResult;
    long m_arg;
};

inline UnboxArg1::UnboxArg1(VM& vm, Value& result, unsigned argc, const Value* argv)
    : m_pVM(&vm), m_pResult(&result), m_arg(0)
{
    if (argc > 0)
        argv->Convert2Int32(m_arg);
}

// A thunk of the AS3 method table: it unboxes the value arguments and forwards them to the
// native method the table entry names.
template <class T, int Id, class P1, class R>
class ThunkFunc1
{
public:
    static void Func(const ThunkInfo& thunkInfo, VM& vm, const Value& obj, Value& result, unsigned argc,
                     const Value* argv);
};

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

template <class T, int Id, class P1, class R>
void ThunkFunc1<T, Id, P1, R>::Func(const ThunkInfo& thunkInfo, VM& vm, const Value& obj, Value& result,
                                    unsigned argc, const Value* argv)
{
    T* pthis = (T*)obj.value.m_pointer;
    UnboxArg1 args(vm, result, argc, argv);
    if (!vm.HandleException)
        (pthis->*Scaleform_GFx_AS3_ThunkFunc1_Method_247)(*args.m_pResult, args.m_arg);
}

template class ThunkFunc1<Instances::fl_display::InteractiveObject, 11, const Value, long>;

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_32

// @f4 0x142231830
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_StageScaleMode_MakeClassTraits {
struct MemoryHeap {
    void (**vtbl)(void);
    __forceinline void* Alloc(size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap*, size_t, const void*))vtbl[10])(this, sz, info);
    }
};

struct VM_142231830 {
    uint8_t unk00[0x30];
    MemoryHeap* heap;
};

struct ClassTraitsObj {
    void* vtbl;
};

struct InstanceTraitsObj {
    void* vtbl;
};

struct ClassObj {
    void* vtbl;
    uint8_t unk8[0x48];
    const char* f0;
    const char* f1;
    const char* f2;
    const char* f3;
};

struct PickableClassTraits {
    ClassTraitsObj* pV;
    PickableClassTraits(ClassTraitsObj* p) : pV(p) {}
};

extern "C" {
extern uint8_t Scaleform_GFx_AS3_fl_display_StageScaleModeCI;
extern uint8_t Scaleform_GFx_AS3_ClassTraits_fl_display_StageScaleMode_vftable;
extern uint8_t Scaleform_GFx_AS3_Classes_fl_display_StageScaleMode_vftable;
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(ClassTraitsObj* self, VM_142231830& vm, const void* ci);
InstanceTraitsObj* Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void* mem, VM_142231830& vm, const void* ci);
void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ClassTraitsObj* ct, InstanceTraitsObj* it);
void Scaleform_GFx_AS3_Class_ctor(ClassObj* self, ClassTraitsObj& ct);
}

// src: PC_PDB_2019 0x142231830
PickableClassTraits MakeClassTraits(VM_142231830& vm) {
    MemoryHeap* heap = vm.heap;
    ClassTraitsObj* ct = (ClassTraitsObj*)heap->Alloc(0xd0, 0);
    if (ct) {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(ct, vm, &Scaleform_GFx_AS3_fl_display_StageScaleModeCI);
        ct->vtbl = &Scaleform_GFx_AS3_ClassTraits_fl_display_StageScaleMode_vftable;
    } else {
        ct = 0;
    }
    PickableClassTraits result(ct);
    void* itMem = heap->Alloc(0xf0, 0);
    InstanceTraitsObj* it = 0;
    if (itMem) {
        it = Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(itMem, vm, &Scaleform_GFx_AS3_fl_display_StageScaleModeCI);
    }
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(result.pV, it);
    ClassObj* cls = (ClassObj*)heap->Alloc(0x70, 0);
    if (cls) {
        Scaleform_GFx_AS3_Class_ctor(cls, *result.pV);
        cls->vtbl = &Scaleform_GFx_AS3_Classes_fl_display_StageScaleMode_vftable;
        cls->f0 = "exactFit";
        cls->f1 = "noBorder";
        cls->f2 = "noScale";
        cls->f3 = "showAll";
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_StageScaleMode_MakeClassTraits

// @f4 0x142231940
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_34 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct ThunkInfo {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_142231940 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_205;

struct UnboxArg {
    VM_142231940* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(VM_142231940& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x142231940
void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_22(
    const void*,
    VM_142231940& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_205.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_205.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_34

// @f4 0x142231c10
namespace ns_Scaleform_GFx_AS3_ThunkFunc6_Func_AS3_Obj_Display_All {
struct Value
{
    union
    {
        uint64_t raw00;
        int32_t bits;
    };
    uint64_t value;
    uint64_t extra;
    uint64_t unk18;
};

struct Local
{
    Value result;
    uint64_t unk20;
    uint8_t unk28;
};

struct Unboxer
{
    uint64_t unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

struct VM_142231c10
{
    uint8_t unk00[0xa8];
    uint8_t flag;
};

struct Defaults
{
    uint8_t unk00[0x40];
    Value optional2;
    Value optional3;
    Value optional4;
    Value optional5;
};

struct ThunkInfo
{
    uint64_t unk00;
    uint64_t unk08;
    uint8_t* table;
};

void Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Display_All_3(Unboxer* self, VM_142231c10* vm, const void* args, uint32_t count, Defaults* defaults, Local* out);
void Scaleform_GFx_AS3_Impl_CoerceInternal(VM_142231c10* vm, const void* typeInfo, Value* out, const Value* in);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Value* value);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* value);
bool Scaleform_GFx_AS3_Value_Convert2Boolean(const Value* value);

extern char Scaleform_GFx_AS3_fl_geom_PointTI;
extern char Scaleform_GFx_AS3_fl_display_BitmapDataTI;
extern int32_t Scaleform_GFx_AS3_ThunkFunc6_Method_part;
extern void (*Scaleform_GFx_AS3_ThunkFunc6_Method)(uint8_t* context, void* a, void* b, void* c, uint64_t d, uint64_t e, uint64_t f, bool g);

static inline void Release(Value* value)
{
    int32_t bitsCopy = value->bits;
    if ((bitsCopy & 0x1f) > 9)
    {
        if ((uint8_t)((uint32_t)bitsCopy >> 9) & 1)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(value);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(value);
    }
}

void Scaleform_GFx_AS3_ThunkFunc6_Func_AS3_Obj_Display_All(void* context, VM_142231c10* vm, ThunkInfo* info, const void* args, uint32_t count, Defaults* defaults)
{
    uint8_t* table = info->table;
    Local local;
    Unboxer unboxer;

    local.result.raw00 = 0;
    local.result.value = 0;
    local.result.extra = 0;
    local.result.unk18 = 0;
    local.unk20 = 0;
    local.unk28 = 0;

    Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Display_All_3(&unboxer, vm, args, count, defaults, &local);

    uint64_t extra3 = 0;

    uint64_t extra1 = 0;
    if (vm->flag == 0 && count > 2)
    {
        local.result.bits = 0;
        local.result.value = 0;
        Scaleform_GFx_AS3_Impl_CoerceInternal(vm, &Scaleform_GFx_AS3_fl_geom_PointTI, &local.result, &defaults->optional2);
        extra1 = local.result.extra;
        Release(&local.result);
    }

    uint64_t extra2 = 0;
    if (vm->flag == 0 && count > 3)
    {
        local.result.bits = 0;
        local.result.value = 0;
        Scaleform_GFx_AS3_Impl_CoerceInternal(vm, &Scaleform_GFx_AS3_fl_display_BitmapDataTI, &local.result, &defaults->optional3);
        extra2 = local.result.extra;
        Release(&local.result);
    }

    if (vm->flag == 0 && count > 4)
    {
        local.result.bits = 0;
        local.result.value = 0;
        Scaleform_GFx_AS3_Impl_CoerceInternal(vm, &Scaleform_GFx_AS3_fl_geom_PointTI, &local.result, &defaults->optional4);
        extra3 = local.result.extra;
        Release(&local.result);
    }

    bool fifth = false;
    if (vm->flag == 0 && count > 5)
        fifth = Scaleform_GFx_AS3_Value_Convert2Boolean(&defaults->optional5);

    if (vm->flag == 0)
        Scaleform_GFx_AS3_ThunkFunc6_Method(table + Scaleform_GFx_AS3_ThunkFunc6_Method_part, unboxer.unk08, unboxer.unk10, unboxer.unk18, extra1, extra2, extra3, fifth);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc6_Func_AS3_Obj_Display_All

// @f4 0x142231e00
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_36 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct ThunkInfo {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_142231e00 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_223;

struct UnboxArg {
    VM_142231e00* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(VM_142231e00& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x142231e00
void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_23(
    const void*,
    VM_142231e00& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_223.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_223.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_36

// @f4 0x142232230
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Display_All_56 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_part_61;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_311)(uint64_t, void*, Object*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Display_All_13(int32_t first, void* second, Object* object, void* value)
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_311(Scaleform_GFx_AS3_ThunkFunc0_Method_part_61 + object->unknown010, value, object, value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Display_All_56

// @f4 0x1422324f0
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_40 {
struct CheckResult { bool ok; };
struct RefCount { uint8_t pad00[0x20]; uint32_t refCount; };
struct Value { uint32_t flags; uint32_t pad04; void* bonus; uint64_t val0; uint64_t val1; };
struct VM_1422324f0 { uint8_t pad00[0xa8]; bool exception; };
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
extern "C" Method Scaleform_GFx_AS3_ThunkFunc1_Method_236;

struct CallState {
    VM_1422324f0& vm;
    Value& result;
    SPtr resVal;
    int32_t a1;
    CallState(VM_1422324f0& v, Value& r) : vm(v), result(r), resVal(), a1(0) {}
};

// Dispatches a 1-argument Scaleform AS3 method returning a smart pointer.
// src: PC_PDB_2019 0x1422324f0
void Func(
    const void* ti,
    VM_1422324f0& vm,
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
        (obj->*Scaleform_GFx_AS3_ThunkFunc1_Method_236)(st.resVal, st.a1);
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
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_40

// @f4 0x1422325f0
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_41 {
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
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_part_54;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_265)(uint64_t target, void* context, uint32_t flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_25(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(buffer);
    if (condition->unknown0a8 == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_265(target + Scaleform_GFx_AS3_ThunkFunc1_Method_part_54, context, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_41

// @f4 0x1422326c0
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_42 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct ThunkInfo {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_1422326c0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_272;

struct UnboxArg {
    VM_1422326c0* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(VM_1422326c0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x1422326c0
void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_26(
    const void*,
    VM_1422326c0& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_272.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_272.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_42

// @f4 0x142232eb0
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_46 {
namespace Scaleform
{
	namespace GFx
	{
		class ASStringManager;

		// Shared, reference-counted string data.
		class ASStringNode
		{
		public:
			const char* pData;			// 00
			ASStringManager* pManager;	// 08
			ASStringNode* pNextAlloc;	// 10
			unsigned RefCount;			// 18
			unsigned HashFlags;			// 1C
			unsigned Size;				// 20

			// Scaleform::GFx::ASStringNode::ReleaseNode
			void ReleaseNode() throw();

			void AddRef()
			{
				++RefCount;
			}

			void Release()
			{
				if (--RefCount == 0)
					ReleaseNode();
			}
		};

		// Owner of all string nodes; holds the empty and null string nodes.
		class ASStringManager
		{
		public:
			char pad00[0x40];
			ASStringNode EmptyStringNode;	// 40
			ASStringNode NullStringNode;	// 68

			ASStringNode* GetEmptyStringNode()
			{
				return &EmptyStringNode;
			}

			ASStringNode* GetNullStringNode()
			{
				return &NullStringNode;
			}
		};

		class ASString
		{
		public:
			ASStringNode* pNode;

			explicit ASString(ASStringNode* node) : pNode(node)
			{
				pNode->AddRef();
			}

			ASString(const ASString& other) : pNode(other.pNode)
			{
				pNode->AddRef();
			}

			void Release()
			{
				pNode->Release();
			}

			ASStringManager* GetManager() const
			{
				return pNode->pManager;
			}

			void AssignNode(ASStringNode* node)
			{
				node->AddRef();
				pNode->Release();
				pNode = node;
			}
		};

		namespace AS3
		{
			struct ThunkInfo;

			namespace Instances
			{
				namespace fl_display
				{
					class DisplayObject;
					class __multiple_inheritance DisplayObjectContainer;
				}
			}

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				SPtr() : pObject(0)
				{
				}
			};

			// Holds the built-in strings of the VM.
			class StringManager
			{
			public:
				char pad000[0x208];
				ASStringManager* pStringManager;	// 208

				ASString CreateEmptyString()
				{
					return ASString(pStringManager->GetEmptyStringNode());
				}
			};

			// Result of a conversion.
			struct CheckResult
			{
				bool Result;
			};

			class Value
			{
			public:
				unsigned long Flags;	// 00
				void* Bonus;			// 08
				void* pObject;			// 10

				enum { kKindMask = 0x1f, kString = 10, kObject = 12, kLastObject = 15 };

				unsigned GetKind() const
				{
					return Flags & kKindMask;
				}

				bool IsNull() const
				{
					unsigned kind = GetKind();
					return (kind - kObject <= kLastObject - kObject || kind == kString) && pObject == 0;
				}

				void* GetObject() const
				{
					return pObject;
				}

				// Scaleform::GFx::AS3::Value::Convert2String
				CheckResult Convert2String(ASString& result) const throw();
			};

			class VM
			{
			public:
				char pad000[0x10];
				StringManager& StringManagerRef;	// 10
				char pad018[0xa8 - 0x18];
				bool HandleException;				// A8

				StringManager& GetStringManager()
				{
					return StringManagerRef;
				}

				bool IsException() const
				{
					return HandleException;
				}
			};

			// Default argument values of a one-argument thunk.
			template <class A0>
			struct DefArgs1
			{
				ASString _0;

				DefArgs1(const ASString& a0) : _0(a0)
				{
				}
			};

			// Unboxed result and first argument of a thunk call.
			template <class R, class A0>
			class UnboxArgV1
			{
			public:
				VM& vm;
				Value& result;
				R r;
				ASString _0;

				UnboxArgV1(VM& v, Value& res, unsigned argc, const Value* argv, const DefArgs1<const ASString&>& da)
					: vm(v), result(res), _0(da._0)
				{
					if (argc > 0)
					{
						const Value& arg = argv[0];
						if (arg.IsNull())
							_0.AssignNode(_0.GetManager()->GetNullStringNode());
						else
							arg.Convert2String(_0);
					}
				}

				// Destructor: releases the result and the argument.
				void Scaleform_GFx_AS3_UnboxArgV1_dtor_AS3_Obj_Display_All_2() throw();
			};

			template <class T, int N, class R, class A0>
			struct ThunkFunc1
			{
				static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv) throw();
			};
		}
	}
}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;
using namespace Scaleform::GFx::AS3::Instances::fl_display;

// The DisplayObjectContainer method the thunk calls.
extern void (DisplayObjectContainer::*Scaleform_GFx_AS3_ThunkFunc1_Method_237)(SPtr<DisplayObject>& result, const ASString& name);

// src: PC_PDB_2019 0x142232eb0
// Calls DisplayObjectContainer method 11 (one string argument, returns a DisplayObject).
template <>
void ThunkFunc1<DisplayObjectContainer, 11, SPtr<DisplayObject>, const ASString&>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv) throw()
{
	DisplayObjectContainer* real_obj = static_cast<DisplayObjectContainer*>(obj.GetObject());
	ASString empty(vm.GetStringManager().pStringManager->GetEmptyStringNode());
	DefArgs1<const ASString&> defaults(empty);
	empty.Release();
	UnboxArgV1<SPtr<DisplayObject>, const ASString&> args(vm, result, argc, argv, defaults);
	if (!vm.IsException())
		(real_obj->*Scaleform_GFx_AS3_ThunkFunc1_Method_237)(args.r, args._0);
	args.Scaleform_GFx_AS3_UnboxArgV1_dtor_AS3_Obj_Display_All_2();
	defaults._0.Release();
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_46

// @f4 0x142233120
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_47 {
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
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_part_50;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_255)(uint64_t target, void* context, uint32_t flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_29(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(buffer);
    if (condition->unknown0a8 == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_255(target + Scaleform_GFx_AS3_ThunkFunc1_Method_part_50, context, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_47

// @f4 0x1422337a0
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Display_All_63 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_part_86;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_417)(uint64_t, void*, Object*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Display_All_14(int32_t first, void* second, Object* object, void* value)
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_417(Scaleform_GFx_AS3_ThunkFunc0_Method_part_86 + object->unknown010, value, object, value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Display_All_63

// @f4 0x142233870
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_50 {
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
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_part_56;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_273)(uint64_t target, void* context, uint32_t flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_31(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(buffer);
    if (condition->unknown0a8 == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_273(target + Scaleform_GFx_AS3_ThunkFunc1_Method_part_56, context, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_50

// @f4 0x1422338d0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_SWFVersion_MakeClassTraits {
struct MemoryHeap {
    void (**vtbl)(void);
    __forceinline void* Alloc(size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap*, size_t, const void*))vtbl[10])(this, sz, info);
    }
};

struct VM_1422338d0 {
    uint8_t unk00[0x30];
    MemoryHeap* heap;
};

struct ClassTraitsObj {
    void* vtbl;
};

struct InstanceTraitsObj {
    void* vtbl;
};

struct ClassObj {
    void* vtbl;
    uint8_t unk8[0x48];
    uint32_t f0;
    uint32_t f1;
    uint32_t f2;
    uint32_t f3;
    uint32_t f4;
    uint32_t f5;
    uint32_t f6;
    uint32_t f7;
    uint32_t f8;
};

struct PickableClassTraits {
    ClassTraitsObj* pV;
    PickableClassTraits(ClassTraitsObj* p) : pV(p) {}
};

extern "C" {
extern uint8_t Scaleform_GFx_AS3_fl_display_SWFVersionCI;
extern uint8_t Scaleform_GFx_AS3_ClassTraits_fl_display_SWFVersion_vftable;
extern uint8_t Scaleform_GFx_AS3_Classes_fl_display_SWFVersion_vftable;
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(ClassTraitsObj* self, VM_1422338d0& vm, const void* ci);
InstanceTraitsObj* Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void* mem, VM_1422338d0& vm, const void* ci);
void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ClassTraitsObj* ct, InstanceTraitsObj* it);
void Scaleform_GFx_AS3_Class_ctor(ClassObj* self, ClassTraitsObj& ct);
}

// src: PC_PDB_2019 0x1422338d0
PickableClassTraits MakeClassTraits(VM_1422338d0& vm) {
    MemoryHeap* heap = vm.heap;
    ClassTraitsObj* ct = (ClassTraitsObj*)heap->Alloc(0xd0, 0);
    if (ct) {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(ct, vm, &Scaleform_GFx_AS3_fl_display_SWFVersionCI);
        ct->vtbl = &Scaleform_GFx_AS3_ClassTraits_fl_display_SWFVersion_vftable;
    } else {
        ct = 0;
    }
    PickableClassTraits result(ct);
    void* itMem = heap->Alloc(0xf0, 0);
    InstanceTraitsObj* it = 0;
    if (itMem) {
        it = Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(itMem, vm, &Scaleform_GFx_AS3_fl_display_SWFVersionCI);
    }
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(result.pV, it);
    ClassObj* cls = (ClassObj*)heap->Alloc(0x78, 0);
    if (cls) {
        Scaleform_GFx_AS3_Class_ctor(cls, *result.pV);
        cls->vtbl = &Scaleform_GFx_AS3_Classes_fl_display_SWFVersion_vftable;
        cls->f0 = 1;
        cls->f1 = 2;
        cls->f2 = 3;
        cls->f3 = 4;
        cls->f4 = 5;
        cls->f5 = 6;
        cls->f6 = 7;
        cls->f7 = 8;
        cls->f8 = 9;
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_SWFVersion_MakeClassTraits

// @f4 0x142233c20
namespace ns_Scaleform_GFx_AS3_ThunkFunc3_Func_AS3_Obj_Display_All_2 {
// src: PC_PDB_2019 0x142233c20
// Scaleform AS3 thunk for BitmapData method 13 (3 numeric arguments): unboxes the arguments (defaults when missing,
// stopping at an exception), calls the method through the thunk's member-function pointer unless the VM is
// handling an exception.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl_display
{
class __multiple_inheritance BitmapData;
}
}

class Value;

typedef void (Instances::fl_display::BitmapData::*BitmapDataMethod)(Value& result, long a0, long a1, unsigned long a2);
extern BitmapDataMethod Scaleform_GFx_AS3_ThunkFunc3_Method_6;   // the thunk's method pointer (code, this adjustment)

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
    Object* GetObject() const { return pObj; }
    CheckResult Convert2Int32(long& result) const;
    CheckResult Convert2UInt32(unsigned long& result) const;

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    Object* pObj;
    void* pV2;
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
    DefArgs1(const A0& ad0) : d0(ad0) {}

    A0 d0;
};

template <class A0, class A1>
struct DefArgs2 : public DefArgs1<A0>
{
    DefArgs2(const A0& ad0, const A1& ad1) : DefArgs1<A0>(ad0), d1(ad1) {}

    A1 d1;
};

template <class A0, class A1, class A2>
struct DefArgs3 : public DefArgs2<A0, A1>
{
    DefArgs3(const A0& ad0, const A1& ad1, const A2& ad2) : DefArgs2<A0, A1>(ad0, ad1), d2(ad2) {}

    A2 d2;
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

template <class R, class A0, class A1, class A2>
struct UnboxArgV3 : public UnboxArgV2<R, A0, A1>
{
    UnboxArgV3(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs3<A0, A1, A2>& da)
        : UnboxArgV2<R, A0, A1>(avm, aresult, argc, argv, da), a2(da.d2)
    {
        if (!avm.IsException() && argc > 2)
            argv[2].Convert2UInt32(a2);
    }

    A2 a2;
};

struct ThunkInfo;

template <class T, int N, class R, class A0, class A1, class A2>
struct ThunkFunc3
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc3<Instances::fl_display::BitmapData, 13, const Value, long, long, unsigned long>::Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result,
    unsigned int argc, const Value* argv)
{
    Instances::fl_display::BitmapData* self = reinterpret_cast<Instances::fl_display::BitmapData*>(obj.GetObject());
    UnboxArgV3<const Value, long, long, unsigned long> args(vm, result, argc, argv, DefArgs3<long, long, unsigned long>(0, 0, 0));
    if (!vm.IsException())
        (self->*Scaleform_GFx_AS3_ThunkFunc3_Method_6)(args.r, args.a0, args.a1, args.a2);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc3_Func_AS3_Obj_Display_All_2

// @f4 0x142234200
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_54 {
extern bool (*Scaleform_GFx_AS3_ThunkFunc1_Method_228)(void* self, bool* out, void* a0);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_part_39;

namespace Scaleform {
namespace GFx {
namespace AS3 {

struct ThunkInfo { char data[0x30]; };
class VM { public: char pad00[0xa8]; bool HandleException; };
struct TypeInfo { char pad[1]; };
extern TypeInfo Scaleform_GFx_AS3_fl_display_DisplayObjectTI;

class Value
{
public:
    Value() throw() : Flags(0), Bonus(0) {}
    ~Value() throw()
    {
        if (IsRefCounted())
            Release();
    }
    enum KindType { kNamespace = 9 };
    KindType GetKind() const { return KindType(Flags & 0x1F); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            ReleaseInternal();
    }
    void ReleaseInternal() throw();
    void AssignUnsafe(bool b) throw()
    {
        VU v;
        Flags = (Flags & 0xffffffe1) | 1;
        v.BValue = b;
        value = v;
    }

    union VU
    {
        bool BValue;
        double NValue;
        void* VObj[2];
    };

    unsigned long Flags;
    void* Bonus;
    VU value;
private:
    void ReleaseWeakRef() throw();
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value) throw();
}

namespace Instances { namespace fl_display { class DisplayObject; } }

template <class Obj, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& unused, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv);
};

struct UnboxArgV1_bool_DO
{
    UnboxArgV1_bool_DO(VM& v, Value& res, unsigned argc, const Value* argv) throw()
        : vm(&v), result(&res), r(false), a0(0)
    {
        if (argc > 0)
        {
            Value t;
            Impl::CoerceInternal(v, Scaleform_GFx_AS3_fl_display_DisplayObjectTI, t, argv[0]);
            a0 = t.value.VObj[0];
        }
    }
    VM* vm;
    Value* result;
    bool r;
    void* a0;
};

// src: PC_PDB_2019 0x142234200
template <>
void ThunkFunc1<Instances::fl_display::DisplayObject, 58, bool, Instances::fl_display::DisplayObject*>::Func(const ThunkInfo& unused, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv)
{
    void* self = obj.value.VObj[0];
    UnboxArgV1_bool_DO a(vm, result, argc, argv);
    if (!vm.HandleException)
        Scaleform_GFx_AS3_ThunkFunc1_Method_228((char*)self + Scaleform_GFx_AS3_ThunkFunc1_Method_part_39, &a.r, a.a0);
    if (!a.vm->HandleException)
    {
        a.result->AssignUnsafe(a.r);
    }
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_54

// @f4 0x142234510
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_8 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_part_63;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_86)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_3(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_86(Scaleform_GFx_AS3_ThunkFunc2_Method_part_63 + object->unknown010, third, fourth, fifth);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_8

// @f4 0x142234620
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_55 {
// Scaleform GFx AS3 method thunk: converts the first argument to an unsigned integer and, unless that
// raised an exception, calls the native method, which writes the result value itself.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

class CheckResult
{
public:
    CheckResult(bool result) : Result(result) {}

    bool Result;
};

class Value
{
public:
    void* GetObject() const { return value; }
    CheckResult Convert2Int32(long& result) const;
    CheckResult Convert2UInt32(unsigned long& result) const;

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

class GASRefCountBase
{
public:
    void* vtable;
    unsigned RefCount;
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

inline void Coerce(const Value& v, long& result) { v.Convert2Int32(result); }
inline void Coerce(const Value& v, unsigned long& result) { v.Convert2UInt32(result); }

// Converted arguments of a one-argument native method that writes its result value directly.
template <class A0>
struct UnboxArgV1
{
    UnboxArgV1(VM& vm, Value& result, unsigned argc, const Value* argv) : _vm(vm), Result(result), a0(0)
    {
        if (argc > 0)
            Coerce(argv[0], a0);
    }

    VM& _vm;
    Value& Result;
    A0 a0;
};

// The native-method thunk for method N of T, returning R and taking A0.
template <class T, size_t N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_display {
class Sprite : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::Sprite::*Scaleform_GFx_AS3_ThunkFunc1_Method_266)(Value& result, long a0);

// src: PC_PDB_2019 0x142234620
template <>
void ThunkFunc1<Instances::fl_display::Sprite, 13, const Value, long>::Func(const ThunkInfo& ti, VM& vm,
    const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_display::Sprite* obj = static_cast<Instances::fl_display::Sprite*>(_this.GetObject());
    UnboxArgV1<long> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*Scaleform_GFx_AS3_ThunkFunc1_Method_266)(args.Result, args.a0);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_55

// @f4 0x142235170
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_9 {
struct CheckResult { bool ok; };
struct Value_142235170 { uint32_t flags; uint32_t pad04; void* bonus; uint64_t val0; uint64_t val1; };
struct VM_142235170 { uint8_t pad00[0xa8]; bool exception; };
struct BaseA { void* a; };
struct BaseB { void* b; };
struct Obj : BaseA, BaseB {};

typedef void (Obj::*Method)(const Value_142235170&, int32_t, int32_t);
extern "C" Method Scaleform_GFx_AS3_ThunkFunc2_Method_87;
extern "C" CheckResult* Scaleform_GFx_AS3_Value_Convert2Int32(const Value_142235170* self, CheckResult* outRet, int32_t* outVal);

struct CallState {
    VM_142235170& vm;
    Value_142235170& result;
    int32_t a1;
    uint32_t pad14;
    int32_t a2;
    CallState(VM_142235170& v, Value_142235170& r) : vm(v), result(r), a1(0) {}
};

// Dispatches a 2-argument Scaleform AS3 method with a const Value result reference.
// src: PC_PDB_2019 0x142235170
void Func(
    const void* ti,
    VM_142235170& vm,
    const Value_142235170& selfVal,
    Value_142235170& result,
    uint32_t argc,
    const Value_142235170* argv)
{
    (void)ti;
    Obj* obj = reinterpret_cast<Obj*>(selfVal.val0);
    CallState st(vm, result);
    if (argc > 0) {
        CheckResult cr;
        Scaleform_GFx_AS3_Value_Convert2Int32(&argv[0], &cr, &st.a1);
    }
    st.a2 = 0x7fffffff;
    if (!vm.exception) {
        if (argc > 1) {
            CheckResult cr;
            Scaleform_GFx_AS3_Value_Convert2Int32(&argv[1], &cr, &st.a2);
        }
        if (!vm.exception) {
            (obj->*Scaleform_GFx_AS3_ThunkFunc2_Method_87)(st.result, st.a1, st.a2);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_9

// @f4 0x1422354e0
namespace ns_Scaleform_GFx_AS3_ThunkFunc4_Func_AS3_Obj_Display_All_2 {
extern void (*Scaleform_GFx_AS3_ThunkFunc4_Method_3)(void* self, void* result, void* bitmap, void* matrix, bool a, bool b);
extern int Scaleform_GFx_AS3_ThunkFunc4_Method_part;

namespace Scaleform {
namespace GFx {
namespace AS3 {

namespace Instances {
namespace fl_display { class Graphics; class BitmapData; }
namespace fl_geom { class Matrix; }
}

struct ThunkInfo
{
    char data[0x30];
};

class VM
{
public:
    char pad[0xa8];
    bool HandleException;
};

class Value
{
public:
    bool Convert2Boolean() const;
    uint32_t Flags;
    char pad[4];
    void* Bonus;
    void* object;
    char pad2[8];
};

template <class A, class B> struct DefArgs2
{
    A _0;
    B _1;
};

template <class A, class B, class C> struct DefArgs3 : public DefArgs2<A, B>
{
    C _2;
};

template <class A, class B, class C, class D> struct DefArgs4 : public DefArgs3<A, B, C>
{
    D _3;
};

template <class T0, class T1, class T2>
class UnboxArgV2
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);
    VM* vm;
    Value* result;
    T1 a0;
    T2 a1;
    void* tail[2];
};

template <class Obj, int N, class R, class A0, class A1, class A2, class A3>
struct ThunkFunc4
{
    static void Func(const ThunkInfo& unused, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv);
};

}
}
}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1422354e0
template <>
void ThunkFunc4<Instances::fl_display::Graphics, 0, const Value, Instances::fl_display::BitmapData*, Instances::fl_geom::Matrix*, bool, bool>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv)
{
    void* self = obj.object;
    DefArgs4<Instances::fl_display::BitmapData*, Instances::fl_geom::Matrix*, bool, bool> def_ags;
    def_ags._0 = 0;
    def_ags._1 = 0;
    const bool d2 = true;
    const bool d3 = false;
    def_ags._2 = d2;
    def_ags._3 = d3;
    UnboxArgV2<const Value, Instances::fl_display::BitmapData*, Instances::fl_geom::Matrix*> args(vm, result, argc, argv, def_ags);
    bool a2 = d2;
    if (!vm.HandleException && argc > 2)
        a2 = argv[2].Convert2Boolean();
    bool a3 = d3;
    if (!vm.HandleException && argc > 3)
        a3 = argv[3].Convert2Boolean();
    if (!vm.HandleException)
        Scaleform_GFx_AS3_ThunkFunc4_Method_3((char*)self + Scaleform_GFx_AS3_ThunkFunc4_Method_part, args.result, args.a0, args.a1, a2, a3);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc4_Func_AS3_Obj_Display_All_2

// @f4 0x142235dd0
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_13 {
extern void (*Scaleform_GFx_AS3_ThunkFunc2_Method_Scaleform_GFx_AS3_Value_u_long_double)(void* self, void* result, unsigned long a0, double a1);
extern int Scaleform_GFx_AS3_ThunkFunc2_Method_part_65;
extern double real_3ff0000000000000;

namespace Scaleform {
namespace GFx {
namespace AS3 {

struct ThunkInfo
{
    char data[0x30];
};

class VM
{
public:
    char pad[0xa8];
    bool HandleException;
};

class CheckResult
{
public:
    CheckResult() throw() {}
    bool ok;
};

class Value
{
public:
    CheckResult Convert2UInt32(unsigned long& v) const;
    CheckResult Convert2Number(double& v) const;
    uint32_t Flags;
    char pad[4];
    void* Bonus;
    void* object;
    void* object2;
};

namespace Instances { namespace fl_display { class Graphics; } }

template <class Obj, int N, class R, class A0, class A1>
struct ThunkFunc2
{
    static void Func(const ThunkInfo& unused, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv);
};

}
}
}

using namespace Scaleform::GFx::AS3;

struct UnboxArgV2
{
    VM* vm;
    Value* result;
    unsigned long a0;
    double a1;
};

// src: PC_PDB_2019 0x142235dd0
template <>
void ThunkFunc2<Instances::fl_display::Graphics, 1, const Value, unsigned long, double>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv)
{
    void* self = obj.object;
    UnboxArgV2 a;
    a.vm = &vm;
    a.result = &result;
    a.a0 = 0;
    if (argc > 0)
        argv[0].Convert2UInt32(a.a0);
    a.a1 = real_3ff0000000000000;
    if (!vm.HandleException && argc > 1)
        argv[1].Convert2Number(a.a1);
    if (!vm.HandleException)
        Scaleform_GFx_AS3_ThunkFunc2_Method_Scaleform_GFx_AS3_Value_u_long_double((char*)self + Scaleform_GFx_AS3_ThunkFunc2_Method_part_65, a.result, a.a0, a.a1);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_13

// @f4 0x142235ef0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_ShaderData_MakeClassTraits {
// src: PC_PDB_2019 0x1422143c0 (twin 0x142235ef0)

struct Heap {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void V4() = 0;
    virtual void V5() = 0;
    virtual void V6() = 0;
    virtual void V7() = 0;
    virtual void V8() = 0;
    virtual void V9() = 0;
    virtual void* Alloc(uint64_t size, uint64_t align) = 0;
};

struct VM_142235ef0 {
    uint64_t f0[6];
    Heap* MHeap;
};

struct Traits {
    void* vftable;
    uint8_t data[200];
};

struct InstTraits {
    void* vftable;
    uint8_t data[232];
};

struct Ctor {
    uint8_t data[80];
};

struct Pickable {
    Traits* p;
    Pickable(Traits* q) : p(q) {}
    Pickable(const Pickable& o) : p(o.p) {}
};

extern "C" void* Scaleform_GFx_AS3_fl_display_ShaderDataCI;
extern "C" void* Scaleform_GFx_AS3_ClassTraits_fl_display_ShaderData_vftable;
extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(Traits* t, VM_142235ef0* vm, void* ci);
extern "C" InstTraits* Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(InstTraits* t, VM_142235ef0* vm, void* ci);
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(Traits* t, InstTraits* it);
extern "C" void Scaleform_GFx_AS3_Class_ctor(Ctor* c, Traits* t);

Pickable Scaleform_GFx_AS3_ClassTraits_fl_display_ShaderData_MakeClassTraits(VM_142235ef0& vm) {
    Heap* heap = vm.MHeap;
    Traits* mem = static_cast<Traits*>(heap->Alloc(0xd0, 0));
    Pickable result(mem ? (Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(mem, &vm, &Scaleform_GFx_AS3_fl_display_ShaderDataCI), mem->vftable = &Scaleform_GFx_AS3_ClassTraits_fl_display_ShaderData_vftable, mem) : nullptr);
    InstTraits* mem2 = static_cast<InstTraits*>(heap->Alloc(0xf0, 0));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(result.p, mem2 ? Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(mem2, &vm, &Scaleform_GFx_AS3_fl_display_ShaderDataCI) : nullptr);
    Ctor* mem3 = static_cast<Ctor*>(heap->Alloc(0x50, 0));
    if (mem3) {
        Scaleform_GFx_AS3_Class_ctor(mem3, result.p);
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_ShaderData_MakeClassTraits

// @f4 0x142236040
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_BlendMode_MakeClassTraits {
namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}
    T* operator->() const { return pV; }
    T& operator*() const { return *pV; }

private:
    T* pV;
};

struct AllocInfo
{
    unsigned int StatId;
};

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    __declspec(nothrow) virtual void* Alloc(size_t size, const AllocInfo* info);
};

namespace GFx
{
namespace AS3
{
struct ClassInfo;
extern const ClassInfo Scaleform_GFx_AS3_fl_display_BlendModeCI;

class VM
{
public:
    MemoryHeap* GetMemoryHeap() const { return MHeap; }

private:
    char VMState[0x30];
    MemoryHeap* MHeap;
};

namespace InstanceTraits
{
class Traits;
}

namespace ClassTraits
{
class Traits
{
public:
    __declspec(nothrow) void SetInstanceTraits(Pickable<InstanceTraits::Traits> traits);

protected:
    const void* VirtualTable;
};
}

extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(ClassTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern "C" InstanceTraits::Traits* Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(InstanceTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_display_BlendMode_vftable[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_display
{
class BlendMode : public Traits
{
private:
    char TraitState[0xe8];
};
}
}

namespace ClassTraits
{
namespace fl
{
class Object : public Traits
{
protected:
    Object(VM& vm, const ClassInfo& info)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, info);
    }
};
}

namespace fl_display
{
class BlendMode : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    BlendMode(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = Scaleform_GFx_AS3_ClassTraits_fl_display_BlendMode_vftable;
    }

    char TraitState[0xc8];
};
}
}

namespace Classes
{
namespace fl_display
{
class BlendMode
{
    friend class ClassTraits::fl_display::BlendMode;

private:
    __declspec(nothrow) explicit BlendMode(ClassTraits::Traits& traits);

    char ClassState[0xc0];
};
}
}

namespace ClassTraits
{
namespace fl_display
{
// src: PC_PDB_2019 0x142236040
Pickable<Traits> BlendMode::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(BlendMode), 0)) BlendMode(vm, Scaleform_GFx_AS3_fl_display_BlendModeCI));
    InstanceTraits::fl_display::BlendMode* instance =
        new (heap->Alloc(sizeof(InstanceTraits::fl_display::BlendMode), 0)) InstanceTraits::fl_display::BlendMode;
    Pickable<InstanceTraits::Traits> instanceTraits(
        instance ? Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(instance, vm, Scaleform_GFx_AS3_fl_display_BlendModeCI) : 0);
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(Classes::fl_display::BlendMode), 0)) Classes::fl_display::BlendMode(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_BlendMode_MakeClassTraits

// @f4 0x142236120
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_14 {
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

void Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Display_All_5(Result* result, Object* object, uint64_t value, int32_t count, uint64_t extra, Aux* aux);

extern int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_part_64;
extern void (*Scaleform_GFx_AS3_ThunkFunc2_Method_89)(uint8_t*, uint64_t, uint64_t, uint64_t);

void Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_4(void* context, Object* object, Source* source, uint64_t value, int32_t count, uint64_t extra)
{
    uint8_t* data = source->unknown010;
    Result result;
    Aux aux = {};
    Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Display_All_5(&result, object, value, count, extra, &aux);
    if (object->unknown0a8 != 0)
        return;
    Scaleform_GFx_AS3_ThunkFunc2_Method_89(data + Scaleform_GFx_AS3_ThunkFunc2_Method_part_64, result.unknown008, result.unknown010, result.unknown018);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_14

// @f4 0x142236560
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_15 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_part_66;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_91)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_5(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_91(Scaleform_GFx_AS3_ThunkFunc2_Method_part_66 + object->unknown010, third, fourth, fifth);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_15

// @f4 0x142236680
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_66 {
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
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_part_51;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_259)(uint64_t target, void* context, uint32_t flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_41(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(buffer);
    if (condition->unknown0a8 == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_259(target + Scaleform_GFx_AS3_ThunkFunc1_Method_part_51, context, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_66

// @f4 0x142236890
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_16 {
// src: PC_PDB_2019 0x142236890
// Scaleform AS3 thunk for DisplayObjectContainer method 19 (int and int arguments, returns a value): unboxes the arguments (defaults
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
namespace fl_display
{
class __multiple_inheritance DisplayObjectContainer;
}
}

class Value;

typedef void (Instances::fl_display::DisplayObjectContainer::*DisplayObjectContainerMethod)(Value& result, long a0, long a1);
extern DisplayObjectContainerMethod Scaleform_GFx_AS3_ThunkFunc2_Method_90;   // the thunk's method pointer (code, this adjustment)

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
void ThunkFunc2<Instances::fl_display::DisplayObjectContainer, 19, const Value, long, long>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                    Value& result, unsigned int argc,
                                                                    const Value* argv)
{
    Instances::fl_display::DisplayObjectContainer* self = reinterpret_cast<Instances::fl_display::DisplayObjectContainer*>(obj.GetObject());
    UnboxArgV2<const Value, long, long> args(
        vm, result, argc, argv,
        DefArgs2<long, long>(0, 0));
    if (!vm.IsException())
        (self->*Scaleform_GFx_AS3_ThunkFunc2_Method_90)(args.r, args.a0, args.a1);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_16

// @f4 0x142236b10
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Display_All_91 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_part_69;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_349)(uint64_t, void*, Object*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Display_All_18(int32_t first, void* second, Object* object, void* value)
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_349(Scaleform_GFx_AS3_ThunkFunc0_Method_part_69 + object->unknown010, value, object, value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Display_All_91

// @f4 0x142236c50
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_InterpolationMethod_MakeClassTraits {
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
extern const ClassInfo Scaleform_GFx_AS3_fl_display_InterpolationMethodCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_display_InterpolationMethod_vftable[];
extern const void* const Scaleform_GFx_AS3_Classes_fl_display_InterpolationMethod_vftable[];
extern const void* const string_2479[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_display {
class InterpolationMethod
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    InterpolationMethod(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_display_InterpolationMethod_vftable;
    }
    static Pickable<InterpolationMethod> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_display {
class InterpolationMethod;
}}

namespace Classes { namespace fl_display {
class InterpolationMethod
{
public:
    const void* const* vtable;
    char pad08[0x48];
    const char* LINEAR_RGB;
    const char* RGB;

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    InterpolationMethod(ClassTraits::fl_display::InterpolationMethod& traits)
    {
        Scaleform_GFx_AS3_Class_ctor(this, &traits);
        vtable = Scaleform_GFx_AS3_Classes_fl_display_InterpolationMethod_vftable;
        LINEAR_RGB = "linearRGB";
        RGB = (const char*)string_2479;
    }
};
}}

}}}

// src: PC_PDB_2019 0x142236c50
Pickable<ClassTraits::fl_display::InterpolationMethod> ClassTraits::fl_display::InterpolationMethod::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<InterpolationMethod> ctr(new (mh) InterpolationMethod(vm, Scaleform_GFx_AS3_fl_display_InterpolationMethodCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_display::InterpolationMethod> itr(static_cast<InstanceTraits::fl_display::InterpolationMethod*>(itrMemory ? Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(itrMemory, vm, Scaleform_GFx_AS3_fl_display_InterpolationMethodCI) : 0));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    Pickable<Classes::fl_display::InterpolationMethod> cl(new (mh) Classes::fl_display::InterpolationMethod(*ctr.pV));
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_InterpolationMethod_MakeClassTraits

// @f4 0x142237040
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_70 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct ThunkInfo {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_142237040 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_209;

struct UnboxArg {
    VM_142237040* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(VM_142237040& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x142237040
void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_45(
    const void*,
    VM_142237040& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_209.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_209.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_70

// @f4 0x1422370d0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_Shader_MakeClassTraits {
// src: PC_PDB_2019 0x1422143c0 (twin 0x1422370d0)

struct Heap {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void V4() = 0;
    virtual void V5() = 0;
    virtual void V6() = 0;
    virtual void V7() = 0;
    virtual void V8() = 0;
    virtual void V9() = 0;
    virtual void* Alloc(uint64_t size, uint64_t align) = 0;
};

struct VM_1422370d0 {
    uint64_t f0[6];
    Heap* MHeap;
};

struct Traits {
    void* vftable;
    uint8_t data[200];
};

struct InstTraits {
    void* vftable;
    uint8_t data[232];
};

struct Ctor {
    uint8_t data[80];
};

struct Pickable {
    Traits* p;
    Pickable(Traits* q) : p(q) {}
    Pickable(const Pickable& o) : p(o.p) {}
};

extern "C" void* Scaleform_GFx_AS3_fl_display_ShaderCI;
extern "C" void* Scaleform_GFx_AS3_ClassTraits_fl_display_Shader_vftable;
extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(Traits* t, VM_1422370d0* vm, void* ci);
extern "C" InstTraits* Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(InstTraits* t, VM_1422370d0* vm, void* ci);
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(Traits* t, InstTraits* it);
extern "C" void Scaleform_GFx_AS3_Class_ctor(Ctor* c, Traits* t);

Pickable Scaleform_GFx_AS3_ClassTraits_fl_display_Shader_MakeClassTraits(VM_1422370d0& vm) {
    Heap* heap = vm.MHeap;
    Traits* mem = static_cast<Traits*>(heap->Alloc(0xd0, 0));
    Pickable result(mem ? (Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(mem, &vm, &Scaleform_GFx_AS3_fl_display_ShaderCI), mem->vftable = &Scaleform_GFx_AS3_ClassTraits_fl_display_Shader_vftable, mem) : nullptr);
    InstTraits* mem2 = static_cast<InstTraits*>(heap->Alloc(0xf0, 0));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(result.p, mem2 ? Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(mem2, &vm, &Scaleform_GFx_AS3_fl_display_ShaderCI) : nullptr);
    Ctor* mem3 = static_cast<Ctor*>(heap->Alloc(0x50, 0));
    if (mem3) {
        Scaleform_GFx_AS3_Class_ctor(mem3, result.p);
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_Shader_MakeClassTraits

// @f4 0x142237480
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_71 {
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
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_part_57;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_276)(uint64_t target, void* context, uint32_t flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_46(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(buffer);
    if (condition->unknown0a8 == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_276(target + Scaleform_GFx_AS3_ThunkFunc1_Method_part_57, context, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_71

// @f4 0x142237590
namespace ns_Scaleform_GFx_AS3_ThunkFunc4_Func_AS3_Obj_Display_All_3 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    uint8_t unk00[0x20];
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct ThunkInfo {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_142237590 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double, double, double, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc4_Method_4;

struct UnboxArgV0 {
    VM_142237590* vm;
    Scaleform::GFx::AS3::Value* result;
    UnboxArgV0(VM_142237590& a_vm, Scaleform::GFx::AS3::Value& a_res) : vm(&a_vm), result(&a_res) {}
};
struct UnboxArgV1 : public UnboxArgV0 {
    double v1;
    UnboxArgV1(VM_142237590& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1) : UnboxArgV0(a_vm, a_res), v1(d1) {
        if (argc > 0) { argv[0].Convert2Number(v1); }
    }
};
struct UnboxArgV2 : public UnboxArgV1 {
    double v2;
    UnboxArgV2(VM_142237590& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2) : UnboxArgV1(a_vm, a_res, argc, argv, d1), v2(d2) {
        if (!a_vm.ExceptionThrown && argc > 1) { argv[1].Convert2Number(v2); }
    }
};
struct UnboxArgV3 : public UnboxArgV2 {
    double v3;
    UnboxArgV3(VM_142237590& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2, double d3) : UnboxArgV2(a_vm, a_res, argc, argv, d1, d2), v3(d3) {
        if (!a_vm.ExceptionThrown && argc > 2) { argv[2].Convert2Number(v3); }
    }
};
struct UnboxArgV4 : public UnboxArgV3 {
    double v4;
    UnboxArgV4(VM_142237590& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2, double d3, double d4) : UnboxArgV3(a_vm, a_res, argc, argv, d1, d2, d3), v4(d4) {
        if (!a_vm.ExceptionThrown && argc > 3) { argv[3].Convert2Number(v4); }
    }
};

// src: PC_PDB_2019 0x142237590
void Scaleform_GFx_AS3_ThunkFunc4_Func_AS3_Obj_Display_All(
    const void*,
    VM_142237590& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArgV4 args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN(), Scaleform_GFx_NumberUtil_NaN(), Scaleform_GFx_NumberUtil_NaN(), Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc4_Method_4.adj;
        Scaleform_GFx_AS3_ThunkFunc4_Method_4.fn(self, *args.result, args.v1, args.v2, args.v3, args.v4);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc4_Func_AS3_Obj_Display_All_3

// @f4 0x142237850
namespace ns_Scaleform_GFx_AS3_ThunkFunc6_Func_AS3_Obj_Display_All_3 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    uint8_t unk00[0x20];
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct ThunkInfo {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_142237850 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double, double, double, double, double, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc6_Method_5;

struct UnboxArgV0 {
    VM_142237850* vm;
    Scaleform::GFx::AS3::Value* result;
    UnboxArgV0(VM_142237850& a_vm, Scaleform::GFx::AS3::Value& a_res) : vm(&a_vm), result(&a_res) {}
};
struct UnboxArgV1 : public UnboxArgV0 {
    double v1;
    UnboxArgV1(VM_142237850& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1) : UnboxArgV0(a_vm, a_res), v1(d1) {
        if (argc > 0) { argv[0].Convert2Number(v1); }
    }
};
struct UnboxArgV2 : public UnboxArgV1 {
    double v2;
    UnboxArgV2(VM_142237850& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2) : UnboxArgV1(a_vm, a_res, argc, argv, d1), v2(d2) {
        if (!a_vm.ExceptionThrown && argc > 1) { argv[1].Convert2Number(v2); }
    }
};
struct UnboxArgV3 : public UnboxArgV2 {
    double v3;
    UnboxArgV3(VM_142237850& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2, double d3) : UnboxArgV2(a_vm, a_res, argc, argv, d1, d2), v3(d3) {
        if (!a_vm.ExceptionThrown && argc > 2) { argv[2].Convert2Number(v3); }
    }
};
struct UnboxArgV4 : public UnboxArgV3 {
    double v4;
    UnboxArgV4(VM_142237850& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2, double d3, double d4) : UnboxArgV3(a_vm, a_res, argc, argv, d1, d2, d3), v4(d4) {
        if (!a_vm.ExceptionThrown && argc > 3) { argv[3].Convert2Number(v4); }
    }
};
struct UnboxArgV5 : public UnboxArgV4 {
    double v5;
    UnboxArgV5(VM_142237850& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2, double d3, double d4, double d5) : UnboxArgV4(a_vm, a_res, argc, argv, d1, d2, d3, d4), v5(d5) {
        if (!a_vm.ExceptionThrown && argc > 4) { argv[4].Convert2Number(v5); }
    }
};
struct UnboxArgV6 : public UnboxArgV5 {
    double v6;
    UnboxArgV6(VM_142237850& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2, double d3, double d4, double d5, double d6) : UnboxArgV5(a_vm, a_res, argc, argv, d1, d2, d3, d4, d5), v6(d6) {
        if (!a_vm.ExceptionThrown && argc > 5) { argv[5].Convert2Number(v6); }
    }
};

// src: PC_PDB_2019 0x142237850
void Scaleform_GFx_AS3_ThunkFunc6_Func_AS3_Obj_Display_All_2(
    const void*,
    VM_142237850& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArgV6 args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN(), Scaleform_GFx_NumberUtil_NaN(), Scaleform_GFx_NumberUtil_NaN(), Scaleform_GFx_NumberUtil_NaN(), Scaleform_GFx_NumberUtil_NaN(), Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc6_Method_5.adj;
        Scaleform_GFx_AS3_ThunkFunc6_Method_5.fn(self, *args.result, args.v1, args.v2, args.v3, args.v4, args.v5, args.v6);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc6_Func_AS3_Obj_Display_All_3

// @f4 0x142237c50
namespace ns_Scaleform_GFx_AS3_ThunkFunc3_Func_AS3_Obj_Display_All_6 {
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

struct VM_142237c50 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr {
    void (*fn)(void*, AS3Value&, double, double, double);
    int32_t adj;
};

extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc3_Method_10;

struct UnboxArgV0 {
    VM_142237c50* vm;
    AS3Value* result;

    UnboxArgV0(VM_142237c50& v, AS3Value& r) : vm(&v), result(&r) {}
};

struct UnboxArgV1 : public UnboxArgV0 {
    double v1;

    UnboxArgV1(VM_142237c50& vm, AS3Value& r, uint32_t argc, const AS3Value* argv, double def)
        : UnboxArgV0(vm, r), v1(def) {
        if (argc > 0) {
            CheckResult cr;
            Scaleform_GFx_AS3_Value_Convert2Number(&argv[0], &cr, v1);
        }
    }
};

struct UnboxArgV2 : public UnboxArgV1 {
    double v2;

    UnboxArgV2(VM_142237c50& vm, AS3Value& r, uint32_t argc, const AS3Value* argv, double def1, double def2)
        : UnboxArgV1(vm, r, argc, argv, def1), v2(def2) {
        if (!vm.ExceptionThrown && argc > 1) {
            CheckResult cr;
            Scaleform_GFx_AS3_Value_Convert2Number(&argv[1], &cr, v2);
        }
    }
};

struct UnboxArgV3 : public UnboxArgV2 {
    double v3;

    UnboxArgV3(VM_142237c50& vm, AS3Value& r, uint32_t argc, const AS3Value* argv, double def1, double def2, double def3)
        : UnboxArgV2(vm, r, argc, argv, def1, def2), v3(def3) {
        if (!vm.ExceptionThrown && argc > 2) {
            CheckResult cr;
            Scaleform_GFx_AS3_Value_Convert2Number(&argv[2], &cr, v3);
        }
    }
};

// src: PC_PDB_2019 0x142237c50
void Scaleform_GFx_AS3_ThunkFunc3_Func_AS3_Obj_Display_All(
    const void*,
    VM_142237c50& vm,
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
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc3_Method_10.adj;
        Scaleform_GFx_AS3_ThunkFunc3_Method_10.fn(self, *args.result, args.v1, args.v2, args.v3);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc3_Func_AS3_Obj_Display_All_6

// @f4 0x142237e60
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_74 {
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
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_part_48;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_252)(uint64_t target, void* context, uint32_t flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_48(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(buffer);
    if (condition->unknown0a8 == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_252(target + Scaleform_GFx_AS3_ThunkFunc1_Method_part_48, context, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_74

// @f4 0x142237f70
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_75 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct ThunkInfo {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_142237f70 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_210;

struct UnboxArg {
    VM_142237f70* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(VM_142237f70& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x142237f70
void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_49(
    const void*,
    VM_142237f70& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_210.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_210.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_75

// @f4 0x1422380f0
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Display_All_101 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_part_62;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_312)(uint64_t, void*, Object*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Display_All_19(int32_t first, void* second, Object* object, void* value)
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_312(Scaleform_GFx_AS3_ThunkFunc0_Method_part_62 + object->unknown010, value, object, value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Display_All_101

// @f4 0x142238110
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_76 {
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
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_part_58;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_277)(uint64_t target, void* context, uint32_t flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_50(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(buffer);
    if (condition->unknown0a8 == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_277(target + Scaleform_GFx_AS3_ThunkFunc1_Method_part_58, context, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_76

// @f4 0x142238170
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_77 {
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
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_part_52;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_261)(uint64_t target, void* context, uint32_t flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_51(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(buffer);
    if (condition->unknown0a8 == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_261(target + Scaleform_GFx_AS3_ThunkFunc1_Method_part_52, context, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_77

// @f4 0x1422381d0
namespace ns_Scaleform_GFx_AS3_ThunkFunc4_Func_AS3_Obj_Display_All_4 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    uint8_t unk00[0x20];
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct ThunkInfo {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_1422381d0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double, double, double, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc4_Method_7;

struct UnboxArgV0 {
    VM_1422381d0* vm;
    Scaleform::GFx::AS3::Value* result;
    UnboxArgV0(VM_1422381d0& a_vm, Scaleform::GFx::AS3::Value& a_res) : vm(&a_vm), result(&a_res) {}
};
struct UnboxArgV1 : public UnboxArgV0 {
    double v1;
    UnboxArgV1(VM_1422381d0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1) : UnboxArgV0(a_vm, a_res), v1(d1) {
        if (argc > 0) { argv[0].Convert2Number(v1); }
    }
};
struct UnboxArgV2 : public UnboxArgV1 {
    double v2;
    UnboxArgV2(VM_1422381d0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2) : UnboxArgV1(a_vm, a_res, argc, argv, d1), v2(d2) {
        if (!a_vm.ExceptionThrown && argc > 1) { argv[1].Convert2Number(v2); }
    }
};
struct UnboxArgV3 : public UnboxArgV2 {
    double v3;
    UnboxArgV3(VM_1422381d0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2, double d3) : UnboxArgV2(a_vm, a_res, argc, argv, d1, d2), v3(d3) {
        if (!a_vm.ExceptionThrown && argc > 2) { argv[2].Convert2Number(v3); }
    }
};
struct UnboxArgV4 : public UnboxArgV3 {
    double v4;
    UnboxArgV4(VM_1422381d0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2, double d3, double d4) : UnboxArgV3(a_vm, a_res, argc, argv, d1, d2, d3), v4(d4) {
        if (!a_vm.ExceptionThrown && argc > 3) { argv[3].Convert2Number(v4); }
    }
};

// src: PC_PDB_2019 0x1422381d0
void Scaleform_GFx_AS3_ThunkFunc4_Func_AS3_Obj_Display_All_2(
    const void*,
    VM_1422381d0& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArgV4 args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN(), Scaleform_GFx_NumberUtil_NaN(), Scaleform_GFx_NumberUtil_NaN(), Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc4_Method_7.adj;
        Scaleform_GFx_AS3_ThunkFunc4_Method_7.fn(self, *args.result, args.v1, args.v2, args.v3, args.v4);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc4_Func_AS3_Obj_Display_All_4

// @f4 0x1422384d0
namespace ns_Scaleform_GFx_AS3_ThunkFunc4_Func_AS3_Obj_Display_All_5 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    uint8_t unk00[0x20];
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct ThunkInfo {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_1422384d0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double, double, double, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc4_Method_5;

struct UnboxArgV0 {
    VM_1422384d0* vm;
    Scaleform::GFx::AS3::Value* result;
    UnboxArgV0(VM_1422384d0& a_vm, Scaleform::GFx::AS3::Value& a_res) : vm(&a_vm), result(&a_res) {}
};
struct UnboxArgV1 : public UnboxArgV0 {
    double v1;
    UnboxArgV1(VM_1422384d0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1) : UnboxArgV0(a_vm, a_res), v1(d1) {
        if (argc > 0) { argv[0].Convert2Number(v1); }
    }
};
struct UnboxArgV2 : public UnboxArgV1 {
    double v2;
    UnboxArgV2(VM_1422384d0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2) : UnboxArgV1(a_vm, a_res, argc, argv, d1), v2(d2) {
        if (!a_vm.ExceptionThrown && argc > 1) { argv[1].Convert2Number(v2); }
    }
};
struct UnboxArgV3 : public UnboxArgV2 {
    double v3;
    UnboxArgV3(VM_1422384d0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2, double d3) : UnboxArgV2(a_vm, a_res, argc, argv, d1, d2), v3(d3) {
        if (!a_vm.ExceptionThrown && argc > 2) { argv[2].Convert2Number(v3); }
    }
};
struct UnboxArgV4 : public UnboxArgV3 {
    double v4;
    UnboxArgV4(VM_1422384d0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2, double d3, double d4) : UnboxArgV3(a_vm, a_res, argc, argv, d1, d2, d3), v4(d4) {
        if (!a_vm.ExceptionThrown && argc > 3) { argv[3].Convert2Number(v4); }
    }
};

// src: PC_PDB_2019 0x1422384d0
void Scaleform_GFx_AS3_ThunkFunc4_Func_AS3_Obj_Display_All_3(
    const void*,
    VM_1422384d0& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArgV4 args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN(), Scaleform_GFx_NumberUtil_NaN(), Scaleform_GFx_NumberUtil_NaN(), Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc4_Method_5.adj;
        Scaleform_GFx_AS3_ThunkFunc4_Method_5.fn(self, *args.result, args.v1, args.v2, args.v3, args.v4);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc4_Func_AS3_Obj_Display_All_5

// @f4 0x142238720
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_17 {
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
struct ThunkInfo;
class Value {
public:
    void* GetObject() const { return VObj; }
    uint32_t Flags;
    void* Bonus;
    void* VObj;    // 10
    void* VObj2;
};
namespace Instances { namespace fl_display {
class ObjectBase { public: virtual ~ObjectBase(); };
class ArrayBase { public: virtual ~ArrayBase(); };
class BitmapData : public ObjectBase, public ArrayBase {
};
}}
template <class T, int N, class R, class A1, class A2>
class ThunkFunc2 {
public:
    static void Func(const ThunkInfo&, VM&, const Value& obj, Value& result, unsigned argc, const Value* argv);
};
}}}

using namespace Scaleform::GFx::AS3;
extern void (Instances::fl_display::BitmapData::*Scaleform_GFx_AS3_ThunkFunc2_Method_78)(Value& result, unsigned argc, const Value* argv);   // Method

// src: PC_PDB_2019 0x142238720
template <>
void ThunkFunc2<Instances::fl_display::BitmapData, 23, Value, unsigned, const Value*>::Func(const ThunkInfo&, VM&, const Value& obj, Value& result, unsigned argc, const Value* argv) {
    Instances::fl_display::BitmapData* self = static_cast<Instances::fl_display::BitmapData*>(obj.GetObject());
    (self->*Scaleform_GFx_AS3_ThunkFunc2_Method_78)(result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_17

// @f4 0x1422387b0
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_18 {
// Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_6: the script-side entry of a native method that takes two numbers: reads the first two arguments as
// numbers (Scaleform_GFx_NumberUtil_NaN's value for each that is missing), stopping once the call has raised an exception, and
// unless it has, calls the method held in Scaleform_GFx_AS3_ThunkFunc2_Method_97 on the target object. Written after the Scaleform GFx source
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

extern void (ScriptObject::*Scaleform_GFx_AS3_ThunkFunc2_Method_97)(ScriptValue& result, double first, double second);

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

void Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_6(const CallInfo& info, ScriptMachine& machine, const ScriptValue& self, ScriptValue& result,
                   uint32_t count, const ScriptValue* arguments)
{
    ScriptObject* object = self.object;
    TwoNumberArguments values(machine, result, count, arguments, Scaleform_GFx_NumberUtil_NaN(), Scaleform_GFx_NumberUtil_NaN());
    if (!machine.exceptionPending)
        (object->*Scaleform_GFx_AS3_ThunkFunc2_Method_97)(values.result, values.first, values.second);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_18

// @f4 0x142238ac0
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_79 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct ThunkInfo {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_142238ac0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_211;

struct UnboxArg {
    VM_142238ac0* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(VM_142238ac0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x142238ac0
void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_52(
    const void*,
    VM_142238ac0& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_211.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_211.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_79

// @f4 0x142238b50
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_JointStyle_MakeClassTraits {
struct MemoryHeap {
    void (**vtbl)(void);
    __forceinline void* Alloc(size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap*, size_t, const void*))vtbl[10])(this, sz, info);
    }
};

struct VM_142238b50 {
    uint8_t unk00[0x30];
    MemoryHeap* heap;
};

struct ClassTraitsObj {
    void* vtbl;
};

struct InstanceTraitsObj {
    void* vtbl;
};

struct ClassObj {
    void* vtbl;
    uint8_t unk8[0x48];
    const char* s0;
    const char* s1;
    const char* s2;
};

struct PickableClassTraits {
    ClassTraitsObj* pV;
    PickableClassTraits(ClassTraitsObj* p) : pV(p) {}
};

extern "C" {
extern uint8_t Scaleform_GFx_AS3_fl_display_JointStyleCI;
extern uint8_t Scaleform_GFx_AS3_ClassTraits_fl_display_JointStyle_vftable;
extern uint8_t Scaleform_GFx_AS3_Classes_fl_display_JointStyle_vftable;
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(ClassTraitsObj* self, VM_142238b50& vm, const void* ci);
InstanceTraitsObj* Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void* mem, VM_142238b50& vm, const void* ci);
void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ClassTraitsObj* ct, InstanceTraitsObj* it);
void Scaleform_GFx_AS3_Class_ctor(ClassObj* self, ClassTraitsObj& ct);
}

// src: PC_PDB_2019 0x142238b50
PickableClassTraits MakeClassTraits(VM_142238b50& vm) {
    MemoryHeap* heap = vm.heap;
    ClassTraitsObj* ct = (ClassTraitsObj*)heap->Alloc(0xd0, 0);
    if (ct) {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(ct, vm, &Scaleform_GFx_AS3_fl_display_JointStyleCI);
        ct->vtbl = &Scaleform_GFx_AS3_ClassTraits_fl_display_JointStyle_vftable;
    } else {
        ct = 0;
    }
    PickableClassTraits result(ct);
    void* itMem = heap->Alloc(0xf0, 0);
    InstanceTraitsObj* it = 0;
    if (itMem) {
        it = Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(itMem, vm, &Scaleform_GFx_AS3_fl_display_JointStyleCI);
    }
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(result.pV, it);
    ClassObj* cls = (ClassObj*)heap->Alloc(0x68, 0);
    if (cls) {
        Scaleform_GFx_AS3_Class_ctor(cls, *result.pV);
        cls->vtbl = &Scaleform_GFx_AS3_Classes_fl_display_JointStyle_vftable;
        cls->s0 = "bevel";
        cls->s1 = "miter";
        cls->s2 = "round";
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_JointStyle_MakeClassTraits

// @f4 0x142238c60
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_80 {
// Scaleform GFx AS3 method thunk: converts the first argument to an unsigned integer and, unless that
// raised an exception, calls the native method, which writes the result value itself.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

class CheckResult
{
public:
    CheckResult(bool result) : Result(result) {}

    bool Result;
};

class Value
{
public:
    void* GetObject() const { return value; }
    CheckResult Convert2Int32(long& result) const;
    CheckResult Convert2UInt32(unsigned long& result) const;

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

class GASRefCountBase
{
public:
    void* vtable;
    unsigned RefCount;
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

inline void Coerce(const Value& v, long& result) { v.Convert2Int32(result); }
inline void Coerce(const Value& v, unsigned long& result) { v.Convert2UInt32(result); }

// Converted arguments of a one-argument native method that writes its result value directly.
template <class A0>
struct UnboxArgV1
{
    UnboxArgV1(VM& vm, Value& result, unsigned argc, const Value* argv) : _vm(vm), Result(result), a0(0)
    {
        if (argc > 0)
            Coerce(argv[0], a0);
    }

    VM& _vm;
    Value& Result;
    A0 a0;
};

// The native-method thunk for method N of T, returning R and taking A0.
template <class T, size_t N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_display {
class Stage : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::Stage::*Scaleform_GFx_AS3_ThunkFunc1_Method_278)(Value& result, long a0);

// src: PC_PDB_2019 0x142238c60
template <>
void ThunkFunc1<Instances::fl_display::Stage, 30, const Value, long>::Func(const ThunkInfo& ti, VM& vm,
    const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_display::Stage* obj = static_cast<Instances::fl_display::Stage*>(_this.GetObject());
    UnboxArgV1<long> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*Scaleform_GFx_AS3_ThunkFunc1_Method_278)(args.Result, args.a0);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_80

// @f4 0x142238e70
namespace ns_Scaleform_GFx_AS3_ThunkFunc5_Func_AS3_Obj_Display_All_3 {
struct CheckResult { bool result; };
struct Value;
extern CheckResult* Scaleform_GFx_AS3_Value_Convert2Int32(const Value* val, CheckResult* cr, int32_t& out);
extern CheckResult* Scaleform_GFx_AS3_Value_Convert2UInt32(const Value* val, CheckResult* cr, uint32_t& out);
extern bool Scaleform_GFx_AS3_Value_Convert2Boolean(const Value* val);

struct VU_142238e70 {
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
    VU_142238e70 value;

};

struct VM_142238e70 {
    uint8_t unk00[0xA8];
    bool handleException;
};

struct BaseA { uint64_t a; };
struct BaseB { uint64_t b; };
struct Target : BaseA, BaseB {};

typedef void (Target::*MethodPtr)(Value&, int32_t, uint32_t, uint32_t, uint32_t, bool);
extern MethodPtr Scaleform_GFx_AS3_ThunkFunc5_Method_Scaleform_GFx_AS3_Value_long_u_long_u_long_u_long_bool;

struct UnboxBase {
    VM_142238e70* vm;
    Value* result;

    __forceinline UnboxBase(VM_142238e70& v, Value& res)
        : vm(&v), result(&res) {}
};
struct UnboxArgV1 : UnboxBase {
    int32_t a1;

    __forceinline UnboxArgV1(VM_142238e70& v, Value& res, uint32_t argc, const Value* argv, int32_t d1)
        : UnboxBase(v, res), a1(d1) {
        if (argc > 0) {
            CheckResult cr; Scaleform_GFx_AS3_Value_Convert2Int32(&argv[0], &cr, a1);
        }
    }
};
struct UnboxArgV2 : UnboxArgV1 {
    uint32_t a2;

    __forceinline UnboxArgV2(VM_142238e70& v, Value& res, uint32_t argc, const Value* argv, int32_t d1, uint32_t d2)
        : UnboxArgV1(v, res, argc, argv, d1), a2(d2) {
        if (!v.handleException && argc > 1) {
            CheckResult cr; Scaleform_GFx_AS3_Value_Convert2UInt32(&argv[1], &cr, a2);
        }
    }
};
struct UnboxArgV3 : UnboxArgV2 {
    uint32_t a3;

    __forceinline UnboxArgV3(VM_142238e70& v, Value& res, uint32_t argc, const Value* argv, int32_t d1, uint32_t d2, uint32_t d3)
        : UnboxArgV2(v, res, argc, argv, d1, d2), a3(d3) {
        if (!v.handleException && argc > 2) {
            CheckResult cr; Scaleform_GFx_AS3_Value_Convert2UInt32(&argv[2], &cr, a3);
        }
    }
};
struct UnboxArgV4 : UnboxArgV3 {
    uint32_t a4;

    __forceinline UnboxArgV4(VM_142238e70& v, Value& res, uint32_t argc, const Value* argv, int32_t d1, uint32_t d2, uint32_t d3, uint32_t d4)
        : UnboxArgV3(v, res, argc, argv, d1, d2, d3), a4(d4) {
        if (!v.handleException && argc > 3) {
            CheckResult cr; Scaleform_GFx_AS3_Value_Convert2UInt32(&argv[3], &cr, a4);
        }
    }
};
struct UnboxArgV5 : UnboxArgV4 {
    bool a5;

    __forceinline UnboxArgV5(VM_142238e70& v, Value& res, uint32_t argc, const Value* argv, int32_t d1, uint32_t d2, uint32_t d3, uint32_t d4, bool d5)
        : UnboxArgV4(v, res, argc, argv, d1, d2, d3, d4), a5(d5) {
        if (!v.handleException && argc > 4) {
            a5 = Scaleform_GFx_AS3_Value_Convert2Boolean(&argv[4]);
        }
    }
};

struct ThunkInfo {};

struct ThunkFunc5 {
    static void Func(const ThunkInfo& ti, VM_142238e70& vm, const Value& _this, Value& result, uint32_t argc, const Value* argv);
};

// src: PC_PDB_2019 0x142238e70
void ThunkFunc5::Func(const ThunkInfo& ti, VM_142238e70& vm, const Value& _this, Value& result, uint32_t argc, const Value* argv) {
    Target* obj = (Target*)_this.value.vptr.p1;
    UnboxArgV5 args(vm, result, argc, argv, 0, 0u, 0xFFu, 7u, false);
    if (!vm.handleException) {
        (obj->*Scaleform_GFx_AS3_ThunkFunc5_Method_Scaleform_GFx_AS3_Value_long_u_long_u_long_u_long_bool)(*args.result, args.a1, args.a2, args.a3, args.a4, args.a5);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc5_Func_AS3_Obj_Display_All_3

// @f4 0x142238fc0
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_19 {
// Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_7: the script-side entry of a native method that takes two numbers: reads the first two arguments as
// numbers (Scaleform_GFx_NumberUtil_NaN's value for each that is missing), stopping once the call has raised an exception, and
// unless it has, calls the method held in Scaleform_GFx_AS3_ThunkFunc2_Method_98 on the target object. Written after the Scaleform GFx source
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

extern void (ScriptObject::*Scaleform_GFx_AS3_ThunkFunc2_Method_98)(ScriptValue& result, double first, double second);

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

void Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_7(const CallInfo& info, ScriptMachine& machine, const ScriptValue& self, ScriptValue& result,
                   uint32_t count, const ScriptValue* arguments)
{
    ScriptObject* object = self.object;
    TwoNumberArguments values(machine, result, count, arguments, Scaleform_GFx_NumberUtil_NaN(), Scaleform_GFx_NumberUtil_NaN());
    if (!machine.exceptionPending)
        (object->*Scaleform_GFx_AS3_ThunkFunc2_Method_98)(values.result, values.first, values.second);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_19

// @f4 0x1422395e0
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_20 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_part_58;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_79)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_8(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_79(Scaleform_GFx_AS3_ThunkFunc2_Method_part_58 + object->unknown010, third, fourth, fifth);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_20

// @f4 0x142239670
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_21 {
// Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_9: the script-side entry of a native method that takes two numbers: reads the first two arguments as
// numbers (Scaleform_GFx_NumberUtil_NaN's value for each that is missing), stopping once the call has raised an exception, and
// unless it has, calls the method held in Scaleform_GFx_AS3_ThunkFunc2_Method_99 on the target object. Written after the Scaleform GFx source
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

extern void (ScriptObject::*Scaleform_GFx_AS3_ThunkFunc2_Method_99)(ScriptValue& result, double first, double second);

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

void Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_9(const CallInfo& info, ScriptMachine& machine, const ScriptValue& self, ScriptValue& result,
                   uint32_t count, const ScriptValue* arguments)
{
    ScriptObject* object = self.object;
    TwoNumberArguments values(machine, result, count, arguments, Scaleform_GFx_NumberUtil_NaN(), Scaleform_GFx_NumberUtil_NaN());
    if (!machine.exceptionPending)
        (object->*Scaleform_GFx_AS3_ThunkFunc2_Method_99)(values.result, values.first, values.second);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_21

// @f4 0x1422397f0
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_82 {
namespace Scaleform
{
	namespace GFx
	{
		double Scaleform_GFx_NumberUtil_NaN();  // NumberUtil::POSITIVE_INFINITY

		namespace AS3
		{
			struct ThunkInfo;
			namespace Instances { namespace fl_display { class DisplayObject; } }

			class CheckResult
			{
			public:
				CheckResult(bool r) : Result(r) {}
				bool Result;
			};

			class VM
			{
			public:
				bool IsException() const { return HandleException; }

				uint8_t unk00[0xA8];
				bool HandleException;  // A8
			};

			class Value
			{
			public:
				CheckResult Convert2Number(double& result) const;

				uint32_t Flags;  // 00
				void* Bonus;     // 08
				void* pObject;   // 10
				void* unk18;     // 18
			};

			template <class T1>
			struct DefArgs1
			{
				DefArgs1(T1 a1) : _1(a1) {}
				T1 _1;
			};

			template <class R, class A1>
			class UnboxArgV1
			{
			public:
				UnboxArgV1(VM& a_vm, Value& a_result, unsigned argc, const Value* argv, const DefArgs1<A1>& defaults) : vm(a_vm), result(a_result), _1(defaults._1)
				{
					if (argc > 0)
						argv[0].Convert2Number(_1);
				}

				VM& vm;         // 00
				Value& result;  // 08
				A1 _1;          // 10
			};

			template <class T, size_t N, class R, class A1>
			struct ThunkFunc1
			{
				static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv);
			};
		}
	}
}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_part_37;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_212)(void* self, Value& result, double a1);

// src: PC_PDB_2019 0x1422397f0
template <>
void ThunkFunc1<Instances::fl_display::DisplayObject, 30, const Value, double>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv)
{
	char* self = static_cast<char*>(obj.pObject);
	UnboxArgV1<const Value, double> args(vm, result, argc, argv, DefArgs1<double>(Scaleform_GFx_NumberUtil_NaN()));
	if (!vm.IsException())
		Scaleform_GFx_AS3_ThunkFunc1_Method_212(self + Scaleform_GFx_AS3_ThunkFunc1_Method_part_37, args.result, args._1);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_82

// @f4 0x142239880
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_83 {
// Scaleform GFx AS3 method thunk: converts the first argument to an unsigned integer and, unless that
// raised an exception, calls the native method, which writes the result value itself.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

class CheckResult
{
public:
    CheckResult(bool result) : Result(result) {}

    bool Result;
};

class Value
{
public:
    void* GetObject() const { return value; }
    CheckResult Convert2Int32(long& result) const;
    CheckResult Convert2UInt32(unsigned long& result) const;

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

class GASRefCountBase
{
public:
    void* vtable;
    unsigned RefCount;
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

inline void Coerce(const Value& v, long& result) { v.Convert2Int32(result); }
inline void Coerce(const Value& v, unsigned long& result) { v.Convert2UInt32(result); }

// Converted arguments of a one-argument native method that writes its result value directly.
template <class A0>
struct UnboxArgV1
{
    UnboxArgV1(VM& vm, Value& result, unsigned argc, const Value* argv) : _vm(vm), Result(result), a0(0)
    {
        if (argc > 0)
            Coerce(argv[0], a0);
    }

    VM& _vm;
    Value& Result;
    A0 a0;
};

// The native-method thunk for method N of T, returning R and taking A0.
template <class T, size_t N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_display {
class Stage : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::Stage::*Scaleform_GFx_AS3_ThunkFunc1_Method_279)(Value& result, long a0);

// src: PC_PDB_2019 0x142239880
template <>
void ThunkFunc1<Instances::fl_display::Stage, 32, const Value, long>::Func(const ThunkInfo& ti, VM& vm,
    const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_display::Stage* obj = static_cast<Instances::fl_display::Stage*>(_this.GetObject());
    UnboxArgV1<long> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*Scaleform_GFx_AS3_ThunkFunc1_Method_279)(args.Result, args.a0);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_83

// @f4 0x1422398f0
namespace ns_Scaleform_GFx_AS3_ThunkFunc4_Func_AS3_Obj_Display_All_6 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    uint8_t unk00[0x20];
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct ThunkInfo {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_1422398f0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double, double, double, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc4_Method_6;

struct UnboxArgV0 {
    VM_1422398f0* vm;
    Scaleform::GFx::AS3::Value* result;
    UnboxArgV0(VM_1422398f0& a_vm, Scaleform::GFx::AS3::Value& a_res) : vm(&a_vm), result(&a_res) {}
};
struct UnboxArgV1 : public UnboxArgV0 {
    double v1;
    UnboxArgV1(VM_1422398f0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1) : UnboxArgV0(a_vm, a_res), v1(d1) {
        if (argc > 0) { argv[0].Convert2Number(v1); }
    }
};
struct UnboxArgV2 : public UnboxArgV1 {
    double v2;
    UnboxArgV2(VM_1422398f0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2) : UnboxArgV1(a_vm, a_res, argc, argv, d1), v2(d2) {
        if (!a_vm.ExceptionThrown && argc > 1) { argv[1].Convert2Number(v2); }
    }
};
struct UnboxArgV3 : public UnboxArgV2 {
    double v3;
    UnboxArgV3(VM_1422398f0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2, double d3) : UnboxArgV2(a_vm, a_res, argc, argv, d1, d2), v3(d3) {
        if (!a_vm.ExceptionThrown && argc > 2) { argv[2].Convert2Number(v3); }
    }
};
struct UnboxArgV4 : public UnboxArgV3 {
    double v4;
    UnboxArgV4(VM_1422398f0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2, double d3, double d4) : UnboxArgV3(a_vm, a_res, argc, argv, d1, d2, d3), v4(d4) {
        if (!a_vm.ExceptionThrown && argc > 3) { argv[3].Convert2Number(v4); }
    }
};

// src: PC_PDB_2019 0x1422398f0
void Scaleform_GFx_AS3_ThunkFunc4_Func_AS3_Obj_Display_All_4(
    const void*,
    VM_1422398f0& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArgV4 args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN(), Scaleform_GFx_NumberUtil_NaN(), Scaleform_GFx_NumberUtil_NaN(), Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc4_Method_6.adj;
        Scaleform_GFx_AS3_ThunkFunc4_Method_6.fn(self, *args.result, args.v1, args.v2, args.v3, args.v4);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc4_Func_AS3_Obj_Display_All_6

// @f4 0x142239b60
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_22 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_part_59;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_80)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_10(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_80(Scaleform_GFx_AS3_ThunkFunc2_Method_part_59 + object->unknown010, third, fourth, fifth);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_22

// @f4 0x142239b80
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_85 {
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
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_part_49;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_253)(uint64_t target, void* context, uint32_t flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_54(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(buffer);
    if (condition->unknown0a8 == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_253(target + Scaleform_GFx_AS3_ThunkFunc1_Method_part_49, context, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_85

// @f4 0x142239be0
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Display_All_119 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_part_73;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_360)(uint64_t, void*, Object*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Display_All_27(int32_t first, void* second, Object* object, void* value)
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_360(Scaleform_GFx_AS3_ThunkFunc0_Method_part_73 + object->unknown010, value, object, value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Display_All_119

// @f4 0x142239c00
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_23 {
// Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_11: the script-side entry of a native method that takes two numbers: reads the first two arguments as
// numbers (Scaleform_GFx_NumberUtil_NaN's value for each that is missing), stopping once the call has raised an exception, and
// unless it has, calls the method held in Scaleform_GFx_AS3_ThunkFunc2_Method_100 on the target object. Written after the Scaleform GFx source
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

extern void (ScriptObject::*Scaleform_GFx_AS3_ThunkFunc2_Method_100)(ScriptValue& result, double first, double second);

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

void Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_11(const CallInfo& info, ScriptMachine& machine, const ScriptValue& self, ScriptValue& result,
                   uint32_t count, const ScriptValue* arguments)
{
    ScriptObject* object = self.object;
    TwoNumberArguments values(machine, result, count, arguments, Scaleform_GFx_NumberUtil_NaN(), Scaleform_GFx_NumberUtil_NaN());
    if (!machine.exceptionPending)
        (object->*Scaleform_GFx_AS3_ThunkFunc2_Method_100)(values.result, values.first, values.second);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_23

// @f4 0x142239f50
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_24 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct ThunkInfo;
class VM;

class Value {
public:
    unsigned long Flags;
    void* Bonus;
    void* VObj;
};

namespace Instances {
namespace fl_display {

class BaseA {
public:
    virtual ~BaseA();
};

class BaseB {
public:
    virtual ~BaseB();
};

class MovieClip : public BaseA, public BaseB {
public:
};

}  // namespace fl_display
}  // namespace Instances

typedef void (Instances::fl_display::MovieClip::*MovieClipMethod)(Value&, unsigned int, const Value*);

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

extern Scaleform::GFx::AS3::MovieClipMethod Scaleform_GFx_AS3_ThunkFunc2_Method_103;

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <typename T, int N, typename R, typename A1, typename A2>
struct ThunkFunc2 {
    static void Func(const ThunkInfo&, VM&, const Value& obj, Value& result, unsigned int argc, const Value* argv);
};

// src: PC_PDB_2019 0x142239f50
template <>
void ThunkFunc2<Instances::fl_display::MovieClip, 12, Value, unsigned int, const Value*>::Func(
    const ThunkInfo&,
    VM&,
    const Value& obj,
    Value& result,
    unsigned int argc,
    const Value* argv) {
    (static_cast<Instances::fl_display::MovieClip*>(obj.VObj)->*Scaleform_GFx_AS3_ThunkFunc2_Method_103)(result, argc, argv);
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_24

// @f4 0x14223a060
namespace ns_Scaleform_GFx_AS3_ThunkFunc6_Func_AS3_Obj_Display_All_4 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    uint8_t unk00[0x20];
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct ThunkInfo {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_14223a060 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double, double, double, double, double, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc6_Method_4;

struct UnboxArgV0 {
    VM_14223a060* vm;
    Scaleform::GFx::AS3::Value* result;
    UnboxArgV0(VM_14223a060& a_vm, Scaleform::GFx::AS3::Value& a_res) : vm(&a_vm), result(&a_res) {}
};
struct UnboxArgV1 : public UnboxArgV0 {
    double v1;
    UnboxArgV1(VM_14223a060& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1) : UnboxArgV0(a_vm, a_res), v1(d1) {
        if (argc > 0) { argv[0].Convert2Number(v1); }
    }
};
struct UnboxArgV2 : public UnboxArgV1 {
    double v2;
    UnboxArgV2(VM_14223a060& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2) : UnboxArgV1(a_vm, a_res, argc, argv, d1), v2(d2) {
        if (!a_vm.ExceptionThrown && argc > 1) { argv[1].Convert2Number(v2); }
    }
};
struct UnboxArgV3 : public UnboxArgV2 {
    double v3;
    UnboxArgV3(VM_14223a060& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2, double d3) : UnboxArgV2(a_vm, a_res, argc, argv, d1, d2), v3(d3) {
        if (!a_vm.ExceptionThrown && argc > 2) { argv[2].Convert2Number(v3); }
    }
};
struct UnboxArgV4 : public UnboxArgV3 {
    double v4;
    UnboxArgV4(VM_14223a060& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2, double d3, double d4) : UnboxArgV3(a_vm, a_res, argc, argv, d1, d2, d3), v4(d4) {
        if (!a_vm.ExceptionThrown && argc > 3) { argv[3].Convert2Number(v4); }
    }
};
struct UnboxArgV5 : public UnboxArgV4 {
    double v5;
    UnboxArgV5(VM_14223a060& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2, double d3, double d4, double d5) : UnboxArgV4(a_vm, a_res, argc, argv, d1, d2, d3, d4), v5(d5) {
        if (!a_vm.ExceptionThrown && argc > 4) { argv[4].Convert2Number(v5); }
    }
};
struct UnboxArgV6 : public UnboxArgV5 {
    double v6;
    UnboxArgV6(VM_14223a060& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2, double d3, double d4, double d5, double d6) : UnboxArgV5(a_vm, a_res, argc, argv, d1, d2, d3, d4, d5), v6(d6) {
        if (!a_vm.ExceptionThrown && argc > 5) { argv[5].Convert2Number(v6); }
    }
};

// src: PC_PDB_2019 0x14223a060
void Scaleform_GFx_AS3_ThunkFunc6_Func_AS3_Obj_Display_All_3(
    const void*,
    VM_14223a060& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArgV6 args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN(), Scaleform_GFx_NumberUtil_NaN(), Scaleform_GFx_NumberUtil_NaN(), Scaleform_GFx_NumberUtil_NaN(), Scaleform_GFx_NumberUtil_NaN(), Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc6_Method_4.adj;
        Scaleform_GFx_AS3_ThunkFunc6_Method_4.fn(self, *args.result, args.v1, args.v2, args.v3, args.v4, args.v5, args.v6);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc6_Func_AS3_Obj_Display_All_4

// @f4 0x14223a240
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_25 {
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

void Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Display_All_11(Result* result, Object* object, uint64_t value, int32_t count, uint64_t extra, Aux* aux);

extern int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_part_70;
extern void (*Scaleform_GFx_AS3_ThunkFunc2_Method_101)(uint8_t*, uint64_t, uint64_t, uint64_t);

void Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_12(void* context, Object* object, Source* source, uint64_t value, int32_t count, uint64_t extra)
{
    uint8_t* data = source->unknown010;
    Result result;
    Aux aux = {};
    Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Display_All_11(&result, object, value, count, extra, &aux);
    if (object->unknown0a8 != 0)
        return;
    Scaleform_GFx_AS3_ThunkFunc2_Method_101(data + Scaleform_GFx_AS3_ThunkFunc2_Method_part_70, result.unknown008, result.unknown010, result.unknown018);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_25

// @f4 0x14223a5e0
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_87 {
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
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_part_59;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_280)(uint64_t target, void* context, uint32_t flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_55(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(buffer);
    if (condition->unknown0a8 == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_280(target + Scaleform_GFx_AS3_ThunkFunc1_Method_part_59, context, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_87

// @f4 0x14223a640
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_88 {
namespace Scaleform { namespace GFx { namespace AS3 {
class VM {
public:
    bool IsException() const { return HandleException; }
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
    bool HandleException;   // a8
};
struct ThunkInfo;
class Value {
public:
    bool Convert2Boolean() const;
    void* GetObject() const { return VObj; }
    uint32_t Flags;
    void* Bonus;
    void* VObj;    // 10
    void* VObj2;
};
namespace Instances { namespace fl_display {
class ObjectBase { public: virtual ~ObjectBase(); };
class ArrayBase { public: virtual ~ArrayBase(); };
class Bitmap : public ObjectBase, public ArrayBase {
};
}}
template <class T, int N, class R, class A0>
class ThunkFunc1 {
public:
    static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv);
};
}}}

using namespace Scaleform::GFx::AS3;
extern void (Instances::fl_display::Bitmap::*Scaleform_GFx_AS3_ThunkFunc1_Method_194)(const Value& result, bool a0);   // Method

// src: PC_PDB_2019 0x14223a640
template <>
void ThunkFunc1<Instances::fl_display::Bitmap, 5, const Value, bool>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv) {
    Instances::fl_display::Bitmap* self = static_cast<Instances::fl_display::Bitmap*>(obj.GetObject());
    bool a0 = false;
    if (argc > 0)
        a0 = argv[0].Convert2Boolean();
    if (!vm.IsException())
        (self->*Scaleform_GFx_AS3_ThunkFunc1_Method_194)(result, a0);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_88

// @f4 0x14223a6a0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_LineScaleMode_MakeClassTraits {
struct MemoryHeap {
    void (**vtbl)(void);
    __forceinline void* Alloc(size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap*, size_t, const void*))vtbl[10])(this, sz, info);
    }
};

struct VM_14223a6a0 {
    uint8_t unk00[0x30];
    MemoryHeap* heap;
};

struct ClassTraitsObj {
    void* vtbl;
};

struct InstanceTraitsObj {
    void* vtbl;
};

struct ClassObj {
    void* vtbl;
    uint8_t unk8[0x48];
    const char* f0;
    const char* f1;
    const char* f2;
    const char* f3;
};

struct PickableClassTraits {
    ClassTraitsObj* pV;
    PickableClassTraits(ClassTraitsObj* p) : pV(p) {}
};

extern "C" {
extern uint8_t Scaleform_GFx_AS3_fl_display_LineScaleModeCI;
extern uint8_t Scaleform_GFx_AS3_ClassTraits_fl_display_LineScaleMode_vftable;
extern uint8_t Scaleform_GFx_AS3_Classes_fl_display_LineScaleMode_vftable;
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(ClassTraitsObj* self, VM_14223a6a0& vm, const void* ci);
InstanceTraitsObj* Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void* mem, VM_14223a6a0& vm, const void* ci);
void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ClassTraitsObj* ct, InstanceTraitsObj* it);
void Scaleform_GFx_AS3_Class_ctor(ClassObj* self, ClassTraitsObj& ct);
}

// src: PC_PDB_2019 0x14223a6a0
PickableClassTraits MakeClassTraits(VM_14223a6a0& vm) {
    MemoryHeap* heap = vm.heap;
    ClassTraitsObj* ct = (ClassTraitsObj*)heap->Alloc(0xd0, 0);
    if (ct) {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(ct, vm, &Scaleform_GFx_AS3_fl_display_LineScaleModeCI);
        ct->vtbl = &Scaleform_GFx_AS3_ClassTraits_fl_display_LineScaleMode_vftable;
    } else {
        ct = 0;
    }
    PickableClassTraits result(ct);
    void* itMem = heap->Alloc(0xf0, 0);
    InstanceTraitsObj* it = 0;
    if (itMem) {
        it = Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(itMem, vm, &Scaleform_GFx_AS3_fl_display_LineScaleModeCI);
    }
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(result.pV, it);
    ClassObj* cls = (ClassObj*)heap->Alloc(0x70, 0);
    if (cls) {
        Scaleform_GFx_AS3_Class_ctor(cls, *result.pV);
        cls->vtbl = &Scaleform_GFx_AS3_Classes_fl_display_LineScaleMode_vftable;
        cls->f0 = "horizontal";
        cls->f1 = "none";
        cls->f2 = "normal";
        cls->f3 = "vertical";
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_LineScaleMode_MakeClassTraits

// @f4 0x14223a7b0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_GradientType_MakeClassTraits {
namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}
    T* operator->() const { return pV; }
    T& operator*() const { return *pV; }

private:
    T* pV;
};

struct AllocInfo
{
    unsigned int StatId;
};

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    __declspec(nothrow) virtual void* Alloc(size_t size, const AllocInfo* info);
};

namespace GFx
{
namespace AS3
{
struct ClassInfo;
extern const ClassInfo Scaleform_GFx_AS3_fl_display_GradientTypeCI;

class VM
{
public:
    MemoryHeap* GetMemoryHeap() const { return MHeap; }

private:
    char VMState[0x30];
    MemoryHeap* MHeap;
};

namespace InstanceTraits
{
class Traits;
}

namespace ClassTraits
{
class Traits
{
public:
    __declspec(nothrow) void SetInstanceTraits(Pickable<InstanceTraits::Traits> traits);

protected:
    const void* VirtualTable;
};
}

extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(ClassTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern "C" InstanceTraits::Traits* Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(InstanceTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_display_GradientType_vftable[];
extern const void* const Scaleform_GFx_AS3_Classes_fl_display_GradientType_vftable[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_display
{
class GradientType : public Traits
{
private:
    char TraitState[0xe8];
};
}
}

namespace ClassTraits
{
namespace fl
{
class Object : public Traits
{
protected:
    Object(VM& vm, const ClassInfo& info)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, info);
    }
};
}

namespace fl_display
{
class GradientType : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    GradientType(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = Scaleform_GFx_AS3_ClassTraits_fl_display_GradientType_vftable;
    }

    char TraitState[0xc8];
};
}
}

class Class
{
public:
    __declspec(nothrow) explicit Class(ClassTraits::Traits& traits);

protected:
    const void* VirtualTable;
    char ClassState[0x48];
};

namespace
{
class GradientTypeClass : public Class
{
public:
    __declspec(nothrow) explicit GradientTypeClass(ClassTraits::Traits& traits) : Class(traits)
    {
        VirtualTable = Scaleform_GFx_AS3_Classes_fl_display_GradientType_vftable;
        linear = "linear";
        radial = "radial";
    }

private:
    const char* linear;
    const char* radial;
};
}

namespace ClassTraits
{
namespace fl_display
{
// src: PC_PDB_2019 0x14223a7b0
Pickable<Traits> GradientType::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(GradientType), 0)) GradientType(vm, Scaleform_GFx_AS3_fl_display_GradientTypeCI));
    InstanceTraits::fl_display::GradientType* instance =
        new (heap->Alloc(sizeof(InstanceTraits::fl_display::GradientType), 0)) InstanceTraits::fl_display::GradientType;
    Pickable<InstanceTraits::Traits> instanceTraits(
        instance ? Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(instance, vm, Scaleform_GFx_AS3_fl_display_GradientTypeCI) : 0);
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(GradientTypeClass), 0)) GradientTypeClass(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_GradientType_MakeClassTraits

// @f4 0x14223a8b0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_ActionScriptVersion_MakeClassTraits {
namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}
    T* operator->() const { return pV; }
    T& operator*() const { return *pV; }

private:
    T* pV;
};

struct AllocInfo
{
    unsigned int StatId;
};

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    __declspec(nothrow) virtual void* Alloc(size_t size, const AllocInfo* info);
};

namespace GFx
{
namespace AS3
{
struct ClassInfo;
extern const ClassInfo Scaleform_GFx_AS3_fl_display_ActionScriptVersionCI;

class VM
{
public:
    MemoryHeap* GetMemoryHeap() const { return MHeap; }

private:
    char VMState[0x30];
    MemoryHeap* MHeap;
};

namespace InstanceTraits
{
class Traits;
}

namespace ClassTraits
{
class Traits
{
public:
    __declspec(nothrow) void SetInstanceTraits(Pickable<InstanceTraits::Traits> traits);

protected:
    const void* VirtualTable;
};
}

extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(ClassTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern "C" InstanceTraits::Traits* Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(InstanceTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_display_ActionScriptVersion_vftable[];
extern const void* const Scaleform_GFx_AS3_Classes_fl_display_ActionScriptVersion_vftable[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_display
{
class ActionScriptVersion : public Traits
{
private:
    char TraitState[0xe8];
};
}
}

namespace ClassTraits
{
namespace fl
{
class Object : public Traits
{
protected:
    Object(VM& vm, const ClassInfo& info)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, info);
    }
};
}

namespace fl_display
{
class ActionScriptVersion : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    ActionScriptVersion(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = Scaleform_GFx_AS3_ClassTraits_fl_display_ActionScriptVersion_vftable;
    }

    char TraitState[0xc8];
};
}
}

class Class
{
public:
    __declspec(nothrow) explicit Class(ClassTraits::Traits& traits);

protected:
    const void* VirtualTable;
    char ClassState[0x48];
};

namespace
{
class ActionScriptVersionClass : public Class
{
public:
    __declspec(nothrow) explicit ActionScriptVersionClass(ClassTraits::Traits& traits) : Class(traits)
    {
        major = 2;
        VirtualTable = Scaleform_GFx_AS3_Classes_fl_display_ActionScriptVersion_vftable;
        minor = 3;
    }

private:
    int major;
    int minor;
};
}

namespace ClassTraits
{
namespace fl_display
{
// src: PC_PDB_2019 0x14223a8b0
Pickable<Traits> ActionScriptVersion::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(ActionScriptVersion), 0)) ActionScriptVersion(vm, Scaleform_GFx_AS3_fl_display_ActionScriptVersionCI));
    InstanceTraits::fl_display::ActionScriptVersion* instance =
        new (heap->Alloc(sizeof(InstanceTraits::fl_display::ActionScriptVersion), 0)) InstanceTraits::fl_display::ActionScriptVersion;
    Pickable<InstanceTraits::Traits> instanceTraits(
        instance ? Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(instance, vm, Scaleform_GFx_AS3_fl_display_ActionScriptVersionCI) : 0);
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(ActionScriptVersionClass), 0)) ActionScriptVersionClass(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_ActionScriptVersion_MakeClassTraits

// @f4 0x14223a9b0
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_26 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_part_67;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_92)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_13(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_92(Scaleform_GFx_AS3_ThunkFunc2_Method_part_67 + object->unknown010, third, fourth, fifth);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_26

// @f4 0x14223ac50
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_28 {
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

void Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Display_All_4(Result* result, Object* object, uint64_t value, int32_t count, uint64_t extra, Aux* aux);

extern int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_part_71;
extern void (*Scaleform_GFx_AS3_ThunkFunc2_Method_102)(uint8_t*, uint64_t, uint64_t, uint64_t);

void Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_14(void* context, Object* object, Source* source, uint64_t value, int32_t count, uint64_t extra)
{
    uint8_t* data = source->unknown010;
    Result result;
    Aux aux = {};
    Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Display_All_4(&result, object, value, count, extra, &aux);
    if (object->unknown0a8 != 0)
        return;
    Scaleform_GFx_AS3_ThunkFunc2_Method_102(data + Scaleform_GFx_AS3_ThunkFunc2_Method_part_71, result.unknown008, result.unknown010, result.unknown018);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_28

// @f4 0x14223acd0
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_29 {
// src: PC_PDB_2019 0x14223acd0
// Scaleform AS3 thunk for BitmapData method 28 (int and int arguments, returns a value): unboxes the arguments (defaults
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
namespace fl_display
{
class __multiple_inheritance BitmapData;
}
}

class Value;

typedef void (Instances::fl_display::BitmapData::*BitmapDataMethod)(Value& result, long a0, long a1);
extern BitmapDataMethod Scaleform_GFx_AS3_ThunkFunc2_Method_81;   // the thunk's method pointer (code, this adjustment)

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
void ThunkFunc2<Instances::fl_display::BitmapData, 28, const Value, long, long>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                    Value& result, unsigned int argc,
                                                                    const Value* argv)
{
    Instances::fl_display::BitmapData* self = reinterpret_cast<Instances::fl_display::BitmapData*>(obj.GetObject());
    UnboxArgV2<const Value, long, long> args(
        vm, result, argc, argv,
        DefArgs2<long, long>(0, 0));
    if (!vm.IsException())
        (self->*Scaleform_GFx_AS3_ThunkFunc2_Method_81)(args.r, args.a0, args.a1);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_29

// @f4 0x14223ae30
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Display_All_126 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_part_70;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_350)(uint64_t, void*, Object*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Display_All_28(int32_t first, void* second, Object* object, void* value)
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_350(Scaleform_GFx_AS3_ThunkFunc0_Method_part_70 + object->unknown010, value, object, value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Display_All_126

// @f4 0x14223b060
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_89 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct ThunkInfo {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_14223b060 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_214;

struct UnboxArg {
    VM_14223b060* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(VM_14223b060& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14223b060
void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_56(
    const void*,
    VM_14223b060& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_214.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_214.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_89

// @f4 0x14223b0f0
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Display_All_127 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_part_74;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_361)(uint64_t, void*, Object*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Display_All_29(int32_t first, void* second, Object* object, void* value)
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_361(Scaleform_GFx_AS3_ThunkFunc0_Method_part_74 + object->unknown010, value, object, value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Display_All_127

// @f4 0x14223b180
namespace ns_Scaleform_GFx_AS3_ThunkFunc3_Func_AS3_Obj_Display_All_8 {
// src: PC_PDB_2019 0x14223b180
// Scaleform AS3 thunk for BitmapData method 29 (3 numeric arguments): unboxes the arguments (defaults when missing,
// stopping at an exception), calls the method through the thunk's member-function pointer unless the VM is
// handling an exception.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl_display
{
class __multiple_inheritance BitmapData;
}
}

class Value;

typedef void (Instances::fl_display::BitmapData::*BitmapDataMethod)(Value& result, long a0, long a1, unsigned long a2);
extern BitmapDataMethod Scaleform_GFx_AS3_ThunkFunc3_Method_8;   // the thunk's method pointer (code, this adjustment)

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
    Object* GetObject() const { return pObj; }
    CheckResult Convert2Int32(long& result) const;
    CheckResult Convert2UInt32(unsigned long& result) const;

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    Object* pObj;
    void* pV2;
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
    DefArgs1(const A0& ad0) : d0(ad0) {}

    A0 d0;
};

template <class A0, class A1>
struct DefArgs2 : public DefArgs1<A0>
{
    DefArgs2(const A0& ad0, const A1& ad1) : DefArgs1<A0>(ad0), d1(ad1) {}

    A1 d1;
};

template <class A0, class A1, class A2>
struct DefArgs3 : public DefArgs2<A0, A1>
{
    DefArgs3(const A0& ad0, const A1& ad1, const A2& ad2) : DefArgs2<A0, A1>(ad0, ad1), d2(ad2) {}

    A2 d2;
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

template <class R, class A0, class A1, class A2>
struct UnboxArgV3 : public UnboxArgV2<R, A0, A1>
{
    UnboxArgV3(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs3<A0, A1, A2>& da)
        : UnboxArgV2<R, A0, A1>(avm, aresult, argc, argv, da), a2(da.d2)
    {
        if (!avm.IsException() && argc > 2)
            argv[2].Convert2UInt32(a2);
    }

    A2 a2;
};

struct ThunkInfo;

template <class T, int N, class R, class A0, class A1, class A2>
struct ThunkFunc3
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc3<Instances::fl_display::BitmapData, 29, const Value, long, long, unsigned long>::Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result,
    unsigned int argc, const Value* argv)
{
    Instances::fl_display::BitmapData* self = reinterpret_cast<Instances::fl_display::BitmapData*>(obj.GetObject());
    UnboxArgV3<const Value, long, long, unsigned long> args(vm, result, argc, argv, DefArgs3<long, long, unsigned long>(0, 0, 0));
    if (!vm.IsException())
        (self->*Scaleform_GFx_AS3_ThunkFunc3_Method_8)(args.r, args.a0, args.a1, args.a2);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc3_Func_AS3_Obj_Display_All_8

// @f4 0x14223b2e0
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_31 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_part_68;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_93)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_15(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_93(Scaleform_GFx_AS3_ThunkFunc2_Method_part_68 + object->unknown010, third, fourth, fifth);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_31

// @f4 0x14223b300
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Display_All_130 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_part_77;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_393)(uint64_t, void*, Object*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Display_All_30(int32_t first, void* second, Object* object, void* value)
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_393(Scaleform_GFx_AS3_ThunkFunc0_Method_part_77 + object->unknown010, value, object, value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Display_All_130

// @f4 0x14223b390
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_90 {
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_part_47;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_248)(intptr_t base, void* arg, uint8_t flag);

uint8_t Scaleform_GFx_AS3_Value_Convert2Boolean(void* arg);

struct Context {
    uint8_t unk00[0xa8];
    uint8_t flag;
};

void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_57(void* unused, Context* context, void* source, void* arg, uint32_t count, void* extra)
{
    void* base = *(void**)((char*)source + 0x10);
    uint8_t result = 1;

    if (count > 0)
        result = Scaleform_GFx_AS3_Value_Convert2Boolean(extra);

    if (context->flag == 0)
    {
        intptr_t offset = Scaleform_GFx_AS3_ThunkFunc1_Method_part_47;
        Scaleform_GFx_AS3_ThunkFunc1_Method_248(offset + (intptr_t)base, arg, result);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_90

// @f4 0x14223b3f0
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_91 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct ThunkInfo {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_14223b3f0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_281;

struct UnboxArg {
    VM_14223b3f0* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(VM_14223b3f0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14223b3f0
void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_58(
    const void*,
    VM_14223b3f0& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_281.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_281.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_91

// @f4 0x14223b480
namespace ns_Scaleform_GFx_AS3_ThunkFunc3_Func_AS3_Obj_Display_All_9 {
// src: PC_PDB_2019 0x14223b480
// Scaleform AS3 thunk for BitmapData method 30 (3 numeric arguments): unboxes the arguments (defaults when missing,
// stopping at an exception), calls the method through the thunk's member-function pointer unless the VM is
// handling an exception.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl_display
{
class __multiple_inheritance BitmapData;
}
}

class Value;

typedef void (Instances::fl_display::BitmapData::*BitmapDataMethod)(Value& result, long a0, long a1, unsigned long a2);
extern BitmapDataMethod Scaleform_GFx_AS3_ThunkFunc3_Method_9;   // the thunk's method pointer (code, this adjustment)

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
    Object* GetObject() const { return pObj; }
    CheckResult Convert2Int32(long& result) const;
    CheckResult Convert2UInt32(unsigned long& result) const;

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    Object* pObj;
    void* pV2;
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
    DefArgs1(const A0& ad0) : d0(ad0) {}

    A0 d0;
};

template <class A0, class A1>
struct DefArgs2 : public DefArgs1<A0>
{
    DefArgs2(const A0& ad0, const A1& ad1) : DefArgs1<A0>(ad0), d1(ad1) {}

    A1 d1;
};

template <class A0, class A1, class A2>
struct DefArgs3 : public DefArgs2<A0, A1>
{
    DefArgs3(const A0& ad0, const A1& ad1, const A2& ad2) : DefArgs2<A0, A1>(ad0, ad1), d2(ad2) {}

    A2 d2;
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

template <class R, class A0, class A1, class A2>
struct UnboxArgV3 : public UnboxArgV2<R, A0, A1>
{
    UnboxArgV3(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs3<A0, A1, A2>& da)
        : UnboxArgV2<R, A0, A1>(avm, aresult, argc, argv, da), a2(da.d2)
    {
        if (!avm.IsException() && argc > 2)
            argv[2].Convert2UInt32(a2);
    }

    A2 a2;
};

struct ThunkInfo;

template <class T, int N, class R, class A0, class A1, class A2>
struct ThunkFunc3
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc3<Instances::fl_display::BitmapData, 30, const Value, long, long, unsigned long>::Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result,
    unsigned int argc, const Value* argv)
{
    Instances::fl_display::BitmapData* self = reinterpret_cast<Instances::fl_display::BitmapData*>(obj.GetObject());
    UnboxArgV3<const Value, long, long, unsigned long> args(vm, result, argc, argv, DefArgs3<long, long, unsigned long>(0, 0, 0));
    if (!vm.IsException())
        (self->*Scaleform_GFx_AS3_ThunkFunc3_Method_9)(args.r, args.a0, args.a1, args.a2);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc3_Func_AS3_Obj_Display_All_9

// @f4 0x14223b570
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_32 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_part_69;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_94)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_16(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_94(Scaleform_GFx_AS3_ThunkFunc2_Method_part_69 + object->unknown010, third, fourth, fifth);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_32

// @f4 0x14223b590
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Display_All_132 {
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			struct ThunkInfo;
			class VM;
			namespace Instances { namespace fl_display { class MovieClip; } }

			class Value
			{
			public:
				uint32_t Flags;  // 00
				void* Bonus;     // 08
				void* pObject;   // 10
				void* unk18;     // 18
			};

			template <class T, size_t N, class R>
			struct ThunkFunc0
			{
				static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv);
			};
		}
	}
}

using namespace Scaleform::GFx::AS3;

extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_part_78;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_394)(void* self, Value& result);

// src: PC_PDB_2019 0x14223b590
template <>
void ThunkFunc0<Instances::fl_display::MovieClip, 16, const Value>::Func(const ThunkInfo&, VM&, const Value& obj, Value& result, unsigned, const Value*)
{
	Scaleform_GFx_AS3_ThunkFunc0_Method_394(static_cast<char*>(obj.pObject) + Scaleform_GFx_AS3_ThunkFunc0_Method_part_78, result);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Display_All_132

// @f4 0x14223b5b0
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_92 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct ThunkInfo {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_14223b5b0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_215;

struct UnboxArg {
    VM_14223b5b0* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(VM_14223b5b0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14223b5b0
void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_59(
    const void*,
    VM_14223b5b0& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_215.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_215.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_92

// @f4 0x14223b640
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_IGraphicsPath_MakeClassTraits {
// src: PC_PDB_2019 0x1422143c0 (twin 0x14223b640)

struct Heap {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void V4() = 0;
    virtual void V5() = 0;
    virtual void V6() = 0;
    virtual void V7() = 0;
    virtual void V8() = 0;
    virtual void V9() = 0;
    virtual void* Alloc(uint64_t size, uint64_t align) = 0;
};

struct VM_14223b640 {
    uint64_t f0[6];
    Heap* MHeap;
};

struct Traits {
    void* vftable;
    uint8_t data[200];
};

struct InstTraits {
    void* vftable;
    uint8_t data[232];
};

struct Ctor {
    uint8_t data[80];
};

struct Pickable {
    Traits* p;
    Pickable(Traits* q) : p(q) {}
    Pickable(const Pickable& o) : p(o.p) {}
};

extern "C" void* Scaleform_GFx_AS3_fl_display_IGraphicsPathCI;
extern "C" void* Scaleform_GFx_AS3_ClassTraits_fl_display_IGraphicsPath_vftable;
extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(Traits* t, VM_14223b640* vm, void* ci);
extern "C" InstTraits* Scaleform_GFx_AS3_InstanceTraits_Interface_ctor(InstTraits* t, VM_14223b640* vm, void* ci);
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(Traits* t, InstTraits* it);
extern "C" void Scaleform_GFx_AS3_Class_ctor(Ctor* c, Traits* t);

Pickable Scaleform_GFx_AS3_ClassTraits_fl_display_IGraphicsPath_MakeClassTraits(VM_14223b640& vm) {
    Heap* heap = vm.MHeap;
    Traits* mem = static_cast<Traits*>(heap->Alloc(0xd0, 0));
    Pickable result(mem ? (Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(mem, &vm, &Scaleform_GFx_AS3_fl_display_IGraphicsPathCI), mem->vftable = &Scaleform_GFx_AS3_ClassTraits_fl_display_IGraphicsPath_vftable, mem) : nullptr);
    InstTraits* mem2 = static_cast<InstTraits*>(heap->Alloc(0xf0, 0));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(result.p, mem2 ? Scaleform_GFx_AS3_InstanceTraits_Interface_ctor(mem2, &vm, &Scaleform_GFx_AS3_fl_display_IGraphicsPathCI) : nullptr);
    Ctor* mem3 = static_cast<Ctor*>(heap->Alloc(0x50, 0));
    if (mem3) {
        Scaleform_GFx_AS3_Class_ctor(mem3, result.p);
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_IGraphicsPath_MakeClassTraits

// @f4 0x14223b860
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_33 {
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

void Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Display_All_8(Result* result, Object* object, uint64_t value, int32_t count, uint64_t extra, Aux* aux);

extern int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_part_60;
extern void (*Scaleform_GFx_AS3_ThunkFunc2_Method_82)(uint8_t*, uint64_t, uint64_t, uint64_t);

void Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_17(void* context, Object* object, Source* source, uint64_t value, int32_t count, uint64_t extra)
{
    uint8_t* data = source->unknown010;
    Result result;
    Aux aux = {};
    Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Display_All_8(&result, object, value, count, extra, &aux);
    if (object->unknown0a8 != 0)
        return;
    Scaleform_GFx_AS3_ThunkFunc2_Method_82(data + Scaleform_GFx_AS3_ThunkFunc2_Method_part_60, result.unknown008, result.unknown010, result.unknown018);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_33

// @f4 0x14223b8e0
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Display_All_133 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_part_79;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_395)(uint64_t, void*, Object*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Display_All_31(int32_t first, void* second, Object* object, void* value)
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_395(Scaleform_GFx_AS3_ThunkFunc0_Method_part_79 + object->unknown010, value, object, value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Display_All_133

// @f4 0x14223b900
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_34 {
// Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_18: the script-side entry of a native method that takes two numbers: reads the first two arguments as
// numbers (Scaleform_GFx_NumberUtil_NaN's value for each that is missing), stopping once the call has raised an exception, and
// unless it has, calls the method held in Scaleform_GFx_AS3_ThunkFunc2_Method_95 on the target object. Written after the Scaleform GFx source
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

extern void (ScriptObject::*Scaleform_GFx_AS3_ThunkFunc2_Method_95)(ScriptValue& result, double first, double second);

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

void Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_18(const CallInfo& info, ScriptMachine& machine, const ScriptValue& self, ScriptValue& result,
                   uint32_t count, const ScriptValue* arguments)
{
    ScriptObject* object = self.object;
    TwoNumberArguments values(machine, result, count, arguments, Scaleform_GFx_NumberUtil_NaN(), Scaleform_GFx_NumberUtil_NaN());
    if (!machine.exceptionPending)
        (object->*Scaleform_GFx_AS3_ThunkFunc2_Method_95)(values.result, values.first, values.second);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_34

// @f4 0x14223ba40
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_StageAlign_MakeClassTraits {
namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}
    T* operator->() const { return pV; }
    T& operator*() const { return *pV; }

private:
    T* pV;
};

struct AllocInfo
{
    unsigned int StatId;
};

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    __declspec(nothrow) virtual void* Alloc(size_t size, const AllocInfo* info);
};

namespace GFx
{
namespace AS3
{
struct ClassInfo;
extern const ClassInfo Scaleform_GFx_AS3_fl_display_StageAlignCI;

class VM
{
public:
    MemoryHeap* GetMemoryHeap() const { return MHeap; }

private:
    char VMState[0x30];
    MemoryHeap* MHeap;
};

namespace InstanceTraits
{
class Traits;
}

namespace ClassTraits
{
class Traits
{
public:
    __declspec(nothrow) void SetInstanceTraits(Pickable<InstanceTraits::Traits> traits);

protected:
    const void* VirtualTable;
};
}

extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(ClassTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern "C" InstanceTraits::Traits* Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(InstanceTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_display_StageAlign_vftable[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_display
{
class StageAlign : public Traits
{
private:
    char TraitState[0xe8];
};
}
}

namespace ClassTraits
{
namespace fl
{
class Object : public Traits
{
protected:
    Object(VM& vm, const ClassInfo& info)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, info);
    }
};
}

namespace fl_display
{
class StageAlign : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    StageAlign(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = Scaleform_GFx_AS3_ClassTraits_fl_display_StageAlign_vftable;
    }

    char TraitState[0xc8];
};
}
}

namespace Classes
{
namespace fl_display
{
class StageAlign
{
    friend class ClassTraits::fl_display::StageAlign;

private:
    __declspec(nothrow) explicit StageAlign(ClassTraits::Traits& traits);

    char ClassState[0x90];
};
}
}

namespace ClassTraits
{
namespace fl_display
{
// src: PC_PDB_2019 0x14223ba40
Pickable<Traits> StageAlign::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(StageAlign), 0)) StageAlign(vm, Scaleform_GFx_AS3_fl_display_StageAlignCI));
    InstanceTraits::fl_display::StageAlign* instance =
        new (heap->Alloc(sizeof(InstanceTraits::fl_display::StageAlign), 0)) InstanceTraits::fl_display::StageAlign;
    Pickable<InstanceTraits::Traits> instanceTraits(
        instance ? Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(instance, vm, Scaleform_GFx_AS3_fl_display_StageAlignCI) : 0);
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(Classes::fl_display::StageAlign), 0)) Classes::fl_display::StageAlign(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_StageAlign_MakeClassTraits

// @f4 0x14223bc90
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_36 {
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

void Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Display_All_10(Result* result, Object* object, uint64_t value, int32_t count, uint64_t extra, Aux* aux);

extern int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_part_61;
extern void (*Scaleform_GFx_AS3_ThunkFunc2_Method_83)(uint8_t*, uint64_t, uint64_t, uint64_t);

void Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_19(void* context, Object* object, Source* source, uint64_t value, int32_t count, uint64_t extra)
{
    uint8_t* data = source->unknown010;
    Result result;
    Aux aux = {};
    Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Display_All_10(&result, object, value, count, extra, &aux);
    if (object->unknown0a8 != 0)
        return;
    Scaleform_GFx_AS3_ThunkFunc2_Method_83(data + Scaleform_GFx_AS3_ThunkFunc2_Method_part_61, result.unknown008, result.unknown010, result.unknown018);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_36

// @f4 0x14223bd10
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Display_All_135 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_part_80;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_396)(uint64_t, void*, Object*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Display_All_32(int32_t first, void* second, Object* object, void* value)
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_396(Scaleform_GFx_AS3_ThunkFunc0_Method_part_80 + object->unknown010, value, object, value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Display_All_135

// @f4 0x14223bd30
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_94 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct ThunkInfo {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_14223bd30 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_216;

struct UnboxArg {
    VM_14223bd30* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(VM_14223bd30& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14223bd30
void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_61(
    const void*,
    VM_14223bd30& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_216.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_216.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Display_All_94

// @f4 0x14223bdc0
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_37 {
// Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_20: the script-side entry of a native method that takes two numbers: reads the first two arguments as
// numbers (Scaleform_GFx_NumberUtil_NaN's value for each that is missing), stopping once the call has raised an exception, and
// unless it has, calls the method held in Scaleform_GFx_AS3_ThunkFunc2_Method_96 on the target object. Written after the Scaleform GFx source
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

extern void (ScriptObject::*Scaleform_GFx_AS3_ThunkFunc2_Method_96)(ScriptValue& result, double first, double second);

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

void Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_20(const CallInfo& info, ScriptMachine& machine, const ScriptValue& self, ScriptValue& result,
                   uint32_t count, const ScriptValue* arguments)
{
    ScriptObject* object = self.object;
    TwoNumberArguments values(machine, result, count, arguments, Scaleform_GFx_NumberUtil_NaN(), Scaleform_GFx_NumberUtil_NaN());
    if (!machine.exceptionPending)
        (object->*Scaleform_GFx_AS3_ThunkFunc2_Method_96)(values.result, values.first, values.second);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_37

// @f4 0x14223be90
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_SpreadMethod_MakeClassTraits {
struct MemoryHeap {
    void (**vtbl)(void);
    __forceinline void* Alloc(size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap*, size_t, const void*))vtbl[10])(this, sz, info);
    }
};

struct VM_14223be90 {
    uint8_t unk00[0x30];
    MemoryHeap* heap;
};

struct ClassTraitsObj {
    void* vtbl;
};

struct InstanceTraitsObj {
    void* vtbl;
};

struct ClassObj {
    void* vtbl;
    uint8_t unk8[0x48];
    const char* s0;
    const char* s1;
    const char* s2;
};

struct PickableClassTraits {
    ClassTraitsObj* pV;
    PickableClassTraits(ClassTraitsObj* p) : pV(p) {}
};

extern "C" {
extern uint8_t Scaleform_GFx_AS3_fl_display_SpreadMethodCI;
extern uint8_t Scaleform_GFx_AS3_ClassTraits_fl_display_SpreadMethod_vftable;
extern uint8_t Scaleform_GFx_AS3_Classes_fl_display_SpreadMethod_vftable;
extern uint8_t string_1556;
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(ClassTraitsObj* self, VM_14223be90& vm, const void* ci);
InstanceTraitsObj* Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void* mem, VM_14223be90& vm, const void* ci);
void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ClassTraitsObj* ct, InstanceTraitsObj* it);
void Scaleform_GFx_AS3_Class_ctor(ClassObj* self, ClassTraitsObj& ct);
}

// src: PC_PDB_2019 0x14223be90
PickableClassTraits MakeClassTraits(VM_14223be90& vm) {
    MemoryHeap* heap = vm.heap;
    ClassTraitsObj* ct = (ClassTraitsObj*)heap->Alloc(0xd0, 0);
    if (ct) {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(ct, vm, &Scaleform_GFx_AS3_fl_display_SpreadMethodCI);
        ct->vtbl = &Scaleform_GFx_AS3_ClassTraits_fl_display_SpreadMethod_vftable;
    } else {
        ct = 0;
    }
    PickableClassTraits result(ct);
    void* itMem = heap->Alloc(0xf0, 0);
    InstanceTraitsObj* it = 0;
    if (itMem) {
        it = Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(itMem, vm, &Scaleform_GFx_AS3_fl_display_SpreadMethodCI);
    }
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(result.pV, it);
    ClassObj* cls = (ClassObj*)heap->Alloc(0x68, 0);
    if (cls) {
        Scaleform_GFx_AS3_Class_ctor(cls, *result.pV);
        cls->vtbl = &Scaleform_GFx_AS3_Classes_fl_display_SpreadMethod_vftable;
        cls->s0 = (const char*)&string_1556;
        cls->s1 = "reflect";
        cls->s2 = "repeat";
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_SpreadMethod_MakeClassTraits

// @f4 0x14223bfa0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_PixelSnapping_MakeClassTraits {
struct MemoryHeap {
    void (**vtbl)(void);
    __forceinline void* Alloc(size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap*, size_t, const void*))vtbl[10])(this, sz, info);
    }
};

struct VM_14223bfa0 {
    uint8_t unk00[0x30];
    MemoryHeap* heap;
};

struct ClassTraitsObj {
    void* vtbl;
};

struct InstanceTraitsObj {
    void* vtbl;
};

struct ClassObj {
    void* vtbl;
    uint8_t unk8[0x48];
    const char* s0;
    const char* s1;
    const char* s2;
};

struct PickableClassTraits {
    ClassTraitsObj* pV;
    PickableClassTraits(ClassTraitsObj* p) : pV(p) {}
};

extern "C" {
extern uint8_t Scaleform_GFx_AS3_fl_display_PixelSnappingCI;
extern uint8_t Scaleform_GFx_AS3_ClassTraits_fl_display_PixelSnapping_vftable;
extern uint8_t Scaleform_GFx_AS3_Classes_fl_display_PixelSnapping_vftable;
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(ClassTraitsObj* self, VM_14223bfa0& vm, const void* ci);
InstanceTraitsObj* Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void* mem, VM_14223bfa0& vm, const void* ci);
void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ClassTraitsObj* ct, InstanceTraitsObj* it);
void Scaleform_GFx_AS3_Class_ctor(ClassObj* self, ClassTraitsObj& ct);
}

// src: PC_PDB_2019 0x14223bfa0
PickableClassTraits MakeClassTraits(VM_14223bfa0& vm) {
    MemoryHeap* heap = vm.heap;
    ClassTraitsObj* ct = (ClassTraitsObj*)heap->Alloc(0xd0, 0);
    if (ct) {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(ct, vm, &Scaleform_GFx_AS3_fl_display_PixelSnappingCI);
        ct->vtbl = &Scaleform_GFx_AS3_ClassTraits_fl_display_PixelSnapping_vftable;
    } else {
        ct = 0;
    }
    PickableClassTraits result(ct);
    void* itMem = heap->Alloc(0xf0, 0);
    InstanceTraitsObj* it = 0;
    if (itMem) {
        it = Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(itMem, vm, &Scaleform_GFx_AS3_fl_display_PixelSnappingCI);
    }
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(result.pV, it);
    ClassObj* cls = (ClassObj*)heap->Alloc(0x68, 0);
    if (cls) {
        Scaleform_GFx_AS3_Class_ctor(cls, *result.pV);
        cls->vtbl = &Scaleform_GFx_AS3_Classes_fl_display_PixelSnapping_vftable;
        cls->s0 = "always";
        cls->s1 = "auto";
        cls->s2 = "never";
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_PixelSnapping_MakeClassTraits

// @f4 0x14223c350
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_38 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_part_62;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_84)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_21(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_84(Scaleform_GFx_AS3_ThunkFunc2_Method_part_62 + object->unknown010, third, fourth, fifth);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_38

// @f4 0x14223c370
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_IGraphicsData_MakeClassTraits {
// src: PC_PDB_2019 0x1422143c0 (twin 0x14223c370)

struct Heap {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void V4() = 0;
    virtual void V5() = 0;
    virtual void V6() = 0;
    virtual void V7() = 0;
    virtual void V8() = 0;
    virtual void V9() = 0;
    virtual void* Alloc(uint64_t size, uint64_t align) = 0;
};

struct VM_14223c370 {
    uint64_t f0[6];
    Heap* MHeap;
};

struct Traits {
    void* vftable;
    uint8_t data[200];
};

struct InstTraits {
    void* vftable;
    uint8_t data[232];
};

struct Ctor {
    uint8_t data[80];
};

struct Pickable {
    Traits* p;
    Pickable(Traits* q) : p(q) {}
    Pickable(const Pickable& o) : p(o.p) {}
};

extern "C" void* Scaleform_GFx_AS3_fl_display_IGraphicsDataCI;
extern "C" void* Scaleform_GFx_AS3_ClassTraits_fl_display_IGraphicsData_vftable;
extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(Traits* t, VM_14223c370* vm, void* ci);
extern "C" InstTraits* Scaleform_GFx_AS3_InstanceTraits_Interface_ctor(InstTraits* t, VM_14223c370* vm, void* ci);
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(Traits* t, InstTraits* it);
extern "C" void Scaleform_GFx_AS3_Class_ctor(Ctor* c, Traits* t);

Pickable Scaleform_GFx_AS3_ClassTraits_fl_display_IGraphicsData_MakeClassTraits(VM_14223c370& vm) {
    Heap* heap = vm.MHeap;
    Traits* mem = static_cast<Traits*>(heap->Alloc(0xd0, 0));
    Pickable result(mem ? (Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(mem, &vm, &Scaleform_GFx_AS3_fl_display_IGraphicsDataCI), mem->vftable = &Scaleform_GFx_AS3_ClassTraits_fl_display_IGraphicsData_vftable, mem) : nullptr);
    InstTraits* mem2 = static_cast<InstTraits*>(heap->Alloc(0xf0, 0));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(result.p, mem2 ? Scaleform_GFx_AS3_InstanceTraits_Interface_ctor(mem2, &vm, &Scaleform_GFx_AS3_fl_display_IGraphicsDataCI) : nullptr);
    Ctor* mem3 = static_cast<Ctor*>(heap->Alloc(0x50, 0));
    if (mem3) {
        Scaleform_GFx_AS3_Class_ctor(mem3, result.p);
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_IGraphicsData_MakeClassTraits

// @f4 0x14223c450
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Display_All_136 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_part_81;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_397)(uint64_t, void*, Object*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Display_All_33(int32_t first, void* second, Object* object, void* value)
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_397(Scaleform_GFx_AS3_ThunkFunc0_Method_part_81 + object->unknown010, value, object, value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Display_All_136

// @f4 0x14223c590
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_BitmapDataChannel_MakeClassTraits {
// src: PC_PDB_2019 0x14223c590
// Scaleform::GFx::AS3::ClassTraits::fl_display::BitmapDataChannel::MakeClassTraits

// Memory allocator exposing its allocation routine in virtual slot 0x50.  src: reasoned name (vtable slot).
struct AllocatorVTable {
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

struct Allocator {
    AllocatorVTable* vtable;
};

struct Context {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Allocator* allocator;
};

struct Result {
    void* first;
};

extern "C" {
extern char Scaleform_GFx_AS3_fl_display_BitmapDataChannelCI[];
extern char Scaleform_GFx_AS3_ClassTraits_fl_display_BitmapDataChannel_vftable[];
extern char Scaleform_GFx_AS3_Classes_fl_display_BitmapDataChannel_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void* object, Context* context, const void* tag);
void* Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void* object, Context* context, const void* tag);
void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(void* first, void* second);
void Scaleform_GFx_AS3_Class_ctor(void* object, void* first);
}

Result* Scaleform_GFx_AS3_ClassTraits_fl_display_BitmapDataChannel_MakeClassTraits(Result* result, Context* context)
{
    void* first;
    void* second = nullptr;
    Allocator* allocator = context->allocator;
    if (void* p = allocator->vtable->allocate(allocator, 0xd0, 0))
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(p, context, &Scaleform_GFx_AS3_fl_display_BitmapDataChannelCI);
        *(void**)p = &Scaleform_GFx_AS3_ClassTraits_fl_display_BitmapDataChannel_vftable;
        first = p;
    }
    else
    {
        first = nullptr;
    }

    AllocatorVTable* vtable = allocator->vtable;
    result->first = first;
    if (void* q = vtable->allocate(allocator, 0xf0, 0))
    {
        second = Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(q, context, &Scaleform_GFx_AS3_fl_display_BitmapDataChannelCI);
    }
    else
    {
        second = nullptr;
    }
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(result->first, second);

    if (void* r = allocator->vtable->allocate(allocator, 0x60, 0))
    {
        Scaleform_GFx_AS3_Class_ctor(r, result->first);
        *(void**)r = &Scaleform_GFx_AS3_Classes_fl_display_BitmapDataChannel_vftable;
        *(uint32_t*)((char*)r + 0x50) = 8;
        *(uint32_t*)((char*)r + 0x54) = 4;
        *(uint32_t*)((char*)r + 0x58) = 2;
        *(uint32_t*)((char*)r + 0x5c) = 1;
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_BitmapDataChannel_MakeClassTraits

// @f4 0x14223c690
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Display_All_139 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_part_82;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_398)(uint64_t, void*, Object*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Display_All_34(int32_t first, void* second, Object* object, void* value)
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_398(Scaleform_GFx_AS3_ThunkFunc0_Method_part_82 + object->unknown010, value, object, value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Display_All_139

// @f4 0x14223c760
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_39 {
struct CountedNode {
    uint8_t pad18[0x18];
    int32_t refCount;
};

struct Container {
    uint8_t pad00[0x40];
    CountedNode node;
};

struct Holder {
    uint8_t pad00[0x208];
    Container* container;
};

struct VmContext {
    uint8_t pad00[0x10];
    Holder* holder;
    uint8_t pad18[0x90];
    uint8_t flag;
};

struct ObjContext {
    uint8_t pad00[0x10];
    uint8_t* base;
};

extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(CountedNode* node);

struct ASString {
    CountedNode* pNode;
};

struct Args {
    uint64_t pad00;
    uint64_t arg0;
    uint64_t arg1;
    CountedNode* result;
};

struct DefArgs {
    uint64_t pad00;
    ASString result;
};

typedef void (*DispatchFn)(uint8_t*, uint64_t, uint64_t, CountedNode**);

extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_part_74;
extern "C" DispatchFn Scaleform_GFx_AS3_ThunkFunc2_Method_108;

extern "C" __declspec(noalias) void Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Display_All_6(Args* args, VmContext* vm, void* arg, uint32_t argc, void* argv, DefArgs* defArgs);

static inline void Help_1(Args& args)
{
    CountedNode* resultNode = args.result;
    if (--resultNode->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(resultNode);
}

void Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_22(void* formal, VmContext* vm, ObjContext* obj, void* result, uint32_t argc, const void* argv)
{
    ASString str;
    str.pNode = (CountedNode*)((uint8_t*)vm->holder->container + 0x40);
    void* arg = result;
    uint8_t* base = (&obj->base)[0];
    VmContext* vmCopy = vm;

    DefArgs defArgs;
    defArgs.pad00 = 0;
    defArgs.result = str;

    if (++str.pNode->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(str.pNode);

    {
      Args args;
      Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Display_All_6(&args, vmCopy, arg, argc, (void*)argv, &defArgs);

      if (vmCopy->flag == 0) {
          int64_t offset = Scaleform_GFx_AS3_ThunkFunc2_Method_part_74;
          auto t1 = args.arg1;
          Scaleform_GFx_AS3_ThunkFunc2_Method_108(base + offset, args.arg0, t1, &args.result);
      }

      Help_1(args);
    }

    if (--str.pNode->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(str.pNode);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Display_All_39

// @f4 0x14223caa0
namespace ns_Scaleform_GFx_AS3_Value_ctor_AS3_Obj_Display_All {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(Object*, void*);

void* Scaleform_GFx_AS3_Value_ctor_AS3_Obj_Display_All(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(apArg1, apArg2->m0);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_ctor_AS3_Obj_Display_All

// @f4 0x14223cad0
namespace ns_Scaleform_GFx_AS3_Value_ctor_AS3_Obj_Display_All_2 {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(Object*, void*);

void* Scaleform_GFx_AS3_Value_ctor_AS3_Obj_Display_All_2(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(apArg1, apArg2->m0);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_ctor_AS3_Obj_Display_All_2

// @f4 0x14223cb00
namespace ns_Scaleform_GFx_AS3_Value_ctor_AS3_Obj_Display_All_3 {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(Object*, void*);

void* Scaleform_GFx_AS3_Value_ctor_AS3_Obj_Display_All_3(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(apArg1, apArg2->m0);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_ctor_AS3_Obj_Display_All_3

// @f4 0x14223cb30
namespace ns_Scaleform_GFx_AS3_Value_ctor_AS3_Obj_Display_All_4 {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(Object*, void*);

void* Scaleform_GFx_AS3_Value_ctor_AS3_Obj_Display_All_4(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(apArg1, apArg2->m0);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_ctor_AS3_Obj_Display_All_4

// @f4 0x14223cb60
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Display_All {
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Display_All(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Display_All

// @f4 0x14223cb80
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Display_All_2 {
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Display_All_2(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Display_All_2

// @f4 0x14223cba0
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Display_All_3 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Object(void*, void*);

void* Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Display_All_3(void* apArg1, Object* apArg2)
{
    Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Object(apArg1, apArg2->m0);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Display_All_3

// @f4 0x14223cbc0
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Display_All_4 {
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Display_All_4(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Display_All_4

// @f4 0x14223cbe0
namespace ns_Scaleform_Ptr_Scaleform_RefCountNTSImpl_operator_assign {
struct RefCounted
{
    uint8_t unknown000[8];
    int32_t refCount;
};

struct Holder
{
    RefCounted* object;
};

void Scaleform_RefCountNTSImpl_Release(RefCounted* object);

Holder* Scaleform_Ptr_Scaleform_RefCountNTSImpl_operator_assign(Holder* destination, Holder* source)
{
    RefCounted* replacement = source->object;
    if (replacement != NULL)
        ++replacement->refCount;

    RefCounted* previous = destination->object;
    if (previous != NULL)
        Scaleform_RefCountNTSImpl_Release(previous);

    destination->object = source->object;
    return destination;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_RefCountNTSImpl_operator_assign

// @f4 0x14223cc20
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Display_All_5 {
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Display_All_5(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Display_All_5

// @f4 0x14223cc40
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Display_All_6 {
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Display_All_6(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Display_All_6

// @f4 0x14223cc60
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Display_All_7 {
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Display_All_7(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Display_All_7

// @f4 0x14223cc80
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Display_All_8 {
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Display_All_8(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Display_All_8

// @f4 0x14223cca0
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Display_All_9 {
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Display_All_9(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Display_All_9

// @f4 0x14223ccc0
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Display_All_10 {
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Display_All_10(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Display_All_10

// @f4 0x14223cce0
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Display_All_11 {
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Display_All_11(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Display_All_11

// @f4 0x14223cd00
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Display_All_12 {
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Display_All_12(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Display_All_12

// @f4 0x14223cd20
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Display_All_13 {
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Display_All_13(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Display_All_13

// @f4 0x14223cd40
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Display_All_14 {
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Display_All_14(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Display_All_14

// @f4 0x14223cd60
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Display_All_15 {
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Display_All_15(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Display_All_15

// @f4 0x14223cd80
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Display_All_16 {
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Display_All_16(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Display_All_16

// @f4 0x14223cda0
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Display_All_17 {
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Display_All_17(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Display_All_17

// @f4 0x14223cdc0
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Display_All_18 {
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Display_All_18(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Display_All_18

// @f4 0x14223cde0
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Display_All_19 {
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Display_All_19(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Display_All_19

// @f4 0x14223ce00
namespace ns_Scaleform_GFx_ASString_operator_assign_Scaleform_StringDH {
namespace Scaleform {

class String {
public:
    const char* pData;
};

struct StringData {
    unsigned __int64 sizeFlags;
    unsigned int hash;
    char chars[1];
};

class StringDH : public String {
public:
    void* pHeap;
};

namespace GFx {

struct ASStringManager;

struct ASStringNode {
    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    long refCount;
    unsigned int hashFlags;
    size_t size;
    void ReleaseNode();
};

struct ASStringManager {
    char pad[8];
    ASStringNode* CreateStringNode(const char* chars, size_t length);
};

struct ASConstString {
    ASStringNode* pNode;
};

struct ASString : ASConstString {
    void operator=(const StringDH& str);
};

inline ASStringNode* CallCreate(ASString* self, const char* chars, size_t len) {
    return self->pNode->pManager->CreateStringNode(chars, len);
}

// src: PC_PDB_2019 0x14223ce00
void ASString::operator=(const StringDH& str)
{
    const StringData* data = reinterpret_cast<const StringData*>((uintptr_t)str.pData & ~(uintptr_t)3);
    const char* chars = data->chars;
    size_t len = data->sizeFlags & 0x7fffffffffffffffULL;
    ASStringManager* pMgr = pNode->pManager;
    ASStringNode* pNew = pMgr->CreateStringNode(chars, len);
    ++pNew->refCount;
    ASStringNode* pOld = pNode;
    if (--pOld->refCount == 0)
        pOld->ReleaseNode();
    pNode = pNew;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_ASString_operator_assign_Scaleform_StringDH

// @f4 0x14223d080
namespace ns_Scaleform_GFx_AS3_VM_ConstructBuiltinObject_AS3_Obj_Display_All {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// What a builtin construction reports back; large enough to come back through a hidden buffer.
class CheckResult
{
public:
    unsigned char Data[16];
};

// The AVM2 virtual machine: it builds the AS3 objects the script asks for.
class VM
{
public:
    CheckResult ConstructBuiltinObject(void* a1, void* a2, int a3, void* a4);

private:
    CheckResult constructBuiltinObject(void* a1, void* a2, int a3, void* a4);
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x14223d080
Scaleform::GFx::AS3::CheckResult Scaleform::GFx::AS3::VM::ConstructBuiltinObject(void* a1, void* a2, int a3, void* a4)
{
    return constructBuiltinObject(a1, a2, a3, a4);
}
}   // namespace ns_Scaleform_GFx_AS3_VM_ConstructBuiltinObject_AS3_Obj_Display_All

// @f4 0x14223d0b0
namespace ns_Scaleform_GFx_AS3_VM_ConstructBuiltinObject_AS3_Obj_Display_All_2 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// What a builtin construction reports back; large enough to come back through a hidden buffer.
class CheckResult
{
public:
    unsigned char Data[16];
};

// The AVM2 virtual machine: it builds the AS3 objects the script asks for.
class VM
{
public:
    CheckResult ConstructBuiltinObject(void* a1, void* a2, int a3, void* a4);

private:
    CheckResult constructBuiltinObject(void* a1, void* a2, int a3, void* a4);
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x14223d0b0
Scaleform::GFx::AS3::CheckResult Scaleform::GFx::AS3::VM::ConstructBuiltinObject(void* a1, void* a2, int a3, void* a4)
{
    return constructBuiltinObject(a1, a2, a3, a4);
}
}   // namespace ns_Scaleform_GFx_AS3_VM_ConstructBuiltinObject_AS3_Obj_Display_All_2

// @f4 0x14223d0e0
namespace ns_Scaleform_GFx_AS3_VM_ConstructBuiltinObject_AS3_Obj_Display_All_3 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// What a builtin construction reports back; large enough to come back through a hidden buffer.
class CheckResult
{
public:
    unsigned char Data[16];
};

// The AVM2 virtual machine: it builds the AS3 objects the script asks for.
class VM
{
public:
    CheckResult ConstructBuiltinObject(void* a1, void* a2, int a3, void* a4);

private:
    CheckResult constructBuiltinObject(void* a1, void* a2, int a3, void* a4);
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x14223d0e0
Scaleform::GFx::AS3::CheckResult Scaleform::GFx::AS3::VM::ConstructBuiltinObject(void* a1, void* a2, int a3, void* a4)
{
    return constructBuiltinObject(a1, a2, a3, a4);
}
}   // namespace ns_Scaleform_GFx_AS3_VM_ConstructBuiltinObject_AS3_Obj_Display_All_3

// @f4 0x14223d110
namespace ns_Scaleform_GFx_AS3_VM_ConstructBuiltinObject_AS3_Obj_Display_All_4 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Object;
class Value;

template <class T>
class SPtr {
public:
    T* pObject;
};

class CheckResult {
public:
    bool Result;

    CheckResult(bool r) : Result(r) {}
};

namespace Instances {
namespace fl_vec {
class Vector_double;
}
}

class VM {
public:
    template <class T>
    CheckResult ConstructBuiltinObject(SPtr<T>& pobj, const char* gname, unsigned int argc, const Value* argv);

private:
    CheckResult constructBuiltinObject(SPtr<Object>& pobj, const char* gname, unsigned int argc, const Value* argv);
};

// src: PC_PDB_2019 0x14223d110
template <class T>
CheckResult VM::ConstructBuiltinObject(SPtr<T>& pobj, const char* gname, unsigned int argc, const Value* argv) {
    return constructBuiltinObject(reinterpret_cast<SPtr<Object>&>(pobj), gname, argc, argv);
}

template CheckResult VM::ConstructBuiltinObject<Instances::fl_vec::Vector_double>(
    SPtr<Instances::fl_vec::Vector_double>& pobj, const char* gname, unsigned int argc, const Value* argv);

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_VM_ConstructBuiltinObject_AS3_Obj_Display_All_4

// @f4 0x14223d140
namespace ns_Scaleform_GFx_AS3_VM_ConstructBuiltinObject_AS3_Obj_Display_All_5 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class Object
{
};

class Value;

template <class T>
class SPtr
{
public:
    T* pObject;
};

class CheckResult
{
public:
    CheckResult(bool r);
    ~CheckResult()
    {
    }

private:
    bool Result;
};

namespace Instances
{
namespace fl_vec
{
class Vector_uint : public Object
{
};
}
}

class VM
{
public:
    template <class C>
    CheckResult ConstructBuiltinObject(SPtr<C>& pobj, const char* gname, unsigned int argc, const Value* argv);

private:
    CheckResult constructBuiltinObject(SPtr<Object>& pobj, const char* gname, unsigned int argc, const Value* argv);
};

// src: PC_PDB_2019 0x14223d140
template <class C>
CheckResult VM::ConstructBuiltinObject(SPtr<C>& pobj, const char* gname, unsigned int argc, const Value* argv)
{
    return constructBuiltinObject(reinterpret_cast<SPtr<Object>&>(pobj), gname, argc, argv);
}

template CheckResult VM::ConstructBuiltinObject<Instances::fl_vec::Vector_uint>(SPtr<Instances::fl_vec::Vector_uint>& pobj, const char* gname, unsigned int argc, const Value* argv);

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_VM_ConstructBuiltinObject_AS3_Obj_Display_All_5

// @f4 0x14223d410
namespace ns_Scaleform_GFx_AS3_Convert_AS3_Obj_Display_All_7 {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM { public: char pad00[0xa8]; bool HandleException; };
struct TypeInfo { char pad[1]; };
extern TypeInfo Scaleform_GFx_AS3_fl_geom_MatrixTI;

class Value
{
public:
    Value() throw() : Flags(0), Bonus(0) {}
    ~Value() throw()
    {
        if (IsRefCounted())
            Release();
    }
    enum KindType { kNamespace = 9 };
    KindType GetKind() const { return KindType(Flags & 0x1F); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal();
    }
    void Scaleform_GFx_AS3_Value_ReleaseInternal() throw();

    unsigned long Flags;
    void* Bonus;
    void* object;
    void* extra;
private:
    void ReleaseWeakRef() throw();
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value) throw();
}

namespace Instances { namespace fl_geom { class Matrix; } }

template <class To, class From> void Convert(VM& vm, To& to, const From& from);

// src: PC_PDB_2019 0x14223d410
template <>
void Convert<Instances::fl_geom::Matrix*, Value>(VM& vm, Instances::fl_geom::Matrix*& to, const Value& from)
{
    Value r;
    Impl::CoerceInternal(vm, Scaleform_GFx_AS3_fl_geom_MatrixTI, r, from);
    to = (Instances::fl_geom::Matrix*)r.object;
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Convert_AS3_Obj_Display_All_7

// @f4 0x14223d540
namespace ns_Scaleform_GFx_AS3_Convert_AS3_Obj_Display_All_10 {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM { public: char pad00[0xa8]; bool HandleException; };
struct TypeInfo { char pad[1]; };
extern TypeInfo Scaleform_GFx_AS3_fl_geom_RectangleTI;

class Value
{
public:
    Value() throw() : Flags(0), Bonus(0) {}
    ~Value() throw()
    {
        if (IsRefCounted())
            Release();
    }
    enum KindType { kNamespace = 9 };
    KindType GetKind() const { return KindType(Flags & 0x1F); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal();
    }
    void Scaleform_GFx_AS3_Value_ReleaseInternal() throw();

    unsigned long Flags;
    void* Bonus;
    void* object;
    void* extra;
private:
    void ReleaseWeakRef() throw();
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value) throw();
}

namespace Instances { namespace fl_geom { class Rectangle; } }

template <class To, class From> void Convert(VM& vm, To& to, const From& from);

// src: PC_PDB_2019 0x14223d540
template <>
void Convert<Instances::fl_geom::Rectangle*, Value>(VM& vm, Instances::fl_geom::Rectangle*& to, const Value& from)
{
    Value r;
    Impl::CoerceInternal(vm, Scaleform_GFx_AS3_fl_geom_RectangleTI, r, from);
    to = (Instances::fl_geom::Rectangle*)r.object;
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Convert_AS3_Obj_Display_All_10

// @f4 0x14223d720
namespace ns_Scaleform_GFx_AS3_Convert_AS3_Obj_Display_All_15 {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM;
struct TypeInfo;
extern const TypeInfo Scaleform_GFx_AS3_fl_vec_Vector_doubleTI;

class Value;
void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* v) throw();

class Value
{
public:
    enum { kKindMask = 0x1f, kWeakBit = 0x200 };

    Value() : Flags(0) { Bonus.pWeak = 0; }
    ~Value() throw()
    {
        if (GetKind() > 9)
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }

    int GetKind() const { return Flags & kKindMask; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }

private:
    void ReleaseWeakRef() throw();

public:

    unsigned long Flags;
    union { void* pWeak; unsigned long long raw; } Bonus;
    void* pObject;
    void* extra;
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value) throw();
}

namespace Instances { namespace fl_vec { class Vector_double; } }

// src: PC_PDB_2019 0x14223d720
template <class T, class F>
void Convert(VM& vm, T& to, const F& from);

template <>
void Convert<Instances::fl_vec::Vector_double*, Value>(VM& vm, Instances::fl_vec::Vector_double*& to, const Value& from)
{
    Value v;
    Impl::CoerceInternal(vm, Scaleform_GFx_AS3_fl_vec_Vector_doubleTI, v, from);
    to = static_cast<Instances::fl_vec::Vector_double*>(v.pObject);
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Convert_AS3_Obj_Display_All_15

// @f4 0x14223d8a0
namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_AS3_Obj_Display_All {
extern void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint64_t);

void Scaleform_GFx_AS3_ConvertUnsafe_AS3_Obj_Display_All(uint64_t argument1,uint64_t *argument2)
{
  uint64_t value1;

  value1 = *argument2;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object((uint64_t)(argument1), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((uint64_t)(value1));
  return;
}
}   // namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_AS3_Obj_Display_All

// @f4 0x14223d8f0
namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_AS3_Obj_Display_All_2 {
extern void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint64_t);

void Scaleform_GFx_AS3_ConvertUnsafe_AS3_Obj_Display_All_2(uint64_t argument1,uint64_t *argument2)
{
  uint64_t value1;

  value1 = *argument2;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object((uint64_t)(argument1), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((uint64_t)(value1));
  return;
}
}   // namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_AS3_Obj_Display_All_2

// @f4 0x14223d940
namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_AS3_Obj_Display_All_3 {
extern void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint64_t);

void Scaleform_GFx_AS3_ConvertUnsafe_AS3_Obj_Display_All_3(uint64_t argument1,uint64_t *argument2)
{
  uint64_t value1;

  value1 = *argument2;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object((uint64_t)(argument1), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((uint64_t)(value1));
  return;
}
}   // namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_AS3_Obj_Display_All_3

// @f4 0x14223d990
namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_AS3_Obj_Display_All_4 {
extern void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint64_t);

void Scaleform_GFx_AS3_ConvertUnsafe_AS3_Obj_Display_All_4(uint64_t argument1,uint64_t *argument2)
{
  uint64_t value1;

  value1 = *argument2;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object((uint64_t)(argument1), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((uint64_t)(value1));
  return;
}
}   // namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_AS3_Obj_Display_All_4

// @f4 0x14223d9e0
namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_AS3_Obj_Display_All_5 {
extern void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint64_t);

void Scaleform_GFx_AS3_ConvertUnsafe_AS3_Obj_Display_All_5(uint64_t argument1,uint64_t *argument2)
{
  uint64_t value1;

  value1 = *argument2;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object((uint64_t)(argument1), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((uint64_t)(value1));
  return;
}
}   // namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_AS3_Obj_Display_All_5

// @f4 0x14223da30
namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_AS3_Obj_Display_All_6 {
extern void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint64_t);

void Scaleform_GFx_AS3_ConvertUnsafe_AS3_Obj_Display_All_6(uint64_t argument1,uint64_t *argument2)
{
  uint64_t value1;

  value1 = *argument2;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object((uint64_t)(argument1), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((uint64_t)(value1));
  return;
}
}   // namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_AS3_Obj_Display_All_6

// @f4 0x14223da80
namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_AS3_Obj_Display_All_7 {
extern void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint64_t);

void Scaleform_GFx_AS3_ConvertUnsafe_AS3_Obj_Display_All_7(uint64_t argument1,uint64_t *argument2)
{
  uint64_t value1;

  value1 = *argument2;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object((uint64_t)(argument1), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((uint64_t)(value1));
  return;
}
}   // namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_AS3_Obj_Display_All_7

// @f4 0x14223dad0
namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_AS3_Obj_Display_All_8 {
extern void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint64_t);

void Scaleform_GFx_AS3_ConvertUnsafe_AS3_Obj_Display_All_8(uint64_t argument1,uint64_t *argument2)
{
  uint64_t value1;

  value1 = *argument2;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object((uint64_t)(argument1), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((uint64_t)(value1));
  return;
}
}   // namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_AS3_Obj_Display_All_8

// @f4 0x14223db20
namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_AS3_Obj_Display_All_9 {
extern void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint64_t);

void Scaleform_GFx_AS3_ConvertUnsafe_AS3_Obj_Display_All_9(uint64_t argument1,uint64_t *argument2)
{
  uint64_t value1;

  value1 = *argument2;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object((uint64_t)(argument1), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((uint64_t)(value1));
  return;
}
}   // namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_AS3_Obj_Display_All_9

// @f4 0x14223db70
namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_AS3_Obj_Display_All_10 {
extern void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint64_t);

void Scaleform_GFx_AS3_ConvertUnsafe_AS3_Obj_Display_All_10(uint64_t argument1,uint64_t *argument2)
{
  uint64_t value1;

  value1 = *argument2;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object((uint64_t)(argument1), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((uint64_t)(value1));
  return;
}
}   // namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_AS3_Obj_Display_All_10

// @f4 0x14223dbc0
namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_AS3_Obj_Display_All_11 {
extern void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint64_t);

void Scaleform_GFx_AS3_ConvertUnsafe_AS3_Obj_Display_All_11(uint64_t argument1,uint64_t *argument2)
{
  uint64_t value1;

  value1 = *argument2;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object((uint64_t)(argument1), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((uint64_t)(value1));
  return;
}
}   // namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_AS3_Obj_Display_All_11

// @f4 0x14223dc10
namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_AS3_Obj_Display_All_12 {
extern void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint64_t);

void Scaleform_GFx_AS3_ConvertUnsafe_AS3_Obj_Display_All_12(uint64_t argument1,uint64_t *argument2)
{
  uint64_t value1;

  value1 = *argument2;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object((uint64_t)(argument1), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((uint64_t)(value1));
  return;
}
}   // namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_AS3_Obj_Display_All_12

// @f4 0x14223dc60
namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_AS3_Obj_Display_All_13 {
extern void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint64_t);

void Scaleform_GFx_AS3_ConvertUnsafe_AS3_Obj_Display_All_13(uint64_t argument1,uint64_t *argument2)
{
  uint64_t value1;

  value1 = *argument2;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object((uint64_t)(argument1), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((uint64_t)(value1));
  return;
}
}   // namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_AS3_Obj_Display_All_13

// @f4 0x14223dcb0
namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_AS3_Obj_Display_All_14 {
extern void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint64_t);

void Scaleform_GFx_AS3_ConvertUnsafe_AS3_Obj_Display_All_14(uint64_t argument1,uint64_t *argument2)
{
  uint64_t value1;

  value1 = *argument2;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object((uint64_t)(argument1), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((uint64_t)(value1));
  return;
}
}   // namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_AS3_Obj_Display_All_14

// @f4 0x14223dd00
namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_AS3_Obj_Display_All_15 {
extern void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint64_t);

void Scaleform_GFx_AS3_ConvertUnsafe_AS3_Obj_Display_All_15(uint64_t argument1,uint64_t *argument2)
{
  uint64_t value1;

  value1 = *argument2;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object((uint64_t)(argument1), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((uint64_t)(value1));
  return;
}
}   // namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_AS3_Obj_Display_All_15

// @f4 0x14223dd50
namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_AS3_Obj_Display_All_16 {
extern void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint64_t);

void Scaleform_GFx_AS3_ConvertUnsafe_AS3_Obj_Display_All_16(uint64_t argument1,uint64_t *argument2)
{
  uint64_t value1;

  value1 = *argument2;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object((uint64_t)(argument1), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((uint64_t)(value1));
  return;
}
}   // namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_AS3_Obj_Display_All_16

// @f4 0x14223dda0
namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_AS3_Obj_Display_All_17 {
extern void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint64_t);

void Scaleform_GFx_AS3_ConvertUnsafe_AS3_Obj_Display_All_17(uint64_t argument1,uint64_t *argument2)
{
  uint64_t value1;

  value1 = *argument2;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object((uint64_t)(argument1), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((uint64_t)(value1));
  return;
}
}   // namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_AS3_Obj_Display_All_17

// @f4 0x14223ddf0
namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_AS3_Obj_Display_All_18 {
extern void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint64_t);

void Scaleform_GFx_AS3_ConvertUnsafe_AS3_Obj_Display_All_18(uint64_t argument1,uint64_t *argument2)
{
  uint64_t value1;

  value1 = *argument2;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object((uint64_t)(argument1), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((uint64_t)(value1));
  return;
}
}   // namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_AS3_Obj_Display_All_18

// @f4 0x14223de40
namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_AS3_Obj_Display_All_19 {
extern void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint64_t);

void Scaleform_GFx_AS3_ConvertUnsafe_AS3_Obj_Display_All_19(uint64_t argument1,uint64_t *argument2)
{
  uint64_t value1;

  value1 = *argument2;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object((uint64_t)(argument1), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((uint64_t)(value1));
  return;
}
}   // namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_AS3_Obj_Display_All_19

// @f4 0x14223de90
namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_AS3_Obj_Display_All_20 {
extern void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint64_t);

void Scaleform_GFx_AS3_ConvertUnsafe_AS3_Obj_Display_All_20(uint64_t argument1,uint64_t *argument2)
{
  uint64_t value1;

  value1 = *argument2;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object((uint64_t)(argument1), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((uint64_t)(value1));
  return;
}
}   // namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_AS3_Obj_Display_All_20

// @f4 0x14223e370
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Display_All {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_display {
class BitmapData
{
};
}}

// src: PC_PDB_2019 0x14223e370
template <>
Value Impl::GetMethodDefArg<Instances::fl_display::BitmapData, 20, 2, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Display_All

// @f4 0x14223e5b0
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Display_All_2 {
struct ResultHolder_14223e5b0
{
    void* unk00;
};

struct SourceObject_14223e5b0
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    void* handler;
};

struct CreatedObject_14223e5b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t refCount;
};

void* Scaleform_GFx_ASStringManager_CreateConstStringNode(void* arg0, const char* name, uint32_t flags, uint32_t unk);

ResultHolder_14223e5b0* Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Display_All(ResultHolder_14223e5b0* result, SourceObject_14223e5b0* source)
{
    void* handler = source->handler;
    void* object = Scaleform_GFx_ASStringManager_CreateConstStringNode(handler, "null", 4, 0);
    result->unk00 = object;
    ++((CreatedObject_14223e5b0*)object)->refCount;
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Display_All_2

// @f4 0x14223e740
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Display_All_3 {
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			class StringManager;
			namespace Instances { namespace fl_display { class DisplayObject; } }

			class Value
			{
			public:
				Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
				{
					uint32_t f = other.Flags;
					if (static_cast<int32_t>(f & 0x1F) > 9) {
						if (other.IsWeakRef())
							other.AddRefWeakRef();
						else
							other.AddRefInternal();
					}
				}

				static const Value& GetUndefined();

				int8_t GetKind() const { return static_cast<int8_t>(Flags & 0x1F); }
				static bool IsRefCounted(int8_t kind) { return kind > 9; }
				bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

				struct VU { void* first; void* second; };

				uint32_t Flags;  // 00
				void* Bonus;     // 08
				VU value;        // 10

			private:
				void AddRefWeakRef() const;
				void AddRefInternal() const;
			};

			namespace Impl
			{
				template <class T, size_t N, size_t M, class R> Value GetMethodDefArg(StringManager& sm);

				// src: PC_PDB_2019 0x14223e740
				template <>
				Value GetMethodDefArg<Instances::fl_display::DisplayObject, 20, 0, const Value&>(StringManager&)
				{
					return Value::GetUndefined();
				}
			}
		}
	}
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Display_All_3

// @f4 0x14223eb90
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Display_All_4 {
// addr: 0x14223eb90
// src: Fallout symbol name and disassembly

struct ASString
{
    void* value;
    ASString(void* p) : value(p) {}
    ASString(const ASString& o) : value(o.value) {}
};

struct StringManager
{
    uint8_t unk00[0x208];
    void* unk208;
};

extern "C" void* Scaleform_GFx_ASStringManager_CreateConstStringNode(void* a, const char* b, uint32_t c, void* d);

struct Holder
{
    static ASString Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Display_All_2(StringManager& mgr);
};

ASString Holder::Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Display_All_2(StringManager& mgr)
{
    void* m = mgr.unk208;
    ASString s(Scaleform_GFx_ASStringManager_CreateConstStringNode(m, "evenOdd", 7, 0));
    ++(*(uint32_t*)((char*)s.value + 0x18));
    return s;
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Display_All_4

// @f4 0x14223ee40
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Display_All_5 {
namespace Scaleform {
namespace GFx { namespace AS3 {
class Value {
public:
    enum KindType { kUndefined, kBoolean, kInt, kUInt, kNumber, kString, kVTableInd, kInstanceTraits, kClassTraits, kFunction, kObject };
    struct HashFunctor {};
    union VU { struct { void* _1; void* _2; } VS; };
    Value(const Value& v) : Flags(v.Flags), Bonus(v.Bonus), value(v.value) {
        if (v.IsRefCounted())
            v.AddRef();
    }
    static const Value& GetNull();
    static const Value& GetUndefined();
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsRefCounted() const { return GetKind() > kFunction; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
private:
    void AddRef() const {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }
    void AddRefWeakRef() const;
    void AddRefInternal() const;
public:
    uint32_t Flags;
    void* Bonus;
    VU value;
};
}}
namespace GFx { namespace AS3 {
class StringManager;
namespace Instances { namespace fl_display { class InteractiveObject; } }
namespace Impl {
template <class T, unsigned N, unsigned M, class R> Value GetMethodDefArg(StringManager& sm);
}
}}
}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x14223ee40
template <>
Value Impl::GetMethodDefArg<Instances::fl_display::InteractiveObject, 1, 0, const Value&>(StringManager&) {
    return Value::GetUndefined();
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Display_All_5

// @f4 0x14223eeb0
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Display_All_6 {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_display {
class InteractiveObject
{
};
}}

// src: PC_PDB_2019 0x14223eeb0
template <>
Value Impl::GetMethodDefArg<Instances::fl_display::InteractiveObject, 5, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Display_All_6

// @f4 0x14223ef90
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Display_All_7 {
namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    Value(const Value& src);
    static const Value& GetUndefined();

    bool IsWeakRef() const { return (Flags >> 9) & 1; }

    uint32_t Flags;     // 0x00
    uint32_t pad04;
    uint64_t v1;        // 0x08
    uint64_t v2;        // 0x10
    uint64_t v3;        // 0x18

private:
    void AddRefInternal() const;
    void AddRefWeakRef() const;
    void AddRef() const
    {
        if ((int)(Flags & 0x1f) > 9)
        {
            if (IsWeakRef())
                AddRefWeakRef();
            else
                AddRefInternal();
        }
    }
};

inline Value::Value(const Value& src)
    : Flags(src.Flags), v1(src.v1), v2(src.v2), v3(src.v3)
{
    src.AddRef();
}

namespace Classes { namespace fl_display { class LoaderInfo; } }

namespace Impl {

// src: PC_PDB_2019 0x14223ef90
template <class T, int Ind, int N, class Arg>
Value GetMethodDefArg(StringManager& sm);

template <>
Value GetMethodDefArg<Classes::fl_display::LoaderInfo, 0, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Display_All_7

// @f4 0x14223eff0
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Display_All_8 {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_display {
class LoaderInfo
{
};
}}

// src: PC_PDB_2019 0x14223eff0
template <>
Value Impl::GetMethodDefArg<Instances::fl_display::LoaderInfo, 7, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Display_All_8

// @f4 0x14223f050
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Display_All_9 {
namespace Scaleform {
namespace GFx { namespace AS3 {
class Value {
public:
    enum KindType { kUndefined, kBoolean, kInt, kUInt, kNumber, kString, kVTableInd, kInstanceTraits, kClassTraits, kFunction, kObject };
    struct HashFunctor {};
    union VU { struct { void* _1; void* _2; } VS; };
    Value(const Value& v) : Flags(v.Flags), Bonus(v.Bonus), value(v.value) {
        if (v.IsRefCounted())
            v.AddRef();
    }
    static const Value& GetNull();
    static const Value& GetUndefined();
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsRefCounted() const { return GetKind() > kFunction; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
private:
    void AddRef() const {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }
    void AddRefWeakRef() const;
    void AddRefInternal() const;
public:
    uint32_t Flags;
    void* Bonus;
    VU value;
};
}}
namespace GFx { namespace AS3 {
class StringManager;
namespace Instances { namespace fl_display { class LoaderInfo; } }
namespace Impl {
template <class T, unsigned N, unsigned M, class R> Value GetMethodDefArg(StringManager& sm);
}
}}
}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x14223f050
template <>
Value Impl::GetMethodDefArg<Instances::fl_display::LoaderInfo, 17, 0, const Value&>(StringManager&) {
    return Value::GetUndefined();
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Display_All_9

// @f4 0x14223f0d0
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Display_All_10 {
namespace Scaleform { namespace GFx { namespace AS3
{
    typedef uint32_t UInt32;

    class StringManager;

    namespace Instances { namespace fl_display
    {
        class MovieClip;
    } }

    class Value
    {
    public:
        enum KindType
        {
            kUndefined,
            kBoolean,
            kInt,
            kUInt,
            kNumber,
            kThunk,
            kVTableInd,
            kVTableIndClosure,
            kInstanceTraits,
            kClassTraits,
            kString
        };

        enum { kKindMask = 0x1F, kWeakRef = 9 };

        Value(const Value& other)
            : Flags(other.Flags)
            , Bonus(other.Bonus)
            , value(other.value)
        {
            if (other.IsRefCounted())
                other.AddRef();
        }

        static const Value& GetNull();

        KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
        bool IsRefCounted() const { return GetKind() > kClassTraits; }
        bool IsWeakRef() const { return ((Flags >> kWeakRef) & 1) != 0; }

    private:
        void AddRef() const
        {
            if (IsWeakRef())
                AddRefWeakRef();
            else
                AddRefInternal();
        }

        void AddRefWeakRef() const;
        void AddRefInternal() const;

        struct ValueUnion
        {
            void* VS1;
            void* VS2;
        };

        UInt32     Flags;
        void*      Bonus;
        ValueUnion value;
    };

    namespace Impl
    {
        // src: PC_PDB_2019 0x14223f0d0
        template <typename T, int N, int M, typename R>
        Value GetMethodDefArg(StringManager&)
        {
            return Value::GetNull();
        }

        template Value GetMethodDefArg<Instances::fl_display::MovieClip, 13, 1, const Value&>(StringManager&);
    }
} } }
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Display_All_10

// @f4 0x14223f130
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Display_All_11 {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_display {
class MovieClip
{
};
}}

// src: PC_PDB_2019 0x14223f130
template <>
Value Impl::GetMethodDefArg<Instances::fl_display::MovieClip, 13, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Display_All_11

// @f4 0x14223f190
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Display_All_12 {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_display {
class MovieClip
{
};
}}

// src: PC_PDB_2019 0x14223f190
template <>
Value Impl::GetMethodDefArg<Instances::fl_display::MovieClip, 14, 1, const Value&>(StringManager& sm)
{
    return Value::GetNull();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Display_All_12

// @f4 0x14223f1f0
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Display_All_13 {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_display {
class MovieClip
{
};
}}

// src: PC_PDB_2019 0x14223f1f0
template <>
Value Impl::GetMethodDefArg<Instances::fl_display::MovieClip, 14, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Display_All_13

// @f4 0x14223f4b0
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Display_All_14 {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_display {
class Stage
{
};
}}

// src: PC_PDB_2019 0x14223f4b0
template <>
Value Impl::GetMethodDefArg<Instances::fl_display::Stage, 40, 1, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Display_All_14

// @f4 0x14223f5d0
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Display_All_15 {
namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    Value(const Value& src);
    static const Value& GetUndefined();

    bool IsWeakRef() const { return (Flags >> 9) & 1; }

    uint32_t Flags;     // 0x00
    uint32_t pad04;
    uint64_t v1;        // 0x08
    uint64_t v2;        // 0x10
    uint64_t v3;        // 0x18

private:
    void AddRefInternal() const;
    void AddRefWeakRef() const;
    void AddRef() const
    {
        if ((int)(Flags & 0x1f) > 9)
        {
            if (IsWeakRef())
                AddRefWeakRef();
            else
                AddRefInternal();
        }
    }
};

inline Value::Value(const Value& src)
    : Flags(src.Flags), v1(src.v1), v2(src.v2), v3(src.v3)
{
    src.AddRef();
}

namespace Instances { namespace fl_display { class Stage; } }

namespace Impl {

// src: PC_PDB_2019 0x14223f5d0
template <class T, int Ind, int N, class Arg>
Value GetMethodDefArg(StringManager& sm);

template <>
Value GetMethodDefArg<Instances::fl_display::Stage, 47, 1, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Display_All_15

// @f4 0x14223f800
namespace ns_Scaleform_Alg_LowerBoundSliced_AS3_Obj_Display_All {
// src: reasoned 0x14223f800
struct Descr_x { char pad[40]; };
struct DescrArray_x { Descr_x* data; };
typedef bool (*Less_x)(const Descr_x&, const void*);
unsigned __int64 Scaleform_Alg_LowerBoundSliced_AS3_Obj_Display_All(DescrArray_x* arr, unsigned __int64 start, unsigned __int64 end, const void* val, Less_x less) {
    __int64 len = end - start;
    while (len > 0) {
        __int64 half = len >> 1;
        unsigned __int64 mid = start + half;
        if (less(arr->data[mid], val)) {
            start = mid + 1;
            len = len - half - 1;
        } else {
            len = half;
        }
    }
    return start;
}
}   // namespace ns_Scaleform_Alg_LowerBoundSliced_AS3_Obj_Display_All

// @f4 0x14223f8a0
namespace ns_Scaleform_Alg_LowerBoundSliced_AS3_Obj_Display_All_2 {
// src: PC_PDB_2019 0x14223f8a0 (Scaleform::Alg::LowerBoundSliced<const Descr*, Descr, bool (*)(const Descr&, const Descr&)>,
// Scaleform/GFx/AS3/Obj/Display/AS3_Obj_Display_All.cpp): binary search for the first frame script not less than val.

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

    namespace GFx
    {
        namespace AS3
        {
            // src: PC_PDB_2019 (Scaleform::GFx::AS3::Value, 32 bytes)
            class Value
            {
            public:
                unsigned int Flags;     // 00
                unsigned int Bonus;     // 04
                void* VS1;              // 08
                void* VS2;              // 10
                void* VS3;              // 18
            };

            namespace Instances
            {
                namespace fl_display
                {
                    class MovieClip
                    {
                    public:
                        class FrameScript
                        {
                        public:
                            // src: PC_PDB_2019 (MovieClip::FrameScript::Descr)
                            struct Descr
                            {
                                Value Method;          // 00
                                unsigned int Frame;    // 20
                            };
                        };
                    };
                }
            }
        }
    }

    namespace Alg
    {
        // src: Scaleform SDK (Alg::LowerBoundSliced)
        template <class Array, class Value, class Less>
        UPInt LowerBoundSliced(const Array& arr, UPInt start, UPInt end, const Value& val, Less less)
        {
            SPInt first = (SPInt)start;
            SPInt len = (SPInt)(end - start);
            SPInt half;
            SPInt middle;
            while (len > 0) {
                half = len >> 1;
                middle = first + half;
                if (less(arr[middle], val)) {
                    first = middle + 1;
                    len = len - half - 1;
                } else {
                    len = half;
                }
            }
            return (UPInt)first;
        }
    }
}

typedef Scaleform::GFx::AS3::Instances::fl_display::MovieClip::FrameScript::Descr FrameScriptDescr;

template Scaleform::UPInt Scaleform::Alg::LowerBoundSliced<const FrameScriptDescr*, FrameScriptDescr,
    bool (*)(const FrameScriptDescr&, const FrameScriptDescr&)>(const FrameScriptDescr* const& arr, Scaleform::UPInt start,
    Scaleform::UPInt end, const FrameScriptDescr& val, bool (*less)(const FrameScriptDescr&, const FrameScriptDescr&));
}   // namespace ns_Scaleform_Alg_LowerBoundSliced_AS3_Obj_Display_All_2

// @f4 0x14223f940
namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Display_All {
// src: PC_PDB_2019 0x14223f940
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_display::BitmapData>

namespace Scaleform {

template <class T>
class Pickable
{
public:
    T* GetPtr() const
    {
        return pV;
    }

private:
    T* pV;
};

namespace GFx { namespace AS3 {

class Object
{
};

class Value
{
public:
    void Pick(Object* p);

    template <class T>
    void Pick(Pickable<T> v);
};

namespace Instances { namespace fl_display {

class BitmapData : public Object
{
};

} } // namespace Instances::fl_display

} } // namespace GFx::AS3

template <>
void GFx::AS3::Value::Pick<GFx::AS3::Instances::fl_display::BitmapData>(
    Pickable<GFx::AS3::Instances::fl_display::BitmapData> v)
{
    Pick(v.GetPtr());
}

} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Display_All

// @f4 0x14223f950
namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Display_All_2 {
// src: PC_PDB_2019 0x14223f950
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_display::Bitmap>

namespace Scaleform {

template <class T>
class Pickable
{
public:
    T* GetPtr() const
    {
        return pV;
    }

private:
    T* pV;
};

namespace GFx { namespace AS3 {

class Object
{
};

class Value
{
public:
    void Pick(Object* p);

    template <class T>
    void Pick(Pickable<T> v);
};

namespace Instances { namespace fl_display {

class Bitmap : public Object
{
};

} } // namespace Instances::fl_display

} } // namespace GFx::AS3

template <>
void GFx::AS3::Value::Pick<GFx::AS3::Instances::fl_display::Bitmap>(
    Pickable<GFx::AS3::Instances::fl_display::Bitmap> v)
{
    Pick(v.GetPtr());
}

} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Display_All_2

// @f4 0x14223f960
namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Display_All_3 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class Object
{
};

class Value
{
public:
    void Pick(Object* apObject);
};

}
}
}

struct ScaleformPickable
{
    Scaleform::GFx::AS3::Object* pV;
};

// src: PC_PDB_2019 0x14223f960
void Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Display_All(Scaleform::GFx::AS3::Value* apThis, ScaleformPickable aValue)
{
    apThis->Pick(aValue.pV);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Display_All_3

// @f4 0x14223f970
namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Display_All_4 {
namespace Scaleform
{

template <class T>
class Pickable
{
public:
    T* GetPtr() const
    {
        return pV;
    }

private:
    T* pV;
};

namespace GFx
{
namespace AS3
{

class Object
{
};

namespace Instances
{
namespace fl_display
{
class DisplayObject : public Object
{
};
}
}

class Value
{
public:
    void Pick(Object* v);

    template <class T>
    void Pick(Pickable<T> v);
};

// src: PC_PDB_2019 0x14223f970
template <class T>
void Value::Pick(Pickable<T> v)
{
    Pick(v.GetPtr());
}

template void Value::Pick<Instances::fl_display::DisplayObject>(Pickable<Instances::fl_display::DisplayObject>);

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Display_All_4

// @f4 0x14223f980
namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Display_All_5 {
// src: PC_PDB_2019 0x14223f980
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_display::Graphics>

namespace Scaleform {

template <class T>
class Pickable
{
public:
    T* GetPtr() const
    {
        return pV;
    }

private:
    T* pV;
};

namespace GFx { namespace AS3 {

class Object
{
};

class Value
{
public:
    void Pick(Object* p);

    template <class T>
    void Pick(Pickable<T> v);
};

namespace Instances { namespace fl_display {

class Graphics : public Object
{
};

} } // namespace Instances::fl_display

} } // namespace GFx::AS3

template <>
void GFx::AS3::Value::Pick<GFx::AS3::Instances::fl_display::Graphics>(
    Pickable<GFx::AS3::Instances::fl_display::Graphics> v)
{
    Pick(v.GetPtr());
}

} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Display_All_5

// @f4 0x14223f990
namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Display_All_6 {
namespace Scaleform
{

template <class T>
class Pickable
{
public:
    T* GetPtr() const
    {
        return pV;
    }

private:
    T* pV;
};

namespace GFx
{
namespace AS3
{

class Object
{
};

namespace Instances
{
namespace fl_display
{
class FrameLabel : public Object
{
};
}
}

class Value
{
public:
    void Pick(Object* v);

    template <class T>
    void Pick(Pickable<T> v);
};

// src: PC_PDB_2019 0x14223f990
template <class T>
void Value::Pick(Pickable<T> v)
{
    Pick(v.GetPtr());
}

template void Value::Pick<Instances::fl_display::FrameLabel>(Pickable<Instances::fl_display::FrameLabel>);

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Display_All_6

// @f4 0x14223f9a0
namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Display_All_7 {
// src: PC_PDB_2019 0x14223f9a0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject>

namespace Scaleform {

template <class T>
class Pickable
{
public:
    T* GetPtr() const
    {
        return pV;
    }

private:
    T* pV;
};

namespace GFx { namespace AS3 {

class Object
{
};

class Value
{
public:
    void Pick(Object* p);

    template <class T>
    void Pick(Pickable<T> v);
};

namespace Instances { namespace fl_display {

class InteractiveObject : public Object
{
};

} } // namespace Instances::fl_display

} } // namespace GFx::AS3

template <>
void GFx::AS3::Value::Pick<GFx::AS3::Instances::fl_display::InteractiveObject>(
    Pickable<GFx::AS3::Instances::fl_display::InteractiveObject> v)
{
    Pick(v.GetPtr());
}

} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Display_All_7

// @f4 0x14223f9b0
namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Display_All_8 {
// src: PC_PDB_2019 0x14223f9b0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_display::GraphicsPath>
// Forwards a pickable AS3 instance to the generic Pick.

namespace Scaleform
{

// A pointer wrapper the AS3 instance types are passed in.
template <class T>
class Pickable
{
public:
	Pickable(T* a_ptr) : m_ptr(a_ptr) {}

	T* m_ptr;
};

namespace GFx
{
namespace AS3
{

class Object
{
};

namespace Instances
{
namespace fl_display
{

class GraphicsPath : public Object
{
};

}   // namespace fl_display
}   // namespace Instances

class Value
{
public:
	template <class T>
	void Pick(Pickable<T> v)
	{
		Pick(static_cast<Object*>(v.m_ptr));
	}

	void Pick(Object* p);
};

}   // namespace AS3
}   // namespace GFx
}   // namespace Scaleform

template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_display::GraphicsPath>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_display::GraphicsPath>);
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Display_All_8

// @f4 0x14223f9c0
namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Display_All_9 {
namespace Scaleform
{
    template<class T>
    class Pickable
    {
    public:
        T* GetPtr() const { return pV; }

        T* pV;
    };

    namespace GFx { namespace AS3
    {
        class Object
        {
        public:
            virtual ~Object();
        };

        namespace Instances { namespace fl_display
        {
            class LoaderInfo : public Object
            {
            };
        } }

        class Value
        {
        public:
            struct Extra
            {
                void* pWeakProxy;
            };

            struct VU
            {
                void* VS1;
                void* VS2;
            };

            void Pick(Object* v);

            // src: PC_PDB_2019 0x14223f9c0
            template<typename T>
            void Pick(Pickable<T> v)
            {
                Pick(v.GetPtr());
            }

            unsigned long Flags;
            Extra         Bonus;
            VU            value;
        };

        template void Value::Pick<Instances::fl_display::LoaderInfo>(Pickable<Instances::fl_display::LoaderInfo> v);
    } }
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Display_All_9

// @f4 0x14223f9d0
namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Display_All_10 {
// src: PC_PDB_2019 0x14223f9d0

namespace Scaleform
{
    // A pointer to a reference-counted object that is being picked out of a value.
    template <class T>
    class Pickable
    {
    public:
        T* pV;
    };

    namespace GFx
    {
        namespace AS3
        {
            class Object
            {
            };

            namespace Instances
            {
                namespace fl_display
                {
                    class Loader : public Object
                    {
                    };
                }
            }

            class Value
            {
            public:
                void Pick(Object* p);

                template <class T>
                void Pick(Pickable<T> v);
            };

            // src: PC_PDB_2019 0x14223f9d0
            template <class T>
            void Value::Pick(Pickable<T> v)
            {
                Pick(v.pV);
            }

            template void Value::Pick<Instances::fl_display::Loader>(Pickable<Instances::fl_display::Loader> v);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Display_All_10

// @f4 0x14223f9e0
namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Display_All_11 {
// src: PC_PDB_2019 0x14223f9e0

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class Object
{
};

// A by-value wrapper that hands a wrapped instance over to a value.
template <typename T>
class Pickable
{
public:
    T* pV;  // 0x00
};

class Value
{
public:
    template <typename T>
    void Pick(Pickable<T> v)
    {
        Pick(v.pV);
    }

    void Pick(Object* pObject);

    unsigned long Flags;  // 0x00
};

namespace Instances
{
namespace fl_display
{

class MovieClip : public Object
{
};

}  // namespace fl_display
}  // namespace Instances

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_display::MovieClip>(
    Scaleform::GFx::AS3::Pickable<Scaleform::GFx::AS3::Instances::fl_display::MovieClip>);
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Display_All_11

// @f4 0x14223f9f0
namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Display_All_12 {
namespace Scaleform
{
// Smart pointer the script values take by value.
template <class T>
class Pickable
{
public:
    T* pV;   // 0x00
};

namespace GFx
{
namespace AS3
{
class Object
{
};

class Value
{
public:
    void Pick(Object* p);

    template <class T>
    void Pick(Pickable<T> p);
};

namespace Instances
{
    namespace fl_display
    {
        class MorphShape : public Object
        {
        };
    }
}

template <class T>
void Value::Pick(Pickable<T> p)
{
    Pick(p.pV);
}

// src: PC_PDB_2019 0x14223f9f0
template void Value::Pick<Instances::fl_display::MorphShape>(Pickable<Instances::fl_display::MorphShape> p);
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Display_All_12

// @f4 0x14223fa00
namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Display_All_13 {
// src: PC_PDB_2019 0x14223fa00
//
// Scaleform::GFx::AS3::Value::Pick<fl_display::Shape>: a pickable instance is
// forwarded to the Object* overload, which is where the value is stored.

namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			class Object
			{
			};

			// A reference to an instance of one known AS3 class.
			template <class T>
			class Pickable
			{
			public:
				T* m_pObject;
			};

			class Value
			{
			public:
				void Pick(Object* a_pObject);

				template <class T>
				void Pick(Pickable<T> a_value);
			};

			namespace Instances
			{
				namespace fl_display
				{
					class Shape : public Object
					{
					};
				}
			}

			template <class T>
			void Value::Pick(Pickable<T> a_value)
			{
				Pick(a_value.m_pObject);
			}
		}
	}
}

template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_display::Shape>(
	Scaleform::GFx::AS3::Pickable<Scaleform::GFx::AS3::Instances::fl_display::Shape> a_value);
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Display_All_13

// @f4 0x14223fa10
namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Display_All_14 {
// src: PC_PDB_2019 0x14223fa10

namespace Scaleform
{

// A thin wrapper the generated accessors use to hand one AS3 object over.
template <class T>
class Pickable
{
public:
    T* pObject;
};

namespace GFx
{
namespace AS3
{

class Object;

class Value
{
public:
    void Pick(Object* pObject);

    template <class T>
    void Pick(Scaleform::Pickable<T> v)
    {
        Pick((Object*)v.pObject);
    }
};

namespace Instances
{
namespace fl_display
{
class Scene;
}
} // namespace Instances

template void Value::Pick(Scaleform::Pickable<Instances::fl_display::Scene>);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Display_All_14

// @f4 0x14223fa20
namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Display_All_15 {
// src: PC_PDB_2019 0x14223fa20

namespace Scaleform
{
    // A pointer to a reference-counted object that is being picked out of a value.
    template <class T>
    class Pickable
    {
    public:
        T* pV;
    };

    namespace GFx
    {
        namespace AS3
        {
            class Object
            {
            };

            namespace Instances
            {
                namespace fl_display
                {
                    class Sprite : public Object
                    {
                    };
                }
            }

            class Value
            {
            public:
                void Pick(Object* p);

                template <class T>
                void Pick(Pickable<T> v);
            };

            // src: PC_PDB_2019 0x14223fa20
            template <class T>
            void Value::Pick(Pickable<T> v)
            {
                Pick(v.pV);
            }

            template void Value::Pick<Instances::fl_display::Sprite>(Pickable<Instances::fl_display::Sprite> v);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Display_All_15

// @f4 0x14223fa30
namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Display_All_16 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class Object
{
};

class Value
{
public:
    void Pick(Object* apObject);
};

}
}
}

struct ScaleformPickable
{
    Scaleform::GFx::AS3::Object* pV;
};

// src: PC_PDB_2019 0x14223fa30
void Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Display_All_2(Scaleform::GFx::AS3::Value* apThis, ScaleformPickable aValue)
{
    apThis->Pick(aValue.pV);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Display_All_16

// @f4 0x14223fa40
namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Display_All_17 {
// src: PC_PDB_2019 0x14223fa40

namespace Scaleform
{

template<class T>
class Pickable
{
public:
    T *pV;   // 0x00
};

namespace GFx
{
namespace AS3
{

class Object
{
};

class Value
{
public:
    void Pick(Object *pobject);

    template<class T>
    void Pick(Pickable<T> v);
};

namespace Instances
{
namespace fl_display
{

class Stage : public Object
{
};

}   // namespace fl_display
}   // namespace Instances

template<class T>
void Value::Pick(Pickable<T> v)
{
    Pick(v.pV);
}

template void Value::Pick<Instances::fl_display::Stage>(Pickable<Instances::fl_display::Stage>);

}   // namespace AS3
}   // namespace GFx
}   // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Display_All_17

// @f4 0x14223fa50
namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Display_All_18 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Object {};

// A wrapper that carries one AS3 object pointer.
template <class T>
class Pickable {
public:
    T* pV;   // +0x00
};

class Value {
public:
    void Pick(Object* p);

    template <class T>
    void Pick(Pickable<T> v);
};

namespace Instances {
namespace fl_display {

class Stage : public Object {};

} // namespace fl_display
} // namespace Instances

template <class T>
void Value::Pick(Pickable<T> v)
{
    Pick(v.pV);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x14223fa50
template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_display::Stage>(
    Scaleform::GFx::AS3::Pickable<Scaleform::GFx::AS3::Instances::fl_display::Stage>);
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Display_All_18

// @f4 0x142240100
namespace ns_Scaleform_GFx_AS3_ReadArg_AS3_Obj_Display_All {
// src: PC_PDB_2019 0x142240100
void Scaleform_GFx_AS3_Value_ReleaseInternal(void *object) throw();
extern char Scaleform_GFx_AS3_fl_accessibility_AccessibilityPropertiesTI[];
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
struct TypeInfo;
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    Value() : Flags(0), Bits(0) {}
    ~Value()
    {
        unsigned int v = Flags;
        if ((int)(v & 0x1f) > 9) {
            unsigned char c = (unsigned char)(v >> 9);
            if ((c & 1) != 0)
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }
private:
    void ReleaseWeakRef() throw();
};
namespace Impl { void CoerceInternal(VM &vm, const TypeInfo &type, Value &result, const Value &value) throw(); }
} } }
using namespace Scaleform::GFx::AS3;
void Scaleform_GFx_AS3_ReadArg_AS3_Obj_Display_All(VM &vm, unsigned int n, void *& result, unsigned int argc, const Value *argv)
{
    if (argc > n) {
        Value tmp;
        Impl::CoerceInternal(vm, *reinterpret_cast<const TypeInfo *>(Scaleform_GFx_AS3_fl_accessibility_AccessibilityPropertiesTI), tmp, argv[n]);
        result = tmp.Object;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ReadArg_AS3_Obj_Display_All

// @f4 0x142240170
namespace ns_Scaleform_GFx_AS3_ReadArg_AS3_Obj_Display_All_2 {
// src: PC_PDB_2019 0x142240170
void Scaleform_GFx_AS3_Value_ReleaseInternal(void *object) throw();
extern char Scaleform_GFx_AS3_fl_display_BitmapDataTI[];
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
struct TypeInfo;
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    Value() : Flags(0), Bits(0) {}
    ~Value()
    {
        unsigned int v = Flags;
        if ((int)(v & 0x1f) > 9) {
            unsigned char c = (unsigned char)(v >> 9);
            if ((c & 1) != 0)
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }
private:
    void ReleaseWeakRef() throw();
};
namespace Impl { void CoerceInternal(VM &vm, const TypeInfo &type, Value &result, const Value &value) throw(); }
} } }
using namespace Scaleform::GFx::AS3;
void Scaleform_GFx_AS3_ReadArg_AS3_Obj_Display_All_2(VM &vm, unsigned int n, void *& result, unsigned int argc, const Value *argv)
{
    if (argc > n) {
        Value tmp;
        Impl::CoerceInternal(vm, *reinterpret_cast<const TypeInfo *>(Scaleform_GFx_AS3_fl_display_BitmapDataTI), tmp, argv[n]);
        result = tmp.Object;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ReadArg_AS3_Obj_Display_All_2

// @f4 0x1422401e0
namespace ns_Scaleform_GFx_AS3_ReadArg_AS3_Obj_Display_All_3 {
// src: PC_PDB_2019 0x1422401e0
void Scaleform_GFx_AS3_Value_ReleaseInternal(void *object) throw();
extern char Scaleform_GFx_AS3_fl_filters_BitmapFilterTI[];
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
struct TypeInfo;
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    Value() : Flags(0), Bits(0) {}
    ~Value()
    {
        unsigned int v = Flags;
        if ((int)(v & 0x1f) > 9) {
            unsigned char c = (unsigned char)(v >> 9);
            if ((c & 1) != 0)
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }
private:
    void ReleaseWeakRef() throw();
};
namespace Impl { void CoerceInternal(VM &vm, const TypeInfo &type, Value &result, const Value &value) throw(); }
} } }
using namespace Scaleform::GFx::AS3;
void Scaleform_GFx_AS3_ReadArg_AS3_Obj_Display_All_3(VM &vm, unsigned int n, void *& result, unsigned int argc, const Value *argv)
{
    if (argc > n) {
        Value tmp;
        Impl::CoerceInternal(vm, *reinterpret_cast<const TypeInfo *>(Scaleform_GFx_AS3_fl_filters_BitmapFilterTI), tmp, argv[n]);
        result = tmp.Object;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ReadArg_AS3_Obj_Display_All_3

// @f4 0x142240250
namespace ns_Scaleform_GFx_AS3_ReadArg_AS3_Obj_Display_All_4 {
// src: PC_PDB_2019 0x142240250
void Scaleform_GFx_AS3_Value_ReleaseInternal(void *object) throw();
extern char Scaleform_GFx_AS3_fl_geom_ColorTransformTI[];
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
struct TypeInfo;
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    Value() : Flags(0), Bits(0) {}
    ~Value()
    {
        unsigned int v = Flags;
        if ((int)(v & 0x1f) > 9) {
            unsigned char c = (unsigned char)(v >> 9);
            if ((c & 1) != 0)
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }
private:
    void ReleaseWeakRef() throw();
};
namespace Impl { void CoerceInternal(VM &vm, const TypeInfo &type, Value &result, const Value &value) throw(); }
} } }
using namespace Scaleform::GFx::AS3;
void Scaleform_GFx_AS3_ReadArg_AS3_Obj_Display_All_4(VM &vm, unsigned int n, void *& result, unsigned int argc, const Value *argv)
{
    if (argc > n) {
        Value tmp;
        Impl::CoerceInternal(vm, *reinterpret_cast<const TypeInfo *>(Scaleform_GFx_AS3_fl_geom_ColorTransformTI), tmp, argv[n]);
        result = tmp.Object;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ReadArg_AS3_Obj_Display_All_4

// @f4 0x1422402c0
namespace ns_Scaleform_GFx_AS3_ReadArg_AS3_Obj_Display_All_5 {
// src: PC_PDB_2019 0x1422402c0
// Scaleform::GFx::AS3::ReadArg<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject * __ptr64>

namespace Scaleform { namespace GFx { namespace AS3 {

class VM;
class Value;

void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Value & v);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Value & v);

namespace Instances { namespace fl_display { class DisplayObject; } }

struct TypeInfo
{
    unsigned    Type;
};

union VU
{
    void *      Ptr;
    double      Number;
    bool        Boolean;
    int         Int32;
    unsigned    UInt32;
    __int64     Qwords[2];
};

struct Extra
{
    unsigned __int64    Bits;
};

class Value
{
public:
    enum ValueType
    {
        VT_Undefined    = 0,
        VT_Object       = 9
    };
    enum
    {
        VF_WeakRef      = 0x200
    };

    unsigned long   Flags;
    Extra           Bonus;
    VU              value;

    Value() : Flags(VT_Undefined) { Bonus.Bits = 0; }

    void Release()
    {
        ValueType type = (ValueType)(Flags & 0x1F);
        if (type > VT_Object)
        {
            bool weak = (Flags & VF_WeakRef) != 0;
            if (weak)
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(*this);
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(*this);
        }
    }
};

void Scaleform_GFx_AS3_Impl_CoerceInternal(VM & vm, const TypeInfo & type, Value & result, const Value & v);

extern const TypeInfo Scaleform_GFx_AS3_fl_display_DisplayObjectTI;

template<class T>
void ReadArg(VM & vm, unsigned int n, T & result, unsigned int argc, const Value * argv)
{
    if (argc > n)
    {
        Value v;
        Scaleform_GFx_AS3_Impl_CoerceInternal(vm, Scaleform_GFx_AS3_fl_display_DisplayObjectTI, v, argv[n]);
        result = static_cast<T>(v.value.Ptr);
        v.Release();
    }
}

template void ReadArg<Instances::fl_display::DisplayObject *>(VM & vm, unsigned int n,
    Instances::fl_display::DisplayObject * & result, unsigned int argc, const Value * argv);

}}}
}   // namespace ns_Scaleform_GFx_AS3_ReadArg_AS3_Obj_Display_All_5

// @f4 0x142240330
namespace ns_Scaleform_GFx_AS3_ReadArg_AS3_Obj_Display_All_6 {
// src: PC_PDB_2019 0x142240330
void Scaleform_GFx_AS3_Value_ReleaseInternal(void *object) throw();
extern char Scaleform_GFx_AS3_fl_system_LoaderContextTI[];
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
struct TypeInfo;
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    Value() : Flags(0), Bits(0) {}
    ~Value()
    {
        unsigned int v = Flags;
        if ((int)(v & 0x1f) > 9) {
            unsigned char c = (unsigned char)(v >> 9);
            if ((c & 1) != 0)
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }
private:
    void ReleaseWeakRef() throw();
};
namespace Impl { void CoerceInternal(VM &vm, const TypeInfo &type, Value &result, const Value &value) throw(); }
} } }
using namespace Scaleform::GFx::AS3;
void Scaleform_GFx_AS3_ReadArg_AS3_Obj_Display_All_5(VM &vm, unsigned int n, void *& result, unsigned int argc, const Value *argv)
{
    if (argc > n) {
        Value tmp;
        Impl::CoerceInternal(vm, *reinterpret_cast<const TypeInfo *>(Scaleform_GFx_AS3_fl_system_LoaderContextTI), tmp, argv[n]);
        result = tmp.Object;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ReadArg_AS3_Obj_Display_All_6

// @f4 0x1422403a0
namespace ns_Scaleform_GFx_AS3_ReadArg_Scaleform_GFx_AS3_Instances_fl_geom_Matrix {
// src: PC_PDB_2019 0x1422403a0
void Scaleform_GFx_AS3_Value_ReleaseInternal(void *object) throw();
extern char Scaleform_GFx_AS3_fl_geom_MatrixTI[];
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
struct TypeInfo;
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    Value() : Flags(0), Bits(0) {}
    ~Value()
    {
        unsigned int v = Flags;
        if ((int)(v & 0x1f) > 9) {
            unsigned char c = (unsigned char)(v >> 9);
            if ((c & 1) != 0)
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }
private:
    void ReleaseWeakRef() throw();
};
namespace Impl { void CoerceInternal(VM &vm, const TypeInfo &type, Value &result, const Value &value) throw(); }
} } }
using namespace Scaleform::GFx::AS3;
void Scaleform_GFx_AS3_ReadArg_Scaleform_GFx_AS3_Instances_fl_geom_Matrix(VM &vm, unsigned int n, void *& result, unsigned int argc, const Value *argv)
{
    if (argc > n) {
        Value tmp;
        Impl::CoerceInternal(vm, *reinterpret_cast<const TypeInfo *>(Scaleform_GFx_AS3_fl_geom_MatrixTI), tmp, argv[n]);
        result = tmp.Object;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ReadArg_Scaleform_GFx_AS3_Instances_fl_geom_Matrix

// @f4 0x142240410
namespace ns_Scaleform_GFx_AS3_ReadArg_Scaleform_GFx_AS3_Instances_fl_Object {
struct Variant_142245810;

struct ArrayItem
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct LocalData
{
    int flags;
    int unk04;
    void* unk08;
    void* result;
};

struct LookupObject
{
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
    virtual bool unk58(void* item, LocalData* local) = 0;
};

struct Object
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
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    LookupObject* unk1d8;
};
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Variant_142245810*);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Variant_142245810*);

void Scaleform_GFx_AS3_ReadArg_Scaleform_GFx_AS3_Instances_fl_Object(Object* object, uint32_t index, void** out, uint32_t limit, ArrayItem* base)
{
    if (limit <= index)
        return;

    LookupObject* lookup = object->unk1d8;

    LocalData local;
    local.flags = 0;
    local.unk08 = 0;

    ArrayItem* item = &base[index];
    if (lookup->unk58(item, &local))
        *out = local.result;

    int flags = local.flags;
    if ((flags & 0x1f) > 9)
    {
        if ((uint8_t)((uint32_t)flags >> 9) & 1)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef((Variant_142245810*)&local);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal((Variant_142245810*)&local);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ReadArg_Scaleform_GFx_AS3_Instances_fl_Object

// @f4 0x142240490
namespace ns_Scaleform_GFx_AS3_ReadArg_Scaleform_GFx_AS3_Instances_fl_geom_Point {
// src: PC_PDB_2019 0x142240490
void Scaleform_GFx_AS3_Value_ReleaseInternal(void *object) throw();
extern char Scaleform_GFx_AS3_fl_geom_PointTI[];
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
struct TypeInfo;
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    Value() : Flags(0), Bits(0) {}
    ~Value()
    {
        unsigned int v = Flags;
        if ((int)(v & 0x1f) > 9) {
            unsigned char c = (unsigned char)(v >> 9);
            if ((c & 1) != 0)
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }
private:
    void ReleaseWeakRef() throw();
};
namespace Impl { void CoerceInternal(VM &vm, const TypeInfo &type, Value &result, const Value &value) throw(); }
} } }
using namespace Scaleform::GFx::AS3;
void Scaleform_GFx_AS3_ReadArg_Scaleform_GFx_AS3_Instances_fl_geom_Point(VM &vm, unsigned int n, void *& result, unsigned int argc, const Value *argv)
{
    if (argc > n) {
        Value tmp;
        Impl::CoerceInternal(vm, *reinterpret_cast<const TypeInfo *>(Scaleform_GFx_AS3_fl_geom_PointTI), tmp, argv[n]);
        result = tmp.Object;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ReadArg_Scaleform_GFx_AS3_Instances_fl_geom_Point

// @f4 0x142240500
namespace ns_Scaleform_GFx_AS3_ReadArg_Scaleform_GFx_AS3_Instances_fl_geom_Rectangle {
// src: PC_PDB_2019 0x142240500
void Scaleform_GFx_AS3_Value_ReleaseInternal(void *object) throw();
extern char Scaleform_GFx_AS3_fl_geom_RectangleTI[];
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
struct TypeInfo;
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    Value() : Flags(0), Bits(0) {}
    ~Value()
    {
        unsigned int v = Flags;
        if ((int)(v & 0x1f) > 9) {
            unsigned char c = (unsigned char)(v >> 9);
            if ((c & 1) != 0)
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }
private:
    void ReleaseWeakRef() throw();
};
namespace Impl { void CoerceInternal(VM &vm, const TypeInfo &type, Value &result, const Value &value) throw(); }
} } }
using namespace Scaleform::GFx::AS3;
void Scaleform_GFx_AS3_ReadArg_Scaleform_GFx_AS3_Instances_fl_geom_Rectangle(VM &vm, unsigned int n, void *& result, unsigned int argc, const Value *argv)
{
    if (argc > n) {
        Value tmp;
        Impl::CoerceInternal(vm, *reinterpret_cast<const TypeInfo *>(Scaleform_GFx_AS3_fl_geom_RectangleTI), tmp, argv[n]);
        result = tmp.Object;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ReadArg_Scaleform_GFx_AS3_Instances_fl_geom_Rectangle

// @f4 0x142240570
namespace ns_Scaleform_GFx_AS3_ReadArg_AS3_Obj_Display_All_7 {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM;
struct TypeInfo;
extern const TypeInfo Scaleform_GFx_AS3_fl_media_SoundTransformTI;

class Value;
void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* v) throw();

class Value
{
public:
    enum { kKindMask = 0x1f, kWeakBit = 0x200 };

    Value() : Flags(0) { Bonus.pWeak = 0; }
    ~Value() throw()
    {
        if (GetKind() > 9)
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }

    int GetKind() const { return Flags & kKindMask; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }

private:
    void ReleaseWeakRef() throw();

public:

    unsigned long Flags;
    union { void* pWeak; unsigned long long raw; } Bonus;
    void* pObject;
    void* extra;
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value) throw();
}

namespace Instances { namespace fl_media { class SoundTransform; } }

// src: PC_PDB_2019 0x142240570
template <class T>
void ReadArg(VM& vm, unsigned int n, T& result, unsigned int argc, const Value* argv);

template <>
void ReadArg<Instances::fl_media::SoundTransform*>(VM& vm, unsigned int n, Instances::fl_media::SoundTransform*& result, unsigned int argc, const Value* argv)
{
    if (argc > n)
    {
        Value v;
        Impl::CoerceInternal(vm, Scaleform_GFx_AS3_fl_media_SoundTransformTI, v, argv[n]);
        result = static_cast<Instances::fl_media::SoundTransform*>(v.pObject);
    }
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_ReadArg_AS3_Obj_Display_All_7

// @f4 0x1422405e0
namespace ns_Scaleform_GFx_AS3_ReadArg_Scaleform_GFx_AS3_Instances_fl_display_Sprite {
// src: PC_PDB_2019 0x1422405e0
void Scaleform_GFx_AS3_Value_ReleaseInternal(void *object) throw();
extern char Scaleform_GFx_AS3_fl_display_SpriteTI[];
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
struct TypeInfo;
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    Value() : Flags(0), Bits(0) {}
    ~Value()
    {
        unsigned int v = Flags;
        if ((int)(v & 0x1f) > 9) {
            unsigned char c = (unsigned char)(v >> 9);
            if ((c & 1) != 0)
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }
private:
    void ReleaseWeakRef() throw();
};
namespace Impl { void CoerceInternal(VM &vm, const TypeInfo &type, Value &result, const Value &value) throw(); }
} } }
using namespace Scaleform::GFx::AS3;
void Scaleform_GFx_AS3_ReadArg_Scaleform_GFx_AS3_Instances_fl_display_Sprite(VM &vm, unsigned int n, void *& result, unsigned int argc, const Value *argv)
{
    if (argc > n) {
        Value tmp;
        Impl::CoerceInternal(vm, *reinterpret_cast<const TypeInfo *>(Scaleform_GFx_AS3_fl_display_SpriteTI), tmp, argv[n]);
        result = tmp.Object;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ReadArg_Scaleform_GFx_AS3_Instances_fl_display_Sprite

// @f4 0x142240650
namespace ns_Scaleform_GFx_AS3_ReadArg_Scaleform_GFx_AS3_Instances_fl_geom_Transform {
// src: PC_PDB_2019 0x142240650
void Scaleform_GFx_AS3_Value_ReleaseInternal(void *object) throw();
extern char Scaleform_GFx_AS3_fl_geom_TransformTI[];
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
struct TypeInfo;
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    Value() : Flags(0), Bits(0) {}
    ~Value()
    {
        unsigned int v = Flags;
        if ((int)(v & 0x1f) > 9) {
            unsigned char c = (unsigned char)(v >> 9);
            if ((c & 1) != 0)
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }
private:
    void ReleaseWeakRef() throw();
};
namespace Impl { void CoerceInternal(VM &vm, const TypeInfo &type, Value &result, const Value &value) throw(); }
} } }
using namespace Scaleform::GFx::AS3;
void Scaleform_GFx_AS3_ReadArg_Scaleform_GFx_AS3_Instances_fl_geom_Transform(VM &vm, unsigned int n, void *& result, unsigned int argc, const Value *argv)
{
    if (argc > n) {
        Value tmp;
        Impl::CoerceInternal(vm, *reinterpret_cast<const TypeInfo *>(Scaleform_GFx_AS3_fl_geom_TransformTI), tmp, argv[n]);
        result = tmp.Object;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ReadArg_Scaleform_GFx_AS3_Instances_fl_geom_Transform

// @f4 0x1422406c0
namespace ns_Scaleform_GFx_AS3_ReadArg_Scaleform_GFx_AS3_Instances_fl_geom_Vector3D {
// src: PC_PDB_2019 0x1422406c0
void Scaleform_GFx_AS3_Value_ReleaseInternal(void *object) throw();
extern char Scaleform_GFx_AS3_fl_geom_Vector3DTI[];
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
struct TypeInfo;
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    Value() : Flags(0), Bits(0) {}
    ~Value()
    {
        unsigned int v = Flags;
        if ((int)(v & 0x1f) > 9) {
            unsigned char c = (unsigned char)(v >> 9);
            if ((c & 1) != 0)
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }
private:
    void ReleaseWeakRef() throw();
};
namespace Impl { void CoerceInternal(VM &vm, const TypeInfo &type, Value &result, const Value &value) throw(); }
} } }
using namespace Scaleform::GFx::AS3;
void Scaleform_GFx_AS3_ReadArg_Scaleform_GFx_AS3_Instances_fl_geom_Vector3D(VM &vm, unsigned int n, void *& result, unsigned int argc, const Value *argv)
{
    if (argc > n) {
        Value tmp;
        Impl::CoerceInternal(vm, *reinterpret_cast<const TypeInfo *>(Scaleform_GFx_AS3_fl_geom_Vector3DTI), tmp, argv[n]);
        result = tmp.Object;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ReadArg_Scaleform_GFx_AS3_Instances_fl_geom_Vector3D

// @f4 0x142240730
namespace ns_Scaleform_GFx_AS3_ReadArg_AS3_Obj_Display_All_8 {
// src: PC_PDB_2019 0x142240730
void Scaleform_GFx_AS3_Value_ReleaseInternal(void *object) throw();
extern char Scaleform_GFx_AS3_fl_vec_Vector_doubleTI[];
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
struct TypeInfo;
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    Value() : Flags(0), Bits(0) {}
    ~Value()
    {
        unsigned int v = Flags;
        if ((int)(v & 0x1f) > 9) {
            unsigned char c = (unsigned char)(v >> 9);
            if ((c & 1) != 0)
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }
private:
    void ReleaseWeakRef() throw();
};
namespace Impl { void CoerceInternal(VM &vm, const TypeInfo &type, Value &result, const Value &value) throw(); }
} } }
using namespace Scaleform::GFx::AS3;
void Scaleform_GFx_AS3_ReadArg_AS3_Obj_Display_All_6(VM &vm, unsigned int n, void *& result, unsigned int argc, const Value *argv)
{
    if (argc > n) {
        Value tmp;
        Impl::CoerceInternal(vm, *reinterpret_cast<const TypeInfo *>(Scaleform_GFx_AS3_fl_vec_Vector_doubleTI), tmp, argv[n]);
        result = tmp.Object;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ReadArg_AS3_Obj_Display_All_8

// @f4 0x1422407a0
namespace ns_Scaleform_GFx_AS3_ReadArg_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int {
// src: PC_PDB_2019 0x1422407a0
void Scaleform_GFx_AS3_Value_ReleaseInternal(void *object) throw();
extern char Scaleform_GFx_AS3_fl_vec_Vector_intTI[];
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
struct TypeInfo;
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    Value() : Flags(0), Bits(0) {}
    ~Value()
    {
        unsigned int v = Flags;
        if ((int)(v & 0x1f) > 9) {
            unsigned char c = (unsigned char)(v >> 9);
            if ((c & 1) != 0)
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }
private:
    void ReleaseWeakRef() throw();
};
namespace Impl { void CoerceInternal(VM &vm, const TypeInfo &type, Value &result, const Value &value) throw(); }
} } }
using namespace Scaleform::GFx::AS3;
void Scaleform_GFx_AS3_ReadArg_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int(VM &vm, unsigned int n, void *& result, unsigned int argc, const Value *argv)
{
    if (argc > n) {
        Value tmp;
        Impl::CoerceInternal(vm, *reinterpret_cast<const TypeInfo *>(Scaleform_GFx_AS3_fl_vec_Vector_intTI), tmp, argv[n]);
        result = tmp.Object;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ReadArg_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int

// @f4 0x142240810
namespace ns_Scaleform_GFx_AS3_ReadArg_AS3_Obj_Display_All_9 {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM;
struct TypeInfo;
extern const TypeInfo Scaleform_GFx_AS3_fl_vec_Vector_objectTI;

class Value;
void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* v) throw();

class Value
{
public:
    enum { kKindMask = 0x1f, kWeakBit = 0x200 };

    Value() : Flags(0) { Bonus.pWeak = 0; }
    ~Value() throw()
    {
        if (GetKind() > 9)
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }

    int GetKind() const { return Flags & kKindMask; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }

private:
    void ReleaseWeakRef() throw();

public:

    unsigned long Flags;
    union { void* pWeak; unsigned long long raw; } Bonus;
    void* pObject;
    void* extra;
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value) throw();
}

namespace Instances { namespace fl_vec { class Vector_object; } }

// src: PC_PDB_2019 0x142240810
template <class T>
void ReadArg(VM& vm, unsigned int n, T& result, unsigned int argc, const Value* argv);

template <>
void ReadArg<Instances::fl_vec::Vector_object*>(VM& vm, unsigned int n, Instances::fl_vec::Vector_object*& result, unsigned int argc, const Value* argv)
{
    if (argc > n)
    {
        Value v;
        Impl::CoerceInternal(vm, Scaleform_GFx_AS3_fl_vec_Vector_objectTI, v, argv[n]);
        result = static_cast<Instances::fl_vec::Vector_object*>(v.pObject);
    }
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_ReadArg_AS3_Obj_Display_All_9

// @f4 0x142240880
namespace ns_Scaleform_GFx_AS3_ReadArg_Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM;
struct TypeInfo;
extern const TypeInfo Scaleform_GFx_AS3_fl_vec_Vector_uintTI;

class Value;
void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* v) throw();

class Value
{
public:
    enum { kKindMask = 0x1f, kWeakBit = 0x200 };

    Value() : Flags(0) { Bonus.pWeak = 0; }
    ~Value() throw()
    {
        if (GetKind() > 9)
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }

    int GetKind() const { return Flags & kKindMask; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }

private:
    void ReleaseWeakRef() throw();

public:

    unsigned long Flags;
    union { void* pWeak; unsigned long long raw; } Bonus;
    void* pObject;
    void* extra;
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value) throw();
}

namespace Instances { namespace fl_vec { class Vector_uint; } }

// src: PC_PDB_2019 0x142240880
template <class T>
void ReadArg(VM& vm, unsigned int n, T& result, unsigned int argc, const Value* argv);

template <>
void ReadArg<Instances::fl_vec::Vector_uint*>(VM& vm, unsigned int n, Instances::fl_vec::Vector_uint*& result, unsigned int argc, const Value* argv)
{
    if (argc > n)
    {
        Value v;
        Impl::CoerceInternal(vm, Scaleform_GFx_AS3_fl_vec_Vector_uintTI, v, argv[n]);
        result = static_cast<Instances::fl_vec::Vector_uint*>(v.pObject);
    }
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_ReadArg_Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint

// @f4 0x1422408f0
namespace ns_Scaleform_Alg_Swap_AS3_Obj_Display_All {
struct Source;
struct Variant_142245810;

struct Variant_1422408f0 {
    int32_t bits;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
};
void Scaleform_GFx_AS3_Value_AddRefWeakRef(Source*);
void Scaleform_GFx_AS3_Value_AddRefInternal(Source*);
void Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Value(Variant_1422408f0* variant, Variant_1422408f0* other);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Variant_142245810*);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Variant_142245810*);

void Scaleform_Alg_Swap_AS3_Obj_Display_All(Variant_1422408f0* self, Variant_1422408f0* other)
{
    Variant_1422408f0 temp;
    temp.bits = self->bits;
    temp.unk08 = self->unk08;
    temp.unk10 = self->unk10;
    temp.unk18 = self->unk18;

    int bitsCopy = self->bits;
    if ((bitsCopy & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)bitsCopy >> 9) & 1)
            Scaleform_GFx_AS3_Value_AddRefWeakRef((Source*)self);
        else
            Scaleform_GFx_AS3_Value_AddRefInternal((Source*)self);
    }

    temp.unk20 = self->unk20;
    Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Value(self, other);
    self->unk20 = other->unk20;
    Scaleform_GFx_AS3_Value_Assign_Scaleform_GFx_AS3_Value(other, &temp);
    other->unk20 = temp.unk20;

    int tempBits = temp.bits;
    if ((tempBits & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)tempBits >> 9) & 1)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef((Variant_142245810*)&temp);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal((Variant_142245810*)&temp);
    }
}
}   // namespace ns_Scaleform_Alg_Swap_AS3_Obj_Display_All

// @f4 0x142240eb0
namespace ns_Scaleform_GFx_AS3_Impl_Coerce_ctor_AS3_Obj_Display_All_8 {
struct Variant_142245810;

struct ResultHolder {
    uint32_t flags;
    uint32_t unk04;
    uint64_t value;
    uint64_t unk10;
};

struct Provider {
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
    virtual bool unk58(void* arg, ResultHolder* result);
};

struct Owner {
    uint8_t unk000[0x1d8];
    Provider* provider;
};
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Variant_142245810*);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Variant_142245810*);

Owner* Scaleform_GFx_AS3_Impl_Coerce_ctor_AS3_Obj_Display_All(Owner* owner, Owner* source, uint64_t* outValue, void* arg)
{
    ResultHolder result;
    result.flags = 0;
    result.value = 0;

    if (source->provider->unk58(arg, &result))
        *outValue = result.unk10;

    uint32_t flags = result.flags;
    if ((int32_t)(flags & 0x1f) > 9)
    {
        if ((uint8_t)((flags >> 9) & 1))
            Scaleform_GFx_AS3_Value_ReleaseWeakRef((Variant_142245810*)&result);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal((Variant_142245810*)&result);
    }

    return owner;
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_Coerce_ctor_AS3_Obj_Display_All_8

// @f4 0x1422411b0
namespace ns_Scaleform_GFx_AS3_Impl_Coerce_ctor_AS3_Obj_Display_All_14 {
class AS3Value
{
public:
    AS3Value() throw() : flags(0), bonus(0) {}
    ~AS3Value() throw()
    {
        if (IsRefCounted())
            Release();
    }

    enum KindType
    {
        kNamespace = 9
    };

    KindType GetKind() const { return KindType(flags & 0x1F); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (flags >> 9) & 1; }

    void Release()
    {
        if (IsWeakRef())
            Scaleform_GFx_AS3_Value_ReleaseWeakRef();
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal();
    }

    void Scaleform_GFx_AS3_Value_ReleaseInternal() throw();   // ReleaseInternal
    void Scaleform_GFx_AS3_Value_ReleaseWeakRef() throw();   // ReleaseWeakRef

    uint32_t flags;     // 0x00
    void* bonus;        // 0x08
    void* object;       // 0x10
    void* extra;        // 0x18
};

extern char Scaleform_GFx_AS3_fl_geom_Vector3DTI;   // target type info for the conversion

void Scaleform_GFx_AS3_Impl_CoerceInternal(void* vm, void* type, AS3Value* result, const AS3Value* source) throw();

struct Coerce
{
    Coerce(void* vm, void** to, const AS3Value& from);
};

Coerce::Coerce(void* vm, void** to, const AS3Value& from)
{
    AS3Value r;
    Scaleform_GFx_AS3_Impl_CoerceInternal(vm, &Scaleform_GFx_AS3_fl_geom_Vector3DTI, &r, &from);
    *to = r.object;
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_Coerce_ctor_AS3_Obj_Display_All_14

// @f4 0x142241740
namespace ns_Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_AS3_Obj_Display_All_8 {
// src: PC_PDB_2019 0x142241740

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class Value;

namespace Instances
{
namespace fl_display
{

// The AS3 object the smart pointer owns. Only the reference count of its base
// is touched by the release path of this function; the words ahead of it
// belong to the bases (vtable and GC bookkeeping).
class Graphics
{
public:
    void*    pVTable;
    void*    pWeakRef;
    void*    pPrototype;
    void*    pGCState;
    unsigned RefCount;

    void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal() const;
};

} // namespace fl_display
} // namespace Instances

void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(Value* to, Instances::fl_display::Graphics* pobject);

// Reference counted smart pointer to an AS3 object. A pointer with the lowest
// bit set refers to an immutable object and is released by clearing that bit.
template<class T>
class SPtr
{
public:
    T* pObject;

    SPtr(const SPtr& src) : pObject(src.pObject) {}

    void Release()
    {
        T* pObj = pObject;
        if (pObj)
        {
            if ((uintptr_t)pObj & 1)
                pObject = (T*)((uintptr_t)pObj - 1);
            else if (pObj->RefCount & 0x3fffffu)
            {
                pObj->RefCount = pObj->RefCount - 1;
                pObj->Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal();
            }
        }
    }
};

namespace Impl
{

template<class T, class U>
class ConvertUnsafe
{
public:
    ConvertUnsafe(U& to, T from)
    {
        Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(&to, from.pObject);
        from.Release();
    }
};

} // namespace Impl

template class Impl::ConvertUnsafe<SPtr<Instances::fl_display::Graphics>, Value>;

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_AS3_Obj_Display_All_8

// @f4 0x142241890
namespace ns_Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_AS3_Obj_Display_All_11 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
class RefCountBaseGC
{
    template <class T> friend class SPtr;
    void ReleaseInternal() const throw();
    char pad[0x20];
public:
    uint32_t RefCount;
};

namespace Instances {
namespace fl_geom {
class Point : public RefCountBaseGC<328>
{
};
}
}

template <class T>
class SPtr
{
public:
    SPtr(const SPtr& other) throw() : pObject(other.pObject) {}
    ~SPtr() throw()
    {
        T* object = pObject;
        if (object)
        {
            if ((uintptr_t)object & 1)
            {
                pObject = (T*)((uintptr_t)object - 1);
            }
            else if (object->RefCount & 0x3FFFFF)
            {
                object->RefCount = object->RefCount - 1;
                object->ReleaseInternal();
            }
        }
    }
    T* pObject;
};

class Value
{
public:
    void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(Instances::fl_geom::Point* apObj) throw();
    uint32_t Flags;
    char pad[4];
    void* Bonus;
    void* object;
    char pad2[8];
};

namespace Impl {

class ConvertUnsafe
{
public:
    ConvertUnsafe* Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_AS3_Obj_Display_All(Value& to, SPtr<Instances::fl_geom::Point> from);
};

// src: PC_PDB_2019 0x142241890
ConvertUnsafe* ConvertUnsafe::Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_AS3_Obj_Display_All(Value& to, SPtr<Instances::fl_geom::Point> from)
{
    to.Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(from.pObject);
    return this;
}

}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_AS3_Obj_Display_All_11

// @f4 0x142241fb0
namespace ns_Scaleform_GFx_AS3_DefArgs3_ctor_AS3_Obj_Display_All {
struct Source
{
    uint32_t flags;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct Dest
{
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

void Scaleform_GFx_AS3_Value_AddRefWeakRef(Source* source);
void Scaleform_GFx_AS3_Value_AddRefInternal(Source* source);

Dest* Scaleform_GFx_AS3_DefArgs3_ctor_AS3_Obj_Display_All(Dest* dest, void* arg, uint32_t value, Source* source)
{
    dest->unk00 = arg;
    dest->unk08 = value;
    dest->unk10 = source->flags;
    dest->unk18 = source->unk08;
    dest->unk20 = source->unk10;
    dest->unk28 = source->unk18;

    uint32_t flags = source->flags;
    if ((int)(flags & 0x1f) > 9)
    {
        if ((uint8_t)((flags >> 9) & 1))
            Scaleform_GFx_AS3_Value_AddRefWeakRef(source);
        else
            Scaleform_GFx_AS3_Value_AddRefInternal(source);
    }
    return dest;
}
}   // namespace ns_Scaleform_GFx_AS3_DefArgs3_ctor_AS3_Obj_Display_All

// @f4 0x142242140
namespace ns_Scaleform_GFx_AS3_DefArgs4_ctor_AS3_Obj_Display_All {
namespace Scaleform { namespace GFx { namespace AS3 {

struct Value {
    uint32_t Flags;
    uint32_t pad;
    uint64_t Bonus;
    uint64_t v0;
    uint64_t v1;

    void AddRef() const;
private:
    void AddRefWeakRef() const;      // src: PDB
    void AddRefInternal() const;     // src: PDB
};

inline void Value::AddRef() const
{
    if ((int)(Flags & 0x1f) > 9) {
        if ((uint8_t)(Flags >> 9) & 1) {
            AddRefWeakRef();
        } else {
            AddRefInternal();
        }
    }
}

struct DefArgs4_x {
    void* a0;
    int a1;
    Value a2;
    void* a3;
};

// src: reasoned 0x142242140
DefArgs4_x* Scaleform_GFx_AS3_DefArgs4_ctor_AS3_Obj_Display_All(DefArgs4_x* self, void* a0, int a1, const Value& a2, void* a3)
{
    self->a0 = a0;
    self->a1 = a1;
    self->a2.Flags = a2.Flags;
    self->a2.Bonus = a2.Bonus;
    self->a2.v0 = a2.v0;
    self->a2.v1 = a2.v1;
    a2.AddRef();
    self->a3 = a3;
    return self;
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_DefArgs4_ctor_AS3_Obj_Display_All

// @f4 0x1422422b0
namespace ns_Scaleform_GFx_AS3_DefArgs5_ctor_AS3_Obj_Display_All {
struct Source;

struct Variant
{
    int32_t bits;
    uint64_t value;
    uint64_t extra0;
    uint64_t extra1;
};

struct Result
{
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
    int32_t bits;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t unk38;
};
void Scaleform_GFx_AS3_Value_AddRefWeakRef(Source*);
void Scaleform_GFx_AS3_Value_AddRefInternal(Source*);

Result* Scaleform_GFx_AS3_DefArgs5_ctor_AS3_Obj_Display_All(Result* self, void* ptr, uint32_t count, Variant* variant, uint64_t extra, uint32_t extraCount)
{
    self->unk00 = ptr;
    self->unk08 = count;
    self->bits = variant->bits;
    self->unk18 = variant->value;
    self->unk20 = variant->extra0;
    self->unk28 = variant->extra1;

    int bitsCopy = variant->bits;
    if ((bitsCopy & 0x1F) > 9)
    {
        if ((uint8_t)((uint32_t)bitsCopy >> 9) & 1)
            Scaleform_GFx_AS3_Value_AddRefWeakRef((Source*)variant);
        else
            Scaleform_GFx_AS3_Value_AddRefInternal((Source*)variant);
    }

    self->unk30 = extra;
    self->unk38 = extraCount;
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_DefArgs5_ctor_AS3_Obj_Display_All

// @f4 0x142242e20
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Display_All {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM { public: char pad00[0xa8]; bool HandleException; };
struct TypeInfo { char pad[1]; };
extern TypeInfo Scaleform_GFx_AS3_fl_accessibility_AccessibilityPropertiesTI;

class Value
{
public:
    Value() throw() : Flags(0), Bonus(0) {}
    ~Value() throw()
    {
        if (IsRefCounted())
            Release();
    }
    enum KindType { kNamespace = 9 };
    KindType GetKind() const { return KindType(Flags & 0x1F); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal();
    }
    void Scaleform_GFx_AS3_Value_ReleaseInternal() throw();

    unsigned long Flags;
    void* Bonus;
    void* object;
    void* extra;
private:
    void ReleaseWeakRef() throw();
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value) throw();
}

namespace Instances { namespace fl_accessibility { class AccessibilityProperties; } }

template <class T> struct DefArgs1 { T _0; };

template <class T0, class T1> class UnboxArgV1;

template <>
class UnboxArgV1<const Value, Instances::fl_accessibility::AccessibilityProperties*>
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<Instances::fl_accessibility::AccessibilityProperties*>& da);
    VM& vm;
    Value& result;
    Instances::fl_accessibility::AccessibilityProperties* a0;
};

// src: PC_PDB_2019 0x142242e20
UnboxArgV1<const Value, Instances::fl_accessibility::AccessibilityProperties*>::UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<Instances::fl_accessibility::AccessibilityProperties*>& da)
    : vm(vm), result(result), a0(da._0)
{
    if (argc > 0)
    {
        Value r;
        Impl::CoerceInternal(vm, Scaleform_GFx_AS3_fl_accessibility_AccessibilityPropertiesTI, r, argv[0]);
        a0 = (Instances::fl_accessibility::AccessibilityProperties*)r.object;
    }
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Display_All

// @f4 0x142242eb0
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Display_All_2 {
// src: PC_PDB_2019 0x142242eb0 (AS3 UnboxArgV1<Value const, Instances::...>::UnboxArgV1)
void Scaleform_GFx_AS3_Value_ReleaseInternal(void *object) throw();
extern char Scaleform_GFx_AS3_fl_display_BitmapDataTI[];
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
struct TypeInfo;
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    Value() : Flags(0), Bits(0) {}
    ~Value()
    {
        unsigned int v = Flags;
        if ((int)(v & 0x1f) > 9) {
            unsigned char c = (unsigned char)(v >> 9);
            if ((c & 1) != 0)
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }
private:
    void ReleaseWeakRef() throw();
};
namespace Impl { void CoerceInternal(VM &vm, const TypeInfo &type, Value &result, const Value &value) throw(); }
struct UnboxArg {
    VM *vm;
    void *second;
    void *object;
};
} } }
using namespace Scaleform::GFx::AS3;
UnboxArg *Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Display_All(UnboxArg *self, VM *vm, void *second, unsigned int hasValue, const Value *value, void *const *initial)
{
    self->vm = vm;
    self->second = second;
    self->object = *initial;
    if (hasValue) {
        Value tmp;
        Impl::CoerceInternal(*vm, *reinterpret_cast<const TypeInfo *>(Scaleform_GFx_AS3_fl_display_BitmapDataTI), tmp, *value);
        self->object = tmp.Object;
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Display_All_2

// @f4 0x142242f40
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Display_All_3 {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM { public: char pad00[0xa8]; bool HandleException; };
struct TypeInfo { char pad[1]; };
extern TypeInfo Scaleform_GFx_AS3_fl_display_DisplayObjectTI;

class Value
{
public:
    Value() throw() : Flags(0), Bonus(0) {}
    ~Value() throw()
    {
        if (IsRefCounted())
            Release();
    }
    enum KindType { kNamespace = 9 };
    KindType GetKind() const { return KindType(Flags & 0x1F); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal();
    }
    void Scaleform_GFx_AS3_Value_ReleaseInternal() throw();

    unsigned long Flags;
    void* Bonus;
    void* object;
    void* extra;
private:
    void ReleaseWeakRef() throw();
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value) throw();
}

namespace Instances { namespace fl_display { class DisplayObject; } }

template <class T> struct DefArgs1 { T _0; };

template <class T>
class SPtr
{
public:
    SPtr() throw() : pObject(0) {}
    T* pObject;
};

template <class T0, class T1> class UnboxArgV1;

template <>
class UnboxArgV1<const Value, Instances::fl_display::DisplayObject*>
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<Instances::fl_display::DisplayObject*>& da);
    VM& vm;
    Value& result;
    Instances::fl_display::DisplayObject* a0;
};

// src: PC_PDB_2019 0x142242f40
UnboxArgV1<const Value, Instances::fl_display::DisplayObject*>::UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<Instances::fl_display::DisplayObject*>& da)
    : vm(vm), result(result), a0(da._0)
{
    if (argc > 0)
    {
        Value r;
        Impl::CoerceInternal(vm, Scaleform_GFx_AS3_fl_display_DisplayObjectTI, r, argv[0]);
        a0 = (Instances::fl_display::DisplayObject*)r.object;
    }
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Display_All_3

// @f4 0x142242fd0
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Display_All_4 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

namespace Instances {
namespace fl {
struct Object;
}
}

template <typename T>
struct SPtr {
  T *pObject;
};

struct Value {
  struct Extra {
    void *pWeakProxy;
  };

  union VU {
    struct VS {
      struct V1 {
        void *VFunct;
      } _1;
    } VS;
  };

  unsigned long Flags;
  Extra Bonus;
  VU value;
};

void Scaleform_GFx_AS3_Value_ReleaseInternal(Value *pValue);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Value *pValue);

template <typename T>
struct DefArgs1 {
  T _0;
};

namespace ClassTraits {
namespace fl {
struct Object {
  void *vtable;
  virtual void pad_0();
  virtual void pad_1();
  virtual void pad_2();
  virtual void pad_3();
  virtual void pad_4();
  virtual void pad_5();
  virtual void pad_6();
  virtual void pad_7();
  virtual void pad_8();
  virtual void pad_9();
  virtual void pad_10();
  virtual char Coerce(const Value *pArg, Value *pResult);
};
}
}

namespace AS3 {

struct VM {
  char pad[0x1d8];
  SPtr<ClassTraits::fl::Object> TraitsObject;
};

}

template <typename T, typename U>
struct UnboxArgV1 {
  AS3::VM *Vm;
  Value *r;
  U a0;

  UnboxArgV1(AS3::VM &vm, Value &result, unsigned int argc, const Value *argv, const DefArgs1<U> &da);
};

}
}
}

namespace Scaleform {
namespace GFx {
namespace AS3 {

UnboxArgV1<const Value, Instances::fl::Object *>::UnboxArgV1(
    AS3::VM &vm, Value &result, unsigned int argc, const Value *argv, const DefArgs1<Instances::fl::Object *> &da) // src: PC_PDB_2019 0x142242fd0
{
  this->Vm = &vm;
  this->r = &result;
  this->a0 = da._0;
  if (argc != 0) {
    ClassTraits::fl::Object *pObject = vm.TraitsObject.pObject;
    Value v8;
    v8.Flags = 0;
    v8.Bonus.pWeakProxy = nullptr;
    if (pObject->Coerce(argv, &v8)) {
      this->a0 = (Instances::fl::Object *)v8.value.VS._1.VFunct;
    }
    unsigned int flags = v8.Flags;
    if (((int)(flags & 0x1F)) > 9) {
      if ((unsigned char)(flags >> 9) & 1) {
        Scaleform_GFx_AS3_Value_ReleaseWeakRef(&v8);
      } else {
        Scaleform_GFx_AS3_Value_ReleaseInternal(&v8);
      }
    }
  }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Display_All_4

// @f4 0x142243060
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Display_All_5 {
// src: PC_PDB_2019 0x142243060 (AS3 UnboxArgV1<Value const, Instances::...>::UnboxArgV1)
void Scaleform_GFx_AS3_Value_ReleaseInternal(void *object) throw();
extern char Scaleform_GFx_AS3_fl_geom_RectangleTI[];
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
struct TypeInfo;
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    Value() : Flags(0), Bits(0) {}
    ~Value()
    {
        unsigned int v = Flags;
        if ((int)(v & 0x1f) > 9) {
            unsigned char c = (unsigned char)(v >> 9);
            if ((c & 1) != 0)
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }
private:
    void ReleaseWeakRef() throw();
};
namespace Impl { void CoerceInternal(VM &vm, const TypeInfo &type, Value &result, const Value &value) throw(); }
struct UnboxArg {
    VM *vm;
    void *second;
    void *object;
};
} } }
using namespace Scaleform::GFx::AS3;
UnboxArg *Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Display_All_2(UnboxArg *self, VM *vm, void *second, unsigned int hasValue, const Value *value, void *const *initial)
{
    self->vm = vm;
    self->second = second;
    self->object = *initial;
    if (hasValue) {
        Value tmp;
        Impl::CoerceInternal(*vm, *reinterpret_cast<const TypeInfo *>(Scaleform_GFx_AS3_fl_geom_RectangleTI), tmp, *value);
        self->object = tmp.Object;
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Display_All_5

// @f4 0x142243180
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Display_All_7 {
// src: PC_PDB_2019 0x142243180 (AS3 UnboxArgV1<Value const, Instances::...>::UnboxArgV1)
void Scaleform_GFx_AS3_Value_ReleaseInternal(void *object) throw();
extern char Scaleform_GFx_AS3_fl_display_SpriteTI[];
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
struct TypeInfo;
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    Value() : Flags(0), Bits(0) {}
    ~Value()
    {
        unsigned int v = Flags;
        if ((int)(v & 0x1f) > 9) {
            unsigned char c = (unsigned char)(v >> 9);
            if ((c & 1) != 0)
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }
private:
    void ReleaseWeakRef() throw();
};
namespace Impl { void CoerceInternal(VM &vm, const TypeInfo &type, Value &result, const Value &value) throw(); }
struct UnboxArg {
    VM *vm;
    void *second;
    void *object;
};
} } }
using namespace Scaleform::GFx::AS3;
UnboxArg *Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Display_All_3(UnboxArg *self, VM *vm, void *second, unsigned int hasValue, const Value *value, void *const *initial)
{
    self->vm = vm;
    self->second = second;
    self->object = *initial;
    if (hasValue) {
        Value tmp;
        Impl::CoerceInternal(*vm, *reinterpret_cast<const TypeInfo *>(Scaleform_GFx_AS3_fl_display_SpriteTI), tmp, *value);
        self->object = tmp.Object;
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Display_All_7

// @f4 0x142243210
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Display_All_8 {
// src: PC_PDB_2019 0x142243210 (AS3 UnboxArgV1<Value const, Instances::...>::UnboxArgV1)
void Scaleform_GFx_AS3_Value_ReleaseInternal(void *object) throw();
extern char Scaleform_GFx_AS3_fl_geom_TransformTI[];
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
struct TypeInfo;
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    Value() : Flags(0), Bits(0) {}
    ~Value()
    {
        unsigned int v = Flags;
        if ((int)(v & 0x1f) > 9) {
            unsigned char c = (unsigned char)(v >> 9);
            if ((c & 1) != 0)
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }
private:
    void ReleaseWeakRef() throw();
};
namespace Impl { void CoerceInternal(VM &vm, const TypeInfo &type, Value &result, const Value &value) throw(); }
struct UnboxArg {
    VM *vm;
    void *second;
    void *object;
};
} } }
using namespace Scaleform::GFx::AS3;
UnboxArg *Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Display_All_4(UnboxArg *self, VM *vm, void *second, unsigned int hasValue, const Value *value, void *const *initial)
{
    self->vm = vm;
    self->second = second;
    self->object = *initial;
    if (hasValue) {
        Value tmp;
        Impl::CoerceInternal(*vm, *reinterpret_cast<const TypeInfo *>(Scaleform_GFx_AS3_fl_geom_TransformTI), tmp, *value);
        self->object = tmp.Object;
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Display_All_8

// @f4 0x1422432a0
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Display_All_9 {
// src: PC_PDB_2019 0x1422432a0 (AS3 UnboxArgV1<Value const, Instances::...>::UnboxArgV1)
void Scaleform_GFx_AS3_Value_ReleaseInternal(void *object) throw();
extern char Scaleform_GFx_AS3_fl_vec_Vector_intTI[];
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
struct TypeInfo;
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    Value() : Flags(0), Bits(0) {}
    ~Value()
    {
        unsigned int v = Flags;
        if ((int)(v & 0x1f) > 9) {
            unsigned char c = (unsigned char)(v >> 9);
            if ((c & 1) != 0)
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }
private:
    void ReleaseWeakRef() throw();
};
namespace Impl { void CoerceInternal(VM &vm, const TypeInfo &type, Value &result, const Value &value) throw(); }
struct UnboxArg {
    VM *vm;
    void *second;
    void *object;
};
} } }
using namespace Scaleform::GFx::AS3;
UnboxArg *Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Display_All_5(UnboxArg *self, VM *vm, void *second, unsigned int hasValue, const Value *value, void *const *initial)
{
    self->vm = vm;
    self->second = second;
    self->object = *initial;
    if (hasValue) {
        Value tmp;
        Impl::CoerceInternal(*vm, *reinterpret_cast<const TypeInfo *>(Scaleform_GFx_AS3_fl_vec_Vector_intTI), tmp, *value);
        self->object = tmp.Object;
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Display_All_9

// @f4 0x142243450
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Display_All_12 {
namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

extern "C" char Scaleform_GFx_AS3_fl_display_DisplayObjectTI;
extern "C" void Scaleform_GFx_AS3_Impl_CoerceInternal(void* apVM, const void* apTypeInfo, void* apResult, const void* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);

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
        unsigned int uiValue;
        int iValue;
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

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

namespace Instances
{
namespace fl_display
{
class DisplayObject
{
};
}
}

template <class T>
inline void UnboxValue(VM& arVM, const Value& arValue, T& arOut)
{
    UnboxValue<T>(arValue, arOut);
}

__forceinline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_display::DisplayObject*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    Scaleform_GFx_AS3_Impl_CoerceInternal(&arVM, &Scaleform_GFx_AS3_fl_display_DisplayObjectTI, &temp, &arValue);
    arOut = static_cast<Instances::fl_display::DisplayObject*>(temp.value.pObject);
    if ((temp.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(temp.Flags) >> 9) & 1;
        if (bWeak)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(&temp);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(&temp);
    }
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : pVM(&vm), pResult(&result), m_leading(), a0(da._0)
    {
        if (argc != 0)
            UnboxValue(vm, argv[0], a0);
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    Leading m_leading;                      // +0x10
    T1 a0;                                  // +0x18
};

template class UnboxArgV1<long, Instances::fl_display::DisplayObject*>;
}
}
}

// src: PC_PDB_2019 0x142243450
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Display_All_12

// @f4 0x1422434e0
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_unsigned_long_long_ctor {
struct VM {
};

struct Value {
    unsigned long Flags;
    void* Bonus;
    unsigned long long value;
};

struct DefArgs1 {
    long _0;
};

struct UnboxArgV1 {
    void* vm;
    void* result;
    unsigned int argc;
    unsigned int unk14;
    long a0;
    UnboxArgV1(VM& vm_, Value& result_, unsigned int argc_, Value const* argv_, DefArgs1 const& da);
};

struct CheckResult {
};

CheckResult Scaleform_GFx_AS3_Value_Convert2Int32(Value const* self, CheckResult* result, long* out);

// src: PC_PDB_2019 0x1422434e0
UnboxArgV1::UnboxArgV1(VM& vm_, Value& result_, unsigned int argc_, Value const* argv_, DefArgs1 const& da)
{
    vm = &vm_;
    result = &result_;
    argc = 0;
    a0 = da._0;
    if (argc_) {
        CheckResult check;
        Scaleform_GFx_AS3_Value_Convert2Int32(argv_, &check, &a0);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_unsigned_long_long_ctor

// @f4 0x142243530
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Display_All_13 {

namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

extern "C" char Scaleform_GFx_AS3_fl_geom_PointTI;
extern "C" void Scaleform_GFx_AS3_Impl_CoerceInternal(void* apVM, const void* apTypeInfo, void* apResult, const void* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);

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
        unsigned int uiValue;
        int iValue;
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

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}

    T* pObject;                             // +0x00
};

namespace Instances
{
namespace fl
{
class Array
{
};
}

namespace fl_geom
{
class Point
{
};
}
}

template <class T>
inline void UnboxValue(VM& arVM, const Value& arValue, T& arOut)
{
    UnboxValue<T>(arValue, arOut);
}

__forceinline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_geom::Point*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    Scaleform_GFx_AS3_Impl_CoerceInternal(&arVM, &Scaleform_GFx_AS3_fl_geom_PointTI, &temp, &arValue);
    arOut = static_cast<Instances::fl_geom::Point*>(temp.value.pObject);
    if ((temp.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(temp.Flags) >> 9) & 1;
        if (bWeak)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(&temp);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(&temp);
    }
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : pVM(&vm), pResult(&result), m_leading(), a0(da._0)
    {
        if (argc != 0)
            UnboxValue(vm, argv[0], a0);
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    Leading m_leading;                      // +0x10
    T1 a0;                                  // +0x18
};

template class UnboxArgV1<SPtr<Instances::fl::Array>, Instances::fl_geom::Point*>;
}
}
}

// src: PC_PDB_2019 0x142243530
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Display_All_13

// @f4 0x1422435c0
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Display_All_14 {

namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

extern "C" char Scaleform_GFx_AS3_fl_geom_RectangleTI;
extern "C" void Scaleform_GFx_AS3_Impl_CoerceInternal(void* apVM, const void* apTypeInfo, void* apResult, const void* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);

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
        unsigned int uiValue;
        int iValue;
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

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}

    T* pObject;                             // +0x00
};

namespace Instances
{
namespace fl_utils
{
class ByteArray
{
};
}

namespace fl_geom
{
class Rectangle
{
};
}
}

template <class T>
inline void UnboxValue(VM& arVM, const Value& arValue, T& arOut)
{
    UnboxValue<T>(arValue, arOut);
}

__forceinline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_geom::Rectangle*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    Scaleform_GFx_AS3_Impl_CoerceInternal(&arVM, &Scaleform_GFx_AS3_fl_geom_RectangleTI, &temp, &arValue);
    arOut = static_cast<Instances::fl_geom::Rectangle*>(temp.value.pObject);
    if ((temp.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(temp.Flags) >> 9) & 1;
        if (bWeak)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(&temp);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(&temp);
    }
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : pVM(&vm), pResult(&result), m_leading(), a0(da._0)
    {
        if (argc != 0)
            UnboxValue(vm, argv[0], a0);
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    Leading m_leading;                      // +0x10
    T1 a0;                                  // +0x18
};

template class UnboxArgV1<SPtr<Instances::fl_utils::ByteArray>, Instances::fl_geom::Rectangle*>;
}
}
}

// src: PC_PDB_2019 0x1422435c0
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Display_All_14

// @f4 0x142243700
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Display_All_16 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

namespace Scaleform {
namespace GFx {
namespace AS3 {
class VM;

class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    bool Result;
};

class Value
{
public:
    CheckResult Convert2Int32(long& result) const;
};
namespace Instances {
namespace fl_display {
class DisplayObject;
}
}

template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    T* pObject;
};

template <class T>
struct DefArgs1
{
    T _0;
};

template <class R>
class UnboxArgV0
{
public:
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result), r() {}
    VM& vm;
    Value& result;
    R r;
};


template <class R, class T1>
class UnboxArgV1 : public UnboxArgV0<R>
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da);
    T1 a0;
};

// src: PC_PDB_2019 0x142243700
template <>
UnboxArgV1<SPtr<Instances::fl_display::DisplayObject>, long>::UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<long>& da)
    : UnboxArgV0<SPtr<Instances::fl_display::DisplayObject>>(vm, result), a0(da._0)
{
    if (argc != 0)
    {
        argv[0].Convert2Int32(a0);
    }
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Display_All_16

// @f4 0x142243750
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Display_All_17 {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM { public: char pad00[0xa8]; bool HandleException; };
struct TypeInfo { char pad[1]; };
extern TypeInfo Scaleform_GFx_AS3_fl_display_DisplayObjectTI;

class Value
{
public:
    Value() throw() : Flags(0), Bonus(0) {}
    ~Value() throw()
    {
        if (IsRefCounted())
            Release();
    }
    enum KindType { kNamespace = 9 };
    KindType GetKind() const { return KindType(Flags & 0x1F); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal();
    }
    void Scaleform_GFx_AS3_Value_ReleaseInternal() throw();

    unsigned long Flags;
    void* Bonus;
    void* object;
    void* extra;
private:
    void ReleaseWeakRef() throw();
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value) throw();
}

namespace Instances { namespace fl_display { class DisplayObject; } }

template <class T> struct DefArgs1 { T _0; };

template <class T>
class SPtr
{
public:
    SPtr() throw() : pObject(0) {}
    T* pObject;
};

template <class T0, class T1> class UnboxArgV1;

template <>
class UnboxArgV1<SPtr<Instances::fl_display::DisplayObject>, Instances::fl_display::DisplayObject*>
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<Instances::fl_display::DisplayObject*>& da);
    VM& vm;
    Value& result;
    SPtr<Instances::fl_display::DisplayObject> r;
    Instances::fl_display::DisplayObject* a0;
};

// src: PC_PDB_2019 0x142243750
UnboxArgV1<SPtr<Instances::fl_display::DisplayObject>, Instances::fl_display::DisplayObject*>::UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<Instances::fl_display::DisplayObject*>& da)
    : vm(vm), result(result), a0(da._0)
{
    if (argc > 0)
    {
        Value r;
        Impl::CoerceInternal(vm, Scaleform_GFx_AS3_fl_display_DisplayObjectTI, r, argv[0]);
        a0 = (Instances::fl_display::DisplayObject*)r.object;
    }
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Display_All_17

// @f4 0x142243810
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Display_All_18 {

namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

extern "C" char Scaleform_GFx_AS3_fl_geom_RectangleTI;
extern "C" void Scaleform_GFx_AS3_Impl_CoerceInternal(void* apVM, const void* apTypeInfo, void* apResult, const void* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);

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
        unsigned int uiValue;
        int iValue;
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

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}

    T* pObject;                             // +0x00
};

namespace Instances
{
namespace fl
{
class Object
{
};
}

namespace fl_geom
{
class Rectangle
{
};
}
}

template <class T>
inline void UnboxValue(VM& arVM, const Value& arValue, T& arOut)
{
    UnboxValue<T>(arValue, arOut);
}

__forceinline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_geom::Rectangle*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    Scaleform_GFx_AS3_Impl_CoerceInternal(&arVM, &Scaleform_GFx_AS3_fl_geom_RectangleTI, &temp, &arValue);
    arOut = static_cast<Instances::fl_geom::Rectangle*>(temp.value.pObject);
    if ((temp.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(temp.Flags) >> 9) & 1;
        if (bWeak)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(&temp);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(&temp);
    }
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : pVM(&vm), pResult(&result), m_leading(), a0(da._0)
    {
        if (argc != 0)
            UnboxValue(vm, argv[0], a0);
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    Leading m_leading;                      // +0x10
    T1 a0;                                  // +0x18
};

template class UnboxArgV1<SPtr<Instances::fl::Object>, Instances::fl_geom::Rectangle*>;
}
}
}

// src: PC_PDB_2019 0x142243810
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Display_All_18

// @f4 0x1422438a0
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Display_All_19 {

namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

extern "C" char Scaleform_GFx_AS3_fl_geom_PointTI;
extern "C" void Scaleform_GFx_AS3_Impl_CoerceInternal(void* apVM, const void* apTypeInfo, void* apResult, const void* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);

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
        unsigned int uiValue;
        int iValue;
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

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}

    T* pObject;                             // +0x00
};

namespace Instances
{
namespace fl
{
class Array
{
};
}

namespace fl_geom
{
class Point
{
};
}
}

template <class T>
inline void UnboxValue(VM& arVM, const Value& arValue, T& arOut)
{
    UnboxValue<T>(arValue, arOut);
}

__forceinline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_geom::Point*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    Scaleform_GFx_AS3_Impl_CoerceInternal(&arVM, &Scaleform_GFx_AS3_fl_geom_PointTI, &temp, &arValue);
    arOut = static_cast<Instances::fl_geom::Point*>(temp.value.pObject);
    if ((temp.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(temp.Flags) >> 9) & 1;
        if (bWeak)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(&temp);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(&temp);
    }
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : pVM(&vm), pResult(&result), m_leading(), a0(da._0)
    {
        if (argc != 0)
            UnboxValue(vm, argv[0], a0);
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    Leading m_leading;                      // +0x10
    T1 a0;                                  // +0x18
};

template class UnboxArgV1<SPtr<Instances::fl_geom::Point>, Instances::fl_geom::Point*>;
}
}
}

// src: PC_PDB_2019 0x1422438a0
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Display_All_19

// @f4 0x142243930
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Display_All_20 {

namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

extern "C" char Scaleform_GFx_AS3_fl_geom_Vector3DTI;
extern "C" void Scaleform_GFx_AS3_Impl_CoerceInternal(void* apVM, const void* apTypeInfo, void* apResult, const void* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);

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
        unsigned int uiValue;
        int iValue;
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

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}

    T* pObject;                             // +0x00
};

namespace Instances
{
namespace fl
{
class Array
{
};
}

namespace fl_geom
{
class Point
{
};
class Vector3D
{
};
}
}

template <class T>
inline void UnboxValue(VM& arVM, const Value& arValue, T& arOut)
{
    UnboxValue<T>(arValue, arOut);
}

__forceinline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_geom::Vector3D*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    Scaleform_GFx_AS3_Impl_CoerceInternal(&arVM, &Scaleform_GFx_AS3_fl_geom_Vector3DTI, &temp, &arValue);
    arOut = static_cast<Instances::fl_geom::Vector3D*>(temp.value.pObject);
    if ((temp.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(temp.Flags) >> 9) & 1;
        if (bWeak)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(&temp);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(&temp);
    }
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : pVM(&vm), pResult(&result), m_leading(), a0(da._0)
    {
        if (argc != 0)
            UnboxValue(vm, argv[0], a0);
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    Leading m_leading;                      // +0x10
    T1 a0;                                  // +0x18
};

template class UnboxArgV1<SPtr<Instances::fl_geom::Point>, Instances::fl_geom::Vector3D*>;
}
}
}

// src: PC_PDB_2019 0x142243930
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Display_All_20

// @f4 0x1422439c0
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Display_All_21 {
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			class VM;
			namespace Instances { namespace fl_geom { class Rectangle; } }

			class CheckResult
			{
			public:
				CheckResult(bool r) : Result(r) {}
				bool Result;
			};

			class Value
			{
			public:
				CheckResult Convert2UInt32(unsigned long& result) const;
				uint8_t raw[0x20];
			};

			template <class T>
			class SPtr
			{
			public:
				SPtr() : pObject(0) {}
				T* pObject;
			};

			template <class T1>
			struct DefArgs1
			{
				T1 _1;
			};

			template <class R, class A1>
			class UnboxArgV1
			{
			public:
				UnboxArgV1(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs1<A1>& da);

				VM& Vm;         // 00
				Value& Result;  // 08
				R r;            // 10
				A1 _1;          // 18
			};

			// src: PC_PDB_2019 0x1422439c0
			template <>
			UnboxArgV1<SPtr<Instances::fl_geom::Rectangle>, unsigned long>::UnboxArgV1(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs1<unsigned long>& da)
				: Vm(vm), Result(result), r(), _1(da._1)
			{
				if (argc > 0)
					argv[0].Convert2UInt32(_1);
			}
		}
	}
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Display_All_21

// @f4 0x142243aa0
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Display_All_23 {

namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

extern "C" char Scaleform_GFx_AS3_fl_geom_RectangleTI;
extern "C" void Scaleform_GFx_AS3_Impl_CoerceInternal(void* apVM, const void* apTypeInfo, void* apResult, const void* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);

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
        unsigned int uiValue;
        int iValue;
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

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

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
class Rectangle
{
};
}
}

template <class T>
inline void UnboxValue(VM& arVM, const Value& arValue, T& arOut)
{
    UnboxValue<T>(arValue, arOut);
}

__forceinline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_geom::Rectangle*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    Scaleform_GFx_AS3_Impl_CoerceInternal(&arVM, &Scaleform_GFx_AS3_fl_geom_RectangleTI, &temp, &arValue);
    arOut = static_cast<Instances::fl_geom::Rectangle*>(temp.value.pObject);
    if ((temp.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(temp.Flags) >> 9) & 1;
        if (bWeak)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(&temp);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(&temp);
    }
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : pVM(&vm), pResult(&result), m_leading(), a0(da._0)
    {
        if (argc != 0)
            UnboxValue(vm, argv[0], a0);
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    Leading m_leading;                      // +0x10
    T1 a0;                                  // +0x18
};

template class UnboxArgV1<SPtr<Instances::fl_geom::Rectangle>, Instances::fl_geom::Rectangle*>;
}
}
}

// src: PC_PDB_2019 0x142243aa0
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Display_All_23

// @f4 0x142243b30
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Display_All_24 {

namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

extern "C" char Scaleform_GFx_AS3_fl_geom_PointTI;
extern "C" void Scaleform_GFx_AS3_Impl_CoerceInternal(void* apVM, const void* apTypeInfo, void* apResult, const void* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);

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
        unsigned int uiValue;
        int iValue;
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

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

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
class Point
{
};
class Vector3D
{
};
}
}

template <class T>
inline void UnboxValue(VM& arVM, const Value& arValue, T& arOut)
{
    UnboxValue<T>(arValue, arOut);
}

__forceinline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_geom::Point*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    Scaleform_GFx_AS3_Impl_CoerceInternal(&arVM, &Scaleform_GFx_AS3_fl_geom_PointTI, &temp, &arValue);
    arOut = static_cast<Instances::fl_geom::Point*>(temp.value.pObject);
    if ((temp.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(temp.Flags) >> 9) & 1;
        if (bWeak)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(&temp);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(&temp);
    }
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : pVM(&vm), pResult(&result), m_leading(), a0(da._0)
    {
        if (argc != 0)
            UnboxValue(vm, argv[0], a0);
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    Leading m_leading;                      // +0x10
    T1 a0;                                  // +0x18
};

template class UnboxArgV1<SPtr<Instances::fl_geom::Vector3D>, Instances::fl_geom::Point*>;
}
}
}

// src: PC_PDB_2019 0x142243b30
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Display_All_24

// @f4 0x142243bc0
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Display_All_25 {

namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

extern "C" char Scaleform_GFx_AS3_fl_geom_RectangleTI;
extern "C" void Scaleform_GFx_AS3_Impl_CoerceInternal(void* apVM, const void* apTypeInfo, void* apResult, const void* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);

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
        unsigned int uiValue;
        int iValue;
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

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}

    T* pObject;                             // +0x00
};

namespace Instances
{
namespace fl_vec
{
class Vector_uint
{
};
}

namespace fl_geom
{
class Rectangle
{
};
}
}

template <class T>
inline void UnboxValue(VM& arVM, const Value& arValue, T& arOut)
{
    UnboxValue<T>(arValue, arOut);
}

__forceinline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_geom::Rectangle*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    Scaleform_GFx_AS3_Impl_CoerceInternal(&arVM, &Scaleform_GFx_AS3_fl_geom_RectangleTI, &temp, &arValue);
    arOut = static_cast<Instances::fl_geom::Rectangle*>(temp.value.pObject);
    if ((temp.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(temp.Flags) >> 9) & 1;
        if (bWeak)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(&temp);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(&temp);
    }
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : pVM(&vm), pResult(&result), m_leading(), a0(da._0)
    {
        if (argc != 0)
            UnboxValue(vm, argv[0], a0);
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    Leading m_leading;                      // +0x10
    T1 a0;                                  // +0x18
};

template class UnboxArgV1<SPtr<Instances::fl_vec::Vector_uint>, Instances::fl_geom::Rectangle*>;
}
}
}

// src: PC_PDB_2019 0x142243bc0
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Display_All_25

// @f4 0x142243c50
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Display_All_26 {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM { public: char pad00[0xa8]; bool HandleException; };
struct TypeInfo { char pad[1]; };
extern TypeInfo Scaleform_GFx_AS3_fl_display_BitmapDataTI;

class Value
{
public:
    Value() throw() : Flags(0), Bonus(0) {}
    ~Value() throw()
    {
        if (IsRefCounted())
            Release();
    }
    enum KindType { kNamespace = 9 };
    KindType GetKind() const { return KindType(Flags & 0x1F); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal();
    }
    void Scaleform_GFx_AS3_Value_ReleaseInternal() throw();

    unsigned long Flags;
    void* Bonus;
    void* object;
    void* extra;
private:
    void ReleaseWeakRef() throw();
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value) throw();
}

namespace Instances { namespace fl_display { class BitmapData; } }

template <class T> struct DefArgs1 { T _0; };

template <class T0, class T1> class UnboxArgV1;

template <>
class UnboxArgV1<Value, Instances::fl_display::BitmapData*>
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<Instances::fl_display::BitmapData*>& da);
    VM& vm;
    Value& result;
    Instances::fl_display::BitmapData* a0;
};

// src: PC_PDB_2019 0x142243c50
UnboxArgV1<Value, Instances::fl_display::BitmapData*>::UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<Instances::fl_display::BitmapData*>& da)
    : vm(vm), result(result), a0(da._0)
{
    if (argc > 0)
    {
        Value r;
        Impl::CoerceInternal(vm, Scaleform_GFx_AS3_fl_display_BitmapDataTI, r, argv[0]);
        a0 = (Instances::fl_display::BitmapData*)r.object;
    }
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Display_All_26

// @f4 0x142243ce0
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Display_All_27 {
extern const unsigned char Scaleform_GFx_AS3_fl_display_DisplayObjectTI[];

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

// src: PDB 1.10.155 - Scaleform::GFx::AS3::DefArgs1<DisplayObject*>
struct DefArgs1_DisplayObjectPtr
{
    void* _0;  // 0x0
};

// src: PDB 1.10.155 - Scaleform::GFx::AS3::UnboxArgV1<bool, DisplayObject*>
struct UnboxArgV1_bool_DisplayObjectPtr
{
    void* Vm;     // 0x0
    AS3Value* Result;  // 0x8
    bool r;       // 0x10
    void* a0;     // 0x18
};

extern "C" void* Scaleform_GFx_AS3_Impl_CoerceInternal(void* vm, const unsigned char* typeInfo, AS3Value* result, const AS3Value* from);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(AS3Value* value);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(AS3Value* value);

// Scaleform::GFx::AS3::UnboxArgV1<bool,Scaleform::GFx::AS3::Instances::fl_display::DisplayObject*>::UnboxArgV1  // src: PDB 1.10.155
UnboxArgV1_bool_DisplayObjectPtr* Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Display_All_6(UnboxArgV1_bool_DisplayObjectPtr* this_ptr,
                                                 void* vm,
                                                 AS3Value* result,
                                                 unsigned int argc,
                                                 const AS3Value* argv,
                                                 const DefArgs1_DisplayObjectPtr* da)
{
    this_ptr->Vm = vm;
    this_ptr->Result = result;
    this_ptr->r = false;
    this_ptr->a0 = da->_0;
    if (argc != 0)
    {
        AS3Value to;
        to.Flags = 0;
        to.pWeakProxy = nullptr;
        Scaleform_GFx_AS3_Impl_CoerceInternal(vm, Scaleform_GFx_AS3_fl_display_DisplayObjectTI, &to, argv);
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
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Display_All_27

// @f4 0x142243d70
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Display_All_28 {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM { public: char pad00[0xa8]; bool HandleException; };
struct TypeInfo { char pad[1]; };
extern TypeInfo Scaleform_GFx_AS3_fl_geom_PointTI;

class Value
{
public:
    Value() throw() : Flags(0), Bonus(0) {}
    ~Value() throw()
    {
        if (IsRefCounted())
            Release();
    }
    enum KindType { kNamespace = 9 };
    KindType GetKind() const { return KindType(Flags & 0x1F); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal();
    }
    void Scaleform_GFx_AS3_Value_ReleaseInternal() throw();

    unsigned long Flags;
    void* Bonus;
    void* object;
    void* extra;
private:
    void ReleaseWeakRef() throw();
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value) throw();
}

namespace Instances { namespace fl_geom { class Point; } }

template <class T> struct DefArgs1 { T _0; };

template <class T0, class T1> class UnboxArgV1;

template <>
class UnboxArgV1<bool, Instances::fl_geom::Point*>
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<Instances::fl_geom::Point*>& da);
    VM& vm;
    Value& result;
    bool flag;
    Instances::fl_geom::Point* a0;
};

// src: PC_PDB_2019 0x142243d70
UnboxArgV1<bool, Instances::fl_geom::Point*>::UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<Instances::fl_geom::Point*>& da)
    : vm(vm), result(result), flag(false), a0(da._0)
{
    if (argc > 0)
    {
        Value r;
        Impl::CoerceInternal(vm, Scaleform_GFx_AS3_fl_geom_PointTI, r, argv[0]);
        a0 = (Instances::fl_geom::Point*)r.object;
    }
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Display_All_28

// @f4 0x142243e00
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_Scaleform_GFx_AS3_Value_long_long_ctor {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    unsigned char m18; // +0x18
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
};

struct Object3
{
    int m0; // +0x0
};

struct Object4
{
    int m0; // +0x0
};

struct Object5
{
    uint8_t pad0[0xa8];
    unsigned char ma8; // +0xa8
};

struct Object6
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct StackObj58
{
};

void Scaleform_GFx_AS3_Value_Convert2Int32(void*, void*, void*);

Object* Scaleform_GFx_AS3_UnboxArgV2_Scaleform_GFx_AS3_Value_long_long_ctor(Object* apArg1, Object5* apArg2, void* apArg3, int apArg4, Object6* apArg5, Object2* apArg6)
{
    StackObj58 tmp;
    apArg1->m8 = apArg3;
    apArg1->m0 = apArg2;
    Object3* sub = (Object3*)&apArg1->m10;
    sub->m0 = apArg6->m0;
    if (apArg4 != 0)
    {
        Scaleform_GFx_AS3_Value_Convert2Int32(apArg5, &tmp, sub);
    }
    Object4* sub2 = (Object4*)&apArg1->m18;
    sub2->m0 = apArg6->m4;
    if (apArg2->ma8 == 0 && (unsigned int)apArg4 > 1)
    {
        Scaleform_GFx_AS3_Value_Convert2Int32(&apArg5->m20, &tmp, sub2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_Scaleform_GFx_AS3_Value_long_long_ctor

// @f4 0x142243f20
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_Scaleform_GFx_AS3_Value_long_bool_ctor {
extern "C" void* Scaleform_GFx_AS3_Value_Convert2Int32(const void* apValue, void* apCheckResult, long* apiValue);
extern "C" bool Scaleform_GFx_AS3_Value_Convert2Boolean(const void* apValue);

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
        unsigned int uiValue;
        int iValue;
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
    U _1;                                   // +0x04
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<long>(const Value& arValue, long& arOut)
{
    CheckResult check;
    Scaleform_GFx_AS3_Value_Convert2Int32(&arValue, &check, &arOut);
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : pVM(&vm), pResult(&result), a0(da._0)
    {
        if (argc != 0)
            UnboxValue<T1>(argv[0], a0);
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    T1 a0;                                  // +0x10
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da)
        : UnboxArgV1<Leading, T1>(vm, result, argc, argv, da), a1(da._1)
    {
        if (!vm.HandleException && argc > 1)
            a1 = Scaleform_GFx_AS3_Value_Convert2Boolean(&argv[1]);
    }

    T2 a1;                                  // +0x18
};

template class UnboxArgV2<const Value, long, bool>;
}
}
}

// src: PC_PDB_2019 0x142243f20
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_Scaleform_GFx_AS3_Value_long_bool_ctor

// @f4 0x142243fa0
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Display_All_2 {
struct Object
{
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct Extra
{
    uint32_t value00;
    uint32_t unk04;
    uint64_t value08;
};

struct Slot
{
    uint8_t unk00[0x20];
};

struct Context
{
    uint8_t unk00[0x20];
    Slot slot;
};

struct Result
{
    Object* object;
    void* provider;
    uint32_t value10;
    uint64_t value18;
};

void Scaleform_GFx_AS3_Value_Convert2UInt32(Context* context, uint32_t* scratch, uint32_t* value);
uint8_t* Scaleform_GFx_AS3_Value_Convert2Number(Slot* slot, uint32_t* scratch, uint64_t* value);

Result* Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Display_All(Result* result, Object* object, void* provider, uint32_t count, Context* context, Extra* extra)
{
    uint32_t scratch;

    result->provider = provider;
    result->object = object;
    result->value10 = extra->value00;

    if (count != 0)
        Scaleform_GFx_AS3_Value_Convert2UInt32(context, &scratch, &result->value10);

    result->value18 = extra->value08;

    if (object->flagA8 == 0 && count > 1)
        Scaleform_GFx_AS3_Value_Convert2Number(&context->slot, &scratch, &result->value18);

    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Display_All_2

// @f4 0x142244030
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_Scaleform_GFx_AS3_Value_double_double_ctor {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    unsigned char m18; // +0x18
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object3
{
    void* m0; // +0x0
};

struct Object4
{
    void* m0; // +0x0
};

struct Object5
{
    uint8_t pad0[0xa8];
    unsigned char ma8; // +0xa8
};

struct Object6
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct StackObj58
{
};

void Scaleform_GFx_AS3_Value_Convert2Number(void*, void*, void*);

Object* Scaleform_GFx_AS3_UnboxArgV2_Scaleform_GFx_AS3_Value_double_double_ctor(Object* apArg1, Object5* apArg2, void* apArg3, int apArg4, Object6* apArg5, Object2* apArg6)
{
    StackObj58 tmp;
    apArg1->m8 = apArg3;
    apArg1->m0 = apArg2;
    Object3* sub = (Object3*)&apArg1->m10;
    sub->m0 = apArg6->m0;
    if (apArg4 != 0)
    {
        Scaleform_GFx_AS3_Value_Convert2Number(apArg5, &tmp, sub);
    }
    Object4* sub2 = (Object4*)&apArg1->m18;
    sub2->m0 = apArg6->m8;
    if (apArg2->ma8 == 0 && (unsigned int)apArg4 > 1)
    {
        Scaleform_GFx_AS3_Value_Convert2Number(&apArg5->m20, &tmp, sub2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_Scaleform_GFx_AS3_Value_double_double_ctor

// @f4 0x142244420
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Display_All_6 {
namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

extern "C" char Scaleform_GFx_AS3_fl_display_DisplayObjectTI;
extern "C" void* Scaleform_GFx_AS3_Value_Convert2Int32(const void* apValue, void* apCheckResult, long* apiValue);
extern "C" void Scaleform_GFx_AS3_Impl_CoerceInternal(void* apVM, const void* apTypeInfo, void* apResult, const void* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);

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
        long lValue;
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
    U _1;                                   // +0x04
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<long>(const Value& arValue, long& arOut)
{
    CheckResult check;
    Scaleform_GFx_AS3_Value_Convert2Int32(&arValue, &check, &arOut);
}

namespace Instances
{
namespace fl_display
{
class DisplayObject
{
};
}
}

template <class T>
inline void UnboxValue(VM& arVM, const Value& arValue, T& arOut)
{
    UnboxValue<T>(arValue, arOut);
}

inline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_display::DisplayObject*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    Scaleform_GFx_AS3_Impl_CoerceInternal(&arVM, &Scaleform_GFx_AS3_fl_display_DisplayObjectTI, &temp, &arValue);
    arOut = static_cast<Instances::fl_display::DisplayObject*>(temp.value.pObject);
    if ((temp.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(temp.Flags) >> 9) & 1;
        if (bWeak)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(&temp);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(&temp);
    }
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1() {}
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : pVM(&vm), pResult(&result), a0(da._0)
    {
        if (argc != 0)
            UnboxValue(vm, argv[0], a0);
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    T1 a0;                                  // +0x10
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da)
    {
        this->pVM = &vm;
        this->pResult = &result;
        this->a0 = da._0;
        if (argc != 0)
            UnboxValue(vm, argv[0], this->a0);
        a1 = da._1;
        if (!vm.HandleException && argc > 1)
            UnboxValue(vm, argv[1], a1);
    }

    T2 a1;                                  // +0x18
};

template class UnboxArgV2<const Value, Instances::fl_display::DisplayObject*, long>;
}
}
}

// src: PC_PDB_2019 0x142244420
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Display_All_6

// @f4 0x142244610
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Display_All_8 {
struct AS3Value;
struct ASStringNode;
struct ASString;

extern "C" {
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(AS3Value* v);
void Scaleform_GFx_AS3_Value_ReleaseInternal(AS3Value* v);
void Scaleform_GFx_AS3_Impl_CoerceInternal(void* vm, const void* typeInfo, AS3Value* outVal, const AS3Value* srcVal);
void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* node);
struct CheckResult { bool ok; };
CheckResult* Scaleform_GFx_AS3_Value_Convert2String_Scaleform_GFx_ASString(const AS3Value* self, CheckResult* out, ASString& res);
extern uint8_t Scaleform_GFx_AS3_fl_display_InteractiveObjectTI;
}

struct ASStringManager {
    uint8_t unk00[0x68];
    uint8_t nullNode[0x28];
};

struct ASStringNode {
    uint8_t unk00[0x08];
    ASStringManager* pManager;
    uint8_t unk10[0x08];
    uint32_t RefCount;

    void AddRef() { ++RefCount; }
    void Release() {
        if (--RefCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(this);
        }
    }
};

struct ASString {
    ASStringNode* pNode;

    ASString(ASStringNode* n) : pNode(n) {}
    ASString(const ASString& other) : pNode(other.pNode) {
        pNode->AddRef();
    }
    void AssignNode(ASStringNode* n) {
        n->AddRef();
        pNode->Release();
        pNode = n;
    }
};

struct AS3Value {
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    AS3Value() : Flags(0), Bonus(0) {}
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    bool IsNull() const {
        uint32_t k = Flags & 0x1f;
        return ((k >= 12 && k <= 15) || k == 10) && ValLo == 0;
    }
    ~AS3Value();
};

AS3Value::~AS3Value() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
        } else {
            Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }
}

struct VM_142244610 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct DefPair {
    void* d1;
    ASString d2;
};

struct UnboxArgV2 {
    VM_142244610* vm;
    AS3Value* result;
    void* v1;
    ASString v2;

    UnboxArgV2() : v2(static_cast<ASStringNode*>(0)) {}
};

// src: PC_PDB_2019 0x142244610
UnboxArgV2* Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Display_All_6(UnboxArgV2* self, VM_142244610& vm_, AS3Value& r_, uint32_t argc, const AS3Value* argv, const DefPair& def) {
    self->vm = &vm_;
    self->result = &r_;
    self->v1 = def.d1;
    if (argc > 0) {
        AS3Value conv;
        Scaleform_GFx_AS3_Impl_CoerceInternal(&vm_, &Scaleform_GFx_AS3_fl_display_InteractiveObjectTI, &conv, &argv[0]);
        self->v1 = reinterpret_cast<void*>(conv.ValLo);
    }
    self->v2.pNode = def.d2.pNode;
    self->v2.pNode->AddRef();
    if (!vm_.ExceptionThrown && argc > 1) {
        if (argv[1].IsNull()) {
            ASStringNode* nn = reinterpret_cast<ASStringNode*>(self->v2.pNode->pManager->nullNode);
            self->v2.AssignNode(nn);
        } else {
            CheckResult cr;
            Scaleform_GFx_AS3_Value_Convert2String_Scaleform_GFx_ASString(&argv[1], &cr, self->v2);
        }
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Display_All_8

// @f4 0x142244730
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Display_All_9 {
// Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Display_All_7: 284 bytes.
// Real name (PC_PDB_2019):
//   Scaleform::GFx::AS3::UnboxArgV2<Value const, Instances::fl::Object*,
//                                   Instances::fl_geom::Matrix*>::UnboxArgV2
// Defined under its FUN_ name (accepted, flagged Q9).
// src: PC_PDB_2019 0x142244730

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value;
class VM;

// ---------------------------------------------------------------- Value (32B)
class Value
{
public:
    unsigned long Flags;        // +0x00
    unsigned char pad04[4];     // +0x04
    unsigned long long Bonus;   // +0x08
    struct VU { unsigned long long v[2]; } value;   // +0x10

    Value() : Flags(0), Bonus(0) {}

    ~Value()
    {
        if (GetKind() > 9)
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseObj();
        }
    }

    int  GetKind()   const { return (int)(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    void* GetObj()   const { return (void*)value.v[0]; }

private:
    void ReleaseWeakRef();
    void ReleaseObj();
};

// ------------------------------------------------------------ traits / types
class Traits
{
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V10();
    virtual bool Coerce(Value const& from, Value& to);   // vtable +0x58
};

// --------------------------------------------------------------- VM (720 B)
class VM
{
public:
    unsigned char pad000[0xa8];     // 0x000
    bool HandleException;           // 0x0a8
    unsigned char pad0a9[0x1d8 - 0xa9];
    Traits* TraitsObject;           // 0x1d8
};

// ------------------------------------------------------------------ DefArgs2
struct DefArgs2
{
    void* _0;   // +0x00  Object*
    void* _1;   // +0x08  Matrix*
};

// -------------------------------------------------------------------- target
struct Unbox
{
    VM*    pVm;      // +0x00
    Value* pResult;  // +0x08
    void*  a0;       // +0x10
    void*  a1;       // +0x18
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

using namespace Scaleform::GFx::AS3;

extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* self);
extern "C" void Scaleform_GFx_AS3_Impl_CoerceInternal(VM& vm, void const* ti, Value& to, Value const& from);
extern "C" unsigned char Scaleform_GFx_AS3_fl_geom_MatrixTI[];

inline void Value::ReleaseObj() { Scaleform_GFx_AS3_Value_ReleaseInternal(this); }

extern "C" Unbox* Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Display_All_7(Unbox* self, VM& vm, Value& result,
                                unsigned argc, Value const* argv,
                                DefArgs2 const& da)
{
    self->pVm     = &vm;
    self->pResult = &result;
    self->a0      = da._0;
    if (argc)
    {
        Value v;
        if (vm.TraitsObject->Coerce(*argv, v))
            self->a0 = v.GetObj();
    }

    self->a1 = da._1;

    if (!vm.HandleException && argc > 1)
    {
        Value v;
        Scaleform_GFx_AS3_Impl_CoerceInternal(vm, Scaleform_GFx_AS3_fl_geom_MatrixTI, v, argv[1]);
        self->a1 = v.GetObj();
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Display_All_9

// @f4 0x142244850
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Display_All_10 {
namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

extern "C" char Scaleform_GFx_AS3_fl_geom_RectangleTI;
extern "C" void* Scaleform_GFx_AS3_Value_Convert2UInt32(const void* apValue, void* apCheckResult, unsigned long* apuiValue);
extern "C" void Scaleform_GFx_AS3_Impl_CoerceInternal(void* apVM, const void* apTypeInfo, void* apResult, const void* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);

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
        unsigned long ulValue;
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
    U _1;                                   // +0x04
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<unsigned long>(const Value& arValue, unsigned long& arOut)
{
    CheckResult check;
    Scaleform_GFx_AS3_Value_Convert2UInt32(&arValue, &check, &arOut);
}

namespace Instances
{
namespace fl_geom
{
class Rectangle
{
};
}
}

template <class T>
inline void UnboxValue(VM& arVM, const Value& arValue, T& arOut)
{
    UnboxValue<T>(arValue, arOut);
}

inline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_geom::Rectangle*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    Scaleform_GFx_AS3_Impl_CoerceInternal(&arVM, &Scaleform_GFx_AS3_fl_geom_RectangleTI, &temp, &arValue);
    arOut = static_cast<Instances::fl_geom::Rectangle*>(temp.value.pObject);
    if ((temp.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(temp.Flags) >> 9) & 1;
        if (bWeak)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(&temp);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(&temp);
    }
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1() {}
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : pVM(&vm), pResult(&result), a0(da._0)
    {
        if (argc != 0)
            UnboxValue(vm, argv[0], a0);
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    T1 a0;                                  // +0x10
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da)
    {
        this->pVM = &vm;
        this->pResult = &result;
        this->a0 = da._0;
        if (argc != 0)
            UnboxValue(vm, argv[0], this->a0);
        a1 = da._1;
        if (!vm.HandleException && argc > 1)
            UnboxValue(vm, argv[1], a1);
    }

    T2 a1;                                  // +0x18
};

template class UnboxArgV2<const Value, Instances::fl_geom::Rectangle*, unsigned long>;
}
}
}

// src: PC_PDB_2019 0x142244850
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Display_All_10

// @f4 0x142244ec0
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Display_All_16 {
namespace Scaleform { namespace GFx { namespace AS3 {

class Value;

// src: Scaleform SDK (Value::ReleaseInternal)
void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* value) throw();

// src: Scaleform SDK (AS3::Value: kind in the low 5 bits of the flags, weak-reference bit 9, then the payload)
class Value
{
public:
    Value() : flags(0), pWeakProxy(0) {}
    ~Value() throw()
    {
        if ((int)kind > 9) {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }

    bool IsWeakRef() const { return weakRef != 0; }
    void* GetObject() const { return pObject; }
    bool Convert2Boolean() const;

private:
    void ReleaseWeakRef() throw();

    union
    {
        unsigned int flags;     // 00
        struct
        {
            unsigned int kind : 5;
            unsigned int unknown : 4;
            unsigned int weakRef : 1;
        };
    };
    void* pWeakProxy;       // 08
    void* pObject;          // 10
    void* pExtra;           // 18
};

struct TypeInfo;
class VM;

namespace Impl {
// src: Scaleform SDK (Impl::CoerceInternal)
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value) throw();
}

namespace Instances { namespace fl_geom { class Rectangle; } }

// src: Scaleform SDK (fl_geom::RectangleTI)
extern const TypeInfo Scaleform_GFx_AS3_fl_geom_RectangleTI;

// src: PC_PDB_2019 (Scaleform::GFx::AS3::VM, reduced to the member used here)
class VM
{
public:
    bool IsException() const { return HandleException; }

    char unk000[0xa8];
    bool HandleException;   // a8
};

// src: Scaleform SDK (DefArgs1<T1> / DefArgs2<T1, T2>: default argument values)
template <class T1>
struct DefArgs1
{
    T1 _1;   // 00
};

template <class T1, class T2>
struct DefArgs2 : public DefArgs1<T1>
{
    T2 _2;   // 08
};

// src: Scaleform SDK (UnboxArgV1<R, T1>: reads the first native argument, keeping the default when it is missing)
template <class R, class T1>
struct UnboxArgV1
{
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da) :
        vm(vm),
        Result(result),
        _1(da._1)
    {
        if (argc > 0)
            _1 = argv[0].Convert2Boolean();
    }

    VM& vm;           // 00
    Value& Result;    // 08
    T1 _1;            // 10
};

// src: Scaleform SDK (UnboxArgV2<R, T1, T2>: also reads the second argument)
template <class R, class T1, class T2>
struct UnboxArgV2 : public UnboxArgV1<R, T1>
{
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);

    T2 _2;            // 18
};

// src: PC_PDB_2019 0x142244ec0
template <>
UnboxArgV2<const Value, bool, Instances::fl_geom::Rectangle*>::UnboxArgV2(
    VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<bool, Instances::fl_geom::Rectangle*>& da) :
    UnboxArgV1<const Value, bool>(vm, result, argc, argv, da),
    _2(da._2)
{
    if (!vm.IsException() && argc > 1) {
        Value v;
        Impl::CoerceInternal(vm, Scaleform_GFx_AS3_fl_geom_RectangleTI, v, argv[1]);
        _2 = static_cast<Instances::fl_geom::Rectangle*>(v.GetObject());
    }
}

}}}   // Scaleform::GFx::AS3
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Display_All_16

// @f4 0x142244fa0
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Display_All_17 {
namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

extern "C" char Scaleform_GFx_AS3_fl_display_BitmapDataTI;
extern "C" char Scaleform_GFx_AS3_fl_geom_RectangleTI;
extern "C" void* Scaleform_GFx_AS3_Value_Convert2UInt32(const void* apValue, void* apCheckResult, unsigned long* apuiValue);
extern "C" void Scaleform_GFx_AS3_Impl_CoerceInternal(void* apVM, const void* apTypeInfo, void* apResult, const void* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);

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
        unsigned long ulValue;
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
    U _1;                                   // +0x04
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<unsigned long>(const Value& arValue, unsigned long& arOut)
{
    CheckResult check;
    Scaleform_GFx_AS3_Value_Convert2UInt32(&arValue, &check, &arOut);
}

namespace Instances
{
namespace fl_display
{
class BitmapData
{
};
}

namespace fl_geom
{
class Rectangle
{
};
}
}

template <class T>
inline void UnboxValue(VM& arVM, const Value& arValue, T& arOut)
{
    UnboxValue<T>(arValue, arOut);
}

__forceinline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_display::BitmapData*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    Scaleform_GFx_AS3_Impl_CoerceInternal(&arVM, &Scaleform_GFx_AS3_fl_display_BitmapDataTI, &temp, &arValue);
    arOut = static_cast<Instances::fl_display::BitmapData*>(temp.value.pObject);
    if ((temp.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(temp.Flags) >> 9) & 1;
        if (bWeak)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(&temp);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(&temp);
    }
}

__forceinline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_geom::Rectangle*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    Scaleform_GFx_AS3_Impl_CoerceInternal(&arVM, &Scaleform_GFx_AS3_fl_geom_RectangleTI, &temp, &arValue);
    arOut = static_cast<Instances::fl_geom::Rectangle*>(temp.value.pObject);
    if ((temp.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(temp.Flags) >> 9) & 1;
        if (bWeak)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(&temp);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(&temp);
    }
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1() {}
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : pVM(&vm), pResult(&result), m_leading(0), a0(da._0)
    {
        if (argc != 0)
            UnboxValue(vm, argv[0], a0);
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    Leading m_leading;                      // +0x10
    T1 a0;                                  // +0x18
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da)
    {
        this->pVM = &vm;
        this->pResult = &result;
        this->m_leading = 0;
        this->a0 = da._0;
        if (argc != 0)
            UnboxValue(vm, argv[0], this->a0);
        a1 = da._1;
        if (!vm.HandleException && argc > 1)
            UnboxValue(vm, argv[1], a1);
    }

    T2 a1;                                  // +0x20
};

template class UnboxArgV2<long, Instances::fl_display::BitmapData*, Instances::fl_geom::Rectangle*>;
}
}
}

// src: PC_PDB_2019 0x142244fa0
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Display_All_17

// @f4 0x1422450c0
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_unsigned_long_long_long_ctor {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    uint8_t pad14[0x4];
    unsigned char m18; // +0x18
    uint8_t pad19[0x7];
    unsigned char m20; // +0x20
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
};

struct Object3
{
    int m0; // +0x0
};

struct Object4
{
    int m0; // +0x0
};

struct Object5
{
    uint8_t pad0[0xa8];
    unsigned char ma8; // +0xa8
};

struct Object6
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct StackObj58
{
};

void Scaleform_GFx_AS3_Value_Convert2Int32(void*, void*, void*);

Object* Scaleform_GFx_AS3_UnboxArgV2_unsigned_long_long_long_ctor(Object* vm, Object5* a_result, void* argc, int argv, Object6* da, Object2* apArg6)
{
    StackObj58 tmp;
    vm->m8 = argc;
    vm->m0 = a_result;
    vm->m10 = 0;
    Object3* sub = (Object3*)&vm->m18;
    sub->m0 = apArg6->m0;
    if (argv != 0)
    {
        Scaleform_GFx_AS3_Value_Convert2Int32(da, &tmp, sub);
    }
    Object4* sub2 = (Object4*)&vm->m20;
    sub2->m0 = apArg6->m4;
    if (a_result->ma8 == 0 && (unsigned int)argv > 1)
    {
        Scaleform_GFx_AS3_Value_Convert2Int32(&da->m20, &tmp, sub2);
    }
    return vm;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_unsigned_long_long_long_ctor

// @f4 0x142245150
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Display_All_18 {

namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }
namespace Scaleform { namespace GFx { class ASString; } }

extern "C" char Scaleform_GFx_AS3_fl_display_DisplayObjectTI;
extern "C" void* Scaleform_GFx_AS3_Value_Convert2Int32(const void* apValue, void* apCheckResult, long* apiValue);
extern "C" void Scaleform_GFx_AS3_Impl_CoerceInternal(void* apVM, const void* apTypeInfo, void* apResult, const void* apValue);
extern "C" void Scaleform_GFx_AS3_Value_Convert2String_Scaleform_GFx_ASString(const void* apValue, void* apCheckResult, Scaleform::GFx::ASString* apString);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);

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
        int iValue;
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
class SPtr
{
public:
    SPtr() : pObject(0) {}

    T* pObject;                             // +0x00
};

namespace Instances
{
namespace fl_display
{
class DisplayObject
{
};
}
}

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

template <class T>
inline void UnboxValue(VM& arVM, const Value& arValue, T& arOut);

template <>
__forceinline void UnboxValue<Instances::fl_display::DisplayObject*>(VM& arVM, const Value& arValue,
                                                                   Instances::fl_display::DisplayObject*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    Scaleform_GFx_AS3_Impl_CoerceInternal(&arVM, &Scaleform_GFx_AS3_fl_display_DisplayObjectTI, &temp, &arValue);
    arOut = static_cast<Instances::fl_display::DisplayObject*>(temp.value.pObject);
    if ((temp.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(temp.Flags) >> 9) & 1;
        if (bWeak)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(&temp);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(&temp);
    }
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
        : pVM(&vm), pResult(&result), m_leading()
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

    __forceinline UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : UnboxArgHeader<Leading>(vm, result), a0(da._0)
    {
        if (argc != 0)
            UnboxValue(vm, argv[0], a0);
    }

    A0 a0;                                  // +0x18
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da)
        : UnboxArgV1<Leading, T1>(vm, result, argc, argv, da), a1(da._1)
    {
        if (!vm.HandleException && argc > 1)
            UnboxValue(argv[1], a1);
    }

    T2 a1;                                  // +0x20
};

template class UnboxArgV2<SPtr<Instances::fl_display::DisplayObject>, Instances::fl_display::DisplayObject*,
                          long>;
}
}
}

// src: PC_PDB_2019 0x142245150
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Display_All_18

// @f4 0x142245220
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Display_All_19 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    unsigned char m18; // +0x18
    uint8_t pad19[0x7];
    unsigned char m20; // +0x20
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
};

struct Object3
{
    int m0; // +0x0
};

struct Object4
{
    int m0; // +0x0
};

struct Object5
{
    uint8_t pad0[0xa8];
    unsigned char ma8; // +0xa8
};

struct Object6
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct StackObj58
{
};

void* Scaleform_GFx_AS3_Value_Convert2UInt32(void*, void*, void*);

Object* Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Display_All_12(Object* apArg1, Object5* apArg2, void* apArg3, int apArg4, Object6* apArg5, Object2* apArg6)
{
    StackObj58 tmp;
    apArg1->m8 = apArg3;
    apArg1->m0 = apArg2;
    apArg1->m10 = 0;
    Object3* sub = (Object3*)&apArg1->m18;
    sub->m0 = apArg6->m0;
    if (apArg4 != 0)
    {
        Scaleform_GFx_AS3_Value_Convert2UInt32(apArg5, &tmp, sub);
    }
    Object4* sub2 = (Object4*)&apArg1->m20;
    sub2->m0 = apArg6->m4;
    if (apArg2->ma8 == 0 && (unsigned int)apArg4 > 1)
    {
        Scaleform_GFx_AS3_Value_Convert2UInt32(&apArg5->m20, &tmp, sub2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Display_All_19

// @f4 0x1422452b0
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Display_All_20 {
namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

extern "C" char Scaleform_GFx_AS3_fl_filters_BitmapFilterTI;
extern "C" char Scaleform_GFx_AS3_fl_geom_RectangleTI;
extern "C" void Scaleform_GFx_AS3_Impl_CoerceInternal(void* apVM, const void* apTypeInfo, void* apResult, const void* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);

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
        unsigned long ulValue;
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

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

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
class Rectangle
{
};
}

namespace fl_filters
{
class BitmapFilter
{
};
}
}

template <class T>
inline void UnboxValue(VM& arVM, const Value& arValue, T& arOut)
{
    UnboxValue<T>(arValue, arOut);
}

__forceinline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_geom::Rectangle*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    Scaleform_GFx_AS3_Impl_CoerceInternal(&arVM, &Scaleform_GFx_AS3_fl_geom_RectangleTI, &temp, &arValue);
    arOut = static_cast<Instances::fl_geom::Rectangle*>(temp.value.pObject);
    if ((temp.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(temp.Flags) >> 9) & 1;
        if (bWeak)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(&temp);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(&temp);
    }
}

__forceinline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_filters::BitmapFilter*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    Scaleform_GFx_AS3_Impl_CoerceInternal(&arVM, &Scaleform_GFx_AS3_fl_filters_BitmapFilterTI, &temp, &arValue);
    arOut = static_cast<Instances::fl_filters::BitmapFilter*>(temp.value.pObject);
    if ((temp.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(temp.Flags) >> 9) & 1;
        if (bWeak)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(&temp);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(&temp);
    }
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1() {}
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
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da)
    {
        this->pVM = &vm;
        this->pResult = &result;
        this->m_leading.pObject = 0;
        this->a0 = da._0;
        if (argc != 0)
            UnboxValue(vm, argv[0], this->a0);
        a1 = da._1;
        if (!vm.HandleException && argc > 1)
            UnboxValue(vm, argv[1], a1);
    }

    T2 a1;                                  // +0x20
};

template class UnboxArgV2<SPtr<Instances::fl_geom::Rectangle>, Instances::fl_geom::Rectangle*,
                          Instances::fl_filters::BitmapFilter*>;
}
}
}

// src: PC_PDB_2019 0x1422452b0
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Display_All_20

// @f4 0x1422453d0
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_bool_double_double_ctor {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    unsigned char m18; // +0x18
    uint8_t pad19[0x7];
    unsigned char m20; // +0x20
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object3
{
    void* m0; // +0x0
};

struct Object4
{
    void* m0; // +0x0
};

struct Object5
{
    uint8_t pad0[0xa8];
    unsigned char ma8; // +0xa8
};

struct Object6
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct StackObj58
{
};

void Scaleform_GFx_AS3_Value_Convert2Number(void*, void*, void*);

Object* Scaleform_GFx_AS3_UnboxArgV2_bool_double_double_ctor(Object* apArg1, Object5* apArg2, void* apArg3, int apArg4, Object6* apArg5, Object2* apArg6)
{
    StackObj58 tmp;
    apArg1->m8 = apArg3;
    apArg1->m0 = apArg2;
    apArg1->m10 = 0;
    Object3* sub = (Object3*)&apArg1->m18;
    sub->m0 = apArg6->m0;
    if (apArg4 != 0)
    {
        Scaleform_GFx_AS3_Value_Convert2Number(apArg5, &tmp, sub);
    }
    Object4* sub2 = (Object4*)&apArg1->m20;
    sub2->m0 = apArg6->m8;
    if (apArg2->ma8 == 0 && (unsigned int)apArg4 > 1)
    {
        Scaleform_GFx_AS3_Value_Convert2Number(&apArg5->m20, &tmp, sub2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_bool_double_double_ctor

// @f4 0x142245460
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Display_All_21 {
namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

extern "C" char Scaleform_GFx_AS3_fl_geom_PointTI;
extern "C" void* Scaleform_GFx_AS3_Value_Convert2UInt32(const void* apValue, void* apCheckResult, unsigned long* apuiValue);
extern "C" void Scaleform_GFx_AS3_Impl_CoerceInternal(void* apVM, const void* apTypeInfo, void* apResult, const void* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);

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
        unsigned long ulValue;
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

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<unsigned long>(const Value& arValue, unsigned long& arOut)
{
    CheckResult check;
    Scaleform_GFx_AS3_Value_Convert2UInt32(&arValue, &check, &arOut);
}

namespace Instances
{
namespace fl_geom
{
class Point
{
};
}
}

template <class T>
inline void UnboxValue(VM& arVM, const Value& arValue, T& arOut)
{
    UnboxValue<T>(arValue, arOut);
}

__forceinline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_geom::Point*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    Scaleform_GFx_AS3_Impl_CoerceInternal(&arVM, &Scaleform_GFx_AS3_fl_geom_PointTI, &temp, &arValue);
    arOut = static_cast<Instances::fl_geom::Point*>(temp.value.pObject);
    if ((temp.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(temp.Flags) >> 9) & 1;
        if (bWeak)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(&temp);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(&temp);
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
    __forceinline UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : UnboxArgHeader<Leading>(vm, result), a0(da._0)
    {
        if (argc != 0)
            UnboxValue(vm, argv[0], a0);
    }

    T1 a0;                                  // +0x18
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da)
        : UnboxArgV1<Leading, T1>(vm, result, argc, argv, da), a1(da._1)
    {
        if (!vm.HandleException && argc > 1)
            UnboxValue(argv[1], a1);
    }

    T2 a1;                                  // +0x20
};

template class UnboxArgV2<bool, Instances::fl_geom::Point*, unsigned long>;
}
}
}

// src: PC_PDB_2019 0x142245460
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Display_All_21

// @f4 0x142245530
namespace ns_Scaleform_GFx_AS3_UnboxArgV3_ctor_AS3_Obj_Display_All {
extern "C" void* Scaleform_GFx_AS3_Value_Convert2UInt32(const void* apValue, void* apCheckResult, unsigned long* apuiValue);
extern "C" void* Scaleform_GFx_AS3_Value_Convert2Int32(const void* apValue, void* apCheckResult, long* apiValue);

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
        unsigned int uiValue;
        unsigned long ulValue;
        int iValue;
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
    U _1;                                   // +0x04
};

template <class T, class U, class V>
struct DefArgs3 : DefArgs2<T, U>
{
    V _2;                                   // +0x08
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<long>(const Value& arValue, long& arOut)
{
    CheckResult check;
    Scaleform_GFx_AS3_Value_Convert2Int32(&arValue, &check, &arOut);
}

template <>
inline void UnboxValue<unsigned long>(const Value& arValue, unsigned long& arOut)
{
    CheckResult check;
    Scaleform_GFx_AS3_Value_Convert2UInt32(&arValue, &check, &arOut);
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da);

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    T1 a0;                                  // +0x10
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);
    T2 a1;                                  // +0x18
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

    T3 a2;                                  // +0x20
};

template class UnboxArgV3<const Value, long, long, unsigned long>;
}
}
}

// src: PC_PDB_2019 0x142245530
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV3_ctor_AS3_Obj_Display_All

// @f4 0x1422455b0
namespace ns_Scaleform_GFx_AS3_UnboxArgV3_ctor_AS3_Obj_Display_All_2 {
extern "C" void* Scaleform_GFx_AS3_Value_Convert2UInt32(const void* apValue, void* apCheckResult, unsigned long* apuiValue);
extern "C" void* Scaleform_GFx_AS3_Value_Convert2Int32(const void* apValue, void* apCheckResult, long* apiValue);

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
        unsigned int uiValue;
        unsigned long ulValue;
        int iValue;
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
    U _1;                                   // +0x04
};

template <class T, class U, class V>
struct DefArgs3 : DefArgs2<T, U>
{
    V _2;                                   // +0x08
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<long>(const Value& arValue, long& arOut)
{
    CheckResult check;
    Scaleform_GFx_AS3_Value_Convert2Int32(&arValue, &check, &arOut);
}

template <>
inline void UnboxValue<unsigned long>(const Value& arValue, unsigned long& arOut)
{
    CheckResult check;
    Scaleform_GFx_AS3_Value_Convert2UInt32(&arValue, &check, &arOut);
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da);

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    T1 a0;                                  // +0x10
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);
    T2 a1;                                  // +0x18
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

    T3 a2;                                  // +0x20
};

template class UnboxArgV3<const Value, long, unsigned long, unsigned long>;
}
}
}

// src: PC_PDB_2019 0x1422455b0
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV3_ctor_AS3_Obj_Display_All_2

// @f4 0x142245630
namespace ns_Scaleform_GFx_AS3_UnboxArgV3_ctor_AS3_Obj_Display_All_3 {
struct Context_142245810;
struct Variant_142245810;

struct Result {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct Context_142245630 {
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
    uint8_t flag;
};

struct Source {
    uint64_t unk00;
    uint64_t unk08;
};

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

struct Variant_142245630 {
    int32_t bits;
    uint64_t value;
    uint64_t extra;

    inline void Release();
};

Result* Scaleform_GFx_AS3_UnboxArgV2_Scaleform_GFx_AS3_Value_long_bool_ctor(Result* self, Context_142245630* context, void* arg3, uint32_t count, Frame* frame, Source* source);
void Scaleform_GFx_AS3_Impl_CoerceInternal(Context_142245810*,const void*,Variant_142245810*,uint64_t*);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Variant_142245810*);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Variant_142245810*);
extern char Scaleform_GFx_AS3_fl_geom_RectangleTI;

inline void Variant_142245630::Release()
{
    int bitsCopy = bits;
    if ((bitsCopy & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)bitsCopy >> 9) & 1)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef((Variant_142245810*)this);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal((Variant_142245810*)this);
    }
}

Result* Scaleform_GFx_AS3_UnboxArgV3_ctor_AS3_Obj_Display_All(Result* self, Context_142245630* context, void* arg3, uint32_t count, Frame* frame, Source* source)
{
    Scaleform_GFx_AS3_UnboxArgV2_Scaleform_GFx_AS3_Value_long_bool_ctor(self, context, arg3, count, frame, source);
    self->unk20 = source->unk08;
    if (context->flag == 0 && count > 2) {
        Variant_142245630 variant;
        variant.bits = 0;
        variant.value = 0;
        Scaleform_GFx_AS3_Impl_CoerceInternal((Context_142245810*)context, &Scaleform_GFx_AS3_fl_geom_RectangleTI, (Variant_142245810*)&variant, &frame->unk40);
        self->unk20 = variant.extra;
        variant.Release();
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV3_ctor_AS3_Obj_Display_All_3

// @f4 0x142245700
namespace ns_Scaleform_GFx_AS3_UnboxArgV3_ctor_AS3_Obj_Display_All_4 {
namespace Scaleform { namespace GFx { namespace AS3 {

// The outcome of a conversion: false when it raised an AS3 exception.
class CheckResult {
public:
    CheckResult(bool r) : Result(r) {}

    bool Result;
};

class Value {
public:
    CheckResult Convert2Number(double& result) const;

    uint8_t unk00[0x20];
};

class VM {
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;   // 0xa8
};

// Default values of the arguments of a thunked call.
template <typename T1, typename T2>
struct DefArgs2 {
    T1 d0;
    T2 d1;
};

template <typename T1, typename T2, typename T3>
struct DefArgs3 : DefArgs2<T1, T2> {
    T3 d2;
};

template <typename R, typename T1, typename T2>
class UnboxArgV2 {
public:
    UnboxArgV2(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs2<T1, T2>& da);

    uint8_t unk00[0x20];
};

// Reads the third argument of a thunked call, or keeps its default when it is missing.
template <typename R, typename T1, typename T2, typename T3>
class UnboxArgV3 : public UnboxArgV2<R, T1, T2> {
public:
    typedef UnboxArgV2<R, T1, T2> TBase;

    UnboxArgV3(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs3<T1, T2, T3>& da)
        : TBase(vm, result, argc, argv, da)
        , a2(da.d2)
    {
        if (!vm.IsException() && argc > 2)
            argv[2].Convert2Number(a2);
    }

    T3 a2;
};

// src: PC_PDB_2019 0x142245700
template UnboxArgV3<const Value, double, double, double>::UnboxArgV3(VM&, Value&, unsigned, const Value*, const DefArgs3<double, double, double>&);

} } }
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV3_ctor_AS3_Obj_Display_All_4

// @f4 0x142245790
namespace ns_Scaleform_GFx_AS3_UnboxArgV3_ctor_AS3_Obj_Display_All_5 {
struct Result {
    uint8_t unk00[0x20];
    uint8_t flag;
};

struct Arg2 {
    uint8_t unk00[0xa8];
    uint8_t unkA8;
};

struct Arg6 {
    uint8_t unk00[0x10];
    uint8_t flag;
};

struct Arg5 {
    uint8_t unk00[0x40];
    uint8_t unk40;
};

void Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Display_All_2(void* self, void* arg2, void* arg3, uint32_t arg4, void* arg5, void* arg6);
bool Scaleform_GFx_AS3_Value_Convert2Boolean(void* arg);

Result* Scaleform_GFx_AS3_UnboxArgV3_ctor_AS3_Obj_Display_All_2(Result* self, Arg2* arg2, void* arg3, uint32_t arg4, Arg5* arg5, Arg6* arg6)
{
    Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Display_All_2(self, arg2, arg3, arg4, arg5, arg6);
    self->flag = arg6->flag;
    if (arg2->unkA8 == 0 && arg4 > 2)
        self->flag = Scaleform_GFx_AS3_Value_Convert2Boolean(&arg5->unk40);
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV3_ctor_AS3_Obj_Display_All_5

// @f4 0x142245810
namespace ns_Scaleform_GFx_AS3_UnboxArgV3_ctor_AS3_Obj_Display_All_6 {
// src: reasoned name
struct Result {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

// src: reasoned name
struct Context_142245810 {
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
struct Variant_142245810 {
    int32_t bits;
    uint64_t value;
    uint64_t extra;

    inline void Release();
};

Result* Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Display_All_3(Result* self, Context_142245810* context, void* arg3, uint32_t count, Frame* frame, Source* source);
void Scaleform_GFx_AS3_Impl_CoerceInternal(Context_142245810* context, const void* name, Variant_142245810* out, uint64_t* slot);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Variant_142245810* variant);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Variant_142245810* variant);
extern char Scaleform_GFx_AS3_fl_geom_PointTI;

inline void Variant_142245810::Release()
{
    int bitsCopy = bits;
    if ((bitsCopy & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)bitsCopy >> 9) & 1)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(this);
    }
}

Result* Scaleform_GFx_AS3_UnboxArgV3_ctor_AS3_Obj_Display_All_3(Result* self, Context_142245810* context, void* arg3, uint32_t count, Frame* frame, Source* source)
{
    Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Display_All_3(self, context, arg3, count, frame, source);
    self->unk20 = source->unk10;
    if (context->flag == 0 && count > 2) {
        Variant_142245810 variant;
        variant.bits = 0;
        variant.value = 0;
        Scaleform_GFx_AS3_Impl_CoerceInternal(context, &Scaleform_GFx_AS3_fl_geom_PointTI, &variant, &frame->unk40);
        self->unk20 = variant.extra;
        variant.Release();
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV3_ctor_AS3_Obj_Display_All_6

// @f4 0x1422458e0
namespace ns_Scaleform_GFx_AS3_UnboxArgV3_ctor_AS3_Obj_Display_All_7 {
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

Result* Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Display_All_7(Result* self, Context* context, void* arg3, uint32_t count, Frame* frame, Source* source);
void Scaleform_GFx_AS3_Impl_CoerceInternal(Context* context, const void* name, Variant* out, uint64_t* slot);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Variant* variant);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Variant* variant);
extern char Scaleform_GFx_AS3_fl_geom_ColorTransformTI;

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

Result* Scaleform_GFx_AS3_UnboxArgV3_ctor_AS3_Obj_Display_All_4(Result* self, Context* context, void* arg3, uint32_t count, Frame* frame, Source* source)
{
    Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Display_All_7(self, context, arg3, count, frame, source);
    self->unk20 = source->unk10;
    if (context->flag == 0 && count > 2) {
        Variant variant;
        variant.bits = 0;
        variant.value = 0;
        Scaleform_GFx_AS3_Impl_CoerceInternal(context, &Scaleform_GFx_AS3_fl_geom_ColorTransformTI, &variant, &frame->unk40);
        self->unk20 = variant.extra;
        variant.Release();
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV3_ctor_AS3_Obj_Display_All_7

// @f4 0x1422459b0
namespace ns_Scaleform_GFx_AS3_UnboxArgV3_ctor_AS3_Obj_Display_All_8 {
namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }
namespace Scaleform { namespace GFx { class ASString; } }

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
        int iValue;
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

namespace Instances
{
namespace fl_vec
{
class Vector_int
{
};
class Vector_double
{
};
}
}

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

template <class T, class U, class V>
struct DefArgs3 : DefArgs2<T, U>
{
    typename StoredArg<V>::Type _2;         // +0x10
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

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

template <class Leading, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da);

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    typename StoredArg<T1>::Type a0;        // +0x10
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);

    typename StoredArg<T2>::Type a1;        // +0x18
};

template <class Leading, class T1, class T2, class T3>
class UnboxArgV3 : public UnboxArgV2<Leading, T1, T2>
{
public:
    typedef typename StoredArg<T3>::Type A2;

    UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs3<T1, T2, T3>& da)
        : UnboxArgV2<Leading, T1, T2>(vm, result, argc, argv, da), a2(da._2)
    {
        if (!vm.HandleException && argc > 2)
            UnboxValue(argv[2], a2);
    }

    A2 a2;                                  // +0x20
};

template class UnboxArgV3<const Value, Instances::fl_vec::Vector_int*, Instances::fl_vec::Vector_double*,
                          const ASString&>;
}
}
}

// src: PC_PDB_2019 0x1422459b0
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV3_ctor_AS3_Obj_Display_All_8

// @f4 0x142245b40
namespace ns_Scaleform_GFx_AS3_UnboxArgV3_ctor_AS3_Obj_Display_All_10 {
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

template <class T> class SPtr;
namespace Instances { namespace fl_geom { class Rectangle; } }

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

// src: PC_PDB_2019 0x142245b40
template <class T0, class T1, class T2, class T3>
UnboxArgV3<T0, T1, T2, T3>::UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs3<T1, T2, T3>& da)
    : UnboxArgV2<T0, T1, T2>(vm, result, argc, argv, da), a2(da._2)
{
    if (!vm.HandleException && argc > 2)
        a2 = argv[2].Convert2Boolean();
}

template class UnboxArgV3<SPtr<Instances::fl_geom::Rectangle>, unsigned long, unsigned long, bool>;

}}}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV3_ctor_AS3_Obj_Display_All_10

// @f4 0x142245bc0
namespace ns_Scaleform_GFx_AS3_UnboxArgV3_bool_double_double_bool_ctor {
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
    char pad[0x28];
};

template <class T0, class T1, class T2, class T3>
class UnboxArgV3 : public UnboxArgV2<T0, T1, T2>
{
public:
    UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs3<T1, T2, T3>& da);
    T3 a2;
};

// src: PC_PDB_2019 0x142245bc0
template <class T0, class T1, class T2, class T3>
UnboxArgV3<T0, T1, T2, T3>::UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs3<T1, T2, T3>& da)
    : UnboxArgV2<T0, T1, T2>(vm, result, argc, argv, da), a2(da._2)
{
    if (!vm.HandleException && argc > 2)
        a2 = argv[2].Convert2Boolean();
}

template class UnboxArgV3<bool, double, double, bool>;

}}}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV3_bool_double_double_bool_ctor

// @f4 0x142245c40
namespace ns_Scaleform_GFx_AS3_UnboxArgV3_ctor_AS3_Obj_Display_All_11 {
struct Object
{
    uint8_t unk00[0x28];
    void* unk28;
};

void Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Display_All_13(Object* self, void* arg1, void* arg2, uint32_t mode, void* arg4, void* arg5);

Object* Scaleform_GFx_AS3_UnboxArgV3_ctor_AS3_Obj_Display_All_5(Object* self, void* arg1, void* arg2, uint32_t mode, void* arg4, void* arg5)
{
    Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Display_All_13(self, arg1, arg2, mode, arg4, arg5);

    void* result;
    if (mode > 2)
        result = (uint8_t*)arg4 + 0x40;
    else
        result = (uint8_t*)arg5 + 0x10;

    self->unk28 = result;
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV3_ctor_AS3_Obj_Display_All_11

// @f4 0x142245ca0
namespace ns_Scaleform_GFx_AS3_UnboxArgV4_ctor_AS3_Obj_Display_All {
extern "C" void* Scaleform_GFx_AS3_Value_Convert2UInt32(const void* apValue, void* apCheckResult, unsigned long* apuiValue);
extern "C" void* Scaleform_GFx_AS3_Value_Convert2Int32(const void* apValue, void* apCheckResult, long* apiValue);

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
        unsigned int uiValue;
        unsigned long ulValue;
        int iValue;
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
    U _1;                                   // +0x04
};

template <class T, class U, class V>
struct DefArgs3 : DefArgs2<T, U>
{
    V _2;                                   // +0x08
};

template <class T, class U, class V, class W>
struct DefArgs4 : DefArgs3<T, U, V>
{
    W _3;                                   // +0x0c
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<long>(const Value& arValue, long& arOut)
{
    CheckResult check;
    Scaleform_GFx_AS3_Value_Convert2Int32(&arValue, &check, &arOut);
}

template <>
inline void UnboxValue<unsigned long>(const Value& arValue, unsigned long& arOut)
{
    CheckResult check;
    Scaleform_GFx_AS3_Value_Convert2UInt32(&arValue, &check, &arOut);
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da);

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    T1 a0;                                  // +0x10
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);

    T2 a1;                                  // +0x18
};

template <class Leading, class T1, class T2, class T3>
class UnboxArgV3 : public UnboxArgV2<Leading, T1, T2>
{
public:
    UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs3<T1, T2, T3>& da);

    T3 a2;                                  // +0x20
};

template <class Leading, class T1, class T2, class T3, class T4>
class UnboxArgV4 : public UnboxArgV3<Leading, T1, T2, T3>
{
public:
    UnboxArgV4(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs4<T1, T2, T3, T4>& da)
        : UnboxArgV3<Leading, T1, T2, T3>(vm, result, argc, argv, da), a3(da._3)
    {
        if (!vm.HandleException && argc > 3)
            UnboxValue<T4>(argv[3], a3);
    }

    T4 a3;                                  // +0x28
};

template class UnboxArgV4<const Value, long, unsigned long, unsigned long, unsigned long>;
}
}
}

// src: PC_PDB_2019 0x142245ca0
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV4_ctor_AS3_Obj_Display_All

// @f4 0x142245d20
namespace ns_Scaleform_GFx_AS3_UnboxArgV4_ctor_AS3_Obj_Display_All_2 {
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

template <class T0, class T1> struct DefArgs2
{
    T0 _0;
    T1 _1;
};

template <class T0, class T1, class T2> struct DefArgs3 : public DefArgs2<T0, T1>
{
    T2 _2;
};

template <class T0, class T1, class T2, class T3> struct DefArgs4 : public DefArgs3<T0, T1, T2>
{
    T3 _3;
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

template <class T0, class T1, class T2, class T3, class T4>
class UnboxArgV4 : public UnboxArgV3<T0, T1, T2, T3>
{
public:
    UnboxArgV4(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs4<T1, T2, T3, T4>& da);
    T4 a3;
};

// src: PC_PDB_2019 0x142245d20
template <class T0, class T1, class T2, class T3, class T4>
UnboxArgV4<T0, T1, T2, T3, T4>::UnboxArgV4(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs4<T1, T2, T3, T4>& da)
    : UnboxArgV3<T0, T1, T2, T3>(vm, result, argc, argv, da), a3(da._3)
{
    if (!vm.HandleException && argc > 3)
        argv[3].Convert2Number(a3);
}

template UnboxArgV4<const Value, double, double, double, double>::UnboxArgV4(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs4<double, double, double, double>& da);

}}}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV4_ctor_AS3_Obj_Display_All_2

// @f4 0x142245db0
namespace ns_Scaleform_GFx_AS3_UnboxArgV4_ctor_AS3_Obj_Display_All_3 {
namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

extern "C" char Scaleform_GFx_AS3_fl_utils_ByteArrayTI;
extern "C" char Scaleform_GFx_AS3_fl_geom_RectangleTI;
extern "C" bool Scaleform_GFx_AS3_Value_Convert2Boolean(const void* apValue);
extern "C" void Scaleform_GFx_AS3_Impl_CoerceInternal(void* apVM, const void* apTypeInfo, void* apResult, const void* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);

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
        unsigned int uiValue;
        unsigned long ulValue;
        int iValue;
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

template <class T, class U, class V, class W>
struct DefArgs4 : DefArgs3<T, U, V>
{
    W _3;                                   // +0x18
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<bool>(const Value& arValue, bool& arOut)
{
    arOut = Scaleform_GFx_AS3_Value_Convert2Boolean(&arValue);
}

namespace Instances
{
namespace fl_display
{
class BitmapData
{
};
}

namespace fl_geom
{
class Matrix
{
};
}
}

template <class T>
inline void UnboxValue(VM& arVM, const Value& arValue, T& arOut)
{
    UnboxValue<T>(arValue, arOut);
}

inline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_display::BitmapData*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    Scaleform_GFx_AS3_Impl_CoerceInternal(&arVM, &Scaleform_GFx_AS3_fl_utils_ByteArrayTI, &temp, &arValue);
    arOut = static_cast<Instances::fl_display::BitmapData*>(temp.value.pObject);
    if ((temp.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(temp.Flags) >> 9) & 1;
        if (bWeak)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(&temp);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(&temp);
    }
}

inline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_geom::Matrix*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    Scaleform_GFx_AS3_Impl_CoerceInternal(&arVM, &Scaleform_GFx_AS3_fl_geom_RectangleTI, &temp, &arValue);
    arOut = static_cast<Instances::fl_geom::Matrix*>(temp.value.pObject);
    if ((temp.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(temp.Flags) >> 9) & 1;
        if (bWeak)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(&temp);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(&temp);
    }
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da);

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    T1 a0;                                  // +0x10
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);

    T2 a1;                                  // +0x18
};

template <class Leading, class T1, class T2, class T3>
class UnboxArgV3 : public UnboxArgV2<Leading, T1, T2>
{
public:
    UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs3<T1, T2, T3>& da)
        : UnboxArgV2<Leading, T1, T2>(vm, result, argc, argv, da), a2(da._2)
    {
        if (!vm.HandleException && argc > 2)
            UnboxValue(vm, argv[2], a2);
    }

    T3 a2;                                  // +0x20
};

template <class Leading, class T1, class T2, class T3, class T4>
class UnboxArgV4 : public UnboxArgV3<Leading, T1, T2, T3>
{
public:
    UnboxArgV4(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs4<T1, T2, T3, T4>& da)
        : UnboxArgV3<Leading, T1, T2, T3>(vm, result, argc, argv, da), a3(da._3)
    {
        if (!vm.HandleException && argc > 3)
            UnboxValue(vm, argv[3], a3);
    }

    T4 a3;                                  // +0x28
};

template class UnboxArgV4<const Value, Instances::fl_display::BitmapData*, Instances::fl_geom::Matrix*,
                          bool, bool>;
}
}
}

// src: PC_PDB_2019 0x142245db0
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV4_ctor_AS3_Obj_Display_All_3

// @f4 0x142245e50
namespace ns_Scaleform_GFx_AS3_UnboxArgV4_ctor_AS3_Obj_Display_All_4 {
extern "C" void* Scaleform_GFx_AS3_Value_Convert2UInt32(const void* apValue, void* apCheckResult, unsigned long* apuiValue);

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
        unsigned int uiValue;
        unsigned long ulValue;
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
    U _1;                                   // +0x04
};

template <class T, class U, class V>
struct DefArgs3 : DefArgs2<T, U>
{
    V _2;                                   // +0x08
};

template <class T, class U, class V, class W>
struct DefArgs4 : DefArgs3<T, U, V>
{
    W _3;                                   // +0x10
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<unsigned long>(const Value& arValue, unsigned long& arOut)
{
    CheckResult check;
    Scaleform_GFx_AS3_Value_Convert2UInt32(&arValue, &check, &arOut);
}

namespace Instances
{
namespace fl_display
{
class BitmapData
{
};
}
namespace fl_geom
{
class Rectangle
{
};
class Point
{
};
}
}

template <class Leading, class T1, class T2, class T3>
class UnboxArgV3
{
public:
    UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs3<T1, T2, T3>& da);

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    T1 a0;                                  // +0x10
    T2 a1;                                  // +0x18
    T3 a2;                                  // +0x20
};

template <class Leading, class T1, class T2, class T3, class T4>
class UnboxArgV4 : public UnboxArgV3<Leading, T1, T2, T3>
{
public:
    UnboxArgV4(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs4<T1, T2, T3, T4>& da)
        : UnboxArgV3<Leading, T1, T2, T3>(vm, result, argc, argv, da), a3(da._3)
    {
        if (!vm.HandleException && argc > 3)
            UnboxValue<T4>(argv[3], a3);
    }

    T4 a3;                                  // +0x28
};

template class UnboxArgV4<const Value, Instances::fl_display::BitmapData*, Instances::fl_geom::Rectangle*,
                          Instances::fl_geom::Point*, unsigned long>;
}
}
}

// src: PC_PDB_2019 0x142245e50
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV4_ctor_AS3_Obj_Display_All_4

// @f4 0x142245ed0
namespace ns_Scaleform_GFx_AS3_UnboxArgV4_ctor_AS3_Obj_Display_All_5 {
namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

extern "C" char Scaleform_GFx_AS3_fl_display_BitmapDataTI;
extern "C" void Scaleform_GFx_AS3_Impl_CoerceInternal(void* apVM, const void* apTypeInfo, void* apResult, const void* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);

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
        unsigned int uiValue;
        unsigned long ulValue;
        int iValue;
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

template <class T, class U, class V, class W>
struct DefArgs4 : DefArgs3<T, U, V>
{
    W _3;                                   // +0x18
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

namespace Instances
{
namespace fl_display
{
class BitmapData
{
};
}

namespace fl_geom
{
class Rectangle
{
};
class Point
{
};
}
}

template <class T>
inline void UnboxValue(VM& arVM, const Value& arValue, T& arOut)
{
    UnboxValue<T>(arValue, arOut);
}

__forceinline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_display::BitmapData*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    Scaleform_GFx_AS3_Impl_CoerceInternal(&arVM, &Scaleform_GFx_AS3_fl_display_BitmapDataTI, &temp, &arValue);
    arOut = static_cast<Instances::fl_display::BitmapData*>(temp.value.pObject);
    if ((temp.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(temp.Flags) >> 9) & 1;
        if (bWeak)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(&temp);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(&temp);
    }
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da);

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    T1 a0;                                  // +0x10
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);

    T2 a1;                                  // +0x18
};

template <class Leading, class T1, class T2, class T3>
class UnboxArgV3 : public UnboxArgV2<Leading, T1, T2>
{
public:
    UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs3<T1, T2, T3>& da);

    T3 a2;                                  // +0x20
};

template <class Leading, class T1, class T2, class T3, class T4>
class UnboxArgV4 : public UnboxArgV3<Leading, T1, T2, T3>
{
public:
    UnboxArgV4(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs4<T1, T2, T3, T4>& da)
        : UnboxArgV3<Leading, T1, T2, T3>(vm, result, argc, argv, da), a3(da._3)
    {
        if (!vm.HandleException && argc > 3)
            UnboxValue(vm, argv[3], a3);
    }

    T4 a3;                                  // +0x28
};

template class UnboxArgV4<const Value, Instances::fl_display::BitmapData*, Instances::fl_geom::Rectangle*,
                          Instances::fl_geom::Point*, Instances::fl_display::BitmapData*>;
}
}
}

// src: PC_PDB_2019 0x142245ed0
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV4_ctor_AS3_Obj_Display_All_5

// @f4 0x142245fa0
namespace ns_Scaleform_GFx_AS3_UnboxArgV4_ctor_AS3_Obj_Display_All_6 {
namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

extern "C" char Scaleform_GFx_AS3_fl_filters_BitmapFilterTI;
extern "C" void Scaleform_GFx_AS3_Impl_CoerceInternal(void* apVM, const void* apTypeInfo, void* apResult, const void* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);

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
        unsigned int uiValue;
        unsigned long ulValue;
        int iValue;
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

template <class T, class U, class V, class W>
struct DefArgs4 : DefArgs3<T, U, V>
{
    W _3;                                   // +0x18
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

namespace Instances
{
namespace fl_display
{
class BitmapData
{
};
}

namespace fl_geom
{
class Rectangle
{
};
class Point
{
};
}

namespace fl_filters
{
class BitmapFilter
{
};
}
}

template <class T>
inline void UnboxValue(VM& arVM, const Value& arValue, T& arOut)
{
    UnboxValue<T>(arValue, arOut);
}

__forceinline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_filters::BitmapFilter*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    Scaleform_GFx_AS3_Impl_CoerceInternal(&arVM, &Scaleform_GFx_AS3_fl_filters_BitmapFilterTI, &temp, &arValue);
    arOut = static_cast<Instances::fl_filters::BitmapFilter*>(temp.value.pObject);
    if ((temp.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(temp.Flags) >> 9) & 1;
        if (bWeak)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(&temp);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(&temp);
    }
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da);

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    T1 a0;                                  // +0x10
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);

    T2 a1;                                  // +0x18
};

template <class Leading, class T1, class T2, class T3>
class UnboxArgV3 : public UnboxArgV2<Leading, T1, T2>
{
public:
    UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs3<T1, T2, T3>& da);

    T3 a2;                                  // +0x20
};

template <class Leading, class T1, class T2, class T3, class T4>
class UnboxArgV4 : public UnboxArgV3<Leading, T1, T2, T3>
{
public:
    UnboxArgV4(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs4<T1, T2, T3, T4>& da)
        : UnboxArgV3<Leading, T1, T2, T3>(vm, result, argc, argv, da), a3(da._3)
    {
        if (!vm.HandleException && argc > 3)
            UnboxValue(vm, argv[3], a3);
    }

    T4 a3;                                  // +0x28
};

template class UnboxArgV4<const Value, Instances::fl_display::BitmapData*, Instances::fl_geom::Rectangle*,
                          Instances::fl_geom::Point*, Instances::fl_filters::BitmapFilter*>;
}
}
}

// src: PC_PDB_2019 0x142245fa0
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV4_ctor_AS3_Obj_Display_All_6

// @f4 0x142246130
namespace ns_Scaleform_GFx_AS3_UnboxArgV4_ctor_AS3_Obj_Display_All_8 {
extern "C" void* Scaleform_GFx_AS3_Value_Convert2Int32(const void* apValue, void* apCheckResult, long* apiValue);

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
        unsigned int uiValue;
        unsigned long ulValue;
        int iValue;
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

template <class T, class U, class V, class W>
struct DefArgs4 : DefArgs3<T, U, V>
{
    W _3;                                   // +0x18
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<long>(const Value& arValue, long& arOut)
{
    CheckResult check;
    Scaleform_GFx_AS3_Value_Convert2Int32(&arValue, &check, &arOut);
}

namespace Instances
{
namespace fl_display
{
class BitmapData
{
};
}

namespace fl_geom
{
class Rectangle
{
};
class Point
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
    UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs3<T1, T2, T3>& da);

    T3 a2;                                  // +0x28
};

template <class Leading, class T1, class T2, class T3, class T4>
class UnboxArgV4 : public UnboxArgV3<Leading, T1, T2, T3>
{
public:
    UnboxArgV4(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs4<T1, T2, T3, T4>& da)
        : UnboxArgV3<Leading, T1, T2, T3>(vm, result, argc, argv, da), a3(da._3)
    {
        if (!vm.HandleException && argc > 3)
            UnboxValue<T4>(argv[3], a3);
    }

    T4 a3;                                  // +0x30
};

template class UnboxArgV4<long, Instances::fl_display::BitmapData*, Instances::fl_geom::Rectangle*,
                          Instances::fl_geom::Point*, long>;
}
}
}

// src: PC_PDB_2019 0x142246130
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV4_ctor_AS3_Obj_Display_All_8

// @f4 0x1422461b0
namespace ns_Scaleform_GFx_AS3_UnboxArgV4_ctor_AS3_Obj_Display_All_9 {
struct Context_142245810;
struct Object;
struct Variant_142245810;

struct Result {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

struct Context_1422461b0 {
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
    uint8_t flag;
};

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
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
};

struct Source {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

struct Variant_1422461b0 {
    int32_t bits;
    uint64_t value;
    uint64_t extra;

    inline void Release();
};
void Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Display_All_13(Object*,void*,void*,uint32_t,void*,void*);
void Scaleform_GFx_AS3_Impl_CoerceInternal(Context_142245810*,const void*,Variant_142245810*,uint64_t*);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Variant_142245810*);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Variant_142245810*);
extern char Scaleform_GFx_AS3_fl_geom_PointTI;

inline void Variant_1422461b0::Release()
{
    int bitsCopy = bits;
    if ((bitsCopy & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)bitsCopy >> 9) & 1)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef((Variant_142245810*)this);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal((Variant_142245810*)this);
    }
}

Result* Scaleform_GFx_AS3_UnboxArgV4_ctor_AS3_Obj_Display_All_3(Result* self, Context_1422461b0* context, void* arg3, uint32_t count, Frame* frame, Source* source)
{
    Scaleform_GFx_AS3_UnboxArgV2_ctor_AS3_Obj_Display_All_13((Object*)self, (void*)context, arg3, count, (void*)frame, (void*)source);
    uint64_t* slot = (count > 2) ? &frame->unk40 : &source->unk10;
    self->unk28 = (uint64_t)slot;
    self->unk30 = source->unk30;
    if (context->flag == 0 && count > 3) {
        Variant_1422461b0 variant;
        variant.bits = 0;
        variant.value = 0;
        Scaleform_GFx_AS3_Impl_CoerceInternal((Context_142245810*)context, &Scaleform_GFx_AS3_fl_geom_PointTI, (Variant_142245810*)&variant, &frame->unk60);
        self->unk30 = variant.extra;
        variant.Release();
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV4_ctor_AS3_Obj_Display_All_9

// @f4 0x142246290
namespace ns_Scaleform_GFx_AS3_UnboxArgV5_ctor_AS3_Obj_Display_All {
extern "C" void* Scaleform_GFx_AS3_Value_Convert2UInt32(const void* apValue, void* apCheckResult, unsigned long* apuiValue);
extern "C" void* Scaleform_GFx_AS3_Value_Convert2Int32(const void* apValue, void* apCheckResult, long* apiValue);
extern "C" bool Scaleform_GFx_AS3_Value_Convert2Boolean(const void* apValue);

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
        unsigned int uiValue;
        unsigned long ulValue;
        int iValue;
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
    U _1;                                   // +0x04
};

template <class T, class U, class V>
struct DefArgs3 : DefArgs2<T, U>
{
    V _2;                                   // +0x08
};

template <class T, class U, class V, class W>
struct DefArgs4 : DefArgs3<T, U, V>
{
    W _3;                                   // +0x0c
};

template <class T, class U, class V, class W, class X>
struct DefArgs5 : DefArgs4<T, U, V, W>
{
    X _4;                                   // +0x10
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<long>(const Value& arValue, long& arOut)
{
    CheckResult check;
    Scaleform_GFx_AS3_Value_Convert2Int32(&arValue, &check, &arOut);
}

template <>
inline void UnboxValue<unsigned long>(const Value& arValue, unsigned long& arOut)
{
    CheckResult check;
    Scaleform_GFx_AS3_Value_Convert2UInt32(&arValue, &check, &arOut);
}

template <>
inline void UnboxValue<bool>(const Value& arValue, bool& arOut)
{
    arOut = Scaleform_GFx_AS3_Value_Convert2Boolean(&arValue);
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da);

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    T1 a0;                                  // +0x10
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);

    T2 a1;                                  // +0x18
};

template <class Leading, class T1, class T2, class T3>
class UnboxArgV3 : public UnboxArgV2<Leading, T1, T2>
{
public:
    UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs3<T1, T2, T3>& da);

    T3 a2;                                  // +0x20
};

template <class Leading, class T1, class T2, class T3, class T4>
class UnboxArgV4 : public UnboxArgV3<Leading, T1, T2, T3>
{
public:
    UnboxArgV4(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs4<T1, T2, T3, T4>& da);

    T4 a3;                                  // +0x28
};

template <class Leading, class T1, class T2, class T3, class T4, class T5>
class UnboxArgV5 : public UnboxArgV4<Leading, T1, T2, T3, T4>
{
public:
    UnboxArgV5(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs5<T1, T2, T3, T4, T5>& da)
        : UnboxArgV4<Leading, T1, T2, T3, T4>(vm, result, argc, argv, da), a4(da._4)
    {
        if (!vm.HandleException && argc > 4)
            UnboxValue<T5>(argv[4], a4);
    }

    T5 a4;                                  // +0x30
};

template class UnboxArgV5<const Value, long, unsigned long, unsigned long, unsigned long, bool>;
}
}
}

// src: PC_PDB_2019 0x142246290
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV5_ctor_AS3_Obj_Display_All

// @f4 0x142246310
namespace ns_Scaleform_GFx_AS3_UnboxArgV5_ctor_AS3_Obj_Display_All_2 {
extern "C" void* Scaleform_GFx_AS3_Value_Convert2UInt32(const void* apValue, void* apCheckResult, unsigned long* apuiValue);
extern "C" void* Scaleform_GFx_AS3_Value_Convert2Number(const void* apValue, void* apCheckResult, double* apdValue);
extern "C" void* Scaleform_GFx_AS3_Value_Convert2Int32(const void* apValue, void* apCheckResult, long* apiValue);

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
        unsigned int uiValue;
        unsigned long ulValue;
        int iValue;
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
    U _1;                                   // +0x04
};

template <class T, class U, class V>
struct DefArgs3 : DefArgs2<T, U>
{
    V _2;                                   // +0x08
};

template <class T, class U, class V, class W>
struct DefArgs4 : DefArgs3<T, U, V>
{
    W _3;                                   // +0x10
};

template <class T, class U, class V, class W, class X>
struct DefArgs5 : DefArgs4<T, U, V, W>
{
    X _4;                                   // +0x18
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<long>(const Value& arValue, long& arOut)
{
    CheckResult check;
    Scaleform_GFx_AS3_Value_Convert2Int32(&arValue, &check, &arOut);
}

template <>
inline void UnboxValue<double>(const Value& arValue, double& arOut)
{
    CheckResult check;
    Scaleform_GFx_AS3_Value_Convert2Number(&arValue, &check, &arOut);
}

namespace Instances
{
namespace fl_display
{
class BitmapData
{
};
}
namespace fl_geom
{
class Rectangle
{
};
class Point
{
};
}
}

template <class Leading, class T1, class T2, class T3, class T4>
class UnboxArgV4
{
public:
    UnboxArgV4(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs4<T1, T2, T3, T4>& da);

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    T1 a0;                                  // +0x10
    T2 a1;                                  // +0x18
    T3 a2;                                  // +0x20
    T4 a3;                                  // +0x28
};

template <class Leading, class T1, class T2, class T3, class T4, class T5>
class UnboxArgV5 : public UnboxArgV4<Leading, T1, T2, T3, T4>
{
public:
    UnboxArgV5(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs5<T1, T2, T3, T4, T5>& da)
        : UnboxArgV4<Leading, T1, T2, T3, T4>(vm, result, argc, argv, da), a4(da._4)
    {
        if (!vm.HandleException && argc > 4)
            UnboxValue<T5>(argv[4], a4);
    }

    T5 a4;                                  // +0x30
};

template class UnboxArgV5<const Value, double, double, double, double, double>;
}
}
}

// src: PC_PDB_2019 0x142246310
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV5_ctor_AS3_Obj_Display_All_2

// @f4 0x1422463a0
namespace ns_Scaleform_GFx_AS3_UnboxArgV5_ctor_AS3_Obj_Display_All_3 {
extern "C" void* Scaleform_GFx_AS3_Value_Convert2UInt32(const void* apValue, void* apCheckResult, unsigned long* apuiValue);
extern "C" void* Scaleform_GFx_AS3_Value_Convert2Int32(const void* apValue, void* apCheckResult, long* apiValue);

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
        unsigned int uiValue;
        unsigned long ulValue;
        int iValue;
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
    U _1;                                   // +0x04
};

template <class T, class U, class V>
struct DefArgs3 : DefArgs2<T, U>
{
    V _2;                                   // +0x08
};

template <class T, class U, class V, class W>
struct DefArgs4 : DefArgs3<T, U, V>
{
    W _3;                                   // +0x10
};

template <class T, class U, class V, class W, class X>
struct DefArgs5 : DefArgs4<T, U, V, W>
{
    X _4;                                   // +0x18
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<long>(const Value& arValue, long& arOut)
{
    CheckResult check;
    Scaleform_GFx_AS3_Value_Convert2Int32(&arValue, &check, &arOut);
}

template <>
inline void UnboxValue<unsigned long>(const Value& arValue, unsigned long& arOut)
{
    CheckResult check;
    Scaleform_GFx_AS3_Value_Convert2UInt32(&arValue, &check, &arOut);
}

namespace Instances
{
namespace fl_display
{
class BitmapData
{
};
}
namespace fl_geom
{
class Rectangle
{
};
class Point
{
};
}
}

template <class Leading, class T1, class T2, class T3, class T4>
class UnboxArgV4
{
public:
    UnboxArgV4(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs4<T1, T2, T3, T4>& da);

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    T1 a0;                                  // +0x10
    T2 a1;                                  // +0x18
    T3 a2;                                  // +0x20
    T4 a3;                                  // +0x28
};

template <class Leading, class T1, class T2, class T3, class T4, class T5>
class UnboxArgV5 : public UnboxArgV4<Leading, T1, T2, T3, T4>
{
public:
    UnboxArgV5(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs5<T1, T2, T3, T4, T5>& da)
        : UnboxArgV4<Leading, T1, T2, T3, T4>(vm, result, argc, argv, da), a4(da._4)
    {
        if (!vm.HandleException && argc > 4)
            UnboxValue<T5>(argv[4], a4);
    }

    T5 a4;                                  // +0x30
};

template class UnboxArgV5<const Value, Instances::fl_display::BitmapData*, Instances::fl_geom::Rectangle*,
                          Instances::fl_geom::Point*, unsigned long, unsigned long>;
}
}
}

// src: PC_PDB_2019 0x1422463a0
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV5_ctor_AS3_Obj_Display_All_3

// @f4 0x142246430
namespace ns_Scaleform_GFx_AS3_UnboxArgV5_ctor_AS3_Obj_Display_All_4 {
struct Context_142245810;
struct Variant_142245810;

struct Result_142246430 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

struct Context_142246430 {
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
    uint8_t flag;
};

struct Source {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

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
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
};

struct Variant_142246430 {
    int32_t bits;
    uint64_t value;
    uint64_t extra;

    inline void Release();
};

Result_142246430* Scaleform_GFx_AS3_UnboxArgV4_ctor_AS3_Obj_Display_All(Result_142246430* self, Context_142246430* context, void* arg3, uint32_t count, Frame* frame, Source* source);
void Scaleform_GFx_AS3_Impl_CoerceInternal(Context_142245810*,const void*,Variant_142245810*,uint64_t*);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Variant_142245810*);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Variant_142245810*);
extern char Scaleform_GFx_AS3_fl_geom_PointTI;

inline void Variant_142246430::Release()
{
    int bitsCopy = bits;
    if ((bitsCopy & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)bitsCopy >> 9) & 1)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef((Variant_142245810*)this);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal((Variant_142245810*)this);
    }
}

Result_142246430* Scaleform_GFx_AS3_UnboxArgV5_ctor_AS3_Obj_Display_All(Result_142246430* self, Context_142246430* context, void* arg3, uint32_t count, Frame* frame, Source* source)
{
    Scaleform_GFx_AS3_UnboxArgV4_ctor_AS3_Obj_Display_All(self, context, arg3, count, frame, source);
    self->unk30 = source->unk20;
    if (context->flag == 0 && count > 4) {
        Variant_142246430 variant;
        variant.bits = 0;
        variant.value = 0;
        Scaleform_GFx_AS3_Impl_CoerceInternal((Context_142245810*)context, &Scaleform_GFx_AS3_fl_geom_PointTI, (Variant_142245810*)&variant, &frame->unk80);
        self->unk30 = variant.extra;
        variant.Release();
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV5_ctor_AS3_Obj_Display_All_4

// @f4 0x142246500
namespace ns_Scaleform_GFx_AS3_UnboxArgV5_ctor_AS3_Obj_Display_All_5 {
struct Context_142245810;
struct Variant_142245810;

struct Result {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

struct Context_142246500 {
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
    uint8_t flag;
};

struct Source {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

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
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
};

struct Variant_142246500 {
    int32_t bits;
    uint64_t value;
    uint64_t extra;

    inline void Release();
};

Result* Scaleform_GFx_AS3_UnboxArgV4_ctor_AS3_Obj_Display_All_2(Result* self, Context_142246500* context, void* arg3, uint32_t count, Frame* frame, Source* source);
void Scaleform_GFx_AS3_Impl_CoerceInternal(Context_142245810*,const void*,Variant_142245810*,uint64_t*);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Variant_142245810*);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Variant_142245810*);
extern char Scaleform_GFx_AS3_fl_geom_RectangleTI;

inline void Variant_142246500::Release()
{
    int bitsCopy = bits;
    if ((bitsCopy & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)bitsCopy >> 9) & 1)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef((Variant_142245810*)this);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal((Variant_142245810*)this);
    }
}

Result* Scaleform_GFx_AS3_UnboxArgV5_ctor_AS3_Obj_Display_All_2(Result* self, Context_142246500* context, void* arg3, uint32_t count, Frame* frame, Source* source)
{
    Scaleform_GFx_AS3_UnboxArgV4_ctor_AS3_Obj_Display_All_2(self, context, arg3, count, frame, source);
    self->unk30 = source->unk20;
    if (context->flag == 0 && count > 4) {
        Variant_142246500 variant;
        variant.bits = 0;
        variant.value = 0;
        Scaleform_GFx_AS3_Impl_CoerceInternal((Context_142245810*)context, &Scaleform_GFx_AS3_fl_geom_RectangleTI, (Variant_142245810*)&variant, &frame->unk80);
        self->unk30 = variant.extra;
        variant.Release();
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV5_ctor_AS3_Obj_Display_All_5

// @f4 0x1422465d0
namespace ns_Scaleform_GFx_AS3_UnboxArgV5_ctor_AS3_Obj_Display_All_6 {
extern "C" void* Scaleform_GFx_AS3_Value_Convert2UInt32(const void* apValue, void* apCheckResult, unsigned long* apuiValue);
extern "C" void* Scaleform_GFx_AS3_Value_Convert2Int32(const void* apValue, void* apCheckResult, long* apiValue);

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
        unsigned int uiValue;
        unsigned long ulValue;
        int iValue;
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
    U _1;                                   // +0x04
};

template <class T, class U, class V>
struct DefArgs3 : DefArgs2<T, U>
{
    V _2;                                   // +0x08
};

template <class T, class U, class V, class W>
struct DefArgs4 : DefArgs3<T, U, V>
{
    W _3;                                   // +0x10
};

template <class T, class U, class V, class W, class X>
struct DefArgs5 : DefArgs4<T, U, V, W>
{
    X _4;                                   // +0x18
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<long>(const Value& arValue, long& arOut)
{
    CheckResult check;
    Scaleform_GFx_AS3_Value_Convert2Int32(&arValue, &check, &arOut);
}

template <>
inline void UnboxValue<unsigned long>(const Value& arValue, unsigned long& arOut)
{
    CheckResult check;
    Scaleform_GFx_AS3_Value_Convert2UInt32(&arValue, &check, &arOut);
}

namespace Instances
{
namespace fl_display
{
class BitmapData
{
};
}
namespace fl_geom
{
class Rectangle
{
};
class Point
{
};
}
}

template <class Leading, class T1, class T2, class T3, class T4>
class UnboxArgV4
{
public:
    UnboxArgV4(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs4<T1, T2, T3, T4>& da);

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    Leading m_leadingArgument;              // +0x10
    T1 a0;                                  // +0x18
    T2 a1;                                  // +0x20
    T3 a2;                                  // +0x28
    T4 a3;                                  // +0x30
};

template <class Leading, class T1, class T2, class T3, class T4, class T5>
class UnboxArgV5 : public UnboxArgV4<Leading, T1, T2, T3, T4>
{
public:
    UnboxArgV5(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs5<T1, T2, T3, T4, T5>& da)
        : UnboxArgV4<Leading, T1, T2, T3, T4>(vm, result, argc, argv, da), a4(da._4)
    {
        if (!vm.HandleException && argc > 4)
            UnboxValue<T5>(argv[4], a4);
    }

    T5 a4;                                  // +0x38
};

template class UnboxArgV5<long, Instances::fl_display::BitmapData*, Instances::fl_geom::Rectangle*,
                          Instances::fl_geom::Point*, long, long>;
}
}
}

// src: PC_PDB_2019 0x1422465d0
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV5_ctor_AS3_Obj_Display_All_6

// @f4 0x142246660
namespace ns_Scaleform_GFx_AS3_UnboxArgV5_ctor_AS3_Obj_Display_All_7 {
// src: PC_PDB_2019 0x142246660

namespace Scaleform { namespace GFx { namespace AS3 {

class Value;
class VM;

namespace Instances { namespace fl_geom { class Point; } }

// Result of a Value conversion.
class CheckResult
{
public:
    unsigned char Code;
};

class Value
{
public:
    unsigned long      Flags;   // 0x00
    unsigned long      Unused;  // 0x04
    unsigned long long Bonus;   // 0x08
    union VU
    {
        void*              Obj;
        long long          Int;
        double             Num;
        unsigned long long Words[2];
    } value;                    // 0x10

    CheckResult Convert2UInt32(unsigned long& result) const;
};

class VM
{
public:
    unsigned char Reserved[0xa8];
    bool HandleException;       // 0xa8
};

// Default-argument store: a const reference parameter is kept as the
// underlying object so a caller can bind the default directly to it.
template <class T>
struct DefArgStore { typedef T Type; };
template <class T>
struct DefArgStore<const T&> { typedef T Type; };

template <class T1>
struct DefArgs1
{
    T1 Arg1;
};

template <class T1, class T2>
struct DefArgs2 : public DefArgs1<T1>
{
    T2 Arg2;
};

template <class T1, class T2, class T3>
struct DefArgs3 : public DefArgs2<T1, T2>
{
    typename DefArgStore<T3>::Type Arg3;
};

template <class T1, class T2, class T3, class T4>
struct DefArgs4 : public DefArgs3<T1, T2, T3>
{
    T4 Arg4;
};

template <class T1, class T2, class T3, class T4, class T5>
struct DefArgs5 : public DefArgs4<T1, T2, T3, T4>
{
    T5 Arg5;
};

// Holds up to four unboxed arguments of one call.
template <class T1, class T2, class T3, class T4, class T5>
class UnboxArgV4
{
public:
    UnboxArgV4(VM& vm, Value& result, unsigned int argc, const Value* argv,
               const DefArgs4<T2, T3, T4, T5>& da);

protected:
    VM*    pVM;      // 0x00
    Value* pResult;  // 0x08
    T1     Result;   // 0x10
    T2     Arg1;     // 0x18
    T3     Arg2;     // 0x20
    T4     Arg3;     // 0x28
    T5     Arg4;     // 0x30
};

// Unboxes the fifth argument of a call.
template <class T1, class T2, class T3, class T4, class T5, class T6>
class UnboxArgV5 : public UnboxArgV4<T1, T2, T3, T4, T5>
{
public:
    UnboxArgV5(VM& vm, Value& result, unsigned int argc, const Value* argv,
               const DefArgs5<T2, T3, T4, T5, T6>& da);

    T6 Arg5;         // 0x38
};

template <class T1, class T2, class T3, class T4, class T5, class T6>
UnboxArgV5<T1, T2, T3, T4, T5, T6>::UnboxArgV5(
    VM& vm, Value& result, unsigned int argc, const Value* argv,
    const DefArgs5<T2, T3, T4, T5, T6>& da)
    : UnboxArgV4<T1, T2, T3, T4, T5>(vm, result, argc, argv, da),
      Arg5(da.Arg5)
{
    if (!vm.HandleException && argc > 4)
        argv[4].Convert2UInt32(Arg5);
}

typedef Instances::fl_geom::Point* PointPtr;

template class UnboxArgV5<bool, PointPtr, unsigned long, const Value&, PointPtr,
                          unsigned long>;

}}}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV5_ctor_AS3_Obj_Display_All_7

// @f4 0x1422466f0
namespace ns_Scaleform_GFx_AS3_UnboxArgV6_ctor_AS3_Obj_Display_All {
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
    U _1;                                   // +0x04
};

template <class T, class U, class V>
struct DefArgs3 : DefArgs2<T, U>
{
    V _2;                                   // +0x08
};

template <class T, class U, class V, class W>
struct DefArgs4 : DefArgs3<T, U, V>
{
    W _3;                                   // +0x10
};

template <class T, class U, class V, class W, class X>
struct DefArgs5 : DefArgs4<T, U, V, W>
{
    X _4;                                   // +0x18
};

template <class T, class U, class V, class W, class X, class Y>
struct DefArgs6 : DefArgs5<T, U, V, W, X>
{
    Y _5;                                   // +0x20
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<double>(const Value& arValue, double& arOut)
{
    CheckResult check;
    Scaleform_GFx_AS3_Value_Convert2Number(&arValue, &check, &arOut);
}

template <class Leading, class T1, class T2, class T3, class T4>
class UnboxArgV4
{
public:
    UnboxArgV4(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs4<T1, T2, T3, T4>& da);

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    T1 a0;                                  // +0x10
    T2 a1;                                  // +0x18
    T3 a2;                                  // +0x20
    T4 a3;                                  // +0x28
};

template <class Leading, class T1, class T2, class T3, class T4, class T5>
class UnboxArgV5 : public UnboxArgV4<Leading, T1, T2, T3, T4>
{
public:
    UnboxArgV5(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs5<T1, T2, T3, T4, T5>& da);

    T5 a4;                                  // +0x30
};

template <class Leading, class T1, class T2, class T3, class T4, class T5, class T6>
class UnboxArgV6 : public UnboxArgV5<Leading, T1, T2, T3, T4, T5>
{
public:
    UnboxArgV6(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs6<T1, T2, T3, T4, T5, T6>& da)
        : UnboxArgV5<Leading, T1, T2, T3, T4, T5>(vm, result, argc, argv, da), a5(da._5)
    {
        if (!vm.HandleException && argc > 5)
            UnboxValue<T6>(argv[5], a5);
    }

    T6 a5;                                  // +0x38
};

template class UnboxArgV6<const Value, double, double, double, double, double, double>;
}
}
}

// src: PC_PDB_2019 0x1422466f0
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV6_ctor_AS3_Obj_Display_All

// @f4 0x142246780
namespace ns_Scaleform_GFx_AS3_UnboxArgV6_ctor_AS3_Obj_Display_All_2 {
struct Context_142246430;
struct Frame;
struct Result_142246430;
struct Source;

struct Result_142246780 {
    uint8_t unk00[0x38];
    uint8_t flag;
};

struct Arg1 {
    uint8_t unk00[0xa8];
    uint8_t flag;
};

struct Arg4 {
    uint8_t unk00[0xa0];
    uint8_t unkA0;
};

struct Arg5 {
    uint8_t unk00[0x28];
    uint8_t flag;
};
Result_142246430* Scaleform_GFx_AS3_UnboxArgV5_ctor_AS3_Obj_Display_All(Result_142246430*, Context_142246430*, void*, uint32_t, Frame*, Source*);
bool Scaleform_GFx_AS3_Value_Convert2Boolean(void* object);

Result_142246780* Scaleform_GFx_AS3_UnboxArgV6_ctor(Result_142246780* result, Arg1* arg1, void* arg2, uint32_t arg3, Arg4* arg4, Arg5* arg5)
{
    Scaleform_GFx_AS3_UnboxArgV5_ctor_AS3_Obj_Display_All(reinterpret_cast<Result_142246430*>(result), reinterpret_cast<Context_142246430*>(arg1), arg2, arg3, reinterpret_cast<Frame*>(arg4), reinterpret_cast<Source*>(arg5));
    result->flag = arg5->flag;
    if (arg1->flag == 0 && arg3 > 5)
        result->flag = Scaleform_GFx_AS3_Value_Convert2Boolean(&arg4->unkA0);
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV6_ctor_AS3_Obj_Display_All_2

// @f4 0x142246800
namespace ns_Scaleform_GFx_AS3_UnboxArgV6_ctor_AS3_Obj_Display_All_3 {
namespace Scaleform { namespace GFx {

class ASString;

namespace AS3 {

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

namespace Instances {
namespace fl { class Object; }
namespace fl_geom { class Matrix; class ColorTransform; class Rectangle; }
}

template <class T0, class T1, class T2, class T3, class T4> struct DefArgs5
{
    T0 _0;
    T1 _1;
    T2 _2;
    T3 _3;
    T4 _4;
};

template <class T0, class T1, class T2, class T3, class T4, class T5> struct DefArgs6 : public DefArgs5<T0, T1, T2, T3, T4>
{
    T5 _5;
};

template <class T0, class T1, class T2, class T3, class T4, class T5>
class UnboxArgV5
{
public:
    UnboxArgV5(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs5<T1, T2, T3, T4, T5>& da);
    char pad[0x38];
};

template <class T0, class T1, class T2, class T3, class T4, class T5, class T6>
class UnboxArgV6 : public UnboxArgV5<T0, T1, T2, T3, T4, T5>
{
public:
    UnboxArgV6(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs6<T1, T2, T3, T4, T5, T6>& da);
    T6 a5;
};

// src: PC_PDB_2019 0x142246800
template <class T0, class T1, class T2, class T3, class T4, class T5, class T6>
UnboxArgV6<T0, T1, T2, T3, T4, T5, T6>::UnboxArgV6(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs6<T1, T2, T3, T4, T5, T6>& da)
    : UnboxArgV5<T0, T1, T2, T3, T4, T5>(vm, result, argc, argv, da), a5(da._5)
{
    if (!vm.HandleException && argc > 5)
        a5 = argv[5].Convert2Boolean();
}

template class UnboxArgV6<const Value, Instances::fl::Object*, Instances::fl_geom::Matrix*, Instances::fl_geom::ColorTransform*, const ASString&, Instances::fl_geom::Rectangle*, bool>;

}}}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV6_ctor_AS3_Obj_Display_All_3

// @f4 0x142246880
namespace ns_Scaleform_GFx_AS3_UnboxArgV6_ctor_AS3_Obj_Display_All_4 {
extern "C" void* Scaleform_GFx_AS3_Value_Convert2UInt32(const void* apValue, void* apCheckResult, unsigned long* apuiValue);
extern "C" void* Scaleform_GFx_AS3_Value_Convert2Int32(const void* apValue, void* apCheckResult, long* apiValue);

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
        unsigned int uiValue;
        unsigned long ulValue;
        int iValue;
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
    U _1;                                   // +0x04
};

template <class T, class U, class V>
struct DefArgs3 : DefArgs2<T, U>
{
    V _2;                                   // +0x08
};

template <class T, class U, class V, class W>
struct DefArgs4 : DefArgs3<T, U, V>
{
    W _3;                                   // +0x10
};

template <class T, class U, class V, class W, class X>
struct DefArgs5 : DefArgs4<T, U, V, W>
{
    X _4;                                   // +0x18
};

template <class T, class U, class V, class W, class X, class Y>
struct DefArgs6 : DefArgs5<T, U, V, W, X>
{
    Y _5;                                   // +0x20
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<long>(const Value& arValue, long& arOut)
{
    CheckResult check;
    Scaleform_GFx_AS3_Value_Convert2Int32(&arValue, &check, &arOut);
}

template <>
inline void UnboxValue<unsigned long>(const Value& arValue, unsigned long& arOut)
{
    CheckResult check;
    Scaleform_GFx_AS3_Value_Convert2UInt32(&arValue, &check, &arOut);
}

namespace Instances
{
namespace fl_display
{
class BitmapData
{
};
}
namespace fl_geom
{
class Rectangle
{
};
class Point
{
};
}
}

template <class Leading, class T1, class T2, class T3, class T4>
class UnboxArgV4
{
public:
    UnboxArgV4(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs4<T1, T2, T3, T4>& da);

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    Leading m_leadingArgument;              // +0x10
    T1 a0;                                  // +0x18
    T2 a1;                                  // +0x20
    T3 a2;                                  // +0x28
    T4 a3;                                  // +0x30
};

template <class Leading, class T1, class T2, class T3, class T4, class T5>
class UnboxArgV5 : public UnboxArgV4<Leading, T1, T2, T3, T4>
{
public:
    UnboxArgV5(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs5<T1, T2, T3, T4, T5>& da);

    T5 a4;                                  // +0x38
};

template <class Leading, class T1, class T2, class T3, class T4, class T5, class T6>
class UnboxArgV6 : public UnboxArgV5<Leading, T1, T2, T3, T4, T5>
{
public:
    UnboxArgV6(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs6<T1, T2, T3, T4, T5, T6>& da)
        : UnboxArgV5<Leading, T1, T2, T3, T4, T5>(vm, result, argc, argv, da), a5(da._5)
    {
        if (!vm.HandleException && argc > 5)
            UnboxValue<T6>(argv[5], a5);
    }

    T6 a5;                                  // +0x40
};

template class UnboxArgV6<long, Instances::fl_display::BitmapData*, Instances::fl_geom::Rectangle*,
                          Instances::fl_geom::Point*, long, long, unsigned long>;
}
}
}

// src: PC_PDB_2019 0x142246880
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV6_ctor_AS3_Obj_Display_All_4

// @f4 0x142246950
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_AVM1Movie_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_display_AVM1Movie_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_display_AVM1Movie_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_display_AVM1Movie_vftable;
    apArg1->m78 = 0x15;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_AVM1Movie_ctor

// @f4 0x142246980
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_AVM1Movie_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_display_AVM1Movie_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_display_AVM1Movie_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_display_AVM1Movie_vftable;
    apArg1->m78 = 0x15;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_AVM1Movie_ctor

// @f4 0x1422469b0
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_AVM1Movie_ctor {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor(ConstructedObject* object);

extern const char Scaleform_GFx_AS3_Instances_fl_display_AVM1Movie_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* Scaleform_GFx_AS3_Instances_fl_display_AVM1Movie_ctor(ConstructedObject* object)
{
    Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor(object);
    object->vtable = &Scaleform_GFx_AS3_Instances_fl_display_AVM1Movie_vftable;
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_AVM1Movie_ctor

// @f4 0x1422469e0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_ActionScriptVersion_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_display_ActionScriptVersion_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_display_ActionScriptVersion_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_display_ActionScriptVersion_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_ActionScriptVersion_ctor

// @f4 0x142246a10
namespace ns_Scaleform_GFx_AS3_Classes_fl_display_ActionScriptVersion_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    int m50; // +0x50
    int m54; // +0x54
};

extern unsigned char Scaleform_GFx_AS3_Classes_fl_display_ActionScriptVersion_vftable[];
void Scaleform_GFx_AS3_Class_ctor(void*);

void* Scaleform_GFx_AS3_Classes_fl_display_ActionScriptVersion_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_Class_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_Classes_fl_display_ActionScriptVersion_vftable;
    apArg1->m50 = 2;
    apArg1->m54 = 3;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_display_ActionScriptVersion_ctor

// @f4 0x142246a40
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_Bitmap_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_display_Bitmap_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_display_Bitmap_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_display_Bitmap_vftable;
    apArg1->m78 = 0x16;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_Bitmap_ctor

// @f4 0x142246a70
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_Bitmap_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_display_Bitmap_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_display_Bitmap_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_display_Bitmap_vftable;
    apArg1->m78 = 0x16;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_Bitmap_ctor

// @f4 0x142246aa0
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Bitmap_ctor {
extern uint8_t Scaleform_GFx_AS3_Instances_fl_display_Bitmap_vftable[];
extern void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor(void);

uint64_t * Scaleform_GFx_AS3_Instances_fl_display_Bitmap_ctor(uint64_t *argument1)
{
  Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor();
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Instances_fl_display_Bitmap_vftable);
  argument1[0xe] = 0;
  *(uint32_t *)(argument1 + 0xf) = 0;
  *(uint8_t *)((int64_t)argument1 + 0x7c) = 1;
  return argument1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Bitmap_ctor

// @f4 0x142246ad0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_BitmapData_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_display_BitmapData_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_display_BitmapData_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_display_BitmapData_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_BitmapData_ctor

// @f4 0x142246b00
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_BitmapData_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_display_BitmapData_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_display_BitmapData_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_display_BitmapData_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_BitmapData_ctor

// @f4 0x142246b30
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_BitmapData_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    void* m40; // +0x40
    void* m48; // +0x48
    void* m50; // +0x50
    void* m58; // +0x58
    unsigned char m60; // +0x60
    uint8_t pad61[0x3];
    int m64; // +0x64
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_display_BitmapData_vftable[];
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(void*);

void* Scaleform_GFx_AS3_Instances_fl_display_BitmapData_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_Instances_fl_display_BitmapData_vftable;
    apArg1->m40 = 0;
    apArg1->m48 = 0;
    apArg1->m50 = 0;
    apArg1->m58 = 0;
    (&apArg1->m60)[0] = 1;
    apArg1->m64 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_BitmapData_ctor

// @f4 0x142246b70
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_BitmapDataChannel_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_display_BitmapDataChannel_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_display_BitmapDataChannel_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_display_BitmapDataChannel_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_BitmapDataChannel_ctor

// @f4 0x142246ba0
namespace ns_Scaleform_GFx_AS3_Classes_fl_display_BitmapDataChannel_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    int m50; // +0x50
    int m54; // +0x54
    int m58; // +0x58
    int m5c; // +0x5c
};

extern unsigned char Scaleform_GFx_AS3_Classes_fl_display_BitmapDataChannel_vftable[];
void Scaleform_GFx_AS3_Class_ctor(void*);

void* Scaleform_GFx_AS3_Classes_fl_display_BitmapDataChannel_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_Class_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_Classes_fl_display_BitmapDataChannel_vftable;
    apArg1->m50 = 8;
    apArg1->m54 = 4;
    apArg1->m58 = 2;
    apArg1->m5c = 1;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_display_BitmapDataChannel_ctor

// @f4 0x142246be0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_BlendMode_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_display_BlendMode_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_display_BlendMode_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_display_BlendMode_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_BlendMode_ctor

// @f4 0x142246c10
namespace ns_Scaleform_GFx_AS3_Classes_fl_display_BlendMode_ctor {
extern uint8_t string_333[];
extern uint8_t Scaleform_GFx_AS3_Classes_fl_display_BlendMode_vftable[];
extern void Scaleform_GFx_AS3_Class_ctor(void);

uint64_t * Scaleform_GFx_AS3_Classes_fl_display_BlendMode_ctor(uint64_t *argument1)
{
  Scaleform_GFx_AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Classes_fl_display_BlendMode_vftable);
  argument1[10] = reinterpret_cast<uint64_t>(string_333);
  argument1[0xb] = (uint64_t)"alpha";
  argument1[0xc] = (uint64_t)"darken";
  argument1[0xd] = (uint64_t)"difference";
  argument1[0xe] = (uint64_t)"erase";
  argument1[0xf] = (uint64_t)"hardlight";
  argument1[0x10] = (uint64_t)"invert";
  argument1[0x11] = (uint64_t)"layer";
  argument1[0x12] = (uint64_t)"lighten";
  argument1[0x13] = (uint64_t)"multiply";
  argument1[0x14] = (uint64_t)"normal";
  argument1[0x15] = (uint64_t)"overlay";
  argument1[0x16] = (uint64_t)"screen";
  argument1[0x17] = (uint64_t)"subtract";
  return argument1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_display_BlendMode_ctor

// @f4 0x142246cf0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_CapsStyle_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_display_CapsStyle_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_display_CapsStyle_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_display_CapsStyle_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_CapsStyle_ctor

// @f4 0x142246d20
namespace ns_Scaleform_GFx_AS3_Classes_fl_display_CapsStyle_ctor {
extern uint8_t string_258[];
extern uint8_t Scaleform_GFx_AS3_Classes_fl_display_CapsStyle_vftable[];
extern void Scaleform_GFx_AS3_Class_ctor(void);

uint64_t * Scaleform_GFx_AS3_Classes_fl_display_CapsStyle_ctor(uint64_t *argument1)
{
  Scaleform_GFx_AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Classes_fl_display_CapsStyle_vftable);
  argument1[10] = reinterpret_cast<uint64_t>(string_258);
  argument1[0xb] = (uint64_t)"round";
  argument1[0xc] = (uint64_t)"square";
  return argument1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_display_CapsStyle_ctor

// @f4 0x142246d80
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MovieClip_FrameScript_Descr_ctor_AS3_Obj_Display_All {
struct Source_142241fb0;

struct Variant {
    int32_t bits;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
};
void Scaleform_GFx_AS3_Value_AddRefWeakRef(Source_142241fb0*);
void Scaleform_GFx_AS3_Value_AddRefInternal(Source_142241fb0*);

Variant* Scaleform_GFx_AS3_Instances_fl_display_MovieClip_FrameScript_Descr_ctor_AS3_Obj_Display_All(Variant* dest, Variant* src)
{
    dest->bits = src->bits;
    dest->unk08 = src->unk08;
    dest->unk10 = src->unk10;
    dest->unk18 = src->unk18;

    int32_t bitsCopy = src->bits;
    if ((bitsCopy & 0x1f) > 9)
    {
        if ((uint8_t)((uint32_t)bitsCopy >> 9) & 1)
            Scaleform_GFx_AS3_Value_AddRefWeakRef((Source_142241fb0*)src);
        else
            Scaleform_GFx_AS3_Value_AddRefInternal((Source_142241fb0*)src);
    }

    dest->unk20 = src->unk20;
    return dest;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MovieClip_FrameScript_Descr_ctor_AS3_Obj_Display_All

// @f4 0x142246df0
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MovieClip_FrameScript_Descr_ctor_u_int_Scaleform_GFx_AS3_Value {
struct Source_142241fb0;

struct Source_142246df0 {
    uint32_t flags;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct Result {
    uint32_t flags;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t value;
};
void Scaleform_GFx_AS3_Value_AddRefWeakRef(Source_142241fb0*);
void Scaleform_GFx_AS3_Value_AddRefInternal(Source_142241fb0*);

Result* Scaleform_GFx_AS3_Instances_fl_display_MovieClip_FrameScript_Descr_ctor_u_int_Scaleform_GFx_AS3_Value(Result* result, uint32_t value, Source_142246df0* source)
{
    result->flags = source->flags;
    result->unk08 = source->unk08;
    result->unk10 = source->unk10;
    result->unk18 = source->unk18;

    uint32_t flags = source->flags;
    if ((int)(flags & 0x1f) > 9)
    {
        if ((uint8_t)((flags >> 9) & 1))
            Scaleform_GFx_AS3_Value_AddRefWeakRef(reinterpret_cast<Source_142241fb0*>(source));
        else
            Scaleform_GFx_AS3_Value_AddRefInternal(reinterpret_cast<Source_142241fb0*>(source));
    }

    result->value = value;
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MovieClip_FrameScript_Descr_ctor_u_int_Scaleform_GFx_AS3_Value

// @f4 0x142246e70
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_DisplayObject_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_display_DisplayObject_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_display_DisplayObject_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_display_DisplayObject_vftable;
    apArg1->m78 = 0x11;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_DisplayObject_ctor

// @f4 0x142246ea0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_DisplayObject_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_display_DisplayObject_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_display_DisplayObject_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_display_DisplayObject_vftable;
    apArg1->m78 = 0x11;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_DisplayObject_ctor

// @f4 0x142246ed0
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor {
extern const void* Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_vftable[];
extern const void* Scaleform_GFx_AS3_PtrReleaseProxy_328_vftable[];

namespace Scaleform {

struct AllocInfo {
    unsigned int StatId;
};

class MemoryHeap {
public:
    virtual ~MemoryHeap();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void* AllocAutoHeap(const void* thisPtr, size_t size, const AllocInfo* info = 0);
};

class RefCountImplCore {
public:
    volatile int RefCount;

    RefCountImplCore() {
        RefCount = 1;
    }

    virtual ~RefCountImplCore();
};

class RefCountVImpl : public RefCountImplCore {
public:
    void Release();
};

template <class T>
class Ptr {
public:
    T* pObject;

    Ptr() : pObject(0) {}

    Ptr<T>& operator=(T* p) {
        if (pObject)
            pObject->Base.Release();
        pObject = p;
        return *this;
    }
};

namespace GFx {

class DisplayObject;

namespace AS3 {

template <int Stat>
struct PtrReleaseProxy {
    RefCountVImpl Base;
    void* Data;
    size_t Size;
    size_t Capacity;

    PtrReleaseProxy() : Base() {
        *reinterpret_cast<const void**>(&Base) = Scaleform_GFx_AS3_PtrReleaseProxy_328_vftable;
        Data = 0;
        Size = 0;
        Capacity = 0;
    }

    void* operator new(size_t sz, const void* thisPtr);
    void operator delete(void*, const void*) {}
};

template <class T>
class SPtr {
public:
    T* pObject;

    SPtr() : pObject(0) {}
};

namespace InstanceTraits {
class Traits;
}

namespace Instances {

namespace fl_events {
class EventDispatcher {
public:
    const void* pVtable;
    uint64_t f08[10];

protected:
    EventDispatcher(InstanceTraits::Traits& t);
};
}

namespace fl_display {

class LoaderInfo;

class DisplayObjectBase : public fl_events::EventDispatcher {
protected:
    DisplayObjectBase(InstanceTraits::Traits& t) : fl_events::EventDispatcher(t) {
        pVtable = Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_vftable;
    }
};

class DisplayObject : public DisplayObjectBase {
public:
    SPtr<LoaderInfo> pLoaderInfo;
    Ptr<GFx::DisplayObject> pDispObj;
    Ptr<PtrReleaseProxy<328> > pReleaseProxy;

protected:
    DisplayObject(InstanceTraits::Traits& t);
};

} // namespace fl_display
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

template <int Stat>
inline void* Scaleform::GFx::AS3::PtrReleaseProxy<Stat>::operator new(size_t sz, const void* thisPtr) {
    Scaleform::AllocInfo info;
    info.StatId = Stat;
    return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(thisPtr, sz, &info);
}

// src: PC_PDB_2019 0x142246ed0
Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::DisplayObject(
    Scaleform::GFx::AS3::InstanceTraits::Traits& t)
    : DisplayObjectBase(t)
    , pLoaderInfo()
    , pDispObj()
    , pReleaseProxy()
{
    pReleaseProxy = new (this) PtrReleaseProxy<328>();
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor

// @f4 0x142246f80
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_DisplayObjectContainer_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_display_DisplayObjectContainer_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_display_DisplayObjectContainer_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_display_DisplayObjectContainer_vftable;
    apArg1->m78 = 0x18;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_DisplayObjectContainer_ctor

// @f4 0x142246fb0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_DisplayObjectContainer_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_display_DisplayObjectContainer_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_display_DisplayObjectContainer_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_display_DisplayObjectContainer_vftable;
    apArg1->m78 = 0x18;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_DisplayObjectContainer_ctor

// @f4 0x142246fe0
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_ctor {
// src: PC_PDB_2019 0x142246fe0
extern void* Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_vftable;
void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor(void* self, void* traits);

struct DisplayObjectContainer
{
    void* vtable;
    char between[0x68];
    unsigned __int64 field70;
};

DisplayObjectContainer* Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_ctor(DisplayObjectContainer* self, void* traits)
{
    Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor(self, traits);
    void* vtable = &Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_vftable;
    unsigned __int64* field = &self->field70;
    *field = 0;
    self->vtable = vtable;
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_ctor

// @f4 0x142247010
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_FrameLabel_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_display_FrameLabel_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_display_FrameLabel_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_display_FrameLabel_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_FrameLabel_ctor

// @f4 0x142247040
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_FrameLabel_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_display_FrameLabel_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_display_FrameLabel_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_display_FrameLabel_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_FrameLabel_ctor

// @f4 0x142247070
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_FrameLabel_ctor {
// src: PC_PDB_2019 0x142247070

namespace Scaleform { namespace GFx { namespace AS3 {

// The vtable the game's FrameLabel instances carry.
extern "C" const char Scaleform_GFx_AS3_Instances_fl_display_FrameLabel_vftable[];

class Global;
class StringManager;

// A reference counted line of string data; ASString points at one.
class ASStringNode
{
public:
    void*    pVTable;    // 0x00
    void*    unk08;      // 0x08
    void*    unk10;      // 0x10
    unsigned RefCount;   // 0x18

    void AddRef() { ++RefCount; }
};

// The block the string manager keeps its shared strings in.
class StringStorage
{
public:
    char         unk00[0x40];   // 0x00
    ASStringNode EmptyNode;     // 0x40
};

// One counted pointer to string data.
class ASString
{
public:
    ASStringNode* pNode;        // 0x00

    ASString& operator=(ASStringNode* pnode)
    {
        pNode = pnode;
        pnode->AddRef();
        return *this;
    }
};

class StringManager
{
public:
    char              unk000[0x208];   // 0x000
    StringStorage*    pStorage;        // 0x208
};

class Global
{
public:
    void*          unk00;           // 0x00
    void*          unk08;           // 0x08
    StringManager* pStringManager;  // 0x10
};

// Common base of the instance-traits and class-traits objects.
class Traits
{
public:
    char     unk00[0x80];   // 0x00
    Global*  pGlobal;       // 0x80
};

namespace InstanceTraits
{
class Traits : public Scaleform::GFx::AS3::Traits
{
};
}

namespace Instances { namespace fl
{

// Base of every ActionScript instance: reference count, traits and the slots
// each generated class adds after it.
class Object
{
public:
    const void*                vfptr;     // 0x00
    void*                      unk08;     // 0x08
    void*                      unk10;     // 0x10
    void*                      unk18;     // 0x18
    unsigned                   RefCount;  // 0x20
    unsigned                   unk24;     // 0x24
    Scaleform::GFx::AS3::InstanceTraits::Traits* pTraits;   // 0x28
    void*                      unk30;     // 0x30
    void*                      unk38;     // 0x38

protected:
    Object(Scaleform::GFx::AS3::InstanceTraits::Traits& t);
};

}}

namespace Instances { namespace fl_display
{

class FrameLabel : public Scaleform::GFx::AS3::Instances::fl::Object
{
public:
    unsigned long  FrameNumber;   // 0x40
    ASString       FrameName;     // 0x48

protected:
    FrameLabel(Scaleform::GFx::AS3::InstanceTraits::Traits& t);
};

FrameLabel::FrameLabel(Scaleform::GFx::AS3::InstanceTraits::Traits& t)
    : Scaleform::GFx::AS3::Instances::fl::Object(t)
{
    FrameNumber = (unsigned long)-1;
    vfptr = Scaleform_GFx_AS3_Instances_fl_display_FrameLabel_vftable;
    FrameName = &pTraits->pGlobal->pStringManager->pStorage->EmptyNode;
}

}}

} } }
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_FrameLabel_ctor

// @f4 0x1422470d0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_GradientType_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_display_GradientType_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_display_GradientType_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_display_GradientType_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_GradientType_ctor

// @f4 0x142247100
namespace ns_Scaleform_GFx_AS3_Classes_fl_display_GradientType_ctor {
extern uint8_t Scaleform_GFx_AS3_Classes_fl_display_GradientType_vftable[];
extern void Scaleform_GFx_AS3_Class_ctor(void);

uint64_t * Scaleform_GFx_AS3_Classes_fl_display_GradientType_ctor(uint64_t *argument1)
{
  Scaleform_GFx_AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Classes_fl_display_GradientType_vftable);
  argument1[10] = (uint64_t)"linear";
  argument1[0xb] = (uint64_t)"radial";
  return argument1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_display_GradientType_ctor

// @f4 0x142247140
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_Graphics_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_display_Graphics_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_display_Graphics_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_display_Graphics_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_Graphics_ctor

// @f4 0x142247170
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_Graphics_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_display_Graphics_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_display_Graphics_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_display_Graphics_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_Graphics_ctor

// @f4 0x1422471a0
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Graphics_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    void* m40; // +0x40
    void* m48; // +0x48
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_display_Graphics_vftable[];
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(void*);

void* Scaleform_GFx_AS3_Instances_fl_display_Graphics_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_Instances_fl_display_Graphics_vftable;
    apArg1->m40 = 0;
    apArg1->m48 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Graphics_ctor

// @f4 0x1422471d0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_GraphicsPath_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_display_GraphicsPath_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_display_GraphicsPath_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_display_GraphicsPath_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_GraphicsPath_ctor

// @f4 0x142247200
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_GraphicsPath_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_display_GraphicsPath_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_display_GraphicsPath_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_display_GraphicsPath_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_GraphicsPath_ctor

// @f4 0x142247230
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_GraphicsPath_ctor {
extern "C" char Scaleform_GFx_AS3_Instances_fl_display_GraphicsPath_vftable;
extern "C" char string_2480;

struct ResultObject {
    uint8_t unk00[0x18];
    uint32_t refCount;
};

struct TypeC {
    uint8_t unk00[0x208];
    void* unk208;
};

struct TypeB {
    uint8_t unk00[0x10];
    TypeC* unk10;
};

struct TypeA {
    uint8_t unk00[0x80];
    TypeB* unk80;
};

struct Object {
    const void* vtable;
    uint8_t unk08[0x28 - 0x08];
    TypeA* unk28;
    uint8_t unk30[0x40 - 0x30];
    void* unk40;
    void* unk48;
    ResultObject* result;
};

extern "C" void Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(void* object);
extern "C" ResultObject* Scaleform_GFx_ASStringManager_CreateStringNode_char(void* arg, const char* name);

Object* Scaleform_GFx_AS3_Instances_fl_display_GraphicsPath_ctor(Object* object)
{
    Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(object);
    object->vtable = &Scaleform_GFx_AS3_Instances_fl_display_GraphicsPath_vftable;
    object->unk40 = 0;
    object->unk48 = 0;

    void* arg = object->unk28->unk80->unk10->unk208;
    ResultObject* result = Scaleform_GFx_ASStringManager_CreateStringNode_char(arg, &string_2480);
    object->result = result;
    ++result->refCount;
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_GraphicsPath_ctor

// @f4 0x142247290
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_GraphicsPathCommand_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_display_GraphicsPathCommand_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_display_GraphicsPathCommand_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_display_GraphicsPathCommand_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_GraphicsPathCommand_ctor

// @f4 0x1422472c0
namespace ns_Scaleform_GFx_AS3_Classes_fl_display_GraphicsPathCommand_ctor {
extern uint8_t Scaleform_GFx_AS3_Classes_fl_display_GraphicsPathCommand_vftable[];
extern void Scaleform_GFx_AS3_Class_ctor(void);

uint64_t * Scaleform_GFx_AS3_Classes_fl_display_GraphicsPathCommand_ctor(uint64_t *argument1)
{
  Scaleform_GFx_AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Classes_fl_display_GraphicsPathCommand_vftable);
  *(uint32_t *)(argument1 + 10) = 6;
  *(uint32_t *)((int64_t)argument1 + 0x54) = 3;
  *(uint32_t *)(argument1 + 0xb) = 2;
  *(uint64_t *)((int64_t)argument1 + 0x5c) = 1;
  *(uint32_t *)((int64_t)argument1 + 100) = 5;
  *(uint32_t *)(argument1 + 0xd) = 4;
  return argument1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_display_GraphicsPathCommand_ctor

// @f4 0x142247310
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_GraphicsPathWinding_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_display_GraphicsPathWinding_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_display_GraphicsPathWinding_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_display_GraphicsPathWinding_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_GraphicsPathWinding_ctor

// @f4 0x142247340
namespace ns_Scaleform_GFx_AS3_Classes_fl_display_GraphicsPathWinding_ctor {
extern uint8_t Scaleform_GFx_AS3_Classes_fl_display_GraphicsPathWinding_vftable[];
extern void Scaleform_GFx_AS3_Class_ctor(void);

uint64_t * Scaleform_GFx_AS3_Classes_fl_display_GraphicsPathWinding_ctor(uint64_t *argument1)
{
  Scaleform_GFx_AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Classes_fl_display_GraphicsPathWinding_vftable);
  argument1[10] = (uint64_t)"evenOdd";
  argument1[0xb] = (uint64_t)"nonZero";
  return argument1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_display_GraphicsPathWinding_ctor

// @f4 0x142247380
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_IBitmapDrawable_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_display_IBitmapDrawable_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_display_IBitmapDrawable_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_display_IBitmapDrawable_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_IBitmapDrawable_ctor

// @f4 0x1422473b0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_IGraphicsData_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_display_IGraphicsData_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_display_IGraphicsData_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_display_IGraphicsData_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_IGraphicsData_ctor

// @f4 0x1422473e0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_IGraphicsPath_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_display_IGraphicsPath_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_display_IGraphicsPath_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_display_IGraphicsPath_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_IGraphicsPath_ctor

// @f4 0x142247410
namespace ns_Scaleform_GFx_ImageResource_ctor_AS3_Obj_Display_All {
// src: PC_PDB_2019 0x142247410
// Scaleform::GFx::ImageResource::ImageResource(Render::ImageBase* pimage, Resource::ResourceUse use)
// (Scaleform/GFx/GFx_ImageResource.cpp): an image resource whose delegate image forwards to the wrapped image;
// an image source is kept as the source, a plain image as the image.

extern const void* const Scaleform_GFx_Resource_vftable[];   // Scaleform::GFx::Resource vtable
extern const void* const Scaleform_GFx_ImageResource_vftable[];   // Scaleform::GFx::ImageResource vtable
extern const void* const Scaleform_GFx_ImageResource_ImageDelegate_vftable[];   // Scaleform::GFx::ImageResource::ImageDelegate vtable

namespace Scaleform
{
    // src: Scaleform SDK (AtomicInt: a volatile value)
    template <class T>
    class AtomicInt
    {
    public:
        // Reads the previous value (kept for its volatile access), then stores the new one.
        void Store_Release(T val)
        {
            T old = Value;
            old = Value;
            Value = val;
        }

        volatile T Value;
    };

    // src: Scaleform SDK (AtomicPtr: a volatile pointer)
    template <class T>
    class AtomicPtr
    {
    public:
        AtomicPtr() { Store_Release(0); }

        // Stores the pointer, then reads it back.
        void Store_Release(T* val)
        {
            Value = val;
            T* check = Value;
        }

        T* volatile Value;
    };

    // src: Scaleform SDK (RefCountImplCore)
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;   // 08
    };

namespace Render
{
    // src: Scaleform SDK (Render::ImageBase)
    class ImageBase : public RefCountImplCore
    {
    public:
        enum ImageType
        {
            Type_Image = 0
        };

        virtual int GetFormat() const;
        virtual int GetFormatNoConv() const;
        virtual ImageType GetImageType() const;
    };

    class Texture;

    // src: Scaleform SDK (Render::Image, reduced)
    class Image : public ImageBase
    {
    public:
        Image() : pUpdateSync(0), pInverseMatrix(0), pMatrix(0) {}
        virtual ~Image();

        AtomicPtr<Texture> pTexture;   // 10
        void* pUpdateSync;          // 18
        void* pInverseMatrix;       // 20
        void* pMatrix;              // 28
    };

    class ImageSource;
}

namespace GFx
{
    // src: Scaleform SDK (ResourceKey)
    class ResourceKey
    {
    public:
        ResourceKey();

        void* pKeyInterface;   // 00
        void* hKeyData;        // 08
    };

    // src: Scaleform SDK (Resource: ref count and owning library)
    class Resource
    {
    public:
        enum ResourceUse
        {
            Use_None = 0,
            Use_Bitmap = 1
        };

        // The derived class passes its vtable: the base one is in place while the count is set.
        Resource(const void* const* pvtable)
        {
            vfptr = Scaleform_GFx_Resource_vftable;
            RefCount.Store_Release(1);
            pLib = 0;
            vfptr = pvtable;
        }

        const void* const* vfptr;   // 00
        AtomicInt<int> RefCount;    // 08
        void* pLib;                 // 10
    };

    // src: Scaleform SDK (ImageResource)
    class ImageResource : public Resource
    {
    public:
        // src: Scaleform SDK (ImageResource::ImageDelegate)
        class ImageDelegate : public Render::Image
        {
        public:
            ImageDelegate()
            {
                *reinterpret_cast<const void* const**>(this) = Scaleform_GFx_ImageResource_ImageDelegate_vftable;
            }
        };

        ImageResource(Render::ImageBase* pimage, ResourceUse use) throw();

        void SetImage(Render::Image* pimage);
        void SetImageSource(Render::ImageSource* pimage);

        Render::ImageBase* pImage;   // 18
        ImageDelegate Delegate;      // 20
        ResourceKey Key;             // 50
        ResourceUse UseType;         // 60
    };

    ImageResource::ImageResource(Render::ImageBase* pimage, ResourceUse use) throw()
        : Resource(Scaleform_GFx_ImageResource_vftable), pImage(0), UseType(use)
    {
        if (pimage) {
            if (pimage->GetImageType() != Render::ImageBase::Type_Image)
                SetImageSource((Render::ImageSource*)pimage);
            else
                SetImage((Render::Image*)pimage);
        }
    }
}
}
}   // namespace ns_Scaleform_GFx_ImageResource_ctor_AS3_Obj_Display_All

// @f4 0x1422474f0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_InteractiveObject_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_display_InteractiveObject_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_display_InteractiveObject_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_display_InteractiveObject_vftable;
    apArg1->m78 = 0x12;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_InteractiveObject_ctor

// @f4 0x142247520
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_InteractiveObject_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_display_InteractiveObject_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_display_InteractiveObject_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_display_InteractiveObject_vftable;
    apArg1->m78 = 0x12;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_InteractiveObject_ctor

// @f4 0x142247550
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_ctor {
extern uint8_t Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_vftable[];
extern void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor(void);

uint64_t * Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_ctor(uint64_t *argument1)
{
  Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor();
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_vftable);
  argument1[0xe] = 0;
  return argument1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_ctor

// @f4 0x142247580
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_InterpolationMethod_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_display_InterpolationMethod_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_display_InterpolationMethod_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_display_InterpolationMethod_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_InterpolationMethod_ctor

// @f4 0x1422475b0
namespace ns_Scaleform_GFx_AS3_Classes_fl_display_InterpolationMethod_ctor {
extern uint8_t string_2479[];
extern uint8_t Scaleform_GFx_AS3_Classes_fl_display_InterpolationMethod_vftable[];
extern void Scaleform_GFx_AS3_Class_ctor(void);

uint64_t * Scaleform_GFx_AS3_Classes_fl_display_InterpolationMethod_ctor(uint64_t *argument1)
{
  Scaleform_GFx_AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Classes_fl_display_InterpolationMethod_vftable);
  argument1[10] = (uint64_t)"linearRGB";
  argument1[0xb] = reinterpret_cast<uint64_t>(string_2479);
  return argument1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_display_InterpolationMethod_ctor

// @f4 0x1422475f0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_JointStyle_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_display_JointStyle_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_display_JointStyle_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_display_JointStyle_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_JointStyle_ctor

// @f4 0x142247620
namespace ns_Scaleform_GFx_AS3_Classes_fl_display_JointStyle_ctor {
extern uint8_t Scaleform_GFx_AS3_Classes_fl_display_JointStyle_vftable[];
extern void Scaleform_GFx_AS3_Class_ctor(void);

uint64_t * Scaleform_GFx_AS3_Classes_fl_display_JointStyle_ctor(uint64_t *argument1)
{
  Scaleform_GFx_AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Classes_fl_display_JointStyle_vftable);
  argument1[10] = (uint64_t)"bevel";
  argument1[0xb] = (uint64_t)"miter";
  argument1[0xc] = (uint64_t)"round";
  return argument1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_display_JointStyle_ctor

// @f4 0x142247670
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_LineScaleMode_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_display_LineScaleMode_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_display_LineScaleMode_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_display_LineScaleMode_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_LineScaleMode_ctor

// @f4 0x1422476a0
namespace ns_Scaleform_GFx_AS3_Classes_fl_display_LineScaleMode_ctor {
extern uint8_t string_258[];
extern uint8_t Scaleform_GFx_AS3_Classes_fl_display_LineScaleMode_vftable[];
extern void Scaleform_GFx_AS3_Class_ctor(void);

uint64_t * Scaleform_GFx_AS3_Classes_fl_display_LineScaleMode_ctor(uint64_t *argument1)
{
  Scaleform_GFx_AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Classes_fl_display_LineScaleMode_vftable);
  argument1[10] = (uint64_t)"horizontal";
  argument1[0xb] = reinterpret_cast<uint64_t>(string_258);
  argument1[0xc] = (uint64_t)"normal";
  argument1[0xd] = (uint64_t)"vertical";
  return argument1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_display_LineScaleMode_ctor

// @f4 0x1422476f0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_Loader_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_display_Loader_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_display_Loader_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_display_Loader_vftable;
    apArg1->m78 = 0x1c;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_Loader_ctor

// @f4 0x142247720
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_Loader_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_display_Loader_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_display_Loader_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_display_Loader_vftable;
    apArg1->m78 = 0x1c;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_Loader_ctor

// @f4 0x142247750
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Loader_ctor {
struct ConstructedObject;
void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor(ConstructedObject*);

extern const char Scaleform_GFx_AS3_Instances_fl_display_Loader_vftable;

struct Object;

struct VtableSlot {
    const void* value;
};

struct Object {
    const void* vtable;
    uint8_t unk08[0x70 - 0x08];
    uint64_t unk70;
    uint64_t unk78;
};

Object* Scaleform_GFx_AS3_Instances_fl_display_Loader_ctor(Object* object)
{
    Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor((ConstructedObject*)object);
    uint64_t zero = 0;
    const void** vtableSlot = &object->vtable;
    object->unk70 = zero;
    *vtableSlot = &Scaleform_GFx_AS3_Instances_fl_display_Loader_vftable;
    object->unk78 = zero;
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Loader_ctor

// @f4 0x142247780
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_LoaderInfo_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_display_LoaderInfo_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_display_LoaderInfo_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_display_LoaderInfo_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_LoaderInfo_ctor

// @f4 0x1422477b0
namespace ns_Scaleform_GFx_AS3_Classes_fl_display_LoaderInfo_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_Classes_fl_display_LoaderInfo_vftable[];
void Scaleform_GFx_AS3_Class_ctor(void*);

void* Scaleform_GFx_AS3_Classes_fl_display_LoaderInfo_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_Class_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_Classes_fl_display_LoaderInfo_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_display_LoaderInfo_ctor

// @f4 0x1422477e0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_LoaderInfo_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_display_LoaderInfo_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_display_LoaderInfo_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_display_LoaderInfo_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_LoaderInfo_ctor

// @f4 0x142247810
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_ctor {
extern const char Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_vftable;

void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ctor();

void* Scaleform_GFx_AS3_VM_GetFrameAppDomain(void* arg);

struct Object
{
    const char* vtable;
    char unk08[0x20];
    void* unk28;
    char unk30[0x28];
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
};

struct Nested
{
    char unk00[0x20];
    uint32_t flags;
};

Object* Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_ctor(Object* self)
{
    Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ctor();

    self->vtable = &Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_vftable;
    self->unk58 = 0;
    self->unk60 = 0;
    self->unk68 = 0;

    void* ptr = *(void**)((char*)self->unk28 + 0x80);
    Nested* nested = (Nested*)Scaleform_GFx_AS3_VM_GetFrameAppDomain(ptr);
    self->unk70 = nested;

    if (nested != 0) {
        uint32_t flags = nested->flags;
        ++flags;
        flags &= 0x8fbfffff;
        nested->flags = flags;
    }

    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_ctor

// @f4 0x142247870
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_MorphShape_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_display_MorphShape_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_display_MorphShape_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_display_MorphShape_vftable;
    apArg1->m78 = 0x14;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_MorphShape_ctor

// @f4 0x1422478a0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_MorphShape_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_display_MorphShape_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_display_MorphShape_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_display_MorphShape_vftable;
    apArg1->m78 = 0x14;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_MorphShape_ctor

// @f4 0x1422478d0
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MorphShape_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_display_MorphShape_vftable[];
void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor(void*);

void* Scaleform_GFx_AS3_Instances_fl_display_MorphShape_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_Instances_fl_display_MorphShape_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MorphShape_ctor

// @f4 0x142247900
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_MovieClip_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_display_MovieClip_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_display_MovieClip_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_display_MovieClip_vftable;
    apArg1->m78 = 0x1a;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_MovieClip_ctor

// @f4 0x142247930
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_MovieClip_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_display_MovieClip_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_display_MovieClip_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_display_MovieClip_vftable;
    apArg1->m78 = 0x1a;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_MovieClip_ctor

// @f4 0x142247960
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MovieClip_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    bool pad8[0x68];
    void* m70; // +0x70
    void* m78; // +0x78
    void* m80; // +0x80
    int m88; // +0x88
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_display_MovieClip_vftable[];
void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor(void*);

void* Scaleform_GFx_AS3_Instances_fl_display_MovieClip_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor(apArg1);
    apArg1->m70 = 0;
    apArg1->m78 = 0;
    (&apArg1->m0)[0] = Scaleform_GFx_AS3_Instances_fl_display_MovieClip_vftable;
    (&apArg1->m80)[0] = 0;
    (&apArg1->m88)[0] = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MovieClip_ctor

// @f4 0x1422479a0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_PixelSnapping_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_display_PixelSnapping_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_display_PixelSnapping_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_display_PixelSnapping_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_PixelSnapping_ctor

// @f4 0x1422479d0
namespace ns_Scaleform_GFx_AS3_Classes_fl_display_PixelSnapping_ctor {
extern uint8_t string_375[];
extern uint8_t string_2515[];
extern uint8_t Scaleform_GFx_AS3_Classes_fl_display_PixelSnapping_vftable[];
extern void Scaleform_GFx_AS3_Class_ctor(void);

uint64_t * Scaleform_GFx_AS3_Classes_fl_display_PixelSnapping_ctor(uint64_t *argument1)
{
  Scaleform_GFx_AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Classes_fl_display_PixelSnapping_vftable);
  argument1[10] = reinterpret_cast<uint64_t>(string_2515);
  argument1[0xb] = reinterpret_cast<uint64_t>(string_375);
  argument1[0xc] = (uint64_t)"never";
  return argument1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_display_PixelSnapping_ctor

// @f4 0x142247a20
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_SWFVersion_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_display_SWFVersion_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_display_SWFVersion_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_display_SWFVersion_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_SWFVersion_ctor

// @f4 0x142247a50
namespace ns_Scaleform_GFx_AS3_Classes_fl_display_SWFVersion_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    int m50; // +0x50
    int m54; // +0x54
    int m58; // +0x58
    int m5c; // +0x5c
    int m60; // +0x60
    int m64; // +0x64
    int m68; // +0x68
    int m6c; // +0x6c
    int m70; // +0x70
};

extern unsigned char Scaleform_GFx_AS3_Classes_fl_display_SWFVersion_vftable[];
void Scaleform_GFx_AS3_Class_ctor(void*);

void* Scaleform_GFx_AS3_Classes_fl_display_SWFVersion_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_Class_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_Classes_fl_display_SWFVersion_vftable;
    apArg1->m50 = 1;
    apArg1->m54 = 2;
    apArg1->m58 = 3;
    apArg1->m5c = 4;
    apArg1->m60 = 5;
    apArg1->m64 = 6;
    apArg1->m68 = 7;
    apArg1->m6c = 8;
    apArg1->m70 = 9;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_display_SWFVersion_ctor

// @f4 0x142247ab0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_Scene_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_display_Scene_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_display_Scene_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_display_Scene_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_Scene_ctor

// @f4 0x142247ae0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_Scene_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_display_Scene_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_display_Scene_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_display_Scene_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_Scene_ctor

// @f4 0x142247b10
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Scene_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    void* m40; // +0x40
    void* m48; // +0x48
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_display_Scene_vftable[];
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(void*);

void* Scaleform_GFx_AS3_Instances_fl_display_Scene_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_Instances_fl_display_Scene_vftable;
    apArg1->m40 = 0;
    apArg1->m48 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Scene_ctor

// @f4 0x142247b40
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_Shader_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_display_Shader_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_display_Shader_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_display_Shader_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_Shader_ctor

// @f4 0x142247b70
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_ShaderData_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_display_ShaderData_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_display_ShaderData_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_display_ShaderData_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_ShaderData_ctor

// @f4 0x142247ba0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_Shape_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_display_Shape_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_display_Shape_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_display_Shape_vftable;
    apArg1->m78 = 0x11;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_Shape_ctor

// @f4 0x142247bd0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_Shape_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_display_Shape_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_display_Shape_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_display_Shape_vftable;
    apArg1->m78 = 0x11;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_Shape_ctor

// @f4 0x142247c00
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Shape_ctor {
extern uint8_t Scaleform_GFx_AS3_Instances_fl_display_Shape_vftable[];
extern void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor(void);

uint64_t * Scaleform_GFx_AS3_Instances_fl_display_Shape_ctor(uint64_t *argument1)
{
  Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor();
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Instances_fl_display_Shape_vftable);
  argument1[0xe] = 0;
  return argument1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Shape_ctor

// @f4 0x142247c30
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_SimpleButton_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_display_SimpleButton_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_display_SimpleButton_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_display_SimpleButton_vftable;
    apArg1->m78 = 0x17;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_SimpleButton_ctor

// @f4 0x142247c60
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_SimpleButton_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_display_SimpleButton_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_display_SimpleButton_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_display_SimpleButton_vftable;
    apArg1->m78 = 0x17;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_SimpleButton_ctor

// @f4 0x142247c90
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_ctor {
struct Object;

struct Object
{
    void* __restrict m0; // +0x0
    char pad8[0x68];
    void* m70; // +0x70
    void* __restrict m78; // +0x78
    void* __restrict m80; // +0x80
    void* m88; // +0x88
    void* m90; // +0x90
};

extern bool Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_vftable[];
void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor(void*);

void* Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor(apArg1);
    apArg1->m70 = 0;
    (&apArg1->m0)[0] = Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_vftable;
    apArg1->m78 = 0;
    (&apArg1->m80)[0] = 0;
    apArg1->m88 = 0;
    (&apArg1->m90)[0] = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_ctor

// @f4 0x142247cd0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_SpreadMethod_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_display_SpreadMethod_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_display_SpreadMethod_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_display_SpreadMethod_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_SpreadMethod_ctor

// @f4 0x142247d00
namespace ns_Scaleform_GFx_AS3_Classes_fl_display_SpreadMethod_ctor {
extern uint8_t string_1556[];
extern uint8_t Scaleform_GFx_AS3_Classes_fl_display_SpreadMethod_vftable[];
extern void Scaleform_GFx_AS3_Class_ctor(void);

uint64_t * Scaleform_GFx_AS3_Classes_fl_display_SpreadMethod_ctor(uint64_t *argument1)
{
  Scaleform_GFx_AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Classes_fl_display_SpreadMethod_vftable);
  argument1[10] = reinterpret_cast<uint64_t>(string_1556);
  argument1[0xb] = (uint64_t)"reflect";
  argument1[0xc] = (uint64_t)"repeat";
  return argument1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_display_SpreadMethod_ctor

// @f4 0x142247d50
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_Sprite_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_display_Sprite_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_display_Sprite_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_display_Sprite_vftable;
    apArg1->m78 = 0x19;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_Sprite_ctor

// @f4 0x142247d80
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_Sprite_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_display_Sprite_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_display_Sprite_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_display_Sprite_vftable;
    apArg1->m78 = 0x19;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_Sprite_ctor

// @f4 0x142247db0
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Sprite_ctor {
struct ConstructedObject;
void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor(ConstructedObject*);

extern const char Scaleform_GFx_AS3_Instances_fl_display_Sprite_vftable;

struct Object;

struct VtableSlot {
    const void* value;
};

struct Object {
    const void* vtable;
    uint8_t unk08[0x70 - 0x08];
    uint64_t unk70;
    uint64_t unk78;
};

Object* Scaleform_GFx_AS3_Instances_fl_display_Sprite_ctor(Object* object)
{
    Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor((ConstructedObject*)object);
    uint64_t zero = 0;
    const void** vtableSlot = &object->vtable;
    object->unk70 = zero;
    *vtableSlot = &Scaleform_GFx_AS3_Instances_fl_display_Sprite_vftable;
    object->unk78 = zero;
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Sprite_ctor

// @f4 0x142247de0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_Stage_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_display_Stage_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_display_Stage_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_display_Stage_vftable;
    apArg1->m78 = 0x1b;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_Stage_ctor

// @f4 0x142247e10
namespace ns_Scaleform_GFx_AS3_Classes_fl_display_Stage_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_Classes_fl_display_Stage_vftable[];
void Scaleform_GFx_AS3_Class_ctor(void*);

void* Scaleform_GFx_AS3_Classes_fl_display_Stage_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_Class_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_Classes_fl_display_Stage_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_display_Stage_ctor

// @f4 0x142247e40
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_Stage_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_display_Stage_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_display_Stage_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_display_Stage_vftable;
    apArg1->m78 = 0x1b;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_Stage_ctor
