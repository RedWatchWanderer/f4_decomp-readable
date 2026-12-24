// Functions of Scaleform/gfx/as3/obj/events/as3_obj_events_touchevent in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <cstdint>

// @f4 0x14220b850
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All {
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
struct VM_14220b850 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_176;

struct UnboxArg {
    VM_14220b850* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(VM_14220b850& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14220b850
void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All(
    const void*,
    VM_14220b850& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_176.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_176.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All

// @f4 0x14220be00
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_3 {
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

namespace Instances { namespace fl_events {
class KeyboardEvent : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::KeyboardEvent::*Scaleform_GFx_AS3_ThunkFunc1_Method_144)(Value& result, unsigned long a0);

// src: PC_PDB_2019 0x14220be00
template <>
void ThunkFunc1<Instances::fl_events::KeyboardEvent, 11, const Value, unsigned long>::Func(const ThunkInfo& ti, VM& vm,
    const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_events::KeyboardEvent* obj = static_cast<Instances::fl_events::KeyboardEvent*>(_this.GetObject());
    UnboxArgV1<unsigned long> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*Scaleform_GFx_AS3_ThunkFunc1_Method_144)(args.Result, args.a0);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_3

// @f4 0x14220bee0
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_4 {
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
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_part_34;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_188)(uint64_t target, void* context, uint32_t flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_2(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(buffer);
    if (condition->unknown0a8 == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_188(target + Scaleform_GFx_AS3_ThunkFunc1_Method_part_34, context, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_4

// @f4 0x14220bf40
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_5 {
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
struct VM_14220bf40 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_121;

struct UnboxArg {
    VM_14220bf40* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(VM_14220bf40& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14220bf40
void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_3(
    const void*,
    VM_14220bf40& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_121.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_121.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_5

// @f4 0x14220bfd0
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Events_All_11 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_part_58;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_263)(uint64_t, void*, Object*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Events_All_2(int32_t first, void* second, Object* object, void* value)
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_263(Scaleform_GFx_AS3_ThunkFunc0_Method_part_58 + object->unknown010, value, object, value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Events_All_11

// @f4 0x14220bff0
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_6 {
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
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_part_11;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_129)(uint64_t target, void* context, uint32_t flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_4(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(buffer);
    if (condition->unknown0a8 == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_129(target + Scaleform_GFx_AS3_ThunkFunc1_Method_part_11, context, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_6

// @f4 0x14220c250
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_7 {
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
struct VM_14220c250 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_177;

struct UnboxArg {
    VM_14220c250* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(VM_14220c250& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14220c250
void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_5(
    const void*,
    VM_14220c250& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_177.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_177.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_7

// @f4 0x14220c3c0
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_8 {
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
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_part_22;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_156)(uint64_t target, void* context, uint32_t flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_6(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(buffer);
    if (condition->unknown0a8 == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_156(target + Scaleform_GFx_AS3_ThunkFunc1_Method_part_22, context, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_8

// @f4 0x14220c9b0
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_9 {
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

namespace Instances { namespace fl_events {
class KeyboardEvent : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::KeyboardEvent::*Scaleform_GFx_AS3_ThunkFunc1_Method_145)(Value& result, unsigned long a0);

// src: PC_PDB_2019 0x14220c9b0
template <>
void ThunkFunc1<Instances::fl_events::KeyboardEvent, 13, const Value, unsigned long>::Func(const ThunkInfo& ti, VM& vm,
    const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_events::KeyboardEvent* obj = static_cast<Instances::fl_events::KeyboardEvent*>(_this.GetObject());
    UnboxArgV1<unsigned long> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*Scaleform_GFx_AS3_ThunkFunc1_Method_145)(args.Result, args.a0);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_9

// @f4 0x14220ca90
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_10 {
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
struct VM_14220ca90 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_189;

struct UnboxArg {
    VM_14220ca90* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(VM_14220ca90& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14220ca90
void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_7(
    const void*,
    VM_14220ca90& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_189.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_189.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_10

// @f4 0x14220cb20
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_11 {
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
struct VM_14220cb20 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_122;

struct UnboxArg {
    VM_14220cb20* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(VM_14220cb20& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14220cb20
void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_8(
    const void*,
    VM_14220cb20& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_122.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_122.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_11

// @f4 0x14220cbb0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_Event_MakeClassTraits {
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
    // Slots preceding the allocation overload used by Traits.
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
extern const ClassInfo Scaleform_GFx_AS3_fl_events_EventCI;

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
extern "C" void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(InstanceTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_events_Event_vftable[];
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_events_Event_vftable[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_events
{
class Event : public Traits
{
public:
    Event(VM& vm, const ClassInfo& info)
    {
        Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this, vm, info);
        VirtualTable = Scaleform_GFx_AS3_InstanceTraits_fl_events_Event_vftable;
    }

private:
    char TraitState[0xe8];
};
}
}

namespace ClassTraits
{
namespace fl_events
{
class Event;
}
}

namespace Classes
{
namespace fl_events
{
class Event
{
    friend class ClassTraits::fl_events::Event;

private:
    __declspec(nothrow) explicit Event(ClassTraits::Traits& traits);

    uint64_t ClassState[0x30];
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

namespace fl_events
{
class Event : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    Event(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = Scaleform_GFx_AS3_ClassTraits_fl_events_Event_vftable;
    }

    char TraitState[0xc8];
};

// src: PC_PDB_2019 0x14220cbb0
Pickable<Traits> Event::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(Event), 0)) Event(vm, Scaleform_GFx_AS3_fl_events_EventCI));
    Pickable<InstanceTraits::Traits> instanceTraits(
        new (heap->Alloc(sizeof(InstanceTraits::fl_events::Event), 0)) InstanceTraits::fl_events::Event(vm, Scaleform_GFx_AS3_fl_events_EventCI));
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(Classes::fl_events::Event), 0)) Classes::fl_events::Event(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_Event_MakeClassTraits

// @f4 0x14220cc90
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_PressAndTapGestureEvent_MakeClassTraits {
// src: PC_PDB_2019 0x14220cc90 (twin 0x14220cc90)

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

struct VM_14220cc90 {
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
    void* vftable;
    uint64_t f0[9];
    void* name;
};

struct Pickable {
    Traits* p;
    Pickable(Traits* q) : p(q) {}
    Pickable(const Pickable& o) : p(o.p) {}
};

extern "C" void* Scaleform_GFx_AS3_fl_events_PressAndTapGestureEventCI;
extern "C" void* Scaleform_GFx_AS3_ClassTraits_fl_events_PressAndTapGestureEvent_vftable;
extern "C" void* Scaleform_GFx_AS3_InstanceTraits_fl_events_PressAndTapGestureEvent_vftable;
extern "C" void* Scaleform_GFx_AS3_Classes_fl_events_PressAndTapGestureEvent_vftable;
extern "C" void* string_2513;
extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(Traits* t, VM_14220cc90* vm, void* ci);
extern "C" void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(InstTraits* t, VM_14220cc90* vm, void* ci);
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(Traits* t, InstTraits* it);
extern "C" void Scaleform_GFx_AS3_Class_ctor(Ctor* c, Traits* t);

Pickable Scaleform_GFx_AS3_ClassTraits_fl_events_PressAndTapGestureEvent_MakeClassTraits(VM_14220cc90& vm) {
    Heap* heap = vm.MHeap;
    Traits* mem = static_cast<Traits*>(heap->Alloc(0xd0, 0));
    Pickable result(mem ? (Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(mem, &vm, &Scaleform_GFx_AS3_fl_events_PressAndTapGestureEventCI), mem->vftable = &Scaleform_GFx_AS3_ClassTraits_fl_events_PressAndTapGestureEvent_vftable, mem) : nullptr);
    InstTraits* mem2 = static_cast<InstTraits*>(heap->Alloc(0xf0, 0));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(result.p, mem2 ? (Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(mem2, &vm, &Scaleform_GFx_AS3_fl_events_PressAndTapGestureEventCI), mem2->vftable = &Scaleform_GFx_AS3_InstanceTraits_fl_events_PressAndTapGestureEvent_vftable, mem2) : nullptr);
    Ctor* mem3 = static_cast<Ctor*>(heap->Alloc(0x58, 0));
    if (mem3) {
        Scaleform_GFx_AS3_Class_ctor(mem3, result.p);
        mem3->vftable = &Scaleform_GFx_AS3_Classes_fl_events_PressAndTapGestureEvent_vftable;
        mem3->name = &string_2513;
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_PressAndTapGestureEvent_MakeClassTraits

// @f4 0x14220d590
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_14 {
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
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_part_15;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_146)(uint64_t target, void* context, uint32_t flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_9(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(buffer);
    if (condition->unknown0a8 == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_146(target + Scaleform_GFx_AS3_ThunkFunc1_Method_part_15, context, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_14

// @f4 0x14220d660
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_15 {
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
struct VM_14220d660 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_190;

struct UnboxArg {
    VM_14220d660* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(VM_14220d660& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14220d660
void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_10(
    const void*,
    VM_14220d660& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_190.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_190.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_15

// @f4 0x14220dd10
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_IOErrorEvent_MakeClassTraits {
// src: PC_PDB_2019 0x14220cc90 (twin 0x14220dd10)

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

struct VM_14220dd10 {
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
    void* vftable;
    uint64_t f0[9];
    void* name;
};

struct Pickable {
    Traits* p;
    Pickable(Traits* q) : p(q) {}
    Pickable(const Pickable& o) : p(o.p) {}
};

extern "C" void* Scaleform_GFx_AS3_fl_events_IOErrorEventCI;
extern "C" void* Scaleform_GFx_AS3_ClassTraits_fl_events_IOErrorEvent_vftable;
extern "C" void* Scaleform_GFx_AS3_InstanceTraits_fl_events_IOErrorEvent_vftable;
extern "C" void* Scaleform_GFx_AS3_Classes_fl_events_IOErrorEvent_vftable;
extern "C" void* string_2506;
extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(Traits* t, VM_14220dd10* vm, void* ci);
extern "C" void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(InstTraits* t, VM_14220dd10* vm, void* ci);
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(Traits* t, InstTraits* it);
extern "C" void Scaleform_GFx_AS3_Class_ctor(Ctor* c, Traits* t);

Pickable Scaleform_GFx_AS3_ClassTraits_fl_events_IOErrorEvent_MakeClassTraits(VM_14220dd10& vm) {
    Heap* heap = vm.MHeap;
    Traits* mem = static_cast<Traits*>(heap->Alloc(0xd0, 0));
    Pickable result(mem ? (Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(mem, &vm, &Scaleform_GFx_AS3_fl_events_IOErrorEventCI), mem->vftable = &Scaleform_GFx_AS3_ClassTraits_fl_events_IOErrorEvent_vftable, mem) : nullptr);
    InstTraits* mem2 = static_cast<InstTraits*>(heap->Alloc(0xf0, 0));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(result.p, mem2 ? (Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(mem2, &vm, &Scaleform_GFx_AS3_fl_events_IOErrorEventCI), mem2->vftable = &Scaleform_GFx_AS3_InstanceTraits_fl_events_IOErrorEvent_vftable, mem2) : nullptr);
    Ctor* mem3 = static_cast<Ctor*>(heap->Alloc(0x58, 0));
    if (mem3) {
        Scaleform_GFx_AS3_Class_ctor(mem3, result.p);
        mem3->vftable = &Scaleform_GFx_AS3_Classes_fl_events_IOErrorEvent_vftable;
        mem3->name = &string_2506;
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_IOErrorEvent_MakeClassTraits

// @f4 0x14220de00
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Events_All_42 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_part_50;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_233)(uint64_t, void*, Object*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Events_All_5(int32_t first, void* second, Object* object, void* value)
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_233(Scaleform_GFx_AS3_ThunkFunc0_Method_part_50 + object->unknown010, value, object, value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Events_All_42

// @f4 0x14220e050
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Events_All {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_part_55;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_72)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Events_All(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_72(Scaleform_GFx_AS3_ThunkFunc2_Method_part_55 + object->unknown010, third, fourth, fifth);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_AS3_Obj_Events_All

// @f4 0x14220e070
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Events_All_45 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_part_48;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_217)(uint64_t, void*, Object*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Events_All_6(int32_t first, void* second, Object* object, void* value)
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_217(Scaleform_GFx_AS3_ThunkFunc0_Method_part_48 + object->unknown010, value, object, value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Events_All_45

// @f4 0x14220e100
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_IMEEvent_MakeClassTraits {
// src: PC_PDB_2019 0x14220cc90 (twin 0x14220e100)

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

struct VM_14220e100 {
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
    void* vftable;
    uint64_t f0[9];
    void* name;
};

struct Pickable {
    Traits* p;
    Pickable(Traits* q) : p(q) {}
    Pickable(const Pickable& o) : p(o.p) {}
};

extern "C" void* Scaleform_GFx_AS3_fl_events_IMEEventCI;
extern "C" void* Scaleform_GFx_AS3_ClassTraits_fl_events_IMEEvent_vftable;
extern "C" void* Scaleform_GFx_AS3_InstanceTraits_fl_events_IMEEvent_vftable;
extern "C" void* Scaleform_GFx_AS3_Classes_fl_events_IMEEvent_vftable;
extern "C" void* string_2509;
extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(Traits* t, VM_14220e100* vm, void* ci);
extern "C" void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(InstTraits* t, VM_14220e100* vm, void* ci);
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(Traits* t, InstTraits* it);
extern "C" void Scaleform_GFx_AS3_Class_ctor(Ctor* c, Traits* t);

Pickable Scaleform_GFx_AS3_ClassTraits_fl_events_IMEEvent_MakeClassTraits(VM_14220e100& vm) {
    Heap* heap = vm.MHeap;
    Traits* mem = static_cast<Traits*>(heap->Alloc(0xd0, 0));
    Pickable result(mem ? (Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(mem, &vm, &Scaleform_GFx_AS3_fl_events_IMEEventCI), mem->vftable = &Scaleform_GFx_AS3_ClassTraits_fl_events_IMEEvent_vftable, mem) : nullptr);
    InstTraits* mem2 = static_cast<InstTraits*>(heap->Alloc(0xf0, 0));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(result.p, mem2 ? (Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(mem2, &vm, &Scaleform_GFx_AS3_fl_events_IMEEventCI), mem2->vftable = &Scaleform_GFx_AS3_InstanceTraits_fl_events_IMEEvent_vftable, mem2) : nullptr);
    Ctor* mem3 = static_cast<Ctor*>(heap->Alloc(0x58, 0));
    if (mem3) {
        Scaleform_GFx_AS3_Class_ctor(mem3, result.p);
        mem3->vftable = &Scaleform_GFx_AS3_Classes_fl_events_IMEEvent_vftable;
        mem3->name = &string_2509;
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_IMEEvent_MakeClassTraits

// @f4 0x14220e360
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_17 {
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

namespace Instances { namespace fl_events {
class TouchEvent : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::TouchEvent::*Scaleform_GFx_AS3_ThunkFunc1_Method_191)(Value& result, long a0);

// src: PC_PDB_2019 0x14220e360
template <>
void ThunkFunc1<Instances::fl_events::TouchEvent, 29, const Value, long>::Func(const ThunkInfo& ti, VM& vm,
    const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_events::TouchEvent* obj = static_cast<Instances::fl_events::TouchEvent*>(_this.GetObject());
    UnboxArgV1<long> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*Scaleform_GFx_AS3_ThunkFunc1_Method_191)(args.Result, args.a0);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_17

// @f4 0x14220e3d0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_SecurityErrorEvent_MakeClassTraits {
// src: PC_PDB_2019 0x14220cc90 (twin 0x14220e3d0)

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

struct VM_14220e3d0 {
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
    void* vftable;
    uint64_t f0[9];
    void* name;
};

struct Pickable {
    Traits* p;
    Pickable(Traits* q) : p(q) {}
    Pickable(const Pickable& o) : p(o.p) {}
};

extern "C" void* Scaleform_GFx_AS3_fl_events_SecurityErrorEventCI;
extern "C" void* Scaleform_GFx_AS3_ClassTraits_fl_events_SecurityErrorEvent_vftable;
extern "C" void* Scaleform_GFx_AS3_InstanceTraits_fl_events_ErrorEvent_vftable;
extern "C" void* Scaleform_GFx_AS3_Classes_fl_events_SecurityErrorEvent_vftable;
extern "C" void* string_2510;
extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(Traits* t, VM_14220e3d0* vm, void* ci);
extern "C" void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(InstTraits* t, VM_14220e3d0* vm, void* ci);
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(Traits* t, InstTraits* it);
extern "C" void Scaleform_GFx_AS3_Class_ctor(Ctor* c, Traits* t);

Pickable Scaleform_GFx_AS3_ClassTraits_fl_events_SecurityErrorEvent_MakeClassTraits(VM_14220e3d0& vm) {
    Heap* heap = vm.MHeap;
    Traits* mem = static_cast<Traits*>(heap->Alloc(0xd0, 0));
    Pickable result(mem ? (Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(mem, &vm, &Scaleform_GFx_AS3_fl_events_SecurityErrorEventCI), mem->vftable = &Scaleform_GFx_AS3_ClassTraits_fl_events_SecurityErrorEvent_vftable, mem) : nullptr);
    InstTraits* mem2 = static_cast<InstTraits*>(heap->Alloc(0xf0, 0));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(result.p, mem2 ? (Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(mem2, &vm, &Scaleform_GFx_AS3_fl_events_SecurityErrorEventCI), mem2->vftable = &Scaleform_GFx_AS3_InstanceTraits_fl_events_ErrorEvent_vftable, mem2) : nullptr);
    Ctor* mem3 = static_cast<Ctor*>(heap->Alloc(0x58, 0));
    if (mem3) {
        Scaleform_GFx_AS3_Class_ctor(mem3, result.p);
        mem3->vftable = &Scaleform_GFx_AS3_Classes_fl_events_SecurityErrorEvent_vftable;
        mem3->name = &string_2510;
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_SecurityErrorEvent_MakeClassTraits

// @f4 0x14220e4c0
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Events_All_48 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_part_40;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_182)(uint64_t, void*, Object*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Events_All_8(int32_t first, void* second, Object* object, void* value)
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_182(Scaleform_GFx_AS3_ThunkFunc0_Method_part_40 + object->unknown010, value, object, value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Events_All_48

// @f4 0x14220e590
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Events_All_50 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_part_41;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_183)(uint64_t, void*, Object*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Events_All_9(int32_t first, void* second, Object* object, void* value)
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_183(Scaleform_GFx_AS3_ThunkFunc0_Method_part_41 + object->unknown010, value, object, value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Events_All_50

// @f4 0x14220e5b0
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Events_All_51 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
struct ThunkInfo;
class VM;
class Value;
template <class C, int M, class R> struct ThunkFunc0;
template <class T> class SPtr;
namespace Instances {
namespace fl_events {
class IMEEvent;
class Event;
}
}
}
}
}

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

// Garbage-collected object: the low bits of RefCount are the reference count. // src: PDB 1.10.155
struct GcObject
{
    char pad00[0x20];
    volatile unsigned int RefCount; // +0x20
};

// Storage the method thunk writes its result into. // src: PDB 1.10.155
struct UnboxArgV0
{
    AS3VM* Vm;        // +0x00
    AS3Value* Result; // +0x08
    GcObject* r;      // +0x10
};

extern "C" {
extern void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(AS3Value* result, GcObject* object); // src: PDB 1.10.155 Value::AssignUnsafe
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(GcObject* object); // src: PDB 1.10.155 RefCountBaseGC<328>::ReleaseInternal

extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_202)(void* instance, GcObject** outObject); // src: PDB 1.10.155
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_part_45; // src: PDB 1.10.155
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <>
struct ThunkFunc0<Instances::fl_events::IMEEvent, 0, SPtr<Instances::fl_events::Event> >
{
    static void Func(const ThunkInfo& formal, VM& vm, const Value& obj, Value& result,
                     unsigned int argc, const Value* argv); // src: PC_PDB_2019 0x14220e5b0
};
}
}
}

void Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::IMEEvent, 0,
     Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> >::Func(
     const ThunkInfo& formal, VM& vm, const Value& obj, Value& result,
     unsigned int argc, const Value* argv)
{
    UnboxArgV0 args;
    args.Vm = (AS3VM*)&vm;
    args.Result = (AS3Value*)&result;
    args.r = nullptr;

    Scaleform_GFx_AS3_ThunkFunc0_Method_202((char*)((const AS3Value*)&obj)->pObject + Scaleform_GFx_AS3_ThunkFunc0_Method_part_45, &args.r);

    if (!args.Vm->HandleException)
    {
        AS3Value* out = args.Result;
        GcObject* pObject = args.r;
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
    }

    GcObject* pStored = args.r;
    if (pStored != nullptr && ((uintptr_t)pStored & 1) == 0)
    {
        unsigned int refCount = pStored->RefCount;
        if ((refCount & 0x3FFFFF) != 0)
        {
            pStored->RefCount = refCount - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(pStored);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Events_All_51

// @f4 0x14220e780
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_HTTPStatusEvent_MakeClassTraits {
namespace Scaleform { namespace GFx { namespace AS3 {

class MemoryHeap_20e780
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
    MemoryHeap_20e780* MHeap;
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
extern "C" void Scaleform_GFx_AS3_Class_ctor(void* cls, void* classTraits) throw();
extern const ClassInfo Scaleform_GFx_AS3_fl_events_HTTPStatusEventCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_events_HTTPStatusEvent_vftable[];
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_events_Event_vftable[];
extern const void* const Scaleform_GFx_AS3_Classes_fl_events_HTTPStatusEvent_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_events {
class HTTPStatusEvent
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap_20e780* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap_20e780*) throw() {}
    HTTPStatusEvent(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_events_HTTPStatusEvent_vftable;
    }
    static Pickable<HTTPStatusEvent> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_events {
class HTTPStatusEvent
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap_20e780* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap_20e780*) throw() {}
    HTTPStatusEvent(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_InstanceTraits_fl_events_Event_vftable;
    }
};
}}

namespace Classes { namespace fl_events {
class HTTPStatusEvent
{
public:
    const void* const* vtable;
    char pad08[0x48];
    const char* httpResponseStatus;
    const char* httpStatus;

    static void* operator new(size_t size, MemoryHeap_20e780* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap_20e780*) throw() {}
    HTTPStatusEvent(ClassTraits::fl_events::HTTPStatusEvent& traits)
    {
        Scaleform_GFx_AS3_Class_ctor(this, &traits);
        vtable = Scaleform_GFx_AS3_Classes_fl_events_HTTPStatusEvent_vftable;
        httpResponseStatus = "httpResponseStatus";
        httpStatus = "httpStatus";
    }
};
}}

}}}

// src: PC_PDB_2019 0x14220e780
Pickable<ClassTraits::fl_events::HTTPStatusEvent> ClassTraits::fl_events::HTTPStatusEvent::MakeClassTraits(VM& vm)
{
    MemoryHeap_20e780* mh = vm.MHeap;
    Pickable<HTTPStatusEvent> ctr(new (mh) HTTPStatusEvent(vm, Scaleform_GFx_AS3_fl_events_HTTPStatusEventCI));
    Pickable<InstanceTraits::fl_events::HTTPStatusEvent> itr(new (mh) InstanceTraits::fl_events::HTTPStatusEvent(vm, Scaleform_GFx_AS3_fl_events_HTTPStatusEventCI));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    new (mh) Classes::fl_events::HTTPStatusEvent(*ctr.pV);
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_HTTPStatusEvent_MakeClassTraits

// @f4 0x14220e880
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Events_All_54 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_part_42;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_184)(uint64_t, void*, Object*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Events_All_10(int32_t first, void* second, Object* object, void* value)
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_184(Scaleform_GFx_AS3_ThunkFunc0_Method_part_42 + object->unknown010, value, object, value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Events_All_54

// @f4 0x14220e910
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Events_All_56 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_part_59;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_295)(uint64_t, void*, Object*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Events_All_11(int32_t first, void* second, Object* object, void* value)
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_295(Scaleform_GFx_AS3_ThunkFunc0_Method_part_59 + object->unknown010, value, object, value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Events_All_56

// @f4 0x14220ea10
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Events_All_59 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_part_56;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_250)(uint64_t, void*, Object*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Events_All_12(int32_t first, void* second, Object* object, void* value)
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_250(Scaleform_GFx_AS3_ThunkFunc0_Method_part_56 + object->unknown010, value, object, value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_AS3_Obj_Events_All_59

// @f4 0x14220eaa0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_AsyncErrorEvent_MakeClassTraits {
// src: PC_PDB_2019 0x14220cc90 (twin 0x14220eaa0)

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

struct VM_14220eaa0 {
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
    void* vftable;
    uint64_t f0[9];
    void* name;
};

struct Pickable {
    Traits* p;
    Pickable(Traits* q) : p(q) {}
    Pickable(const Pickable& o) : p(o.p) {}
};

extern "C" void* Scaleform_GFx_AS3_fl_events_AsyncErrorEventCI;
extern "C" void* Scaleform_GFx_AS3_ClassTraits_fl_events_AsyncErrorEvent_vftable;
extern "C" void* Scaleform_GFx_AS3_InstanceTraits_fl_events_AsyncErrorEvent_vftable;
extern "C" void* Scaleform_GFx_AS3_Classes_fl_events_AsyncErrorEvent_vftable;
extern "C" void* string_2502;
extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(Traits* t, VM_14220eaa0* vm, void* ci);
extern "C" void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(InstTraits* t, VM_14220eaa0* vm, void* ci);
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(Traits* t, InstTraits* it);
extern "C" void Scaleform_GFx_AS3_Class_ctor(Ctor* c, Traits* t);

Pickable Scaleform_GFx_AS3_ClassTraits_fl_events_AsyncErrorEvent_MakeClassTraits(VM_14220eaa0& vm) {
    Heap* heap = vm.MHeap;
    Traits* mem = static_cast<Traits*>(heap->Alloc(0xd0, 0));
    Pickable result(mem ? (Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(mem, &vm, &Scaleform_GFx_AS3_fl_events_AsyncErrorEventCI), mem->vftable = &Scaleform_GFx_AS3_ClassTraits_fl_events_AsyncErrorEvent_vftable, mem) : nullptr);
    InstTraits* mem2 = static_cast<InstTraits*>(heap->Alloc(0xf0, 0));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(result.p, mem2 ? (Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(mem2, &vm, &Scaleform_GFx_AS3_fl_events_AsyncErrorEventCI), mem2->vftable = &Scaleform_GFx_AS3_InstanceTraits_fl_events_AsyncErrorEvent_vftable, mem2) : nullptr);
    Ctor* mem3 = static_cast<Ctor*>(heap->Alloc(0x58, 0));
    if (mem3) {
        Scaleform_GFx_AS3_Class_ctor(mem3, result.p);
        mem3->vftable = &Scaleform_GFx_AS3_Classes_fl_events_AsyncErrorEvent_vftable;
        mem3->name = &string_2502;
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_AsyncErrorEvent_MakeClassTraits

// @f4 0x14220eb90
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_ActivityEvent_MakeClassTraits {
// src: PC_PDB_2019 0x14220cc90 (twin 0x14220eb90)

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

struct VM_14220eb90 {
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
    void* vftable;
    uint64_t f0[9];
    void* name;
};

struct Pickable {
    Traits* p;
    Pickable(Traits* q) : p(q) {}
    Pickable(const Pickable& o) : p(o.p) {}
};

extern "C" void* Scaleform_GFx_AS3_fl_events_ActivityEventCI;
extern "C" void* Scaleform_GFx_AS3_ClassTraits_fl_events_ActivityEvent_vftable;
extern "C" void* Scaleform_GFx_AS3_InstanceTraits_fl_events_Event_vftable;
extern "C" void* Scaleform_GFx_AS3_Classes_fl_events_ActivityEvent_vftable;
extern "C" void* string_2501;
extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(Traits* t, VM_14220eb90* vm, void* ci);
extern "C" void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(InstTraits* t, VM_14220eb90* vm, void* ci);
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(Traits* t, InstTraits* it);
extern "C" void Scaleform_GFx_AS3_Class_ctor(Ctor* c, Traits* t);

Pickable Scaleform_GFx_AS3_ClassTraits_fl_events_ActivityEvent_MakeClassTraits(VM_14220eb90& vm) {
    Heap* heap = vm.MHeap;
    Traits* mem = static_cast<Traits*>(heap->Alloc(0xd0, 0));
    Pickable result(mem ? (Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(mem, &vm, &Scaleform_GFx_AS3_fl_events_ActivityEventCI), mem->vftable = &Scaleform_GFx_AS3_ClassTraits_fl_events_ActivityEvent_vftable, mem) : nullptr);
    InstTraits* mem2 = static_cast<InstTraits*>(heap->Alloc(0xf0, 0));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(result.p, mem2 ? (Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(mem2, &vm, &Scaleform_GFx_AS3_fl_events_ActivityEventCI), mem2->vftable = &Scaleform_GFx_AS3_InstanceTraits_fl_events_Event_vftable, mem2) : nullptr);
    Ctor* mem3 = static_cast<Ctor*>(heap->Alloc(0x58, 0));
    if (mem3) {
        Scaleform_GFx_AS3_Class_ctor(mem3, result.p);
        mem3->vftable = &Scaleform_GFx_AS3_Classes_fl_events_ActivityEvent_vftable;
        mem3->name = &string_2501;
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_ActivityEvent_MakeClassTraits

// @f4 0x14220ec80
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_AccelerometerEvent_MakeClassTraits {
// src: PC_PDB_2019 0x14220cc90 (twin 0x14220ec80)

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

struct VM_14220ec80 {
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
    void* vftable;
    uint64_t f0[9];
    void* name;
};

struct Pickable {
    Traits* p;
    Pickable(Traits* q) : p(q) {}
    Pickable(const Pickable& o) : p(o.p) {}
};

extern "C" void* Scaleform_GFx_AS3_fl_events_AccelerometerEventCI;
extern "C" void* Scaleform_GFx_AS3_ClassTraits_fl_events_AccelerometerEvent_vftable;
extern "C" void* Scaleform_GFx_AS3_InstanceTraits_fl_events_AccelerometerEvent_vftable;
extern "C" void* Scaleform_GFx_AS3_Classes_fl_events_AccelerometerEvent_vftable;
extern "C" void* string_2415;
extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(Traits* t, VM_14220ec80* vm, void* ci);
extern "C" void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(InstTraits* t, VM_14220ec80* vm, void* ci);
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(Traits* t, InstTraits* it);
extern "C" void Scaleform_GFx_AS3_Class_ctor(Ctor* c, Traits* t);

Pickable Scaleform_GFx_AS3_ClassTraits_fl_events_AccelerometerEvent_MakeClassTraits(VM_14220ec80& vm) {
    Heap* heap = vm.MHeap;
    Traits* mem = static_cast<Traits*>(heap->Alloc(0xd0, 0));
    Pickable result(mem ? (Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(mem, &vm, &Scaleform_GFx_AS3_fl_events_AccelerometerEventCI), mem->vftable = &Scaleform_GFx_AS3_ClassTraits_fl_events_AccelerometerEvent_vftable, mem) : nullptr);
    InstTraits* mem2 = static_cast<InstTraits*>(heap->Alloc(0xf0, 0));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(result.p, mem2 ? (Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(mem2, &vm, &Scaleform_GFx_AS3_fl_events_AccelerometerEventCI), mem2->vftable = &Scaleform_GFx_AS3_InstanceTraits_fl_events_AccelerometerEvent_vftable, mem2) : nullptr);
    Ctor* mem3 = static_cast<Ctor*>(heap->Alloc(0x58, 0));
    if (mem3) {
        Scaleform_GFx_AS3_Class_ctor(mem3, result.p);
        mem3->vftable = &Scaleform_GFx_AS3_Classes_fl_events_AccelerometerEvent_vftable;
        mem3->name = &string_2415;
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_AccelerometerEvent_MakeClassTraits

// @f4 0x14220eee0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_NetStatusEvent_MakeClassTraits {
// src: PC_PDB_2019 0x14220cc90 (twin 0x14220eee0)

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

struct VM_14220eee0 {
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
    void* vftable;
    uint64_t f0[9];
    void* name;
};

struct Pickable {
    Traits* p;
    Pickable(Traits* q) : p(q) {}
    Pickable(const Pickable& o) : p(o.p) {}
};

extern "C" void* Scaleform_GFx_AS3_fl_events_NetStatusEventCI;
extern "C" void* Scaleform_GFx_AS3_ClassTraits_fl_events_NetStatusEvent_vftable;
extern "C" void* Scaleform_GFx_AS3_InstanceTraits_fl_events_NetStatusEvent_vftable;
extern "C" void* Scaleform_GFx_AS3_Classes_fl_events_NetStatusEvent_vftable;
extern "C" void* string_2508;
extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(Traits* t, VM_14220eee0* vm, void* ci);
extern "C" void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(InstTraits* t, VM_14220eee0* vm, void* ci);
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(Traits* t, InstTraits* it);
extern "C" void Scaleform_GFx_AS3_Class_ctor(Ctor* c, Traits* t);

Pickable Scaleform_GFx_AS3_ClassTraits_fl_events_NetStatusEvent_MakeClassTraits(VM_14220eee0& vm) {
    Heap* heap = vm.MHeap;
    Traits* mem = static_cast<Traits*>(heap->Alloc(0xd0, 0));
    Pickable result(mem ? (Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(mem, &vm, &Scaleform_GFx_AS3_fl_events_NetStatusEventCI), mem->vftable = &Scaleform_GFx_AS3_ClassTraits_fl_events_NetStatusEvent_vftable, mem) : nullptr);
    InstTraits* mem2 = static_cast<InstTraits*>(heap->Alloc(0xf0, 0));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(result.p, mem2 ? (Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(mem2, &vm, &Scaleform_GFx_AS3_fl_events_NetStatusEventCI), mem2->vftable = &Scaleform_GFx_AS3_InstanceTraits_fl_events_NetStatusEvent_vftable, mem2) : nullptr);
    Ctor* mem3 = static_cast<Ctor*>(heap->Alloc(0x58, 0));
    if (mem3) {
        Scaleform_GFx_AS3_Class_ctor(mem3, result.p);
        mem3->vftable = &Scaleform_GFx_AS3_Classes_fl_events_NetStatusEvent_vftable;
        mem3->name = &string_2508;
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_NetStatusEvent_MakeClassTraits

// @f4 0x14220f040
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_KeyboardEvent_MakeClassTraits {
// src: PC_PDB_2019 0x14220f040 (declaration types; members are read and written at byte offsets)

extern uint8_t string_2412[];
extern uint8_t string_2413[];
extern uint8_t Scaleform_GFx_AS3_fl_events_KeyboardEventCI[];
extern uint8_t Scaleform_GFx_AS3_InstanceTraits_fl_events_KeyboardEvent_vftable[];
extern uint8_t Scaleform_GFx_AS3_ClassTraits_fl_events_KeyboardEvent_vftable[];
extern uint8_t Scaleform_GFx_AS3_Classes_fl_events_KeyboardEvent_vftable[];
void Scaleform_GFx_AS3_Class_ctor(uint8_t*, uint8_t*);
void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(uint64_t, uint64_t);
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(uint64_t, uint8_t*, uint8_t*);
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(uint64_t, uint8_t*, uint8_t*);

uint8_t* Scaleform_GFx_AS3_ClassTraits_fl_events_KeyboardEvent_MakeClassTraits(uint8_t* a0, uint8_t* a1)
{
    uint64_t v0;
    uint8_t* v1;
    uint64_t v2;
    uint8_t* v3;
    uint64_t v4;
    uint8_t* v5;
    uint64_t t0;
    uint64_t t1;
    uint64_t r2;
    uint8_t* t3;
    uint64_t t4;
    uint64_t r5;
    uint8_t* t6;
    uint64_t t7;
    uint64_t r8;
    uint8_t* t9;
    t0 = *(uint64_t*)(a1 + 0x30);
    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0);
    r2 = ((uint64_t (*)(uint64_t, uint32_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)t1 + 0x50))(t0, 0xd0, 0);
    t3 = *(uint8_t**)((uint8_t*)(uint8_t*)t1 + 0x50);
    if ((r2 != (uint64_t)0)) {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(r2, a1, Scaleform_GFx_AS3_fl_events_KeyboardEventCI);
        *(uint64_t*)((uint8_t*)(uint8_t*)r2) = (uint64_t)Scaleform_GFx_AS3_ClassTraits_fl_events_KeyboardEvent_vftable;
        v0 = r2;
        v1 = Scaleform_GFx_AS3_ClassTraits_fl_events_KeyboardEvent_vftable;
    } else {
        v0 = 0;
        v1 = 0;
    }
    t4 = *(uint64_t*)((uint8_t*)(uint8_t*)t0);
    *(uint64_t*)(a0) = v0;
    r5 = ((uint64_t (*)(uint64_t, uint32_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)t4 + 0x50))(t0, 0xf0, 0);
    t6 = *(uint8_t**)((uint8_t*)(uint8_t*)t4 + 0x50);
    if ((r5 != (uint64_t)0)) {
        Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(r5, a1, Scaleform_GFx_AS3_fl_events_KeyboardEventCI);
        *(uint64_t*)((uint8_t*)(uint8_t*)r5) = (uint64_t)Scaleform_GFx_AS3_InstanceTraits_fl_events_KeyboardEvent_vftable;
        v2 = r5;
        v3 = Scaleform_GFx_AS3_InstanceTraits_fl_events_KeyboardEvent_vftable;
    } else {
        v2 = 0;
        v3 = 0;
    }
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(*(uint64_t*)(a0), v2);
    t7 = *(uint64_t*)((uint8_t*)(uint8_t*)t0);
    r8 = ((uint64_t (*)(uint64_t, uint32_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)t7 + 0x50))(t0, (0 + 0x60), 0);
    t9 = *(uint8_t**)((uint8_t*)(uint8_t*)t7 + 0x50);
    if ((r8 != (uint64_t)0)) {
        Scaleform_GFx_AS3_Class_ctor((uint8_t*)r8, (uint8_t*)*(uint64_t*)(a0));
        *(uint64_t*)((uint8_t*)(uint8_t*)r8) = (uint64_t)Scaleform_GFx_AS3_Classes_fl_events_KeyboardEvent_vftable;
        *(uint64_t*)((uint8_t*)(uint8_t*)r8 + 0x50) = (uint64_t)string_2412;
        *(uint64_t*)((uint8_t*)(uint8_t*)r8 + 0x58) = (uint64_t)string_2413;
        v4 = r8;
        v5 = string_2413;
    } else {
        v4 = (uint64_t)0;
        v5 = 0;
    }
    return a0;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_KeyboardEvent_MakeClassTraits

// @f4 0x14220f140
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_19 {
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
struct VM_14220f140 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_171;

struct UnboxArg {
    VM_14220f140* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(VM_14220f140& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14220f140
void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_12(
    const void*,
    VM_14220f140& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_171.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_171.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_19

// @f4 0x14220f3b0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_FullScreenEvent_MakeClassTraits {
// src: PC_PDB_2019 0x14220cc90 (twin 0x14220f3b0)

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

struct VM_14220f3b0 {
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
    void* vftable;
    uint64_t f0[9];
    void* name;
};

struct Pickable {
    Traits* p;
    Pickable(Traits* q) : p(q) {}
    Pickable(const Pickable& o) : p(o.p) {}
};

extern "C" void* Scaleform_GFx_AS3_fl_events_FullScreenEventCI;
extern "C" void* Scaleform_GFx_AS3_ClassTraits_fl_events_FullScreenEvent_vftable;
extern "C" void* Scaleform_GFx_AS3_InstanceTraits_fl_events_Event_vftable;
extern "C" void* Scaleform_GFx_AS3_Classes_fl_events_FullScreenEvent_vftable;
extern "C" void* string_2500;
extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(Traits* t, VM_14220f3b0* vm, void* ci);
extern "C" void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(InstTraits* t, VM_14220f3b0* vm, void* ci);
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(Traits* t, InstTraits* it);
extern "C" void Scaleform_GFx_AS3_Class_ctor(Ctor* c, Traits* t);

Pickable Scaleform_GFx_AS3_ClassTraits_fl_events_FullScreenEvent_MakeClassTraits(VM_14220f3b0& vm) {
    Heap* heap = vm.MHeap;
    Traits* mem = static_cast<Traits*>(heap->Alloc(0xd0, 0));
    Pickable result(mem ? (Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(mem, &vm, &Scaleform_GFx_AS3_fl_events_FullScreenEventCI), mem->vftable = &Scaleform_GFx_AS3_ClassTraits_fl_events_FullScreenEvent_vftable, mem) : nullptr);
    InstTraits* mem2 = static_cast<InstTraits*>(heap->Alloc(0xf0, 0));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(result.p, mem2 ? (Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(mem2, &vm, &Scaleform_GFx_AS3_fl_events_FullScreenEventCI), mem2->vftable = &Scaleform_GFx_AS3_InstanceTraits_fl_events_Event_vftable, mem2) : nullptr);
    Ctor* mem3 = static_cast<Ctor*>(heap->Alloc(0x58, 0));
    if (mem3) {
        Scaleform_GFx_AS3_Class_ctor(mem3, result.p);
        mem3->vftable = &Scaleform_GFx_AS3_Classes_fl_events_FullScreenEvent_vftable;
        mem3->name = &string_2500;
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_FullScreenEvent_MakeClassTraits

// @f4 0x14220f4a0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_StageOrientationEvent_MakeClassTraits {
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
extern const ClassInfo Scaleform_GFx_AS3_fl_events_StageOrientationEventCI;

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
extern "C" void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(InstanceTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_events_StageOrientationEvent_vftable[];
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_events_StageOrientationEvent_vftable[];
extern const void* const Scaleform_GFx_AS3_Classes_fl_events_StageOrientationEvent_vftable[];

class Class
{
public:
    __declspec(nothrow) explicit Class(ClassTraits::Traits& traits);

protected:
    const void* VirtualTable;
    char ClassState[0x48];
};

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_events
{
class StageOrientationEvent : public Traits
{
public:
    StageOrientationEvent(VM& vm, const ClassInfo& info)
    {
        Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this, vm, info);
        VirtualTable = Scaleform_GFx_AS3_InstanceTraits_fl_events_StageOrientationEvent_vftable;
    }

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

namespace fl_events
{
class StageOrientationEvent : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    StageOrientationEvent(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = Scaleform_GFx_AS3_ClassTraits_fl_events_StageOrientationEvent_vftable;
    }

    char TraitState[0xc8];
};
}
}

namespace
{
class StageOrientationEventClass : public Class
{
public:
    __declspec(nothrow) explicit StageOrientationEventClass(ClassTraits::Traits& traits) : Class(traits)
    {
        VirtualTable = Scaleform_GFx_AS3_Classes_fl_events_StageOrientationEvent_vftable;
        changeEvent = "orientationChange";
        changingEvent = "orientationChanging";
    }

private:
    const char* changeEvent;
    const char* changingEvent;
};
}

namespace ClassTraits
{
namespace fl_events
{
// src: PC_PDB_2019 0x14220f4a0
Pickable<Traits> StageOrientationEvent::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(StageOrientationEvent), 0)) StageOrientationEvent(vm, Scaleform_GFx_AS3_fl_events_StageOrientationEventCI));
    Pickable<InstanceTraits::Traits> instanceTraits(
        new (heap->Alloc(sizeof(InstanceTraits::fl_events::StageOrientationEvent), 0)) InstanceTraits::fl_events::StageOrientationEvent(vm, Scaleform_GFx_AS3_fl_events_StageOrientationEventCI));
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(StageOrientationEventClass), 0)) StageOrientationEventClass(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_StageOrientationEvent_MakeClassTraits

// @f4 0x14220f750
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_22 {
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
struct VM_14220f750 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_172;

struct UnboxArg {
    VM_14220f750* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(VM_14220f750& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14220f750
void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_15(
    const void*,
    VM_14220f750& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_172.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_172.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_22

// @f4 0x14220f9e0
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_23 {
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
struct VM_14220f9e0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_173;

struct UnboxArg {
    VM_14220f9e0* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(VM_14220f9e0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14220f9e0
void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_16(
    const void*,
    VM_14220f9e0& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_173.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_173.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_23

// @f4 0x14220fb50
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_ContextMenuEvent_MakeClassTraits {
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
extern const ClassInfo Scaleform_GFx_AS3_fl_events_ContextMenuEventCI;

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
extern "C" void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(InstanceTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_events_ContextMenuEvent_vftable[];
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_events_Event_vftable[];
extern const void* const Scaleform_GFx_AS3_Classes_fl_events_ContextMenuEvent_vftable[];

class Class
{
public:
    __declspec(nothrow) explicit Class(ClassTraits::Traits& traits);

protected:
    const void* VirtualTable;
    char ClassState[0x48];
};

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_events
{
class ContextMenuEvent : public Traits
{
public:
    ContextMenuEvent(VM& vm, const ClassInfo& info)
    {
        Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this, vm, info);
        VirtualTable = Scaleform_GFx_AS3_InstanceTraits_fl_events_Event_vftable;
    }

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

namespace fl_events
{
class ContextMenuEvent : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    ContextMenuEvent(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = Scaleform_GFx_AS3_ClassTraits_fl_events_ContextMenuEvent_vftable;
    }

    char TraitState[0xc8];
};
}
}

namespace
{
class ContextMenuEventClass : public Class
{
public:
    __declspec(nothrow) explicit ContextMenuEventClass(ClassTraits::Traits& traits) : Class(traits)
    {
        VirtualTable = Scaleform_GFx_AS3_Classes_fl_events_ContextMenuEvent_vftable;
        changeEvent = "menuItemSelect";
        changingEvent = "menuSelect";
    }

private:
    const char* changeEvent;
    const char* changingEvent;
};
}

namespace ClassTraits
{
namespace fl_events
{
// src: PC_PDB_2019 0x14220fb50
Pickable<Traits> ContextMenuEvent::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(ContextMenuEvent), 0)) ContextMenuEvent(vm, Scaleform_GFx_AS3_fl_events_ContextMenuEventCI));
    Pickable<InstanceTraits::Traits> instanceTraits(
        new (heap->Alloc(sizeof(InstanceTraits::fl_events::ContextMenuEvent), 0)) InstanceTraits::fl_events::ContextMenuEvent(vm, Scaleform_GFx_AS3_fl_events_ContextMenuEventCI));
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(ContextMenuEventClass), 0)) ContextMenuEventClass(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_ContextMenuEvent_MakeClassTraits

// @f4 0x14220fc50
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_GestureEvent_MakeClassTraits {
// src: PC_PDB_2019 0x14220cc90 (twin 0x14220fc50)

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

struct VM_14220fc50 {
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
    void* vftable;
    uint64_t f0[9];
    void* name;
};

struct Pickable {
    Traits* p;
    Pickable(Traits* q) : p(q) {}
    Pickable(const Pickable& o) : p(o.p) {}
};

extern "C" void* Scaleform_GFx_AS3_fl_events_GestureEventCI;
extern "C" void* Scaleform_GFx_AS3_ClassTraits_fl_events_GestureEvent_vftable;
extern "C" void* Scaleform_GFx_AS3_InstanceTraits_fl_events_GestureEvent_vftable;
extern "C" void* Scaleform_GFx_AS3_Classes_fl_events_GestureEvent_vftable;
extern "C" void* string_2512;
extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(Traits* t, VM_14220fc50* vm, void* ci);
extern "C" void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(InstTraits* t, VM_14220fc50* vm, void* ci);
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(Traits* t, InstTraits* it);
extern "C" void Scaleform_GFx_AS3_Class_ctor(Ctor* c, Traits* t);

Pickable Scaleform_GFx_AS3_ClassTraits_fl_events_GestureEvent_MakeClassTraits(VM_14220fc50& vm) {
    Heap* heap = vm.MHeap;
    Traits* mem = static_cast<Traits*>(heap->Alloc(0xd0, 0));
    Pickable result(mem ? (Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(mem, &vm, &Scaleform_GFx_AS3_fl_events_GestureEventCI), mem->vftable = &Scaleform_GFx_AS3_ClassTraits_fl_events_GestureEvent_vftable, mem) : nullptr);
    InstTraits* mem2 = static_cast<InstTraits*>(heap->Alloc(0xf0, 0));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(result.p, mem2 ? (Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(mem2, &vm, &Scaleform_GFx_AS3_fl_events_GestureEventCI), mem2->vftable = &Scaleform_GFx_AS3_InstanceTraits_fl_events_GestureEvent_vftable, mem2) : nullptr);
    Ctor* mem3 = static_cast<Ctor*>(heap->Alloc(0x58, 0));
    if (mem3) {
        Scaleform_GFx_AS3_Class_ctor(mem3, result.p);
        mem3->vftable = &Scaleform_GFx_AS3_Classes_fl_events_GestureEvent_vftable;
        mem3->name = &string_2512;
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_GestureEvent_MakeClassTraits

// @f4 0x14220fdb0
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_24 {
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
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_part_28;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_178)(uint64_t target, void* context, uint32_t flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_17(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(buffer);
    if (condition->unknown0a8 == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_178(target + Scaleform_GFx_AS3_ThunkFunc1_Method_part_28, context, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_24

// @f4 0x14220fef0
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_25 {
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
struct VM_14220fef0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_174;

struct UnboxArg {
    VM_14220fef0* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(VM_14220fef0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14220fef0
void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_18(
    const void*,
    VM_14220fef0& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_174.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_174.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_25

// @f4 0x142210110
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_26 {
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
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_part_23;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_163)(uint64_t target, void* context, uint32_t flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_19(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(buffer);
    if (condition->unknown0a8 == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_163(target + Scaleform_GFx_AS3_ThunkFunc1_Method_part_23, context, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_26

// @f4 0x142210250
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_27 {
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
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_part_29;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_179)(uint64_t target, void* context, uint32_t flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_20(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(buffer);
    if (condition->unknown0a8 == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_179(target + Scaleform_GFx_AS3_ThunkFunc1_Method_part_29, context, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_27

// @f4 0x1422102b0
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_28 {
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
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_part_16;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_147)(uint64_t target, void* context, uint32_t flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_21(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(buffer);
    if (condition->unknown0a8 == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_147(target + Scaleform_GFx_AS3_ThunkFunc1_Method_part_16, context, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_28

// @f4 0x142210380
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_29 {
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
struct VM_142210380 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_175;

struct UnboxArg {
    VM_142210380* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(VM_142210380& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x142210380
void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_22(
    const void*,
    VM_142210380& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_175.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_175.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_29

// @f4 0x1422105a0
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_30 {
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
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_part_24;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_164)(uint64_t target, void* context, uint32_t flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_23(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(buffer);
    if (condition->unknown0a8 == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_164(target + Scaleform_GFx_AS3_ThunkFunc1_Method_part_24, context, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_30

// @f4 0x142210720
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_31 {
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
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_part_30;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_180)(uint64_t target, void* context, uint32_t flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_24(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(buffer);
    if (condition->unknown0a8 == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_180(target + Scaleform_GFx_AS3_ThunkFunc1_Method_part_30, context, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_31

// @f4 0x142210780
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_32 {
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
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_part_17;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_148)(uint64_t target, void* context, uint32_t flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_25(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(buffer);
    if (condition->unknown0a8 == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_148(target + Scaleform_GFx_AS3_ThunkFunc1_Method_part_17, context, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_32

// @f4 0x1422107e0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_DataEvent_MakeClassTraits {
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
extern const ClassInfo Scaleform_GFx_AS3_fl_events_DataEventCI;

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
extern "C" void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(InstanceTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_events_DataEvent_vftable[];
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_events_TextEvent_vftable[];
extern const void* const Scaleform_GFx_AS3_Classes_fl_events_DataEvent_vftable[];

class Class
{
public:
    __declspec(nothrow) explicit Class(ClassTraits::Traits& traits);

protected:
    const void* VirtualTable;
    char ClassState[0x48];
};

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_events
{
class DataEvent : public Traits
{
public:
    DataEvent(VM& vm, const ClassInfo& info)
    {
        Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this, vm, info);
        VirtualTable = Scaleform_GFx_AS3_InstanceTraits_fl_events_TextEvent_vftable;
    }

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

namespace fl_events
{
class DataEvent : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    DataEvent(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = Scaleform_GFx_AS3_ClassTraits_fl_events_DataEvent_vftable;
    }

    char TraitState[0xc8];
};
}
}

namespace
{
class DataEventClass : public Class
{
public:
    __declspec(nothrow) explicit DataEventClass(ClassTraits::Traits& traits) : Class(traits)
    {
        VirtualTable = Scaleform_GFx_AS3_Classes_fl_events_DataEvent_vftable;
        changeEvent = "data";
        changingEvent = "uploadCompleteData";
    }

private:
    const char* changeEvent;
    const char* changingEvent;
};
}

namespace ClassTraits
{
namespace fl_events
{
// src: PC_PDB_2019 0x1422107e0
Pickable<Traits> DataEvent::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(DataEvent), 0)) DataEvent(vm, Scaleform_GFx_AS3_fl_events_DataEventCI));
    Pickable<InstanceTraits::Traits> instanceTraits(
        new (heap->Alloc(sizeof(InstanceTraits::fl_events::DataEvent), 0)) InstanceTraits::fl_events::DataEvent(vm, Scaleform_GFx_AS3_fl_events_DataEventCI));
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(DataEventClass), 0)) DataEventClass(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_DataEvent_MakeClassTraits

// @f4 0x142210a90
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_34 {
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
struct VM_142210a90 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_130;

struct UnboxArg {
    VM_142210a90* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(VM_142210a90& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x142210a90
void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_27(
    const void*,
    VM_142210a90& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_130.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_130.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_34

// @f4 0x142210b20
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_StatusEvent_MakeClassTraits {
// src: PC_PDB_2019 0x14220cc90 (twin 0x142210b20)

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

struct VM_142210b20 {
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
    void* vftable;
    uint64_t f0[9];
    void* name;
};

struct Pickable {
    Traits* p;
    Pickable(Traits* q) : p(q) {}
    Pickable(const Pickable& o) : p(o.p) {}
};

extern "C" void* Scaleform_GFx_AS3_fl_events_StatusEventCI;
extern "C" void* Scaleform_GFx_AS3_ClassTraits_fl_events_StatusEvent_vftable;
extern "C" void* Scaleform_GFx_AS3_InstanceTraits_fl_events_StatusEvent_vftable;
extern "C" void* Scaleform_GFx_AS3_Classes_fl_events_StatusEvent_vftable;
extern "C" void* string_1715;
extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(Traits* t, VM_142210b20* vm, void* ci);
extern "C" void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(InstTraits* t, VM_142210b20* vm, void* ci);
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(Traits* t, InstTraits* it);
extern "C" void Scaleform_GFx_AS3_Class_ctor(Ctor* c, Traits* t);

Pickable Scaleform_GFx_AS3_ClassTraits_fl_events_StatusEvent_MakeClassTraits(VM_142210b20& vm) {
    Heap* heap = vm.MHeap;
    Traits* mem = static_cast<Traits*>(heap->Alloc(0xd0, 0));
    Pickable result(mem ? (Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(mem, &vm, &Scaleform_GFx_AS3_fl_events_StatusEventCI), mem->vftable = &Scaleform_GFx_AS3_ClassTraits_fl_events_StatusEvent_vftable, mem) : nullptr);
    InstTraits* mem2 = static_cast<InstTraits*>(heap->Alloc(0xf0, 0));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(result.p, mem2 ? (Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(mem2, &vm, &Scaleform_GFx_AS3_fl_events_StatusEventCI), mem2->vftable = &Scaleform_GFx_AS3_InstanceTraits_fl_events_StatusEvent_vftable, mem2) : nullptr);
    Ctor* mem3 = static_cast<Ctor*>(heap->Alloc(0x58, 0));
    if (mem3) {
        Scaleform_GFx_AS3_Class_ctor(mem3, result.p);
        mem3->vftable = &Scaleform_GFx_AS3_Classes_fl_events_StatusEvent_vftable;
        mem3->name = &string_1715;
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_StatusEvent_MakeClassTraits

// @f4 0x142210c80
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_ProgressEvent_MakeClassTraits {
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
extern const ClassInfo Scaleform_GFx_AS3_fl_events_ProgressEventCI;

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
extern "C" void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(InstanceTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_events_ProgressEvent_vftable[];
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_events_ProgressEvent_vftable[];
extern const void* const Scaleform_GFx_AS3_Classes_fl_events_ProgressEvent_vftable[];

class Class
{
public:
    __declspec(nothrow) explicit Class(ClassTraits::Traits& traits);

protected:
    const void* VirtualTable;
    char ClassState[0x48];
};

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_events
{
class ProgressEvent : public Traits
{
public:
    ProgressEvent(VM& vm, const ClassInfo& info)
    {
        Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this, vm, info);
        VirtualTable = Scaleform_GFx_AS3_InstanceTraits_fl_events_ProgressEvent_vftable;
    }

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

namespace fl_events
{
class ProgressEvent : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    ProgressEvent(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = Scaleform_GFx_AS3_ClassTraits_fl_events_ProgressEvent_vftable;
    }

    char TraitState[0xc8];
};
}
}

namespace
{
class ProgressEventClass : public Class
{
public:
    __declspec(nothrow) explicit ProgressEventClass(ClassTraits::Traits& traits) : Class(traits)
    {
        VirtualTable = Scaleform_GFx_AS3_Classes_fl_events_ProgressEvent_vftable;
        changeEvent = "progress";
        changingEvent = "socketData";
    }

private:
    const char* changeEvent;
    const char* changingEvent;
};
}

namespace ClassTraits
{
namespace fl_events
{
// src: PC_PDB_2019 0x142210c80
Pickable<Traits> ProgressEvent::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(ProgressEvent), 0)) ProgressEvent(vm, Scaleform_GFx_AS3_fl_events_ProgressEventCI));
    Pickable<InstanceTraits::Traits> instanceTraits(
        new (heap->Alloc(sizeof(InstanceTraits::fl_events::ProgressEvent), 0)) InstanceTraits::fl_events::ProgressEvent(vm, Scaleform_GFx_AS3_fl_events_ProgressEventCI));
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(ProgressEventClass), 0)) ProgressEventClass(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_ProgressEvent_MakeClassTraits

// @f4 0x142210f10
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_TextEvent_MakeClassTraits {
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
extern const ClassInfo Scaleform_GFx_AS3_fl_events_TextEventCI;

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
extern "C" void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(InstanceTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_events_TextEvent_vftable[];
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_events_TextEvent_vftable[];
extern const void* const Scaleform_GFx_AS3_Classes_fl_events_TextEvent_vftable[];

class Class
{
public:
    __declspec(nothrow) explicit Class(ClassTraits::Traits& traits);

protected:
    const void* VirtualTable;
    char ClassState[0x48];
};

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_events
{
class TextEvent : public Traits
{
public:
    TextEvent(VM& vm, const ClassInfo& info)
    {
        Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this, vm, info);
        VirtualTable = Scaleform_GFx_AS3_InstanceTraits_fl_events_TextEvent_vftable;
    }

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

namespace fl_events
{
class TextEvent : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    TextEvent(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = Scaleform_GFx_AS3_ClassTraits_fl_events_TextEvent_vftable;
    }

    char TraitState[0xc8];
};
}
}

namespace
{
class TextEventClass : public Class
{
public:
    __declspec(nothrow) explicit TextEventClass(ClassTraits::Traits& traits) : Class(traits)
    {
        VirtualTable = Scaleform_GFx_AS3_Classes_fl_events_TextEvent_vftable;
        changeEvent = "link";
        changingEvent = "textInput";
    }

private:
    const char* changeEvent;
    const char* changingEvent;
};
}

namespace ClassTraits
{
namespace fl_events
{
// src: PC_PDB_2019 0x142210f10
Pickable<Traits> TextEvent::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(TextEvent), 0)) TextEvent(vm, Scaleform_GFx_AS3_fl_events_TextEventCI));
    Pickable<InstanceTraits::Traits> instanceTraits(
        new (heap->Alloc(sizeof(InstanceTraits::fl_events::TextEvent), 0)) InstanceTraits::fl_events::TextEvent(vm, Scaleform_GFx_AS3_fl_events_TextEventCI));
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(TextEventClass), 0)) TextEventClass(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_TextEvent_MakeClassTraits

// @f4 0x142211010
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_35 {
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
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_part_25;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_165)(uint64_t target, void* context, uint32_t flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_28(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(buffer);
    if (condition->unknown0a8 == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_165(target + Scaleform_GFx_AS3_ThunkFunc1_Method_part_25, context, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_35

// @f4 0x1422110e0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_SyncEvent_MakeClassTraits {
// src: PC_PDB_2019 0x14220cc90 (twin 0x1422110e0)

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

struct VM_1422110e0 {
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
    void* vftable;
    uint64_t f0[9];
    void* name;
};

struct Pickable {
    Traits* p;
    Pickable(Traits* q) : p(q) {}
    Pickable(const Pickable& o) : p(o.p) {}
};

extern "C" void* Scaleform_GFx_AS3_fl_events_SyncEventCI;
extern "C" void* Scaleform_GFx_AS3_ClassTraits_fl_events_SyncEvent_vftable;
extern "C" void* Scaleform_GFx_AS3_InstanceTraits_fl_events_Event_vftable;
extern "C" void* Scaleform_GFx_AS3_Classes_fl_events_SyncEvent_vftable;
extern "C" void* string_2511;
extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(Traits* t, VM_1422110e0* vm, void* ci);
extern "C" void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(InstTraits* t, VM_1422110e0* vm, void* ci);
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(Traits* t, InstTraits* it);
extern "C" void Scaleform_GFx_AS3_Class_ctor(Ctor* c, Traits* t);

Pickable Scaleform_GFx_AS3_ClassTraits_fl_events_SyncEvent_MakeClassTraits(VM_1422110e0& vm) {
    Heap* heap = vm.MHeap;
    Traits* mem = static_cast<Traits*>(heap->Alloc(0xd0, 0));
    Pickable result(mem ? (Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(mem, &vm, &Scaleform_GFx_AS3_fl_events_SyncEventCI), mem->vftable = &Scaleform_GFx_AS3_ClassTraits_fl_events_SyncEvent_vftable, mem) : nullptr);
    InstTraits* mem2 = static_cast<InstTraits*>(heap->Alloc(0xf0, 0));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(result.p, mem2 ? (Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(mem2, &vm, &Scaleform_GFx_AS3_fl_events_SyncEventCI), mem2->vftable = &Scaleform_GFx_AS3_InstanceTraits_fl_events_Event_vftable, mem2) : nullptr);
    Ctor* mem3 = static_cast<Ctor*>(heap->Alloc(0x58, 0));
    if (mem3) {
        Scaleform_GFx_AS3_Class_ctor(mem3, result.p);
        mem3->vftable = &Scaleform_GFx_AS3_Classes_fl_events_SyncEvent_vftable;
        mem3->name = &string_2511;
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_SyncEvent_MakeClassTraits

// @f4 0x142211240
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_36 {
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
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_part_31;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_181)(uint64_t target, void* context, uint32_t flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_29(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(buffer);
    if (condition->unknown0a8 == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_181(target + Scaleform_GFx_AS3_ThunkFunc1_Method_part_31, context, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_36

// @f4 0x142211310
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_MouseEvent_MakeClassTraits {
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
extern const ClassInfo Scaleform_GFx_AS3_fl_events_MouseEventCI;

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
extern "C" void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(InstanceTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_events_MouseEvent_vftable[];
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_events_MouseEvent_vftable[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_events
{
class MouseEvent : public Traits
{
public:
    MouseEvent(VM& vm, const ClassInfo& info)
    {
        Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this, vm, info);
        VirtualTable = Scaleform_GFx_AS3_InstanceTraits_fl_events_MouseEvent_vftable;
    }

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

namespace fl_events
{
class MouseEvent : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    MouseEvent(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = Scaleform_GFx_AS3_ClassTraits_fl_events_MouseEvent_vftable;
    }

    char TraitState[0xc8];
};
}
}

namespace Classes
{
namespace fl_events
{
class MouseEvent
{
    friend class ClassTraits::fl_events::MouseEvent;

private:
    __declspec(nothrow) explicit MouseEvent(ClassTraits::Traits& traits);

    char ClassState[0xd8];
};
}
}

namespace ClassTraits
{
namespace fl_events
{
// src: PC_PDB_2019 0x142211310
Pickable<Traits> MouseEvent::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(MouseEvent), 0)) MouseEvent(vm, Scaleform_GFx_AS3_fl_events_MouseEventCI));
    Pickable<InstanceTraits::Traits> instanceTraits(
        new (heap->Alloc(sizeof(InstanceTraits::fl_events::MouseEvent), 0)) InstanceTraits::fl_events::MouseEvent(vm, Scaleform_GFx_AS3_fl_events_MouseEventCI));
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(Classes::fl_events::MouseEvent), 0)) Classes::fl_events::MouseEvent(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_MouseEvent_MakeClassTraits

// @f4 0x142211460
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_GesturePhase_MakeClassTraits {
struct MemoryHeap {
    void (**vtbl)(void);
    __forceinline void* Alloc(size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap*, size_t, const void*))vtbl[10])(this, sz, info);
    }
};

struct VM_142211460 {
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
extern uint8_t Scaleform_GFx_AS3_fl_events_GesturePhaseCI;
extern uint8_t Scaleform_GFx_AS3_ClassTraits_fl_events_GesturePhase_vftable;
extern uint8_t Scaleform_GFx_AS3_Classes_fl_events_GesturePhase_vftable;
extern uint8_t string_289;
extern uint8_t string_1059;
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(ClassTraitsObj* self, VM_142211460& vm, const void* ci);
InstanceTraitsObj* Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void* mem, VM_142211460& vm, const void* ci);
void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ClassTraitsObj* ct, InstanceTraitsObj* it);
void Scaleform_GFx_AS3_Class_ctor(ClassObj* self, ClassTraitsObj& ct);
}

// src: PC_PDB_2019 0x142211460
PickableClassTraits MakeClassTraits(VM_142211460& vm) {
    MemoryHeap* heap = vm.heap;
    ClassTraitsObj* ct = (ClassTraitsObj*)heap->Alloc(0xd0, 0);
    if (ct) {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(ct, vm, &Scaleform_GFx_AS3_fl_events_GesturePhaseCI);
        ct->vtbl = &Scaleform_GFx_AS3_ClassTraits_fl_events_GesturePhase_vftable;
    } else {
        ct = 0;
    }
    PickableClassTraits result(ct);
    void* itMem = heap->Alloc(0xf0, 0);
    InstanceTraitsObj* it = 0;
    if (itMem) {
        it = Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(itMem, vm, &Scaleform_GFx_AS3_fl_events_GesturePhaseCI);
    }
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(result.pV, it);
    ClassObj* cls = (ClassObj*)heap->Alloc(0x70, 0);
    if (cls) {
        Scaleform_GFx_AS3_Class_ctor(cls, *result.pV);
        cls->vtbl = &Scaleform_GFx_AS3_Classes_fl_events_GesturePhase_vftable;
        cls->f0 = (const char*)&string_289;
        cls->f1 = "begin";
        cls->f2 = (const char*)&string_1059;
        cls->f3 = "update";
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_GesturePhase_MakeClassTraits

// @f4 0x142211570
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_37 {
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
struct VM_142211570 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_131;

struct UnboxArg {
    VM_142211570* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(VM_142211570& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x142211570
void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_30(
    const void*,
    VM_142211570& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_131.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_131.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_37

// @f4 0x142211670
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_38 {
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
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_part_18;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_149)(uint64_t target, void* context, uint32_t flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_31(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(buffer);
    if (condition->unknown0a8 == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_149(target + Scaleform_GFx_AS3_ThunkFunc1_Method_part_18, context, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_38

// @f4 0x1422116d0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_EventPhase_MakeClassTraits {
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
extern const ClassInfo Scaleform_GFx_AS3_fl_events_EventPhaseCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_events_EventPhase_vftable[];
extern const void* const Scaleform_GFx_AS3_Classes_fl_events_EventPhase_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_events {
class EventPhase
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    EventPhase(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_events_EventPhase_vftable;
    }
    static Pickable<EventPhase> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_events {
class EventPhase;
}}

namespace Classes { namespace fl_events {
class EventPhase
{
public:
    const void* const* vtable;
    char pad08[0x48];
    uint32_t AT_TARGET;
    uint32_t BUBBLING_PHASE;
    uint32_t CAPTURING_PHASE;
    char pad5c[0x4];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    EventPhase(ClassTraits::fl_events::EventPhase& traits)
    {
        Scaleform_GFx_AS3_Class_ctor(this, &traits);
        vtable = Scaleform_GFx_AS3_Classes_fl_events_EventPhase_vftable;
        AT_TARGET = 2;
        BUBBLING_PHASE = 3;
        CAPTURING_PHASE = 1;
    }
};
}}

}}}

// src: PC_PDB_2019 0x1422116d0
Pickable<ClassTraits::fl_events::EventPhase> ClassTraits::fl_events::EventPhase::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<EventPhase> ctr(new (mh) EventPhase(vm, Scaleform_GFx_AS3_fl_events_EventPhaseCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_events::EventPhase> itr(static_cast<InstanceTraits::fl_events::EventPhase*>(itrMemory ? Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(itrMemory, vm, Scaleform_GFx_AS3_fl_events_EventPhaseCI) : 0));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    Pickable<Classes::fl_events::EventPhase> cl(new (mh) Classes::fl_events::EventPhase(*ctr.pV));
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_EventPhase_MakeClassTraits

// @f4 0x1422117d0
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_39 {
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
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_part_26;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_166)(uint64_t target, void* context, uint32_t flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_32(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(buffer);
    if (condition->unknown0a8 == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_166(target + Scaleform_GFx_AS3_ThunkFunc1_Method_part_26, context, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_39

// @f4 0x142211910
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_40 {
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
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_part_32;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_182)(uint64_t target, void* context, uint32_t flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_33(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(buffer);
    if (condition->unknown0a8 == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_182(target + Scaleform_GFx_AS3_ThunkFunc1_Method_part_32, context, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_40

// @f4 0x1422119e0
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_41 {
namespace Scaleform { namespace GFx {

namespace NumberUtil {
    double Scaleform_GFx_NumberUtil_NaN();
    inline double POSITIVE_INFINITY() { return Scaleform_GFx_NumberUtil_NaN(); }
}

namespace AS3 {

// The outcome of a conversion; returned through a hidden pointer.
class CheckResult {
public:
    CheckResult(bool result) : Result(result) {}

    bool Result;
};

class Object {};

class Value {
public:
    Object* GetObject() const { return value.VObj; }

    CheckResult Convert2Number(double& result) const;

    unsigned long Flags;
    void* Bonus;
    union VU {
        Object* VObj;
        void* VPtr;
    } value;
    uint8_t unk18[8];
};

struct ThunkInfo;

class VM {
public:
    virtual ~VM();

    bool IsException() const { return HandleException; }

    bool Initialized;                  // 0x08
    bool InDestructor;                 // 0x09
    bool LoadingAbcFile;               // 0x0a
    uint8_t unk0b[0xa8 - 0x0b];
    bool HandleException;              // 0xa8
};

namespace Instances { namespace fl_events {
class __multiple_inheritance GeolocationEvent;
} }

} } }

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

// The method table entry the thunk calls (GeolocationEvent method 5).
extern void (Instances::fl_events::GeolocationEvent::* const Scaleform_GFx_AS3_ThunkFunc1_Method_132)(const Value& result, double a0);

namespace Scaleform { namespace GFx { namespace AS3 {

// A thunked call with no result value: only the VM and the result slot.
template <class R>
struct UnboxArgV0 {
    UnboxArgV0(VM& _vm, Value& result) : vm(_vm), Result(result) {}

    VM& vm;
    Value& Result;
};

// One unboxed argument, defaulted when the caller passed none.
template <class R, class A0>
struct UnboxArgV1 : UnboxArgV0<R> {
    UnboxArgV1(VM& vm, Value& result, unsigned argc, const Value* argv, A0 def0) : UnboxArgV0<R>(vm, result), a0(def0)
    {
        if (argc > 0)
            argv[0].Convert2Number(a0);
    }

    A0 a0;
};

template <class T, size_t N, class R, class A0>
struct ThunkFunc1 {
    static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv);
};

template <class T, size_t N, class R, class A0>
void ThunkFunc1<T, N, R, A0>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv)
{
    T* _this = (T*)obj.GetObject();
    UnboxArgV1<R, A0> args(vm, result, argc, argv, NumberUtil::POSITIVE_INFINITY());
    if (!vm.IsException())
        (_this->*Scaleform_GFx_AS3_ThunkFunc1_Method_132)(args.Result, args.a0);
}

// src: PC_PDB_2019 0x1422119e0
template struct ThunkFunc1<Instances::fl_events::GeolocationEvent, 5, const Value, double>;

} } }
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_41

// @f4 0x142211bc0
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_42 {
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
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_part_19;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_150)(uint64_t target, void* context, uint32_t flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_34(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(buffer);
    if (condition->unknown0a8 == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_150(target + Scaleform_GFx_AS3_ThunkFunc1_Method_part_19, context, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_42

// @f4 0x142211c20
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_43 {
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
struct VM_142211c20 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_167;

struct UnboxArg {
    VM_142211c20* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(VM_142211c20& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x142211c20
void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_35(
    const void*,
    VM_142211c20& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_167.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_167.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_43

// @f4 0x142211d20
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_StageOrientation_MakeClassTraits {
struct MemoryHeap {
    void (**vtbl)(void);
    __forceinline void* Alloc(size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap*, size_t, const void*))vtbl[10])(this, sz, info);
    }
};

struct VM_142211d20 {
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
    const char* f4;
};

struct PickableClassTraits {
    ClassTraitsObj* pV;
    PickableClassTraits(ClassTraitsObj* p) : pV(p) {}
};

extern "C" {
extern uint8_t Scaleform_GFx_AS3_fl_events_StageOrientationCI;
extern uint8_t Scaleform_GFx_AS3_ClassTraits_fl_events_StageOrientation_vftable;
extern uint8_t Scaleform_GFx_AS3_Classes_fl_events_StageOrientation_vftable;
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(ClassTraitsObj* self, VM_142211d20& vm, const void* ci);
InstanceTraitsObj* Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void* mem, VM_142211d20& vm, const void* ci);
void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ClassTraitsObj* ct, InstanceTraitsObj* it);
void Scaleform_GFx_AS3_Class_ctor(ClassObj* self, ClassTraitsObj& ct);
}

// src: PC_PDB_2019 0x142211d20
PickableClassTraits MakeClassTraits(VM_142211d20& vm) {
    MemoryHeap* heap = vm.heap;
    ClassTraitsObj* ct = (ClassTraitsObj*)heap->Alloc(0xd0, 0);
    if (ct) {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(ct, vm, &Scaleform_GFx_AS3_fl_events_StageOrientationCI);
        ct->vtbl = &Scaleform_GFx_AS3_ClassTraits_fl_events_StageOrientation_vftable;
    } else {
        ct = 0;
    }
    PickableClassTraits result(ct);
    void* itMem = heap->Alloc(0xf0, 0);
    InstanceTraitsObj* it = 0;
    if (itMem) {
        it = Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(itMem, vm, &Scaleform_GFx_AS3_fl_events_StageOrientationCI);
    }
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(result.pV, it);
    ClassObj* cls = (ClassObj*)heap->Alloc(0x78, 0);
    if (cls) {
        Scaleform_GFx_AS3_Class_ctor(cls, *result.pV);
        cls->vtbl = &Scaleform_GFx_AS3_Classes_fl_events_StageOrientation_vftable;
        cls->f0 = "default";
        cls->f1 = "rotatedLeft";
        cls->f2 = "rotatedRight";
        cls->f3 = "unknown";
        cls->f4 = "upsideDown";
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_StageOrientation_MakeClassTraits

// @f4 0x142211e40
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_44 {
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
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_part_12;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_139)(uint64_t target, void* context, uint32_t flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_36(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(buffer);
    if (condition->unknown0a8 == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_139(target + Scaleform_GFx_AS3_ThunkFunc1_Method_part_12, context, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_44

// @f4 0x142211fc0
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_45 {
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
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_part_33;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_183)(uint64_t target, void* context, uint32_t flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_37(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(buffer);
    if (condition->unknown0a8 == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_183(target + Scaleform_GFx_AS3_ThunkFunc1_Method_part_33, context, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_45

// @f4 0x142212100
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_46 {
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
struct VM_142212100 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_133;

struct UnboxArg {
    VM_142212100* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(VM_142212100& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x142212100
void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_38(
    const void*,
    VM_142212100& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_133.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_133.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_46

// @f4 0x1422122e0
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_47 {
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
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_part_20;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_151)(uint64_t target, void* context, uint32_t flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_39(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(buffer);
    if (condition->unknown0a8 == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_151(target + Scaleform_GFx_AS3_ThunkFunc1_Method_part_20, context, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_47

// @f4 0x142212340
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_48 {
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
struct VM_142212340 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_168;

struct UnboxArg {
    VM_142212340* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(VM_142212340& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x142212340
void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_40(
    const void*,
    VM_142212340& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_168.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_168.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_48

// @f4 0x1422123d0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_TransformGestureEvent_MakeClassTraits {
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
extern const ClassInfo Scaleform_GFx_AS3_fl_events_TransformGestureEventCI;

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
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_events_TransformGestureEvent_vftable[];
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_events_TransformGestureEvent_vftable[];
extern const void* const Scaleform_GFx_AS3_Classes_fl_events_TransformGestureEvent_vftable[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_events
{
class TransformGestureEvent : public Traits
{
public:
    TransformGestureEvent(VM& vm, const ClassInfo& info)
    {
        Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this, vm, info);
        VirtualTable = Scaleform_GFx_AS3_InstanceTraits_fl_events_TransformGestureEvent_vftable;
    }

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

namespace fl_events
{
class TransformGestureEvent : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    TransformGestureEvent(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = Scaleform_GFx_AS3_ClassTraits_fl_events_TransformGestureEvent_vftable;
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
class TransformGestureEventClass : public Class
{
public:
    __declspec(nothrow) explicit TransformGestureEventClass(ClassTraits::Traits& traits) : Class(traits)
    {
        VirtualTable = Scaleform_GFx_AS3_Classes_fl_events_TransformGestureEvent_vftable;
        gesturePan = "gesturePan";
        gestureRotate = "gestureRotate";
        gestureSwipe = "gestureSwipe";
        gestureZoom = "gestureZoom";
    }

private:
    const char* gesturePan;
    const char* gestureRotate;
    const char* gestureSwipe;
    const char* gestureZoom;
};
}

namespace ClassTraits
{
namespace fl_events
{
// src: PC_PDB_2019 0x1422123d0
Pickable<Traits> TransformGestureEvent::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(TransformGestureEvent), 0)) TransformGestureEvent(vm, Scaleform_GFx_AS3_fl_events_TransformGestureEventCI));
    Pickable<InstanceTraits::Traits> instanceTraits(
        new (heap->Alloc(sizeof(InstanceTraits::fl_events::TransformGestureEvent), 0))
            InstanceTraits::fl_events::TransformGestureEvent(vm, Scaleform_GFx_AS3_fl_events_TransformGestureEventCI));
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(TransformGestureEventClass), 0)) TransformGestureEventClass(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_TransformGestureEvent_MakeClassTraits

// @f4 0x142212650
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_50 {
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

namespace Instances { namespace fl_events {
class KeyboardEvent : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::KeyboardEvent::*Scaleform_GFx_AS3_ThunkFunc1_Method_140)(Value& result, unsigned long a0);

// src: PC_PDB_2019 0x142212650
template <>
void ThunkFunc1<Instances::fl_events::KeyboardEvent, 3, const Value, unsigned long>::Func(const ThunkInfo& ti, VM& vm,
    const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_events::KeyboardEvent* obj = static_cast<Instances::fl_events::KeyboardEvent*>(_this.GetObject());
    UnboxArgV1<unsigned long> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*Scaleform_GFx_AS3_ThunkFunc1_Method_140)(args.Result, args.a0);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_50

// @f4 0x142212730
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_51 {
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
struct VM_142212730 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_184;

struct UnboxArg {
    VM_142212730* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(VM_142212730& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x142212730
void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_42(
    const void*,
    VM_142212730& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_184.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_184.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_51

// @f4 0x1422128e0
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_52 {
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
struct VM_1422128e0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_134;

struct UnboxArg {
    VM_1422128e0* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(VM_1422128e0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x1422128e0
void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_43(
    const void*,
    VM_1422128e0& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_134.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_134.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_52

// @f4 0x142212a50
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_53 {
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
class CheckResult { public: bool Result; };
class Value {
public:
    class CheckResult Convert2Int32(long& result) const;
    void* GetObject() const { return VObj; }
    uint32_t Flags;
    void* Bonus;
    void* VObj;    // 10
    void* VObj2;
};
namespace Instances { namespace fl_events { class MouseEvent; } }
template <class T> struct DefArgs1 { DefArgs1(T v) : d0(v) {} T d0; };
template <class T, class A0> class UnboxArgV1;
template <>
class UnboxArgV1<const Value, long> {
public:
    UnboxArgV1(VM& _vm, Value& _result, unsigned argc, const Value* argv, const DefArgs1<long>& da) : vm(_vm), result(_result), a0(da.d0) {
        if (argc > 0)
            argv[0].Convert2Int32(a0);
    }
    VM& vm;          // 00
    Value& result;   // 08
    long a0;         // 10
};
template <class T, int N, class R, class A0>
class ThunkFunc1 {
public:
    static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv);
};
}}}

using namespace Scaleform::GFx::AS3;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc1_Method_152)(void* self, const Value& result, long a0);   // Method (member pointer code)
extern "C" int Scaleform_GFx_AS3_ThunkFunc1_Method_part_21;                                                 // Method (this adjustment)

// src: PC_PDB_2019 0x142212a50
template <>
void ThunkFunc1<Instances::fl_events::MouseEvent, 12, const Value, long>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv) {
    void* self = obj.GetObject();
    UnboxArgV1<const Value, long> args(vm, result, argc, argv, DefArgs1<long>(0));
    if (!vm.IsException())
        Scaleform_GFx_AS3_ThunkFunc1_Method_152(static_cast<char*>(self) + Scaleform_GFx_AS3_ThunkFunc1_Method_part_21, args.result, args.a0);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_53

// @f4 0x142212d10
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_55 {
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
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_part_13;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_141)(uint64_t target, void* context, uint32_t flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_45(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(buffer);
    if (condition->unknown0a8 == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_141(target + Scaleform_GFx_AS3_ThunkFunc1_Method_part_13, context, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_55

// @f4 0x142212de0
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_56 {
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
struct VM_142212de0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_185;

struct UnboxArg {
    VM_142212de0* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(VM_142212de0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x142212de0
void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_46(
    const void*,
    VM_142212de0& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_185.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_185.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_56

// @f4 0x142212ee0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_ErrorEvent_MakeClassTraits {
// src: PC_PDB_2019 0x14220cc90 (twin 0x142212ee0)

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

struct VM_142212ee0 {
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
    void* vftable;
    uint64_t f0[9];
    void* name;
};

struct Pickable {
    Traits* p;
    Pickable(Traits* q) : p(q) {}
    Pickable(const Pickable& o) : p(o.p) {}
};

extern "C" void* Scaleform_GFx_AS3_fl_events_ErrorEventCI;
extern "C" void* Scaleform_GFx_AS3_ClassTraits_fl_events_ErrorEvent_vftable;
extern "C" void* Scaleform_GFx_AS3_InstanceTraits_fl_events_ErrorEvent_vftable;
extern "C" void* Scaleform_GFx_AS3_Classes_fl_events_ErrorEvent_vftable;
extern "C" void* string_1553;
extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(Traits* t, VM_142212ee0* vm, void* ci);
extern "C" void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(InstTraits* t, VM_142212ee0* vm, void* ci);
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(Traits* t, InstTraits* it);
extern "C" void Scaleform_GFx_AS3_Class_ctor(Ctor* c, Traits* t);

Pickable Scaleform_GFx_AS3_ClassTraits_fl_events_ErrorEvent_MakeClassTraits(VM_142212ee0& vm) {
    Heap* heap = vm.MHeap;
    Traits* mem = static_cast<Traits*>(heap->Alloc(0xd0, 0));
    Pickable result(mem ? (Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(mem, &vm, &Scaleform_GFx_AS3_fl_events_ErrorEventCI), mem->vftable = &Scaleform_GFx_AS3_ClassTraits_fl_events_ErrorEvent_vftable, mem) : nullptr);
    InstTraits* mem2 = static_cast<InstTraits*>(heap->Alloc(0xf0, 0));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(result.p, mem2 ? (Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(mem2, &vm, &Scaleform_GFx_AS3_fl_events_ErrorEventCI), mem2->vftable = &Scaleform_GFx_AS3_InstanceTraits_fl_events_ErrorEvent_vftable, mem2) : nullptr);
    Ctor* mem3 = static_cast<Ctor*>(heap->Alloc(0x58, 0));
    if (mem3) {
        Scaleform_GFx_AS3_Class_ctor(mem3, result.p);
        mem3->vftable = &Scaleform_GFx_AS3_Classes_fl_events_ErrorEvent_vftable;
        mem3->name = &string_1553;
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_ErrorEvent_MakeClassTraits

// @f4 0x142213140
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_58 {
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
struct VM_142213140 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_135;

struct UnboxArg {
    VM_142213140* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(VM_142213140& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x142213140
void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_48(
    const void*,
    VM_142213140& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_135.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_135.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_58

// @f4 0x1422132b0
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_59 {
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
struct VM_1422132b0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_153;

struct UnboxArg {
    VM_1422132b0* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(VM_1422132b0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x1422132b0
void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_49(
    const void*,
    VM_1422132b0& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_153.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_153.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_59

// @f4 0x142213340
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_60 {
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
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_part_27;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_170)(uint64_t target, void* context, uint32_t flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_50(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(buffer);
    if (condition->unknown0a8 == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_170(target + Scaleform_GFx_AS3_ThunkFunc1_Method_part_27, context, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_60

// @f4 0x1422134f0
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_61 {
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
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_part_14;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_142)(uint64_t target, void* context, uint32_t flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_51(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(buffer);
    if (condition->unknown0a8 == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_142(target + Scaleform_GFx_AS3_ThunkFunc1_Method_part_14, context, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_61

// @f4 0x1422135c0
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_62 {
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
struct VM_1422135c0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_186;

struct UnboxArg {
    VM_1422135c0* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(VM_1422135c0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x1422135c0
void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_52(
    const void*,
    VM_1422135c0& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_186.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_186.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_62

// @f4 0x142213650
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_63 {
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
struct VM_142213650 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_119;

struct UnboxArg {
    VM_142213650* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(VM_142213650& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x142213650
void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_53(
    const void*,
    VM_142213650& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_119.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_119.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_63

// @f4 0x142213860
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_64 {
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

namespace Instances { namespace fl_events {
class FocusEvent : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::FocusEvent::*Scaleform_GFx_AS3_ThunkFunc1_Method_127)(Value& result, unsigned long a0);

// src: PC_PDB_2019 0x142213860
template <>
void ThunkFunc1<Instances::fl_events::FocusEvent, 3, const Value, unsigned long>::Func(const ThunkInfo& ti, VM& vm,
    const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_events::FocusEvent* obj = static_cast<Instances::fl_events::FocusEvent*>(_this.GetObject());
    UnboxArgV1<unsigned long> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*Scaleform_GFx_AS3_ThunkFunc1_Method_127)(args.Result, args.a0);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_64

// @f4 0x1422138d0
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_65 {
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
struct VM_1422138d0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_136;

struct UnboxArg {
    VM_1422138d0* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(VM_1422138d0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x1422138d0
void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_54(
    const void*,
    VM_1422138d0& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_136.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_136.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_65

// @f4 0x142213960
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_66 {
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
struct VM_142213960 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_158;

struct UnboxArg {
    VM_142213960* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(VM_142213960& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x142213960
void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_55(
    const void*,
    VM_142213960& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_158.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_158.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_66

// @f4 0x142213a60
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_MakeClassTraits {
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
    virtual void Slot00() = 0;
    virtual void Slot08() = 0;
    virtual void Slot10() = 0;
    virtual void Slot18() = 0;
    virtual void Slot20() = 0;
    virtual void Slot28() = 0;
    virtual void Slot30() = 0;
    virtual void Slot38() = 0;
    virtual void Slot40() = 0;
    virtual void Slot48() = 0;
    __declspec(nothrow) virtual void* Alloc(uint64_t size, const AllocInfo* info) = 0;
};

namespace GFx
{
namespace AS3
{
struct ClassInfo;

extern "C"
{
    extern const ClassInfo Scaleform_GFx_AS3_fl_events_EventDispatcherCI;
    extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_vftable[];
    extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_vftable[];
    extern const void* const Scaleform_GFx_AS3_Classes_fl_events_EventDispatcher_vftable[];
}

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

extern "C" __declspec(nothrow) void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(ClassTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern "C" __declspec(nothrow) void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(InstanceTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern "C" __declspec(nothrow) void Scaleform_GFx_AS3_Class_ctor(void* object, ClassTraits::Traits& traits);

class Class
{
public:
    __declspec(nothrow) explicit Class(ClassTraits::Traits& traits)
    {
        Scaleform_GFx_AS3_Class_ctor(this, traits);
    }

protected:
    const void* VirtualTable;
    char ClassState[0x48];
};

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_events
{
class EventDispatcher : public Traits
{
public:
    EventDispatcher(VM& vm, const ClassInfo& info)
    {
        Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this, vm, info);
        VirtualTable = Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_vftable;
    }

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

namespace fl_events
{
class EventDispatcher : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    EventDispatcher(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_vftable;
    }

    char TraitState[0xc8];
};
}
}

namespace
{
class EventDispatcherClass : public Class
{
public:
    __declspec(nothrow) explicit EventDispatcherClass(ClassTraits::Traits& traits) : Class(traits)
    {
        VirtualTable = Scaleform_GFx_AS3_Classes_fl_events_EventDispatcher_vftable;
        (&member50)[0] = 0;
        (&member58)[0] = 0;
    }

private:
    void* member50;
    void* member58;
};
}

namespace ClassTraits
{
namespace fl_events
{
Pickable<Traits> EventDispatcher::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(EventDispatcher), 0)) EventDispatcher(vm, Scaleform_GFx_AS3_fl_events_EventDispatcherCI));
    Pickable<InstanceTraits::Traits> instanceTraits(
        new (heap->Alloc(sizeof(InstanceTraits::fl_events::EventDispatcher), 0))
            InstanceTraits::fl_events::EventDispatcher(vm, Scaleform_GFx_AS3_fl_events_EventDispatcherCI));
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(EventDispatcherClass), 0)) EventDispatcherClass(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_MakeClassTraits

// @f4 0x142213c10
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_67 {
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
struct VM_142213c10 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_154;

struct UnboxArg {
    VM_142213c10* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(VM_142213c10& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x142213c10
void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_56(
    const void*,
    VM_142213c10& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_154.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_154.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_67

// @f4 0x142213f80
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_68 {
namespace Scaleform { namespace GFx {

namespace AS3 {

class Object {};

class Value {
public:
    Object* GetObject() const { return value.VObj; }

    bool Convert2Boolean() const;

    unsigned long Flags;
    void* Bonus;
    union VU {
        Object* VObj;
        void* VPtr;
    } value;
    uint8_t unk18[8];
};

struct ThunkInfo;

class VM {
public:
    virtual ~VM();

    bool IsException() const { return HandleException; }

    bool Initialized;                  // 0x08
    bool InDestructor;                 // 0x09
    bool LoadingAbcFile;               // 0x0a
    uint8_t unk0b[0xa8 - 0x0b];
    bool HandleException;              // 0xa8
};

namespace Instances { namespace fl_events {
class __multiple_inheritance KeyboardEvent;
} }

} } }

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

// The method table entry the thunk calls (KeyboardEvent method 9).
extern void (Instances::fl_events::KeyboardEvent::* const Scaleform_GFx_AS3_ThunkFunc1_Method_143)(const Value& result, bool a0);

namespace Scaleform { namespace GFx { namespace AS3 {

// A thunked call with no result value: only the VM and the result slot.
template <class R>
struct UnboxArgV0 {
    UnboxArgV0(VM& _vm, Value& result) : vm(_vm), Result(result) {}

    VM& vm;
    Value& Result;
};

// One unboxed argument, defaulted when the caller passed none.
template <class R, class A0>
struct UnboxArgV1 : UnboxArgV0<R> {
    UnboxArgV1(VM& vm, Value& result, unsigned argc, const Value* argv, A0 def0) : UnboxArgV0<R>(vm, result), a0(def0)
    {
        if (argc > 0)
            a0 = argv[0].Convert2Boolean();
    }

    A0 a0;
};

template <class T, size_t N, class R, class A0>
struct ThunkFunc1 {
    static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv);
};

template <class T, size_t N, class R, class A0>
void ThunkFunc1<T, N, R, A0>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv)
{
    T* _this = (T*)obj.GetObject();
    UnboxArgV1<R, A0> args(vm, result, argc, argv, false);
    if (!vm.IsException())
        (_this->*Scaleform_GFx_AS3_ThunkFunc1_Method_143)(args.Result, args.a0);
}

// src: PC_PDB_2019 0x142213f80
template struct ThunkFunc1<Instances::fl_events::KeyboardEvent, 9, const Value, bool>;

} } }
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_68

// @f4 0x142214140
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_70 {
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
struct VM_142214140 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_120;

struct UnboxArg {
    VM_142214140* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(VM_142214140& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x142214140
void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_57(
    const void*,
    VM_142214140& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_120.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_120.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_70

// @f4 0x1422141d0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_GeolocationEvent_MakeClassTraits {
// src: PC_PDB_2019 0x14220cc90 (twin 0x1422141d0)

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

struct VM_1422141d0 {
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
    void* vftable;
    uint64_t f0[9];
    void* name;
};

struct Pickable {
    Traits* p;
    Pickable(Traits* q) : p(q) {}
    Pickable(const Pickable& o) : p(o.p) {}
};

extern "C" void* Scaleform_GFx_AS3_fl_events_GeolocationEventCI;
extern "C" void* Scaleform_GFx_AS3_ClassTraits_fl_events_GeolocationEvent_vftable;
extern "C" void* Scaleform_GFx_AS3_InstanceTraits_fl_events_GeolocationEvent_vftable;
extern "C" void* Scaleform_GFx_AS3_Classes_fl_events_GeolocationEvent_vftable;
extern "C" void* string_2415;
extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(Traits* t, VM_1422141d0* vm, void* ci);
extern "C" void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(InstTraits* t, VM_1422141d0* vm, void* ci);
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(Traits* t, InstTraits* it);
extern "C" void Scaleform_GFx_AS3_Class_ctor(Ctor* c, Traits* t);

Pickable Scaleform_GFx_AS3_ClassTraits_fl_events_GeolocationEvent_MakeClassTraits(VM_1422141d0& vm) {
    Heap* heap = vm.MHeap;
    Traits* mem = static_cast<Traits*>(heap->Alloc(0xd0, 0));
    Pickable result(mem ? (Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(mem, &vm, &Scaleform_GFx_AS3_fl_events_GeolocationEventCI), mem->vftable = &Scaleform_GFx_AS3_ClassTraits_fl_events_GeolocationEvent_vftable, mem) : nullptr);
    InstTraits* mem2 = static_cast<InstTraits*>(heap->Alloc(0xf0, 0));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(result.p, mem2 ? (Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(mem2, &vm, &Scaleform_GFx_AS3_fl_events_GeolocationEventCI), mem2->vftable = &Scaleform_GFx_AS3_InstanceTraits_fl_events_GeolocationEvent_vftable, mem2) : nullptr);
    Ctor* mem3 = static_cast<Ctor*>(heap->Alloc(0x58, 0));
    if (mem3) {
        Scaleform_GFx_AS3_Class_ctor(mem3, result.p);
        mem3->vftable = &Scaleform_GFx_AS3_Classes_fl_events_GeolocationEvent_vftable;
        mem3->name = &string_2415;
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_GeolocationEvent_MakeClassTraits

// @f4 0x1422142c0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_AppLifecycleEvent_MakeClassTraits {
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
extern const ClassInfo Scaleform_GFx_AS3_fl_events_AppLifecycleEventCI;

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
extern "C" void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(InstanceTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_events_AppLifecycleEvent_vftable[];
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_events_AppLifecycleEvent_vftable[];
extern const void* const Scaleform_GFx_AS3_Classes_fl_events_AppLifecycleEvent_vftable[];

class Class
{
public:
    __declspec(nothrow) explicit Class(ClassTraits::Traits& traits);

protected:
    const void* VirtualTable;
    char ClassState[0x48];
};

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_events
{
class AppLifecycleEvent : public Traits
{
public:
    AppLifecycleEvent(VM& vm, const ClassInfo& info)
    {
        Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this, vm, info);
        VirtualTable = Scaleform_GFx_AS3_InstanceTraits_fl_events_AppLifecycleEvent_vftable;
    }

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

namespace fl_events
{
class AppLifecycleEvent : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    AppLifecycleEvent(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = Scaleform_GFx_AS3_ClassTraits_fl_events_AppLifecycleEvent_vftable;
    }

    char TraitState[0xc8];
};
}
}

namespace
{
class AppLifecycleEventClass : public Class
{
public:
    __declspec(nothrow) explicit AppLifecycleEventClass(ClassTraits::Traits& traits) : Class(traits)
    {
        VirtualTable = Scaleform_GFx_AS3_Classes_fl_events_AppLifecycleEvent_vftable;
        changeEvent = "onPause";
        changingEvent = "onResume";
    }

private:
    const char* changeEvent;
    const char* changingEvent;
};
}

namespace ClassTraits
{
namespace fl_events
{
// src: PC_PDB_2019 0x1422142c0
Pickable<Traits> AppLifecycleEvent::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(AppLifecycleEvent), 0)) AppLifecycleEvent(vm, Scaleform_GFx_AS3_fl_events_AppLifecycleEventCI));
    Pickable<InstanceTraits::Traits> instanceTraits(
        new (heap->Alloc(sizeof(InstanceTraits::fl_events::AppLifecycleEvent), 0)) InstanceTraits::fl_events::AppLifecycleEvent(vm, Scaleform_GFx_AS3_fl_events_AppLifecycleEventCI));
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(AppLifecycleEventClass), 0)) AppLifecycleEventClass(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_AppLifecycleEvent_MakeClassTraits

// @f4 0x1422143c0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_IEventDispatcher_MakeClassTraits {
// src: PC_PDB_2019 0x1422143c0 (twin 0x1422143c0)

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

struct VM_1422143c0 {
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

extern "C" void* Scaleform_GFx_AS3_fl_events_IEventDispatcherCI;
extern "C" void* Scaleform_GFx_AS3_ClassTraits_fl_events_IEventDispatcher_vftable;
extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(Traits* t, VM_1422143c0* vm, void* ci);
extern "C" InstTraits* Scaleform_GFx_AS3_InstanceTraits_Interface_ctor(InstTraits* t, VM_1422143c0* vm, void* ci);
extern "C" void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(Traits* t, InstTraits* it);
extern "C" void Scaleform_GFx_AS3_Class_ctor(Ctor* c, Traits* t);

Pickable Scaleform_GFx_AS3_ClassTraits_fl_events_IEventDispatcher_MakeClassTraits(VM_1422143c0& vm) {
    Heap* heap = vm.MHeap;
    Traits* mem = static_cast<Traits*>(heap->Alloc(0xd0, 0));
    Pickable result(mem ? (Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(mem, &vm, &Scaleform_GFx_AS3_fl_events_IEventDispatcherCI), mem->vftable = &Scaleform_GFx_AS3_ClassTraits_fl_events_IEventDispatcher_vftable, mem) : nullptr);
    InstTraits* mem2 = static_cast<InstTraits*>(heap->Alloc(0xf0, 0));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(result.p, mem2 ? Scaleform_GFx_AS3_InstanceTraits_Interface_ctor(mem2, &vm, &Scaleform_GFx_AS3_fl_events_IEventDispatcherCI) : nullptr);
    Ctor* mem3 = static_cast<Ctor*>(heap->Alloc(0x50, 0));
    if (mem3) {
        Scaleform_GFx_AS3_Class_ctor(mem3, result.p);
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_IEventDispatcher_MakeClassTraits

// @f4 0x142214600
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_72 {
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
struct VM_142214600 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_137;

struct UnboxArg {
    VM_142214600* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(VM_142214600& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x142214600
void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_58(
    const void*,
    VM_142214600& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_137.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_137.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_72

// @f4 0x142214690
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_73 {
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
struct VM_142214690 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double Scaleform_GFx_NumberUtil_NaN();
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_159;

struct UnboxArg {
    VM_142214690* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg(VM_142214690& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x142214690
void Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_59(
    const void*,
    VM_142214690& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_159.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_159.fn(self, *args.result, args.v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_AS3_Obj_Events_All_73

// @f4 0x142214720
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Events_All {
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Events_All(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Events_All

// @f4 0x142214740
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Events_All_2 {
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Events_All_2(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Events_All_2

// @f4 0x142214760
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Events_All_3 {
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Events_All_3(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Events_All_3

// @f4 0x142214780
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Events_All_4 {
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Events_All_4(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Events_All_4

// @f4 0x1422147a0
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Events_All_5 {
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Events_All_5(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Events_All_5

// @f4 0x1422147c0
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Events_All_6 {
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Events_All_6(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Events_All_6

// @f4 0x1422147e0
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Events_All_7 {
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Events_All_7(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Events_All_7

// @f4 0x142214800
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Events_All_8 {
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Events_All_8(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Events_All_8

// @f4 0x142214820
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Events_All_9 {
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Events_All_9(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Events_All_9

// @f4 0x142214840
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Events_All_10 {
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Events_All_10(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Events_All_10

// @f4 0x142214860
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Events_All_11 {
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Events_All_11(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Events_All_11

// @f4 0x142214880
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Events_All_12 {
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Events_All_12(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Events_All_12

// @f4 0x1422148a0
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Events_All_13 {
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Events_All_13(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Events_All_13

// @f4 0x1422148c0
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Events_All_14 {
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Events_All_14(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Events_All_14

// @f4 0x1422148e0
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Events_All_15 {
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Events_All_15(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Events_All_15

// @f4 0x142214900
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Events_All_16 {
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Events_All_16(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Events_All_16

// @f4 0x142214920
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Events_All_17 {
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Events_All_17(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Events_All_17

// @f4 0x142214940
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Events_All_18 {
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Events_All_18(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Events_All_18

// @f4 0x142214960
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Events_All_19 {
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Events_All_19(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Events_All_19

// @f4 0x142214980
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Events_All_20 {
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Events_All_20(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Events_All_20

// @f4 0x1422149a0
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Events_All_21 {
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Events_All_21(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Events_All_21

// @f4 0x1422149c0
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Events_All_22 {
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Events_All_22(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Object(apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_AS3_Obj_Events_All_22

// @f4 0x1422149e0
namespace ns_Scaleform_GFx_ASString_operator_assign_Scaleform_GFx_AS3_Value {
namespace Scaleform {
namespace GFx {

struct ASStringManager;

struct ASStringNode {
    char pad00[8];
    ASStringManager* pManager; // +8
    char pad10[8];
    unsigned int RefCount; // +0x18

    void ReleaseNode();
};

struct ASStringManager {
    char pad00[0x68];
    ASStringNode EmptyStringNode;
};

namespace AS3 {
class Value {
public:
    unsigned int Flags;
    unsigned int pad04;
    void* VWeak;
    ASStringNode* VStr;

    unsigned int GetKind() const { return Flags & 0x1Fu; }
    bool IsNull() const {
        unsigned int k = GetKind();
        return ((k >= 12 && k <= 15) || k == 10) && VStr == 0;
    }
};
}

class ASString {
public:
    ASStringNode* pNode;

    void AssignNode(ASStringNode* node) {
        ++node->RefCount;
        ASStringNode* old = pNode;
        if (--old->RefCount == 0) {
            old->ReleaseNode();
        }
        pNode = node;
    }

    void Assign(const AS3::Value& v);
};

void ASString::Assign(const AS3::Value& v) {
    if (v.IsNull()) {
        AssignNode(&pNode->pManager->EmptyStringNode);
    } else {
        AssignNode(v.VStr);
    }
}

}
}
}   // namespace ns_Scaleform_GFx_ASString_operator_assign_Scaleform_GFx_AS3_Value

// @f4 0x142214cd0
namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_AS3_Obj_Events_All {
extern void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint64_t);

void Scaleform_GFx_AS3_ConvertUnsafe_AS3_Obj_Events_All(uint64_t argument1,uint64_t *argument2)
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
}   // namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_AS3_Obj_Events_All

// @f4 0x142214d20
namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_AS3_Obj_Events_All_2 {
extern void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint64_t);

void Scaleform_GFx_AS3_ConvertUnsafe_AS3_Obj_Events_All_2(uint64_t argument1,uint64_t *argument2)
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
}   // namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_AS3_Obj_Events_All_2

// @f4 0x142214db0
namespace ns_Scaleform_DestructArray_AS3_Obj_Events_All {
namespace Scaleform {

typedef uint64_t UPInt;

namespace GFx {
namespace AS3 {

template <int Stat>
class RefCountBaseGC {
public:
    void Release() const
    {
        if ((RefCount & 0x3fffff) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }

private:
    void ReleaseInternal() const;

public:
    void* unk00[4];
    mutable unsigned int RefCount;  // 20
};

namespace Instances {
namespace fl_display {

class DisplayObject : public RefCountBaseGC<328> {
};

}
}

template <class T>
class SPtr {
public:
    ~SPtr()
    {
        if (pObject) {
            if (reinterpret_cast<UPInt>(pObject) & 1) {
                pObject = reinterpret_cast<T*>(reinterpret_cast<UPInt>(pObject) - 1);
            } else {
                pObject->Release();
            }
        }
    }

    T* pObject;
};

}
}

template <class T>
void DestructArray(T* pobj, UPInt count);

// src: PC_PDB_2019 0x142214db0
template <>
void DestructArray<GFx::AS3::SPtr<GFx::AS3::Instances::fl_display::DisplayObject> >(GFx::AS3::SPtr<GFx::AS3::Instances::fl_display::DisplayObject>* pobj, UPInt count)
{
    for (UPInt i = 0; i < count; ++i, ++pobj) {
        pobj->~SPtr();
    }
}

}
}   // namespace ns_Scaleform_DestructArray_AS3_Obj_Events_All

// @f4 0x142214e20
namespace ns_Scaleform_HashSetBase_GetAlt_AS3_Obj_Events_All {
// src: PC_PDB_2019 0x142214e20
// Scaleform HashSetBase<HashNode<ASString, ArrayLH<EventDispatcher::Listener>*>>::GetAlt: looks the event name up by
// its cached hash and returns its node, or null when it is not in the table.

namespace Scaleform
{
namespace GFx
{
class ASStringNode
{
public:
    const char* pData;
    void* pManager;
    void* pNextAlloc;
    int RefCount;
    unsigned HashFlags;
    unsigned Size;
};

class ASString
{
public:
    unsigned GetHash() const { return pNode->HashFlags; }

    ASStringNode* pNode;
};

struct ASStringHashFunctor
{
    unsigned __int64 operator()(const ASString& str) const { return str.GetHash(); }
};

namespace AS3
{
class Value
{
public:
    uint8_t data[0x20];
};
}
}

namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl_events
{
class EventDispatcher
{
public:
    struct Listener
    {
    };
};
}
}
}
}

struct ArrayDefaultPolicy
{
};

template <class T, int SID, class SizePolicy>
class ArrayLH
{
};

template <class C>
class IdentityHash
{
public:
    unsigned __int64 operator()(const C& data) const { return (unsigned __int64)data; }
};

template <class T, int SID>
struct AllocatorLH
{
};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };

    struct NodeAltHashF
    {
        template <class K>
        unsigned __int64 operator()(const K& data) const
        {
            return (unsigned __int64)HashF()(data);
        }
    };

    C First;
    U Second;
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    __int64 NextInChain;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };

    template <class K>
    C* GetAlt(const K& key);

    template <class K>
    const C* GetAlt(const K& key) const
    {
        const TableType* ptable = pTable;
        if (!ptable)
            return 0;
        unsigned __int64 hashValue = AltHashF()(key);
        hashValue &= ptable->SizeMask;
        __int64 index = findIndexCore(key, hashValue);
        if (index >= 0)
            return &reinterpret_cast<const Entry*>(ptable + 1)[index].Value;
        return 0;
    }

private:
    const Entry& E(unsigned __int64 index) const { return reinterpret_cast<const Entry*>(pTable + 1)[index]; }

    template <class K>
    __int64 findIndexAlt(const K& key) const
    {
        if (!pTable)
            return -1;
        unsigned __int64 hashValue = AltHashF()(key) & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }

    template <class K>
    __int64 findIndexCore(const K& key, unsigned __int64 hashValue) const;

    TableType* pTable;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};

template <class C, class U, class HashF, class Allocator, class HashNode, class Entry, class Container>
class Hash
{
public:
    U* Get(const C& key);

    Container mHash;
};

typedef GFx::ASString MovieDefKey;
typedef ArrayLH<GFx::AS3::Instances::fl_events::EventDispatcher::Listener, 2, ArrayDefaultPolicy>* LoadedInfo;
typedef HashNode<MovieDefKey, LoadedInfo, GFx::ASStringHashFunctor > LoadedNode;
typedef HashsetNodeEntry<LoadedNode, LoadedNode::NodeHashF> LoadedEntry;
typedef HashSet<LoadedNode, LoadedNode::NodeHashF, LoadedNode::NodeAltHashF, AllocatorLH<MovieDefKey, 324>, LoadedEntry>
    LoadedSet;

template <>
template <>
LoadedNode* HashSetBase<LoadedNode, LoadedNode::NodeHashF, LoadedNode::NodeAltHashF, AllocatorLH<MovieDefKey, 324>,
                        LoadedEntry>::GetAlt<MovieDefKey>(const MovieDefKey& key)
{
    TableType* ptable = pTable;
    if (!ptable)
        return 0;
    unsigned __int64 hashValue = LoadedNode::NodeAltHashF()(key);
    hashValue &= ptable->SizeMask;
    __int64 index = findIndexCore(key, hashValue);
    if (index >= 0)
        return &reinterpret_cast<LoadedEntry*>(ptable + 1)[index].Value;
    return 0;
}
}
}   // namespace ns_Scaleform_HashSetBase_GetAlt_AS3_Obj_Events_All

// @f4 0x142214ed0
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Events_All {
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

namespace Instances { namespace fl_events { class EventDispatcher; } }

namespace Impl {

// src: PC_PDB_2019 0x142214ed0
template <class T, int Ind, int N, class Arg>
Value GetMethodDefArg(StringManager& sm);

template <>
Value GetMethodDefArg<Instances::fl_events::EventDispatcher, 3, 1, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Events_All

// @f4 0x142214f80
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Events_All_2 {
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

namespace Instances { namespace fl_events {
class EventDispatcher
{
};
}}

// src: PC_PDB_2019 0x142214f80
template <>
Value Impl::GetMethodDefArg<Instances::fl_events::EventDispatcher, 0, 1, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Events_All_2

// @f4 0x1422152d0
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Events_All_3 {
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

namespace Instances { namespace fl_events {
class NetStatusEvent
{
};
}}

// src: PC_PDB_2019 0x1422152d0
template <>
Value Impl::GetMethodDefArg<Instances::fl_events::NetStatusEvent, 1, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_AS3_Obj_Events_All_3

// @f4 0x142215500
namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Events_All {
// src: PC_PDB_2019 0x142215500
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_events::AsyncErrorEvent>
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
namespace fl_events
{

class AsyncErrorEvent : public Object
{
};

}   // namespace fl_events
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

template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_events::AsyncErrorEvent>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_events::AsyncErrorEvent>);
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Events_All

// @f4 0x142215510
namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Events_All_2 {
namespace Scaleform {

template <class T>
class Pickable {
public:
    T* pV;
};

namespace GFx {
namespace AS3 {

class Object {};

namespace Instances {
namespace fl_events {

class AppLifecycleEvent : public Object {};

}  // namespace fl_events
}  // namespace Instances

class Value {
public:
    void Pick(Object* obj);

    template <class T>
    void Pick(Pickable<T> v);
};

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

// src: PC_PDB_2019 0x142215510
template <>
void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_events::AppLifecycleEvent>(
    Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_events::AppLifecycleEvent> v) {
    this->Pick(v.pV);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Events_All_2

// @f4 0x142215520
namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Events_All_3 {
// src: PC_PDB_2019 0x142215520
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_events::Event>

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

namespace Instances { namespace fl_events {

class Event : public Object
{
};

} } // namespace Instances::fl_events

} } // namespace GFx::AS3

template <>
void GFx::AS3::Value::Pick<GFx::AS3::Instances::fl_events::Event>(
    Pickable<GFx::AS3::Instances::fl_events::Event> v)
{
    Pick(v.GetPtr());
}

} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Events_All_3

// @f4 0x142215530
namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Events_All_4 {
// src: PC_PDB_2019 0x142215530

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
namespace fl_events
{

class ErrorEvent : public Object
{
};

}  // namespace fl_events
}  // namespace Instances

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_events::ErrorEvent>(
    Scaleform::GFx::AS3::Pickable<Scaleform::GFx::AS3::Instances::fl_events::ErrorEvent>);
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Events_All_4

// @f4 0x142215540
namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_events_Event {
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
namespace fl_events
{
class FocusEvent : public Object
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

// src: PC_PDB_2019 0x142215540
template <class T>
void Value::Pick(Pickable<T> v)
{
    Pick(v.GetPtr());
}

template void Value::Pick<Instances::fl_events::FocusEvent>(Pickable<Instances::fl_events::FocusEvent>);

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_events_Event

// @f4 0x142215550
namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Events_All_5 {
// src: PC_PDB_2019 0x142215550
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher>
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
namespace fl_events
{

class EventDispatcher : public Object
{
};

}   // namespace fl_events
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

template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher>);
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Events_All_5

// @f4 0x142215560
namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Events_All_6 {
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
namespace fl_events
{
class GestureEvent : public Object
{
};
}
}

template <class T>
void Value::Pick(Pickable<T> p)
{
    Pick(p.pV);
}

// src: PC_PDB_2019 0x142215560
template void Value::Pick<Instances::fl_events::GestureEvent>(Pickable<Instances::fl_events::GestureEvent> p);
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Events_All_6

// @f4 0x142215570
namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Events_All_7 {
// src: PC_PDB_2019 0x142215570

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class Object;

// A thin wrapper the generated accessors use to hand one AS3 object over.
template <class T>
class Pickable
{
public:
    T* pObject;
};

class Value
{
public:
    void Pick(Object* pObject);

    template <class T>
    void Pick(Pickable<T> p)
    {
        Pick((Object*)p.pObject);
    }
};

namespace Instances
{
namespace fl_events
{
class GeolocationEvent;
}
} // namespace Instances

template void Value::Pick(Pickable<Instances::fl_events::GeolocationEvent>);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Events_All_7

// @f4 0x142215580
namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Events_All_8 {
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
namespace fl_events
{
class IOErrorEvent : public Object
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

// src: PC_PDB_2019 0x142215580
template <class T>
void Value::Pick(Pickable<T> v)
{
    Pick(v.GetPtr());
}

template void Value::Pick<Instances::fl_events::IOErrorEvent>(Pickable<Instances::fl_events::IOErrorEvent>);

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Events_All_8

// @f4 0x142215590
namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Events_All_9 {
// src: PC_PDB_2019 0x142215590

// The Scaleform AS3 value type is not part of the shared headers, so the part of it this
// template instantiation needs is declared here.

namespace Scaleform
{

// A pointer that hands ownership of the object over to the value it is picked into.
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

// The base of every AS3 object.
class Object
{
public:
    virtual void Unk_00();

    unsigned __int64 m_state;     // 0x08
};

// An AS3 value: the type flags, the extra word and the payload.
class Value
{
public:
    // Takes ownership of the object the pickable hands over.
    template <class T>
    void Pick(Pickable<T> v)
    {
        Pick(v.pV);
    }

    void Pick(Object* pObject);

    unsigned long Flags;          // 0x00
    unsigned __int64 Bonus;       // 0x08
    unsigned __int64 value[2];    // 0x10
};

namespace Instances
{
namespace fl_events
{

// The event the Flash player sends when the input method editor state changes.
class IMEEvent : public Object
{
public:
    unsigned __int64 m_data;      // 0x10
};

}  // namespace fl_events
}  // namespace Instances

template void Value::Pick<Instances::fl_events::IMEEvent>(Pickable<Instances::fl_events::IMEEvent> v);

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Events_All_9

// @f4 0x1422155a0
namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Events_All_10 {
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
namespace fl_events
{
class MouseEvent : public Object
{
};
}
}

template <class T>
void Value::Pick(Pickable<T> p)
{
    Pick(p.pV);
}

// src: PC_PDB_2019 0x1422155a0
template void Value::Pick<Instances::fl_events::MouseEvent>(Pickable<Instances::fl_events::MouseEvent> p);
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Events_All_10

// @f4 0x1422155b0
namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Events_All_11 {
// src: PC_PDB_2019 0x1422155b0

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
namespace fl_events
{

class KeyboardEvent : public Object
{
};

}  // namespace fl_events
}  // namespace Instances

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_events::KeyboardEvent>(
    Scaleform::GFx::AS3::Pickable<Scaleform::GFx::AS3::Instances::fl_events::KeyboardEvent>);
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Events_All_11

// @f4 0x1422155c0
namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Events_All_12 {
// src: PC_PDB_2019 0x1422155c0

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
namespace fl_events
{
class PressAndTapGestureEvent;
}
} // namespace Instances

template void Value::Pick(Scaleform::Pickable<Instances::fl_events::PressAndTapGestureEvent>);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Events_All_12

// @f4 0x1422155d0
namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Events_All_13 {
// src: PC_PDB_2019 0x1422155d0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_events::NetStatusEvent>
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
namespace fl_events
{

class NetStatusEvent : public Object
{
};

}   // namespace fl_events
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

template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_events::NetStatusEvent>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_events::NetStatusEvent>);
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Events_All_13

// @f4 0x1422155e0
namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Events_All_14 {
// src: PC_PDB_2019 0x1422155e0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_events::StageOrientationEvent>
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
namespace fl_events
{

class StageOrientationEvent : public Object
{
};

}   // namespace fl_events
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

template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_events::StageOrientationEvent>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_events::StageOrientationEvent>);
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Events_All_14

// @f4 0x1422155f0
namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Events_All_15 {
// src: PC_PDB_2019 0x1422155f0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_events::ProgressEvent>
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
namespace fl_events
{

class ProgressEvent : public Object
{
};

}   // namespace fl_events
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

template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_events::ProgressEvent>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_events::ProgressEvent>);
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Events_All_15

// @f4 0x142215600
namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Events_All_16 {
// src: PC_PDB_2019 0x142215600
//
// Scaleform::GFx::AS3::Value::Pick<fl_events::TextEvent>: a pickable instance is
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
				namespace fl_events
				{
					class TextEvent : public Object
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

template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_events::TextEvent>(
	Scaleform::GFx::AS3::Pickable<Scaleform::GFx::AS3::Instances::fl_events::TextEvent> a_value);
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Events_All_16

// @f4 0x142215610
namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Events_All_17 {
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
namespace fl_events
{
class StatusEvent : public Object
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

// src: PC_PDB_2019 0x142215610
template <class T>
void Value::Pick(Pickable<T> v)
{
    Pick(v.GetPtr());
}

template void Value::Pick<Instances::fl_events::StatusEvent>(Pickable<Instances::fl_events::StatusEvent>);

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Events_All_17

// @f4 0x142215620
namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Events_All_18 {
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
    namespace fl_events
    {
        class TouchEvent : public Object
        {
        };
    }
}

template <class T>
void Value::Pick(Pickable<T> p)
{
    Pick(p.pV);
}

// src: PC_PDB_2019 0x142215620
template void Value::Pick<Instances::fl_events::TouchEvent>(Pickable<Instances::fl_events::TouchEvent> p);
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Events_All_18

// @f4 0x142215630
namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Events_All_19 {
// src: PC_PDB_2019 0x142215630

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
namespace fl_events
{

class TimerEvent : public Object
{
};

}  // namespace fl_events
}  // namespace Instances

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_events::TimerEvent>(
    Scaleform::GFx::AS3::Pickable<Scaleform::GFx::AS3::Instances::fl_events::TimerEvent>);
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Events_All_19

// @f4 0x142215640
namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Events_All_20 {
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
    namespace fl_events
    {
        class TransformGestureEvent : public Object
        {
        };
    }
}

template <class T>
void Value::Pick(Pickable<T> p)
{
    Pick(p.pV);
}

// src: PC_PDB_2019 0x142215640
template void Value::Pick<Instances::fl_events::TransformGestureEvent>(Pickable<Instances::fl_events::TransformGestureEvent> p);
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Events_All_20

// @f4 0x142215650
namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Events_All_21 {
// src: PC_PDB_2019 0x142215650
namespace Scaleform { namespace GFx { namespace AS3 {

class Object
{
};

class Value
{
public:
    void Pick(Object* object);
};

struct Pickable
{
    Object* m_object;
};

}}}

void Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Events_All(Scaleform::GFx::AS3::Value* self, Scaleform::GFx::AS3::Pickable v)
{
    self->Pick(v.m_object);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_AS3_Obj_Events_All_21

// @f4 0x142215660
namespace ns_Scaleform_GFx_AS3_ReadArg_Scaleform_GFx_AS3_Instances_fl_events_Event {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM;
struct TypeInfo;
extern const TypeInfo Scaleform_GFx_AS3_fl_events_EventTI;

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

namespace Instances { namespace fl_events { class Event; } }

// src: PC_PDB_2019 0x142215660
template <class T>
void ReadArg(VM& vm, unsigned int n, T& result, unsigned int argc, const Value* argv);

template <>
void ReadArg<Instances::fl_events::Event*>(VM& vm, unsigned int n, Instances::fl_events::Event*& result, unsigned int argc, const Value* argv)
{
    if (argc > n)
    {
        Value v;
        Impl::CoerceInternal(vm, Scaleform_GFx_AS3_fl_events_EventTI, v, argv[n]);
        result = static_cast<Instances::fl_events::Event*>(v.pObject);
    }
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_ReadArg_Scaleform_GFx_AS3_Instances_fl_events_Event

// @f4 0x142215740
namespace ns_Scaleform_HashSetBase_add_AS3_Obj_Events_All {
extern "C" {
void __fastcall Scaleform_HashSetBase_CheckExpand_AS3_Obj_Events_All(void* self, void* pmemAddr);
void __fastcall Scaleform_GFx_ASStringNode_ReleaseNode(void* node);
}

namespace Scaleform {

struct ASStringNode {
    uint8_t pad00[0x18];
    uint32_t RefCount;
    uint32_t HashFlags;
};

struct ASString_142215740 {
    ASStringNode* pNode;
    ASString_142215740(const ASString_142215740& o) : pNode(o.pNode) { pNode->RefCount++; }
    void operator=(const ASString_142215740& o) {
        ASStringNode* n = o.pNode;
        n->RefCount++;
        ASStringNode* old = pNode;
        if (--old->RefCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(old);
        }
        pNode = n;
    }
};

struct HashNode {
    ASString_142215740 First;
    void* Second;
    HashNode(const HashNode& o) : First(o.First), Second(o.Second) {}
    void operator=(const HashNode& o) {
        First = o.First;
        Second = o.Second;
    }
};

struct Entry {
    intptr_t NextInChain;
    HashNode Value;
    Entry(const Entry& o) : NextInChain(o.NextInChain), Value(o.Value) {}
    void SetValue(const HashNode& key) { Value = key; }
};

struct TableType {
    size_t EntryCount;
    size_t SizeMask;
    Entry Entries[1];
};

struct HashSetBase {
    TableType* pTable;
    Entry& E(size_t index) { return pTable->Entries[index]; }
    void add(void* pmemAddr, const HashNode& key, size_t hashValue);
};

// Inserts an ASString-keyed node into the coalesced hash set.
// src: PC_PDB_2019 0x142215740
void HashSetBase::add(void* pmemAddr, const HashNode& key, size_t hashValue) {
    Scaleform_HashSetBase_CheckExpand_AS3_Obj_Events_All(this, pmemAddr);
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;
    Entry* pe = &E(hashValue);
    if (pe->NextInChain == -2) {
        pe->NextInChain = -1;
        pe->Value.First.pNode = key.First.pNode;
        pe->Value.First.pNode->RefCount++;
        pe->Value.Second = key.Second;
    } else {
        size_t blankIndex = hashValue;
        do {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (E(blankIndex).NextInChain != -2);
        Entry* pblank = &E(blankIndex);
        size_t naturalIndex = pe->Value.First.pNode->HashFlags & pTable->SizeMask;
        if (naturalIndex == hashValue) {
            new (pblank) Entry(*pe);
            pe->SetValue(key);
            pe->NextInChain = (intptr_t)blankIndex;
        } else {
            Entry* pprev = &E(naturalIndex);
            while (pprev->NextInChain != (intptr_t)hashValue) {
                pprev = &E(pprev->NextInChain);
            }
            new (pblank) Entry(*pe);
            pprev->NextInChain = (intptr_t)blankIndex;
            pe->SetValue(key);
            pe->NextInChain = -1;
        }
    }
}

} // namespace Scaleform
}   // namespace ns_Scaleform_HashSetBase_add_AS3_Obj_Events_All

// @f4 0x1422158b0
namespace ns_Scaleform_HashSetBase_add_AS3_Obj_Events_All_2 {
extern "C" {
void __fastcall Scaleform_HashSetBase_setRawCapacity_AS3_Obj_Events_All(void* self, void* pmemAddr, size_t newSize);
void __fastcall Scaleform_GFx_ASStringNode_ReleaseNode(void* node);
}

namespace Scaleform {

struct ASStringNode {
    uint8_t pad00[0x18];
    uint32_t RefCount;
    uint32_t HashFlags;
};

struct ASString_1422158b0 {
    ASStringNode* pNode;
    ASString_1422158b0(const ASString_1422158b0& o) : pNode(o.pNode) { pNode->RefCount++; }
    void operator=(const ASString_1422158b0& o) {
        ASStringNode* n = o.pNode;
        n->RefCount++;
        ASStringNode* old = pNode;
        if (--old->RefCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(old);
        }
        pNode = n;
    }
};

struct NodeRef_1422158b0 {
    const ASString_1422158b0* pFirst;
    void* const* pSecond;
};

struct HashNode {
    ASString_1422158b0 First;
    void* Second;
    HashNode(const HashNode& o) : First(o.First), Second(o.Second) {}
    void operator=(const NodeRef_1422158b0& o) {
        First = *o.pFirst;
        Second = *o.pSecond;
    }
};

struct Entry {
    intptr_t NextInChain;
    HashNode Value;
    Entry(const Entry& o) : NextInChain(o.NextInChain), Value(o.Value) {}
    void SetValue(const NodeRef_1422158b0& key) { Value = key; }
};

struct TableType {
    size_t EntryCount;
    size_t SizeMask;
    Entry Entries[1];
};

struct HashSetBase {
    TableType* pTable;
    Entry& E(size_t index) { return pTable->Entries[index]; }
    void add(void* pmemAddr, const NodeRef_1422158b0& key, size_t hashValue);
};

// Inserts an ASString-keyed NodeRef into the coalesced hash set, expanding when over 80% full.
// src: PC_PDB_2019 0x1422158b0
void HashSetBase::add(void* pmemAddr, const NodeRef_1422158b0& key, size_t hashValue) {
    if (pTable == 0) {
        Scaleform_HashSetBase_setRawCapacity_AS3_Obj_Events_All(this, pmemAddr, 8);
    } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
        Scaleform_HashSetBase_setRawCapacity_AS3_Obj_Events_All(this, pmemAddr, (pTable->SizeMask + 1) * 2);
    }
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;
    Entry* pe = &E(hashValue);
    if (pe->NextInChain == -2) {
        pe->NextInChain = -1;
        pe->Value.First.pNode = key.pFirst->pNode;
        pe->Value.First.pNode->RefCount++;
        pe->Value.Second = *key.pSecond;
    } else {
        size_t blankIndex = hashValue;
        do {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (E(blankIndex).NextInChain != -2);
        Entry* pblank = &E(blankIndex);
        size_t naturalIndex = pe->Value.First.pNode->HashFlags & pTable->SizeMask;
        if (naturalIndex == hashValue) {
            new (pblank) Entry(*pe);
            pe->SetValue(key);
            pe->NextInChain = (intptr_t)blankIndex;
        } else {
            Entry* pprev = &E(naturalIndex);
            while (pprev->NextInChain != (intptr_t)hashValue) {
                pprev = &E(pprev->NextInChain);
            }
            new (pblank) Entry(*pe);
            pprev->NextInChain = (intptr_t)blankIndex;
            pe->SetValue(key);
            pe->NextInChain = -1;
        }
    }
}

} // namespace Scaleform
}   // namespace ns_Scaleform_HashSetBase_add_AS3_Obj_Events_All_2

// @f4 0x142215a90
namespace ns_Scaleform_HashSetBase_findIndexCore_AS3_Obj_Events_All {
namespace Scaleform
{
namespace GFx
{

// The string object an ASString handle refers to. Its cached hash sits at +0x1c.
class ASStringObj
{
    char pad00[0x1c];

public:
    unsigned int m_hash;
};

class ASString
{
public:
    const ASStringObj* m_pObj;

    size_t GetHash() const { return m_pObj->m_hash; }

    bool operator==(const ASString& other) const { return m_pObj == other.m_pObj; }
};

struct ASStringHashFunctor
{
    size_t operator()(const ASString& key) const { return key.GetHash(); }
};

} // namespace GFx

template <class T, int N>
struct AllocatorLH
{
};

template <class Key, class Value, class Hash>
struct HashNode
{
    struct NodeHashF
    {
        size_t operator()(const HashNode& node) const { return Hash()(node.First); }
    };

    struct NodeAltHashF;

    Key First;
    Value Second;
};

template <class Node, class Hash>
class HashsetNodeEntry
{
public:
    enum { Empty = -2, EndOfChain = -1 };

    intptr_t NextInChain;
    Node Value;
};

template <class Node, class Hash, class AltHash, class Allocator, class Entry>
class HashSetBase
{
private:
    template <class Key>
    intptr_t findIndexCore(const Key& key, size_t hashValue) const;

    struct TableType
    {
        size_t EntryCount;
        size_t SizeMask;

        Entry* Entries() { return reinterpret_cast<Entry*>(this + 1); }
    };

    TableType* pTable;
};

typedef HashNode<GFx::ASString, void*, GFx::ASStringHashFunctor> AStringNode;
typedef HashsetNodeEntry<AStringNode, AStringNode::NodeHashF> AStringEntry;
typedef HashSetBase<AStringNode, AStringNode::NodeHashF, AStringNode::NodeAltHashF,
                    AllocatorLH<GFx::ASString, 324>, AStringEntry> AStringHashSet;

// src: PC_PDB_2019 0x142215a90
template <>
template <>
intptr_t AStringHashSet::findIndexCore<GFx::ASString>(const GFx::ASString& key, size_t hashValue) const
{
    TableType* table = pTable;
    intptr_t index = hashValue;
    const AStringEntry* entry = &table->Entries()[index];

    if (entry->NextInChain != AStringEntry::Empty &&
        (GFx::ASStringHashFunctor()(entry->Value.First) & table->SizeMask) == hashValue)
    {
        for (;;)
        {
            if ((GFx::ASStringHashFunctor()(entry->Value.First) & table->SizeMask) == hashValue &&
                entry->Value.First == key)
                return index;

            index = entry->NextInChain;
            if (index == AStringEntry::EndOfChain)
                break;
            entry = &table->Entries()[index];
        }
    }

    return AStringEntry::EndOfChain;
}
} // namespace Scaleform
}   // namespace ns_Scaleform_HashSetBase_findIndexCore_AS3_Obj_Events_All

// @f4 0x142216450
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Events_All {
// src: PC_PDB_2019 0x142216450 (AS3 UnboxArgV1<Value const, Instances::...>::UnboxArgV1)
void Scaleform_GFx_AS3_Value_ReleaseInternal(void *object) throw();
extern char Scaleform_GFx_AS3_fl_display_InteractiveObjectTI[];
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
UnboxArg *Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Events_All(UnboxArg *self, VM *vm, void *second, unsigned int hasValue, const Value *value, void *const *initial)
{
    self->vm = vm;
    self->second = second;
    self->object = *initial;
    if (hasValue) {
        Value tmp;
        Impl::CoerceInternal(*vm, *reinterpret_cast<const TypeInfo *>(Scaleform_GFx_AS3_fl_display_InteractiveObjectTI), tmp, *value);
        self->object = tmp.Object;
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Events_All

// @f4 0x1422164e0
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Events_All_2 {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM { public: char pad00[0xa8]; bool HandleException; };
struct TypeInfo { char pad[1]; };
extern TypeInfo Scaleform_GFx_AS3_fl_events_EventTI;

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

namespace Instances { namespace fl_events { class Event; } }

template <class T> struct DefArgs1 { T _0; };

template <class T0, class T1> class UnboxArgV1;

template <>
class UnboxArgV1<bool, Instances::fl_events::Event*>
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<Instances::fl_events::Event*>& da);
    VM& vm;
    Value& result;
    bool flag;
    Instances::fl_events::Event* a0;
};

// src: PC_PDB_2019 0x1422164e0
UnboxArgV1<bool, Instances::fl_events::Event*>::UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<Instances::fl_events::Event*>& da)
    : vm(vm), result(result), flag(false), a0(da._0)
{
    if (argc > 0)
    {
        Value r;
        Impl::CoerceInternal(vm, Scaleform_GFx_AS3_fl_events_EventTI, r, argv[0]);
        a0 = (Instances::fl_events::Event*)r.object;
    }
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_AS3_Obj_Events_All_2

// @f4 0x142216570
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_AccelerometerEvent_ctor {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(ConstructedObject* object);

extern const char Scaleform_GFx_AS3_ClassTraits_fl_events_AccelerometerEvent_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* Scaleform_GFx_AS3_ClassTraits_fl_events_AccelerometerEvent_ctor(ConstructedObject* object)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(object);
    object->vtable = &Scaleform_GFx_AS3_ClassTraits_fl_events_AccelerometerEvent_vftable;
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_AccelerometerEvent_ctor

// @f4 0x1422165a0
namespace ns_Scaleform_GFx_AS3_Classes_fl_events_AccelerometerEvent_ctor {
extern uint8_t Scaleform_GFx_AS3_Classes_fl_events_AccelerometerEvent_vftable[];
extern void Scaleform_GFx_AS3_Class_ctor(void);

uint64_t * Scaleform_GFx_AS3_Classes_fl_events_AccelerometerEvent_ctor(uint64_t *argument1)
{
  Scaleform_GFx_AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Classes_fl_events_AccelerometerEvent_vftable);
  argument1[10] = (uint64_t)"update";
  return argument1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_events_AccelerometerEvent_ctor

// @f4 0x1422165d0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_AccelerometerEvent_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_events_AccelerometerEvent_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_events_AccelerometerEvent_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_events_AccelerometerEvent_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_AccelerometerEvent_ctor

// @f4 0x142216600
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_AccelerometerEvent_ctor {
struct Object_142216d30;

extern const char Scaleform_GFx_AS3_Instances_fl_events_Event_vftable;
extern const char Scaleform_GFx_AS3_Instances_fl_events_AccelerometerEvent_vftable;

struct Counted {
    uint8_t unk00[0x18];
    uint32_t refCount;
};

struct Object_142216600 {
    uint8_t unk00[0x208];
    char* unk208;
};

struct Mid {
    uint8_t unk00[0x10];
    Object_142216600* unk10;
};

struct Outer {
    uint8_t unk00[0x80];
    Mid* unk80;
};

struct Target {
    const void* vtable;
    uint8_t unk08[0x20];
    Outer* unk28;
    uint8_t unk30[0x10];
    Counted* unk40;
    void* unk48;
    void* unk50;
    uint32_t unk58;
    uint8_t unk5c;
};
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(Object_142216d30*);

Target* Scaleform_GFx_AS3_Instances_fl_events_AccelerometerEvent_ctor(Target* object)
{
    Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits((Object_142216d30*)object);
    object->vtable = &Scaleform_GFx_AS3_Instances_fl_events_Event_vftable;

    Outer* outer = object->unk28;
    Mid* mid = outer->unk80;
    Object_142216600* buffer = mid->unk10;
    char* bytes = buffer->unk208;
    void* zero = 0;
    Counted* counted = (Counted*)(bytes + 0x40);

    object->unk40 = counted;
    ++counted->refCount;
    object->unk48 = zero;
    (&object->unk50)[0] = zero;
    object->unk5c &= 0xc0;
    const void* finalVtable = &Scaleform_GFx_AS3_Instances_fl_events_AccelerometerEvent_vftable;
    object->unk58 = 2;
    object->vtable = finalVtable;

    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_AccelerometerEvent_ctor

// @f4 0x142216670
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_ActivityEvent_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_events_ActivityEvent_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_events_ActivityEvent_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_events_ActivityEvent_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_ActivityEvent_ctor

// @f4 0x1422166a0
namespace ns_Scaleform_GFx_AS3_Classes_fl_events_ActivityEvent_ctor {
extern uint8_t Scaleform_GFx_AS3_Classes_fl_events_ActivityEvent_vftable[];
extern void Scaleform_GFx_AS3_Class_ctor(void);

uint64_t * Scaleform_GFx_AS3_Classes_fl_events_ActivityEvent_ctor(uint64_t *argument1)
{
  Scaleform_GFx_AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Classes_fl_events_ActivityEvent_vftable);
  argument1[10] = (uint64_t)"activity";
  return argument1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_events_ActivityEvent_ctor

// @f4 0x1422166d0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_AppLifecycleEvent_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_events_AppLifecycleEvent_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_events_AppLifecycleEvent_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_events_AppLifecycleEvent_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_AppLifecycleEvent_ctor

// @f4 0x142216700
namespace ns_Scaleform_GFx_AS3_Classes_fl_events_AppLifecycleEvent_ctor {
extern uint8_t Scaleform_GFx_AS3_Classes_fl_events_AppLifecycleEvent_vftable[];
extern void Scaleform_GFx_AS3_Class_ctor(void);

uint64_t * Scaleform_GFx_AS3_Classes_fl_events_AppLifecycleEvent_ctor(uint64_t *argument1)
{
  Scaleform_GFx_AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Classes_fl_events_AppLifecycleEvent_vftable);
  argument1[10] = (uint64_t)"onPause";
  argument1[0xb] = (uint64_t)"onResume";
  return argument1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_events_AppLifecycleEvent_ctor

// @f4 0x142216740
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_AppLifecycleEvent_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_events_AppLifecycleEvent_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_events_AppLifecycleEvent_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_events_AppLifecycleEvent_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_AppLifecycleEvent_ctor

// @f4 0x142216830
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_AsyncErrorEvent_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_events_AsyncErrorEvent_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_events_AsyncErrorEvent_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_events_AsyncErrorEvent_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_AsyncErrorEvent_ctor

// @f4 0x142216860
namespace ns_Scaleform_GFx_AS3_Classes_fl_events_AsyncErrorEvent_ctor {
extern uint8_t Scaleform_GFx_AS3_Classes_fl_events_AsyncErrorEvent_vftable[];
extern void Scaleform_GFx_AS3_Class_ctor(void);

uint64_t * Scaleform_GFx_AS3_Classes_fl_events_AsyncErrorEvent_ctor(uint64_t *argument1)
{
  Scaleform_GFx_AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Classes_fl_events_AsyncErrorEvent_vftable);
  argument1[10] = (uint64_t)"asyncError";
  return argument1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_events_AsyncErrorEvent_ctor

// @f4 0x142216890
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_AsyncErrorEvent_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_events_AsyncErrorEvent_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_events_AsyncErrorEvent_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_events_AsyncErrorEvent_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_AsyncErrorEvent_ctor

// @f4 0x1422168c0
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_AsyncErrorEvent_ctor {
extern uint8_t Scaleform_GFx_AS3_Instances_fl_events_AsyncErrorEvent_vftable[];
extern void Scaleform_GFx_AS3_Instances_fl_events_TextEvent_ctor(void);

uint64_t * Scaleform_GFx_AS3_Instances_fl_events_AsyncErrorEvent_ctor(uint64_t *argument1)
{
  Scaleform_GFx_AS3_Instances_fl_events_TextEvent_ctor();
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Instances_fl_events_AsyncErrorEvent_vftable);
  argument1[0xe] = 0;
  return argument1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_AsyncErrorEvent_ctor

// @f4 0x142216900
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_ContextMenuEvent_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_events_ContextMenuEvent_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_events_ContextMenuEvent_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_events_ContextMenuEvent_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_ContextMenuEvent_ctor

// @f4 0x142216930
namespace ns_Scaleform_GFx_AS3_Classes_fl_events_ContextMenuEvent_ctor {
extern uint8_t Scaleform_GFx_AS3_Classes_fl_events_ContextMenuEvent_vftable[];
extern void Scaleform_GFx_AS3_Class_ctor(void);

uint64_t * Scaleform_GFx_AS3_Classes_fl_events_ContextMenuEvent_ctor(uint64_t *argument1)
{
  Scaleform_GFx_AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Classes_fl_events_ContextMenuEvent_vftable);
  argument1[10] = (uint64_t)"menuItemSelect";
  argument1[0xb] = (uint64_t)"menuSelect";
  return argument1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_events_ContextMenuEvent_ctor

// @f4 0x142216970
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_DataEvent_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_events_DataEvent_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_events_DataEvent_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_events_DataEvent_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_DataEvent_ctor

// @f4 0x1422169a0
namespace ns_Scaleform_GFx_AS3_Classes_fl_events_DataEvent_ctor {
extern uint8_t string_1534[];
extern uint8_t Scaleform_GFx_AS3_Classes_fl_events_DataEvent_vftable[];
extern void Scaleform_GFx_AS3_Class_ctor(void);

uint64_t * Scaleform_GFx_AS3_Classes_fl_events_DataEvent_ctor(uint64_t *argument1)
{
  Scaleform_GFx_AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Classes_fl_events_DataEvent_vftable);
  argument1[10] = reinterpret_cast<uint64_t>(string_1534);
  argument1[0xb] = (uint64_t)"uploadCompleteData";
  return argument1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_events_DataEvent_ctor

// @f4 0x1422169e0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_ErrorEvent_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_events_ErrorEvent_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_events_ErrorEvent_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_events_ErrorEvent_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_ErrorEvent_ctor

// @f4 0x142216a10
namespace ns_Scaleform_GFx_AS3_Classes_fl_events_ErrorEvent_ctor {
extern uint8_t Scaleform_GFx_AS3_Classes_fl_events_ErrorEvent_vftable[];
extern void Scaleform_GFx_AS3_Class_ctor(void);

uint64_t * Scaleform_GFx_AS3_Classes_fl_events_ErrorEvent_ctor(uint64_t *argument1)
{
  Scaleform_GFx_AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Classes_fl_events_ErrorEvent_vftable);
  argument1[10] = (uint64_t)"error";
  return argument1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_events_ErrorEvent_ctor

// @f4 0x142216a40
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_ErrorEvent_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_events_ErrorEvent_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_events_ErrorEvent_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_events_ErrorEvent_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_ErrorEvent_ctor

// @f4 0x142216a70
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_ErrorEvent_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_events_ErrorEvent_vftable[];
void Scaleform_GFx_AS3_Instances_fl_events_TextEvent_ctor(void*);

void* Scaleform_GFx_AS3_Instances_fl_events_ErrorEvent_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_Instances_fl_events_TextEvent_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_Instances_fl_events_ErrorEvent_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_ErrorEvent_ctor

// @f4 0x142216aa0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_Event_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_events_Event_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_events_Event_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_events_Event_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_Event_ctor

// @f4 0x142216ad0
namespace ns_Scaleform_GFx_AS3_Classes_fl_events_Event_ctor {
extern uint8_t string_803[];
extern uint8_t string_2410[];
extern uint8_t Scaleform_GFx_AS3_Classes_fl_events_Event_vftable[];
extern uint8_t string_2503[];
extern void Scaleform_GFx_AS3_Class_ctor(void);

uint64_t * Scaleform_GFx_AS3_Classes_fl_events_Event_ctor(uint64_t *argument1)
{
  Scaleform_GFx_AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Classes_fl_events_Event_vftable);
  argument1[10] = (uint64_t)"activate";
  argument1[0xb] = (uint64_t)"added";
  argument1[0xc] = (uint64_t)"addedToStage";
  argument1[0xd] = (uint64_t)"cancel";
  argument1[0xe] = (uint64_t)"change";
  argument1[0xf] = (uint64_t)"close";
  argument1[0x10] = (uint64_t)"closing";
  argument1[0x11] = (uint64_t)"complete";
  argument1[0x12] = (uint64_t)"connect";
  argument1[0x13] = (uint64_t)"deactivate";
  argument1[0x14] = (uint64_t)"displaying";
  argument1[0x15] = (uint64_t)"enterFrame";
  argument1[0x16] = (uint64_t)"exiting";
  argument1[0x17] = (uint64_t)"exitFrame";
  argument1[0x18] = (uint64_t)"frameConstructed";
  argument1[0x19] = (uint64_t)"fullScreen";
  argument1[0x1a] = (uint64_t)"htmlBoundsChange";
  argument1[0x1b] = (uint64_t)"htmlDOMInitialize";
  argument1[0x1c] = (uint64_t)"htmlRender";
  argument1[0x1d] = reinterpret_cast<uint64_t>(string_2503);
  argument1[0x1e] = reinterpret_cast<uint64_t>(string_2410);
  argument1[0x1f] = (uint64_t)"locationChange";
  argument1[0x20] = (uint64_t)"mouseLeave";
  argument1[0x21] = (uint64_t)"networkChange";
  argument1[0x22] = reinterpret_cast<uint64_t>(string_803);
  argument1[0x23] = (uint64_t)"removed";
  argument1[0x24] = (uint64_t)"removedFromStage";
  argument1[0x25] = (uint64_t)"render";
  argument1[0x26] = (uint64_t)"resize";
  argument1[0x27] = (uint64_t)"scroll";
  argument1[0x28] = (uint64_t)"select";
  argument1[0x29] = (uint64_t)"soundComplete";
  argument1[0x2a] = (uint64_t)"tabChildrenChange";
  argument1[0x2b] = (uint64_t)"tabEnabledChange";
  argument1[0x2c] = (uint64_t)"tabIndexChange";
  argument1[0x2d] = (uint64_t)"unload";
  argument1[0x2e] = (uint64_t)"userIdle";
  argument1[0x2f] = (uint64_t)"userPresent";
  return argument1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_events_Event_ctor

// @f4 0x142216d00
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_Event_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_events_Event_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_events_Event_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_events_Event_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_Event_ctor

// @f4 0x142216d30
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_Event_ctor {
struct RefCounted {
    uint8_t unk00[0x18];
    long refCount;
};

struct Inner {
    uint8_t unk00[0x208];
    uint8_t* ptr208;
};

struct Mid {
    uint8_t unk00[0x10];
    Inner* inner;
};

struct Outer {
    uint8_t unk00[0x80];
    Mid* mid;
};

struct Object_142216d30 {
    const void* vtable;
    uint8_t unk08[0x28 - 0x08];
    Outer* outer;
    uint8_t unk30[0x40 - 0x30];
    RefCounted* ref;
    uint64_t unk48;
    uint64_t unk50;
    uint32_t unk58;
    uint8_t flags5c;
};

void Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(Object_142216d30* object);

extern const char Scaleform_GFx_AS3_Instances_fl_events_Event_vftable;

Object_142216d30* Scaleform_GFx_AS3_Instances_fl_events_Event_ctor(Object_142216d30* object)
{
    Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(object);
    object->vtable = &Scaleform_GFx_AS3_Instances_fl_events_Event_vftable;
    Outer* outer = object->outer;
    Mid* mid = outer->mid;
    Inner* inner = mid->inner;
    RefCounted* ref = (RefCounted*)(inner->ptr208 + 0x40);
    object->ref = ref;
    ++ref->refCount;
    uint64_t* qwords = (uint64_t*)object;
    qwords[9] = 0;
    qwords[10] = 0;
    object->flags5c &= 0xc0;
    object->unk58 = 2;
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_Event_ctor

// @f4 0x142216d90
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor

// @f4 0x142216dc0
namespace ns_Scaleform_GFx_AS3_Classes_fl_events_EventDispatcher_ctor {
// src: PC_PDB_2019 0x142216dc0
extern "C" uint8_t Scaleform_GFx_AS3_Classes_fl_events_EventDispatcher_vftable[];
extern "C" void* Scaleform_GFx_AS3_Class_ctor(void* self, void* t);
struct Class { void* vtable; uint8_t pad[0x48]; void* traits1; void* traits2; };
void* Scaleform_GFx_AS3_Classes_fl_events_EventDispatcher_ctor(Class* self, void* t)
{
    Scaleform_GFx_AS3_Class_ctor(self, t);
    self->vtable = Scaleform_GFx_AS3_Classes_fl_events_EventDispatcher_vftable;
    self->traits1 = nullptr;
    self->traits2 = nullptr;
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_events_EventDispatcher_ctor

// @f4 0x142216df0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor

// @f4 0x142216e20
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ctor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    void* m40; // +0x40
    void* m48; // +0x48
    unsigned char m50; // +0x50
};

struct Object2
{
    uint8_t pad0[0x80];
    void* m80; // +0x80
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_vftable[];
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(void*, void*);

void* Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ctor(Object* apArg1, Object2* apArg2)
{
    Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(apArg1, apArg2);
    apArg1->m0 = Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_vftable;
    apArg1->m40 = apArg2->m80;
    apArg1->m48 = 0;
    apArg1->m50 = 1;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ctor

// @f4 0x142216e80
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_EventPhase_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_events_EventPhase_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_events_EventPhase_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_events_EventPhase_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_EventPhase_ctor

// @f4 0x142216eb0
namespace ns_Scaleform_GFx_AS3_Classes_fl_events_EventPhase_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    int m50; // +0x50
    int m54; // +0x54
    int m58; // +0x58
};

extern unsigned char Scaleform_GFx_AS3_Classes_fl_events_EventPhase_vftable[];
void Scaleform_GFx_AS3_Class_ctor(void*);

void* Scaleform_GFx_AS3_Classes_fl_events_EventPhase_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_Class_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_Classes_fl_events_EventPhase_vftable;
    apArg1->m50 = 2;
    apArg1->m54 = 3;
    apArg1->m58 = 1;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_events_EventPhase_ctor

// @f4 0x142216ef0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_FocusEvent_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_events_FocusEvent_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_events_FocusEvent_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_events_FocusEvent_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_FocusEvent_ctor

// @f4 0x142216f20
namespace ns_Scaleform_GFx_AS3_Classes_fl_events_FocusEvent_ctor {
extern uint8_t Scaleform_GFx_AS3_Classes_fl_events_FocusEvent_vftable[];
extern void Scaleform_GFx_AS3_Class_ctor(void);

uint64_t * Scaleform_GFx_AS3_Classes_fl_events_FocusEvent_ctor(uint64_t *argument1)
{
  Scaleform_GFx_AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Classes_fl_events_FocusEvent_vftable);
  argument1[10] = (uint64_t)"focusIn";
  argument1[0xb] = (uint64_t)"focusOut";
  argument1[0xc] = (uint64_t)"keyFocusChange";
  argument1[0xd] = (uint64_t)"mouseFocusChange";
  return argument1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_events_FocusEvent_ctor

// @f4 0x142216f70
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_FocusEvent_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_events_FocusEvent_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_events_FocusEvent_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_events_FocusEvent_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_FocusEvent_ctor

// @f4 0x142216fa0
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_ctor {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x20];
    Object2* m28; // +0x28
    uint8_t pad30[0x10];
    void* m40; // +0x40
    void* m48; // +0x48
    void* m50; // +0x50
    int m58; // +0x58
    unsigned char m5c; // +0x5c
    uint8_t pad5d[0x3];
    unsigned char m60; // +0x60
    uint8_t pad61[0x3];
    int m64; // +0x64
    void* m68; // +0x68
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x10];
    Object4* m10; // +0x10
};

struct Object4
{
    uint8_t pad0[0x208];
    Object5* m208; // +0x208
};

struct Object5
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

struct Object6
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_events_Event_vftable[];
extern unsigned char Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_vftable[];
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(void*);

void* Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_Instances_fl_events_Event_vftable;
    unsigned char* hoist0 = &apArg1->m28->m80->m10->m208->m40;
    (&apArg1->m40)[0] = hoist0;
    Object6* sub = (Object6*)hoist0;
    ++sub->m18;
    apArg1->m48 = 0;
    apArg1->m50 = 0;
    (&apArg1->m5c)[0] &= -0x40;
    apArg1->m0 = Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_vftable;
    apArg1->m58 = 2;
    apArg1->m60 = 0;
    (&apArg1->m64)[0] = 0;
    apArg1->m68 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_ctor

// @f4 0x142217010
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_FullScreenEvent_ctor {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class VM;
struct ClassInfo;

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void* self, Scaleform::GFx::AS3::VM& vm, Scaleform::GFx::AS3::ClassInfo const& ci);
extern const void* Scaleform_GFx_AS3_ClassTraits_fl_events_FullScreenEvent_vftable;

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace ClassTraits {
namespace fl_events {

class FullScreenEvent {
public:
    const void* vtable;
    FullScreenEvent(VM& vm, ClassInfo const& ci);
};

// src: PC_PDB_2019 0x142217010
FullScreenEvent::FullScreenEvent(VM& vm, ClassInfo const& ci) {
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, ci);
    vtable = &Scaleform_GFx_AS3_ClassTraits_fl_events_FullScreenEvent_vftable;
}

} // namespace fl_events
} // namespace ClassTraits
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_FullScreenEvent_ctor

// @f4 0x142217040
namespace ns_Scaleform_GFx_AS3_Classes_fl_events_FullScreenEvent_ctor {
extern uint8_t Scaleform_GFx_AS3_Classes_fl_events_FullScreenEvent_vftable[];
extern void Scaleform_GFx_AS3_Class_ctor(void);

uint64_t * Scaleform_GFx_AS3_Classes_fl_events_FullScreenEvent_ctor(uint64_t *argument1)
{
  Scaleform_GFx_AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Classes_fl_events_FullScreenEvent_vftable);
  argument1[10] = (uint64_t)"fullScreen";
  return argument1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_events_FullScreenEvent_ctor

// @f4 0x142217070
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_GeolocationEvent_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_events_GeolocationEvent_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_events_GeolocationEvent_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_events_GeolocationEvent_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_GeolocationEvent_ctor

// @f4 0x1422170a0
namespace ns_Scaleform_GFx_AS3_Classes_fl_events_GeolocationEvent_ctor {
extern uint8_t Scaleform_GFx_AS3_Classes_fl_events_GeolocationEvent_vftable[];
extern void Scaleform_GFx_AS3_Class_ctor(void);

uint64_t * Scaleform_GFx_AS3_Classes_fl_events_GeolocationEvent_ctor(uint64_t *argument1)
{
  Scaleform_GFx_AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Classes_fl_events_GeolocationEvent_vftable);
  argument1[10] = (uint64_t)"update";
  return argument1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_events_GeolocationEvent_ctor

// @f4 0x1422170d0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_GeolocationEvent_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_events_GeolocationEvent_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_events_GeolocationEvent_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_events_GeolocationEvent_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_GeolocationEvent_ctor

// @f4 0x142217100
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_ctor {
struct Object_142216d30;

extern const char Scaleform_GFx_AS3_Instances_fl_events_Event_vftable;
extern const char Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_vftable;

struct Counted {
    uint8_t unk00[0x18];
    uint32_t refCount;
};

struct Object_142216600 {
    uint8_t unk00[0x208];
    char* unk208;
};

struct Mid {
    uint8_t unk00[0x10];
    Object_142216600* unk10;
};

struct Outer {
    uint8_t unk00[0x80];
    Mid* unk80;
};

struct Target {
    const void* vtable;
    uint8_t unk08[0x20];
    Outer* unk28;
    uint8_t unk30[0x10];
    Counted* unk40;
    void* unk48;
    void* unk50;
    uint32_t unk58;
    uint8_t unk5c;
};
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(Object_142216d30*);

Target* Scaleform_GFx_AS3_Instances_fl_events_AccelerometerEvent_ctor(Target* object)
{
    Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits((Object_142216d30*)object);
    object->vtable = &Scaleform_GFx_AS3_Instances_fl_events_Event_vftable;

    Outer* outer = object->unk28;
    Mid* mid = outer->unk80;
    Object_142216600* buffer = mid->unk10;
    char* bytes = buffer->unk208;
    void* zero = 0;
    Counted* counted = (Counted*)(bytes + 0x40);

    object->unk40 = counted;
    ++counted->refCount;
    object->unk48 = zero;
    (&object->unk50)[0] = zero;
    object->unk5c &= 0xc0;
    const void* finalVtable = &Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_vftable;
    object->unk58 = 2;
    object->vtable = finalVtable;

    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_ctor

// @f4 0x142217170
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_GestureEvent_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_events_GestureEvent_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_events_GestureEvent_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_events_GestureEvent_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_GestureEvent_ctor

// @f4 0x1422171a0
namespace ns_Scaleform_GFx_AS3_Classes_fl_events_GestureEvent_ctor {
extern uint8_t Scaleform_GFx_AS3_Classes_fl_events_GestureEvent_vftable[];
extern void Scaleform_GFx_AS3_Class_ctor(void);

uint64_t * Scaleform_GFx_AS3_Classes_fl_events_GestureEvent_ctor(uint64_t *argument1)
{
  Scaleform_GFx_AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Classes_fl_events_GestureEvent_vftable);
  argument1[10] = (uint64_t)"gestureTwoFingerTap";
  return argument1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_events_GestureEvent_ctor

// @f4 0x1422171d0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_GestureEvent_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_events_GestureEvent_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_events_GestureEvent_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_events_GestureEvent_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_GestureEvent_ctor

// @f4 0x142217200
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_ctor {
// The virtual function tables of the event classes; the shared symbols do not name them.
extern const void* const Scaleform_GFx_AS3_Instances_fl_events_Event_vftable[];
extern const void* const Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {

struct ASStringNode {
    const char* text;
    void* manager;
    ASStringNode* nextAllocation;
    uint32_t referenceCount;
};

struct ASStringManager {
    uint8_t internTable[0x208];
    ASStringNode* builtins;
};

struct VM {
    void* heap;
    void* fileLoader;
    ASStringManager* strings;
};

namespace InstanceTraits {
class Traits {
public:
    uint8_t traitData[0x80];
    VM* vm;
};
}

class ASString {
public:
    explicit ASString(ASStringNode& node) : node(&node) { ++this->node->referenceCount; }

private:
    ASStringNode* node;
};

namespace Instances { namespace fl {

class Object {
public:
    virtual ~Object();

protected:
    explicit Object(InstanceTraits::Traits& t);
    InstanceTraits::Traits* GetTraits() const { return traits; }

private:
    void* collector;
    Object* next;
    Object* prev;
    uint32_t referenceCount;
    InstanceTraits::Traits* traits;
    void* dynamicSlots;
    void* weakProxy;
};

} namespace fl_events {

template <class T>
class SPtr {
public:
    SPtr() { ptr = 0; }
private:
    T* ptr;
};

// Stands for Event's own virtual function table, which the shared symbols do not name: sets it where the
// compiler would.
class __declspec(novtable) EventTable : public fl::Object {
protected:
    explicit EventTable(InstanceTraits::Traits& t) : fl::Object(t)
    {
        *reinterpret_cast<const void* const**>(this) = Scaleform_GFx_AS3_Instances_fl_events_Event_vftable;
    }
};

class __declspec(novtable) Event : public EventTable {
protected:
    explicit Event(InstanceTraits::Traits& t)
        : EventTable(t), type(GetTraits()->vm->strings->builtins[2])
    {
        bubbles = false;
        cancelable = false;
        defaultPrevented = false;
        needsCloning = false;
        propagationStopped = false;
        immediatePropagationStopped = false;
        eventPhase = 2;
    }

private:
    ASString type;
    SPtr<fl::Object> target;
    SPtr<fl::Object> currentTarget;
    uint32_t eventPhase;
    bool bubbles : 1;
    bool cancelable : 1;
    bool defaultPrevented : 1;
    bool needsCloning : 1;
    bool propagationStopped : 1;
    bool immediatePropagationStopped : 1;
};

// Stands for GestureEvent's own virtual function table in the same way.
class __declspec(novtable) GestureEventTable : public Event {
protected:
    explicit GestureEventTable(InstanceTraits::Traits& t) : Event(t)
    {
        *reinterpret_cast<const void* const**>(this) = Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_vftable;
    }
};

class __declspec(novtable) GestureEvent : public GestureEventTable {
protected:
    explicit GestureEvent(InstanceTraits::Traits& t);

private:
    enum PhaseType { kAll, kBegin };

    bool AltKey;
    bool CtrlKey;
    bool ShiftKey;
    bool CommandKey;
    bool ControlKey;
    double LocalX;
    double LocalY;
    double StageX;
    double StageY;
    PhaseType Phase;
    bool LocalInitialized;
};

// src: PC_PDB_2019 0x142217200
GestureEvent::GestureEvent(InstanceTraits::Traits& t) : GestureEventTable(t)
{
    CtrlKey = ShiftKey = CommandKey = ControlKey = false;
    AltKey = false;
    LocalY = 0.0;
    LocalX = 0.0;
    StageY = 0.0;
    StageX = 0.0;
    Phase = kBegin;
    LocalInitialized = false;
}

} } } } }
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_ctor

// @f4 0x142217290
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_GesturePhase_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_events_GesturePhase_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_events_GesturePhase_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_events_GesturePhase_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_GesturePhase_ctor

// @f4 0x1422172c0
namespace ns_Scaleform_GFx_AS3_Classes_fl_events_GesturePhase_ctor {
extern uint8_t string_289[];
extern uint8_t string_1059[];
extern uint8_t Scaleform_GFx_AS3_Classes_fl_events_GesturePhase_vftable[];
extern void Scaleform_GFx_AS3_Class_ctor(void);

uint64_t * Scaleform_GFx_AS3_Classes_fl_events_GesturePhase_ctor(uint64_t *argument1)
{
  Scaleform_GFx_AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Classes_fl_events_GesturePhase_vftable);
  argument1[10] = reinterpret_cast<uint64_t>(string_289);
  argument1[0xb] = (uint64_t)"begin";
  argument1[0xc] = reinterpret_cast<uint64_t>(string_1059);
  argument1[0xd] = (uint64_t)"update";
  return argument1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_events_GesturePhase_ctor

// @f4 0x142217310
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_HTTPStatusEvent_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_events_HTTPStatusEvent_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_events_HTTPStatusEvent_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_events_HTTPStatusEvent_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_HTTPStatusEvent_ctor

// @f4 0x142217340
namespace ns_Scaleform_GFx_AS3_Classes_fl_events_HTTPStatusEvent_ctor {
extern uint8_t Scaleform_GFx_AS3_Classes_fl_events_HTTPStatusEvent_vftable[];
extern void Scaleform_GFx_AS3_Class_ctor(void);

uint64_t * Scaleform_GFx_AS3_Classes_fl_events_HTTPStatusEvent_ctor(uint64_t *argument1)
{
  Scaleform_GFx_AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Classes_fl_events_HTTPStatusEvent_vftable);
  argument1[10] = (uint64_t)"httpResponseStatus";
  argument1[0xb] = (uint64_t)"httpStatus";
  return argument1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_events_HTTPStatusEvent_ctor

// @f4 0x142217380
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_IEventDispatcher_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_events_IEventDispatcher_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_events_IEventDispatcher_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_events_IEventDispatcher_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_IEventDispatcher_ctor

// @f4 0x1422173b0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_IMEEvent_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_events_IMEEvent_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_events_IMEEvent_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_events_IMEEvent_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_IMEEvent_ctor

// @f4 0x1422173e0
namespace ns_Scaleform_GFx_AS3_Classes_fl_events_IMEEvent_ctor {
extern uint8_t Scaleform_GFx_AS3_Classes_fl_events_IMEEvent_vftable[];
extern void Scaleform_GFx_AS3_Class_ctor(void);

uint64_t * Scaleform_GFx_AS3_Classes_fl_events_IMEEvent_ctor(uint64_t *argument1)
{
  Scaleform_GFx_AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Classes_fl_events_IMEEvent_vftable);
  argument1[10] = (uint64_t)"imeComposition";
  return argument1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_events_IMEEvent_ctor

// @f4 0x142217410
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_IMEEvent_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_events_IMEEvent_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_events_IMEEvent_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_events_IMEEvent_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_IMEEvent_ctor

// @f4 0x142217440
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_IMEEvent_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_events_IMEEvent_vftable[];
void Scaleform_GFx_AS3_Instances_fl_events_TextEvent_ctor(void*);

void* Scaleform_GFx_AS3_Instances_fl_events_IMEEvent_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_Instances_fl_events_TextEvent_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_Instances_fl_events_IMEEvent_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_IMEEvent_ctor

// @f4 0x142217470
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_IOErrorEvent_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_events_IOErrorEvent_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_events_IOErrorEvent_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_events_IOErrorEvent_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_IOErrorEvent_ctor

// @f4 0x1422174a0
namespace ns_Scaleform_GFx_AS3_Classes_fl_events_IOErrorEvent_ctor {
extern uint8_t Scaleform_GFx_AS3_Classes_fl_events_IOErrorEvent_vftable[];
extern void Scaleform_GFx_AS3_Class_ctor(void);

uint64_t * Scaleform_GFx_AS3_Classes_fl_events_IOErrorEvent_ctor(uint64_t *argument1)
{
  Scaleform_GFx_AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Classes_fl_events_IOErrorEvent_vftable);
  argument1[10] = (uint64_t)"ioError";
  return argument1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_events_IOErrorEvent_ctor

// @f4 0x1422174d0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_IOErrorEvent_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_events_IOErrorEvent_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_events_IOErrorEvent_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_events_IOErrorEvent_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_IOErrorEvent_ctor

// @f4 0x142217500
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_IOErrorEvent_ctor {
extern uint8_t Scaleform_GFx_AS3_Instances_fl_events_IOErrorEvent_vftable[];
extern void Scaleform_GFx_AS3_Instances_fl_events_TextEvent_ctor(void);

uint64_t * Scaleform_GFx_AS3_Instances_fl_events_IOErrorEvent_ctor(uint64_t *argument1)
{
  int *value1;
  int64_t value2;

  Scaleform_GFx_AS3_Instances_fl_events_TextEvent_ctor();
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Instances_fl_events_IOErrorEvent_vftable);
  value2 = **(int64_t **)(*(int64_t *)(argument1[5] + 0x80) + 0x10);
  argument1[0xe] = value2;
  value1 = (int *)(value2 + 0x18);
  *value1 = *value1 + 1;
  return argument1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_IOErrorEvent_ctor

// @f4 0x142217550
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_KeyboardEvent_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_events_KeyboardEvent_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_events_KeyboardEvent_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_events_KeyboardEvent_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_KeyboardEvent_ctor

// @f4 0x142217580
namespace ns_Scaleform_GFx_AS3_Classes_fl_events_KeyboardEvent_ctor {
extern uint8_t Scaleform_GFx_AS3_Classes_fl_events_KeyboardEvent_vftable[];
extern void Scaleform_GFx_AS3_Class_ctor(void);

uint64_t * Scaleform_GFx_AS3_Classes_fl_events_KeyboardEvent_ctor(uint64_t *argument1)
{
  Scaleform_GFx_AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Classes_fl_events_KeyboardEvent_vftable);
  argument1[10] = (uint64_t)"keyDown";
  argument1[0xb] = (uint64_t)"keyUp";
  return argument1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_events_KeyboardEvent_ctor

// @f4 0x1422175c0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_KeyboardEvent_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_events_KeyboardEvent_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_events_KeyboardEvent_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_events_KeyboardEvent_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_KeyboardEvent_ctor

// @f4 0x1422175f0
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_ctor {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x20];
    Object2* m28; // +0x28
    uint8_t pad30[0x10];
    void* m40; // +0x40
    void* m48; // +0x48
    void* m50; // +0x50
    int m58; // +0x58
    unsigned char m5c; // +0x5c
    uint8_t pad5d[0x3];
    void* m60; // +0x60
    int m68; // +0x68
    unsigned char m6c; // +0x6c
    uint8_t pad6d[0x3];
    int m70; // +0x70
    unsigned int m74; // +0x74
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x10];
    Object4* m10; // +0x10
};

struct Object4
{
    uint8_t pad0[0x208];
    Object5* m208; // +0x208
};

struct Object5
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

struct Object6
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_events_Event_vftable[];
extern unsigned char Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_vftable[];
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(void*);

void* Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_Instances_fl_events_Event_vftable;
    unsigned char* hoist0 = &apArg1->m28->m80->m10->m208->m40;
    (&apArg1->m40)[0] = hoist0;
    Object6* sub = (Object6*)hoist0;
    ++sub->m18;
    apArg1->m48 = 0;
    apArg1->m50 = 0;
    (&apArg1->m5c)[0] &= -0x40;
    apArg1->m0 = Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_vftable;
    apArg1->m58 = 2;
    apArg1->m60 = 0;
    apArg1->m68 = 0;
    (&apArg1->m6c)[0] = 0;
    apArg1->m70 = 0xff00;
    (&apArg1->m74)[0] = 0xffffffff;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_ctor

// @f4 0x142217670
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_Listener_ctor_AS3_Obj_Events_All {
struct Value
{
    uint32_t Type;
    uint8_t pad4[0x4];
    uint64_t data0;
    uint64_t data1;
    uint64_t data2;
};

extern "C" void Scaleform_GFx_AS3_Value_AddRefWeakRef(const Value* value, uint32_t refType);
extern "C" void Scaleform_GFx_AS3_Value_AddRefInternal(const Value* value, uint32_t refType);

struct Listener
{
    uint32_t Priority;
    Value mFunction;

    Listener* Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_Listener_ctor_AS3_Obj_Events_All(const Listener& __that);
};

Listener* Listener::Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_Listener_ctor_AS3_Obj_Events_All(const Listener& __that)
{
    Priority = __that.Priority;
    mFunction.Type = __that.mFunction.Type;
    const Value* value = &__that.mFunction;
    mFunction.data0 = value->data0;
    mFunction.data1 = value->data1;
    mFunction.data2 = value->data2;

    int flags = (int)value->Type;
    if ((flags & 0x1f) > 9)
    {
        uint32_t refType = (uint32_t)flags >> 9;
        if ((refType & 1) != 0)
        {
            Scaleform_GFx_AS3_Value_AddRefWeakRef(value, refType);
            return this;
        }
        Scaleform_GFx_AS3_Value_AddRefInternal(value, refType);
    }
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_Listener_ctor_AS3_Obj_Events_All

// @f4 0x1422176d0
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_Listener_ctor_u_int_Scaleform_GFx_AS3_Value {
struct Source
{
    uint32_t flags;
    uint32_t unk04;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
};

struct Destination
{
    uint32_t value;
    uint32_t unk04;
    uint32_t flags;
    uint32_t unk0c;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
};

void Scaleform_GFx_AS3_Value_AddRefInternal(Source* source);
void Scaleform_GFx_AS3_Value_AddRefWeakRef(Source* source);

Destination* Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_Listener_ctor_u_int_Scaleform_GFx_AS3_Value(Destination* destination, uint32_t value, Source* source)
{
    destination->value = value;
    destination->flags = source->flags;
    destination->field10 = source->field08;
    destination->field18 = source->field10;
    destination->field20 = source->field18;

    uint32_t flags = source->flags;
    if ((int)(flags & 0x1f) > 9) {
        uint8_t high = (uint8_t)(flags >> 9);
        if (high & 1) {
            Scaleform_GFx_AS3_Value_AddRefWeakRef(source);
            return destination;
        }
        Scaleform_GFx_AS3_Value_AddRefInternal(source);
    }
    return destination;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_Listener_ctor_u_int_Scaleform_GFx_AS3_Value

// @f4 0x142217750
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_MouseEvent_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_events_MouseEvent_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_events_MouseEvent_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_events_MouseEvent_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_MouseEvent_ctor

// @f4 0x142217780
namespace ns_Scaleform_GFx_AS3_Classes_fl_events_MouseEvent_ctor {
extern uint8_t Scaleform_GFx_AS3_Classes_fl_events_MouseEvent_vftable[];
extern void Scaleform_GFx_AS3_Class_ctor(void);

uint64_t * Scaleform_GFx_AS3_Classes_fl_events_MouseEvent_ctor(uint64_t *argument1)
{
  Scaleform_GFx_AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Classes_fl_events_MouseEvent_vftable);
  argument1[10] = (uint64_t)"click";
  argument1[0xb] = (uint64_t)"contextMenu";
  argument1[0xc] = (uint64_t)"doubleClick";
  argument1[0xd] = (uint64_t)"middleClick";
  argument1[0xe] = (uint64_t)"middleMouseDown";
  argument1[0xf] = (uint64_t)"middleMouseUp";
  argument1[0x10] = (uint64_t)"mouseDown";
  argument1[0x11] = (uint64_t)"mouseMove";
  argument1[0x12] = (uint64_t)"mouseOut";
  argument1[0x13] = (uint64_t)"mouseOver";
  argument1[0x14] = (uint64_t)"mouseUp";
  argument1[0x15] = (uint64_t)"mouseWheel";
  argument1[0x16] = (uint64_t)"rightClick";
  argument1[0x17] = (uint64_t)"rightMouseDown";
  argument1[0x18] = (uint64_t)"rightMouseUp";
  argument1[0x19] = (uint64_t)"rollOut";
  argument1[0x1a] = (uint64_t)"rollOver";
  return argument1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_events_MouseEvent_ctor

// @f4 0x142217880
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_MouseEvent_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_events_MouseEvent_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_events_MouseEvent_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_events_MouseEvent_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_MouseEvent_ctor

// @f4 0x1422178b0
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_ctor {
extern "C" {
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(void* object);
extern char Scaleform_GFx_AS3_Instances_fl_events_Event_vftable;
extern uint32_t Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_vftable;
}

struct SubObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t refCount;
};

struct Container {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    SubObject sub;
};

struct LevelC {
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
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    Container* unk208;
};

struct LevelB {
    uint64_t unk00;
    uint64_t unk08;
    LevelC* unk10;
};

struct LevelA {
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
    LevelB* unk80;
};

struct Object {
    void* unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    LevelA* unk28;
    uint64_t unk30;
    uint64_t unk38;
    SubObject* unk40;
    void* unk48;
    void* unk50;
    uint32_t unk58;
    uint8_t unk5c;
    uint32_t unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    uint32_t unk80;
    uint8_t unk84;
    uint8_t unk85;
    uint8_t unk86;
};

// src: placeholder name; the PDB names this Scaleform::GFx::AS3::Instances::fl_events::MouseEvent::MouseEvent
Object* Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_ctor(Object* object)
{
    Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(object);

    object->unk00 = &Scaleform_GFx_AS3_Instances_fl_events_Event_vftable;

    LevelA* __restrict levelA = object->unk28;
    LevelB* __restrict levelB;
    levelB = (&levelA->unk80)[0];
    LevelC* levelC = levelB->unk10;
    SubObject* sub = &levelC->unk208->sub;

    object->unk40 = sub;
    ++sub->refCount;
    object->unk48 = 0;
    (&object->unk50)[0] = 0;
    object->unk5c &= 0xc0;
    object->unk00 = &Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_vftable;
    object->unk58 = 2;
    (&object->unk68)[0] = 0;
    object->unk86 = 0;
    object->unk85 = 0;
    object->unk84 = 0;
    object->unk60 = 0;
    object->unk78 = 0;
    object->unk70 = 0;
    object->unk80 = 0;

    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_ctor

// @f4 0x142217940
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_NetStatusEvent_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_events_NetStatusEvent_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_events_NetStatusEvent_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_events_NetStatusEvent_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_NetStatusEvent_ctor

// @f4 0x142217970
namespace ns_Scaleform_GFx_AS3_Classes_fl_events_NetStatusEvent_ctor {
extern uint8_t Scaleform_GFx_AS3_Classes_fl_events_NetStatusEvent_vftable[];
extern void Scaleform_GFx_AS3_Class_ctor(void);

uint64_t * Scaleform_GFx_AS3_Classes_fl_events_NetStatusEvent_ctor(uint64_t *argument1)
{
  Scaleform_GFx_AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Classes_fl_events_NetStatusEvent_vftable);
  argument1[10] = (uint64_t)"netStatus";
  return argument1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_events_NetStatusEvent_ctor

// @f4 0x1422179a0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_NetStatusEvent_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_events_NetStatusEvent_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_events_NetStatusEvent_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_events_NetStatusEvent_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_NetStatusEvent_ctor

// @f4 0x1422179d0
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_NetStatusEvent_ctor {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0;
    uint8_t pad8[0x20];
    Object2* m28;
    uint8_t pad30[0x10];
    void* m40;
    void* m48;
    void* m50;
    int32_t m58;
    uint8_t m5c;
    uint8_t pad5d[0x3];
    void* m60;
    void* m68;
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80;
};

struct Object3
{
    uint8_t pad0[0x10];
    Object4* m10;
};

struct Object4
{
    uint8_t pad0[0x208];
    void* m208;
};

extern "C" unsigned char Scaleform_GFx_AS3_Instances_fl_events_Event_vftable[];
extern "C" unsigned char Scaleform_GFx_AS3_Instances_fl_events_NetStatusEvent_vftable[];
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(Object*, void*);

Object* Scaleform_GFx_AS3_Instances_fl_events_NetStatusEvent_ctor(Object* apArg1, void* apArg2)
{
    Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(apArg1, apArg2);
    apArg1->m0 = Scaleform_GFx_AS3_Instances_fl_events_Event_vftable;
    void* temp1 = apArg1->m28->m80->m10->m208;
    temp1 = (uint8_t*)temp1 + 0x40;
    apArg1->m40 = temp1;
    ++*(int32_t*)((uint8_t*)temp1 + 0x18);
    apArg1->m48 = 0;
    (&apArg1->m50)[0] = 0;
    apArg1->m5c &= 0xc0;
    apArg1->m58 = 2;
    apArg1->m0 = Scaleform_GFx_AS3_Instances_fl_events_NetStatusEvent_vftable;
    void* temp2 = apArg1->m28->m80->m10->m208;
    temp2 = (uint8_t*)temp2 + 0x40;
    apArg1->m60 = temp2;
    ++*(int32_t*)((uint8_t*)temp2 + 0x18);
    void* temp3 = apArg1->m28->m80->m10->m208;
    temp3 = (uint8_t*)temp3 + 0x40;
    apArg1->m68 = temp3;
    ++*(int32_t*)((uint8_t*)temp3 + 0x18);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_NetStatusEvent_ctor

// @f4 0x142217a90
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_PressAndTapGestureEvent_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_events_PressAndTapGestureEvent_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_events_PressAndTapGestureEvent_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_events_PressAndTapGestureEvent_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_PressAndTapGestureEvent_ctor

// @f4 0x142217ac0
namespace ns_Scaleform_GFx_AS3_Classes_fl_events_PressAndTapGestureEvent_ctor {
extern uint8_t Scaleform_GFx_AS3_Classes_fl_events_PressAndTapGestureEvent_vftable[];
extern void Scaleform_GFx_AS3_Class_ctor(void);

uint64_t * Scaleform_GFx_AS3_Classes_fl_events_PressAndTapGestureEvent_ctor(uint64_t *argument1)
{
  Scaleform_GFx_AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Classes_fl_events_PressAndTapGestureEvent_vftable);
  argument1[10] = (uint64_t)"gesturePressAndTap";
  return argument1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_events_PressAndTapGestureEvent_ctor

// @f4 0x142217af0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_PressAndTapGestureEvent_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_events_PressAndTapGestureEvent_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_events_PressAndTapGestureEvent_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_events_PressAndTapGestureEvent_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_PressAndTapGestureEvent_ctor

// @f4 0x142217b20
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_PressAndTapGestureEvent_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x88];
    void* m90; // +0x90
    void* m98; // +0x98
    void* ma0; // +0xa0
    void* ma8; // +0xa8
    unsigned short mb0; // +0xb0
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_events_PressAndTapGestureEvent_vftable[];
void Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_ctor(void*);

void* Scaleform_GFx_AS3_Instances_fl_events_PressAndTapGestureEvent_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_Instances_fl_events_PressAndTapGestureEvent_vftable;
    apArg1->m98 = 0;
    apArg1->m90 = 0;
    apArg1->ma8 = 0;
    apArg1->ma0 = 0;
    apArg1->mb0 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_PressAndTapGestureEvent_ctor

// @f4 0x142217b70
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_ProgressEvent_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_events_ProgressEvent_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_events_ProgressEvent_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_events_ProgressEvent_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_ProgressEvent_ctor

// @f4 0x142217ba0
namespace ns_Scaleform_GFx_AS3_Classes_fl_events_ProgressEvent_ctor {
extern uint8_t Scaleform_GFx_AS3_Classes_fl_events_ProgressEvent_vftable[];
extern void Scaleform_GFx_AS3_Class_ctor(void);

uint64_t * Scaleform_GFx_AS3_Classes_fl_events_ProgressEvent_ctor(uint64_t *argument1)
{
  Scaleform_GFx_AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Classes_fl_events_ProgressEvent_vftable);
  argument1[10] = (uint64_t)"progress";
  argument1[0xb] = (uint64_t)"socketData";
  return argument1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_events_ProgressEvent_ctor

// @f4 0x142217be0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_ProgressEvent_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_events_ProgressEvent_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_events_ProgressEvent_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_events_ProgressEvent_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_ProgressEvent_ctor

// @f4 0x142217c10
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_ProgressEvent_ctor {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    void* __restrict m0; // +0x0
    char pad8[0x20];
    Object2* m28; // +0x28
    char pad30[0x10];
    void* m40; // +0x40
    void* m48; // +0x48
    void* m50; // +0x50
    int m58; // +0x58
    unsigned char m5c; // +0x5c
    bool pad5d[0x3];
    void* m60; // +0x60
    void* m68; // +0x68
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[16];
    Object4* m10; // +0x10
};

struct Object4
{
    int8_t pad0[0x208];
    Object5* __restrict m208; // +0x208
};

struct Object5
{
    bool pad0[0x40];
    unsigned char m40; // +0x40
};

struct Object6
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_events_Event_vftable[];
extern unsigned char Scaleform_GFx_AS3_Instances_fl_events_ProgressEvent_vftable[];
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(void*) throw();
void* Scaleform_GFx_AS3_Instances_fl_events_ProgressEvent_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_Instances_fl_events_Event_vftable;
    uint8_t* hoist0;
    hoist0 = &apArg1->m28->m80->m10->m208->m40;
    (&apArg1->m40)[0] = hoist0;
    ++((((((Object6*)hoist0)))))->m18;
    apArg1->m48 = 0;
    apArg1->m50 = 0;
    (&apArg1->m0)[0] = Scaleform_GFx_AS3_Instances_fl_events_ProgressEvent_vftable;
    (&apArg1->m5c)[0] &= -0x40;
    (&apArg1->m58)[0] = 2;
    (&apArg1->m68)[0] = 0;
    (&apArg1->m60)[0] = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_ProgressEvent_ctor

// @f4 0x142217c80
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_SecurityErrorEvent_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_events_SecurityErrorEvent_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_events_SecurityErrorEvent_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_events_SecurityErrorEvent_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_SecurityErrorEvent_ctor

// @f4 0x142217cb0
namespace ns_Scaleform_GFx_AS3_Classes_fl_events_SecurityErrorEvent_ctor {
extern uint8_t Scaleform_GFx_AS3_Classes_fl_events_SecurityErrorEvent_vftable[];
extern void Scaleform_GFx_AS3_Class_ctor(void);

uint64_t * Scaleform_GFx_AS3_Classes_fl_events_SecurityErrorEvent_ctor(uint64_t *argument1)
{
  Scaleform_GFx_AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Classes_fl_events_SecurityErrorEvent_vftable);
  argument1[10] = (uint64_t)"securityError";
  return argument1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_events_SecurityErrorEvent_ctor

// @f4 0x142217ce0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_StageOrientation_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_events_StageOrientation_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_events_StageOrientation_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_events_StageOrientation_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_StageOrientation_ctor

// @f4 0x142217d10
namespace ns_Scaleform_GFx_AS3_Classes_fl_events_StageOrientation_ctor {
extern uint8_t Scaleform_GFx_AS3_Classes_fl_events_StageOrientation_vftable[];
extern void Scaleform_GFx_AS3_Class_ctor(void);

uint64_t * Scaleform_GFx_AS3_Classes_fl_events_StageOrientation_ctor(uint64_t *argument1)
{
  Scaleform_GFx_AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Classes_fl_events_StageOrientation_vftable);
  argument1[10] = (uint64_t)"default";
  argument1[0xb] = (uint64_t)"rotatedLeft";
  argument1[0xc] = (uint64_t)"rotatedRight";
  argument1[0xd] = (uint64_t)"unknown";
  argument1[0xe] = (uint64_t)"upsideDown";
  return argument1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_events_StageOrientation_ctor

// @f4 0x142217d70
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_StageOrientationEvent_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_events_StageOrientationEvent_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_events_StageOrientationEvent_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_events_StageOrientationEvent_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_StageOrientationEvent_ctor

// @f4 0x142217da0
namespace ns_Scaleform_GFx_AS3_Classes_fl_events_StageOrientationEvent_ctor {
extern uint8_t Scaleform_GFx_AS3_Classes_fl_events_StageOrientationEvent_vftable[];
extern void Scaleform_GFx_AS3_Class_ctor(void);

uint64_t * Scaleform_GFx_AS3_Classes_fl_events_StageOrientationEvent_ctor(uint64_t *argument1)
{
  Scaleform_GFx_AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Classes_fl_events_StageOrientationEvent_vftable);
  argument1[10] = (uint64_t)"orientationChange";
  argument1[0xb] = (uint64_t)"orientationChanging";
  return argument1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_events_StageOrientationEvent_ctor

// @f4 0x142217de0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_StageOrientationEvent_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_events_StageOrientationEvent_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_events_StageOrientationEvent_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_events_StageOrientationEvent_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_StageOrientationEvent_ctor

// @f4 0x142217f10
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_StatusEvent_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_events_StatusEvent_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_events_StatusEvent_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_events_StatusEvent_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_StatusEvent_ctor

// @f4 0x142217f40
namespace ns_Scaleform_GFx_AS3_Classes_fl_events_StatusEvent_ctor {
extern uint8_t Scaleform_GFx_AS3_Classes_fl_events_StatusEvent_vftable[];
extern void Scaleform_GFx_AS3_Class_ctor(void);

uint64_t * Scaleform_GFx_AS3_Classes_fl_events_StatusEvent_ctor(uint64_t *argument1)
{
  Scaleform_GFx_AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Classes_fl_events_StatusEvent_vftable);
  argument1[10] = (uint64_t)"status";
  return argument1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_events_StatusEvent_ctor

// @f4 0x142217f70
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_StatusEvent_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_events_StatusEvent_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_events_StatusEvent_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_events_StatusEvent_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_StatusEvent_ctor

// @f4 0x142217fa0
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_StatusEvent_ctor {
// src: PC_PDB_2019 0x142217fa0
extern void* Scaleform_GFx_AS3_Instances_fl_events_Event_vftable; // Instances::fl_events::Event vtable
extern void* Scaleform_GFx_AS3_Instances_fl_events_StatusEvent_vftable; // Instances::fl_events::StatusEvent vtable

namespace Scaleform { namespace GFx {

struct ASStringNode
{
    char pad[0x18];
    unsigned int RefCount;
    void AddRef() { ++RefCount; }
};

struct ASStringManager
{
    char pad[0x40];
    ASStringNode EmptyStringNode; // +0x40 (builtin)
};

class ASString
{
public:
    ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
    ASStringNode* pNode;
};

namespace AS3 {

struct StringHolder { char pad[0x208]; ASStringManager* pStringManager; };
class VM { public: char pad[0x10]; StringHolder* pHolder; ASStringManager& GetStringManager() const { return *pHolder->pStringManager; } };

class Traits
{
public:
    char pad[0x80];
    VM* pVM;
    VM& GetVM() const { return *pVM; }
    void* Alloc() const;
};

class Object;

class Value
{
public:
    void Pick(Object* v);
};

template <class T> class SPtr { public: SPtr() : pObject(0) {} T* pObject; };

namespace InstanceTraits { class Traits : public AS3::Traits {}; }

namespace Instances {
namespace fl {
class Object
{
protected:
    Object(InstanceTraits::Traits& t);
public:
    void* vtbl;
    char pad08[0x20];
    AS3::Traits* pTraits; // +0x28
    char pad30[0x10];
    AS3::Traits& GetTraits() const { return *pTraits; }
    VM& GetVM() const { return GetTraits().GetVM(); }
};
}
namespace fl_events {
// installs the Event vtable right after the base constructor
class EventVTable : public fl::Object
{
public:
    EventVTable(InstanceTraits::Traits& t) : fl::Object(t) { vtbl = &Scaleform_GFx_AS3_Instances_fl_events_Event_vftable; }
};
class Event : public EventVTable
{
public:
    Event(InstanceTraits::Traits& t)
        : EventVTable(t), Type(&GetVM().GetStringManager().EmptyStringNode)
    {
        Bubbles = 0;
        Cancelable = 0;
        NoDefault = 0;
        StopProcessing = 0;
        StopImmediately = 0;
        Removed = 0;
        Phase = 2;
    }
    ASString Type;                   // +0x40
    SPtr<fl::Object> Target;         // +0x48
    SPtr<fl::Object> CurrentTarget;  // +0x50
    int Phase;                       // +0x58
    unsigned char Bubbles : 1;       // +0x5c
    unsigned char Cancelable : 1;
    unsigned char NoDefault : 1;
    unsigned char StopProcessing : 1;
    unsigned char StopImmediately : 1;
    unsigned char Removed : 1;
};
class StatusEventVTable : public Event
{
public:
    StatusEventVTable(InstanceTraits::Traits& t) : Event(t) { vtbl = &Scaleform_GFx_AS3_Instances_fl_events_StatusEvent_vftable; }
};
class StatusEvent : public StatusEventVTable
{
public:
    StatusEvent(InstanceTraits::Traits& t);
    ASString Code;  // +0x60
    ASString Level; // +0x68
};

StatusEvent::StatusEvent(InstanceTraits::Traits& t)
    : StatusEventVTable(t)
    , Code(&GetVM().GetStringManager().EmptyStringNode)
    , Level(&GetVM().GetStringManager().EmptyStringNode)
{
}
}
}

} } }
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_StatusEvent_ctor

// @f4 0x142218050
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_SyncEvent_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_events_SyncEvent_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_events_SyncEvent_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_events_SyncEvent_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_SyncEvent_ctor

// @f4 0x142218080
namespace ns_Scaleform_GFx_AS3_Classes_fl_events_SyncEvent_ctor {
extern uint8_t Scaleform_GFx_AS3_Classes_fl_events_SyncEvent_vftable[];
extern uint8_t string_2511[];
extern void Scaleform_GFx_AS3_Class_ctor(void);

uint64_t * Scaleform_GFx_AS3_Classes_fl_events_SyncEvent_ctor(uint64_t *argument1)
{
  Scaleform_GFx_AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Classes_fl_events_SyncEvent_vftable);
  argument1[10] = reinterpret_cast<uint64_t>(string_2511);
  return argument1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_events_SyncEvent_ctor

// @f4 0x1422180b0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_TextEvent_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_events_TextEvent_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_events_TextEvent_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_events_TextEvent_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_TextEvent_ctor

// @f4 0x1422180e0
namespace ns_Scaleform_GFx_AS3_Classes_fl_events_TextEvent_ctor {
extern uint8_t string_402[];
extern uint8_t Scaleform_GFx_AS3_Classes_fl_events_TextEvent_vftable[];
extern void Scaleform_GFx_AS3_Class_ctor(void);

uint64_t * Scaleform_GFx_AS3_Classes_fl_events_TextEvent_ctor(uint64_t *argument1)
{
  Scaleform_GFx_AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Classes_fl_events_TextEvent_vftable);
  argument1[10] = reinterpret_cast<uint64_t>(string_402);
  argument1[0xb] = (uint64_t)"textInput";
  return argument1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_events_TextEvent_ctor

// @f4 0x142218120
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_TextEvent_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_events_TextEvent_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_events_TextEvent_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_events_TextEvent_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_TextEvent_ctor

// @f4 0x142218150
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TextEvent_ctor {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    void* m0;
    uint8_t pad8[0x20];
    Object2* m28;
    uint8_t pad30[0x10];
    void* m40;
    void* m48;
    void* m50;
    int m58;
    unsigned char m5c;
    uint8_t pad5d[0x3];
    void* m60;
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80;
};

struct Object3
{
    uint8_t pad0[0x10];
    Object4* m10;
};

struct Object4
{
    uint8_t pad0[0x208];
    Object5* m208;
};

struct Object5
{
    uint8_t pad0[0x40];
    unsigned char m40;
};

struct Object6
{
    uint8_t pad0[0x18];
    int m18;
};

extern "C" unsigned char Scaleform_GFx_AS3_Instances_fl_events_Event_vftable[];
extern "C" unsigned char Scaleform_GFx_AS3_Instances_fl_events_TextEvent_vftable[];
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(Object*, void*);

Object* Scaleform_GFx_AS3_Instances_fl_events_TextEvent_ctor(Object* apArg1, void* apArg2)
{
    Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(apArg1, apArg2);
    apArg1->m0 = Scaleform_GFx_AS3_Instances_fl_events_Event_vftable;
    void* temp1 = apArg1->m28->m80->m10->m208;
    temp1 = (uint8_t*)temp1 + 0x40;
    apArg1->m40 = temp1;
    ++*(int32_t*)((uint8_t*)temp1 + 0x18);
    apArg1->m48 = 0;
    (&apArg1->m50)[0] = 0;
    apArg1->m5c &= 0xc0;
    apArg1->m58 = 2;
    apArg1->m0 = Scaleform_GFx_AS3_Instances_fl_events_TextEvent_vftable;
    void* temp2 = apArg1->m28->m80->m10->m208;
    temp2 = (uint8_t*)temp2 + 0x40;
    apArg1->m60 = temp2;
    ++*(int32_t*)((uint8_t*)temp2 + 0x18);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TextEvent_ctor

// @f4 0x1422181e0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_TimerEvent_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_events_TimerEvent_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_events_TimerEvent_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_events_TimerEvent_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_TimerEvent_ctor

// @f4 0x142218210
namespace ns_Scaleform_GFx_AS3_Classes_fl_events_TimerEvent_ctor {
extern uint8_t Scaleform_GFx_AS3_Classes_fl_events_TimerEvent_vftable[];
extern void Scaleform_GFx_AS3_Class_ctor(void);

uint64_t * Scaleform_GFx_AS3_Classes_fl_events_TimerEvent_ctor(uint64_t *argument1)
{
  Scaleform_GFx_AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Classes_fl_events_TimerEvent_vftable);
  argument1[10] = (uint64_t)"timer";
  argument1[0xb] = (uint64_t)"timerComplete";
  return argument1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_events_TimerEvent_ctor

// @f4 0x142218250
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_TimerEvent_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_events_TimerEvent_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_events_TimerEvent_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_events_TimerEvent_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_TimerEvent_ctor

// @f4 0x142218280
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TimerEvent_ctor {
struct Object;

extern const char Scaleform_GFx_AS3_Instances_fl_events_Event_vftable;
extern const char Scaleform_GFx_AS3_Instances_fl_events_TimerEvent_vftable;
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(Object*);

struct RefCounted {
    uint8_t unk00[0x18];
    uint32_t refCount;
};

struct ObjD {
    uint8_t unk00[0x40];
    RefCounted refData;
};

struct NodeC {
    uint8_t unk00[0x208];
    ObjD* objD;
};

struct NodeB {
    uint8_t unk00[0x10];
    NodeC* nodeC;
};

struct NodeA {
    uint8_t unk00[0x80];
    NodeB* nodeB;
};

struct Context {
    const void* vtable;
    uint8_t unk08[0x20];
    NodeA* nodeA;
    uint8_t unk30[0x10];
    RefCounted* refData;
    void* unk48;
    void* unk50;
    uint32_t count;
    uint8_t flags;
};

Context* Scaleform_GFx_AS3_Instances_fl_events_TimerEvent_ctor(Context* context)
{
    Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits((Object*)context);
    context->vtable = &Scaleform_GFx_AS3_Instances_fl_events_Event_vftable;

    NodeC* nodeC = context->nodeA->nodeB->nodeC;
    RefCounted* refData = &nodeC->objD->refData;
    context->refData = refData;
    ++refData->refCount;
    context->unk48 = 0;
    (&context->unk50)[0] = 0;
    context->flags &= 0xc0;
    context->count = 2;
    context->vtable = &Scaleform_GFx_AS3_Instances_fl_events_TimerEvent_vftable;
    return context;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TimerEvent_ctor

// @f4 0x1422182f0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_TouchEvent_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_events_TouchEvent_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_events_TouchEvent_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_events_TouchEvent_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_TouchEvent_ctor

// @f4 0x142218320
namespace ns_Scaleform_GFx_AS3_Classes_fl_events_TouchEvent_ctor {
extern uint8_t Scaleform_GFx_AS3_Classes_fl_events_TouchEvent_vftable[];
extern void Scaleform_GFx_AS3_Class_ctor(void);

uint64_t * Scaleform_GFx_AS3_Classes_fl_events_TouchEvent_ctor(uint64_t *argument1)
{
  Scaleform_GFx_AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Classes_fl_events_TouchEvent_vftable);
  argument1[10] = (uint64_t)"touchBegin";
  argument1[0xb] = (uint64_t)"touchEnd";
  argument1[0xc] = (uint64_t)"touchMove";
  argument1[0xd] = (uint64_t)"touchOut";
  argument1[0xe] = (uint64_t)"touchOver";
  argument1[0xf] = (uint64_t)"touchRollOut";
  argument1[0x10] = (uint64_t)"touchRollOver";
  argument1[0x11] = (uint64_t)"touchTap";
  return argument1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_events_TouchEvent_ctor

// @f4 0x1422183a0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_TouchEvent_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_events_TouchEvent_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_events_TouchEvent_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_events_TouchEvent_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_TouchEvent_ctor

// @f4 0x1422183d0
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_ctor {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    void* m0;
    uint8_t pad8[0x20];
    Object2* m28;
    uint8_t pad30[0x10];
    void* m40;
    void* m48;
    void* m50;
    int m58;
    uint8_t m5c;
    uint8_t pad5d[0x3];
    uint8_t AltKey;
    uint8_t CtrlKey;
    uint8_t ShiftKey;
    uint8_t CommandKey;
    uint8_t ControlKey;
    uint8_t pad65[0x3];
    void* RelatedObj;
    double LocalX;
    double LocalY;
    double SizeX;
    double SizeY;
    double StageX;
    double StageY;
    double Pressure;
    int TouchPointID;
    uint16_t FlagsAC;
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80;
};

struct Object3
{
    uint8_t pad0[0x10];
    Object4* m10;
};

struct Object4
{
    uint8_t pad0[0x208];
    Object5* m208;
};

struct Object5
{
    uint8_t pad0[0x40];
    uint8_t m40;
};

struct Object6
{
    uint8_t pad0[0x18];
    int m18;
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_events_Event_vftable[];
extern unsigned char Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_vftable[];
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(void*);

void* Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_Instances_fl_Object_ctor_Scaleform_GFx_AS3_InstanceTraits_Traits(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_Instances_fl_events_Event_vftable;
    unsigned char* hoist0 = &apArg1->m28->m80->m10->m208->m40;
    (&apArg1->m40)[0] = hoist0;
    ++((Object6*)hoist0)->m18;
    apArg1->m48 = 0;
    apArg1->m50 = 0;
    (&apArg1->m5c)[0] &= -0x40;
    apArg1->m0 = Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_vftable;
    apArg1->m58 = 2;
    (&apArg1->RelatedObj)[0] = 0;
    *(uint32_t*)&apArg1->CtrlKey = 0;
    apArg1->AltKey = 0;
    apArg1->SizeY = 0.0;
    apArg1->SizeX = 0.0;
    apArg1->LocalY = 0.0;
    apArg1->LocalX = 0.0;
    apArg1->StageY = 0.0;
    apArg1->StageX = 0.0;
    *(uint64_t*)&apArg1->Pressure = 0x3ff0000000000000ULL;
    apArg1->TouchPointID = 0;
    apArg1->FlagsAC = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_ctor

// @f4 0x142218480
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_TransformGestureEvent_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_events_TransformGestureEvent_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_events_TransformGestureEvent_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_events_TransformGestureEvent_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_TransformGestureEvent_ctor

// @f4 0x1422184b0
namespace ns_Scaleform_GFx_AS3_Classes_fl_events_TransformGestureEvent_ctor {
extern uint8_t Scaleform_GFx_AS3_Classes_fl_events_TransformGestureEvent_vftable[];
extern void Scaleform_GFx_AS3_Class_ctor(void);

uint64_t * Scaleform_GFx_AS3_Classes_fl_events_TransformGestureEvent_ctor(uint64_t *argument1)
{
  Scaleform_GFx_AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Classes_fl_events_TransformGestureEvent_vftable);
  argument1[10] = (uint64_t)"gesturePan";
  argument1[0xb] = (uint64_t)"gestureRotate";
  argument1[0xc] = (uint64_t)"gestureSwipe";
  argument1[0xd] = (uint64_t)"gestureZoom";
  return argument1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_events_TransformGestureEvent_ctor

// @f4 0x142218500
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_TransformGestureEvent_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_events_TransformGestureEvent_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_events_TransformGestureEvent_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_events_TransformGestureEvent_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_TransformGestureEvent_ctor

// @f4 0x142218530
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_ctor {
extern uint8_t Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_vftable[];
extern void Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_ctor(void);

uint64_t * Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_ctor(uint64_t *argument1)
{
  Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_ctor();
  argument1[0x15] = 0;
  argument1[0x14] = 0;
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_vftable);
  argument1[0x13] = 0;
  argument1[0x17] = 0x3ff0000000000000;
  argument1[0x16] = 0x3ff0000000000000;
  argument1[0x12] = 0;
  argument1[0x18] = 0;
  *(uint8_t *)(argument1 + 0x19) = 0;
  return argument1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TransformGestureEvent_ctor

// @f4 0x1422185e0
namespace ns_Scaleform_ArrayDataBase_dtor_AS3_Obj_Events_All {
namespace Scaleform {
struct MemoryHeap {
    virtual void pad00() = 0;
    virtual void pad08() = 0;
    virtual void pad10() = 0;
    virtual void pad18() = 0;
    virtual void pad20() = 0;
    virtual void pad28() = 0;
    virtual void pad30() = 0;
    virtual void pad38() = 0;
    virtual void pad40() = 0;
    virtual void pad48() = 0;
    virtual void pad50() = 0;
    virtual void pad58() = 0;
    virtual void Free(void* ptr) = 0;
};
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value {
public:
    enum KindType {
        kUndefined = 0,
        kNamespace = 10
    };

    unsigned int Flags;
    unsigned int pad04;
    void* Bonus;
    void* VObj1;
    void* VObj2;

private:
    void ReleaseWeakRef();
    void ReleaseInternal();

public:
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
    bool IsRefCounted() const { return GetKind() > 9; }
    bool IsWeakRef() const { return (Flags & 0x200) != 0; }

    void Release() {
        if (IsRefCounted()) {
            if (IsWeakRef()) ReleaseWeakRef();
            else ReleaseInternal();
        }
    }

    ~Value() { Release(); }
};

struct Elem40 {
    void* Key;
    Value Val;
};

struct ElemArray {
    Elem40* Data;
    unsigned __int64 Size;

    ~ElemArray();
};

ElemArray::~ElemArray() {
    unsigned __int64 n = Size;
    Elem40* p = Data + n - 1;
    for (; n; --n, --p) {
        p->~Elem40();
    }
    Scaleform_Memory_pGlobalHeap->Free(Data);
}

}
}
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_AS3_Obj_Events_All

// @f4 0x142218670
namespace ns_Scaleform_ArrayStaticBuff_dtor {
struct RefCounted;

struct RefObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;
};

struct Container
{
    uint8_t unk000[0x18];
    uint64_t entries[32];
};

void Scaleform_ArrayStaticBuff_Clear(Container* self);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefCounted*);

void Scaleform_ArrayStaticBuff_dtor(Container* self)
{
    Scaleform_ArrayStaticBuff_Clear(self);

    uint64_t* entry = &self->entries[32];
    for (int i = 0x1f; i >= 0; --i)
    {
        --entry;
        uint64_t value = *entry;
        if (value == 0)
            continue;

        if (value & 1)
        {
            *entry = value - 1;
        }
        else
        {
            RefObject* object = (RefObject*)value;
            uint32_t refCount = object->refCount;
            if ((refCount & 0x3fffff) != 0)
            {
                --refCount;
                object->refCount = refCount;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((RefCounted*)object);
            }
        }
    }
}
}   // namespace ns_Scaleform_ArrayStaticBuff_dtor

// @f4 0x1422186d0
namespace ns_Scaleform_AutoPtr_dtor_AS3_Obj_Events_All {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
    unsigned char m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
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
    virtual void vf12(void*);
};

extern Object3* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ListenersHash_dtor(void*);

void Scaleform_AutoPtr_dtor_AS3_Obj_Events_All(Object* apArg1)
{
    if (apArg1->m0 != 0)
    {
        void* value2 = apArg1->m0;
        if (apArg1->m8 != 0)
        {
            Object2* value = apArg1->m0;
            apArg1->m8 = 0;
            Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ListenersHash_dtor(&value->m8);
            Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ListenersHash_dtor(value);
            Scaleform_Memory_pGlobalHeap->vf12(value);
            value2 = value;
        }
        apArg1->m0 = 0;
        apArg1->m8 = 0;
        return;
    }
    apArg1->m8 = 0;
}
}   // namespace ns_Scaleform_AutoPtr_dtor_AS3_Obj_Events_All

// @f4 0x142218780
namespace ns_Scaleform_HashSetBase_dtor_AS3_Obj_Events_All {
class SysAllocator
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* memory);
};
extern SysAllocator* Scaleform_Memory_pGlobalHeap;

namespace Scaleform { namespace GFx {
struct ASStringNode
{
    void ReleaseNode();
    char pad00[0x18];
    int32_t refCount;
};
} }
typedef Scaleform::GFx::ASStringNode ASStringNode_142218780;

struct ASString
{
    ~ASString()
    {
        ASStringNode_142218780* n = node;
        if (--n->refCount == 0)
            n->ReleaseNode();
    }
    ASStringNode_142218780* node;
};

struct Entry
{
    int64_t nextInChain;
    ASString first;
    void* second;

    bool IsEmpty() const { return nextInChain == -2; }
    void Clear()
    {
        first.~ASString();
        nextInChain = -2;
    }
};

struct Table
{
    uint64_t entryCount;
    uint64_t sizeMask;
};

struct HashSet
{
    ~HashSet();
    Table* pTable;
    Entry& E(uint64_t i) { return ((Entry*)(pTable + 1))[i]; }
};

HashSet::~HashSet()
{
    if (pTable)
    {
        for (uint64_t i = 0, n = pTable->sizeMask; i <= n; i++)
        {
            Entry* e = &E(i);
            if (!e->IsEmpty())
                e->Clear();
        }
        Scaleform_Memory_pGlobalHeap->Free(pTable);
        pTable = 0;
    }
}
}   // namespace ns_Scaleform_HashSetBase_dtor_AS3_Obj_Events_All

// @f4 0x142218a00
namespace ns_Scaleform_GFx_AS3_UnboxArgV0_dtor_AS3_Obj_Events_All {
struct VM {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct UnboxArgV0 {
    VM* vm00;
    void* dest08;
    RCntPtr* ptr10;
};

extern "C" void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(void* dest, RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);

void target(UnboxArgV0* self) {
    if (self->vm00->flagA8 == 0) {
        void* dest = self->dest08;
        RCntPtr* p = self->ptr10;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(dest, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1) && (p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    RCntPtr* q = self->ptr10;
    if (q) {
        if (reinterpret_cast<uintptr_t>(q) & 1) {
            self->ptr10 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(q) - 1);
        } else if ((q->refCount20 & 0x3fffff) != 0) {
            --q->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(q);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV0_dtor_AS3_Obj_Events_All

// @f4 0x142218aa0
namespace ns_Scaleform_GFx_AS3_UnboxArgV0_dtor_AS3_Obj_Events_All_2 {
struct VM {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct UnboxArgV0 {
    VM* vm00;
    void* dest08;
    RCntPtr* ptr10;
};

extern "C" void Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(void* dest, RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);

void target(UnboxArgV0* self) {
    if (self->vm00->flagA8 == 0) {
        void* dest = self->dest08;
        RCntPtr* p = self->ptr10;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        Scaleform_GFx_AS3_Value_AssignUnsafe_Scaleform_GFx_AS3_Object(dest, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1) && (p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    RCntPtr* q = self->ptr10;
    if (q) {
        if (reinterpret_cast<uintptr_t>(q) & 1) {
            self->ptr10 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(q) - 1);
        } else if ((q->refCount20 & 0x3fffff) != 0) {
            --q->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(q);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV0_dtor_AS3_Obj_Events_All_2

// @f4 0x142218b50
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_AS3_Obj_Events_All {
// src: PC_PDB_2019 0x142218b50
// Scaleform AS3 UnboxArgV1<bool, Scaleform::GFx::AS3::Instances::fl_events::Event*>'s destructor: unless the VM is handling an exception, stores the returned bool into
// the result value (kind set, the value union copied whole from a temporary).

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl_events
{
class Event;
}
}

class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

class Value
{
public:
    enum
    {
        kThisKind = 1,
        kKindMask = 0x1f
    };

    struct VU
    {
        bool V1;
        void* V2;
    };

    void SetKind(unsigned k) { Flags = (Flags & ~kKindMask) | k; }
    void AssignUnsafe(bool v)
    {
        SetKind(kThisKind);
        VU u;
        u.V1 = v;
        value = u;
    }

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    VU value;
};

template <class T>
inline void BoxArgV(Value& arResult, const T& arValue)
{
    Value& rResult = arResult;
    rResult.AssignUnsafe(arValue);
}

template <class R>
struct UnboxArgV0
{
    __forceinline ~UnboxArgV0()
    {
        if (!vm.IsException())
            BoxArgV(result, r);
    }

    VM& vm;
    Value& result;
    R r;
};

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    ~UnboxArgV1();

    A0 a0;
};

template <>
UnboxArgV1<bool, Scaleform::GFx::AS3::Instances::fl_events::Event*>::~UnboxArgV1()
{
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_AS3_Obj_Events_All

// @f4 0x142218b90
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_AccelerometerEvent_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_AccelerometerEvent_dtor

// @f4 0x142218c20
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_ActivityEvent_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_ActivityEvent_dtor

// @f4 0x142218c90
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_AppLifecycleEvent_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_AppLifecycleEvent_dtor

// @f4 0x142218d10
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_AppLifecycleEvent_dtor {
struct Holder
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
    uint32_t flags;
};

void Scaleform_GFx_AS3_Value_ReleaseWeakRef(uint32_t* field);
void Scaleform_GFx_AS3_Value_ReleaseInternal(uint32_t* field);
void Scaleform_GFx_AS3_Instances_fl_events_Event_dtor(Holder* holder);

void Scaleform_GFx_AS3_Instances_fl_events_AppLifecycleEvent_dtor(Holder* holder)
{
    uint32_t flags = holder->flags;
    if ((int)(flags & 0x1F) > 9)
    {
        if ((uint8_t)(flags >> 9) & 1)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(&holder->flags);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(&holder->flags);
    }
    Scaleform_GFx_AS3_Instances_fl_events_Event_dtor(holder);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_AppLifecycleEvent_dtor

// @f4 0x142218d60
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_AsyncErrorEvent_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_AsyncErrorEvent_dtor

// @f4 0x142218de0
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_AsyncErrorEvent_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x58];
    Object3* m60; // +0x60
    uint8_t pad68[0x8];
    Object2* m70; // +0x70
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_events_AsyncErrorEvent_vftable[];
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);
void Scaleform_GFx_ASStringNode_ReleaseNode(void*);
void Scaleform_GFx_AS3_Instances_fl_events_Event_dtor(void*);

void Scaleform_GFx_AS3_Instances_fl_events_AsyncErrorEvent_dtor(Object* apArg1)
{
    apArg1->m0 = Scaleform_GFx_AS3_Instances_fl_events_AsyncErrorEvent_vftable;
    if (apArg1->m70 != 0)
    {
        if ((((unsigned __int64)apArg1->m70) & 1) != 0)
        {
            apArg1->m70 = (Object2*)((uint8_t*)apArg1->m70 - 1);
        }
        else
        {
            if ((apArg1->m70->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->m70;
                apArg1->m70->m20 = apArg1->m70->m20 - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value2);
            }
        }
    }
    void* value4 = apArg1->m60;
    if (--apArg1->m60->m18 == 0)
    {
        Scaleform_GFx_ASStringNode_ReleaseNode(value4);
    }
    Scaleform_GFx_AS3_Instances_fl_events_Event_dtor(apArg1);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_AsyncErrorEvent_dtor

// @f4 0x142218e40
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_ContextMenuEvent_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_ContextMenuEvent_dtor

// @f4 0x142218eb0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_DataEvent_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_DataEvent_dtor

// @f4 0x142218fa0
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_ErrorEvent_dtor {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct ErrorEvent;
struct Object2;

struct ErrorEvent
{
    ~ErrorEvent();
    uint8_t pad0[0x60];
    Object2* m60; // +0x60
};

struct Object2
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

void Scaleform_GFx_ASStringNode_ReleaseNode(void*);
void Scaleform_GFx_AS3_Instances_fl_events_Event_dtor(void*);

// src: PC_PDB_2019 0x142218fa0
ErrorEvent::~ErrorEvent()
{
    void* value = this->m60;
    if (--this->m60->m18 == 0)
    {
        Scaleform_GFx_ASStringNode_ReleaseNode(value);
    }
    Scaleform_GFx_AS3_Instances_fl_events_Event_dtor(this);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_ErrorEvent_dtor

// @f4 0x142218fd0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_Event_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_Event_dtor

// @f4 0x142219050
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_Event_dtor {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    Object4* m40; // +0x40
    Object3* m48; // +0x48
    Object2* m50; // +0x50
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object4
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_events_Event_vftable[];
void Scaleform_GFx_AS3_Instance_dtor(void*);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);
void Scaleform_GFx_ASStringNode_ReleaseNode(void*);

void Scaleform_GFx_AS3_Instances_fl_events_Event_dtor(Object* apArg1)
{
    apArg1->m0 = Scaleform_GFx_AS3_Instances_fl_events_Event_vftable;
    if (apArg1->m50 != 0)
    {
        if ((((unsigned __int64)apArg1->m50) & 1) != 0)
        {
            apArg1->m50 = (Object2*)((uint8_t*)apArg1->m50 - 1);
        }
        else
        {
            if ((apArg1->m50->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->m50;
                apArg1->m50->m20 = apArg1->m50->m20 - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value2);
            }
        }
    }
    if (apArg1->m48 != 0)
    {
        if ((((unsigned __int64)apArg1->m48) & 1) != 0)
        {
            apArg1->m48 = (Object3*)((uint8_t*)apArg1->m48 - 1);
        }
        else
        {
            if ((apArg1->m48->m20 & 0x3fffff) != 0)
            {
                void* value5 = apArg1->m48;
                apArg1->m48->m20 = apArg1->m48->m20 - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value5);
            }
        }
    }
    void* value7 = apArg1->m40;
    if (--apArg1->m40->m18 == 0)
    {
        Scaleform_GFx_ASStringNode_ReleaseNode(value7);
    }
    Scaleform_GFx_AS3_Instance_dtor(apArg1);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_Event_dtor

// @f4 0x1422190e0
namespace ns_Scaleform_GFx_AS3_Classes_fl_events_EventDispatcher_dtor {
struct RefCounted
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;
    uint32_t unk24;
};

struct Holder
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
    void* ptr50;
    void* ptr58;
};

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefCounted* object);
void Scaleform_GFx_AS3_Class_dtor(Holder* holder);

static inline void Release(void** slot, RefCounted* object)
{
    if ((reinterpret_cast<uintptr_t>(object) & 1) != 0)
    {
        *slot = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(object) - 1);
    }
    else
    {
        uint32_t count = object->refCount;
        if ((count & 0x3fffff) != 0)
        {
            object->refCount = count - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(object);
        }
    }
}

void Scaleform_GFx_AS3_Classes_fl_events_EventDispatcher_dtor(Holder* holder)
{
    RefCounted* first = static_cast<RefCounted*>(holder->ptr58);
    if (first != 0)
        Release(&holder->ptr58, first);

    RefCounted* second = static_cast<RefCounted*>(holder->ptr50);
    if (second != 0)
        Release(&holder->ptr50, second);

    Scaleform_GFx_AS3_Class_dtor(holder);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_events_EventDispatcher_dtor

// @f4 0x142219160
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_dtor {
// src: PC_PDB_2019 0x142219160

// EventDispatcher's destructor restores this class's vftable, releases the
// EventDispatcherImpl held at 0x48, then lets the base class destructor free
// the rest of the object.

extern char Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_vftable;                  // EventDispatcher vftable
extern void Scaleform_GFx_AS3_Instance_dtor(void* pobject);   // base class destructor

namespace Scaleform
{
    template <class T>
    class AutoPtr
    {
    public:
        ~AutoPtr();

        T* pObject;
    };

    namespace GFx { namespace AS3 { namespace Instances { namespace fl_events
    {
        class EventDispatcher
        {
        public:
            struct EventDispatcherImpl;

            char* m_vtable;     // 0x00
            void* unk08;        // 0x08
            void* unk10;        // 0x10
            void* unk18;        // 0x18
            void* unk20;        // 0x20
            void* unk28;        // 0x28
            void* unk30;        // 0x30
            void* unk38;        // 0x38
            void* m_vm;         // 0x40
            AutoPtr<EventDispatcherImpl> pImpl;   // 0x48
        };
    } } } }
}

using namespace Scaleform::GFx::AS3::Instances::fl_events;

void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_dtor(EventDispatcher* pthis)
{
    pthis->m_vtable = &Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_vftable;
    pthis->pImpl.~AutoPtr();
    Scaleform_GFx_AS3_Instance_dtor(pthis);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_dtor

// @f4 0x142219190
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_EventDispatcherImpl_dtor {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ListenersHash_dtor(void*);

void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_EventDispatcherImpl_dtor(Object* apArg1)
{
    Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ListenersHash_dtor(&apArg1->m8);
    Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ListenersHash_dtor(apArg1);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_EventDispatcherImpl_dtor

// @f4 0x1422191b0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_EventPhase_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_EventPhase_dtor

// @f4 0x142219220
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_FocusEvent_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_FocusEvent_dtor

// @f4 0x1422192a0
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_dtor {
// src: PC_PDB_2019 0x1422192a0
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char m_pad[0x20];
				mutable unsigned int uiRefCount;

				void Release() const
				{
					if ((uiRefCount & 0x3FFFFF) != 0)
					{
						--uiRefCount;
						ReleaseInternal();
					}
				}

			private:
				void ReleaseInternal() const;
			};

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				~SPtr() throw()
				{
					if (pObject != 0)
					{
						if (reinterpret_cast<uintptr_t>(pObject) & 1)
							pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
						else
							pObject->Release();
					}
				}
			};

			namespace Instances
			{
				namespace fl_events
				{
					class Event
					{
					public:
						virtual ~Event();
					};

					class __declspec(novtable) FocusEvent : public Event
					{
					public:
						~FocusEvent();

						char m_pad[0x60];
						SPtr<RefCountBaseGC<328> > m_sp;
					};
				}
			}
		}
	}
}

// src: PC_PDB_2019 0x1422192a0
Scaleform::GFx::AS3::Instances::fl_events::FocusEvent::~FocusEvent()
{
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_dtor

// @f4 0x1422192f0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_FullScreenEvent_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_FullScreenEvent_dtor

// @f4 0x142219360
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_GeolocationEvent_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_GeolocationEvent_dtor

// @f4 0x1422193f0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_GestureEvent_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_GestureEvent_dtor

// @f4 0x1422194f0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_HTTPStatusEvent_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_HTTPStatusEvent_dtor

// @f4 0x142219560
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_IEventDispatcher_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_IEventDispatcher_dtor

// @f4 0x1422195c0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_IMEEvent_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_IMEEvent_dtor

// @f4 0x142219640
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_IMEEvent_dtor {
extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(void* node);
extern "C" void Scaleform_GFx_AS3_Instances_fl_events_Event_dtor(void* self);

// A reference-counted string node: the count at +0x18.
struct IMEStringNode {
    void* unk00;
    void* unk08;
    void* unk10;
    int m_refCount;  // 18
};

// An IME event: the string node pointer at +0x60.
struct IMEEvent {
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
    IMEStringNode* m_stringNode;  // 60
};

// Drops the event's string node reference (freeing the node at zero), then runs the base destructor.
void Scaleform_GFx_AS3_Instances_fl_events_IMEEvent_dtor(IMEEvent* self) {
    IMEStringNode* node = self->m_stringNode;
    if (--node->m_refCount == 0) {
        Scaleform_GFx_ASStringNode_ReleaseNode(node);
    }
    Scaleform_GFx_AS3_Instances_fl_events_Event_dtor(self);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_IMEEvent_dtor

// @f4 0x142219670
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_IOErrorEvent_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_IOErrorEvent_dtor

// @f4 0x1422196f0
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_IOErrorEvent_dtor {
// addr: 0x1422196f0
// src: reasoned name

struct Node
{
    char pad000[0x18];
    int refCount;
};

struct Owner
{
    char pad000[0x60];
    Node* second;
    char pad068[8];
    Node* first;
};

extern void Scaleform_GFx_ASStringNode_ReleaseNode(Node* node);
extern void Scaleform_GFx_AS3_Instances_fl_events_Event_dtor(Owner* owner);

void Scaleform_GFx_AS3_Instances_fl_events_IOErrorEvent_dtor(Owner* owner)
{
    Node* node = owner->first;
    if (--node->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(node);

    node = owner->second;
    if (--node->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(node);

    Scaleform_GFx_AS3_Instances_fl_events_Event_dtor(owner);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_IOErrorEvent_dtor

// @f4 0x142219730
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_KeyboardEvent_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_KeyboardEvent_dtor

// @f4 0x1422197f0
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ListenersHash_dtor {
// Scaleform SDK shapes (Kernel/SF_Hash.h, SF_Array.h), reduced to what this destructor needs.

namespace Scaleform {

// src: Scaleform SDK (MemoryHeap, Free is virtual slot 12)
class MemoryHeap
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
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Free(void* block);
};


extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

typedef long long SPInt;
typedef unsigned long long UPInt;

// src: Scaleform SDK (ArrayDefaultPolicy)
struct ArrayDefaultPolicy
{
};

// src: Scaleform SDK (AllocatorLH)
template <class T, int SID>
struct AllocatorLH
{
};

// src: Scaleform SDK (ArrayDataBase, reduced)
template <class T, class Allocator, class SizePolicy>
class ArrayDataBase
{
public:
    ~ArrayDataBase();

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

// src: Scaleform SDK (ArrayLH, reduced)
template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class ArrayLH : public ArrayDataBase<T, AllocatorLH<T, SID>, SizePolicy>
{
public:
    static void operator delete(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

namespace GFx {

// src: Scaleform SDK (ASStringNode, reduced)
struct ASStringNode
{
    void ReleaseNode();

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    unsigned int RefCount;

    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
};

// src: Scaleform SDK (ASString, reduced)
class ASString
{
public:
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

// src: Scaleform SDK (HashNode / HashsetEntry, reduced)
template <class C, class U>
struct HashNode
{
    C First;
    U Second;
};

template <class C>
class HashsetEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    C Value;
};

// src: Scaleform SDK (ASStringHash<U>, reduced: HashSetBase storage and iteration)
template <class U>
class ASStringHash
{
public:
    typedef HashNode<ASString, U> Node;
    typedef HashsetEntry<Node> Entry;

    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };

    ~ASStringHash() { Clear(); }

    Entry& E(UPInt index) const { return ((Entry*)(pTable + 1))[index]; }

    void Clear()
    {
        if (pTable)
        {
            UPInt i, n = pTable->SizeMask;
            for (i = 0; i <= n; i++)
            {
                Entry* e = &E(i);
                if (!e->IsEmpty())
                    e->Clear();
            }
            Scaleform_Memory_pGlobalHeap->Free(pTable);
            pTable = 0;
        }
    }

    struct Iterator
    {
        Iterator(const ASStringHash* h, SPInt index) : pHash(h), Index(index) {}

        Node* operator->() const { return &pHash->E(Index).Value; }

        void operator++()
        {
            if (Index <= (SPInt)pHash->pTable->SizeMask)
            {
                Index++;
                while ((UPInt)Index <= pHash->pTable->SizeMask && pHash->E(Index).IsEmpty())
                    Index++;
            }
        }

        bool IsEnd() const
        {
            return pHash == 0 || pHash->pTable == 0 || Index > (SPInt)pHash->pTable->SizeMask;
        }

        const ASStringHash* pHash;
        SPInt Index;
    };

    Iterator Begin()
    {
        if (pTable == 0)
            return Iterator(0, 0);
        UPInt i0 = 0;
        UPInt n = pTable->SizeMask;
        while (i0 <= n && E(i0).IsEmpty())
            i0++;
        return Iterator(this, i0);
    }

    TableType* pTable;
};

namespace AS3 { namespace Instances { namespace fl_events {

// src: PC_PDB_2019 (EventDispatcher, reduced)
class EventDispatcher
{
public:
    struct Listener;

    struct ListenersHash : public ASStringHash<ArrayLH<Listener, 2, ArrayDefaultPolicy>*>
    {
        ~ListenersHash() throw();
    };
};

// src: PC_PDB_2019 0x1422197f0
EventDispatcher::ListenersHash::~ListenersHash() throw()
{
    for (Iterator it = Begin(); !it.IsEnd(); ++it)
        delete it->Second;
}

}}} // AS3::Instances::fl_events
} // GFx
} // Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ListenersHash_dtor

// @f4 0x142219920
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_MouseEvent_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_MouseEvent_dtor

// @f4 0x1422199a0
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_dtor {
// src: PC_PDB_2019 0x1422199a0
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char m_pad[0x20];
				mutable unsigned int uiRefCount;

				void Release() const
				{
					if ((uiRefCount & 0x3FFFFF) != 0)
					{
						--uiRefCount;
						ReleaseInternal();
					}
				}

			private:
				void ReleaseInternal() const;
			};

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				~SPtr() throw()
				{
					if (pObject != 0)
					{
						if (reinterpret_cast<uintptr_t>(pObject) & 1)
							pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
						else
							pObject->Release();
					}
				}
			};

			namespace Instances
			{
				namespace fl_events
				{
					class Event
					{
					public:
						virtual ~Event();
					};

					class __declspec(novtable) MouseEvent : public Event
					{
					public:
						~MouseEvent();

						char m_pad[0x60];
						SPtr<RefCountBaseGC<328> > m_sp;
					};
				}
			}
		}
	}
}

// src: PC_PDB_2019 0x1422199a0
Scaleform::GFx::AS3::Instances::fl_events::MouseEvent::~MouseEvent()
{
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_dtor

// @f4 0x1422199f0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_NetStatusEvent_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_NetStatusEvent_dtor

// @f4 0x142219a70
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_NetStatusEvent_dtor {
// addr: 0x142219a70
// src: reasoned name (symbol map: ?ReleaseNode@ASStringNode@GFx@Scaleform@@QEAAXXZ,
//      ??1Event@fl_events@Instances@AS3@GFx@Scaleform@@UEAA@XZ)

struct Owner
{
    uint64_t pad00[3];
    int32_t refCount;
};

struct Holder
{
    uint64_t pad00[12];
    Owner* second;
    Owner* first;
};

extern void Scaleform_GFx_ASStringNode_ReleaseNode(Owner* owner);
extern void Scaleform_GFx_AS3_Instances_fl_events_Event_dtor(Holder* holder);

void Scaleform_GFx_AS3_Instances_fl_events_NetStatusEvent_dtor(Holder* holder)
{
    Owner* owner = holder->first;
    if (--owner->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(owner);

    owner = holder->second;
    if (--owner->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(owner);

    Scaleform_GFx_AS3_Instances_fl_events_Event_dtor(holder);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_NetStatusEvent_dtor

// @f4 0x142219ab0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_PressAndTapGestureEvent_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_PressAndTapGestureEvent_dtor

// @f4 0x142219b40
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_ProgressEvent_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_ProgressEvent_dtor

// @f4 0x142219bd0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_SecurityErrorEvent_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_SecurityErrorEvent_dtor

// @f4 0x142219c40
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_StageOrientation_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_StageOrientation_dtor

// @f4 0x142219cb0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_StageOrientationEvent_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_StageOrientationEvent_dtor

// @f4 0x142219d30
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_StageOrientationEvent_dtor {
struct Holder;
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(uint32_t*);
void Scaleform_GFx_AS3_Value_ReleaseInternal(uint32_t*);
void Scaleform_GFx_AS3_Instances_fl_events_Event_dtor(Holder*);

struct ValueHolder {
    uint32_t flags;
};

struct Object {
    uint8_t unk00[0x60];
    ValueHolder field60;
    uint8_t unk64[0x1c];
    ValueHolder field80;
};

static inline void ReleaseValue(ValueHolder* holder)
{
    uint32_t flags = holder->flags;
    if ((int)(flags & 0x1f) > 9)
    {
        if ((uint8_t)(flags >> 9) & 1)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef((uint32_t*)holder);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal((uint32_t*)holder);
    }
}

void Scaleform_GFx_AS3_Instances_fl_events_StageOrientationEvent_dtor(Object* object)
{
    ReleaseValue(&object->field80);
    ReleaseValue(&object->field60);
    Scaleform_GFx_AS3_Instances_fl_events_Event_dtor((Holder*)object);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_StageOrientationEvent_dtor

// @f4 0x142219da0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_StatusEvent_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_StatusEvent_dtor

// @f4 0x142219e20
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_StatusEvent_dtor {
// addr: 0x142219a70
// src: reasoned name (symbol map: ?ReleaseNode@ASStringNode@GFx@Scaleform@@QEAAXXZ,
//      ??1Event@fl_events@Instances@AS3@GFx@Scaleform@@UEAA@XZ)

struct Owner
{
    uint64_t pad00[3];
    int32_t refCount;
};

struct Holder
{
    uint64_t pad00[12];
    Owner* second;
    Owner* first;
};

extern void Scaleform_GFx_ASStringNode_ReleaseNode(Owner* owner);
extern void Scaleform_GFx_AS3_Instances_fl_events_Event_dtor(Holder* holder);

void Scaleform_GFx_AS3_Instances_fl_events_StatusEvent_dtor(Holder* holder)
{
    Owner* owner = holder->first;
    if (--owner->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(owner);

    owner = holder->second;
    if (--owner->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(owner);

    Scaleform_GFx_AS3_Instances_fl_events_Event_dtor(holder);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_StatusEvent_dtor

// @f4 0x142219e60
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_SyncEvent_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_SyncEvent_dtor

// @f4 0x142219ed0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_TextEvent_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_TextEvent_dtor

// @f4 0x142219f50
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TextEvent_dtor {
extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(void* node);
extern "C" void Scaleform_GFx_AS3_Instances_fl_events_Event_dtor(void* self);

// A reference-counted string node: the count at +0x18.
struct TextEventStringNode {
    void* unk00;
    void* unk08;
    void* unk10;
    int m_refCount;  // 18
};

// A text event: the string node pointer at +0x60.
struct TextEventBody {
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
    TextEventStringNode* m_stringNode;  // 60
};

// Drops the event's string node reference (freeing the node at zero), then runs the base destructor.
void Scaleform_GFx_AS3_Instances_fl_events_TextEvent_dtor(TextEventBody* self) {
    TextEventStringNode* node = self->m_stringNode;
    if (--node->m_refCount == 0) {
        Scaleform_GFx_ASStringNode_ReleaseNode(node);
    }
    Scaleform_GFx_AS3_Instances_fl_events_Event_dtor(self);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TextEvent_dtor

// @f4 0x142219f80
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_TimerEvent_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_TimerEvent_dtor

// @f4 0x14221a010
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_TouchEvent_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_TouchEvent_dtor

// @f4 0x14221a090
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_dtor {
// src: PC_PDB_2019 0x14221a090
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char m_pad[0x20];
				mutable unsigned int uiRefCount;

				void Release() const
				{
					if ((uiRefCount & 0x3FFFFF) != 0)
					{
						--uiRefCount;
						ReleaseInternal();
					}
				}

			private:
				void ReleaseInternal() const;
			};

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				~SPtr() throw()
				{
					if (pObject != 0)
					{
						if (reinterpret_cast<uintptr_t>(pObject) & 1)
							pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
						else
							pObject->Release();
					}
				}
			};

			namespace Instances
			{
				namespace fl_events
				{
					class Event
					{
					public:
						virtual ~Event();
					};

					class __declspec(novtable) TouchEvent : public Event
					{
					public:
						~TouchEvent();

						char m_pad[0x60];
						SPtr<RefCountBaseGC<328> > m_sp;
					};
				}
			}
		}
	}
}

// src: PC_PDB_2019 0x14221a090
Scaleform::GFx::AS3::Instances::fl_events::TouchEvent::~TouchEvent()
{
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_TouchEvent_dtor

// @f4 0x14221a0e0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_TransformGestureEvent_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_TransformGestureEvent_dtor

// @f4 0x14221a1b0
namespace ns_Scaleform_AutoPtr_operator_assign_AS3_Obj_Events_All {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * Scaleform_Memory_pGlobalHeap;
extern void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ListenersHash_dtor(uint64_t);

int64_t * Scaleform_AutoPtr_operator_assign_AS3_Obj_Events_All(int64_t *argument1,int64_t argument2)
{
  int64_t value1;

  value1 = *argument1;
  if (value1 != argument2) {
    if ((value1 != 0) && ((char)argument1[1] != '\0')) {
      *(uint8_t *)(argument1 + 1) = 0;
      Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ListenersHash_dtor((uint64_t)(value1 + 8));
      Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ListenersHash_dtor((uint64_t)(value1));
      ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(value1));
    }
    *argument1 = argument2;
  }
  *(bool *)(argument1 + 1) = argument2 != 0;
  return argument1;
}
}   // namespace ns_Scaleform_AutoPtr_operator_assign_AS3_Obj_Events_All

// @f4 0x14221a220
namespace ns_Scaleform_HashNode_operator_assign_AS3_Obj_Events_All {
namespace Scaleform { namespace GFx {
struct ASStringNode
{
    char unk00[0x18];
    int RefCount;
    void ReleaseNode();
};
class ASString
{
public:
    ASStringNode* pNode;
    ASString& operator=(const ASString& src)
    {
        ASStringNode* n = src.pNode;
        ++n->RefCount;
        ASStringNode* old = pNode;
        if (--old->RefCount == 0)
            old->ReleaseNode();
        pNode = n;
        return *this;
    }
};
struct HashNodeX
{
    ASString First;
    void* Second;
    HashNodeX& Scaleform_HashNode_operator_assign_AS3_Obj_Events_All(const HashNodeX& that);
};
// src: PC_PDB_2019 0x14221a220
HashNodeX& HashNodeX::Scaleform_HashNode_operator_assign_AS3_Obj_Events_All(const HashNodeX& that)
{
    First = that.First;
    Second = that.Second;
    return *this;
}
}}
}   // namespace ns_Scaleform_HashNode_operator_assign_AS3_Obj_Events_All

// @f4 0x14221a270
namespace ns_Scaleform_HashNode_operator_assign_AS3_Obj_Events_All_2 {
// A reference-counted string node: the count at +0x18.
class AStringNode
{
public:
    unsigned int m_unk00;   // 00
    unsigned int m_unk04;   // 04
    unsigned int m_unk08;   // 08
    unsigned int m_unk0c;   // 0C
    unsigned int m_unk10;   // 10
    unsigned int m_unk14;   // 14
    long m_refCount;        // 18
};

// Scaleform::GFx::ASStringNode::ReleaseNode
void Scaleform_GFx_ASStringNode_ReleaseNode(void* node);

struct NodeRef
{
    AStringNode** m_first;   // 00
    AStringNode** m_second;  // 08
};

struct HashNode
{
    AStringNode* m_first;   // 00
    AStringNode* m_second;  // 08

    void Scaleform_HashNode_operator_assign_AS3_Obj_Events_All_2(const NodeRef& src);
};

// Assigns a node reference, incrementing the new nodes and releasing the old: src: PC_PDB_2019 0x14221a270
void HashNode::Scaleform_HashNode_operator_assign_AS3_Obj_Events_All_2(const NodeRef& src)
{
    AStringNode* first = *src.m_first;
    ++first->m_refCount;
    AStringNode* old = m_first;
    if (--old->m_refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(old);
    m_first = first;
    AStringNode** secondSlot = src.m_second;
    m_second = *secondSlot;
}
}   // namespace ns_Scaleform_HashNode_operator_assign_AS3_Obj_Events_All_2

// @f4 0x14221a2c0
namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_AS3_Obj_Events_All {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);

RCntPtr** target(RCntPtr** self, RCntPtr** other) {
    if (other != self) {
        RCntPtr* p = *other;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        RCntPtr* old = *self;
        if (old) {
            if (reinterpret_cast<uintptr_t>(old) & 1) {
                *self = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(old) - 1);
            } else if ((old->refCount20 & 0x3fffff) != 0) {
                --old->refCount20;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(old);
            }
        }
        *self = *other;
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_AS3_Obj_Events_All

// @f4 0x14221a340
namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_AS3_Obj_Events_All_2 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);

RCntPtr** target(RCntPtr** self, RCntPtr** other) {
    if (other != self) {
        RCntPtr* p = *other;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        RCntPtr* old = *self;
        if (old) {
            if (reinterpret_cast<uintptr_t>(old) & 1) {
                *self = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(old) - 1);
            } else if ((old->refCount20 & 0x3fffff) != 0) {
                --old->refCount20;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(old);
            }
        }
        *self = *other;
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_AS3_Obj_Events_All_2

// @f4 0x14221a610
namespace ns_Scaleform_ArrayLH_scalar_deleting_dtor_AS3_Obj_Events_All {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_ArrayDataBase_dtor_AS3_Obj_Events_All(void*, int);

void* Scaleform_ArrayLH_scalar_deleting_dtor_AS3_Obj_Events_All(void* apArg1, int apArg2)
{
    Scaleform_ArrayDataBase_dtor_AS3_Obj_Events_All(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_ArrayLH_scalar_deleting_dtor_AS3_Obj_Events_All

// @f4 0x14221a650
namespace ns_Scaleform_HashNode_scalar_deleting_dtor_AS3_Obj_Events_All {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

void operator_delete_void(void*);
void Scaleform_GFx_ASStringNode_ReleaseNode(void*, int);

void* Scaleform_HashNode_scalar_deleting_dtor_AS3_Obj_Events_All(Object* apArg1, int apArg2)
{
    void* value = apArg1->m0;
    if (--apArg1->m0->m18 == 0)
    {
        Scaleform_GFx_ASStringNode_ReleaseNode(value, apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_void(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_HashNode_scalar_deleting_dtor_AS3_Obj_Events_All

// @f4 0x14221a690
namespace ns_Scaleform_GFx_AS3_SPtr_scalar_deleting_dtor_AS3_Obj_Events_All {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

void operator_delete_void(void*);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*, int);

void* Scaleform_GFx_AS3_SPtr_scalar_deleting_dtor_AS3_Obj_Events_All(Object* apArg1, int apArg2)
{
    if (apArg1->m0 != 0)
    {
        if ((((unsigned __int64)apArg1->m0) & 1) != 0)
        {
            apArg1->m0 = (Object2*)((uint8_t*)apArg1->m0 - 1);
        }
        else
        {
            if ((apArg1->m0->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->m0;
                apArg1->m0->m20 = apArg1->m0->m20 - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value2, apArg2);
            }
        }
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_void(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_scalar_deleting_dtor_AS3_Obj_Events_All

// @f4 0x14221a6f0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_AccelerometerEvent_scalar_deleting_dtor {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_AccelerometerEvent_scalar_deleting_dtor

// @f4 0x14221a760
namespace ns_Scaleform_GFx_AS3_Classes_fl_events_AccelerometerEvent_scalar_deleting_dtor {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Class_dtor(void*, int);

void* Scaleform_GFx_AS3_Classes_fl_events_AccelerometerEvent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_events_AccelerometerEvent_scalar_deleting_dtor

// @f4 0x14221a7a0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_AccelerometerEvent_scalar_deleting_dtor {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(void*, int);

void* Scaleform_GFx_AS3_InstanceTraits_fl_events_AccelerometerEvent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_AccelerometerEvent_scalar_deleting_dtor

// @f4 0x14221a7e0
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_AccelerometerEvent_scalar_deleting_dtor {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Instances_fl_events_Event_dtor(void*, int);

void* Scaleform_GFx_AS3_Instances_fl_events_AccelerometerEvent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Instances_fl_events_Event_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_AccelerometerEvent_scalar_deleting_dtor

// @f4 0x14221a820
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_ActivityEvent_scalar_deleting_dtor {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_ActivityEvent_scalar_deleting_dtor

// @f4 0x14221a890
namespace ns_Scaleform_GFx_AS3_Classes_fl_events_ActivityEvent_scalar_deleting_dtor {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Class_dtor(void*, int);

void* Scaleform_GFx_AS3_Classes_fl_events_ActivityEvent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_events_ActivityEvent_scalar_deleting_dtor

// @f4 0x14221a8d0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_AppLifecycleEvent_scalar_deleting_dtor {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_AppLifecycleEvent_scalar_deleting_dtor

// @f4 0x14221a940
namespace ns_Scaleform_GFx_AS3_Classes_fl_events_AppLifecycleEvent_scalar_deleting_dtor {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Class_dtor(void*, int);

void* Scaleform_GFx_AS3_Classes_fl_events_AppLifecycleEvent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_events_AppLifecycleEvent_scalar_deleting_dtor

// @f4 0x14221a980
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_AppLifecycleEvent_scalar_deleting_dtor {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(void*, int);

void* Scaleform_GFx_AS3_InstanceTraits_fl_events_AppLifecycleEvent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_AppLifecycleEvent_scalar_deleting_dtor

// @f4 0x14221a9c0
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_AppLifecycleEvent_scalar_deleting_dtor {
struct Holder;
struct Manager_14221b0b0;

struct Object
{
    uint8_t unk00[0x60];
    uint32_t flags;
};

struct Manager_14221a9c0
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
    virtual void unk60(Object* object);
};

extern Manager_14221b0b0* Scaleform_Memory_pGlobalHeap;

void Scaleform_GFx_AS3_Value_ReleaseWeakRef(uint32_t* flags);
void Scaleform_GFx_AS3_Value_ReleaseInternal(uint32_t* flags);
void Scaleform_GFx_AS3_Instances_fl_events_Event_dtor(Holder*);

Object* Scaleform_GFx_AS3_Instances_fl_events_AppLifecycleEvent_scalar_deleting_dtor(Object* object, int destroy)
{
    uint32_t flags = object->flags;
    if ((int)(flags & 0x1f) > 9)
    {
        if ((uint8_t)(flags >> 9) & 1)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(&object->flags);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(&object->flags);
    }

    Scaleform_GFx_AS3_Instances_fl_events_Event_dtor(reinterpret_cast<Holder*>(object));

    if (destroy & 1)
    {
        Manager_14221a9c0* manager = (*reinterpret_cast<Manager_14221a9c0**>(&Scaleform_Memory_pGlobalHeap));
        manager->unk60(object);
    }

    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_AppLifecycleEvent_scalar_deleting_dtor

// @f4 0x14221aa30
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_AsyncErrorEvent_scalar_deleting_dtor {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_AsyncErrorEvent_scalar_deleting_dtor

// @f4 0x14221aaa0
namespace ns_Scaleform_GFx_AS3_Classes_fl_events_AsyncErrorEvent_scalar_deleting_dtor {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Class_dtor(void*, int);

void* Scaleform_GFx_AS3_Classes_fl_events_AsyncErrorEvent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_events_AsyncErrorEvent_scalar_deleting_dtor

// @f4 0x14221aae0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_AsyncErrorEvent_scalar_deleting_dtor {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(void*, int);

void* Scaleform_GFx_AS3_InstanceTraits_fl_events_AsyncErrorEvent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_AsyncErrorEvent_scalar_deleting_dtor

// @f4 0x14221ab20
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_AsyncErrorEvent_scalar_deleting_dtor {
struct Holder;
struct Manager_14221b0b0;
struct RefCounted_1422190e0;
struct RefCounted_14221eb10;

struct Object;

struct RefCounted_14221ab20
{
    uint8_t unk00[0x20];
    uint32_t flags;
};

struct Owner
{
    uint8_t unk00[0x18];
    int refCount;
};

struct Allocator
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
    virtual void Free(Object* object);
};

struct Object
{
    void* vtable;
    uint8_t unk08[0x58];
    Owner* owner;
    uint8_t unk68[0x08];
    RefCounted_14221ab20* ref;
};

extern void* Scaleform_GFx_AS3_Instances_fl_events_AsyncErrorEvent_vftable;
extern Manager_14221b0b0* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefCounted_1422190e0*);
void Scaleform_GFx_ASStringNode_ReleaseNode(RefCounted_14221eb10*);
void Scaleform_GFx_AS3_Instances_fl_events_Event_dtor(Holder*);

Object* Scaleform_GFx_AS3_Instances_fl_events_AsyncErrorEvent_scalar_deleting_dtor(Object* object, int deleteFlag)
{
    object->vtable = &Scaleform_GFx_AS3_Instances_fl_events_AsyncErrorEvent_vftable;

    RefCounted_14221ab20* ref = object->ref;
    if (ref != 0)
    {
        if ((reinterpret_cast<uintptr_t>(ref) & 1) != 0)
        {
            object->ref = reinterpret_cast<RefCounted_14221ab20*>(reinterpret_cast<uintptr_t>(ref) - 1);
        }
        else
        {
            uint32_t flags = ref->flags;
            if ((flags & 0x3fffff) != 0)
            {
                ref->flags = flags - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(reinterpret_cast<RefCounted_1422190e0*>(ref));
            }
        }
    }

    Owner* owner = object->owner;
    if (--owner->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(reinterpret_cast<RefCounted_14221eb10*>(owner));

    Scaleform_GFx_AS3_Instances_fl_events_Event_dtor(reinterpret_cast<Holder*>(object));

    if ((deleteFlag & 1) != 0)
    {
        Allocator* allocator = (*reinterpret_cast<Allocator**>(&Scaleform_Memory_pGlobalHeap));
        allocator->Free(object);
    }

    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_AsyncErrorEvent_scalar_deleting_dtor

// @f4 0x14221aba0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_ContextMenuEvent_scalar_deleting_dtor {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_ContextMenuEvent_scalar_deleting_dtor

// @f4 0x14221ac10
namespace ns_Scaleform_GFx_AS3_Classes_fl_events_ContextMenuEvent_scalar_deleting_dtor {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Class_dtor(void*, int);

void* Scaleform_GFx_AS3_Classes_fl_events_ContextMenuEvent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_events_ContextMenuEvent_scalar_deleting_dtor

// @f4 0x14221ac50
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_DataEvent_scalar_deleting_dtor {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_DataEvent_scalar_deleting_dtor

// @f4 0x14221acc0
namespace ns_Scaleform_GFx_AS3_Classes_fl_events_DataEvent_scalar_deleting_dtor {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Class_dtor(void*, int);

void* Scaleform_GFx_AS3_Classes_fl_events_DataEvent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_events_DataEvent_scalar_deleting_dtor

// @f4 0x14221ad00
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_ErrorEvent_scalar_deleting_dtor {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_ErrorEvent_scalar_deleting_dtor

// @f4 0x14221ad70
namespace ns_Scaleform_GFx_AS3_Classes_fl_events_ErrorEvent_scalar_deleting_dtor {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Class_dtor(void*, int);

void* Scaleform_GFx_AS3_Classes_fl_events_ErrorEvent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_events_ErrorEvent_scalar_deleting_dtor

// @f4 0x14221adb0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_ErrorEvent_scalar_deleting_dtor {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(void*, int);

void* Scaleform_GFx_AS3_InstanceTraits_fl_events_ErrorEvent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_ErrorEvent_scalar_deleting_dtor

// @f4 0x14221adf0
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_ErrorEvent_scalar_deleting_dtor {
struct Heap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);   // slot 12 (+0x60)  src: reasoned
};

struct ASStringNode {
    char pad[0x18];
    int RefCount;
    void Scaleform_GFx_ASStringNode_ReleaseNode();   // ReleaseNode  src: PDB
};

struct ErrorEvent {
    char pad[0x60];
    ASStringNode* pText;   // src: reasoned
    void Scaleform_GFx_AS3_Instances_fl_events_Event_dtor();   // Event::~Event  src: PDB
};

extern Heap* Scaleform_Memory_pGlobalHeap;   // src: reasoned

// src: PC_PDB_2019 0x14221adf0
ErrorEvent* Scaleform_GFx_AS3_Instances_fl_events_ErrorEvent_scalar_deleting_dtor(ErrorEvent* self, unsigned flags) {
    ASStringNode* node = self->pText;
    if (--node->RefCount == 0) {
        node->Scaleform_GFx_ASStringNode_ReleaseNode();
    }
    self->Scaleform_GFx_AS3_Instances_fl_events_Event_dtor();
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_ErrorEvent_scalar_deleting_dtor

// @f4 0x14221ae40
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_Event_scalar_deleting_dtor {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_Event_scalar_deleting_dtor

// @f4 0x14221aeb0
namespace ns_Scaleform_GFx_AS3_Classes_fl_events_Event_scalar_deleting_dtor {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Class_dtor(void*, int);

void* Scaleform_GFx_AS3_Classes_fl_events_Event_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_events_Event_scalar_deleting_dtor

// @f4 0x14221aef0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_Event_scalar_deleting_dtor {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(void*, int);

void* Scaleform_GFx_AS3_InstanceTraits_fl_events_Event_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_Event_scalar_deleting_dtor

// @f4 0x14221af30
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_Event_scalar_deleting_dtor {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Instances_fl_events_Event_dtor(void*, int);

void* Scaleform_GFx_AS3_Instances_fl_events_Event_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Instances_fl_events_Event_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_Event_scalar_deleting_dtor

// @f4 0x14221af70
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_scalar_deleting_dtor {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_scalar_deleting_dtor

// @f4 0x14221afe0
namespace ns_Scaleform_GFx_AS3_Classes_fl_events_EventDispatcher_scalar_deleting_dtor {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Classes_fl_events_EventDispatcher_dtor(void*, int);

void* Scaleform_GFx_AS3_Classes_fl_events_EventDispatcher_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Classes_fl_events_EventDispatcher_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_events_EventDispatcher_scalar_deleting_dtor

// @f4 0x14221b020
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_scalar_deleting_dtor {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(void*, int);

void* Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_scalar_deleting_dtor

// @f4 0x14221b060
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_scalar_deleting_dtor {
struct Manager_14221b0b0;

extern void* Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_vftable;
extern Manager_14221b0b0* Scaleform_Memory_pGlobalHeap;

void Scaleform_AutoPtr_dtor_AS3_Obj_Events_All(void* object);
void Scaleform_GFx_AS3_Instance_dtor(void* object);

struct Object
{
    void* vtable;
    char unk08[0x40];
    void* unk48;
};

Object* Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_scalar_deleting_dtor(Object* self, int flags)
{
    self->vtable = &Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_vftable;
    Scaleform_AutoPtr_dtor_AS3_Obj_Events_All(&self->unk48);
    Scaleform_GFx_AS3_Instance_dtor(self);

    if (flags & 1)
    {
        void* manager = Scaleform_Memory_pGlobalHeap;
        void** vtbl = *(void***)manager;
        typedef void (*FreeFn)(void*, void*);
        ((FreeFn)vtbl[0x60 / 8])(manager, self);
    }

    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_scalar_deleting_dtor

// @f4 0x14221b0b0
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_EventDispatcherImpl_scalar_deleting_dtor {
struct Object
{
    uint64_t unk00;
    void* unk08;
};

void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ListenersHash_dtor(void* entry);

struct Manager_14221b0b0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68(Object* entry);
};

extern Manager_14221b0b0* Scaleform_Memory_pGlobalHeap;

Object* Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_EventDispatcherImpl_scalar_deleting_dtor(Object* entry, uint32_t flags)
{
    Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ListenersHash_dtor(&entry->unk08);
    Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ListenersHash_dtor(entry);

    if (flags & 1)
    {
        Manager_14221b0b0* manager = Scaleform_Memory_pGlobalHeap;
        manager->unk68(entry);
    }

    return entry;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_EventDispatcherImpl_scalar_deleting_dtor

// @f4 0x14221b100
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_EventPhase_scalar_deleting_dtor {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_EventPhase_scalar_deleting_dtor

// @f4 0x14221b170
namespace ns_Scaleform_GFx_AS3_Classes_fl_events_EventPhase_scalar_deleting_dtor {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Class_dtor(void*, int);

void* Scaleform_GFx_AS3_Classes_fl_events_EventPhase_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_events_EventPhase_scalar_deleting_dtor

// @f4 0x14221b1b0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_FocusEvent_scalar_deleting_dtor {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_FocusEvent_scalar_deleting_dtor

// @f4 0x14221b220
namespace ns_Scaleform_GFx_AS3_Classes_fl_events_FocusEvent_scalar_deleting_dtor {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Class_dtor(void*, int);

void* Scaleform_GFx_AS3_Classes_fl_events_FocusEvent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_events_FocusEvent_scalar_deleting_dtor

// @f4 0x14221b260
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_FocusEvent_scalar_deleting_dtor {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(void*, int);

void* Scaleform_GFx_AS3_InstanceTraits_fl_events_FocusEvent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_FocusEvent_scalar_deleting_dtor

// @f4 0x14221b2a0
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x68];
    Object2* m68; // +0x68
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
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
    virtual void vf12(void*);
};

extern Object3* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*, int);
void Scaleform_GFx_AS3_Instances_fl_events_Event_dtor(void*);

void* Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    if (apArg1->m68 != 0)
    {
        if ((((unsigned __int64)apArg1->m68) & 1) != 0)
        {
            apArg1->m68 = (Object2*)((uint8_t*)apArg1->m68 - 1);
        }
        else
        {
            if ((apArg1->m68->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->m68;
                apArg1->m68->m20 = apArg1->m68->m20 - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value2, apArg2);
            }
        }
    }
    Scaleform_GFx_AS3_Instances_fl_events_Event_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_FocusEvent_scalar_deleting_dtor

// @f4 0x14221b310
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_FullScreenEvent_scalar_deleting_dtor {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_FullScreenEvent_scalar_deleting_dtor

// @f4 0x14221b380
namespace ns_Scaleform_GFx_AS3_Classes_fl_events_FullScreenEvent_scalar_deleting_dtor {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Class_dtor(void*, int);

void* Scaleform_GFx_AS3_Classes_fl_events_FullScreenEvent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_events_FullScreenEvent_scalar_deleting_dtor

// @f4 0x14221b3c0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_GeolocationEvent_scalar_deleting_dtor {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_GeolocationEvent_scalar_deleting_dtor

// @f4 0x14221b430
namespace ns_Scaleform_GFx_AS3_Classes_fl_events_GeolocationEvent_scalar_deleting_dtor {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Class_dtor(void*, int);

void* Scaleform_GFx_AS3_Classes_fl_events_GeolocationEvent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_events_GeolocationEvent_scalar_deleting_dtor

// @f4 0x14221b470
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_GeolocationEvent_scalar_deleting_dtor {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(void*, int);

void* Scaleform_GFx_AS3_InstanceTraits_fl_events_GeolocationEvent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_GeolocationEvent_scalar_deleting_dtor

// @f4 0x14221b4b0
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_scalar_deleting_dtor {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Instances_fl_events_Event_dtor(void*, int);

void* Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Instances_fl_events_Event_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GeolocationEvent_scalar_deleting_dtor

// @f4 0x14221b4f0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_GestureEvent_scalar_deleting_dtor {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_GestureEvent_scalar_deleting_dtor

// @f4 0x14221b560
namespace ns_Scaleform_GFx_AS3_Classes_fl_events_GestureEvent_scalar_deleting_dtor {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Class_dtor(void*, int);

void* Scaleform_GFx_AS3_Classes_fl_events_GestureEvent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_events_GestureEvent_scalar_deleting_dtor

// @f4 0x14221b5a0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_GestureEvent_scalar_deleting_dtor {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(void*, int);

void* Scaleform_GFx_AS3_InstanceTraits_fl_events_GestureEvent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_GestureEvent_scalar_deleting_dtor

// @f4 0x14221b5e0
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_scalar_deleting_dtor {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Instances_fl_events_Event_dtor(void*, int);

void* Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Instances_fl_events_Event_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_GestureEvent_scalar_deleting_dtor

// @f4 0x14221b620
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_GesturePhase_scalar_deleting_dtor {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_GesturePhase_scalar_deleting_dtor

// @f4 0x14221b690
namespace ns_Scaleform_GFx_AS3_Classes_fl_events_GesturePhase_scalar_deleting_dtor {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Class_dtor(void*, int);

void* Scaleform_GFx_AS3_Classes_fl_events_GesturePhase_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_events_GesturePhase_scalar_deleting_dtor

// @f4 0x14221b6d0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_HTTPStatusEvent_scalar_deleting_dtor {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_HTTPStatusEvent_scalar_deleting_dtor

// @f4 0x14221b740
namespace ns_Scaleform_GFx_AS3_Classes_fl_events_HTTPStatusEvent_scalar_deleting_dtor {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Class_dtor(void*, int);

void* Scaleform_GFx_AS3_Classes_fl_events_HTTPStatusEvent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_events_HTTPStatusEvent_scalar_deleting_dtor

// @f4 0x14221b780
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_IEventDispatcher_scalar_deleting_dtor {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_IEventDispatcher_scalar_deleting_dtor

// @f4 0x14221b860
namespace ns_Scaleform_GFx_AS3_Classes_fl_events_IMEEvent_scalar_deleting_dtor {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Class_dtor(void*, int);

void* Scaleform_GFx_AS3_Classes_fl_events_IMEEvent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_events_IMEEvent_scalar_deleting_dtor

// @f4 0x14221b8a0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_IMEEvent_scalar_deleting_dtor {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(void*, int);

void* Scaleform_GFx_AS3_InstanceTraits_fl_events_IMEEvent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_IMEEvent_scalar_deleting_dtor

// @f4 0x14221b8e0
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_IMEEvent_scalar_deleting_dtor {
class Allocator
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void Free(void* block);     // 0x60
};

extern Allocator* Scaleform_Memory_pGlobalHeap;
inline Allocator& GetAllocator() { return *Scaleform_Memory_pGlobalHeap; }

namespace Scaleform { namespace GFx {

struct ASStringNode
{
    char pad[0x18];
    int RefCount;
    void ReleaseNode();
};

class ASString
{
public:
    ~ASString() { ASStringNode* node = pNode; if (--node->RefCount == 0) node->ReleaseNode(); }
    ASStringNode* pNode;
};

namespace AS3 { namespace Instances { namespace fl {

class Object_Scaleform_GFx_AS3_Instances_fl_events_Event_dtor
{
public:
    virtual ~Object_Scaleform_GFx_AS3_Instances_fl_events_Event_dtor() throw();
    char pad08[0x60 - 8];
};

class __declspec(novtable) IMEEvent : public Object_Scaleform_GFx_AS3_Instances_fl_events_Event_dtor
{
public:
    virtual ~IMEEvent() throw() {}

    static void operator delete(void* p) { GetAllocator().Free(p); }

    void* Scaleform_GFx_AS3_Instances_fl_events_IMEEvent_scalar_deleting_dtor(uint32_t flags);

    ASString text;      // 0x60
};

// src: PC_PDB_2019 0x14221b8e0
void* IMEEvent::Scaleform_GFx_AS3_Instances_fl_events_IMEEvent_scalar_deleting_dtor(uint32_t flags)
{
    this->IMEEvent::~IMEEvent();
    if (flags & 1)
        operator delete(this);
    return this;
}

}}}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_IMEEvent_scalar_deleting_dtor

// @f4 0x14221b930
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_IOErrorEvent_scalar_deleting_dtor {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_IOErrorEvent_scalar_deleting_dtor

// @f4 0x14221b9a0
namespace ns_Scaleform_GFx_AS3_Classes_fl_events_IOErrorEvent_scalar_deleting_dtor {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Class_dtor(void*, int);

void* Scaleform_GFx_AS3_Classes_fl_events_IOErrorEvent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_events_IOErrorEvent_scalar_deleting_dtor

// @f4 0x14221b9e0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_IOErrorEvent_scalar_deleting_dtor {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(void*, int);

void* Scaleform_GFx_AS3_InstanceTraits_fl_events_IOErrorEvent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_IOErrorEvent_scalar_deleting_dtor

// @f4 0x14221ba20
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_IOErrorEvent_scalar_deleting_dtor {
struct Holder;
struct Manager_14221b0b0;
struct RefCounted_14221eb10;

struct RefCounted_14221ba20
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int refCount;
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
    RefCounted_14221ba20* field60;
    uint64_t unk68;
    RefCounted_14221ba20* field70;
};

struct Manager_14221ba20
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
    virtual void unk60(Object* object);
};

extern Manager_14221b0b0* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_ASStringNode_ReleaseNode(RefCounted_14221eb10*);
void Scaleform_GFx_AS3_Instances_fl_events_Event_dtor(Holder*);

Object* Scaleform_GFx_AS3_Instances_fl_events_IOErrorEvent_scalar_deleting_dtor(Object* object, int flags)
{
    RefCounted_14221ba20* r70 = object->field70;
    if (--r70->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(reinterpret_cast<RefCounted_14221eb10*>(r70));

    RefCounted_14221ba20* r60 = object->field60;
    if (--r60->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(reinterpret_cast<RefCounted_14221eb10*>(r60));

    Scaleform_GFx_AS3_Instances_fl_events_Event_dtor(reinterpret_cast<Holder*>(object));

    if (flags & 1)
        (*reinterpret_cast<Manager_14221ba20**>(&Scaleform_Memory_pGlobalHeap))->unk60(object);

    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_IOErrorEvent_scalar_deleting_dtor

// @f4 0x14221ba80
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_KeyboardEvent_scalar_deleting_dtor {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_KeyboardEvent_scalar_deleting_dtor

// @f4 0x14221baf0
namespace ns_Scaleform_GFx_AS3_Classes_fl_events_KeyboardEvent_scalar_deleting_dtor {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Class_dtor(void*, int);

void* Scaleform_GFx_AS3_Classes_fl_events_KeyboardEvent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_events_KeyboardEvent_scalar_deleting_dtor

// @f4 0x14221bb30
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_KeyboardEvent_scalar_deleting_dtor {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(void*, int);

void* Scaleform_GFx_AS3_InstanceTraits_fl_events_KeyboardEvent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_KeyboardEvent_scalar_deleting_dtor

// @f4 0x14221bb70
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_scalar_deleting_dtor {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Instances_fl_events_Event_dtor(void*, int);

void* Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Instances_fl_events_Event_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_KeyboardEvent_scalar_deleting_dtor

// @f4 0x14221bbb0
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_Listener_scalar_deleting_dtor {
void FreeDefaultAlignedAllocation(void* a_ptr);

namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			class Value
			{
			public:
				~Value()
				{
					uint32_t f = Flags;
					if (static_cast<int32_t>(f & 0x1F) > 9) {
						if (IsWeakFlag(f))
							ReleaseWeakRef();
						else
							ReleaseInternal();
					}
				}

				static bool IsWeakFlag(uint32_t a_flags) { return ((a_flags >> 9) & 1) != 0; }

				uint32_t Flags;  // 00
				uint32_t pad04;  // 04
				void* Bonus;     // 08
				void* pObject;   // 10
				uint64_t unk18;  // 18

			private:
				void ReleaseWeakRef();
				void ReleaseInternal();  // ReleaseInternal
			};

			namespace Instances
			{
				namespace fl_events
				{
					class EventDispatcher
					{
					public:
						struct Listener
						{
							static void operator delete(void* p) { FreeDefaultAlignedAllocation(p); }
							void* Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_Listener_scalar_deleting_dtor(unsigned int flags);

							int32_t Priority;  // 00
							uint32_t pad04;    // 04
							Value mFunction;   // 08
						};
					};

					// src: PC_PDB_2019 0x14221bbb0 (scalar deleting destructor)
					void* EventDispatcher::Listener::Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_Listener_scalar_deleting_dtor(unsigned int flags)
					{
						this->~Listener();
						if (flags & 1)
							operator delete(this);
						return this;
					}
				}
			}
		}
	}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_Listener_scalar_deleting_dtor

// @f4 0x14221bc10
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_MouseEvent_scalar_deleting_dtor {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_MouseEvent_scalar_deleting_dtor

// @f4 0x14221bc80
namespace ns_Scaleform_GFx_AS3_Classes_fl_events_MouseEvent_scalar_deleting_dtor {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Class_dtor(void*, int);

void* Scaleform_GFx_AS3_Classes_fl_events_MouseEvent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_events_MouseEvent_scalar_deleting_dtor

// @f4 0x14221bcc0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_MouseEvent_scalar_deleting_dtor {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(void*, int);

void* Scaleform_GFx_AS3_InstanceTraits_fl_events_MouseEvent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_MouseEvent_scalar_deleting_dtor

// @f4 0x14221bd00
namespace ns_Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x68];
    Object2* m68; // +0x68
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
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
    virtual void vf12(void*);
};

extern Object3* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*, int);
void Scaleform_GFx_AS3_Instances_fl_events_Event_dtor(void*);

void* Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    if (apArg1->m68 != 0)
    {
        if ((((unsigned __int64)apArg1->m68) & 1) != 0)
        {
            apArg1->m68 = (Object2*)((uint8_t*)apArg1->m68 - 1);
        }
        else
        {
            if ((apArg1->m68->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->m68;
                apArg1->m68->m20 = apArg1->m68->m20 - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value2, apArg2);
            }
        }
    }
    Scaleform_GFx_AS3_Instances_fl_events_Event_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_events_MouseEvent_scalar_deleting_dtor

// @f4 0x14221bd70
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_NetStatusEvent_scalar_deleting_dtor {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct ScaleformHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};

extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_events_NetStatusEvent_scalar_deleting_dtor

// @f4 0x14221bde0
namespace ns_Scaleform_GFx_AS3_Classes_fl_events_NetStatusEvent_scalar_deleting_dtor {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Class_dtor(void*, int);

void* Scaleform_GFx_AS3_Classes_fl_events_NetStatusEvent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_events_NetStatusEvent_scalar_deleting_dtor

// @f4 0x14221be20
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_NetStatusEvent_scalar_deleting_dtor {
struct Object;

struct Object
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
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(void*, int);

void* Scaleform_GFx_AS3_InstanceTraits_fl_events_NetStatusEvent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_events_NetStatusEvent_scalar_deleting_dtor
