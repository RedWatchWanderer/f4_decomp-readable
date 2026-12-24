// Functions of Scaleform/gfx/as3/obj/system/as3_obj_system_capabilities in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <string.h>

// @f4 0x1422a7250
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_system_IME_2 {
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_system::IME,2,bool>::Func
// Unboxes no arguments, calls the native method at its thunk offset and
// stores the returned bool into the result value. // src: PC_PDB_2019 0x1422a7250

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

struct ThunkInfo;

// src: PC_PDB_2019 0x1422a7250
union VU1
{
    bool VBool;
    int VInt;
    unsigned int VUInt;
    char* VStr;
    void* VObj;
    double VNumber;
};

// src: PC_PDB_2019 0x1422a7250
struct VSUnion
{
    VU1 _1;
    void* _2;
};

// src: PC_PDB_2019 0x1422a7250
union VU
{
    VSUnion VS;
};

// ActionScript value: type flags followed by a 16-byte union. // src: PC_PDB_2019 0x1422a7250
class Value
{
public:
    unsigned long Flags;   // +0x00
    unsigned int m_pad04;  // +0x04
    void* m_pad08;         // +0x08
    VU value;              // +0x10
};

// src: PC_PDB_2019 0x1422a7250
class VM
{
public:
    char pad[0xa8];
    bool HandleException; // +0xa8
};

// Argument collector of the thunk: the VM and result so the callee can be
// checked for a thrown exception, plus the native result storage. // src: PC_PDB_2019 0x1422a7250
template <class R>
struct UnboxArgV0
{
    VM* Vm;        // +0x00
    Value* Result; // +0x08
    R r;           // +0x10
};

namespace Classes
{
namespace fl_system
{
class IME;
}
}

template <class T, int N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& __formal, VM& vm, const Value& obj, Value& result, unsigned int args,
                     const Value* argValues);
};

extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_system_IME_2)(char* instance, bool* result);
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_fl_system_IME_2_at_8;

template <>
void ThunkFunc0<Classes::fl_system::IME, 2, bool>::Func(const ThunkInfo& __formal, VM& vm, const Value& obj,
                                                       Value& result, unsigned int args, const Value* argValues)
{
    UnboxArgV0<bool> callArgs;

    callArgs.Vm = &vm;
    char* instance = (char*)obj.value.VS._1.VStr + Scaleform_GFx_AS3_ThunkFunc0_Method_fl_system_IME_2_at_8;
    callArgs.Result = &result;
    callArgs.r = false;
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_system_IME_2(instance, &callArgs.r);
    if (!callArgs.Vm->HandleException)
    {
        bool bValue = callArgs.r;
        VU returned;
        Value* pResult = callArgs.Result;
        pResult->Flags = pResult->Flags & 0xFFFFFFE0 | 1;
        returned.VS._1.VBool = bValue;
        pResult->value = returned;
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_system_IME_2

// @f4 0x1422a72c0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_system_Capabilities_MakeClassTraits {
extern uint8_t Scaleform_GFx_AS3_fl_system_CapabilitiesCI[];
extern void* Scaleform_GFx_AS3_ClassTraits_fl_system_Capabilities_vftable[];
extern void* Scaleform_GFx_AS3_Classes_fl_system_Capabilities_vftable[];

namespace Scaleform {

template <class T>
class Pickable {
public:
    Pickable(T* p) : pV(p) {}
    T* pV;
};

class MemoryHeap {
public:
    virtual void pad0();
    virtual void pad1();
    virtual void pad2();
    virtual void pad3();
    virtual void pad4();
    virtual void pad5();
    virtual void pad6();
    virtual void pad7();
    virtual void pad8();
    virtual void pad9();
    virtual void* Alloc(size_t size, const void* info = 0);
};

namespace GFx {
namespace AS3 {

class VM {
public:
    uint8_t pad00[0x30];
    MemoryHeap* MHeap;
};

namespace InstanceTraits {
class Traits {};
}

namespace ClassTraits {
class Traits {
public:
    void SetInstanceTraits(Pickable<InstanceTraits::Traits> itr);
};

namespace fl_system {
class Capabilities : public Traits {
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);
};
}
}

}
}
}

extern void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void* obj, Scaleform::GFx::AS3::VM& vm, const void* ci);
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void* obj, Scaleform::GFx::AS3::VM& vm, const void* ci);
extern void Scaleform_GFx_AS3_Class_ctor(void* obj, Scaleform::GFx::AS3::ClassTraits::Traits& t);

// src: PC_PDB_2019 0x1422a72c0
Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits>
Scaleform::GFx::AS3::ClassTraits::fl_system::Capabilities::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;

    Traits* ct = static_cast<Traits*>(mh->Alloc(0xd0, 0));
    if (ct) {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(ct, vm, Scaleform_GFx_AS3_fl_system_CapabilitiesCI);
        *reinterpret_cast<void**>(ct) = Scaleform_GFx_AS3_ClassTraits_fl_system_Capabilities_vftable;
    } else {
        ct = 0;
    }
    Pickable<Traits> ctr(ct);

    void* itMem = mh->Alloc(0xf0, 0);
    InstanceTraits::Traits* it = itMem ? static_cast<InstanceTraits::Traits*>(Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(itMem, vm, Scaleform_GFx_AS3_fl_system_CapabilitiesCI)) : 0;
    ctr.pV->SetInstanceTraits(Pickable<InstanceTraits::Traits>(it));

    void* clsMem = mh->Alloc(0x50, 0);
    if (clsMem) {
        Scaleform_GFx_AS3_Class_ctor(clsMem, *ctr.pV);
        *reinterpret_cast<void**>(clsMem) = Scaleform_GFx_AS3_Classes_fl_system_Capabilities_vftable;
    }

    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_system_Capabilities_MakeClassTraits

// @f4 0x1422a73b0
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_system_IME_3 {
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
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_fl_system_IME_3_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_system_IME_3)(uint64_t target, void* context, uint32_t flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_Classes_fl_system_IME(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(buffer);
    if (condition->unknown0a8 == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_fl_system_IME_3(target + Scaleform_GFx_AS3_ThunkFunc1_Method_fl_system_IME_3_at_8, context, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_system_IME_3

// @f4 0x1422a7480
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_system_IME_4 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_fl_system_IME_4_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_system_IME_4)(uint64_t, void*, Object*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_IME(int32_t first, void* second, Object* object, void* value)
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_system_IME_4(Scaleform_GFx_AS3_ThunkFunc0_Method_fl_system_IME_4_at_8 + object->unknown010, value, object, value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_system_IME_4

// @f4 0x1422a7610
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_system_ApplicationDomain_MakeClassTraits {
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
extern const ClassInfo Scaleform_GFx_AS3_fl_system_ApplicationDomainCI;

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
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_system_ApplicationDomain_vftable[];
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_system_ApplicationDomain_vftable[];
extern const void* const Scaleform_GFx_AS3_Classes_fl_system_ApplicationDomain_vftable[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_system
{
class ApplicationDomain : public Traits
{
public:
    ApplicationDomain(VM& vm, const ClassInfo& info)
    {
        Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this, vm, info);
        VirtualTable = Scaleform_GFx_AS3_InstanceTraits_fl_system_ApplicationDomain_vftable;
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

namespace fl_system
{
class ApplicationDomain;
}
}

namespace ClassTraits
{
namespace fl_system
{
class ApplicationDomain : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    ApplicationDomain(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = Scaleform_GFx_AS3_ClassTraits_fl_system_ApplicationDomain_vftable;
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
class ApplicationDomainClass : public Class
{
public:
    __declspec(nothrow) explicit ApplicationDomainClass(ClassTraits::Traits& traits) : Class(traits)
    {
        VirtualTable = Scaleform_GFx_AS3_Classes_fl_system_ApplicationDomain_vftable;
    }
};
}

namespace ClassTraits
{
namespace fl_system
{
// src: PC_PDB_2019 0x1422a7610
Pickable<Traits> ApplicationDomain::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(ApplicationDomain), 0)) ApplicationDomain(vm, Scaleform_GFx_AS3_fl_system_ApplicationDomainCI));
    Pickable<InstanceTraits::Traits> instanceTraits(
        new (heap->Alloc(sizeof(InstanceTraits::fl_system::ApplicationDomain), 0))
            InstanceTraits::fl_system::ApplicationDomain(vm, Scaleform_GFx_AS3_fl_system_ApplicationDomainCI));
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(ApplicationDomainClass), 0)) ApplicationDomainClass(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_system_ApplicationDomain_MakeClassTraits

// @f4 0x1422a77e0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_system_System_MakeClassTraits {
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
extern const ClassInfo Scaleform_GFx_AS3_fl_system_SystemCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_system_System_vftable[];
extern const void* const Scaleform_GFx_AS3_Classes_fl_system_System_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_system {
class System
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    System(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_system_System_vftable;
    }
    static Pickable<System> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_system {
class System;
}}

namespace Classes { namespace fl_system {
class System
{
public:
    const void* const* vtable;
    char pad08[0x48];
    bool value;

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    System(ClassTraits::fl_system::System& traits)
    {
        Scaleform_GFx_AS3_Class_ctor(this, &traits);
        value = false;
        vtable = Scaleform_GFx_AS3_Classes_fl_system_System_vftable;
    }
};
}}

}}}

// src: PC_PDB_2019 0x1422a77e0
Pickable<ClassTraits::fl_system::System> ClassTraits::fl_system::System::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<System> ctr(new (mh) System(vm, Scaleform_GFx_AS3_fl_system_SystemCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_system::System> itr(static_cast<InstanceTraits::fl_system::System*>(itrMemory ? Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(itrMemory, vm, Scaleform_GFx_AS3_fl_system_SystemCI) : 0));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    Pickable<Classes::fl_system::System> cl(new (mh) Classes::fl_system::System(*ctr.pV));
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_system_System_MakeClassTraits

// @f4 0x1422a7da0
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Classes_fl_system_System {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_Classes_fl_system_System_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_Classes_fl_system_System)(uint64_t, void*, Object*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_fl_system_System_0(int32_t first, void* second, Object* object, void* value)
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Classes_fl_system_System(Scaleform_GFx_AS3_ThunkFunc0_Method_Classes_fl_system_System_at_8 + object->unknown010, value, object, value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Classes_fl_system_System

// @f4 0x1422a7f10
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_system_System_2 {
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

namespace Classes { namespace fl_system {
class System : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Classes::fl_system::System::*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_system_System_2)(Value& result, unsigned long a0);

// src: PC_PDB_2019 0x1422a7f10
template <>
void ThunkFunc1<Classes::fl_system::System, 2, const Value, unsigned long>::Func(const ThunkInfo& ti, VM& vm,
    const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Classes::fl_system::System* obj = static_cast<Classes::fl_system::System*>(_this.GetObject());
    UnboxArgV1<unsigned long> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_system_System_2)(args.Result, args.a0);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_system_System_2

// @f4 0x1422a7ff0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_system_SecurityDomain_MakeClassTraits {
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
extern const ClassInfo Scaleform_GFx_AS3_fl_system_SecurityDomainCI;
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_system_SecurityDomain_vftable[];
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_system_SecurityDomain_vftable[];
extern const void* const Scaleform_GFx_AS3_Classes_fl_system_SecurityDomain_vftable[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_system {
class SecurityDomain
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    SecurityDomain(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_ClassTraits_fl_system_SecurityDomain_vftable;
    }
    static Pickable<SecurityDomain> MakeClassTraits(VM& vm);
};
}}
namespace InstanceTraits { namespace fl_system {
class SecurityDomain
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    SecurityDomain(VM& vm, const ClassInfo& ci)
    {
        Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this, vm, ci);
        vtable = Scaleform_GFx_AS3_InstanceTraits_fl_system_SecurityDomain_vftable;
    }
};
}}
}}}

// src: PC_PDB_2019 0x1422a7ff0
Pickable<ClassTraits::fl_system::SecurityDomain> ClassTraits::fl_system::SecurityDomain::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<SecurityDomain> ctr(new (mh) SecurityDomain(vm, Scaleform_GFx_AS3_fl_system_SecurityDomainCI));
    Pickable<InstanceTraits::fl_system::SecurityDomain> itr(new (mh) InstanceTraits::fl_system::SecurityDomain(vm, Scaleform_GFx_AS3_fl_system_SecurityDomainCI));
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
    {
        Scaleform_GFx_AS3_Class_ctor(cl, ctr.pV);
        *reinterpret_cast<const void**>(cl) = Scaleform_GFx_AS3_Classes_fl_system_SecurityDomain_vftable;
    }
    return ctr;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_system_SecurityDomain_MakeClassTraits

// @f4 0x1422a80e0
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_system_System_3 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_fl_system_System_3_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_system_System_3)(uint64_t, void*, Object*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_fl_system_System_3(int32_t first, void* second, Object* object, void* value)
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_system_System_3(Scaleform_GFx_AS3_ThunkFunc0_Method_fl_system_System_3_at_8 + object->unknown010, value, object, value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_system_System_3

// @f4 0x1422a8170
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_system_System_4 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_fl_system_System_4_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_system_System_4)(uint64_t, void*, Object*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_fl_system_System_4(int32_t first, void* second, Object* object, void* value)
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_system_System_4(Scaleform_GFx_AS3_ThunkFunc0_Method_fl_system_System_4_at_8 + object->unknown010, value, object, value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_system_System_4

// @f4 0x1422a8200
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_System_5 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_System_5_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_System_5)(uint64_t, void*, Object*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_fl_system_System_5(int32_t first, void* second, Object* object, void* value)
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_System_5(Scaleform_GFx_AS3_ThunkFunc0_Method_System_5_at_8 + object->unknown010, value, object, value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_System_5

// @f4 0x1422a8630
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_system_LoaderContext_MakeClassTraits {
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
extern const ClassInfo Scaleform_GFx_AS3_fl_system_LoaderContextCI;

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
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_system_LoaderContext_vftable[];
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_system_LoaderContext_vftable[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_system
{
class LoaderContext : public Traits
{
public:
    LoaderContext(VM& vm, const ClassInfo& info)
    {
        Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this, vm, info);
        VirtualTable = Scaleform_GFx_AS3_InstanceTraits_fl_system_LoaderContext_vftable;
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

namespace fl_system
{
class LoaderContext;
}
}

namespace ClassTraits
{
namespace fl_system
{
class LoaderContext : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    LoaderContext(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = Scaleform_GFx_AS3_ClassTraits_fl_system_LoaderContext_vftable;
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

namespace ClassTraits
{
namespace fl_system
{
// src: PC_PDB_2019 0x1422a8630
Pickable<Traits> LoaderContext::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(LoaderContext), 0)) LoaderContext(vm, Scaleform_GFx_AS3_fl_system_LoaderContextCI));
    Pickable<InstanceTraits::Traits> instanceTraits(
        new (heap->Alloc(sizeof(InstanceTraits::fl_system::LoaderContext), 0))
            InstanceTraits::fl_system::LoaderContext(vm, Scaleform_GFx_AS3_fl_system_LoaderContextCI));
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(Class), 0)) Class(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_system_LoaderContext_MakeClassTraits

// @f4 0x1422a8af0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_system_Security_MakeClassTraits {
struct MemoryHeap {
    void (**vtbl)(void);
    __forceinline void* Alloc(size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap*, size_t, const void*))vtbl[10])(this, sz, info);
    }
};

struct LocalVM {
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
extern uint8_t Scaleform_GFx_AS3_fl_system_SecurityCI;
extern uint8_t Scaleform_GFx_AS3_ClassTraits_fl_system_Security_vftable;
extern uint8_t Scaleform_GFx_AS3_Classes_fl_system_Security_vftable;
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(ClassTraitsObj* self, LocalVM& vm, const void* ci);
InstanceTraitsObj* Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void* mem, LocalVM& vm, const void* ci);
void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ClassTraitsObj* ct, InstanceTraitsObj* it);
void Scaleform_GFx_AS3_Class_ctor(ClassObj* self, ClassTraitsObj& ct);
}

// src: PC_PDB_2019 0x1422a8af0
PickableClassTraits MakeClassTraits(LocalVM& vm) {
    MemoryHeap* heap = vm.heap;
    ClassTraitsObj* ct = (ClassTraitsObj*)heap->Alloc(0xd0, 0);
    if (ct) {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(ct, vm, &Scaleform_GFx_AS3_fl_system_SecurityCI);
        ct->vtbl = &Scaleform_GFx_AS3_ClassTraits_fl_system_Security_vftable;
    } else {
        ct = 0;
    }
    PickableClassTraits result(ct);
    void* itMem = heap->Alloc(0xf0, 0);
    InstanceTraitsObj* it = 0;
    if (itMem) {
        it = Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(itMem, vm, &Scaleform_GFx_AS3_fl_system_SecurityCI);
    }
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(result.pV, it);
    ClassObj* cls = (ClassObj*)heap->Alloc(0x78, 0);
    if (cls) {
        Scaleform_GFx_AS3_Class_ctor(cls, *result.pV);
        cls->vtbl = &Scaleform_GFx_AS3_Classes_fl_system_Security_vftable;
        cls->f0 = "application";
        cls->f1 = "localTrusted";
        cls->f2 = "localWithFile";
        cls->f3 = "localWithNetwork";
        cls->f4 = "remote";
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_system_Security_MakeClassTraits

// @f4 0x1422a8d00
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_ApplicationDomain {
void Scaleform_GFx_AS3_Value_Pick_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_ApplicationDomain(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Object(apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_ApplicationDomain

// @f4 0x1422a8d20
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_LoaderContext {
void Scaleform_GFx_AS3_Value_Pick_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_LoaderContext(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Object(apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_LoaderContext

// @f4 0x1422a8d40
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_SecurityDomain {
void Scaleform_GFx_AS3_Value_Pick_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_SecurityDomain(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Object(apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_SecurityDomain

// @f4 0x1422a8d70
namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_SecurityDomain {
extern void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint64_t);

void Scaleform_GFx_AS3_ConvertUnsafe_SecurityDomain(uint64_t argument1,uint64_t *argument2)
{
  uint64_t value1;

  value1 = *argument2;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  Scaleform_GFx_AS3_Value_AssignUnsafe_Object((uint64_t)(argument1), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((uint64_t)(value1));
  return;
}
}   // namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_SecurityDomain

// @f4 0x1422a8eb0
namespace ns_Scaleform_GFx_AS3_Value_Pick_ApplicationDomain {
// src: PC_PDB_2019 0x1422a8eb0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_system::SecurityDomain>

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

namespace Instances { namespace fl_system {

class SecurityDomain : public Object
{
};

} } // namespace Instances::fl_system

} } // namespace GFx::AS3

template <>
void GFx::AS3::Value::Pick<GFx::AS3::Instances::fl_system::SecurityDomain>(
    Pickable<GFx::AS3::Instances::fl_system::SecurityDomain> v)
{
    Pick(v.GetPtr());
}

} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_ApplicationDomain

// @f4 0x1422a8ec0
namespace ns_Scaleform_GFx_AS3_Value_Pick_LoaderContext {
// src: PC_PDB_2019 0x1422a8ec0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_system::LoaderContext>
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
namespace fl_system
{

class LoaderContext : public Object
{
};

}   // namespace fl_system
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

template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_system::LoaderContext>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_system::LoaderContext>);
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_LoaderContext

// @f4 0x1422a8ed0
namespace ns_Scaleform_GFx_AS3_Value_Pick_SecurityDomain {
namespace Scaleform
{
namespace GFx { namespace AS3 {
class Object;
namespace Instances { namespace fl_system { class SecurityDomain; } }
}}
template <class T> struct Pickable { T* pV; };
namespace GFx { namespace AS3 {
class Value
{
public:
    template <class T> void Pick(Pickable<T> v);
    void Pick(Object* p);
};
}}
}

// src: PC_PDB_2019 0x1422a8ed0
template <>
void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_system::SecurityDomain>(
    Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_system::SecurityDomain> v)
{
    Pick((Scaleform::GFx::AS3::Object*)v.pV);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_SecurityDomain

// @f4 0x1422a8fe0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_system_ApplicationDomain_ctor {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(ConstructedObject* object);

extern const char Scaleform_GFx_AS3_ClassTraits_fl_system_ApplicationDomain_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* Scaleform_GFx_AS3_ClassTraits_fl_system_ApplicationDomain_ctor(ConstructedObject* object)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(object);
    object->vtable = &Scaleform_GFx_AS3_ClassTraits_fl_system_ApplicationDomain_vftable;
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_system_ApplicationDomain_ctor

// @f4 0x1422a9010
namespace ns_Scaleform_GFx_AS3_Classes_fl_system_ApplicationDomain_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_Classes_fl_system_ApplicationDomain_vftable[];
void Scaleform_GFx_AS3_Class_ctor(void*);

void* Scaleform_GFx_AS3_Classes_fl_system_ApplicationDomain_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_Class_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_Classes_fl_system_ApplicationDomain_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_system_ApplicationDomain_ctor

// @f4 0x1422a9040
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_system_ApplicationDomain_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_system_ApplicationDomain_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_system_ApplicationDomain_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_system_ApplicationDomain_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_system_ApplicationDomain_ctor

// @f4 0x1422a9070
namespace ns_Scaleform_GFx_AS3_Instances_fl_system_ApplicationDomain_ctor {
struct Object
{
    const void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

struct Inner
{
    char unk00[0x80];
    void* unk80;
};

struct Result
{
    char unk00[0x20];
    uint32_t flags;
};

extern const char Scaleform_GFx_AS3_Instances_fl_system_ApplicationDomain_vftable;

void Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(Object* self);
void* Scaleform_GFx_AS3_VM_GetFrameAppDomain(void* arg);

Object* Scaleform_GFx_AS3_Instances_fl_system_ApplicationDomain_ctor(Object* self)
{
    Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(self);

    const void* vtableValue = &Scaleform_GFx_AS3_Instances_fl_system_ApplicationDomain_vftable;
    self->vtable = vtableValue;

    void* childSource = ((Inner*)self->unk28)->unk80;
    Result* result = (Result*)Scaleform_GFx_AS3_VM_GetFrameAppDomain(childSource);
    void* storedResult = result;
    self->unk40 = storedResult;

    if (result)
    {
        uint32_t* flagPtr = &result->flags;
        uint32_t newFlags = *flagPtr + 1;
        newFlags = newFlags & 0x8fbfffff;
        *flagPtr = newFlags;
    }

    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_system_ApplicationDomain_ctor

// @f4 0x1422a90c0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_system_Capabilities_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_system_Capabilities_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_system_Capabilities_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_system_Capabilities_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_system_Capabilities_ctor

// @f4 0x1422a90f0
namespace ns_Scaleform_GFx_AS3_Classes_fl_system_Capabilities_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_Classes_fl_system_Capabilities_vftable[];
void Scaleform_GFx_AS3_Class_ctor(void*);

void* Scaleform_GFx_AS3_Classes_fl_system_Capabilities_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_Class_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_Classes_fl_system_Capabilities_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_system_Capabilities_ctor

// @f4 0x1422a9120
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_system_IME_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_system_IME_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_system_IME_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_system_IME_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_system_IME_ctor

// @f4 0x1422a9150
namespace ns_Scaleform_GFx_AS3_Classes_fl_system_IME_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_Classes_fl_system_IME_vftable[];
void Scaleform_GFx_AS3_Class_ctor(void*);

void* Scaleform_GFx_AS3_Classes_fl_system_IME_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_Class_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_Classes_fl_system_IME_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_system_IME_ctor

// @f4 0x1422a9180
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_system_IMEConversionMode_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_system_IMEConversionMode_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_system_IMEConversionMode_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_system_IMEConversionMode_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_system_IMEConversionMode_ctor

// @f4 0x1422a91b0
namespace ns_Scaleform_GFx_AS3_Classes_fl_system_IMEConversionMode_ctor {
extern uint8_t Scaleform_GFx_AS3_Classes_fl_system_IMEConversionMode_vftable[];
extern void Scaleform_GFx_AS3_Class_ctor(void);

uint64_t * Scaleform_GFx_AS3_Classes_fl_system_IMEConversionMode_ctor(uint64_t *argument1)
{
  Scaleform_GFx_AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Classes_fl_system_IMEConversionMode_vftable);
  argument1[10] = (uint64_t)"ALPHANUMERIC_FULL";
  argument1[0xb] = (uint64_t)"ALPHANUMERIC_HALF";
  argument1[0xc] = (uint64_t)"CHINESE";
  argument1[0xd] = (uint64_t)"JAPANESE_HIRAGANA";
  argument1[0xe] = (uint64_t)"JAPANESE_KATAKANA_FULL";
  argument1[0xf] = (uint64_t)"JAPANESE_KATAKANA_HALF";
  argument1[0x10] = (uint64_t)"KOREAN";
  argument1[0x11] = (uint64_t)"UNKNOWN";
  return argument1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_system_IMEConversionMode_ctor

// @f4 0x1422a9230
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_system_LoaderContext_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_system_LoaderContext_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_system_LoaderContext_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_system_LoaderContext_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_system_LoaderContext_ctor

// @f4 0x1422a9260
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_system_LoaderContext_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_system_LoaderContext_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_system_LoaderContext_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_system_LoaderContext_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_system_LoaderContext_ctor

// @f4 0x1422a9290
namespace ns_Scaleform_GFx_AS3_Instances_fl_system_LoaderContext_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    unsigned char m40; // +0x40
    uint8_t pad41[0x7];
    void* m48; // +0x48
    unsigned char m50; // +0x50
    uint8_t pad51[0x7];
    void* m58; // +0x58
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_system_LoaderContext_vftable[];
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(void*);

void* Scaleform_GFx_AS3_Instances_fl_system_LoaderContext_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_Instances_fl_system_LoaderContext_vftable;
    apArg1->m40 = 0;
    apArg1->m48 = 0;
    apArg1->m50 = 0;
    apArg1->m58 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_system_LoaderContext_ctor

// @f4 0x1422a92d0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_system_Security_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_system_Security_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_system_Security_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_system_Security_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_system_Security_ctor

// @f4 0x1422a9300
namespace ns_Scaleform_GFx_AS3_Classes_fl_system_Security_ctor {
extern uint8_t Scaleform_GFx_AS3_Classes_fl_system_Security_vftable[];
extern void Scaleform_GFx_AS3_Class_ctor(void);

uint64_t * Scaleform_GFx_AS3_Classes_fl_system_Security_ctor(uint64_t *argument1)
{
  Scaleform_GFx_AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Classes_fl_system_Security_vftable);
  argument1[10] = (uint64_t)"application";
  argument1[0xb] = (uint64_t)"localTrusted";
  argument1[0xc] = (uint64_t)"localWithFile";
  argument1[0xd] = (uint64_t)"localWithNetwork";
  argument1[0xe] = (uint64_t)"remote";
  return argument1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_system_Security_ctor

// @f4 0x1422a9360
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_system_SecurityDomain_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_system_SecurityDomain_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_system_SecurityDomain_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_system_SecurityDomain_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_system_SecurityDomain_ctor

// @f4 0x1422a9390
namespace ns_Scaleform_GFx_AS3_Classes_fl_system_SecurityDomain_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_Classes_fl_system_SecurityDomain_vftable[];
void Scaleform_GFx_AS3_Class_ctor(void*);

void* Scaleform_GFx_AS3_Classes_fl_system_SecurityDomain_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_Class_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_Classes_fl_system_SecurityDomain_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_system_SecurityDomain_ctor

// @f4 0x1422a93c0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_system_SecurityDomain_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_system_SecurityDomain_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_system_SecurityDomain_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_system_SecurityDomain_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_system_SecurityDomain_ctor

// @f4 0x1422a93f0
namespace ns_Scaleform_GFx_AS3_Instances_fl_system_SecurityDomain_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_system_SecurityDomain_vftable[];
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(void*);

void* Scaleform_GFx_AS3_Instances_fl_system_SecurityDomain_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_Instances_fl_system_SecurityDomain_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_system_SecurityDomain_ctor

// @f4 0x1422a9420
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_system_SecurityPanel_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_system_SecurityPanel_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_system_SecurityPanel_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_system_SecurityPanel_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_system_SecurityPanel_ctor

// @f4 0x1422a9450
namespace ns_Scaleform_GFx_AS3_Classes_fl_system_SecurityPanel_ctor {
extern uint8_t Scaleform_GFx_AS3_Classes_fl_system_SecurityPanel_vftable[];
extern void Scaleform_GFx_AS3_Class_ctor(void);

uint64_t * Scaleform_GFx_AS3_Classes_fl_system_SecurityPanel_ctor(uint64_t *argument1)
{
  Scaleform_GFx_AS3_Class_ctor();
  *argument1 = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Classes_fl_system_SecurityPanel_vftable);
  argument1[10] = (uint64_t)"camera";
  argument1[0xb] = (uint64_t)"default";
  argument1[0xc] = (uint64_t)"display";
  argument1[0xd] = (uint64_t)"localStorage";
  argument1[0xe] = (uint64_t)"microphone";
  argument1[0xf] = (uint64_t)"privacy";
  argument1[0x10] = (uint64_t)"settingsManager";
  return argument1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_system_SecurityPanel_ctor

// @f4 0x1422a94d0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_system_System_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_system_System_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_system_System_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_system_System_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_system_System_ctor

// @f4 0x1422a9500
namespace ns_Scaleform_GFx_AS3_Classes_fl_system_System_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    unsigned char m50; // +0x50
};

extern unsigned char Scaleform_GFx_AS3_Classes_fl_system_System_vftable[];
void Scaleform_GFx_AS3_Class_ctor(void*);

void* Scaleform_GFx_AS3_Classes_fl_system_System_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_Class_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_Classes_fl_system_System_vftable;
    apArg1->m50 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_system_System_ctor

// @f4 0x1422a9560
namespace ns_Scaleform_GFx_AS3_UnboxArgV0_dtor_SecurityDomain {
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

extern "C" void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void* dest, RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);

void target(UnboxArgV0* self) {
    if (self->vm00->flagA8 == 0) {
        void* dest = self->dest08;
        RCntPtr* p = self->ptr10;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        Scaleform_GFx_AS3_Value_AssignUnsafe_Object(dest, p);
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
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV0_dtor_SecurityDomain

// @f4 0x1422a9600
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_system_ApplicationDomain_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_system_ApplicationDomain_dtor

// @f4 0x1422a9680
namespace ns_Scaleform_GFx_AS3_Instances_fl_system_ApplicationDomain_dtor {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    Object2* m40; // +0x40
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

void Scaleform_GFx_AS3_Instance_dtor(void*);
void* Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);

void Scaleform_GFx_AS3_Instances_fl_system_ApplicationDomain_dtor(Object* apArg1)
{
    if (apArg1->m40 != 0)
    {
        if ((((unsigned __int64)apArg1->m40) & 1) != 0)
        {
            apArg1->m40 = (Object2*)((uint8_t*)apArg1->m40 - 1);
            Scaleform_GFx_AS3_Instance_dtor(apArg1);
            return;
        }
        if ((apArg1->m40->m20 & 0x3fffff) != 0)
        {
            void* value = apArg1->m40;
            apArg1->m40->m20 = apArg1->m40->m20 - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value);
        }
    }
    Scaleform_GFx_AS3_Instance_dtor(apArg1);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_system_ApplicationDomain_dtor

// @f4 0x1422a96d0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_system_Capabilities_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_system_Capabilities_dtor

// @f4 0x1422a9740
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_system_IME_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_system_IME_dtor

// @f4 0x1422a97b0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_system_IMEConversionMode_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_system_IMEConversionMode_dtor

// @f4 0x1422a9820
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_system_LoaderContext_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_system_LoaderContext_dtor

// @f4 0x1422a9890
namespace ns_Scaleform_GFx_AS3_Instances_fl_system_LoaderContext_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x48];
    Object3* m48; // +0x48
    uint8_t pad50[0x8];
    Object2* m58; // +0x58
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

void Scaleform_GFx_AS3_Instance_dtor(void*);
void* Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);

void Scaleform_GFx_AS3_Instances_fl_system_LoaderContext_dtor(Object* apArg1)
{
    if (apArg1->m58 != 0)
    {
        if ((((unsigned __int64)apArg1->m58) & 1) != 0)
        {
            apArg1->m58 = (Object2*)((uint8_t*)apArg1->m58 - 1);
        }
        else
        {
            if ((apArg1->m58->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->m58;
                apArg1->m58->m20 = apArg1->m58->m20 - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value2);
            }
        }
    }
    if (apArg1->m48 != 0)
    {
        if ((((unsigned __int64)apArg1->m48) & 1) != 0)
        {
            apArg1->m48 = (Object3*)((uint8_t*)apArg1->m48 - 1);
            Scaleform_GFx_AS3_Instance_dtor(apArg1);
            return;
        }
        if ((apArg1->m48->m20 & 0x3fffff) != 0)
        {
            void* value4 = apArg1->m48;
            apArg1->m48->m20 = apArg1->m48->m20 - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value4);
        }
    }
    Scaleform_GFx_AS3_Instance_dtor(apArg1);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_system_LoaderContext_dtor

// @f4 0x1422a9910
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_system_Security_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_system_Security_dtor

// @f4 0x1422a9980
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_system_SecurityDomain_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_system_SecurityDomain_dtor

// @f4 0x1422a9a10
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_system_SecurityPanel_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_system_SecurityPanel_dtor

// @f4 0x1422a9a80
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_system_System_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_system_System_dtor

// @f4 0x1422a9af0
namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_Instances_fl_system_ApplicationDomain {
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
}   // namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_Instances_fl_system_ApplicationDomain

// @f4 0x1422a9b70
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_system_ApplicationDomain_scalar_deleting_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_system_ApplicationDomain_scalar_deleting_dtor

// @f4 0x1422a9be0
namespace ns_Scaleform_GFx_AS3_Classes_fl_system_ApplicationDomain_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_Classes_fl_system_ApplicationDomain_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_system_ApplicationDomain_scalar_deleting_dtor

// @f4 0x1422a9c20
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_system_ApplicationDomain_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_InstanceTraits_fl_system_ApplicationDomain_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_system_ApplicationDomain_scalar_deleting_dtor

// @f4 0x1422a9c60
namespace ns_Scaleform_GFx_AS3_Instances_fl_system_ApplicationDomain_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x40];
    Object2* m40; // +0x40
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
void Scaleform_GFx_AS3_Instance_dtor(void*);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*, int);

void* Scaleform_GFx_AS3_Instances_fl_system_ApplicationDomain_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    if (apArg1->m40 != 0)
    {
        if ((((unsigned __int64)apArg1->m40) & 1) != 0)
        {
            apArg1->m40 = (Object2*)((uint8_t*)apArg1->m40 - 1);
        }
        else
        {
            if ((apArg1->m40->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->m40;
                apArg1->m40->m20 = apArg1->m40->m20 - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value2, apArg2);
            }
        }
    }
    Scaleform_GFx_AS3_Instance_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_system_ApplicationDomain_scalar_deleting_dtor

// @f4 0x1422a9cd0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_system_Capabilities_scalar_deleting_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_system_Capabilities_scalar_deleting_dtor

// @f4 0x1422a9d40
namespace ns_Scaleform_GFx_AS3_Classes_fl_system_Capabilities_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_Classes_fl_system_Capabilities_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_system_Capabilities_scalar_deleting_dtor

// @f4 0x1422a9d80
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_system_IME_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xc8];
    Object2* mc8; // +0xc8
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
    virtual void* vf12(void*);
};

extern Object3* Scaleform_Memory_pGlobalHeap;
void* Scaleform_GFx_AS3_Traits_dtor(void*);
void* Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*, int);

void* Scaleform_GFx_AS3_ClassTraits_fl_system_IME_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    if (apArg1->mc8 != 0)
    {
        if ((((unsigned __int64)apArg1->mc8) & 1) != 0)
        {
            apArg1->mc8 = (Object2*)((uint8_t*)apArg1->mc8 - 1);
        }
        else
        {
            if ((apArg1->mc8->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->mc8;
                apArg1->mc8->m20 = apArg1->mc8->m20 - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value2, apArg2);
            }
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_system_IME_scalar_deleting_dtor

// @f4 0x1422a9df0
namespace ns_Scaleform_GFx_AS3_Classes_fl_system_IME_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_Classes_fl_system_IME_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_system_IME_scalar_deleting_dtor

// @f4 0x1422a9e30
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_system_IMEConversionMode_scalar_deleting_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_system_IMEConversionMode_scalar_deleting_dtor

// @f4 0x1422a9ea0
namespace ns_Scaleform_GFx_AS3_Classes_fl_system_IMEConversionMode_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_Classes_fl_system_IMEConversionMode_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_system_IMEConversionMode_scalar_deleting_dtor

// @f4 0x1422a9ee0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_system_LoaderContext_scalar_deleting_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_system_LoaderContext_scalar_deleting_dtor

// @f4 0x1422a9f50
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_system_LoaderContext_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_InstanceTraits_fl_system_LoaderContext_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_system_LoaderContext_scalar_deleting_dtor

// @f4 0x1422a9f90
namespace ns_Scaleform_GFx_AS3_Instances_fl_system_LoaderContext_scalar_deleting_dtor {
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
void Scaleform_GFx_AS3_Instances_fl_system_LoaderContext_dtor(void*, int);

void* Scaleform_GFx_AS3_Instances_fl_system_LoaderContext_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Instances_fl_system_LoaderContext_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_system_LoaderContext_scalar_deleting_dtor

// @f4 0x1422a9fd0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_system_Security_scalar_deleting_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_system_Security_scalar_deleting_dtor

// @f4 0x1422aa040
namespace ns_Scaleform_GFx_AS3_Classes_fl_system_Security_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_Classes_fl_system_Security_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_system_Security_scalar_deleting_dtor

// @f4 0x1422aa080
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_system_SecurityDomain_scalar_deleting_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_system_SecurityDomain_scalar_deleting_dtor

// @f4 0x1422aa0f0
namespace ns_Scaleform_GFx_AS3_Classes_fl_system_SecurityDomain_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_Classes_fl_system_SecurityDomain_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_system_SecurityDomain_scalar_deleting_dtor

// @f4 0x1422aa130
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_system_SecurityDomain_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_InstanceTraits_fl_system_SecurityDomain_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_system_SecurityDomain_scalar_deleting_dtor

// @f4 0x1422aa170
namespace ns_Scaleform_GFx_AS3_Instances_fl_system_SecurityDomain_scalar_deleting_dtor {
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
void Scaleform_GFx_AS3_Instance_dtor(void*, int);

void* Scaleform_GFx_AS3_Instances_fl_system_SecurityDomain_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Instance_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_system_SecurityDomain_scalar_deleting_dtor

// @f4 0x1422aa1b0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_system_SecurityPanel_scalar_deleting_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_system_SecurityPanel_scalar_deleting_dtor

// @f4 0x1422aa220
namespace ns_Scaleform_GFx_AS3_Classes_fl_system_SecurityPanel_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_Classes_fl_system_SecurityPanel_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_system_SecurityPanel_scalar_deleting_dtor

// @f4 0x1422aa260
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_system_System_scalar_deleting_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_system_System_scalar_deleting_dtor

// @f4 0x1422aa2d0
namespace ns_Scaleform_GFx_AS3_Classes_fl_system_System_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_Classes_fl_system_System_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_system_System_scalar_deleting_dtor

// @f4 0x1422aa5e0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_system_LoaderContext_MakeInstance {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    unsigned char m40; // +0x40
    uint8_t pad41[0x7];
    void* m48; // +0x48
    unsigned char m50; // +0x50
    uint8_t pad51[0x7];
    void* m58; // +0x58
};

struct Object2
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_system_LoaderContext_vftable[];
Object* Scaleform_GFx_AS3_Traits_Alloc(void*, void*);
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(Object*, void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_system_LoaderContext_MakeInstance(Object2* apArg1, void* apArg2)
{
    Object* result = Scaleform_GFx_AS3_Traits_Alloc(apArg2, apArg2);
    if (result != 0)
    {
        Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(result, apArg2);
        result->m40 = 0;
        result->m0 = Scaleform_GFx_AS3_Instances_fl_system_LoaderContext_vftable;
        apArg1->m0 = result;
        result->m48 = 0;
        result->m50 = 0;
        result->m58 = 0;
        return apArg1;
    }
    apArg1->m0 = result;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_system_LoaderContext_MakeInstance

// @f4 0x1422aa660
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_system_SecurityDomain_MakeInstance {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_system_SecurityDomain_vftable[];
Object2* Scaleform_GFx_AS3_Traits_Alloc(void*, void*);
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(Object2*, void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_system_SecurityDomain_MakeInstance(Object* apArg1, void* apArg2)
{
    Object2* result = Scaleform_GFx_AS3_Traits_Alloc(apArg2, apArg2);
    if (result != 0)
    {
        Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(result, apArg2);
        apArg1->m0 = result;
        result->m0 = Scaleform_GFx_AS3_Instances_fl_system_SecurityDomain_vftable;
        return apArg1;
    }
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_system_SecurityDomain_MakeInstance

// @f4 0x1422aa6d0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_system_ApplicationDomain_MakeInstanceS {
// src: PC_PDB_2019 0x1422aa6d0 (declaration types; members are read and written at byte offsets)

struct LocalVM;
struct Domain { uint8_t pad00[0x20]; uint32_t RefCount; void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffffu; } };
struct Traits {
    uint8_t pad00[0x80];
    LocalVM* pVM;
    LocalVM& GetVM() const { return *pVM; }
};
extern const void* const Scaleform_GFx_AS3_Instances_fl_system_ApplicationDomain_vftable[];
Domain* Scaleform_GFx_AS3_VM_GetFrameAppDomain(LocalVM&) throw();
uint8_t* Scaleform_GFx_AS3_Traits_Alloc(uint8_t*);
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(void*, uint8_t*) throw();

struct Base {
    const void* vt;
    uint8_t pad08[0x20];
    Traits* pTraits;
    uint8_t pad30[0x10];
    Base(uint8_t* t) { Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(this, t); }
    Traits& GetTraits() const { return *pTraits; }
    LocalVM& GetVM() const { return GetTraits().GetVM(); }
};
struct Obj : Base {
    Domain* VMDomain;
    Obj(uint8_t* t) : Base(t) {
        vt = Scaleform_GFx_AS3_Instances_fl_system_ApplicationDomain_vftable;
        VMDomain = Scaleform_GFx_AS3_VM_GetFrameAppDomain(GetVM());
        if (VMDomain) VMDomain->AddRef();
    }
};

uint8_t* Scaleform_GFx_AS3_InstanceTraits_fl_system_ApplicationDomain_MakeInstanceS(uint8_t* self, uint8_t* a1, uint8_t* a2)
{
    Obj* r0 = new (Scaleform_GFx_AS3_Traits_Alloc(a2)) Obj(a2);
    *(Obj**)(a1) = r0;
    return a1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_system_ApplicationDomain_MakeInstanceS

// @f4 0x1422aa770
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_system_ApplicationDomain_MakeObject {
// src: PC_PDB_2019 0x1422aa770 (declaration types; members are read and written at byte offsets)

extern uint8_t Scaleform_GFx_AS3_Instances_fl_system_ApplicationDomain_vftable[];
uint8_t* Scaleform_GFx_AS3_Traits_Alloc(uint8_t*);
uint8_t* Scaleform_GFx_AS3_VM_GetFrameAppDomain(uint8_t*);
void Scaleform_GFx_AS3_Value_Pick_Object(uint8_t*, uint8_t*);
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(uint8_t*, uint8_t*);

void Scaleform_GFx_AS3_InstanceTraits_fl_system_ApplicationDomain_MakeObject(uint8_t* self, uint8_t* a1, uint8_t* a2)
{
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* v2;
    uint8_t* r0;
    uint64_t t1;
    uint64_t t2;
    uint8_t* r3;
    r0 = Scaleform_GFx_AS3_Traits_Alloc(a2);
    if (((uint64_t)r0 != (uint64_t)0)) {
        Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(r0, a2);
        *(uint64_t*)(r0) = (uint64_t)Scaleform_GFx_AS3_Instances_fl_system_ApplicationDomain_vftable;
        t1 = *(uint64_t*)(r0 + 0x28);
        t2 = *(uint64_t*)((uint8_t*)(uint8_t*)t1 + 0x80);
        r3 = Scaleform_GFx_AS3_VM_GetFrameAppDomain((uint8_t*)t2);
        *(uint64_t*)(r0 + 0x40) = (uint64_t)r3;
        if (((uint64_t)r3 != (uint64_t)0)) {
            *(uint32_t*)(r3 + 0x20) = ((*(uint32_t*)(r3 + 0x20) + 1) & 0x8fbfffffu);
            v0 = r3;
        } else {
            v0 = 0;
        }
        v1 = r0;
        v2 = v0;
    } else {
        v1 = 0;
        v2 = 0;
    }
    Scaleform_GFx_AS3_Value_Pick_Object(a1, v1);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_system_ApplicationDomain_MakeObject

// @f4 0x1422aa7f0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_system_LoaderContext_MakeObject {
struct Object;

struct Object
{
    void* __restrict m0; // +0x0
    int8_t pad8[0x38];
    unsigned char m40; // +0x40
    uint8_t pad41[0x7];
    void* m48; // +0x48
    unsigned char m50; // +0x50
    bool pad51[0x7];
    void* m58; // +0x58
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_system_LoaderContext_vftable[];
Object* Scaleform_GFx_AS3_Traits_Alloc(void*, void*, void*);
void Scaleform_GFx_AS3_Value_Pick_Object(void*, Object*);
void* Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(Object*, void*) throw();
void Scaleform_GFx_AS3_InstanceTraits_fl_system_LoaderContext_MakeObject(void* apArg1, void* apArg2, void* apArg3)
{
    Object* result = (Object*)(Scaleform_GFx_AS3_Traits_Alloc(apArg3, apArg2, apArg3));
    Object* value4;
    if (result != 0)
    {
        Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(result, apArg3);
        result->m40 = 0;
        result->m0 = Scaleform_GFx_AS3_Instances_fl_system_LoaderContext_vftable;
        (&result->m48)[0] = 0;
        (&result->m50)[0] = 0;
        result->m58 = 0;
        value4 = result;
    }
    else
    {
        value4 = 0;
    }
    Scaleform_GFx_AS3_Value_Pick_Object(apArg2, value4);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_system_LoaderContext_MakeObject

// @f4 0x1422aa860
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_system_SecurityDomain_MakeObject {
extern unsigned char Scaleform_GFx_AS3_Instances_fl_system_SecurityDomain_vftable[];

struct CreatedObject
{
    unsigned char* unknown000;
};

CreatedObject* Scaleform_GFx_AS3_Traits_Alloc(void* source);
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(CreatedObject* object, void* source);
void* Scaleform_GFx_AS3_Value_Pick_Object(void* output, CreatedObject* object);

void* Scaleform_GFx_AS3_InstanceTraits_fl_system_SecurityDomain_MakeObject(void* object, void* output, void* source)
{
    CreatedObject* created = Scaleform_GFx_AS3_Traits_Alloc(source);
    if (created != NULL)
    {
        Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(created, source);
        created->unknown000 = Scaleform_GFx_AS3_Instances_fl_system_SecurityDomain_vftable;
    }
    else
    {
        created = NULL;
    }
    return Scaleform_GFx_AS3_Value_Pick_Object(output, created);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_system_SecurityDomain_MakeObject

// @f4 0x1422aa900
namespace ns_Scaleform_GFx_AS3_SPtr_Set_fl_system {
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
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Set_fl_system

// @f4 0x1422aa970
namespace ns_Scaleform_GFx_AS3_Instances_fl_system_ApplicationDomain_SetAppDomain {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_VMAppDomain_SetPtr(void*);

void Scaleform_GFx_AS3_Instances_fl_system_ApplicationDomain_SetAppDomain(Object* apArg1)
{
    Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_VMAppDomain_SetPtr(&apArg1->m40);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_system_ApplicationDomain_SetAppDomain

// @f4 0x1422aa980
namespace ns_Scaleform_GFx_AS3_SPtr_SetPtr_fl_system {
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void);

uint64_t* Scaleform_GFx_AS3_SPtr_SetPtr_fl_system(uint64_t* arg1, uint64_t arg2)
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
}   // namespace ns_Scaleform_GFx_AS3_SPtr_SetPtr_fl_system

// @f4 0x1422aaa00
namespace ns_Scaleform_GFx_AS3_Classes_fl_system_Capabilities_avHardwareDisableGet {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Classes {
namespace fl_system {

class Capabilities
{
public:
    void avHardwareDisableGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method class_::Capabilities::avHardwareDisableGet() is not implemented"
void Capabilities::avHardwareDisableGet(bool&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method class_::Capabilities::avHardwareDisableGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_system_Capabilities_avHardwareDisableGet

// @f4 0x1422aaba0
namespace ns_Scaleform_GFx_AS3_Classes_fl_system_ApplicationDomain_currentDomainGet {
// src: PC_PDB_2019 0x1422aaba0 (declaration types; members are read and written at byte offsets)

extern uint8_t Scaleform_GFx_AS3_Instances_fl_system_ApplicationDomain_vftable[];
uint8_t* Scaleform_GFx_AS3_Traits_Alloc(uint8_t*);
uint8_t* Scaleform_GFx_AS3_VM_GetFrameAppDomain(uint8_t*);
uint8_t* Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_VMAppDomain_SetPtr(uint8_t*, uint8_t*);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint8_t*);
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(uint8_t*, uint8_t*);

void Scaleform_GFx_AS3_Classes_fl_system_ApplicationDomain_currentDomainGet(uint8_t* self, uint8_t* a1)
{
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* v2;
    uint64_t t0;
    uint64_t t1;
    uint8_t* r2;
    uint64_t t3;
    uint64_t t4;
    uint8_t* r5;
    uint64_t t6;
    uint64_t t7;
    uint64_t t8;
    uint64_t t9;
    uint64_t t10;
    t0 = *(uint64_t*)(self + 0x28);
    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0xc8);
    r2 = Scaleform_GFx_AS3_Traits_Alloc((uint8_t*)t1);
    if (((uint64_t)r2 != (uint64_t)0)) {
        Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(r2, (uint8_t*)t1);
        *(uint64_t*)(r2) = (uint64_t)Scaleform_GFx_AS3_Instances_fl_system_ApplicationDomain_vftable;
        t3 = *(uint64_t*)(r2 + 0x28);
        t4 = *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x80);
        r5 = Scaleform_GFx_AS3_VM_GetFrameAppDomain((uint8_t*)t4);
        *(uint64_t*)(r2 + 0x40) = (uint64_t)r5;
        if (((uint64_t)r5 != (uint64_t)0)) {
            *(uint32_t*)(r5 + 0x20) = ((*(uint32_t*)(r5 + 0x20) + 1) & 0x8fbfffffu);
            v0 = r5;
        } else {
            v0 = 0;
        }
        v1 = v0;
        v2 = r2;
    } else {
        v1 = 0;
        v2 = 0;
    }
    t6 = *(uint64_t*)(a1);
    if (((uint64_t)v2 != t6)) {
        if ((t6 != (uint64_t)0)) {
            if (((uint8_t)((uint8_t)t6 & (uint8_t)0x1) != (uint8_t)0x0)) {
                *(uint64_t*)(a1) = (t6 + 0xffffffffffffffffull);
            } else {
                if (((*(uint32_t*)((uint8_t*)(uint8_t*)t6 + 0x20) & 0x3fffff) != 0)) {
                    *(uint32_t*)((uint8_t*)(uint8_t*)t6 + 0x20) = (*(uint32_t*)((uint8_t*)(uint8_t*)t6 + 0x20) - 1);
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((uint8_t*)t6);
                }
            }
        }
        *(uint64_t*)(a1) = (uint64_t)v2;
    }
    t7 = *(uint64_t*)(self + 0x28);
    t8 = *(uint64_t*)(a1);
    t9 = *(uint64_t*)((uint8_t*)(uint8_t*)t7 + 0x80);
    t10 = *(uint64_t*)((uint8_t*)(uint8_t*)t9 + 0x1a0);
    Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_VMAppDomain_SetPtr((uint8_t*)(t8 + (uint64_t)0x40), (uint8_t*)t10);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_system_ApplicationDomain_currentDomainGet

// @f4 0x1422aac80
namespace ns_Scaleform_GFx_AS3_Classes_fl_system_SecurityDomain_currentDomainGet {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

template <class T> class SPtr;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_system { class SecurityDomain; }
}

namespace Classes {
namespace fl_system {

class SecurityDomain
{
public:
    void currentDomainGet(SPtr<Instances::fl_system::SecurityDomain>& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method class_::SecurityDomain::currentDomainGet() is not implemented"
void SecurityDomain::currentDomainGet(SPtr<Instances::fl_system::SecurityDomain>&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method class_::SecurityDomain::currentDomainGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_system_SecurityDomain_currentDomainGet

// @f4 0x1422aacb0
namespace ns_Scaleform_GFx_AS3_Classes_fl_system_IME_doConversion {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Classes {
namespace fl_system {

class IME
{
public:
    void doConversion(const Value& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method class_::IME::doConversion() is not implemented"
void IME::doConversion(const Value&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method class_::IME::doConversion() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_system_IME_doConversion

// @f4 0x1422aaf10
namespace ns_Scaleform_GFx_AS3_Classes_fl_system_System_exit {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x2d0];
    Object4* m2d0; // +0x2d0
};

struct Object4
{
    uint8_t pad0[0x10];
    Object5* m10; // +0x10
};

struct Object5
{
    uint8_t pad0[0x2f80];
    int m2f80; // +0x2f80
};


void* Scaleform_GFx_AS3_Classes_fl_system_System_exit(Object* apArg1)
{
    void* value = apArg1->m28->m80->m2d0;
    apArg1->m28->m80->m2d0->m10->m2f80 |= 0x200000;
    return value;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_system_System_exit

// @f4 0x1422aaf40
namespace ns_Scaleform_GFx_AS3_Classes_fl_system_System_gc {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x18];
    Object4* m18; // +0x18
};

struct Object4
{
    uint8_t pad0[0xe0];
    int me0; // +0xe0
};


void* Scaleform_GFx_AS3_Classes_fl_system_System_gc(Object* apArg1)
{
    void* value = apArg1->m28->m80->m18;
    apArg1->m28->m80->m18->me0 = 0x28;
    return value;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_system_System_gc

// @f4 0x1422ab090
namespace ns_Scaleform_GFx_AS3_Classes_fl_system_Capabilities_hasAccessibilityGet {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object;

struct Object
{
    unsigned char m0; // +0x0
};


void Scaleform_GFx_AS3_Classes_fl_system_Capabilities_hasAccessibilityGet(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_system_Capabilities_hasAccessibilityGet

// @f4 0x1422ab0a0
namespace ns_Scaleform_GFx_AS3_Classes_fl_system_Capabilities_hasAudioEncoderGet {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Classes {
namespace fl_system {

class Capabilities
{
public:
    void hasAudioEncoderGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method class_::Capabilities::hasAudioEncoderGet() is not implemented"
void Capabilities::hasAudioEncoderGet(bool&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method class_::Capabilities::hasAudioEncoderGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_system_Capabilities_hasAudioEncoderGet

// @f4 0x1422ab0d0
namespace ns_Scaleform_GFx_AS3_Classes_fl_system_Capabilities_hasAudioGet {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Classes {
namespace fl_system {

class Capabilities
{
public:
    void hasAudioGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method class_::Capabilities::hasAudioGet() is not implemented"
void Capabilities::hasAudioGet(bool&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method class_::Capabilities::hasAudioGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_system_Capabilities_hasAudioGet

// @f4 0x1422ab100
namespace ns_Scaleform_GFx_AS3_Instances_fl_system_ApplicationDomain_hasDefinition {
struct TextEntry {
    const char* text;
};

struct StringHolder {
    TextEntry* entry;
};

struct StringView {
    const char* text;
    uint64_t length;
};

struct Helper {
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
    void* arg;
};

struct Context {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    Helper* helper;
    uint64_t unk30;
    uint64_t unk38;
    void* lookup;
};

struct RefObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;
    uint32_t unk24;
};

struct Variant {
    int32_t bits;
    uint64_t value;
    uint64_t extra;
};

struct Result {
    uint64_t unk00;
    uintptr_t handle;
    Variant variant;
};

void* Scaleform_GFx_AS3_Multiname_ctor_StringDataPtr(Result* out, void* arg, const StringView* view);
void* Scaleform_GFx_AS3_VMAppDomain_GetClassTrait_Multiname(void* lookup, void* intermediate);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Variant* variant);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Variant* variant);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefObject* object);

void Scaleform_GFx_AS3_Instances_fl_system_ApplicationDomain_hasDefinition(Context* context, bool* result, StringHolder* stringHolder)
{
    const char* text = stringHolder->entry->text;
    StringView view;
    view.text = text;
    if (text)
        view.length = strlen(text);
    else
        view.length = 0;

    Result value;
    Helper* helper = context->helper;
    void* lookup = context->lookup;
    void* helperArgument = helper->arg;
    void* intermediate = Scaleform_GFx_AS3_Multiname_ctor_StringDataPtr(&value, helperArgument, &view);
    void* found = Scaleform_GFx_AS3_VMAppDomain_GetClassTrait_Multiname(lookup, intermediate);
    int bits = value.variant.bits;
    *result = found != 0;

    if ((bits & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)bits >> 9) & 1)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(&value.variant);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(&value.variant);
    }

    uintptr_t handle = value.handle;
    if (handle != 0 && !(handle & 1)) {
        RefObject* object = reinterpret_cast<RefObject*>(handle);
        uint32_t count = object->refCount;
        if ((count & 0x3fffff) != 0) {
            object->refCount = count - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(object);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_system_ApplicationDomain_hasDefinition

// @f4 0x1422ab1c0
namespace ns_Scaleform_GFx_AS3_Classes_fl_system_Capabilities_hasEmbeddedVideoGet {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Classes {
namespace fl_system {

class Capabilities
{
public:
    void hasEmbeddedVideoGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method class_::Capabilities::hasEmbeddedVideoGet() is not implemented"
void Capabilities::hasEmbeddedVideoGet(bool&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method class_::Capabilities::hasEmbeddedVideoGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_system_Capabilities_hasEmbeddedVideoGet

// @f4 0x1422ab1f0
namespace ns_Scaleform_GFx_AS3_Classes_fl_system_Capabilities_hasIMEGet {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern void Scaleform_RefCountImpl_Release(uint64_t);

void Scaleform_GFx_AS3_Classes_fl_system_Capabilities_hasIMEGet(int64_t argument1,uint64_t argument2)
{
  int64_t value1;

  value1 = *(int64_t *)
           (*(int64_t *)(*(int64_t *)(*(int64_t *)(argument1 + 0x28) + 0x80) + 0x2d0) + 0x10);
  value1 = ((Callback2R)(*(uint64_t *)(*(int64_t *)(value1 + 0x10) + 0x18)))((uint64_t)(value1 + 0x10), (uint64_t)(0x1b));
  if (value1 != 0) {
    Scaleform_RefCountImpl_Release((uint64_t)(value1));
  }
  *(bool *)argument2 = value1 != 0;
  return;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_system_Capabilities_hasIMEGet

// @f4 0x1422ab250
namespace ns_Scaleform_GFx_AS3_Classes_fl_system_Capabilities_hasMP3Get {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Classes {
namespace fl_system {

class Capabilities
{
public:
    void hasMP3Get(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method class_::Capabilities::hasMP3Get() is not implemented"
void Capabilities::hasMP3Get(bool&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method class_::Capabilities::hasMP3Get() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_system_Capabilities_hasMP3Get

// @f4 0x1422ab280
namespace ns_Scaleform_GFx_AS3_Classes_fl_system_Capabilities_hasPrintingGet {
void Scaleform_GFx_AS3_Classes_fl_system_Capabilities_hasPrintingGet(void*, unsigned char* result)
{
    *result = 0;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_system_Capabilities_hasPrintingGet

// @f4 0x1422ab290
namespace ns_Scaleform_GFx_AS3_Classes_fl_system_Capabilities_hasScreenBroadcastGet {
void Scaleform_GFx_AS3_Classes_fl_system_Capabilities_hasScreenBroadcastGet(void*, unsigned char* result)
{
    *result = 0;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_system_Capabilities_hasScreenBroadcastGet

// @f4 0x1422ab2a0
namespace ns_Scaleform_GFx_AS3_Classes_fl_system_Capabilities_hasScreenPlaybackGet {
void Scaleform_GFx_AS3_Classes_fl_system_Capabilities_hasScreenPlaybackGet(void*, unsigned char* result)
{
    *result = 0;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_system_Capabilities_hasScreenPlaybackGet

// @f4 0x1422ab2b0
namespace ns_Scaleform_GFx_AS3_Classes_fl_system_Capabilities_hasStreamingAudioGet {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Classes {
namespace fl_system {

class Capabilities
{
public:
    void hasStreamingAudioGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method class_::Capabilities::hasStreamingAudioGet() is not implemented"
void Capabilities::hasStreamingAudioGet(bool&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method class_::Capabilities::hasStreamingAudioGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_system_Capabilities_hasStreamingAudioGet

// @f4 0x1422ab2e0
namespace ns_Scaleform_GFx_AS3_Classes_fl_system_Capabilities_hasStreamingVideoGet {
struct Log
{
    virtual ~Log();
    virtual void Write(unsigned level, const char* message);
};
struct Services { unsigned char unknown[0x20]; Log* log; };
struct Runtime { unsigned char unknown[0x80]; Services* services; };
struct Binding { unsigned char unknown[0x28]; Runtime* runtime; };
extern const char str_The_method_class_Capabilities_hasStreami[];

void Scaleform_GFx_AS3_Classes_fl_system_Capabilities_hasStreamingVideoGet(const Binding* binding)
{
    binding->runtime->services->log->Write(2, str_The_method_class_Capabilities_hasStreami);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_system_Capabilities_hasStreamingVideoGet

// @f4 0x1422ab310
namespace ns_Scaleform_GFx_AS3_Classes_fl_system_Capabilities_hasTLSGet {
struct Log
{
    virtual ~Log();
    virtual void Write(unsigned level, const char* message);
};
struct Services { unsigned char unknown[0x20]; Log* log; };
struct Runtime { unsigned char unknown[0x80]; Services* services; };
struct Binding { unsigned char unknown[0x28]; Runtime* runtime; };
extern const char str_The_method_class_Capabilities_hasTLSGet[];

void Scaleform_GFx_AS3_Classes_fl_system_Capabilities_hasTLSGet(const Binding* binding)
{
    binding->runtime->services->log->Write(2, str_The_method_class_Capabilities_hasTLSGet);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_system_Capabilities_hasTLSGet

// @f4 0x1422ab340
namespace ns_Scaleform_GFx_AS3_Classes_fl_system_Capabilities_hasVideoEncoderGet {
struct Log
{
    virtual ~Log();
    virtual void Write(unsigned level, const char* message);
};
struct Services { unsigned char unknown[0x20]; Log* log; };
struct Runtime { unsigned char unknown[0x80]; Services* services; };
struct Binding { unsigned char unknown[0x28]; Runtime* runtime; };
extern const char str_The_method_class_Capabilities_hasVideoEn[];

void Scaleform_GFx_AS3_Classes_fl_system_Capabilities_hasVideoEncoderGet(const Binding* binding)
{
    binding->runtime->services->log->Write(2, str_The_method_class_Capabilities_hasVideoEn);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_system_Capabilities_hasVideoEncoderGet

// @f4 0x1422ab370
namespace ns_Scaleform_GFx_AS3_Classes_fl_system_System_imeGet {
struct Log
{
    virtual ~Log();
    virtual void Write(unsigned level, const char* message);
};
struct Services { unsigned char unknown[0x20]; Log* log; };
struct Runtime { unsigned char unknown[0x80]; Services* services; };
struct Binding { unsigned char unknown[0x28]; Runtime* runtime; };
extern const char str_The_method_class_System_imeGet_is_not_im[];

void Scaleform_GFx_AS3_Classes_fl_system_System_imeGet(const Binding* binding)
{
    binding->runtime->services->log->Write(2, str_The_method_class_System_imeGet_is_not_im);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_system_System_imeGet

// @f4 0x1422ab3a0
namespace ns_Scaleform_GFx_AS3_Classes_fl_system_Capabilities_isDebuggerGet {
void Scaleform_GFx_AS3_Classes_fl_system_Capabilities_isDebuggerGet(void*, unsigned char* result)
{
    *result = 0;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_system_Capabilities_isDebuggerGet

// @f4 0x1422ab3b0
namespace ns_Scaleform_GFx_AS3_Classes_fl_system_Capabilities_languageGet {
struct Log
{
    virtual ~Log();
    virtual void Write(unsigned level, const char* message);
};
struct Services { unsigned char unknown[0x20]; Log* log; };
struct Runtime { unsigned char unknown[0x80]; Services* services; };
struct Binding { unsigned char unknown[0x28]; Runtime* runtime; };
extern const char str_The_method_class_Capabilities_languageGe[];

void Scaleform_GFx_AS3_Classes_fl_system_Capabilities_languageGet(const Binding* binding)
{
    binding->runtime->services->log->Write(2, str_The_method_class_Capabilities_languageGe);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_system_Capabilities_languageGet

// @f4 0x1422ab3e0
namespace ns_Scaleform_GFx_AS3_Classes_fl_system_Capabilities_localFileReadDisableGet {
void Scaleform_GFx_AS3_Classes_fl_system_Capabilities_localFileReadDisableGet(void*, unsigned char* result)
{
    *result = 0;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_system_Capabilities_localFileReadDisableGet

// @f4 0x1422ab470
#pragma push_macro("F4_ASSTRING_DECL")
namespace ns_Scaleform_GFx_AS3_Classes_fl_system_Capabilities_osGet {
#ifndef F4_ASSTRING_DECL
#define F4_ASSTRING_DECL
namespace Scaleform { namespace GFx { class ASString { public: void operator=(const char*); }; }}
#endif
extern const char str_Windows[];

void Scaleform_GFx_AS3_Classes_fl_system_Capabilities_osGet(void*, Scaleform::GFx::ASString& result)
{
    result = str_Windows;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_system_Capabilities_osGet
#pragma pop_macro("F4_ASSTRING_DECL")

// @f4 0x1422ab480
namespace ns_Scaleform_GFx_AS3_Instances_fl_system_ApplicationDomain_parentDomainGet {
// rewrite: vol (insights L0646)

// src: PC_PDB_2019 0x1422ab480 (declaration types; members are read and written at byte offsets)

extern uint8_t Scaleform_GFx_AS3_Instances_fl_system_ApplicationDomain_vftable[];
uint64_t Scaleform_GFx_AS3_VMAppDomain_GetParent(uint64_t);
uint8_t* Scaleform_GFx_AS3_Traits_Alloc(uint8_t*);
uint8_t* Scaleform_GFx_AS3_VM_GetFrameAppDomain(uint8_t*);
uint8_t* Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(uint8_t*, uint8_t*);
uint8_t* Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_VMAppDomain_SetPtr(uint8_t*, uint8_t*);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint8_t*);

struct Vol_0_uint64_t
{
    uint64_t volatile f;
};

void Scaleform_GFx_AS3_Instances_fl_system_ApplicationDomain_parentDomainGet(uint8_t* self, uint8_t* a1)
{
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* v2;
    uint64_t t0;
    uint64_t r1;
    uint64_t t2;
    uint64_t t3;
    uint8_t* r4;
    uint64_t t5;
    uint64_t t6;
    uint8_t* r7;
    uint64_t t8;
    t0 = *(uint64_t*)(self + 0x40);
    r1 = Scaleform_GFx_AS3_VMAppDomain_GetParent(t0);
    if ((r1 == (uint64_t)0)) {
        t2 = *(uint64_t*)(a1);
        if ((t2 != (uint64_t)0)) {
            if (((uint8_t)((uint8_t)t2 & (uint8_t)0x1) != (uint8_t)0x0)) {
                ((Vol_0_uint64_t*)(a1))->f = (t2 + 0xffffffffffffffffull);
                *(uint64_t*)(a1) = (uint64_t)0;
                return;
            } else {
                if (((*(uint32_t*)((uint8_t*)(uint8_t*)t2 + 0x20) & 0x3fffff) != 0)) {
                    *(uint32_t*)((uint8_t*)(uint8_t*)t2 + 0x20) = (*(uint32_t*)((uint8_t*)(uint8_t*)t2 + 0x20) - 1);
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((uint8_t*)t2);
                }
                *(uint64_t*)(a1) = (uint64_t)0;
                return;
            }
        } else {
            return;
        }
    } else {
        t3 = *(uint64_t*)(self + 0x28);
        r4 = Scaleform_GFx_AS3_Traits_Alloc((uint8_t*)t3);
        if (((uint64_t)r4 != (uint64_t)0)) {
            Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(r4, (uint8_t*)t3);
            t5 = *(uint64_t*)(r4 + 0x28);
            *(uint64_t*)(r4) = (uint64_t)Scaleform_GFx_AS3_Instances_fl_system_ApplicationDomain_vftable;
            t6 = *(uint64_t*)((uint8_t*)(uint8_t*)t5 + 0x80);
            r7 = Scaleform_GFx_AS3_VM_GetFrameAppDomain((uint8_t*)t6);
            *(uint64_t*)(r4 + 0x40) = (uint64_t)r7;
            if (((uint64_t)r7 != (uint64_t)0)) {
                *(uint32_t*)(r7 + 0x20) = ((*(uint32_t*)(r7 + 0x20) + 1) & 0x8fbfffffu);
                v0 = r7;
            } else {
                v0 = 0;
            }
            v1 = r4;
            v2 = v0;
        } else {
            v1 = 0;
            v2 = 0;
        }
        t8 = *(uint64_t*)(a1);
        if (((uint64_t)v1 != t8)) {
            if ((t8 != (uint64_t)0)) {
                if (((uint8_t)((uint8_t)t8 & (uint8_t)0x1) != (uint8_t)0x0)) {
                    *(uint64_t*)(a1) = (t8 + 0xffffffffffffffffull);
                } else {
                    if (((*(uint32_t*)((uint8_t*)(uint8_t*)t8 + 0x20) & 0x3fffff) != 0)) {
                        *(uint32_t*)((uint8_t*)(uint8_t*)t8 + 0x20) = (*(uint32_t*)((uint8_t*)(uint8_t*)t8 + 0x20) - 1);
                        Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((uint8_t*)t8);
                    }
                }
            }
            *(uint64_t*)(a1) = (uint64_t)v1;
        }
        Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_VMAppDomain_SetPtr((uint8_t*)(*(uint64_t*)(a1) + (uint64_t)0x40), (uint8_t*)r1);
        return;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_system_ApplicationDomain_parentDomainGet

// @f4 0x1422ab5b0
namespace ns_Scaleform_GFx_AS3_Classes_fl_system_System_pause {
struct Log
{
    virtual ~Log();
    virtual void Write(unsigned level, const char* message);
};
struct Services { unsigned char unknown[0x20]; Log* log; };
struct Runtime { unsigned char unknown[0x80]; Services* services; };
struct Binding { unsigned char unknown[0x28]; Runtime* runtime; };
extern const char str_The_method_class_System_pause_is_not_imp[];

void Scaleform_GFx_AS3_Classes_fl_system_System_pause(const Binding* binding)
{
    binding->runtime->services->log->Write(2, str_The_method_class_System_pause_is_not_imp);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_system_System_pause

// @f4 0x1422ab5e0
namespace ns_Scaleform_GFx_AS3_Classes_fl_system_Capabilities_pixelAspectRatioGet {
struct Log
{
    virtual ~Log();
    virtual void Write(unsigned level, const char* message);
};
struct Services { unsigned char unknown[0x20]; Log* log; };
struct Runtime { unsigned char unknown[0x80]; Services* services; };
struct Binding { unsigned char unknown[0x28]; Runtime* runtime; };
extern const char str_The_method_class_Capabilities_pixelAspec[];

void Scaleform_GFx_AS3_Classes_fl_system_Capabilities_pixelAspectRatioGet(const Binding* binding)
{
    binding->runtime->services->log->Write(2, str_The_method_class_Capabilities_pixelAspec);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_system_Capabilities_pixelAspectRatioGet

// @f4 0x1422ab610
namespace ns_Scaleform_GFx_AS3_Classes_fl_system_Capabilities_playerTypeGet {
struct RefObject;

struct RefCounted {
    uint8_t unk00[0x18];
    int refCount;
};

struct Inner {
    uint8_t unk00[0x10];
    uint8_t* unk10;
};

struct Middle {
    uint8_t unk00[0x80];
    Inner* unk80;
};

struct Outer {
    uint8_t unk00[0x28];
    Middle* unk28;
};

RefCounted* Scaleform_GFx_ASStringManager_CreateConstStringNode(void* manager, const char* name, int a3, int a4);
void Scaleform_GFx_ASStringNode_ReleaseNode(RefObject*);

void Scaleform_GFx_AS3_Classes_fl_system_Capabilities_playerTypeGet(Outer* outer, RefCounted** slot)
{
    Middle* middle = outer->unk28;
    Inner* inner = middle->unk80;
    void* manager = *(void**)(inner->unk10 + 0x208);

    RefCounted* result = Scaleform_GFx_ASStringManager_CreateConstStringNode(manager, "StandAlone", 10, 0);
    result->refCount += 2;

    RefCounted* previous = *slot;
    if (--previous->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode((RefObject*)previous);

    *slot = result;

    if (--result->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode((RefObject*)result);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_system_Capabilities_playerTypeGet

// @f4 0x1422ab680
namespace ns_Scaleform_GFx_AS3_Classes_fl_system_System_resume {
struct Log
{
    virtual ~Log();
    virtual void Write(unsigned level, const char* message);
};
struct Services { unsigned char unknown[0x20]; Log* log; };
struct Runtime { unsigned char unknown[0x80]; Services* services; };
struct Binding { unsigned char unknown[0x28]; Runtime* runtime; };
extern const char str_The_method_class_System_resume_is_not_im[];

void Scaleform_GFx_AS3_Classes_fl_system_System_resume(const Binding* binding)
{
    binding->runtime->services->log->Write(2, str_The_method_class_System_resume_is_not_im);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_system_System_resume

// @f4 0x1422ab6b0
namespace ns_Scaleform_GFx_AS3_Classes_fl_system_Capabilities_screenColorGet {
struct Log
{
    virtual ~Log();
    virtual void Write(unsigned level, const char* message);
};
struct Services { unsigned char unknown[0x20]; Log* log; };
struct Runtime { unsigned char unknown[0x80]; Services* services; };
struct Binding { unsigned char unknown[0x28]; Runtime* runtime; };
extern const char str_The_method_class_Capabilities_screenColo[];

void Scaleform_GFx_AS3_Classes_fl_system_Capabilities_screenColorGet(const Binding* binding)
{
    binding->runtime->services->log->Write(2, str_The_method_class_Capabilities_screenColo);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_system_Capabilities_screenColorGet

// @f4 0x1422ab6e0
namespace ns_Scaleform_GFx_AS3_Classes_fl_system_Capabilities_screenDPIGet {
struct Log
{
    virtual ~Log();
    virtual void Write(unsigned level, const char* message);
};
struct Services { unsigned char unknown[0x20]; Log* log; };
struct Runtime { unsigned char unknown[0x80]; Services* services; };
struct Binding { unsigned char unknown[0x28]; Runtime* runtime; };
extern const char str_The_method_class_Capabilities_screenDPIG[];

void Scaleform_GFx_AS3_Classes_fl_system_Capabilities_screenDPIGet(const Binding* binding)
{
    binding->runtime->services->log->Write(2, str_The_method_class_Capabilities_screenDPIG);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_system_Capabilities_screenDPIGet

// @f4 0x1422ab710
namespace ns_Scaleform_GFx_AS3_Classes_fl_system_Capabilities_screenResolutionXGet {
struct Log
{
    virtual ~Log();
    virtual void Write(unsigned level, const char* message);
};
struct Services { unsigned char unknown[0x20]; Log* log; };
struct Runtime { unsigned char unknown[0x80]; Services* services; };
struct Binding { unsigned char unknown[0x28]; Runtime* runtime; };
extern const char str_The_method_class_Capabilities_screenReso[];

void Scaleform_GFx_AS3_Classes_fl_system_Capabilities_screenResolutionXGet(const Binding* binding)
{
    binding->runtime->services->log->Write(2, str_The_method_class_Capabilities_screenReso);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_system_Capabilities_screenResolutionXGet

// @f4 0x1422ab740
namespace ns_Scaleform_GFx_AS3_Classes_fl_system_Capabilities_screenResolutionYGet {
struct Log
{
    virtual ~Log();
    virtual void Write(unsigned level, const char* message);
};
struct Services { unsigned char unknown[0x20]; Log* log; };
struct Runtime { unsigned char unknown[0x80]; Services* services; };
struct Binding { unsigned char unknown[0x28]; Runtime* runtime; };
extern const char str_The_method_class_Capabilities_screenReso_2[];

void Scaleform_GFx_AS3_Classes_fl_system_Capabilities_screenResolutionYGet(const Binding* binding)
{
    binding->runtime->services->log->Write(2, str_The_method_class_Capabilities_screenReso_2);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_system_Capabilities_screenResolutionYGet

// @f4 0x1422ab770
namespace ns_Scaleform_GFx_AS3_Classes_fl_system_Capabilities_serverStringGet {
struct Log
{
    virtual ~Log();
    virtual void Write(unsigned level, const char* message);
};
struct Services { unsigned char unknown[0x20]; Log* log; };
struct Runtime { unsigned char unknown[0x80]; Services* services; };
struct Binding { unsigned char unknown[0x28]; Runtime* runtime; };
extern const char str_The_method_class_Capabilities_serverStri[];

void Scaleform_GFx_AS3_Classes_fl_system_Capabilities_serverStringGet(const Binding* binding)
{
    binding->runtime->services->log->Write(2, str_The_method_class_Capabilities_serverStri);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_system_Capabilities_serverStringGet

// @f4 0x1422ab7a0
namespace ns_Scaleform_GFx_AS3_Classes_fl_system_System_setClipboard {
struct Log
{
    virtual ~Log();
    virtual void Write(unsigned level, const char* message);
};
struct Services { unsigned char unknown[0x20]; Log* log; };
struct Runtime { unsigned char unknown[0x80]; Services* services; };
struct Binding { unsigned char unknown[0x28]; Runtime* runtime; };
extern const char str_The_method_class_System_setClipboard_is[];

void Scaleform_GFx_AS3_Classes_fl_system_System_setClipboard(const Binding* binding)
{
    binding->runtime->services->log->Write(2, str_The_method_class_System_setClipboard_is);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_system_System_setClipboard

// @f4 0x1422ab7d0
namespace ns_Scaleform_GFx_AS3_Classes_fl_system_IME_setCompositionString {
struct Log
{
    virtual ~Log();
    virtual void Write(unsigned level, const char* message);
};
struct Services { unsigned char unknown[0x20]; Log* log; };
struct Runtime { unsigned char unknown[0x80]; Services* services; };
struct Binding { unsigned char unknown[0x28]; Runtime* runtime; };
extern const char str_The_method_class_IME_setCompositionStrin[];

void Scaleform_GFx_AS3_Classes_fl_system_IME_setCompositionString(const Binding* binding)
{
    binding->runtime->services->log->Write(2, str_The_method_class_IME_setCompositionStrin);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_system_IME_setCompositionString

// @f4 0x1422ab800
namespace ns_Scaleform_GFx_AS3_Classes_fl_system_System_totalMemoryGet {
struct Object;
struct Object2;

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
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual int vf21(void*);
};

struct Object2
{
    int m0; // +0x0
};

extern Object* Scaleform_Memory_pGlobalHeap;

void Scaleform_GFx_AS3_Classes_fl_system_System_totalMemoryGet(void* apArg1, Object2* apArg2)
{
    apArg2->m0 = Scaleform_Memory_pGlobalHeap->vf21(apArg2);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_system_System_totalMemoryGet

// @f4 0x1422ab9b0
#pragma push_macro("F4_ASSTRING_DECL")
namespace ns_Scaleform_GFx_AS3_Classes_fl_system_Capabilities_versionGet {
#ifndef F4_ASSTRING_DECL
#define F4_ASSTRING_DECL
namespace Scaleform { namespace GFx { class ASString { public: void operator=(const char*); }; }}
#endif
extern const char str_WIN_10_1_0_0[];

void Scaleform_GFx_AS3_Classes_fl_system_Capabilities_versionGet(void*, Scaleform::GFx::ASString& result)
{
    result = str_WIN_10_1_0_0;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_system_Capabilities_versionGet
#pragma pop_macro("F4_ASSTRING_DECL")

// @f4 0x142b22020
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_AS3_Obj_System_All {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Scaleform_Render_Matrix3x4_float_Identity;

// Sets the global matrix to identity.
void init_Scaleform_Render_Matrix3x4_float_Identity_AS3_Obj_System_All()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.entry[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[2][2] = 1.0f;
}
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_AS3_Obj_System_All

// @f4 0x142b22060
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Classes_fl_system_ApplicationDomain {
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
    void Scaleform_GFx_AS3_Classes_fl_system_ApplicationDomain_currentDomainGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_Classes_fl_system_ApplicationDomain)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Classes_fl_system_ApplicationDomain()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Classes_fl_system_ApplicationDomain = &PmfOwner::Scaleform_GFx_AS3_Classes_fl_system_ApplicationDomain_currentDomainGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Classes_fl_system_ApplicationDomain

// @f4 0x142b22090
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_system_ApplicationDomain_0 {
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
    void Scaleform_GFx_AS3_Instances_fl_system_ApplicationDomain_parentDomainGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_system_ApplicationDomain_0)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_system_ApplicationDomain_0()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_system_ApplicationDomain_0 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_system_ApplicationDomain_parentDomainGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_system_ApplicationDomain_0

// @f4 0x142b220c0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_1 {
struct CallbackBaseFirst { int firstBase; };
struct CallbackBaseSecond { int secondBase; };
class CallbackOwner : public CallbackBaseFirst, public CallbackBaseSecond {
public:
    void Scaleform_GFx_AS3_Classes_fl_system_Capabilities_hasAccessibilityGet();
};
extern void (CallbackOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_1)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_1()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_1 = &CallbackOwner::Scaleform_GFx_AS3_Classes_fl_system_Capabilities_hasAccessibilityGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_1

// @f4 0x142b220f0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_system_Capabilities_2 {
struct CallbackBaseFirst { int firstBase; };
struct CallbackBaseSecond { int secondBase; };
class CallbackOwner : public CallbackBaseFirst, public CallbackBaseSecond {
public:
    void Scaleform_GFx_AS3_Classes_fl_system_Capabilities_hasAudioGet();
};
extern void (CallbackOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_system_Capabilities_2)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_system_Capabilities_2()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_system_Capabilities_2 = &CallbackOwner::Scaleform_GFx_AS3_Classes_fl_system_Capabilities_hasAudioGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_system_Capabilities_2

// @f4 0x142b22120
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_system_Capabilities_3 {
struct CallbackBaseFirst { int firstBase; };
struct CallbackBaseSecond { int secondBase; };
class CallbackOwner : public CallbackBaseFirst, public CallbackBaseSecond {
public:
    void Scaleform_GFx_AS3_Classes_fl_system_Capabilities_hasAudioEncoderGet();
};
extern void (CallbackOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_system_Capabilities_3)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_system_Capabilities_3()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_system_Capabilities_3 = &CallbackOwner::Scaleform_GFx_AS3_Classes_fl_system_Capabilities_hasAudioEncoderGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_system_Capabilities_3

// @f4 0x142b22150
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_system_Capabilities_4 {
void Scaleform_GFx_AS3_Classes_fl_system_Capabilities_hasEmbeddedVideoGet();

struct __declspec(align(8)) CallbackState
{
    uint32_t index;
};

struct CallbackBinding
{
    void (*invoke)();
    CallbackState state;
};

extern CallbackBinding Scaleform_GFx_AS3_ThunkFunc0_Method_fl_system_Capabilities_4;

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_system_Capabilities_4()
{
    CallbackBinding binding;
    binding.state.index = 0;
    binding.invoke = Scaleform_GFx_AS3_Classes_fl_system_Capabilities_hasEmbeddedVideoGet;
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_system_Capabilities_4 = binding;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_system_Capabilities_4

// @f4 0x142b22180
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_5 {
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
    void Scaleform_GFx_AS3_Classes_fl_system_Capabilities_hasIMEGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_5)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_5()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_5 = &PmfOwner::Scaleform_GFx_AS3_Classes_fl_system_Capabilities_hasIMEGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_5

// @f4 0x142b221b0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_6 {
struct CallbackBaseFirst { int firstBase; };
struct CallbackBaseSecond { int secondBase; };
class CallbackOwner : public CallbackBaseFirst, public CallbackBaseSecond {
public:
    void Scaleform_GFx_AS3_Classes_fl_system_Capabilities_hasMP3Get();
};
extern void (CallbackOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_6)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_6()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_6 = &CallbackOwner::Scaleform_GFx_AS3_Classes_fl_system_Capabilities_hasMP3Get;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_6

// @f4 0x142b221e0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_7 {
struct StaticDispatchReceiver_State {};
struct StaticDispatchReceiver_Target {};
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Classes_fl_system_Capabilities_hasPrintingGet(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_7)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_7() {
    Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_7 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Classes_fl_system_Capabilities_hasPrintingGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_7

// @f4 0x142b22210
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_8 {
struct CallbackBaseFirst { int firstBase; };
struct CallbackBaseSecond { int secondBase; };
class CallbackOwner : public CallbackBaseFirst, public CallbackBaseSecond {
public:
    void Scaleform_GFx_AS3_Classes_fl_system_Capabilities_hasScreenBroadcastGet();
};
extern void (CallbackOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_8)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_8()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_8 = &CallbackOwner::Scaleform_GFx_AS3_Classes_fl_system_Capabilities_hasScreenBroadcastGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_8

// @f4 0x142b22240
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_9 {
struct CallbackBaseFirst { int firstBase; };
struct CallbackBaseSecond { int secondBase; };
class CallbackOwner : public CallbackBaseFirst, public CallbackBaseSecond {
public:
    void Scaleform_GFx_AS3_Classes_fl_system_Capabilities_hasScreenPlaybackGet();
};
extern void (CallbackOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_9)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_9()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_9 = &CallbackOwner::Scaleform_GFx_AS3_Classes_fl_system_Capabilities_hasScreenPlaybackGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_9

// @f4 0x142b22270
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_10 {
struct CallbackBaseFirst { int firstBase; };
struct CallbackBaseSecond { int secondBase; };
class CallbackOwner : public CallbackBaseFirst, public CallbackBaseSecond {
public:
    void Scaleform_GFx_AS3_Classes_fl_system_Capabilities_hasStreamingAudioGet();
};
extern void (CallbackOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_10)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_10()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_10 = &CallbackOwner::Scaleform_GFx_AS3_Classes_fl_system_Capabilities_hasStreamingAudioGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_10

// @f4 0x142b222a0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Classes_fl_system_Capabilities {
struct CallbackBaseFirst { int firstBase; };
struct CallbackBaseSecond { int secondBase; };
class CallbackOwner : public CallbackBaseFirst, public CallbackBaseSecond {
public:
    void Scaleform_GFx_AS3_Classes_fl_system_Capabilities_avHardwareDisableGet();
};
extern void (CallbackOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_Classes_fl_system_Capabilities)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Classes_fl_system_Capabilities()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Classes_fl_system_Capabilities = &CallbackOwner::Scaleform_GFx_AS3_Classes_fl_system_Capabilities_avHardwareDisableGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Classes_fl_system_Capabilities

// @f4 0x142b222d0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_16 {
struct CallbackBaseFirst { int firstBase; };
struct CallbackBaseSecond { int secondBase; };
class CallbackOwner : public CallbackBaseFirst, public CallbackBaseSecond {
public:
    void Scaleform_GFx_AS3_Classes_fl_system_Capabilities_localFileReadDisableGet();
};
extern void (CallbackOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_16)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_16()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_16 = &CallbackOwner::Scaleform_GFx_AS3_Classes_fl_system_Capabilities_localFileReadDisableGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_16

// @f4 0x142b22300
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_17 {
struct HavokCreateFlags
{
    HavokCreateFlags() : value(0) {}
    int value;
    int reserved;
};

struct HavokCreateEntry
{
    void* (*create)();
    HavokCreateFlags flags;
};

void* Scaleform_GFx_AS3_Classes_fl_system_Capabilities_manufacturerGet();

extern HavokCreateEntry Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_17;

// src: reasoned name (static initializer storing a create function and cleared flags)
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_17()
{
    HavokCreateEntry entry = {Scaleform_GFx_AS3_Classes_fl_system_Capabilities_manufacturerGet, HavokCreateFlags()};
    Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_17 = entry;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_17

// @f4 0x142b22330
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_18 {
struct CallbackBaseFirst { int firstBase; };
struct CallbackBaseSecond { int secondBase; };
class CallbackOwner : public CallbackBaseFirst, public CallbackBaseSecond {
public:
    void Scaleform_GFx_AS3_Classes_fl_system_Capabilities_osGet();
};
extern void (CallbackOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_18)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_18()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_18 = &CallbackOwner::Scaleform_GFx_AS3_Classes_fl_system_Capabilities_osGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_18

// @f4 0x142b22360
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_19 {
struct CallbackBaseFirst { int firstBase; };
struct CallbackBaseSecond { int secondBase; };
class CallbackOwner : public CallbackBaseFirst, public CallbackBaseSecond {
public:
    void Scaleform_GFx_AS3_Classes_fl_system_Capabilities_pixelAspectRatioGet();
};
extern void (CallbackOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_19)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_19()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_19 = &CallbackOwner::Scaleform_GFx_AS3_Classes_fl_system_Capabilities_pixelAspectRatioGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_19

// @f4 0x142b22390
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_20 {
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
    void Scaleform_GFx_AS3_Classes_fl_system_Capabilities_playerTypeGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_20)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_20()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_20 = &PmfOwner::Scaleform_GFx_AS3_Classes_fl_system_Capabilities_playerTypeGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_20

// @f4 0x142b223c0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_21 {
struct CallbackBaseFirst { int firstBase; };
struct CallbackBaseSecond { int secondBase; };
class CallbackOwner : public CallbackBaseFirst, public CallbackBaseSecond {
public:
    void Scaleform_GFx_AS3_Classes_fl_system_Capabilities_screenColorGet();
};
extern void (CallbackOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_21)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_21()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_21 = &CallbackOwner::Scaleform_GFx_AS3_Classes_fl_system_Capabilities_screenColorGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_21

// @f4 0x142b223f0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_22 {
struct CallbackBaseFirst { int firstBase; };
struct CallbackBaseSecond { int secondBase; };
class CallbackOwner : public CallbackBaseFirst, public CallbackBaseSecond {
public:
    void Scaleform_GFx_AS3_Classes_fl_system_Capabilities_screenDPIGet();
};
extern void (CallbackOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_22)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_22()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_22 = &CallbackOwner::Scaleform_GFx_AS3_Classes_fl_system_Capabilities_screenDPIGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_22

// @f4 0x142b22420
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_23 {
struct CallbackBaseFirst { int firstBase; };
struct CallbackBaseSecond { int secondBase; };
class CallbackOwner : public CallbackBaseFirst, public CallbackBaseSecond {
public:
    void Scaleform_GFx_AS3_Classes_fl_system_Capabilities_screenResolutionXGet();
};
extern void (CallbackOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_23)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_23()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_23 = &CallbackOwner::Scaleform_GFx_AS3_Classes_fl_system_Capabilities_screenResolutionXGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_23

// @f4 0x142b22450
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_24 {
struct CallbackBaseFirst { int firstBase; };
struct CallbackBaseSecond { int secondBase; };
class CallbackOwner : public CallbackBaseFirst, public CallbackBaseSecond {
public:
    void Scaleform_GFx_AS3_Classes_fl_system_Capabilities_screenResolutionYGet();
};
extern void (CallbackOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_24)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_24()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_24 = &CallbackOwner::Scaleform_GFx_AS3_Classes_fl_system_Capabilities_screenResolutionYGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_24

// @f4 0x142b22480
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_25 {
struct CallbackBaseFirst { int firstBase; };
struct CallbackBaseSecond { int secondBase; };
class CallbackOwner : public CallbackBaseFirst, public CallbackBaseSecond {
public:
    void Scaleform_GFx_AS3_Classes_fl_system_Capabilities_serverStringGet();
};
extern void (CallbackOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_25)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_25()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_25 = &CallbackOwner::Scaleform_GFx_AS3_Classes_fl_system_Capabilities_serverStringGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_25

// @f4 0x142b224b0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_26 {
struct CallbackBaseFirst { int firstBase; };
struct CallbackBaseSecond { int secondBase; };
class CallbackOwner : public CallbackBaseFirst, public CallbackBaseSecond {
public:
    void Scaleform_GFx_AS3_Classes_fl_system_Capabilities_versionGet();
};
extern void (CallbackOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_26)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_26()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_26 = &CallbackOwner::Scaleform_GFx_AS3_Classes_fl_system_Capabilities_versionGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_26

// @f4 0x142b224e0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_11 {
struct CallbackBaseFirst { int firstBase; };
struct CallbackBaseSecond { int secondBase; };
class CallbackOwner : public CallbackBaseFirst, public CallbackBaseSecond {
public:
    void Scaleform_GFx_AS3_Classes_fl_system_Capabilities_hasStreamingVideoGet();
};
extern void (CallbackOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_11)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_11()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_11 = &CallbackOwner::Scaleform_GFx_AS3_Classes_fl_system_Capabilities_hasStreamingVideoGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_11

// @f4 0x142b22510
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_12 {
struct CallbackBaseFirst { int firstBase; };
struct CallbackBaseSecond { int secondBase; };
class CallbackOwner : public CallbackBaseFirst, public CallbackBaseSecond {
public:
    void Scaleform_GFx_AS3_Classes_fl_system_Capabilities_hasTLSGet();
};
extern void (CallbackOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_12)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_12()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_12 = &CallbackOwner::Scaleform_GFx_AS3_Classes_fl_system_Capabilities_hasTLSGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_12

// @f4 0x142b22540
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_13 {
struct CallbackBaseFirst { int firstBase; };
struct CallbackBaseSecond { int secondBase; };
class CallbackOwner : public CallbackBaseFirst, public CallbackBaseSecond {
public:
    void Scaleform_GFx_AS3_Classes_fl_system_Capabilities_hasVideoEncoderGet();
};
extern void (CallbackOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_13)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_13()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_13 = &CallbackOwner::Scaleform_GFx_AS3_Classes_fl_system_Capabilities_hasVideoEncoderGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_13

// @f4 0x142b22570
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_14 {
struct CallbackBaseFirst { int firstBase; };
struct CallbackBaseSecond { int secondBase; };
class CallbackOwner : public CallbackBaseFirst, public CallbackBaseSecond {
public:
    void Scaleform_GFx_AS3_Classes_fl_system_Capabilities_isDebuggerGet();
};
extern void (CallbackOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_14)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_14()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_14 = &CallbackOwner::Scaleform_GFx_AS3_Classes_fl_system_Capabilities_isDebuggerGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_14

// @f4 0x142b225a0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_15 {
struct CallbackBaseFirst { int firstBase; };
struct CallbackBaseSecond { int secondBase; };
class CallbackOwner : public CallbackBaseFirst, public CallbackBaseSecond {
public:
    void Scaleform_GFx_AS3_Classes_fl_system_Capabilities_languageGet();
};
extern void (CallbackOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_15)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_15()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_15 = &CallbackOwner::Scaleform_GFx_AS3_Classes_fl_system_Capabilities_languageGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Capabilities_15

// @f4 0x142b225d0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_IME_1 {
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
    void Scaleform_GFx_AS3_Classes_fl_system_IME_conversionModeGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_IME_1)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_IME_1()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_IME_1 = &PmfOwner::Scaleform_GFx_AS3_Classes_fl_system_IME_conversionModeGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_IME_1

// @f4 0x142b22600
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_system_IME_2 {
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
    void Scaleform_GFx_AS3_Classes_fl_system_IME_enabledGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_system_IME_2)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_system_IME_2()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_system_IME_2 = &PmfOwner::Scaleform_GFx_AS3_Classes_fl_system_IME_enabledGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_system_IME_2

// @f4 0x142b22630
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_system_IME_4 {
struct CallbackBaseFirst { int firstBase; };
struct CallbackBaseSecond { int secondBase; };
class CallbackOwner : public CallbackBaseFirst, public CallbackBaseSecond {
public:
    void Scaleform_GFx_AS3_Classes_fl_system_IME_doConversion();
};
extern void (CallbackOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_system_IME_4)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_system_IME_4()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_system_IME_4 = &CallbackOwner::Scaleform_GFx_AS3_Classes_fl_system_IME_doConversion;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_system_IME_4

// @f4 0x142b22660
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_SecurityDomain {
struct CallbackBaseFirst { int firstBase; };
struct CallbackBaseSecond { int secondBase; };
class CallbackOwner : public CallbackBaseFirst, public CallbackBaseSecond {
public:
    void Scaleform_GFx_AS3_Classes_fl_system_SecurityDomain_currentDomainGet();
};
extern void (CallbackOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_SecurityDomain)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_SecurityDomain()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_SecurityDomain = &CallbackOwner::Scaleform_GFx_AS3_Classes_fl_system_SecurityDomain_currentDomainGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_SecurityDomain

// @f4 0x142b22690
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_System_1 {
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
    void Scaleform_GFx_AS3_Classes_fl_system_System_totalMemoryGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_System_1)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_System_1()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_System_1 = &PmfOwner::Scaleform_GFx_AS3_Classes_fl_system_System_totalMemoryGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_System_1

// @f4 0x142b226c0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_system_System_3 {
struct CallbackBaseFirst { int firstBase; };
struct CallbackBaseSecond { int secondBase; };
class CallbackOwner : public CallbackBaseFirst, public CallbackBaseSecond {
public:
    void Scaleform_GFx_AS3_Classes_fl_system_System_gc();
};
extern void (CallbackOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_system_System_3)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_system_System_3()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_system_System_3 = &CallbackOwner::Scaleform_GFx_AS3_Classes_fl_system_System_gc;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_system_System_3

// @f4 0x142b226f0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_system_System_4 {
struct CallbackBaseFirst { int firstBase; };
struct CallbackBaseSecond { int secondBase; };
class CallbackOwner : public CallbackBaseFirst, public CallbackBaseSecond {
public:
    void Scaleform_GFx_AS3_Classes_fl_system_System_pause();
};
extern void (CallbackOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_system_System_4)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_system_System_4()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_system_System_4 = &CallbackOwner::Scaleform_GFx_AS3_Classes_fl_system_System_pause;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_system_System_4

// @f4 0x142b22720
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_System_5 {
struct CallbackBaseFirst { int firstBase; };
struct CallbackBaseSecond { int secondBase; };
class CallbackOwner : public CallbackBaseFirst, public CallbackBaseSecond {
public:
    void Scaleform_GFx_AS3_Classes_fl_system_System_resume();
};
extern void (CallbackOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_System_5)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_System_5()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_System_5 = &CallbackOwner::Scaleform_GFx_AS3_Classes_fl_system_System_resume;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_System_5

// @f4 0x142b22750
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Classes_fl_system_System {
struct CallbackBaseFirst { int firstBase; };
struct CallbackBaseSecond { int secondBase; };
class CallbackOwner : public CallbackBaseFirst, public CallbackBaseSecond {
public:
    void Scaleform_GFx_AS3_Classes_fl_system_System_imeGet();
};
extern void (CallbackOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_Classes_fl_system_System)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Classes_fl_system_System()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Classes_fl_system_System = &CallbackOwner::Scaleform_GFx_AS3_Classes_fl_system_System_imeGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Classes_fl_system_System

// @f4 0x142b22780
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_system_ApplicationDomain_1 {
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
    void Scaleform_GFx_AS3_Instances_fl_system_ApplicationDomain_getDefinition();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_system_ApplicationDomain_1)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_system_ApplicationDomain_1()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_fl_system_ApplicationDomain_1 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_system_ApplicationDomain_getDefinition;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_system_ApplicationDomain_1

// @f4 0x142b227b0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_system_ApplicationDomain_2 {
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
    void Scaleform_GFx_AS3_Instances_fl_system_ApplicationDomain_hasDefinition();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_system_ApplicationDomain_2)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_system_ApplicationDomain_2()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_fl_system_ApplicationDomain_2 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_system_ApplicationDomain_hasDefinition;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_system_ApplicationDomain_2

// @f4 0x142b227e0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_system_IME_3 {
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
    void Scaleform_GFx_AS3_Classes_fl_system_IME_enabledSet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_system_IME_3)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_system_IME_3()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_fl_system_IME_3 = &PmfOwner::Scaleform_GFx_AS3_Classes_fl_system_IME_enabledSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_system_IME_3

// @f4 0x142b22810
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_system_IME_5 {
struct CallbackBaseFirst { int firstBase; };
struct CallbackBaseSecond { int secondBase; };
class CallbackOwner : public CallbackBaseFirst, public CallbackBaseSecond {
public:
    void Scaleform_GFx_AS3_Classes_fl_system_IME_setCompositionString();
};
extern void (CallbackOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_system_IME_5)();

void init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_system_IME_5()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_fl_system_IME_5 = &CallbackOwner::Scaleform_GFx_AS3_Classes_fl_system_IME_setCompositionString;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_system_IME_5

// @f4 0x142b22840
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_system_IME_0 {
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
    void Scaleform_GFx_AS3_Classes_fl_system_IME_conversionModeSet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_system_IME_0)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_system_IME_0()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_fl_system_IME_0 = &PmfOwner::Scaleform_GFx_AS3_Classes_fl_system_IME_conversionModeSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_system_IME_0

// @f4 0x142b22870
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_system_System_2 {
struct CallbackBaseFirst { int firstBase; };
struct CallbackBaseSecond { int secondBase; };
class CallbackOwner : public CallbackBaseFirst, public CallbackBaseSecond {
public:
    void Scaleform_GFx_AS3_Classes_fl_system_System_exit();
};
extern void (CallbackOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_system_System_2)();

void init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_system_System_2()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_fl_system_System_2 = &CallbackOwner::Scaleform_GFx_AS3_Classes_fl_system_System_exit;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_system_System_2

// @f4 0x142b228a0
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_system_System_6 {
struct CallbackBaseFirst { int firstBase; };
struct CallbackBaseSecond { int secondBase; };
class CallbackOwner : public CallbackBaseFirst, public CallbackBaseSecond {
public:
    void Scaleform_GFx_AS3_Classes_fl_system_System_setClipboard();
};
extern void (CallbackOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_system_System_6)();

void init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_system_System_6()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_fl_system_System_6 = &CallbackOwner::Scaleform_GFx_AS3_Classes_fl_system_System_setClipboard;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_system_System_6
